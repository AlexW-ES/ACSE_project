################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/UI/MainScreen/screens/ui_UIScreen1.c \
../Core/Src/UI/MainScreen/screens/ui_UIScreen2.c \
../Core/Src/UI/MainScreen/screens/ui_UIScreen3.c \
../Core/Src/UI/MainScreen/screens/ui_UIScreen4.c \
../Core/Src/UI/MainScreen/screens/ui_UIScreen5.c \
../Core/Src/UI/MainScreen/screens/ui_UIScreen6.c 

OBJS += \
./Core/Src/UI/MainScreen/screens/ui_UIScreen1.o \
./Core/Src/UI/MainScreen/screens/ui_UIScreen2.o \
./Core/Src/UI/MainScreen/screens/ui_UIScreen3.o \
./Core/Src/UI/MainScreen/screens/ui_UIScreen4.o \
./Core/Src/UI/MainScreen/screens/ui_UIScreen5.o \
./Core/Src/UI/MainScreen/screens/ui_UIScreen6.o 

C_DEPS += \
./Core/Src/UI/MainScreen/screens/ui_UIScreen1.d \
./Core/Src/UI/MainScreen/screens/ui_UIScreen2.d \
./Core/Src/UI/MainScreen/screens/ui_UIScreen3.d \
./Core/Src/UI/MainScreen/screens/ui_UIScreen4.d \
./Core/Src/UI/MainScreen/screens/ui_UIScreen5.d \
./Core/Src/UI/MainScreen/screens/ui_UIScreen6.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/UI/MainScreen/screens/%.o Core/Src/UI/MainScreen/screens/%.su Core/Src/UI/MainScreen/screens/%.cyclo: ../Core/Src/UI/MainScreen/screens/%.c Core/Src/UI/MainScreen/screens/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-screens

clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-screens:
	-$(RM) ./Core/Src/UI/MainScreen/screens/ui_UIScreen1.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen1.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen1.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen1.su ./Core/Src/UI/MainScreen/screens/ui_UIScreen2.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen2.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen2.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen2.su ./Core/Src/UI/MainScreen/screens/ui_UIScreen3.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen3.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen3.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen3.su ./Core/Src/UI/MainScreen/screens/ui_UIScreen4.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen4.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen4.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen4.su ./Core/Src/UI/MainScreen/screens/ui_UIScreen5.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen5.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen5.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen5.su ./Core/Src/UI/MainScreen/screens/ui_UIScreen6.cyclo ./Core/Src/UI/MainScreen/screens/ui_UIScreen6.d ./Core/Src/UI/MainScreen/screens/ui_UIScreen6.o ./Core/Src/UI/MainScreen/screens/ui_UIScreen6.su

.PHONY: clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-screens

