// @brief CEXCEL
// @file main.c

#include "CEXCEL.h"

// @brief 主组件注册表
lnkList_t mainWidgetRegistry = NULL;

int main(int argc, char** argv) {

    // 关键：设置控制台输入/输出编码为UTF-8
    SetConsoleCP(65001);   // 控制台输入编码（如scanf读取）
    SetConsoleOutputCP(65001);  // 控制台输出编码（如printf打印）

    initializeWidgetRegistry(&mainWidgetRegistry, &widgTopBar_constructor);

    registerWidget(mainWidgetRegistry, &widgTable_constructor, 0, NULL);

    while (1) {

        drawAllWidgets(mainWidgetRegistry);
        globalKeyboardListen(mainWidgetRegistry);

    }

    return 0;
}