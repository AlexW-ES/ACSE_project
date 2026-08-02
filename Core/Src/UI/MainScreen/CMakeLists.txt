SET(SOURCES components/ui_comp_bandeauuiacse.c
    components/ui_comp.c
    screens/ui_UIScreen1.c
    screens/ui_UIScreen2.c
    screens/ui_UIScreen3.c
    screens/ui_UIScreen5.c
    screens/ui_UIScreen6.c
    screens/ui_UIScreen4.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_1646185651.c
    images/ui_img_352707516.c
    images/ui_img_1470730272.c)

add_library(ui ${SOURCES})
