################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/others/translation/lv_translation.c 

OBJS += \
./Middlewares/lvgl/src/others/translation/lv_translation.o 

C_DEPS += \
./Middlewares/lvgl/src/others/translation/lv_translation.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/others/translation/%.o Middlewares/lvgl/src/others/translation/%.su Middlewares/lvgl/src/others/translation/%.cyclo: ../Middlewares/lvgl/src/others/translation/%.c Middlewares/lvgl/src/others/translation/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-others-2f-translation

clean-Middlewares-2f-lvgl-2f-src-2f-others-2f-translation:
	-$(RM) ./Middlewares/lvgl/src/others/translation/lv_translation.cyclo ./Middlewares/lvgl/src/others/translation/lv_translation.d ./Middlewares/lvgl/src/others/translation/lv_translation.o ./Middlewares/lvgl/src/others/translation/lv_translation.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-others-2f-translation

