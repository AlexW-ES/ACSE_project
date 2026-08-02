################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.c \
../Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.c 

OBJS += \
./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.o \
./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.o 

C_DEPS += \
./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.d \
./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/drivers/opengles/opengl_shader/%.o Middlewares/lvgl/src/drivers/opengles/opengl_shader/%.su Middlewares/lvgl/src/drivers/opengles/opengl_shader/%.cyclo: ../Middlewares/lvgl/src/drivers/opengles/opengl_shader/%.c Middlewares/lvgl/src/drivers/opengles/opengl_shader/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-opengles-2f-opengl_shader

clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-opengles-2f-opengl_shader:
	-$(RM) ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.cyclo ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.d ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.o ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_manager.su ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.cyclo ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.d ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.o ./Middlewares/lvgl/src/drivers/opengles/opengl_shader/lv_opengl_shader_program.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-drivers-2f-opengles-2f-opengl_shader

