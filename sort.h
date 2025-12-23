// @file sort.h
// @brief 排序轮子

typedef struct _widgTable_sortStructure
{

    node_t* correspondingLnNode;
    int weight;

}widgTable_sortStructure_t;

extern void qs_toTable(
    widgTable_sortStructure_t* arr,
    int leftfirst,
    int rightlast,
    int sortMethod
);

extern void sortByQS(void* dataArr, char (*cmpFunc)(void* ptrData1, void* ptrData2));