################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/UI/MainScreen/images/ui_img_1470730272.c \
../Core/Src/UI/MainScreen/images/ui_img_1646185651.c \
../Core/Src/UI/MainScreen/images/ui_img_352707516.c 

OBJS += \
./Core/Src/UI/MainScreen/images/ui_img_1470730272.o \
./Core/Src/UI/MainScreen/images/ui_img_1646185651.o \
./Core/Src/UI/MainScreen/images/ui_img_352707516.o 

C_DEPS += \
./Core/Src/UI/MainScreen/images/ui_img_1470730272.d \
./Core/Src/UI/MainScreen/images/ui_img_1646185651.d \
./Core/Src/UI/MainScreen/images/ui_img_352707516.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/UI/MainScreen/images/%.o Core/Src/UI/MainScreen/images/%.su Core/Src/UI/MainScreen/images/%.cyclo: ../Core/Src/UI/MainScreen/images/%.c Core/Src/UI/MainScreen/images/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-images

clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-images:
	-$(RM) ./Core/Src/UI/MainScreen/images/ui_img_1470730272.cyclo ./Core/Src/UI/MainScreen/images/ui_img_1470730272.d ./Core/Src/UI/MainScreen/images/ui_img_1470730272.o ./Core/Src/UI/MainScreen/images/ui_img_1470730272.su ./Core/Src/UI/MainScreen/images/ui_img_1646185651.cyclo ./Core/Src/UI/MainScreen/images/ui_img_1646185651.d ./Core/Src/UI/MainScreen/images/ui_img_1646185651.o ./Core/Src/UI/MainScreen/images/ui_img_1646185651.su ./Core/Src/UI/MainScreen/images/ui_img_352707516.cyclo ./Core/Src/UI/MainScreen/images/ui_img_352707516.d ./Core/Src/UI/MainScreen/images/ui_img_352707516.o ./Core/Src/UI/MainScreen/images/ui_img_352707516.su

.PHONY: clean-Core-2f-Src-2f-UI-2f-MainScreen-2f-images

