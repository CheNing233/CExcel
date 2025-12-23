// @file stack.h
// @brief 栈轮子

// @brief 数组栈结构体
typedef struct _arrStack {
    int cellCnt;// 单位数量
    int cellSize;// 单位大小
    int arrPos;// 数组当前位置
    void* ptrArr;// 指向数组的指针
}stack_t;

// @brief CHAR栈结构体
typedef struct _chStack {
    int arrPos;// 数组当前位置
    int arrSize;// 数组大小
    char* ptrArr;// 指向数组的指针
}stack_ch_t;


///////////////////////////
// 性能更好的更专门的CHAR栈
///////////////////////////

// @brief 初始化数组栈
// @param ptr2ptrStk 指向CHAR栈结构体的指针的指针
// @param stkSize 栈的大小
extern void stk_ch_init(stack_ch_t** ptr2ptrStk, int stkSize);

// @brief 压入数据
// @param ptrStk 数组栈结构体（指针）
// @param data 用于压入的数据，留空则仅返回当前位置
// @return 返回当前新的位置
// @retval EOF 操作失败
extern int stk_ch_push(stack_ch_t* ptrStk, char ch);

// @brief 弹出数据
// @param ptrStk 数组栈结构体（指针）
// @return 返回弹出的数据
// @retval EOF 操作失败
extern char stk_ch_pop(stack_ch_t* ptrStk);


///////////////////////////
// 栈容器（暂时弃用）
///////////////////////////


// @brief 初始化数组栈
// @param ptr2ptrStk 指向数组栈结构体的指针的指针
// @param stkSize 栈的大小
// @param cellSize 栈单位的大小，最大可达void*类型的8个字节
extern void stk_init(stack_t** ptr2Stk, int cellCnt, int cellSize);

// @brief 压入数据
// @param ptrStk 数组栈结构体（指针）
// @param data 用于压入的数据，留空则仅返回当前位置
// @return 返回当前压入的位置
extern int stk_push(stack_t ptrStk, void* data);

// @brief 弹出数据
// @param ptrStk 数组栈结构体（指针）
// @return 返回弹出的数据
extern void* stk_pop(stack_t ptrStk);
