// @file stack.c
// @brief 栈轮子

#include "CEXCEL.h"

void stk_ch_init(stack_ch_t** ptr2ptrStk, int stkSize)
{
    //参数检查
    if (ptr2ptrStk == NULL)
        throwError();

    //新建
    if ((*ptr2ptrStk) == NULL) {
        (*ptr2ptrStk) = (stack_ch_t*)calloc(1, sizeof(struct _chStack));
        if ((*ptr2ptrStk) == NULL)
            throwError();

        (*ptr2ptrStk)->ptrArr = calloc(stkSize, sizeof(char));
        if ((*ptr2ptrStk)->ptrArr == NULL)
            throwError();

        (*ptr2ptrStk)->arrPos = 0;
        (*ptr2ptrStk)->arrSize = stkSize;
    }

    //清空栈
    else {
        if ((*ptr2ptrStk)->ptrArr != NULL)
            free((*ptr2ptrStk)->ptrArr);

        free((*ptr2ptrStk));

        (*ptr2ptrStk) = NULL;

        //重建
        stk_ch_init(ptr2ptrStk, stkSize);
    }
}

int stk_ch_push(stack_ch_t* ptrStk, char ch)
{
    //参数检查
    if (ptrStk->ptrArr == NULL)
        throwError();

    if (ptrStk->arrPos >= ptrStk->arrSize)
        return EOF;

    (ptrStk->ptrArr)[ptrStk->arrPos] = ch;
    (ptrStk->arrPos)++;

    return ptrStk->arrPos;
}

char stk_ch_pop(stack_ch_t* ptrStk)
{
    //参数检查
    if (ptrStk->ptrArr == NULL)
        throwError();

    (ptrStk->arrPos)--;

    if (ptrStk->arrPos < 0) {
        ptrStk->arrPos = 0;
        return EOF;
    }

    int res = (ptrStk->ptrArr)[ptrStk->arrPos];

    (ptrStk->ptrArr)[ptrStk->arrPos] = 0;

    return res;
}

//void stk_init(stack_t** ptr2ptrStk, int cellCnt, int cellSize) {
//
//	//参数检查
//	if (ptr2ptrStk == NULL)
//		throwError();
//
//	//新建
//	if ((*ptr2ptrStk) == NULL) {
//		(*ptr2ptrStk) = (stack_t*)calloc(1, sizeof(struct _arrStack));
//		if ((*ptr2ptrStk) == NULL)
//			throwError();
//
//		(*ptr2ptrStk)->ptrArr = calloc(cellCnt, cellSize);
//		if ((*ptr2ptrStk)->ptrArr == NULL)
//			throwError();
//
//		(*ptr2ptrStk)->arrPos = 0;
//		(*ptr2ptrStk)->cellCnt = cellCnt;
//		(*ptr2ptrStk)->cellSize = cellSize;
//	}
//
//	//清空所有节点
//	else {
//		if ((*ptr2ptrStk)->ptrArr != NULL)
//			free((*ptr2ptrStk)->ptrArr);
//
//		free((*ptr2ptrStk));
//
//		(*ptr2ptrStk) = NULL;
//
//		//重建
//		stk_init(ptr2ptrStk, cellCnt, cellSize);
//	}
//}
//
//int stk_push(stack_t ptrStk, void* data) {
//
//	//参数检查
//	if (ptrStk.ptrArr == NULL)
//		throwError();
//
//	//ptrCurrentBytePos 当前字节位置
//	char* ptrCurrentBytePos = (char*)ptrStk.ptrArr + (ptrStk.arrPos * ptrStk.cellSize);
//
//	//分解数据
//	char datas[8] = {//将数据拆为8字节，多余的字节裁断舍弃
//		((char*)(&data))[0],
//		((char*)(&data))[1],
//		((char*)(&data))[2],
//		((char*)(&data))[3],
//		((char*)(&data))[4],
//		((char*)(&data))[5],
//		((char*)(&data))[6],
//		((char*)(&data))[7],
//	};
//
//	//压入数据
//	int bytesPress = 0;//已压入字节数
//	while (bytesPress != ptrStk.cellSize) {
//
//		(*ptrCurrentBytePos) = datas[bytesPress];//分字节压入栈中
//
//		ptrCurrentBytePos++;//栈指针下移
//
//		bytesPress++;//已压入字节数加一
//	}
//
//	if (bytesPress > ptrStk.cellSize || ptrStk.cellSize > 8)
//		throwError();
//
//	//调整位置记录
//	ptrStk.arrPos++;//栈位置加一
//
//	return ptrStk.arrPos;
//}
//
//void* stk_pop(stack_t ptrStk) {
//
//	//参数检查
//	if (ptrStk.ptrArr == NULL)
//		throwError();
//
//	//ptrCurrentBytePos 当前字节位置
//	ptrStk.arrPos--;
//	char* ptrCurrentBytePos = (char*)ptrStk.ptrArr + (ptrStk.arrPos * ptrStk.cellSize);
//
//	//要返回的数据，用8字节指针存储
//	void* resData = NULL;
//
//	//压入数据到resData
//	int bytesPress = 0;//已压入字节数
//	while (bytesPress != ptrStk.cellSize) {
//
//		((char*)&resData)[bytesPress] = *ptrCurrentBytePos;//分字节存到resData中
//
//		ptrCurrentBytePos++;//栈指针下移
//
//		bytesPress++;//已压入字节数加一
//	}
//
//	if (bytesPress > ptrStk.cellSize || ptrStk.cellSize > 8)
//		throwError();
//
//	return resData;
//}