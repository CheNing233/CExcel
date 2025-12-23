// @file Widget/topBar.h
// @brief 菜单栏

// @brief 顶栏菜单ID
enum _widgTopBar_menuID {
    _widgTopBar_menuID_Hide,// 隐藏
    _widgTopBar_menuID_File,// 文件
    _widgTopBar_menuID_Start,// 开始
    _widgTopBar_menuID_Line,// 行操作
    _widgTopBar_menuID_Column,// 列操作
    _widgTopBar_menuID_Data,// 单元格操作
    _widgTopBar_menuID_View,// 视图
    _widgTopBar_menuID_About,// 关于
    _widgTopBar_menuID_Quit// 退出
};

// @brief 组件配置表（组件创建时将挂载到保留参数位）
typedef struct _widgTopBar_cfg
{
    enum _widgTopBar_menuID currentMenuID;// 当前显示的菜单
}widgTopBar_cfg_t;

// @brief 注册一个顶栏组件
extern void widgTopBar_constructor(widgetProp_t* ptrThis, void* additionalParameters);

// @brief 顶栏 绘制方法
// @param 组件属性注册表指针
extern unsigned char widgTopBar_draw(widgetProp_t* ptrThis);

// @brief 顶栏 被刷新时响应事件
// @param 组件属性注册表指针
extern void widgTopBar_isRefresh(widgetProp_t* ptrThis);

// @brief 顶栏 获取输入焦点
// @param 组件属性注册表指针
extern void widgTopBar_GetFocus(widgetProp_t* ptrThis);

// @brief 顶栏 失去输入焦点
// @param 组件属性注册表指针
extern void widgTopBar_loseFocus(widgetProp_t* ptrThis);

// @brief 顶栏 获取输入焦点时，响应按键按下
// @param 组件属性注册表指针
extern char widgTopBar_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey);

// @brief 顶栏 失去输入焦点时，响应全局按键事件
// @param 组件属性注册表指针
extern char widgTopBar_getKeyGlobal(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey);
