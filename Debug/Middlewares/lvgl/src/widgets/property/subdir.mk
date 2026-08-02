################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/lvgl/src/widgets/property/lv_animimage_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_arc_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_bar_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_chart_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_image_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_label_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_led_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_line_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_menu_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_obj_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_roller_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_scale_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_slider_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_span_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_spinner_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_style_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_switch_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_table_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_tabview_properties.c \
../Middlewares/lvgl/src/widgets/property/lv_textarea_properties.c 

OBJS += \
./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_arc_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_bar_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_chart_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_image_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_label_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_led_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_line_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_menu_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_obj_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_roller_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_scale_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_slider_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_span_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_style_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_switch_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_table_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.o \
./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.o 

C_DEPS += \
./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_arc_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_bar_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_chart_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_image_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_label_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_led_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_line_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_menu_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_obj_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_roller_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_scale_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_slider_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_span_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_style_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_switch_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_table_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.d \
./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/lvgl/src/widgets/property/%.o Middlewares/lvgl/src/widgets/property/%.su Middlewares/lvgl/src/widgets/property/%.cyclo: ../Middlewares/lvgl/src/widgets/property/%.c Middlewares/lvgl/src/widgets/property/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H753xx -c -I../Middlewares/lvgl -I../Core/Src/UI -I../Middlewares -I../Middlewares/lvgl/src -I../Core/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/RTOS2/Include -I../Drivers/BSP/STM32H7xx_Nucleo -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-lvgl-2f-src-2f-widgets-2f-property

clean-Middlewares-2f-lvgl-2f-src-2f-widgets-2f-property:
	-$(RM) ./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.d ./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.o ./Middlewares/lvgl/src/widgets/property/lv_animimage_properties.su ./Middlewares/lvgl/src/widgets/property/lv_arc_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_arc_properties.d ./Middlewares/lvgl/src/widgets/property/lv_arc_properties.o ./Middlewares/lvgl/src/widgets/property/lv_arc_properties.su ./Middlewares/lvgl/src/widgets/property/lv_bar_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_bar_properties.d ./Middlewares/lvgl/src/widgets/property/lv_bar_properties.o ./Middlewares/lvgl/src/widgets/property/lv_bar_properties.su ./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.d ./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.o ./Middlewares/lvgl/src/widgets/property/lv_buttonmatrix_properties.su ./Middlewares/lvgl/src/widgets/property/lv_chart_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_chart_properties.d ./Middlewares/lvgl/src/widgets/property/lv_chart_properties.o ./Middlewares/lvgl/src/widgets/property/lv_chart_properties.su ./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.d ./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.o ./Middlewares/lvgl/src/widgets/property/lv_checkbox_properties.su ./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.d ./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.o ./Middlewares/lvgl/src/widgets/property/lv_dropdown_properties.su ./Middlewares/lvgl/src/widgets/property/lv_image_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_image_properties.d ./Middlewares/lvgl/src/widgets/property/lv_image_properties.o ./Middlewares/lvgl/src/widgets/property/lv_image_properties.su ./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.d ./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.o ./Middlewares/lvgl/src/widgets/property/lv_keyboard_properties.su ./Middlewares/lvgl/src/widgets/property/lv_label_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_label_properties.d ./Middlewares/lvgl/src/widgets/property/lv_label_properties.o ./Middlewares/lvgl/src/widgets/property/lv_label_properties.su ./Middlewares/lvgl/src/widgets/property/lv_led_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_led_properties.d ./Middlewares/lvgl/src/widgets/property/lv_led_properties.o ./Middlewares/lvgl/src/widgets/property/lv_led_properties.su ./Middlewares/lvgl/src/widgets/property/lv_line_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_line_properties.d ./Middlewares/lvgl/src/widgets/property/lv_line_properties.o ./Middlewares/lvgl/src/widgets/property/lv_line_properties.su ./Middlewares/lvgl/src/widgets/property/lv_menu_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_menu_properties.d ./Middlewares/lvgl/src/widgets/property/lv_menu_properties.o ./Middlewares/lvgl/src/widgets/property/lv_menu_properties.su ./Middlewares/lvgl/src/widgets/property/lv_obj_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_obj_properties.d ./Middlewares/lvgl/src/widgets/property/lv_obj_properties.o ./Middlewares/lvgl/src/widgets/property/lv_obj_properties.su ./Middlewares/lvgl/src/widgets/property/lv_roller_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_roller_properties.d ./Middlewares/lvgl/src/widgets/property/lv_roller_properties.o ./Middlewares/lvgl/src/widgets/property/lv_roller_properties.su ./Middlewares/lvgl/src/widgets/property/lv_scale_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_scale_properties.d ./Middlewares/lvgl/src/widgets/property/lv_scale_properties.o ./Middlewares/lvgl/src/widgets/property/lv_scale_properties.su ./Middlewares/lvgl/src/widgets/property/lv_slider_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_slider_properties.d ./Middlewares/lvgl/src/widgets/property/lv_slider_properties.o ./Middlewares/lvgl/src/widgets/property/lv_slider_properties.su ./Middlewares/lvgl/src/widgets/property/lv_span_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_span_properties.d ./Middlewares/lvgl/src/widgets/property/lv_span_properties.o ./Middlewares/lvgl/src/widgets/property/lv_span_properties.su ./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.d ./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.o ./Middlewares/lvgl/src/widgets/property/lv_spinbox_properties.su ./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.d ./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.o ./Middlewares/lvgl/src/widgets/property/lv_spinner_properties.su ./Middlewares/lvgl/src/widgets/property/lv_style_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_style_properties.d ./Middlewares/lvgl/src/widgets/property/lv_style_properties.o ./Middlewares/lvgl/src/widgets/property/lv_style_properties.su ./Middlewares/lvgl/src/widgets/property/lv_switch_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_switch_properties.d ./Middlewares/lvgl/src/widgets/property/lv_switch_properties.o ./Middlewares/lvgl/src/widgets/property/lv_switch_properties.su ./Middlewares/lvgl/src/widgets/property/lv_table_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_table_properties.d ./Middlewares/lvgl/src/widgets/property/lv_table_properties.o ./Middlewares/lvgl/src/widgets/property/lv_table_properties.su ./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.cyclo
	-$(RM) ./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.d ./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.o ./Middlewares/lvgl/src/widgets/property/lv_tabview_properties.su ./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.cyclo ./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.d ./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.o ./Middlewares/lvgl/src/widgets/property/lv_textarea_properties.su

.PHONY: clean-Middlewares-2f-lvgl-2f-src-2f-widgets-2f-property

