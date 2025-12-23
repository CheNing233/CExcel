// @file Widget/table.c
// @brief 表格组件

#include "CEXCEL.h"

// @brief 大字字模
char const _widgTable_typeFace[4][5] = {
    {0x3f, 0x40, 0x40, 0x40, 0x3f},  // C
    {0x7f, 0x40, 0x7f, 0x40, 0x7f},  // E
    {0x40, 0x40, 0x40, 0x40, 0x7e},  // L
    {0x41, 0x22, 0x14, 0x22, 0x41}   // X
};

void _widgTable_drawTableTitle(widgetProp_t* ptrThis) {

    putchar('\n');

    char guidBuffer[64] = { 0 };

    guid_toStr(guidBuffer, 64, ptrThis->widgetID);

    printf(" * 表%s\n", guidBuffer);

    for (int i = 0; i < 72; i++)
        if (i % 2 == 0)
            putchar('-');
        else
            putchar(' ');

    putchar('\n');

}

// @brief 绘制表格头部
void _widgTable_drawColumnHeaders(widgetProp_t* ptrThis) {

    node_t* ptrCurrentColNode = NULL;

    int lineNumberDigits = 0;

    //判断行数位数
    for (int i = ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines; i > 0; i /= 10)
        lineNumberDigits++;
    if (lineNumberDigits == 0)
        lineNumberDigits++;

    strictPrint(NULL, lineNumberDigits, 0);
    putchar('|');

    char guidBuf[64] = { 0 };

    for (int row = 1; row <= ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalColumns; row++)
    {
        ptrCurrentColNode = ll_getPtrByPos(((widgTable_cfg_t*)(ptrThis->text))->ptrColList, row);

        if (ptrCurrentColNode == NULL)
            break;
        else {

            guid_toStr(
                guidBuf,
                64,
                ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
            );

            strictPrint(
                guidBuf,
                ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnWidth,
                0
            );
        }
        putchar('|');
    }

    //尾线
    putchar('\n');
    for (int i = 0; i < 72; i++)
        if (i % 2 == 0)
            putchar('-');
        else
            putchar(' ');
    putchar('\n');

}

// @brief 绘制表格主体
void _widgTable_drawTableBody(widgetProp_t* ptrThis) {

    lnkList_t colList = ((widgTable_cfg_t*)ptrThis->text)->ptrColList;
    lnkList_t lnList = ((widgTable_cfg_t*)ptrThis->text)->ptrLnList;

    int currentTotalLines = ((widgTable_cfg_t*)ptrThis->text)->_currentTotalLines;
    int currentStartLine = ((widgTable_cfg_t*)ptrThis->text)->_currentStartLine;

    int currentTotalColumns = ((widgTable_cfg_t*)ptrThis->text)->_currentTotalColumns;
    int currentStartColumn = ((widgTable_cfg_t*)ptrThis->text)->_currentStartColumn;

    int highLightX = ((widgTable_cfg_t*)ptrThis->text)->highLightX;
    int highLightY = ((widgTable_cfg_t*)ptrThis->text)->highLightY;

    int lnPerPage = ((widgTable_cfg_t*)ptrThis->text)->linesPerPage;

    node_t* ptrLnNode = NULL;
    node_t* ptrColNode = NULL;
    node_t* ptrCellNode = NULL;

    int lineNumberDigits = 0;

    //判断行数位数
    for (int i = ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines; i > 0; i /= 10)
        lineNumberDigits++;
    if (lineNumberDigits == 0)
        lineNumberDigits++;

    //绘制数据行
    for (int ln = currentStartLine; ln < currentStartLine + lnPerPage; ln++)
    {
        //获取行指针
        ptrLnNode = ll_getPtrByPos(lnList, ln);
        if (ptrLnNode == NULL)
            break;

        //隐藏就跳过
        if (((widgTable_node_ln_t*)ptrLnNode->ptrData)->whetherToHide == 1)
            continue;

        //创建行号缓存
        char* lineNumberStrBuf = calloc((size_t)lineNumberDigits + 1, sizeof(char));
        if (lineNumberStrBuf == NULL)
            throwError();

        //转换并写出行号
        _itoa_s(ln, lineNumberStrBuf, (size_t)lineNumberDigits + 1, 10);
        strictPrint(lineNumberStrBuf, lineNumberDigits, 0);

        free(lineNumberStrBuf);

        //输出数据列
        putchar('|');
        for (int col = currentStartColumn; col <= currentTotalColumns; col++) {

            //获取列信息
            ptrColNode = ll_getPtrByPos(colList, col);

            //获取数据节点
            ptrCellNode = ((widgTable_node_ln_t*)ptrLnNode->ptrData)->ptrDataList;

            for (int i = 0; i < currentTotalColumns; i++)
            {
                //数据节点为空
                if (ptrCellNode == NULL) {

                    //高亮判断
                    if (ln == highLightY && col == highLightX)
                        printf("%s", VT100_SET_HIGHLIGHT);

                    //输出空单元格
                    strictPrint(
                        NULL,
                        ((widgTable_node_col_t*)ptrColNode->ptrData)->columnWidth,
                        0
                    );

                    //重置样式
                    printf("%s", VT100_DISABLE_ALL);

                    break;
                }

                //匹配列的GUID和单元格的GUID
                if (
                    guid_isCmp(
                        ((widgTable_node_cell_t*)ptrCellNode->ptrData)->columnGUID,
                        ((widgTable_node_col_t*)ptrColNode->ptrData)->columnGUID
                    ) == 1) {

                    //高亮判断
                    if (ln == highLightY && col == highLightX)
                        printf("%s", VT100_SET_HIGHLIGHT);

                    //输出单元格
                    strictPrint(
                        ((widgTable_node_cell_t*)ptrCellNode->ptrData)->cellData,
                        ((widgTable_node_col_t*)ptrColNode->ptrData)->columnWidth,
                        0
                    );

                    //重置样式
                    printf("%s", VT100_DISABLE_ALL);

                    break;
                }
                else
                {
                    //没有对应，继续寻找对应数据
                    ptrCellNode = ptrCellNode->ptrNext;

                }
            }
            putchar('|');
        }
        putchar('\n');
    }

    if (((widgTable_cfg_t*)ptrThis->text)->tableStatus == _widgTable_tableStatus_sort) {

        printf(" * 表{排序结果}\n");

        lnList = ((widgTable_cfg_t*)ptrThis->text)->ptrSecondList;


        //绘制数据行
        for (int ln = currentStartLine; ln < currentStartLine + lnPerPage; ln++)
        {
            //获取行指针
            ptrLnNode = ll_getPtrByPos(lnList, ln);
            if (ptrLnNode == NULL)
                break;

            //隐藏就跳过
            if (((widgTable_node_ln_t*)ptrLnNode->ptrData)->whetherToHide == 1)
                continue;

            //创建行号缓存
            char* lineNumberStrBuf = calloc((size_t)lineNumberDigits + 1, sizeof(char));
            if (lineNumberStrBuf == NULL)
                throwError();

            //转换并写出行号
            _itoa_s(ln, lineNumberStrBuf, (size_t)lineNumberDigits + 1, 10);
            strictPrint(lineNumberStrBuf, lineNumberDigits, 0);

            free(lineNumberStrBuf);

            //输出数据列
            putchar('|');
            for (int col = currentStartColumn; col <= currentTotalColumns; col++) {

                //获取列信息
                ptrColNode = ll_getPtrByPos(colList, col);

                //获取数据节点
                ptrCellNode = ((widgTable_node_ln_t*)ptrLnNode->ptrData)->ptrDataList;

                for (int i = 0; i < currentTotalColumns; i++)
                {
                    //数据节点为空
                    if (ptrCellNode == NULL) {

                        //高亮判断
                        if (ln == highLightY && col == highLightX)
                            printf("%s", VT100_SET_HIGHLIGHT);

                        //输出空单元格
                        strictPrint(
                            NULL,
                            ((widgTable_node_col_t*)ptrColNode->ptrData)->columnWidth,
                            0
                        );

                        //重置样式
                        printf("%s", VT100_DISABLE_ALL);

                        break;
                    }

                    //匹配列的GUID和单元格的GUID
                    if (
                        guid_isCmp(
                            ((widgTable_node_cell_t*)ptrCellNode->ptrData)->columnGUID,
                            ((widgTable_node_col_t*)ptrColNode->ptrData)->columnGUID
                        ) == 1) {

                        //高亮判断
                        if (ln == highLightY && col == highLightX)
                            printf("%s", VT100_SET_HIGHLIGHT);

                        //输出单元格
                        strictPrint(
                            ((widgTable_node_cell_t*)ptrCellNode->ptrData)->cellData,
                            ((widgTable_node_col_t*)ptrColNode->ptrData)->columnWidth,
                            0
                        );

                        //重置样式
                        printf("%s", VT100_DISABLE_ALL);

                        break;
                    }
                    else
                    {
                        //没有对应，继续寻找对应数据
                        ptrCellNode = ptrCellNode->ptrNext;

                    }
                }
                putchar('|');
            }
            putchar('\n');
        }


    }

    //尾线
    for (int i = 0; i < 72; i++)
        if (i % 2 == 0)
            putchar('-');
        else
            putchar(' ');
    putchar('\n');

}

// @brief 绘制大字标题
void _widgTable_drawLargeTitle() {

    putchar('\n'); putchar('\n');

    for (int y = 0; y < 5; y++)//绘制5行
    {
        printf("       ");
        for (int i = 0, ch = 0; i < 6; i++)//绘制每个字符的一行
        {
            switch (i)
            {
            case 0: ch = 0; break;//C
            case 1: ch = 1; break;//E
            case 2: ch = 3; break;//X
            case 3: ch = 0; break;//C
            case 4: ch = 1; break;//E
            case 5: ch = 2; break;//L
            }
            for (int x = 0; x < 8; x++) {//绘制单个字符的一行
                putchar(
                    (_widgTable_typeFace[ch][y] & (0x80 >> x)) ? '/' : ' '
                );
            }
            printf("  ");
        }
        putchar('\n');
    }

    putchar('\n'); putchar('\n');
    //尾线
    for (int i = 0; i < 72; i++)
        if (i % 2 == 0)
            putchar('-');
        else
            putchar(' ');
    putchar('\n');

}

// @brief 绘制表格脚注
void _widgTable_drawFooter(widgetProp_t* ptrThis) {

    printf(

        " * "

        "选中（列：%d，行：%d）| "

        "总数（列：%d，行：%d）| "

        "单页显示：%d（条）数据"

        ,

        ((widgTable_cfg_t*)(ptrThis->text))->highLightY,
        ((widgTable_cfg_t*)(ptrThis->text))->highLightX,

        ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalColumns,
        ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines,

        ((widgTable_cfg_t*)(ptrThis->text))->linesPerPage
    );

}

void _widgTable_addNewColumn(widgetProp_t* ptrThis, int insertPos) {

    //新建列节点
    node_t* ptrNewNode =
        ll_insertByNodeAfter(
            ll_getPtrByPos(
                (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrColList,
                insertPos
            )
        );

    //创建列信息表
    ptrNewNode->ptrData = calloc(1, sizeof(struct _widgTable_node_col));
    if (ptrNewNode->ptrData == NULL)
        throwError();

    //写入列GUID
    if (CoCreateGuid(
        &(((widgTable_node_col_t*)ptrNewNode->ptrData)->columnGUID)
    ) != S_OK)
        throwError();

    //写入名称
    ((widgTable_node_col_t*)ptrNewNode->ptrData)->columnName = "New column";

    //写入列宽
    ((widgTable_node_col_t*)ptrNewNode->ptrData)->columnWidth = ((widgTable_cfg_t*)ptrThis->text)->defaultColumnWidth;

    //总数增加
    ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalColumns++;
}

void _widgTable_addNewLine(widgetProp_t* ptrThis, int insertPos) {

    node_t* ptrNewNode =
        ll_insertByNodeAfter(
            ll_getPtrByPos(
                (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList,
                insertPos
            )
        );

    //创建行信息表
    ptrNewNode->ptrData = calloc(1, sizeof(struct _widgTable_node_ln));
    if (ptrNewNode->ptrData == NULL)
        throwError();

    //创建行GUID
    if (CoCreateGuid(&(((widgTable_node_ln_t*)ptrNewNode->ptrData)->lnGUID)) != S_OK)
        throwError();

    //总数增加
    ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines++;
}

void _widgTable_addNewCell(widgetProp_t* ptrThis, int lnPos, int colPos, char* destStr) {

    node_t* ptrCurrentColNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrColList,
        colPos
    );

    node_t* ptrCurrentLnNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList,
        lnPos
    );

    if (ptrCurrentLnNode == NULL)
        throwError();

    node_t* ptrCurrentCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;
    node_t* ptrPrevCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

    //遍历
    int i = 0;
    for (; ptrCurrentCellNode != NULL; i++) {

        if (
            guid_isCmp(
                ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->columnGUID,
                ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
            ) == 1
            )
            break;

        if (i > 0)
            ptrPrevCellNode = ptrPrevCellNode->ptrNext;
        ptrCurrentCellNode = ptrCurrentCellNode->ptrNext;
    }
    if (i == 0) {

        if (ptrPrevCellNode != NULL) {

            node_t* ptrNextList = ptrPrevCellNode->ptrNext;

            free(((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList);

            ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList = ptrNextList;

        }

    }
    else {

        //删除旧节点
        if (ptrPrevCellNode != NULL)
            if (ptrPrevCellNode->ptrNext != NULL) {

                if (((widgTable_node_cell_t*)ptrPrevCellNode->ptrNext->ptrData)->cellData != NULL)
                    free(((widgTable_node_cell_t*)ptrPrevCellNode->ptrNext->ptrData)->cellData);

                if (ptrPrevCellNode->ptrNext->ptrData != NULL)
                    free(ptrPrevCellNode->ptrNext->ptrData);

                node_t* ptrNextList = ptrPrevCellNode->ptrNext->ptrNext;

                free(ptrPrevCellNode->ptrNext);

                ptrPrevCellNode->ptrNext = ptrNextList;
            }

    }
    //新建数据节点
    node_t* ptrNewNode = (node_t*)calloc(1, sizeof(struct _linkList));

    if (ptrNewNode == NULL)
        throwError();

    //创建数据信息表
    ptrNewNode->ptrData = calloc(1, sizeof(struct _widgTable_node_cell));
    if (ptrNewNode->ptrData == NULL)
        throwError();

    //写入对应列GUID
    guid_cpy(
        &((widgTable_node_cell_t*)ptrNewNode->ptrData)->columnGUID,
        &((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
    );

    //写入数据
    ((widgTable_node_cell_t*)ptrNewNode->ptrData)->cellData = destStr;


    //新的连头后面
    if (((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList != NULL)
        ptrNewNode->ptrNext = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

    //头连新的
    ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList = ptrNewNode;
}

void _widgTable_deleteCell(widgetProp_t* ptrThis, int lnPos, int colPos) {

    node_t* ptrCurrentColNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrColList,
        colPos
    );

    node_t* ptrCurrentLnNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList,
        lnPos
    );

    node_t* ptrCurrentCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;
    node_t* ptrPrevCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

    //遍历
    int i = 0;
    for (; ptrCurrentCellNode != NULL; i++) {

        if (
            guid_isCmp(
                ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->columnGUID,
                ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
            ) == 1
            )
            break;

        if (i > 0)
            ptrPrevCellNode = ptrPrevCellNode->ptrNext;
        ptrCurrentCellNode = ptrCurrentCellNode->ptrNext;
    }

    if (i == 0) {

        if (ptrPrevCellNode != NULL) {

            node_t* ptrNextList = ptrPrevCellNode->ptrNext;

            free(((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList);

            ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList = ptrNextList;

        }

    }
    else {

        //删除旧节点
        if (ptrPrevCellNode != NULL)
            if (ptrPrevCellNode->ptrNext != NULL) {

                if (((widgTable_node_cell_t*)ptrPrevCellNode->ptrNext->ptrData)->cellData != NULL)
                    free(((widgTable_node_cell_t*)ptrPrevCellNode->ptrNext->ptrData)->cellData);

                if (ptrPrevCellNode->ptrNext->ptrData != NULL)
                    free(ptrPrevCellNode->ptrNext->ptrData);

                node_t* ptrNextList = ptrPrevCellNode->ptrNext->ptrNext;

                free(ptrPrevCellNode->ptrNext);

                ptrPrevCellNode->ptrNext = ptrNextList;
            }
    }
}

void _widgTable_hideUnrelatedLinesByStr(widgetProp_t* ptrThis, char* stringToMatch) {

    node_t* ptrCurrentLnNode = (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList->ptrNext;

    node_t* ptrCurrentCellNode = NULL;

    int validDataItems = 0;

    for (int y = 0; ptrCurrentLnNode != NULL; y++)
    {
        //获取数据头
        ptrCurrentCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

        while (ptrCurrentCellNode != NULL) {

            //如果查找到
            if (
                strstr(
                    ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->cellData,
                    stringToMatch
                ) != NULL
                )
            {
                validDataItems++;

                break;
            }

            ptrCurrentCellNode = ptrCurrentCellNode->ptrNext;

        }

        if (validDataItems == 0)
            ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->whetherToHide = 1;
        else
            ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->whetherToHide = 0;

        validDataItems = 0;

        ptrCurrentLnNode = ptrCurrentLnNode->ptrNext;

    }

    ((widgTable_cfg_t*)(ptrThis->text))->tableStatus = _widgTable_tableStatus_query;
}

inline void widgTable_showAllItems(widgetProp_t* ptrThis) {

    node_t* ptrCurrentLnNode = (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList->ptrNext;

    while (ptrCurrentLnNode != NULL)
    {

        ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->whetherToHide = 0;

        ptrCurrentLnNode = ptrCurrentLnNode->ptrNext;

    }

}

node_t* _widgTable_searchCellByPos(widgetProp_t* ptrThis, int lnPos, int colPos) {

    node_t* ptrCurrentColNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrColList,
        colPos
    );

    node_t* ptrCurrentLnNode = ll_getPtrByPos(
        (lnkList_t)((widgTable_cfg_t*)(ptrThis->text))->ptrLnList,
        lnPos
    );

    node_t* ptrCurrentCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

    while (ptrCurrentCellNode != NULL) {

        if (
            guid_isCmp(
                ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->columnGUID,
                ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
            ) == 1
            )
            break;

        ptrCurrentCellNode = ptrCurrentCellNode->ptrNext;
    }

    return ptrCurrentCellNode;
}

void widgTable_sortToSecList(widgetProp_t* ptrThis, int referenceColumn, int sortMethod) {

    widgTable_cfg_t* tableCfg = ((widgTable_cfg_t*)ptrThis->text);

    widgTable_sortStructure_t* ptrSortArr = calloc(
        tableCfg->_currentTotalLines,
        sizeof(struct _widgTable_sortStructure)
    );
    if (ptrSortArr == NULL)
        throwError();

    node_t* ptrCurrentColNode = ll_getPtrByPos(tableCfg->ptrColList, referenceColumn);
    node_t* ptrCurrentLnNode = tableCfg->ptrLnList->ptrNext;
    node_t* ptrCurrentCellNode = NULL;

    tableCfg->tableStatus = _widgTable_tableStatus_sort;

    //载入数据到排序专用结构体
    for (int y = 0; ptrCurrentLnNode != NULL && y < tableCfg->_currentTotalLines; y++) {

        //获取数据头
        ptrCurrentCellNode = ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList;

        while (ptrCurrentCellNode != NULL) {

            //匹配列成功
            if (
                guid_isCmp(
                    ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->columnGUID,
                    ((widgTable_node_col_t*)ptrCurrentColNode->ptrData)->columnGUID
                ) == 1
                )
            {
                (ptrSortArr[y]).weight = ((widgTable_node_cell_t*)ptrCurrentCellNode->ptrData)->cellData[0];
                break;
            }




            ptrCurrentCellNode = ptrCurrentCellNode->ptrNext;

        }

        if ((ptrSortArr[y]).weight == 0)
            (ptrSortArr[y]).weight = 126;

        (ptrSortArr[y]).correspondingLnNode = ptrCurrentLnNode;

        ptrCurrentLnNode = ptrCurrentLnNode->ptrNext;

    }

    //排序
    qs_toTable(ptrSortArr, 0, tableCfg->_currentTotalLines - 1, sortMethod);

    //创建副表
    ll_initList(&(tableCfg->ptrSecondList));

    ptrCurrentLnNode = tableCfg->ptrSecondList;



    for (int y = 0; y < tableCfg->_currentTotalLines; y++) {

        ptrCurrentLnNode = ll_insertByNodeAfter(ptrCurrentLnNode);

        //创建行信息表
        ptrCurrentLnNode->ptrData = calloc(1, sizeof(struct _widgTable_node_ln));
        if (ptrCurrentLnNode->ptrData == NULL)
            throwError();

        ((widgTable_node_ln_t*)ptrCurrentLnNode->ptrData)->ptrDataList
            =
            ((widgTable_node_ln_t*)((ptrSortArr[y]).correspondingLnNode->ptrData))->ptrDataList;

    }

}

void widgTable_constructor(widgetProp_t* ptrThis, void* additionalParameters) {
    ptrThis->drawMethod = &widgTable_draw;
    ptrThis->getFocus = &widgTable_GetFocus;
    ptrThis->loseFocus = &widgTable_loseFocus;
    ptrThis->getKeyGlobal = &widgTable_getKeyGlobal;
    ptrThis->getKey = &widgTable_getKey;

    ptrThis->text = calloc(1, sizeof(struct _widgTable_cfg));
    if (ptrThis->text == NULL)
        throwError();

    ((widgTable_cfg_t*)(ptrThis->text))->defaultColumnWidth = 16;
    ((widgTable_cfg_t*)(ptrThis->text))->highLightX = 1;
    ((widgTable_cfg_t*)(ptrThis->text))->highLightY = 1;
    ((widgTable_cfg_t*)(ptrThis->text))->linesPerPage = 10;
    ((widgTable_cfg_t*)(ptrThis->text))->_currentStartColumn = 1;
    ((widgTable_cfg_t*)(ptrThis->text))->_currentStartLine = 1;
    ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalColumns = 0;
    ((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines = 0;

    //初始化行表
    ((widgTable_cfg_t*)(ptrThis->text))->ptrLnList = calloc(1, sizeof(struct _linkList));

    if (((widgTable_cfg_t*)(ptrThis->text))->ptrLnList == NULL)
        throwError();

    ((lnkList_t)(((widgTable_cfg_t*)(ptrThis->text))->ptrLnList)->ptrNext) = NULL;

    //创建GUID
    GUID* ptrNewGUID = (GUID*)calloc(1, sizeof(struct _GUID));
    if (ptrNewGUID == NULL)
        throwError();

    if (CoCreateGuid(ptrNewGUID) != S_OK)
        throwError();

    (GUID*)(
        (lnkList_t)(
            (widgTable_cfg_t*)ptrThis->text
            )->ptrLnList
        )->ptrData = ptrNewGUID;


    //初始化列表
    ((widgTable_cfg_t*)(ptrThis->text))->ptrColList = calloc(1, sizeof(struct _linkList));

    if (((widgTable_cfg_t*)(ptrThis->text))->ptrColList == NULL)
        throwError();

    ((lnkList_t)(((widgTable_cfg_t*)(ptrThis->text))->ptrColList)->ptrNext) = NULL;

    //创建GUID
    ptrNewGUID = (GUID*)calloc(1, sizeof(struct _GUID));
    if (ptrNewGUID == NULL)
        throwError();

    if (CoCreateGuid(ptrNewGUID) != S_OK)
        throwError();

    (GUID*)(
        (lnkList_t)(
            (widgTable_cfg_t*)ptrThis->text
            )->ptrColList
        )->ptrData = ptrNewGUID;

}

unsigned char widgTable_draw(widgetProp_t* ptrThis) {

    _widgTable_drawTableTitle(ptrThis);

    if (((widgTable_cfg_t*)(ptrThis->text))->_currentTotalLines != 0) {
        _widgTable_drawColumnHeaders(ptrThis);
        _widgTable_drawTableBody(ptrThis);
    }

    else {
        _widgTable_drawLargeTitle();
    }

    _widgTable_drawFooter(ptrThis);

    return 0;
}

void widgTable_isRefresh(widgetProp_t* ptrThis) {

}

void widgTable_GetFocus(widgetProp_t* ptrThis) {

}

void widgTable_loseFocus(widgetProp_t* ptrThis) {

}

char widgTable_getKey(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey) {

    if (LSBKey == 'e' || LSBKey == 'E') {
        char* userInputBuffer = calloc(64, sizeof(char));
        if (userInputBuffer == NULL)
            throwError();

        putchar('\n');

        printf(" * 请输入该单元格的内容：");

        rewind(stdin);

        gets_s(userInputBuffer, 60);

        rewind(stdin);

        printf(" * 请输入（Y/y）以确认“编辑单元格”，否则取消此操作：");

        int operationJudgment = getchar();

        if (operationJudgment == 'Y' || operationJudgment == 'y')
            _widgTable_addNewCell(
                ptrThis,
                ((widgTable_cfg_t*)ptrThis->text)->highLightY,
                ((widgTable_cfg_t*)ptrThis->text)->highLightX,
                userInputBuffer
            );
        else
            free(userInputBuffer);
    }

    //Ctrl + F
    if (LSBKey == 6) {
        char* userInputBuffer = calloc(64, sizeof(char));
        if (userInputBuffer == NULL)
            throwError();

        putchar('\n');

        printf(" * 请待查找的内容：");

        rewind(stdin);

        gets_s(userInputBuffer, 60);

        rewind(stdin);

        printf(" * 请输入（Y/y）以确认“快速查找”，否则取消此操作，您稍后可以按【ESC】以取消查询状态：");

        int operationJudgment = getchar();

        if (operationJudgment == 'Y' || operationJudgment == 'y')
            _widgTable_hideUnrelatedLinesByStr(
                ptrThis,
                userInputBuffer
            );

        free(userInputBuffer);

    }

    //Ctrl + S
    if (LSBKey == 19) {

        putchar('\n');

        printf(" * 请输入排序方法（0.取消  1.首字母顺序 A ~ Z  2.首字母倒序 Z ~ A）：");

        int sortMethod = 0;

        scanf_s("%d", &sortMethod);

        rewind(stdin);

        if (sortMethod == 0)
            return 0;

        printf(" * 请输入参考列（将用该列的数据进行排序，输入 “0” 取消）：");

        int referenceColumn = 0;

        scanf_s("%d", &referenceColumn);

        rewind(stdin);

        if (referenceColumn == 0)
            return 0;

        printf(" * 请输入（Y/y）以确认“快速排序”，您稍后可以按【Enter】确认结果，按【Esc】丢弃结果：");

        int operationJudgment = getchar();

        if (operationJudgment == 'Y' || operationJudgment == 'y')
            widgTable_sortToSecList(
                ptrThis,
                referenceColumn,
                sortMethod
            );

    }

    if (LSBKey == 224) {

        if (MSBKey == 83) {//delete

            putchar('\n');

            rewind(stdin);

            printf(" * 请输入（Y/y）以确认“删除”，否则取消此操作：");

            int operationJudgment = getchar();

            if (operationJudgment == 'Y' || operationJudgment == 'y')
                _widgTable_deleteCell(
                    ptrThis,
                    ((widgTable_cfg_t*)ptrThis->text)->highLightY,
                    ((widgTable_cfg_t*)ptrThis->text)->highLightX
                );

        }

        if (MSBKey == 72) {//up
            if (((widgTable_cfg_t*)ptrThis->text)->highLightY - 1 > 0)
                ((widgTable_cfg_t*)ptrThis->text)->highLightY--;
        }
        else if (MSBKey == 75) {//left
            if (((widgTable_cfg_t*)ptrThis->text)->highLightX - 1 > 0)
                ((widgTable_cfg_t*)ptrThis->text)->highLightX--;
        }
        else if (MSBKey == 77) {//right
            if (((widgTable_cfg_t*)ptrThis->text)->highLightX + 1 <= ((widgTable_cfg_t*)ptrThis->text)->_currentTotalColumns)
                ((widgTable_cfg_t*)ptrThis->text)->highLightX++;
        }
        else if (MSBKey == 80) {//down
            if (((widgTable_cfg_t*)ptrThis->text)->highLightY + 1 <= ((widgTable_cfg_t*)ptrThis->text)->_currentTotalLines)
                ((widgTable_cfg_t*)ptrThis->text)->highLightY++;
        }

        if (MSBKey == 141 || MSBKey == -115) {//ctrl+up

            _widgTable_addNewLine(ptrThis, ((widgTable_cfg_t*)ptrThis->text)->highLightY - 1);

        }
        else if (MSBKey == 145 || MSBKey == -111) {//ctrl+down

            _widgTable_addNewLine(ptrThis, ((widgTable_cfg_t*)ptrThis->text)->highLightY);

        }
        else if (MSBKey == 115) {//ctrl+left

            _widgTable_addNewColumn(ptrThis, ((widgTable_cfg_t*)ptrThis->text)->highLightX - 1);

        }
        else if (MSBKey == 116) {//ctrl+right

            _widgTable_addNewColumn(ptrThis, ((widgTable_cfg_t*)ptrThis->text)->highLightX);

        }
    }

    return 0;
}

char widgTable_getKeyGlobal(widgetProp_t* ptrThis, short LSBKey, short MSBKey, short ALTKey) {

    //ESC
    if (LSBKey == VK_ESCAPE) {

        if (((widgTable_cfg_t*)(ptrThis->text))->tableStatus == _widgTable_tableStatus_query) {

            widgTable_showAllItems(ptrThis);
            ((widgTable_cfg_t*)(ptrThis->text))->tableStatus = _widgTable_tableStatus_default;

        }

        if (((widgTable_cfg_t*)(ptrThis->text))->tableStatus == _widgTable_tableStatus_sort) {
            ((widgTable_cfg_t*)(ptrThis->text))->tableStatus = _widgTable_tableStatus_default;
        }

    }

    if (LSBKey == 13) {

        if (((widgTable_cfg_t*)(ptrThis->text))->tableStatus == _widgTable_tableStatus_sort) {

            lnkList_t tmpPtrList = ((widgTable_cfg_t*)(ptrThis->text))->ptrLnList->ptrNext;

            ((widgTable_cfg_t*)(ptrThis->text))->ptrLnList->ptrNext = ((widgTable_cfg_t*)(ptrThis->text))->ptrSecondList->ptrNext;

            ((widgTable_cfg_t*)(ptrThis->text))->ptrSecondList->ptrNext = tmpPtrList;

            ((widgTable_cfg_t*)(ptrThis->text))->tableStatus = _widgTable_tableStatus_default;
        }

    }

    return 0;
}
