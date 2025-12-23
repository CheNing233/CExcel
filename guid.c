// @file guid.c
// @brief GUID相关

#include "CEXCEL.h"

unsigned char guid_isCmp(GUID guid1, GUID guid2) {
    unsigned char isCmp = 0;
    if (guid1.Data1 == guid2.Data1)
        isCmp++;
    if (guid1.Data2 == guid2.Data2)
        isCmp++;
    if (guid1.Data3 == guid2.Data3)
        isCmp++;
    if ((guid1.Data4)[0] == (guid2.Data4)[0])
        isCmp++;
    if ((guid1.Data4)[1] == (guid2.Data4)[1])
        isCmp++;
    if ((guid1.Data4)[2] == (guid2.Data4)[2])
        isCmp++;
    if ((guid1.Data4)[3] == (guid2.Data4)[3])
        isCmp++;
    if ((guid1.Data4)[4] == (guid2.Data4)[4])
        isCmp++;
    if ((guid1.Data4)[5] == (guid2.Data4)[5])
        isCmp++;
    if ((guid1.Data4)[6] == (guid2.Data4)[6])
        isCmp++;
    if ((guid1.Data4)[7] == (guid2.Data4)[7])
        isCmp++;
    if (isCmp == 11)
        return 1;
    else
        return 0;
    return 0;
}

void guid_cpy(GUID* destGuid, GUID* originalGuid) {
    (*destGuid).Data1 = (*originalGuid).Data1;
    (*destGuid).Data2 = (*originalGuid).Data2;
    (*destGuid).Data3 = (*originalGuid).Data3;
    ((*destGuid).Data4)[0] = ((*originalGuid).Data4)[0];
    ((*destGuid).Data4)[1] = ((*originalGuid).Data4)[1];
    ((*destGuid).Data4)[2] = ((*originalGuid).Data4)[2];
    ((*destGuid).Data4)[3] = ((*originalGuid).Data4)[3];
    ((*destGuid).Data4)[4] = ((*originalGuid).Data4)[4];
    ((*destGuid).Data4)[5] = ((*originalGuid).Data4)[5];
    ((*destGuid).Data4)[6] = ((*originalGuid).Data4)[6];
    ((*destGuid).Data4)[7] = ((*originalGuid).Data4)[7];
}