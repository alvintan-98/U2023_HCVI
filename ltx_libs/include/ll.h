/* ll.h - macros for manipulating linked lists
 */
/* 
 *          Copyright 1987, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  96-07-02    bobg    SPR 6863 - Added ll_inlist (needed in "cmanag.cxx").
 *  11-11-91    FLB     Added LL_CMP_FCT_PTR and its usage.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-05-91    Eugene  - Modified for ansi c and c++
 *  04-06-88    Dick    - added LL_ADD_HEAD_WTAIL, LL_REMOVE_WTAIL
 *  02-03-88    Dick    - moved LL_LINK to here from ll.c
 *  10-28-87    Dick    - original
 */

#ifndef LL_H 
#define LL_H 
#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* Singularly Linked Lists */
        
typedef struct ll_link  LL_LINK;
struct ll_link
    {
    LL_LINK     *next;
    }; 

typedef BOOL (*LL_CMP_FCT_PTR)
    (
    LL_LINK *left,
    LL_LINK *right
    );

/*-h- VOID LL_ADD_HEAD (list, item) 
 * 
 *      ANY_LIST    *list   - pointer to the first element in the list 
 *      ANY_LIST    *item   - element to add to the list 
 * 
 *      Adds the specified element to the beginning of a singularly linked 
 *      list. The pointer to the next element must be named 'next'.  
 */

#define LL_ADD_HEAD(list, item) \
\
    { \
    item->next = list; \
    list = item; \
    }
  
/*-h- VOID LL_ADD_HEAD_WTAIL (list, tail, item) 
 * 
 *      ANY_LIST    *list   - pointer to the first element in the list 
 *      ANY_LIST    *tail   - pointer to the last element in  the list 
 *      ANY_LIST    *item   - element to add to the list 
 * 
 *      Adds the specified element to the beginning of a singularly linked 
 *      list with a tail pointer. The pointer to the next element must be 
 *      named 'next'.  
 */

#define LL_ADD_HEAD_WTAIL(list, tail, item) \
\
    { \
    if (list == NULL) \
        tail = item; \
\
    item->next = list; \
    list = item; \
    }
  
/*-h- VOID LL_ADD_TAIL (list, tail, item) 
 * 
 *      ANY_LIST    *list   - pointer to the first element in the list 
 *      ANY_LIST    *tail   - pointer to the last element in  the list 
 *      ANY_LIST    *item   - element to add to the list 
 * 
 *      Adds the specified element to the end of a singularly linked list.  
 *      List and tail must be NULL if the list is empty.  The pointer to the 
 *      next element must be named 'next'.  
 */

#define LL_ADD_TAIL(list, tail, item) \
\
    { \
    if (tail)  \
        tail->next = item;  \
    else  \
        list = item;  \
    tail = item;  \
    }

/*-h- VOID LL_ADD_MIDDLE (list, prev_item, item) 
 * 
 *      ANY_LIST    *list       - pointer to the first element in the list 
 *      ANY_LIST    *prev_item  - pointer to the element to add after
 *      ANY_LIST    *item       - element to add
 *
 *      Adds element into the middle of list after prev_item.  If prev is
 *      NULL, adds to front of list.
 */ 
 
#define LL_ADD_MIDDLE(list, prev, item) \
\
    { \
    if (prev) \
        { \
        item->next  = prev->next; \
        prev->next  = item; \
        } \
    else \
        LL_ADD_HEAD (list, item)\
    }

/*-h- VOID LL_REMOVE (list, prev_item, item) 
 * 
 *      ANY_LIST    *list       - pointer to the first element in the list 
 *      ANY_LIST    *prev_item  - pointer to the element to add after
 *      ANY_LIST    *item       - element to add
 *
 *      Removes element from the specified list.  Assumes list does not have
 *      a tail pointer.
 */ 
 
#define LL_REMOVE(list, prev, item) \
\
    { \
    if (prev == NULL) \
        list = item->next; \
    else \
        prev->next = item->next; \
    }

/*-h- VOID LL_REMOVE_WTAIL (list, tail, prev_item, item) 
 * 
 *      ANY_LIST    *list       - pointer to the first element in the list 
 *      ANY_LIST    *tail       - pointer to the last element in the list
 *      ANY_LIST    *prev_item  - pointer to the element to add after
 *      ANY_LIST    *item       - element to add
 *
 *      Removes element from a list with a tail pointer.  Note: prev must be
 *      NULL to delete the first item in the list.
 */ 
 
#define LL_REMOVE_WTAIL(list, tail, prev, item) \
\
    { \
    if (prev == NULL) \
        list = item->next; \
    else \
        prev->next = item->next; \
\
    if (tail == item) \
        tail = prev; \
    }

/* Double Linked Lists */

typedef struct dll_link DLL_LINK;
struct dll_link
    {
    DLL_LINK    *next;
    DLL_LINK    *prev;
    };

/*-h- VOID DLL_ADD_TAIL (list, tail, item) 
 * 
 *      ANY_LIST    *list   - pointer to the list element in the list 
 *      ANY_LIST    *tail   - pointer to the tail element in  the list 
 *      ANY_LIST    *item   - element to add to the list 
 * 
 *      Adds the specified element to the end of a doubly linked list.  
 *      List and tail must be NULL if the list is empty.  The pointer to the 
 *      next element must be named 'next' and the pointer to the previous 
 *      element must be named 'prev.  
 */

#define DLL_ADD_TAIL(list, tail, item) \
\
    { \
    if (tail)  \
        {  \
        item->prev = tail;  \
        tail->next = item;  \
        }  \
    else  \
        list = item;  \
    tail = item;  \
    }

#ifndef EXCLUDE_PROTOTYPES

#ifdef _LTX_PROTOTYPES

extern    VOID ll_add_head 
    (
    LL_LINK **list,
    LL_LINK *item
    );
extern    VOID ll_add_tail 
    (
    LL_LINK **list,
    LL_LINK *item
    );
extern    VOID ll_add_middle 
    (
    LL_LINK **list,
    LL_LINK *prev_item,
    LL_LINK *item
    );
extern    VOID ll_add_sorted 
    (
    LL_LINK         **list, 
    LL_LINK         *item, 
    LL_CMP_FCT_PTR  cmp
    );
extern    BOOL ll_delete 
    (
    LL_LINK **list,
    LL_LINK *item
    );
extern    VOID ll_remove 
    (
    LL_LINK **list,
    LL_LINK *prev,
    LL_LINK *item
    );
extern    LL_LINK *ll_find_tail 
    (
    LL_LINK *list 
    );
extern    BOOL ll_inlist 
    (
    LL_LINK **list,
    LL_LINK *item
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID ll_add_head ();
extern    VOID ll_add_tail ();
extern    VOID ll_add_middle ();
extern    VOID ll_add_sorted ();
extern    BOOL ll_delete ();
extern    VOID ll_remove ();
extern    LL_LINK *ll_find_tail ();
extern    BOOL ll_inlist ();

#endif

#endif /* EXCLUDE_PROTOTYPES */

#ifdef  _LTX_CXX
    }
#endif

#endif /* ll_h */

