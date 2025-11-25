/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _XrtList_h_
#define _XrtList_h_

#include <X11/Intrinsic.h>
#include <Xm/XrtGear.h>

#ifdef NDEBUG
static char list_sccsid_h[] = "@(#)XrtList.h	4.2 00/03/21    KL Group Inc.";
#endif

#ifndef _XrtList_c_

typedef struct {
	XrtGearReason reason; /* ADD, DELETE, DESTROYED, */
	XtPointer 	  user_data;
	XtPointer	  modified_item;
	int 		  position; /* position of change */
} XrtGearListChangedCallbackStruct;


typedef void (*XrtGearListChangedProc) (
#ifndef _NO_PROTO
	XrtGearObject list,
	XrtGearListChangedCallbackStruct *call_data
#endif
);

typedef int (*XrtGearListItemCompareProc) (
#ifndef _NO_PROTO
	XtPointer item1, XtPointer item2
#endif
);

typedef void (*XrtGearListItemDestroyProc) (
#ifndef _NO_PROTO
	XrtGearObject object, XtPointer item, XtPointer user_data
#endif
);

extern XrtGearObjectClass XrtGearListObjectClass;

#endif /* not in _XrtList_c_ */

#if defined(__cplusplus)
extern "C" {
#endif

extern int XrtGearCmpStrings(
#ifndef _NO_PROTO
    XtPointer string1, XtPointer String2
#endif
);

extern int XrtGearCmpStringsIgnoreCase(
#ifndef _NO_PROTO
    XtPointer string1, XtPointer String2
#endif
);

extern int XrtGearCmpInts(
#ifndef _NO_PROTO
    XtPointer int1, XtPointer int2
#endif
);

extern int XrtGearCmpFloats(
#ifndef _NO_PROTO
    XtPointer float1, XtPointer float2
#endif
);

extern int XrtGearCmpDoubles(
#ifndef _NO_PROTO
    XtPointer double1, XtPointer double2
#endif
);

extern int XrtGearListAdd(
#ifndef _NO_PROTO
    XrtGearObject list_object, XtPointer item
#endif
);

extern int XrtGearListAppend(
#ifndef _NO_PROTO
    XrtGearObject list_object, XtPointer item
#endif
);

extern XrtGearObject XrtGearListCreate(
#ifndef _NO_PROTO
    size_t size
#endif
);

extern int XrtGearListDelete(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position
#endif
);

extern void XrtGearListDeleteAll(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern void XrtGearListDestroy(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern void XrtGearListDestroyXtPointer(
#ifndef _NO_PROTO
	XrtGearObject list_object, XtPointer *item
#endif
);

extern void XrtGearListDestroyObject(
#ifndef _NO_PROTO
	XrtGearObject list_object, XrtGearObject *object, XtPointer user_data
#endif
);

extern XrtGearObject XrtGearListDuplicate(
#ifndef _NO_PROTO
XrtGearObject list_object
#endif
);

extern int XrtGearListFind(
#ifndef _NO_PROTO
    XrtGearObject list_object, XtPointer item
#endif
);

extern XrtGearListChangedProc XrtGearListGetChangedProc(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern XrtGearListItemCompareProc XrtGearListGetCompareProc(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);


extern XtPointer XrtGearListGetItem(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position
#endif
);

extern XtPointer XrtGearListGetItems(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListGetItemCount(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListGetItemSize(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern XtPointer XrtGearListGetUserData(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListInsertAfter(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position, XtPointer item
#endif
);

extern int XrtGearListInsertBefore(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position, XtPointer item
#endif
);

extern Boolean XrtGearListIsList(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListIsSorted(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListLookupItem(
#ifndef _NO_PROTO
    XrtGearObject list_object, XtPointer item
#endif
);

extern Boolean XrtGearListMoveItemsAfter(
#ifndef _NO_PROTO
    XrtGearObject list_object,
	int target_position, int source_position, int number_of_items_to_move
#endif
);

extern Boolean XrtGearListMoveItemsBefore(
#ifndef _NO_PROTO
    XrtGearObject list_object,
	int target_position, int source_position, int number_of_items_to_move
#endif
);

extern void XrtGearListSetChangedProc(
#ifndef _NO_PROTO
    XrtGearObject list_object,
	XrtGearListChangedProc changed_proc
#endif
);

extern void XrtGearListSetCompareProc(
#ifndef _NO_PROTO
    XrtGearObject list_object, XrtGearListItemCompareProc compare_proc
#endif
);

extern void XrtGearListSetDestroyProc(
#ifndef _NO_PROTO
    XrtGearObject list_object, XrtGearListItemDestroyProc destroy_proc
#endif
);

extern Boolean XrtGearListSetItem(
#ifndef _NO_PROTO
	XrtGearObject list_object, int position, XtPointer item
#endif
);

extern void XrtGearListSetUserData(
#ifndef _NO_PROTO
    XrtGearObject list_object,
	XtPointer
#endif
);

extern int XrtGearListSearchForward(
#ifndef _NO_PROTO
     XrtGearObject list_object, int start_position, XtPointer item
#endif
);

extern int XrtGearListRemove(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position
#endif
);

extern void XrtGearListRemoveAll(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

extern int XrtGearListSearchReverse(
#ifndef _NO_PROTO
    XrtGearObject list_object, int start_position, XtPointer item
#endif
);

extern Boolean XrtGearListSetItem(
#ifndef _NO_PROTO
    XrtGearObject list_object, int position, XtPointer item
#endif
);

extern void XrtGearListSort(
#ifndef _NO_PROTO
    XrtGearObject list_object
#endif
);

#if defined(__cplusplus)
}
#endif

#define XRTGEAR_LIST_INVALID_POSITION -1
#define XRTGEAR_LIST_ITEM_NOT_FOUND   -2 

#define XRTGEAR_REASON_LIST

#endif /* _XrtList_h_*/


