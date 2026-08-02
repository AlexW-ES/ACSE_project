SET(SOURCES screens/ui_ScreenAI1.c
    screens/ui_ScreenAI2.c
    screens/ui_ScreenAI3.c
    screens/ui_ScreenAI4.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c)

add_library(ui ${SOURCES})
