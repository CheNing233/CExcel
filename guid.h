// @file guid.h
// @brief GUID相关

// @brief GUID转换到字符串
#define guid_toStr(destBuffer,bufferCnt,guid)\
            sprintf_s(\
                destBuffer,\
                bufferCnt,\
                "{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",\
                (guid).Data1,\
                (guid).Data2,\
                (guid).Data3,\
                (guid).Data4[1],\
                (guid).Data4[0],\
                (guid).Data4[7],\
                (guid).Data4[6],\
                (guid).Data4[5],\
                (guid).Data4[4],\
                (guid).Data4[3],\
                (guid).Data4[2]\
            )

// @brief 判断两个GUID是否相同
// @param guid1 第一个GUID
// @param guid2 第二个GUID
// @return 如果相同则返回1，否则返回0
extern unsigned char guid_isCmp(GUID guid1, GUID guid2);

// @brief 复制一个GUID到另一个GUID处
// @param destGuid 目标GUID
// @param originalGuid 被复制GUID
extern void guid_cpy(GUID* destGuid, GUID* originalGuid);
