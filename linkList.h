// @file linklist.h
// @brief 链表轮子

// @brief 链表节点结构体
typedef struct _linkList
{
    void* ptrData;// 数据指针
    struct _linkList* ptrNext;// 下一个节点指针
}*lnkList_t, node_t;

// @brief 初始化链表，如果链表（头节点）已存在则清空链表，否则新建链表（头节点）
// @param ptr2ptrList 指向链表的指针
extern void ll_initList(lnkList_t* ptr2ptrList);

// @brief 通过位置获取节点指针
// @param ptrList 指向链表的指针
// @param nodePos 位置
// @return 返回节点指针
extern node_t* ll_getPtrByPos(lnkList_t ptrList, int nodePos);

// @brief 通过回调函数判断获取节点指针
// @param ptrList 指向链表的指针
// @param ptrFunc 用于判断的函数指针
// @param stopCondition 停止遍历并返回指针的条件
// @return 返回（停于）当前位置的节点指针
extern node_t* ll_getPtrByFunc(lnkList_t ptrList, char (*ptrFunc)(node_t* ptrNode), char stopCondition);

// @brief 通过位置获取该节点的前一个的指针
// @param ptrList 指向链表的指针
// @param nodePos 位置
// @return 返回节点指针
extern node_t* ll_getPrevPtrByPos(lnkList_t ptrList, int nodePos);

// @brief 通过回调函数判断获取该节点的前一个的指针
// @param ptrList 指向链表的指针
// @param ptrFunc 用于判断的函数指针
// @param stopCondition 停止遍历并返回指针的条件
// @return 返回（停于）当前位置的节点指针
extern node_t* ll_getPrevPtrByFunc(lnkList_t ptrList, char (*ptrFunc)(node_t* ptrNode), char stopCondition);

// @brief 插入一个新节点在指定节点后面
// @param ptrNode 指向节点的指针
// @return 返回新建节点的指针
extern node_t* ll_insertByNodeAfter(node_t* ptrNode);

// @brief 修改指定节点的数据
// @param ptrNode 指向节点的指针
// @param ptrData 指向数据的指针
extern void ll_changeDataByPtr(node_t* ptrNode, void* ptrData);

// @brief 删除指定节点后面的一个节点
// @param ptrNode 指向节点的指针
extern void ll_deleteByNodeAfter(node_t* ptrNode);
