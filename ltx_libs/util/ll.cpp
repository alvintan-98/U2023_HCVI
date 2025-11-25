/* ll.c - utility routines for manipulating linked lists - see also ll.h
 */
/* 
 *          Copyright 1987, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  96-07-02    bobg    SPR 6863 - Added ll_inlist (needed in "cmanag.cxx").
 *  11-11-91    FLB     Added LL_CMP_FCT_PTR and its usage.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  05-03-88    Dick    - changed ll_delete to use LL_REMOVE (not ll_remove)
 *  02-02-88    Dick    - put LL_LINK into ll.h, added ll_find_tail
 *  10-28-87    Dick    - original 
 */
       

#include "include/ll.h" 

/* Note: the following routines assume the next pointer is the first item
 *       in a singularly linked list and that next and prev pointers
 *       are first and second respectively in doubly linked lists.
 */

/*-h- VOID ll_add_head (&list, item) 
 * 
 *      LL_LINK **list  - address of pointer to first element in the list 
 *      LL_LINK *item   - element to add to the list 
 * 
 *      Adds the specified element to the beginning of a singularly linked 
 *      list. 
 *
 *      Note: Would recommend using the LL_ADD_HEAD macro in ll.h directly.
 */



VOID ll_add_head 
    (
    LL_LINK **list,
    LL_LINK *item
    )
    {
    LL_ADD_HEAD (*list, item);
    }
  
/*-h- VOID ll_add_tail (&list, item) 
 * 
 *      LL_LINK **list  - address of pointer to first element in the list 
 *      LL_LINK *item   - element to add to the list 
 * 
 *      Adds the specified element to the end of a singularly linked list.  
 *
 *      Note:  This routine is slow for long lists.  Concider keeping around
 *             an end pointer and using the LL_ADD_TAIL macro in ll.h.
 */



VOID ll_add_tail 
    (
    LL_LINK **list,
    LL_LINK *item
    )
    {
    LL_LINK *tail;
                 
    tail = ll_find_tail (*list);

    LL_ADD_TAIL (*list, tail, item);
    }
 
/*-h- VOID ll_add_middle (&list, prev_item, item) 
 * 
 *      LL_LINK **list      - address of pointer to first element in the list 
 *      LL_LINK *prev_item  - add after this item (NULL if adding to head).
 *      LL_LINK *item       - element to add_middle
 *
 *      Adds item into the middle of list after prev_item.
 *
 *      Note: Would recommend using the LL_ADD_HEAD macro in ll.h directly.
 */ 
 


VOID ll_add_middle 
    (
    LL_LINK **list,
    LL_LINK *prev_item,
    LL_LINK *item
    )
    {
    LL_ADD_MIDDLE (*list, prev_item, item);
    }
 
/*-h- VOID ll_add_sorted (&list, item, cmp) 
 * 
 *      LL_LINK **list      - address of pointer to first element in the list 
 *      LL_LINK *item       - element to add to the list 
 *      BOOL    (*cmp)()    - comparison function, returns YES if its first 
 *                            operand is less than its second, NO otherwise.
 *                            It expects two poiners as arguments 
 * 
 *      Adds the specified element into list before the first element for
 *      which the comparision fails.
 */ 
 


VOID ll_add_sorted 
    (
    LL_LINK         **list, 
    LL_LINK         *item, 
    LL_CMP_FCT_PTR  cmp
    /*BOOL (*cmp)() */
    )
    { 
    LL_LINK *cur, *prev; 
 
    prev = NULL; 
    for (prev = NULL, cur = *list; cur; prev = cur, cur = cur->next) 
        if ((*cmp) (item, cur))    
            break;
              
    LL_ADD_MIDDLE (*list, prev, item);
    }

/*-h- BOOL ll_delete (&list, item)
 *
 *      LL_LINK **list  - address of pointer to first element in the list 
 *      LL_LINK *item   - element to delete
 * 
 *      Deletes the element from list.  Returns YES if item was deleted, NO 
 *      if not found.
 *
 *      Note: ll_delete does not free the sturucture.
 */
 


BOOL ll_delete 
    (
    LL_LINK **list,
    LL_LINK *item
    )
    {
    LL_LINK *prev, *cur;

    for (cur = *list, prev = NULL; cur; prev = cur, cur = cur->next)
        {            
        if (cur == item)
            {
            LL_REMOVE (*list, prev, cur);
            return (YES); 
            }
        }

    return (NO);
    } 

/*-h- VOID ll_remove (&list, prev_item, item) 
 * 
 *      LL_LINK **list      - address of pointer to first element in the list 
 *      LL_LINK *prev_item  - previous element in list (NULL if link to be 
 *                            deleted is the first item in list)
 *      LL_LINK *item       - element to remove
 *
 *      Removes element from the specified list.
 */ 
 


VOID ll_remove 
    (
    LL_LINK **list,
    LL_LINK *prev,
    LL_LINK *item
    )
    {
    LL_REMOVE (*list, prev, item);
    }
    
/*-h- LL_LINK *ll_find_tail (list) 
 * 
 *      LL_LINK *list   - address of pointer to first element in the list 
 * 
 *      Find the last item in list and returns a pointer to it.
 */ 
 


LL_LINK *ll_find_tail 
    (
    LL_LINK *list 
    )
    { 
    LL_LINK *cur, *prev; 
 
    prev = NULL; 
    for (prev = NULL, cur = list; cur; prev = cur, cur = cur->next) 
        ;
      
    return (prev);
    }


/*-h- BOOL ll_inlist (&list, item)
 *
 *      LL_LINK **list  - address of pointer to first element in the list 
 *      LL_LINK *item   - element to look for. 
 * 
 *      Looks for "item" in the list "list".  Returns YES if item is in list, 
 *      NO if item not in list.
 */
 


BOOL ll_inlist 
    (
    LL_LINK **list,
    LL_LINK *item
    )
    {
    LL_LINK *cur;

    for (cur = *list; cur; cur = cur->next)
        if (cur == item)
            return (YES); 

    return (NO);
    } 

