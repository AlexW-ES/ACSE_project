################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.c \
../Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.c \
../Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.c 

OBJS += \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.o \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.o \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.o 

C_DEPS += \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.d \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.d \
./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/drivers/display/drm/%.o Middlewares/lvgl/src/drivers/display/drm/%.su Middlewares/lvgl/src/drivers/display/drm/%.cyclo: ../Middlewares/lvgl/src/drivers/display/drm/%.c Middlewares/lvgl/src/drivers/display/drm/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-display-2f-drm

clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-display-2f-drm:
	-$(RM) ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.cyclo ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.d ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.o ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm.su ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.cyclo ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.d ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.o ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_common.su ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.cyclo ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.d ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.o ./Middlewares/lvgl/src/drivers/display/drm/lv_linux_drm_egl.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-display-2f-drm

