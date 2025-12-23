// @file fileCtrl.c
// @brief 文件控制方法

#include "CEXCEL.h"

// @brief 存储空间合法检查
// @param ptrStorageSpace 目标存储空间（文件内）
// @return 如果合法则返回原指针，不合法则自动寻找一片合法存储空间并返回其文件内指针，如果均失败则返回NULL
void* _storageSpaceLegalityCheck(void* ptrStorageSpace) {

    return NULL;
}

FILE* fInit(const char* fileName) {

    return NULL;
}

void* fCalloc(FILE* ptrFile, int size) {

    return NULL;
}

void fFree(FILE* ptrFile, void* ptrFileStorageSpace) {

    
}

int fMemToFile(void* ptrOrigMemStorageSpace, int size, FILE* ptrFile, void* ptrTargFileStorageSpace) {

    return 0;
}

int fFileToMem(FILE* ptrFile, void* ptrOrigFileStorageSpace, int size, void* ptrTargMemStorageSpace) {

    return 0;
}