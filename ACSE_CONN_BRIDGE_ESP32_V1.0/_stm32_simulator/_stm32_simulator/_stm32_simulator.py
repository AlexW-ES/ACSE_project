
import argparse
import struct
import time
import sys
try:
    import serial
except ImportError:
    print("ERREUR : le module 'pyserial' n'est pas installe.")
    print("Installer avec : pip install pyserial")
    sys.exit(1)

FRAME_HEADER_0 = 0xAA
FRAME_HEADER_1 = 0x55

REALTIME_DATA_FORMAT = "<IfBfffddBBBBHHHBBBH"
BLE_SENSOR_DATA_FORMAT = "<BBHBBH"

MSG_TYPE_REALTIME_DATA = 0x01
MSG_TYPE_BLE_SENSOR_DATA = 0xA1

def crc16_modbus(data: bytes) -> int: 
    crc = 0xFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            if crc & 0x0001:
                crc = (crc >> 1) ^ 0xA001
            else:
                crc = crc >> 1
    return crc

def encode_frame(msg_type: int, payload: bytes) -> bytes:
    length = len(payload)
    body = struct.pack("<BH", msg_type, length) + payload
    crc = crc16_modbus(body)
    crc_bytes = struct.pack("<H", crc)

    frame = bytes([FRAME_HEADER_0, FRAME_HEADER_1]) + body + crc_bytes
    return frame

class FrameDecoder:
    def __init__(self):
        self.reset()

    def reset(self):
        self.buffer = bytearray()
        self.expecting_header1 = False
        self.msg_type = None
        self.expected_length = None

    def feed_byte(self, byte_in: int):
        if len(self.buffer) == 0:
            if byte_in == FRAME_HEADER_0:
                self.buffer.append(byte_in)
            return("idle", None, None)
        if len(self.buffer) == 1:
            if byte_in == FRAME_HEADER_1:
                self.buffer.append(byte_in)
                return("in_progress", None, None)
            else:
                self.reset()
                return("idle", None, None)
        self.buffer.append(byte_in)

        if len(self.buffer) == 5:
            self.msg_type = self.buffer[2]
            self.expected_length = struct.unpack("<H", bytes(self.buffer[3:5]))[0]

        if self.expected_length is None:
            return("in_progress", None, None)

        total_expected = 7 + self.expected_length

        if len(self.buffer) < total_expected:
            return("in_progress", None, None)

        crc_received = struct.unpack("<H", bytes(self.buffer[total_expected-2:total_expected]))[0]

        crc_calculated = crc16_modbus(bytes(self.buffer[2:total_expected-2]))

        if crc_received != crc_calculated:
            payload_debug = bytes(self.buffer[5:total_expected-2])
            self.reset()
            return("crc_error", None, payload_debug)

        payload = bytes(self.buffer[5:total_expected-2])
        msg_type = self.msg_type
        self.reset()
        return("frame_ready", msg_type, payload)


def build_test_realtime_data(counter: int) -> bytes:
    timestamp_ms = int(time.time() * 1000) & 0xFFFFFFFF
    speed_kmh = 25.0 + (counter % 20)
    heart_rate_bpm = 120 + (counter % 60)
    altitude_m = 350.0 + (counter % 100)
    pente_pct = -5.0 + (counter % 15)
    temperature_c = 18.0 + (counter % 10)
    latitude = 43.5081 + (counter * 0.0001)
    longitude = 16.4402 + (counter * 0.0001)
    cadence_rpm = 70 + (counter % 30)
    ai_effort_score = counter % 100
    ai_fatigue_score = (counter * 2) % 100
    ai_anomaly_flag = 1 if (counter % 50 == 0) else 0
    ai_power_watts = 150 + (counter % 100)
    calories_kcal = counter * 2
    tss = counter % 300
    battery_pct = max(0, 100 - (counter % 100))
    gps_fix_quality = 1
    gps_satellites = 8 + (counter % 4)
    vam_mh = 200 +  (counter % 500)

    payload = struct.pack(
        REALTIME_DATA_FORMAT,
        timestamp_ms, speed_kmh, heart_rate_bpm, altitude_m, pente_pct,
        temperature_c, latitude, longitude, cadence_rpm,
        ai_effort_score, ai_fatigue_score, ai_anomaly_flag,
        ai_power_watts, calories_kcal, tss,
        battery_pct, gps_fix_quality, gps_satellites, vam_mh
        )
    return payload

def format_realtime_data_summary(payload: bytes) -> str:
    values = struct.unpack(REALTIME_DATA_FORMAT, payload)
    (timestamp_ms, speed_kmh, heart_rate_bpm, altitude_m, pente_pct,
     temperature_c, latitude, longitude, cadence_rpm,
     ai_effort_score, ai_fatigue_score, ai_anomaly_flag,
     ai_power_watts, calories_kcal, tss,
     battery_pct, gps_fix_quality, gps_satellites, vam_mh) = values

    return(f"speed = {speed_kmh:.1f}km/h HR={heart_rate_bpm}bpm alt={altitude_m:.0f}m "
            f"pente={pente_pct:.1f}% cad={cadence_rpm}rpm batt={battery_pct}%")

def format_ble_sensor_summary(payload: bytes) -> str:
    values = struct.unpack(BLE_SENSOR_DATA_FORMAT, payload)
    (hr_bpm, hr_quality, rr_interval_ms, cadence_rpm, cadence_quality, reserved) = values
    return(f"HR={hr_bpm}bpm (qual={hr_quality}) RR={rr_interval_ms}ms "
           f"cadence={cadence_rpm}rpm (qual={cadence_quality})")

def main():
    parser = argparse.ArgumentParser(description="Simulateur STM32 pour test protocole UART ACSE")
    parser.add_argument("--port", required=True, help="Port serie de l'ESP32 (ex: /dev/ttyUSB0, COM5)")
    parser.add_argument("--baud", type=int, default=115200, help="Debit UART (defaut: 115200, do it matcher le firmware ESP32)")
    parser.add_argument("--send-interval", type=float, default=1.0, help="Intervalle d'envoi des trames 0x01, en secondes (defaut : 1.0)")
    args = parser.parse_args()

    expected_size = struct.calcsize(REALTIME_DATA_FORMAT)
    print(f"[VERIFICATION] Taille calculee de realtime_data_t (Python) : {expected_size} octets")

    if expected_size != 52:
        print(f"[ERREUR CRITIQUE] Taille attendue = 52 octets (confirmee par calcul GCC), "
              f"mais struct.calsize() retourne {expected_size}. "
              f"Le format REALTIME_DATA_FORMAT ne correspond plus a la struct C -- ARRET.")
        sys.exit(1)
    print(f"[VERIFICATION] Taille calculee de ble_sensor_data_t (Python) : "
            f"{struct.calcsize(BLE_SENSOR_DATA_FORMAT)} octets (attendu: 8)")

    try:
        ser = serial.Serial(args.port, args.baud, timeout=0.01)
    except serial.SerialException as e:
        print(f"[ERREUR] Impossible d'ouvrir le port {args.port} : {e}")
        print("Verifier : le port est-il correct ? L'ESP32 est-il bien branche ? "
                "Un autre programme (Arduino Serial Monitor par exemple) a-t-il deja le port ouvert ?")
        sys.exit(1)

    print(f"[OK] Port serie {args.port} ouvert a {args.baud} bauds.")
    print(f"[INFO] Envoi d'une trame 0x01 toutes les {args.send_interval}s, ecoute continue des trames 0xA1.")
    print("[INFO] Ctrl+C pour arreter.\n")

    decoder = FrameDecoder()
    counter = 0
    last_send_time = 0

    stat_sent = 0
    stat_received_valid = 0
    stat_received_crc_error = 0

    try:
        while True :
            now = time.time()
            if now - last_send_time >= args.send_interval:
                last_send_time = now
                payload = build_test_realtime_data(counter)
                frame = encode_frame(MSG_TYPE_REALTIME_DATA, payload)
                ser.write(frame)
                stat_sent += 1 
                print(f"[TX 0x01 #{stat_sent:04d}] {len(frame)} octets envoyes |"
                    f"{format_realtime_data_summary(payload)}")
                counter += 1

            waiting = ser.in_waiting

            if waiting > 0:
                raw_bytes = ser.read(waiting)
                for b in raw_bytes:
                    status, msg_type, payload = decoder.feed_byte(b)

                    if status == "frame_ready":
                        if msg_type == MSG_TYPE_BLE_SENSOR_DATA:
                            stat_received_valid += 1
                            print(f"  [RX 0xA1 #{stat_received_valid:04d}] "
                                f"{format_ble_sensor_summary(payload)}")
                        else:
                            print(f"  [RX ??] Type de message inconnu recu ; 0x{msg_type:02X}")
                    elif status == "crc_error":
                        stat_received_crc_error += 1
                        print(f"  [RX ERREUR CRC] Trame corrompue recue et rejetee "
                            f"(total erreurs; {stat_received_crc_error})")
            time.sleep(0.001)

    except KeyboardInterrupt : 
        print("\n\n[ARRET] Interruption utilisateur (Ctrl+C).")
        print(f"[BILAN] Trames 0x01 envoyees        : {stat_sent}")
        print(f"[BILAN] Trames 0xA1 recues valides  : {stat_received_valid}")
        print(f"[BILAN] Trames 0xA1 en erreur CRC   : {stat_received_crc_error}")
        ser.close()
        sys.exit(0)

if __name__ == "__main__":
    main()