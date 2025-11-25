//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: David Phu
// gen_ll_funcs.hxx  --  
//
// This module provides a handy set of generic functions to work with
// linked lists whose link is a struct that has a 'next' pointer to the
// next struct.  The next member pointer can be defined anywhere in the
// struct.  All functions are defined template so they are guaranteed
// to work on linked lists meeting the above requirement.
//
// Revision History
// Date       Who      What
//
// 03/27/02   phu      Created
//
//////////////////////////////////////////////////////////////////////

#ifndef GEN_LL_FUNCS_HXX
#define GEN_LL_FUNCS_HXX

#include "include/ltx_std.h"


/*-h-   gen_ll_delete (link, list)
 *
 *      ANY_STRUCT    *link :  pointer to a link to be deleted.
 *      ANY_STRUCT    **list:  address of pointer to the beginning of
 *                             a linked list.
 * 
 *      Description:
 *        Delete any structure from a linked list as long as it has a next
 *        pointer to the next structure.  It does NOT free the
 *        deleted structure.  It returns YES if the  deletion was
 *        successful and returns NO if it wasn't.
 *      Pre-condition:
 *        ANY_STRUCT must have a member pointer named next. It can be 
 *        defined anywhere within the struct.
 *      Post-condition:
 *        If found, 'link' was deleted from the specified list and the list
 *        now shrinked by one unit. 
 *      Return value:
 *        On succeed, return YES
 *        On failure, return NO
 */
template <class ItemPtr>
BOOL gen_ll_delete(ItemPtr link, ItemPtr *list);



/*-h-   gen_ll_remove_link (link, prev_link, list) 
 * 
 *      ANY_STRUCT *link       : link to delete 
 *      ANY_STRUCT *prev_link  : previous item in the list (NULL if 
 *                               link to be deleted is the first link)
 *      ANY_STRUCT **list      : address of pointer to the beginning of
 *                               a linked list. 
 * 
 *      Description:
 *        gen_ll_remove_link removes 'link' from the specified list and returns 
 *        a pointer to the new list.
 *      Pre-condition:
 *        ANY_STRUCT must have a member pointer named next. It can be 
 *        defined anywhere within the struct.
 *      Post-condition:
 *        'link' was be deleted from the list and the list shrinked by
 *        one unit.
 *      Return value:
 *        A pointer to the new list is returned.
 */ 
template <class ItemPtr>
ItemPtr gen_ll_remove_link(ItemPtr link, ItemPtr prev_link, ItemPtr *list);


/*-h-   gen_ll_insert_end (new_link, list)
 *
 *      ANY_STRUCT *new_link  : pointer to a link to be inserted.
 *      ANY_STRUCT **list     : address of pointer to a linked list
 *                              to be added to.
 *
 *      Description:
 *         Adds any structure to the END of a linked list as long as the
 *         structure contains its next link field named 'next'.
 *      Pre-condition:
 *         ANY_STRUCT must have a member pointer named next. It can be 
 *         defined anywhere within the struct.
 *      Post-condition:
 *         'new_link' was inserted at the end of the specified list.
 *         The list now grew by one unit.  
 *      Return value:
 *         A pointer to the new list is returned.
 *      Caution:
 *         You might get into an infinite loop if you attempt to add
 *         a link already existed in the linked list.  
 */
template <class ItemPtr>
ItemPtr gen_ll_insert_end(ItemPtr new_link, ItemPtr *list);



/*-h-   gen_ll_insert_head (new_link, list)
 *
 *      ANY_STRUCT *new_link  : pointer to a link to be inserted.
 *      ANY_STRUCT **list     : address of pointer to a linked list to
 *                              be added to.
 *
 *      Description:
 *         Adds any structure to the HEAD of a linked list as long as the
 *         structure contains its next link field named 'next'.
 *      Pre-condition:
 *         ANY_STRUCT must have a member pointer named next. It can be 
 *         defined anywhere within the struct.
 *      Post-condition:
 *         'new_link' was inserted at the head of the specified list.
 *         The list now grew by one unit.
 *      Return value:
 *         A pointer to the new list is returned.
 *      Caution:
 *         You might get into an infinite loop if you attempt to add
 *         a link already existed in the linked list.  
 */
template <class ItemPtr>
ItemPtr gen_ll_insert_head(ItemPtr new_link, ItemPtr *list);



/*-h- gen_ll_insert_middle (list, prev_item, item) 
 * 
 *      ANY_STRUCT **list     : address of pointer to the linked list
 *                              to be added to.
 *      ANY_STRUCT *prev      : add after this item (NULL if adding to head).
 *      ANY_STRUCT *item      : element to be added
 *
 *    Description:
 *      Adds element item into the middle of list after prev_item.  If prev is
 *      NULL, adds to front of list.
 *    Pre-condition:
 *      ANY_STRUCT must have a member pointer named next. It can be 
 *      defined anywhere within the struct.
 *    Post-condition:
 *      'item' was inserted into the list after prev_item.  The list now
 *       grew by one unit.
 *    Return value:
 *       A pointer to the new list is returned.
 *    Caution:
 *       You might get into an infinite loop if you attempt to add
 *       a link already existed in the linked list.  
 */ 
template <class ItemPtr>
ItemPtr gen_ll_insert_middle(ItemPtr *list, ItemPtr prev, ItemPtr item);



/*-h-   gen_ll_add_sorted_list (list, elem, cmp) 
 * 
 *      ANY_STRUCT    *list : pointer to list 
 *      ANY_STRUCT    *elem : element to be added to the list 
 *      BOOL    (*cmp)(left, right):
 *                            comparison function to specify when
 *                            a condition becomes true. It expects 
 *                            two ANY_STRUCT pointers as arguments
 *                            (left and right). 'elem' is passed as
 *                            the first argument to cmp(). cmp() must
 *                            return a YES or NO after the call.
 *                            If YES (the condition is met), 'elem' 
 *                            will be inserted to the list at that 
 *                            point before 'right'.   
 * 
 *      Description:
 *        gen_ll_add_sorted_list adds the specified element into the 
 *        specified singly linked list in an order speicified by
 *        the user-supplied cmp() function.
 *      Pre-condition:
 *        ANY_STRUCT must have a member pointer named next. It can be 
 *        defined anywhere within the struct.
 *      Post-condition:
 *        'link' was inserted to the specified list according to
 *         the condition specified in cmp.  The list now grew 
 *         by one unit.  
 *      Return value:
 *         A pointer to the new list is returned.
 */ 
template <class ItemPtr>
ItemPtr gen_ll_add_sorted_list(ItemPtr list, ItemPtr elem,
                               BOOL (*cmp) (ItemPtr, ItemPtr));


/*-h-   gen_ll_find_tail (list) 
 * 
 *      ANY_STRUCT *list   : pointer to the beginning of a list 
 * 
 *      Description:
 *        Find the last item in list and returns a pointer to it.
 *      Pre-condition:
 *        ANY_STRUCT must have a member pointer named next. It can be 
 *        defined anywhere within the struct.
 *      Post-condition:
 *        None
 *      Return value:
 *        A pointer to the last item in the list is returned.
 *        It could be NULL ( as in the case for an empty list ).
 */ 
template <class ItemPtr>
ItemPtr gen_ll_find_tail(ItemPtr list);



/*-h-   gen_ll_inlist (list, item)
 *
 *      ANY_STRUCT **list : address of pointer to first element in the list 
 *      ANY_STRUCT *item  : element to look for. 
 * 
 *      Description:
 *         This function looks for "item" in the list "list".  Returns YES
 *         if item is in list, NO otherwise.
 *      Pre-condition:
 *         ANY_STRUCT must have a member pointer named next. It can be 
 *         defined anywhere within the struct.
 *      Post-condition:
 *         None
 *      Return value:
 *         Return YES if item is in the list, NO otherwise.
 */
template <class ItemPtr>
BOOL gen_ll_inlist(ItemPtr list, ItemPtr item);


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#include "util/gen_ll_funcs.template"
#endif

