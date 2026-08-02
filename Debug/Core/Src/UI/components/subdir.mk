################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/UI/components/ui_comp.c \
../Core/Src/UI/components/ui_comp_bandeauui.c \
../Core/Src/UI/components/ui_comp_hook.c 

OBJS += \
./Core/Src/UI/components/ui_comp.o \
./Core/Src/UI/components/ui_comp_bandeauui.o \
./Core/Src/UI/components/ui_comp_hook.o 

C_DEPS += \
./Core/Src/UI/components/ui_comp.d \
./Core/Src/UI/components/ui_comp_bandeauui.d \
./Core/Src/UI/components/ui_comp_hook.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/UI/components/%.o Core/Src/UI/components/%.su Core/Src/UI/components/%.cyclo: ../Core/Src/UI/components/%.c Core/Src/UI/components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-UI-2f-components

clean-Core-2f-Src-2f-UI-2f-components:
	-$(RM) ./Core/Src/UI/components/ui_comp.cyclo ./Core/Src/UI/components/ui_comp.d ./Core/Src/UI/components/ui_comp.o ./Core/Src/UI/components/ui_comp.su ./Core/Src/UI/components/ui_comp_bandeauui.cyclo ./Core/Src/UI/components/ui_comp_bandeauui.d ./Core/Src/UI/components/ui_comp_bandeauui.o ./Core/Src/UI/components/ui_comp_bandeauui.su ./Core/Src/UI/components/ui_comp_hook.cyclo ./Core/Src/UI/components/ui_comp_hook.d ./Core/Src/UI/components/ui_comp_hook.o ./Core/Src/UI/components/ui_comp_hook.su

.PHONY: clean-Core-2f-Src-2f-UI-2f-components

