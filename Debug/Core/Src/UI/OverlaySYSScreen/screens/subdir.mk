################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.c \
../Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.c 

OBJS += \
./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.o \
./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.o 

C_DEPS += \
./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.d \
./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/UI/OverlaySYSScreen/screens/%.o Core/Src/UI/OverlaySYSScreen/screens/%.su Core/Src/UI/OverlaySYSScreen/screens/%.cyclo: ../Core/Src/UI/OverlaySYSScreen/screens/%.c Core/Src/UI/OverlaySYSScreen/screens/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-UI-2f-OverlaySYSScreen-2f-screens

clean-Core-2f-Src-2f-UI-2f-OverlaySYSScreen-2f-screens:
	-$(RM) ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.cyclo ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.d ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.o ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS1.su ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.cyclo ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.d ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.o ./Core/Src/UI/OverlaySYSScreen/screens/ui_ScreenSYS2.su

.PHONY: clean-Core-2f-Src-2f-UI-2f-OverlaySYSScreen-2f-screens

