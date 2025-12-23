// @file Widget/inputBox.h
// @brief 输入框组件（暂时弃用）

#include "CEXCEL.h"

void widgInputBox_constructor(widgetProp_t* ptrThis, void* additionalParameters) {

    ptrThis->drawMethod = &widgInputBox_draw;
    ptrThis->getKey = &widgInputBox_getKey;

    ptrThis->text = calloc(1, sizeof(struct _widgInputBox_cfg));
    if (ptrThis->text == NULL)
        throwError();

    ((widgInputBox_cfg_t*)ptrThis->text)->endInputFunc = additionalParameters;

    stack_ch_t* ptrTemp = (((widgInputBox_cfg_t*)ptrThis->text)->userInput);

    stk_ch_init(&ptrTemp, 60);
}

unsigned char widgInputBox_draw(widgetProp_t* ptrThis) {
    // 获取窗口信息
    CONSOLE_SCREEN_BUFFER_INFO tmpScreenInf = { 0 };

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &tmpScreenInf);

    COORD tmpScreenSize = tmpScreenInf.dwSize;
    //COORD tmpScreenCurXY = tmpScreenInf.dwCursorPosition;

    int left = tmpScreenSize.X / 2 - 32;
    int top = 8;

    printf(VT100_SET_CURSOR_POSITION(top, left));

    for (int y = 0; y < 5; y++)
    {
        if (y != 0)
            printf(VT100_SET_CURSOR_MOVE_RIGHT(left - 1));
        for (int x = 0; x < 64; x++)
        {
            if (y == 0 || y == 4 || x == 0 || x == 63)
                putchar('*');
            else if (y == 2)
                putchar('-');
            else
                putchar(' ');
        }
        putchar('\n');
    }

    if ((((widgInputBox_cfg_t*)ptrThis->text)->promptText) != NULL)
        strictSpacePrint(
            left + 1,
            top + 1,
            0,
            0,
            ((widgInputBox_cfg_t*)ptrThis->text)->promptText
        );
    else
        strictSpacePrint(
            left + 1,
            top + 1,
            0,
            0,
            " 请键入内容，按【Enter】键以确认，按【ESC】键以返回。"
        );

    if ((((widgInputBox_cfg_t*)ptrThis->text)->userInput) != NULL)
        strictSpacePrint(
            left + 1,
            top + 3,
            0,
            0,
            (((widgInputBox_cfg_t*)ptrThis->text)->userInput)->ptrArr
        );

    char buf[64] = { 0 };

    scanf_s("%s", &buf, 60);

    return 0;
}

char widgInputBox_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey) {

    if (LSBKey == '\n' || LSBKey == '\r') {

        (((widgInputBox_cfg_t*)ptrThis->text)->endInputFunc(
            (((widgInputBox_cfg_t*)ptrThis->text)->userInput)
        ));


        return 0;
    }


    if (LSBKey == '\b')
        stk_ch_pop((((widgInputBox_cfg_t*)ptrThis->text)->userInput));

    else
        stk_ch_push((((widgInputBox_cfg_t*)ptrThis->text)->userInput), (char)LSBKey);

    return 0;
}