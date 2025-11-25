#ifndef _PROP_CONST_
#define _PROP_CONST_

#define WIN_PROP_NAME   "CVIWin"

extern PropertyHandleX WinProp;

struct tyInfo {
    int uiType;
    char *typeName;
    unsigned typeSize;
    unsigned typeUnit;
};
extern struct tyInfo TypeInfo[];


int GetTypeInfoIndex(int uiType);
extern void InitWindowPropInfo(void);

#endif
