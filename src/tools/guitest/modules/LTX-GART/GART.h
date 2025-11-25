/* LTX::GART ($Id: GUITest.h,v 1.10 2003/12/07 15:46:31 ctrondlp Exp $)
 */
#ifndef GUITest_h
#define GUITest_h


#ifndef BOOL
#define BOOL int
#endif
#ifndef UINT
#define UINT unsigned int
#endif
#ifndef ULONG
#define ULONG unsigned long
#endif

#define NUL '\0'

typedef struct WindowTable {
	Window *Ids;
	UINT NVals;
	UINT Max;
} WindowTable;


#endif /* #ifndef GART_h */

