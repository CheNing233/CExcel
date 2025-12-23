// @file Widget/table.h
// @brief 表格组件

// @brief 表状态
enum _widgTable_tableStatus
{
    _widgTable_tableStatus_default,
    _widgTable_tableStatus_query,
    _widgTable_tableStatus_sort
};

// @brief 组件配置表（组件创建时将挂载到保留参数位）
typedef struct _widgTable_cfg
{
    int _currentStartLine;// 当前开始行
    int _currentStartColumn;// 当前开始列
    int _currentTotalLines;// 行数总计
    int _currentTotalColumns;// 列数总计
    enum _widgTable_tableStatus tableStatus;//表状态

    lnkList_t ptrLnList;// 用于渲染的行表
    lnkList_t ptrSecondList;// 副表
    lnkList_t ptrColList;// 用于渲染的列表

    int highLightX;// 高亮列
    int highLightY;// 高亮行
    int linesPerPage;// 每页显示多少行
    int defaultColumnWidth;// 新建列默认列宽
}widgTable_cfg_t;

// @brief 数据节点的类型表
enum _widgTable_cellType
{
    _widgTable_cellType_string,
    _widgTable_cellType_int,
    _widgTable_cellType_float
};

// @brief 数据节点的信息表
typedef struct _widgTable_node_cell
{

    GUID columnGUID;
    char* cellData;
    enum _widgTable_cellType cellType;

}widgTable_node_cell_t;

// @brief 列节点的信息表
typedef struct _widgTable_node_col
{

    GUID columnGUID;
    char* columnName;
    int columnWidth;

}widgTable_node_col_t;

// @brief 行节点的信息表
typedef struct _widgTable_node_ln
{

    GUID lnGUID;
    node_t* ptrDataList;
    char whetherToHide;

}widgTable_node_ln_t;

void widgTable_showAllItems(widgetProp_t* ptrThis);

// @brief 注册一个表格组件
void widgTable_constructor(widgetProp_t* ptrThis, void* additionalParameters);

// @brief 表格 绘制方法
// @param 组件属性注册表指针
extern unsigned char widgTable_draw(widgetProp_t* ptrThis);

// @brief 表格 被刷新时响应事件
// @param 组件属性注册表指针
extern void widgTable_isRefresh(widgetProp_t* ptrThis);

// @brief 表格 获取输入焦点
// @param 组件属性注册表指针
extern void widgTable_GetFocus(widgetProp_t* ptrThis);

// @brief 表格 失去输入焦点
// @param 组件属性注册表指针
extern void widgTable_loseFocus(widgetProp_t* ptrThis);

// @brief 表格 获取输入焦点时，响应按键按下
// @param 组件属性注册表指针
extern char widgTable_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey);

// @brief 表格 失去输入焦点时，响应全局按键事件
// @param 组件属性注册表指针
extern char widgTable_getKeyGlobal(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey);
