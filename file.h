// @file fileCtrl.h
// @brief 文件控制方法

// @brief 初始化一个文件
// @param fileName 要打开的文件名（当前目录下）
// @return 返回打开的文件指针
FILE* fInit(const char* fileName);

// @brief 向目标文件申请一片存储空间
// @param ptrFile 文件指针
// @param size 要申请的存储空间大小，单位字节（Bytes）
// @return 返回一个可用的文件内指针
void* fCalloc(FILE* ptrFile, int size);

// @brief 向目标文件释放一片存储空间
// @param ptrFile 文件指针
// @param ptrTargFileStorageSpace 指向 文件内一片存储空间 的 文件内指针
void fFree(FILE* ptrFile, void* ptrFileStorageSpace);

// @brief 将一片内存的存储空间中的数据，复制到文件的一片存储空间中
// @param ptrOrigMemStorageSpace 原内存存储空间的指针
// @param size 存储空间大小
// @param ptrFile 文件指针
// @param ptrTargFileStorageSpace 指向 文件内一片存储空间 的 文件内指针
// @return 成功返回复制的存储空间大小，失败返回EOF
int fMemToFile(void* ptrOrigMemStorageSpace, int size, FILE* ptrFile, void* ptrTargFileStorageSpace);

// @brief 将一片文件中的存储空间中的数据，复制到内存的一片存储空间中
// @param ptrFile 文件指针
// @param ptrOrigFileStorageSpace 原 文件存储空间 的 文件内指针
// @param size 存储空间大小
// @param ptrTargMemStorageSpace 目标 内存存储空间 指针
// @return 成功返回复制的存储空间大小，失败返回EOF
int fFileToMem(FILE* ptrFile, void* ptrOrigFileStorageSpace, int size, void* ptrTargMemStorageSpace);
