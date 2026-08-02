################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/drivers/wayland/lv_wayland.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_window.c \
../Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.c 

OBJS += \
./Middlewares/lvgl/src/drivers/wayland/lv_wayland.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.o \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.o 

C_DEPS += \
./Middlewares/lvgl/src/drivers/wayland/lv_wayland.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.d \
./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/drivers/wayland/%.o Middlewares/lvgl/src/drivers/wayland/%.su Middlewares/lvgl/src/drivers/wayland/%.cyclo: ../Middlewares/lvgl/src/drivers/wayland/%.c Middlewares/lvgl/src/drivers/wayland/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-wayland

clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-wayland:
	-$(RM) ./Middlewares/lvgl/src/drivers/wayland/lv_wayland.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wayland.d ./Middlewares/lvgl/src/drivers/wayland/lv_wayland.o ./Middlewares/lvgl/src/drivers/wayland/lv_wayland.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_egl_backend.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_g2d_backend.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_keyboard.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_pointer.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_seat.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_shm_backend.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_touch.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_window.su ./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.cyclo ./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.d ./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.o ./Middlewares/lvgl/src/drivers/wayland/lv_wl_xdg_shell.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-wayland

