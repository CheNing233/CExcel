// @file uiCtrl.h
// @brief UI控制方法

// @brief VT100指令
#define VT100_DISABLE_ALL "\033[0m"
// #define VT100_SET_HIGHLIGHT "\033[1m"
#define VT100_DOWNLINE "\033[4m"
#define VT100_TWINKLE "\033[5m"

#define VT100_REVERSE_DISPLAY "\033[7m"
#define VT100_HIDE "\033[8m"

#define VT100_SET_FOREGROUND_COLOR(n) "\033[3" #n "m"
#define VT100_SET_BACKGROUND_COLOR(n) "\033[4" #n "m"
#define VT100_SET_HIGHLIGHT "\033[30m\033[47m"

#define VT100_SET_CURSOR_POSITION(y,x) "\033[%d;%dH", y, x
#define VT100_SET_CURSOR_MOVE_UP(n) "\033[%dA", n
#define VT100_SET_CURSOR_MOVE_DOWN(n) "\033[%dB", n
#define VT100_SET_CURSOR_MOVE_RIGHT(n) "\033[%dC", n
#define VT100_SET_CURSOR_MOVE_LEFT(n) "\033[%dD", n

#define VT100_SET_CURSOR_HIDE "\033[?25l"
#define VT100_SET_CURSOR_ECHO "\033[?25h"

#define VT100_CLEAR_SCREEEN "\033[2J"

// @brief VT100颜色表
enum _VT100_COLOR {
    VT100_BLACK,
    VT100_RED,
    VT100_GREEN,
    VT100_YELLOW,
    VT100_BLUE,
    VT100_PURPLE,
    VT100_CYAN,
    VT100_WHITE
};

// @brief 组件属性
typedef struct _widgetProperties {
    GUID			widgetID;		// 组件唯一ID
    int				xRow;			// 左边
    int				yLine;			// 顶部
    int				width;			// 宽度
    int				height;			// 高度
    signed int		layer;			// 组件层级（用于覆盖）
    unsigned char	whetherToHide;	// 是否隐藏
    void* text;			// 保留参数位
    unsigned char	(*drawMethod)	(struct _widgetProperties* ptrThis);// 组件绘制方法
    void			(*isFresh)		(struct _widgetProperties* ptrThis);// 组件被刷新
    void			(*getFocus)		(struct _widgetProperties* ptrThis);// 组件获取键盘输入焦点
    void			(*loseFocus)	(struct _widgetProperties* ptrThis);// 组件失去键盘焦点
    char			(*getKey)		(struct _widgetProperties* ptrThis, short LSBKey, short MSBKey, short ALTKey);// 按下一个键（需焦点）
    char			(*getKeyGlobal)	(struct _widgetProperties* ptrThis, short LSBKey, short MSBKey, short ALTKey);// 全局按下一个键（不需焦点）
}widgetProp_t;


typedef struct _widgetMessage {
    void* data;
    int internalOperation;
}widgetMessage_t;


// @brief 调整打印位置（通过VT100）
// @param y 行位置
// @param x 列位置
void adjustPrintPosition(int y, int x);

// @brief 分栏宽度计算
// @param totalColumns 总栏数，要分多少栏
// @param totalWidth 可分配长度，提供 -1 则默认一行的宽度
// @return 获取每一栏的宽度
int columnWidthCalculation(int totalColumns, int totalWidth);

// @brief 严格打印
// @param destStr 待打印的目标字符串
// @param width 宽度，短于宽度会被补空格，超出宽度会被裁断
// @param alignment 对齐方式，0为左对齐，1为居中对齐，2为右对齐
void strictPrint(char* destStr, int width, char alignment);

extern void strictSpacePrint(int left, int top, int width, int height, char* destStr);

extern void restoreDefaultFocus();

extern void setFocusWidgetByPos(int pos);

// @brief 初始化注册表
// @param widgetPropList 存储注册表指针的变量
// @param mainWidgetConstructor 主要组件的构造器，该组件将会享有最高优先级
void initializeWidgetRegistry(
    lnkList_t* ptrWidgetPropList,
    void (*mainWidgetConstructor)(widgetProp_t* ptrThis, void* additionalParameters)
);

// @brief 绘制所有组件
// @param widgetPropList 组件注册表
void drawAllWidgets(lnkList_t widgetPropList);

// @brief 全局键盘监听
void globalKeyboardListen(lnkList_t widgetPropList);

// @brief 注册一个组件
// @param widgetPropList 组件注册表
// @param widgetConstructor 组件构造器（函数）
// @param widgetLocation 组件位置（插入位置，插入到该位置后）
// @return 返回新组件的GUID
GUID registerWidget(
    lnkList_t	widgetPropList,
    void		(*widgetConstructor)(struct _widgetProperties* ptrThis, void* additionalParameters),
    int			widgetLocation,
    void* additionalParameters
);

// @brief 复制一个组件
// @param originalWidgetGUID 原组件GUID
// @param toBackTheTargetLocation 到目标位置的后面粘贴
// @return 返回新组件的GUID
GUID copyWidget(GUID originalWidgetGUID, int toBackTheTargetLocation);

// @brief 销毁一个组件
// @param targetWidgetGUID 目标组件的GUID
void destroyWidget(lnkList_t widgetPropList, GUID targetWidgetGUID);