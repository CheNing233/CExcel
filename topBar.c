// @file Widget/topBar.c
// @brief 菜单栏

#include "CEXCEL.h"

void widgTopBar_constructor(widgetProp_t* ptrThis, void* additionalParameters) {
    ptrThis->drawMethod = &widgTopBar_draw;
    ptrThis->getFocus = &widgTopBar_GetFocus;
    ptrThis->loseFocus = &widgTopBar_loseFocus;
    ptrThis->getKeyGlobal = &widgTopBar_getKeyGlobal;

    ptrThis->text = calloc(1, sizeof(struct _widgTopBar_cfg));
    if (ptrThis->text == NULL)
        throwError();

    ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Hide;
}

unsigned char widgTopBar_draw(widgetProp_t* ptrThis) {

    //绘制菜单栏
    printf(" * ");

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_File)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(F)文件%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Start)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(S)开始%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Line)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(L)行操作%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Column)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(R)列操作%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Data)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(D)数据%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_View)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(V)视图%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_About)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(A)关于%s", VT100_DISABLE_ALL);
    putchar(' ');

    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Quit)
        printf("%s", VT100_SET_HIGHLIGHT);
    printf("(Q)退出%s", VT100_DISABLE_ALL);
    putchar('\n');

    //绘制子菜单栏
    if (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID == _widgTopBar_menuID_Hide)
        return 0;

    putchar('\n');

    switch (((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID)
    {

    case _widgTopBar_menuID_File:
        printf(" * 0.新建表 1.打开表 2.删除当前   3.当前表信息\n");
        printf(" * 4.保存   5.另存为 6.加密或解密 7.导出为JSON\n\n");
        break;

    case _widgTopBar_menuID_Start:
        printf(
            " * 快速操作：【↑←↓→】移动光标 【E】编辑选中 【Delete】删除选中\n"
            "             【Ctrl + ↑←↓→】快速插入行或列  【Ctrl + F】快速查找  【Ctrl + S】快速排序到副表\n\n"
        );
        printf(" * 0.跳到指定单元格 1.编辑指定单元格 2.删除指定单元格\n\n");
        break;

    case _widgTopBar_menuID_Line:
        printf(" * 0.插入一行或多行 1.复制一行 2.移动一行 3.删除一行\n\n");
        break;

    case _widgTopBar_menuID_Column:
        printf(" * 0.插入一列或多列 1.复制一列 2.移动一列 3.删除一列\n");
        printf(" * 4.更改列宽       5.更改列数据类型\n\n");
        break;
    }

    return 0;
}

void widgTopBar_isRefresh(widgetProp_t* ptrThis) {

}

void widgTopBar_GetFocus(widgetProp_t* ptrThis) {

}

void widgTopBar_loseFocus(widgetProp_t* ptrThis) {

}

char widgTopBar_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey) {

    return 0;
}

char widgTopBar_getKeyGlobal(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey) {

    //ESC
    if (LSBKey == VK_ESCAPE) {
        ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Hide;

        restoreDefaultFocus();

        return 0;
    }

    //ALT + KEY
    if (ALTKey) {
        switch (LSBKey)
        {
        case 'F':
        case 'f':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_File;
            break;

        case 'S':
        case 's':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Start;

            setFocusWidgetByPos(1);

            break;

        case 'L':
        case 'l':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Line;
            break;

        case 'R':
        case 'r':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Column;
            break;

        case 'D':
        case 'd':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Data;
            break;

        case 'V':
        case 'v':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_View;
            break;

        case 'A':
        case 'a':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_About;
            break;

        case 'Q':
        case 'q':
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Quit;
            exit(0);
            break;

        default:
            ((widgTopBar_cfg_t*)(ptrThis->text))->currentMenuID = _widgTopBar_menuID_Hide;

            restoreDefaultFocus();

            break;
        }
    }
    return 0;
}
