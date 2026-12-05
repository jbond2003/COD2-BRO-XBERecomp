# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Panel_FreeElements (a panel's pictures and texts deleted, both lists emptied) | 0x00316620 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| Panel_DeletingDtor (a panel cleared, its lists' storage freed, the panel freed on request) | 0x000121D0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_FreeItems (a menu's items deleted, their array freed, its select sound stopped) | 0x0032EA00 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_Dtor (a menu destroyed) | 0x0032EAB0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_DeletingDtor (a menu destroyed and freed on request) | 0x00013690 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIDialog_DeletingDtor (a dialog's two strings released, then destroyed as a menu) | 0x000122E0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenuItem_DeletingDtor (a menu item and the element it owns deleted) | 0x00011E70 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIOptionItem_Dtor (an option item's choice strings released, its sound stopped, then destroyed as an item) | 0x0032E5E0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIOptionItem_DeletingDtor (the same, freed on request) | 0x000136C0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
