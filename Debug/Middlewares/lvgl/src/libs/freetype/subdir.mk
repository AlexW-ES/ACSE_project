################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/libs/freetype/lv_freetype.c \
../Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.c \
../Middlewares/lvgl/src/libs/freetype/lv_freetype_image.c \
../Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.c \
../Middlewares/lvgl/src/libs/freetype/lv_ftsystem.c 

OBJS += \
./Middlewares/lvgl/src/libs/freetype/lv_freetype.o \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.o \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.o \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.o \
./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.o 

C_DEPS += \
./Middlewares/lvgl/src/libs/freetype/lv_freetype.d \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.d \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.d \
./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.d \
./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/libs/freetype/%.o Middlewares/lvgl/src/libs/freetype/%.su Middlewares/lvgl/src/libs/freetype/%.cyclo: ../Middlewares/lvgl/src/libs/freetype/%.c Middlewares/lvgl/src/libs/freetype/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-freetype

clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-freetype:
	-$(RM) ./Middlewares/lvgl/src/libs/freetype/lv_freetype.cyclo ./Middlewares/lvgl/src/libs/freetype/lv_freetype.d ./Middlewares/lvgl/src/libs/freetype/lv_freetype.o ./Middlewares/lvgl/src/libs/freetype/lv_freetype.su ./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.cyclo ./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.d ./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.o ./Middlewares/lvgl/src/libs/freetype/lv_freetype_glyph.su ./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.cyclo ./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.d ./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.o ./Middlewares/lvgl/src/libs/freetype/lv_freetype_image.su ./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.cyclo ./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.d ./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.o ./Middlewares/lvgl/src/libs/freetype/lv_freetype_outline.su ./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.cyclo ./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.d ./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.o ./Middlewares/lvgl/src/libs/freetype/lv_ftsystem.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-libs-2f-freetype

