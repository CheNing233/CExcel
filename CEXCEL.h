//C LIB
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <conio.h>

#define throwError() printf("\n * ERROR: %s:%d\n", __FILE__, __LINE__)

//USER LIB
#include "linkList.h"
#include "stack.h"
#include "guid.h"
#include "sort.h"

//CORE
#include "ui.h"
#include "file.h"

//WIDGET
#include "inputBox.h"
#include "table.h"
#include "topBar.h"

extern lnkList_t mainWidgetRegistry;