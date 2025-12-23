// @file match.c
// @brief 字符串匹配轮子

#include "CEXCEL.h"

char* matchByKMP(char* str1, char* str2) {
    char* temp = NULL;
    temp = strstr(str1, str2);
    return temp;
}