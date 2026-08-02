################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.c \
../Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.c 

OBJS += \
./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.o \
./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.o 

C_DEPS += \
./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.d \
./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/libs/FT800-FT813/%.o Middlewares/lvgl/src/libs/FT800-FT813/%.su Middlewares/lvgl/src/libs/FT800-FT813/%.cyclo: ../Middlewares/lvgl/src/libs/FT800-FT813/%.c Middlewares/lvgl/src/libs/FT800-FT813/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813

clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813:
	-$(RM) ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.cyclo ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.d ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.o ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_commands.su ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.cyclo ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.d ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.o ./Middlewares/lvgl/src/libs/FT800-FT813/EVE_supplemental.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813

