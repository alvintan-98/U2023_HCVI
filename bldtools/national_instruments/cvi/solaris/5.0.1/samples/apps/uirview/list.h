/*
 * Linked list header file
 */
typedef struct s_ListData {
    void *pHead;             /* pointer to head */
    void *pTail;             /* pointer to tail */
    int iPrevOffset;         /* offset from start to previous pointer */
    int iNextOffset;         /* offset from start to next pointer */
} LISTDATA;

/* 
 * Declaration of user functions
 */
void  FnListInit(LISTDATA *pLD, void *pSmplStart, 
        void *pSmplNext, void *pSmplPrev);
void *FnListHead(LISTDATA *pLD);
void *FnListTail(LISTDATA *pLD);
void *FnListNext(LISTDATA *pLD, void *pItem);
void *FnListPrev(LISTDATA *pLD, void *pItem);
void  FnListAddItem(LISTDATA *pLD, void *pItem);
void *FnListRemItem(LISTDATA *pLD, void *pItem); 
