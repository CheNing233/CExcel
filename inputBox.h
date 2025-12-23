// @file Widget/inputBox.h
// @brief 输入框组件

typedef struct _widgInputBox_cfg {
    char* promptText;
    stack_ch_t* userInput;
    void (*endInputFunc)(stack_ch_t* userInput);
}widgInputBox_cfg_t;

void widgInputBox_constructor(widgetProp_t* ptrThis, void* additionalParameters);

unsigned char widgInputBox_draw(widgetProp_t* ptrThis);

char widgInputBox_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey);
