// @file uiCtrl.c
// @brief UI控制方法

#include "CEXCEL.h"

GUID _defaultFocusWidget = { 0 };
GUID _currentFocusWidget = { 0 };

GUID _func_searchWidgetByGUID_IDToBeCompar = { 0 };
inline char _func_searchWidgetByGUID(node_t* ptrNode) {

    return guid_isCmp(
        _func_searchWidgetByGUID_IDToBeCompar,
        (((widgetProp_t*)(ptrNode->ptrData))->widgetID)
    );
    
}

inline void adjustPrintPosition(int y, int x) {

    //printf(VT100_SET_CURSOR_POSITION(y, x));
}

inline int columnWidthCalculation(int totalColumns, int totalWidth) {

    // 参数检查
    if (totalColumns == 0 || totalWidth == 0)
        throwError();

    // 获取窗口信息
    CONSOLE_SCREEN_BUFFER_INFO tmpScreenInf = { 0 };

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &tmpScreenInf);

    COORD tmpScreenSize = tmpScreenInf.dwSize;
    COORD tmpScreenCurXY = tmpScreenInf.dwCursorPosition;

    // 自动获取一行宽度
    if (totalWidth == -1) {

        int validWidth = tmpScreenSize.X - tmpScreenCurXY.X;

        return validWidth / totalColumns;

    }

    // 根据实际计算
    else if (totalWidth != -1 &&
        totalWidth < tmpScreenSize.X - tmpScreenCurXY.X) {

        return totalWidth / totalColumns;

    }

    // 无法计算
    else {

        return 0;
    }
}

void strictPrint(char* destStr, int width, char alignment) {

    // 参数检查
    if (width == 0)
        throwError();

    if (destStr == NULL) {
        for (int i = 0; i < width; i++)
            putchar(' ');
        return;
    }

    // 计算字符串有效长度
    int validChars = 0;
    while (destStr[validChars] != '\0')
        validChars++;

    // 截断补齐计算
    signed int lengthToBeSpace = width - validChars;
    int leftToBeSpace = 0;
    int rightTobeSpace = 0;

    // 溢满，禁用对齐
    if (lengthToBeSpace < 0)
        // 输出
        for (int i = 0; i < width; i++)
            if (i < width - 2)
                putchar(destStr[i]);
            else
                putchar('.');

    // 不溢满，计算对齐
    else {

        // 左右对齐补齐计算
        if (alignment == 0 || alignment == 2) {
            leftToBeSpace = lengthToBeSpace;                  // 左边补空格
            rightTobeSpace = lengthToBeSpace - leftToBeSpace; // 右边补空格
            if (alignment == 0)
                leftToBeSpace ^= rightTobeSpace ^= leftToBeSpace ^= rightTobeSpace;
        }

        // 居中对齐
        else if (alignment == 1) {
            leftToBeSpace = lengthToBeSpace / 2;              // 左边补空格
            rightTobeSpace = lengthToBeSpace - leftToBeSpace; // 右边补空格
        }

        // 输出左边
        for (int i = 0; i < leftToBeSpace; i++)
            putchar(' ');

        // 输出中间
        for (int i = 0; i < validChars; i++)
            putchar(destStr[i]);

        // 输出右边
        for (int i = 0; i < rightTobeSpace; i++)
            putchar(' ');
    }
}

void strictSpacePrint(int left, int top, int width, int height, char* destStr) {

    printf(VT100_SET_CURSOR_POSITION(top, left));

    for (int i = 0; destStr[i] != '\0'; i++)
    {
        if (destStr[i] == '\n') {
            putchar('\n');
            printf(VT100_SET_CURSOR_MOVE_RIGHT(left));
        }
        else
            putchar(destStr[i]);
    }

}

inline void restoreDefaultFocus() {

    guid_cpy(
        &_currentFocusWidget,
        &_defaultFocusWidget
    );

}

inline void setFocusWidgetByPos(int pos) {

    guid_cpy(
        &_currentFocusWidget,
        &(((widgetProp_t*)ll_getPtrByPos(mainWidgetRegistry, pos)->ptrData)->widgetID)
    );

}

void initializeWidgetRegistry(
    lnkList_t* ptrWidgetPropList,
    void (*mainWidgetConstructor)(widgetProp_t* ptrThis, void* additionalParameters)
) {

    //参数检查
    if ((*ptrWidgetPropList) != NULL)
        throwError();

    //初始化链表头节点
    ll_initList(ptrWidgetPropList);

    //压入主组件属性表
    (*ptrWidgetPropList)->ptrData = calloc(1, sizeof(struct _widgetProperties));

    if ((*ptrWidgetPropList)->ptrData == NULL)
        throwError();

    //生成GUID
    if (CoCreateGuid(&((struct _widgetProperties*)((*ptrWidgetPropList)->ptrData))->widgetID) != S_OK)
        throwError();

    guid_cpy(
        &_currentFocusWidget,
        &(((struct _widgetProperties*)((*ptrWidgetPropList)->ptrData))->widgetID)
    );

    guid_cpy(
        &_defaultFocusWidget,
        &(((struct _widgetProperties*)((*ptrWidgetPropList)->ptrData))->widgetID)
    );

    //执行组件构造函数
    mainWidgetConstructor((*ptrWidgetPropList)->ptrData, NULL);
}

void drawAllWidgets(lnkList_t widgetPropList) {

    // 参数检查
    if (widgetPropList == NULL)
        throwError();

    node_t* ptrCurrentNode = widgetPropList;

    // 清屏
    printf("%s", VT100_CLEAR_SCREEEN);

    // 重置光标
    printf(VT100_SET_CURSOR_POSITION(0, 0));

    // 遍历所有节点
    while (ptrCurrentNode != NULL) {

        if (((widgetProp_t*)(ptrCurrentNode->ptrData))
            ->drawMethod != NULL
            )
            ((widgetProp_t*)(ptrCurrentNode->ptrData))
            ->drawMethod(((widgetProp_t*)(ptrCurrentNode->ptrData)));

        ptrCurrentNode = ptrCurrentNode->ptrNext;
    }
}

void globalKeyboardListen(lnkList_t widgetPropList) {

    // 参数检查
    if (widgetPropList == NULL)
        throwError();

    // 获取键
    short LSB = _getch();
    short MSB = 0;
    char ALT = 0;

    if (LSB == 0 || LSB == 0XE0)
        MSB = _getch();

    // 获取ALT键
    if (GetAsyncKeyState(VK_MENU) & 0x8000)
        ALT++;

    node_t* ptrCurrentNode = widgetPropList;

    // 遍历所有节点
    while (ptrCurrentNode != NULL) {

        // 执行该组件的全局获取键事件
        if (((widgetProp_t*)(ptrCurrentNode->ptrData))
            ->getKeyGlobal != NULL
            )
            ((widgetProp_t*)(ptrCurrentNode->ptrData))
            ->getKeyGlobal(((widgetProp_t*)(ptrCurrentNode->ptrData)), LSB, MSB, ALT);

        // 执行该组件的获取键事件
        if (guid_isCmp(
            _currentFocusWidget,
            ((widgetProp_t*)(ptrCurrentNode->ptrData))->widgetID)
            )
            if (
                ((widgetProp_t*)(ptrCurrentNode->ptrData))
                ->getKey != NULL
                )
                ((widgetProp_t*)(ptrCurrentNode->ptrData))
                ->getKey(((widgetProp_t*)(ptrCurrentNode->ptrData)), LSB, MSB, ALT);

        ptrCurrentNode = ptrCurrentNode->ptrNext;
    }
}

GUID registerWidget(
    lnkList_t	widgetPropList,
    void		(*widgetConstructor)(struct _widgetProperties* ptrThis, void* additionalParameters),
    int			widgetLocation,
    void* additionalParameters
) {

    // 参数检查
    if (widgetPropList == NULL)
        throwError();

    // 获取节点指针
    node_t* currentNode = ll_getPtrByPos(widgetPropList, widgetLocation);

    // 插入
    currentNode = ll_insertByNodeAfter(currentNode);

    //建立组件属性表
    currentNode->ptrData = calloc(1, sizeof(struct _widgetProperties));

    if (currentNode->ptrData == NULL)
        throwError();

    //生成GUID
    GUID newWidgetGUID = { 0 };

    if (CoCreateGuid(&newWidgetGUID) != S_OK)
        throwError();

    ((struct _widgetProperties*)(currentNode->ptrData))->widgetID = newWidgetGUID;

    //执行组件构造函数
    widgetConstructor(currentNode->ptrData, additionalParameters);

    return newWidgetGUID;
}

GUID copyWidget(GUID originalWidgetGUID, int toBackTheTargetLocation) {
    GUID tmpGUID = { 0 };
    return tmpGUID;
}

void destroyWidget(lnkList_t widgetPropList, GUID targetWidgetGUID) {

    // 参数检查
    if (widgetPropList == NULL)
        throwError();

    _func_searchWidgetByGUID_IDToBeCompar = targetWidgetGUID;

    ll_deleteByNodeAfter(
        ll_getPrevPtrByFunc(widgetPropList, (&_func_searchWidgetByGUID), 1)
    );

}