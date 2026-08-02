SET(SOURCES screens/ui_ScreenSYS1.c
    screens/ui_ScreenSYS2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c)

add_library(ui ${SOURCES})
