// @file sort.c
// @brief 排序轮子

#include "CEXCEL.h"

inline void _swapToTable(widgTable_sortStructure_t* a, widgTable_sortStructure_t* b)
{
    widgTable_sortStructure_t tmp = { 0 };

    tmp.correspondingLnNode = a->correspondingLnNode;
    tmp.weight = a->weight;

    a->correspondingLnNode = b->correspondingLnNode;
    a->weight = b->weight;

    b->correspondingLnNode = tmp.correspondingLnNode;
    b->weight = tmp.weight;
}

/// @brief 递归快排（改）
/// @param leftfirst 左界(0)
/// @param rightlast 右界(lenth - 1)
void qs_toTable(widgTable_sortStructure_t* arr, int leftfirst, int rightlast, int sortMethod)
{
    if (rightlast <= leftfirst)
        return;

    //pivot == leftlimit
    int rightfirstpos = leftfirst + 1;
    for (int fastpos = rightfirstpos; fastpos <= rightlast; fastpos++)
    {
        if ((arr[fastpos]).weight < (arr[leftfirst]).weight && sortMethod == 1)
        {
            _swapToTable(&(arr[fastpos]), &(arr[rightfirstpos]));
            rightfirstpos++;
        }
        else if ((arr[fastpos]).weight > (arr[leftfirst]).weight && sortMethod == 2)
        {
            _swapToTable(&(arr[fastpos]), &(arr[rightfirstpos]));
            rightfirstpos++;
        }
    }
    _swapToTable(&(arr[leftfirst]), &(arr[rightfirstpos - 1]));

    int pivotnewpos = rightfirstpos - 1;

    qs_toTable(arr, leftfirst, pivotnewpos, sortMethod);
    qs_toTable(arr, pivotnewpos + 1, rightlast, sortMethod);
}



void sortByQS(void* dataArr, char (*cmpFunc)(void* ptrData1, void* ptrData2)) {

}