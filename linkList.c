// @file linklist.c
// @brief 链表轮子

#include "CEXCEL.h"

void ll_initList(lnkList_t* ptr2ptrList) {

    //参数检查
    if (ptr2ptrList == NULL)
        throwError();

    //新建头节点
    if ((*ptr2ptrList) == NULL) {
        (*ptr2ptrList) = (lnkList_t)calloc(1, sizeof(struct _linkList));
        if ((*ptr2ptrList) == NULL)
            throwError();
    }

    //清空所有节点
    else {
        node_t* ptrFastNode = (*ptr2ptrList)->ptrNext;
        node_t* ptrSlowNode = (*ptr2ptrList);

        //重置
        (*ptr2ptrList) = NULL;

        while (ptrSlowNode != NULL) {

            free(ptrSlowNode);//删除

            ptrSlowNode = ptrFastNode;//慢节点下移

            if (ptrFastNode != NULL)
                ptrFastNode = ptrFastNode->ptrNext;//快节点下移
        }

        //重建头节点
        ll_initList(ptr2ptrList);
    }
}

node_t* ll_getPtrByPos(lnkList_t ptrList, int nodePos) {

    //参数检查
    if (nodePos == 0)
        return (node_t*)ptrList;//返回头节点

    if (ptrList == NULL)
        throwError();

    int currentNodePos = 0;
    node_t* ptrCurrentNode = ptrList;

    while (currentNodePos != nodePos) {
        ptrCurrentNode = ptrCurrentNode->ptrNext;
        currentNodePos++;
    }

    if (currentNodePos > nodePos)
        throwError();

    return ptrCurrentNode;
}

node_t* ll_getPtrByFunc(lnkList_t ptrList, char (*ptrFunc)(node_t* ptrNode), char stopCondition) {

    //参数检查
    if (ptrList == NULL)
        throwError();

    node_t* ptrCurrentNode = ptrList;

    while (ptrFunc(ptrCurrentNode) != stopCondition)
        ptrCurrentNode = ptrCurrentNode->ptrNext;

    return ptrCurrentNode;
}

node_t* ll_getPrevPtrByPos(lnkList_t ptrList, int nodePos) {

    nodePos--;

    //参数检查
    if (nodePos == 0)
        return (node_t*)ptrList;//返回头节点

    if (ptrList == NULL)
        throwError();

    int currentNodePos = 0;
    node_t* ptrCurrentNode = ptrList;

    while (currentNodePos != nodePos) {
        ptrCurrentNode = ptrCurrentNode->ptrNext;
        currentNodePos++;
    }

    if (currentNodePos > nodePos)
        throwError();

    return ptrCurrentNode;
}

node_t* ll_getPrevPtrByFunc(lnkList_t ptrList, char (*ptrFunc)(node_t* ptrNode), char stopCondition) {

    //参数检查
    if (ptrList == NULL)
        throwError();

    node_t* ptrPrevNode = ptrList;
    node_t* ptrCurrentNode = ptrList;
    int flagPrevNodeMove = 0;

    while (ptrFunc(ptrCurrentNode) != stopCondition) {

        ptrCurrentNode = ptrCurrentNode->ptrNext;
        if (flagPrevNodeMove != 0)
            ptrPrevNode = ptrPrevNode->ptrNext;

        flagPrevNodeMove = 1;

    }

    return ptrPrevNode;
}

node_t* ll_insertByNodeAfter(node_t* ptrNode) {

    //参数检查
    if (ptrNode == NULL)
        throwError();

    //新建
    node_t* ptrNewNode = (node_t*)calloc(1, sizeof(struct _linkList));

    if (ptrNewNode == NULL)
        throwError();

    //新的连后面
    ptrNewNode->ptrNext = ptrNode->ptrNext;

    //旧的连新的
    ptrNode->ptrNext = ptrNewNode;

    return ptrNewNode;
}

void ll_changeDataByPtr(node_t* ptrNode, void* ptrData) {

    //参数检查
    if (ptrNode == NULL)
        throwError();

    if (ptrNode->ptrData != NULL)
        free(ptrNode->ptrData);

    ptrNode->ptrData = ptrData;

}

void ll_deleteByNodeAfter(node_t* ptrNode) {

    //参数检查
    if (ptrNode == NULL)
        throwError();

    node_t* ptrNodeToBeDel = ptrNode->ptrNext;

    //待删除节点不存在
    if (ptrNodeToBeDel == NULL)
        return;

    //该节点连到下下节点，下节点删除
    ptrNode->ptrNext = ptrNode->ptrNext->ptrNext;

    free(ptrNodeToBeDel);
}