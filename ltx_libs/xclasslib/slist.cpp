// Revision History

// 97-06-13    sgorin  SPR 10450: Added method inList();
// 97-06-04    bobg    Insure++: In : Changed al[2] to al[3].
// 97-04-11    sgorin  Created



#include <stdlib.h>

#include <Xm/Form.h>
#include <Xm/List.h>
#include <Xm/LabelG.h>

#include "classlib/hstring.hxx"
#include "include/slist.hxx"

//-h-  SList::SList(Widget parent,
//                             char* labelv,
//                             void (*Selection_cb)(char* selection,
//                                                  void* data),
//                             void* data)
//
//       parent       - the Widget to contain the SList
//       labelv       - the list label
//       Selection_cb - function to be called when an item is selected, or NULL.
//       data         - data passed to Selection_cb
//
 SList::SList(Widget parent,
                         const char* labelv,
                         void (*Selection_cb)(char* selection, void* data),
                         void* data)
    {
    if (!labelv)
        labelv = (char *) "";

    HString classname = "SListMain";
    classname += labelv;
    wMain = XmCreateForm(parent, (char*) classname.data(), NULL, 0);
    XtAddCallback(wMain, XmNdestroyCallback,
                  (XtCallbackProc) deleteSList,
                  (XtPointer) this);
    XtVaSetValues(wMain,
                  XmNmarginWidth, 5,
                  XmNmarginHeight, 10,
                  NULL);

    classname = "SListLabel";
    classname += labelv;
    wLabel = XtVaCreateManagedWidget((char*) classname.data(),
                                     xmLabelGadgetClass, wMain,
                                     XmNalignment, XmALIGNMENT_BEGINNING,
                                     XmNtopAttachment,  XmATTACH_FORM,
                                     XmNleftAttachment, XmATTACH_FORM,
                                     XmNrightAttachment, XmATTACH_FORM,
                                     NULL);

    classname = "SListList";
    classname += labelv;
    Arg al[3];
    XtSetArg(al[0], XmNlistSizePolicy, XmVARIABLE);
    XtSetArg(al[1], XmNscrollBarDisplayPolicy, XmSTATIC);
    XtSetArg(al[2], XmNvisibleItemCount, 8);
    wList = XmCreateScrolledList(wMain, (char*) classname.data(), al, 3);
    XtVaSetValues(XtParent(wList),
                  XmNtopAttachment, XmATTACH_WIDGET,
                  XmNtopWidget, wLabel,
                  XmNbottomAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  NULL);
    XtManageChild(wList);

    Widget vsb;
    XtVaGetValues(XtParent(wList), XmNverticalScrollBar, &vsb, NULL);
    XtVaGetValues(vsb, XmNwidth, &vsb_width, NULL);
    XtVaSetValues(wLabel,
                  XmNrightOffset, (int) (vsb_width + 5),
                  NULL);

    selection_cb = Selection_cb;
    client_data = data;
    if (Selection_cb)
        {
        XtAddCallback(wList,
                      XmNbrowseSelectionCallback,
                      browse_select, (XtPointer) this);
        }

    label(const_cast<char*>(labelv));

    XtManageChild(wMain);
    }

 SList::~SList()
    {
    if (wMain)
        {
        XtRemoveCallback(wMain, XmNdestroyCallback,
                         (XtCallbackProc) deleteSList, (XtPointer) this);
        XtDestroyWidget(wMain);
        }
    }


//-h- void SList::label(char* labelv)
//
//       labelv - list label
//
//  Sets the list label
//
void SList::label(char* labelv)
    {
    char nada[] = " ";

    if (!labelv || !*labelv)
        labelv = nada;

    XmString string = XmStringCreateLtoR(labelv, XmSTRING_DEFAULT_CHARSET);
    XtVaSetValues(wLabel, XmNlabelString, string, NULL);
    XmStringFree(string);
    }

//-h- void SList::replaceLabel(Widget widget)
//
//       widget - widget to replace the list label
//
//  Replaces the list label
//
void SList::replaceLabel(Widget widget)
    {
    XtVaSetValues(XtParent(wList), XmNtopWidget, widget, NULL);

    XtVaSetValues(widget,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, (int) vsb_width,
                  NULL);

    XtUnmanageChild(wLabel);
    XtDestroyWidget(wLabel);
    wLabel = widget;
    }

//-h- void SList::setItems(int num_items, char** items)
//
//       num_items - number of items to add to the list
//       items     - pointer to an array of items
//
//  Deletes any existing items from the list and adds the new ones, if any
//
void SList::setItems(int num_items, char** items)
    {
    int i, top_pos;

    XtVaGetValues(wList,
                  XmNtopItemPosition, &top_pos,
                  NULL);
    XmListDeleteAllItems(wList);

    if (!num_items)
        {
        deselect();
        return;
        }

    XmString* strings = new XmString [num_items];
    for (i = 0; i < num_items; ++i)
        strings[i] = XmStringCreateLtoR(items[i], XmSTRING_DEFAULT_CHARSET);

    XtVaSetValues(wList,
                  XmNitems, strings,
                  XmNitemCount, num_items,
                  XmNselectedItemCount, 0,
                  XmNtopItemPosition, top_pos,
                  NULL);

    for (i = 0; i < num_items; ++i)
        XmStringFree(strings[i]);

    delete [] strings;
    }


//-h- void SList::setItems(int num_items, char* (*getitem) (int))
//
//       num_items - number of items to add to the list
//       getitem   - routine to return an item, given its numeric position in the
//                   unsorted list
//
// Fetches the items one at a time, accumulating them in an array, which is
// passed to setItems(char**, int).
// Note that the items returned by getitem can be volatile
//
void SList::setItems(int num_items, char* (*getitem) (int))
    {
    if (!num_items)
        {
        setItems(0, (char**)0);
        return;
        }

    int i;
    char** items = (char**) malloc(sizeof(char*) * num_items);
    for (i = 0; i < num_items; ++i)
        {
        char* p = (*getitem)(i);
        items[i] = XtNewString(p);
        }

    setItems(num_items, items);

    for (i = 0; i < num_items; ++i)
        XtFree(items[i]);
    free((char*)items);
    }


//-h- void browse_select (Widget, XtPointer cd, XtPointer cb)
//
//       cd - pointer to this SList
//
// The list widget's browse selection callback, which calls the caller's
// selection callback
//
void browse_select (Widget, XtPointer cd, XtPointer cb)
    {
    SList* slist = (SList *)cd;
    XmListCallbackStruct* cbs = (XmListCallbackStruct *)cb;
    char* item;

    if (!XmStringGetLtoR(cbs->item, XmSTRING_DEFAULT_CHARSET, &item))
        return;

    slist->selection_cb(item, slist->client_data);
    XtFree(item);
    }


//-h- void SList::deselect()
//
// Set the selected item count to 0 and sets the first item as the first visible
// item in the list.
//
void SList::deselect()
    {
    XtVaSetValues(wList,
                  XmNselectedItemCount, 0,
                  XmNtopItemPosition, 1,
                  NULL);
    }


//-h- void SList::selectItem(char* item, Boolean notify)
//
//       item   - item to be selected
//       notify - True to call the selection callback
//
//  Selects the first item in the list that matches the specified item and
//  positions the scroll window so that the item is visible.
//
void SList::selectItem(const char* item, Boolean notify)
    {
    XmString string = XmStringCreateSimple(const_cast<char*>(item));
    int item_pos = XmListItemPos(wList, string);
    XmStringFree(string);
    selectItem(item_pos, notify);
    }

//-h- void SList::selectItem(int item_pos, Boolean notify)
//
//       item_pos   - position of item to be selected. First position is 1.
//       notify     - True to call the selection callback
//
//  Selects the first item in the list that matches the specified item and
//  positions the scroll window so that the item is visible.
//
void SList::selectItem(int item_pos, Boolean notify)
    {
    if (item_pos == 0)
        return;

    XmListSelectPos(wList, item_pos, notify);

    // Try to position the selected item in the middle of the scrolled window
    int top, visible, count;

    XtVaGetValues(wList,
                  XmNtopItemPosition, &top,
                  XmNvisibleItemCount, &visible,
                  XmNitemCount, &count,
                  NULL);

    item_pos -= visible/2;
    if ((item_pos + visible) >= count)
        item_pos = count - visible + 1;
    if (item_pos < 1)
        item_pos = 1;
    XmListSetPos(wList, item_pos);
    }


//-h- void SList::addItemAlphabetically(char* item)
//
//       item - item to be added.
//
//  Adds a new item to the list, which must already be sorted alphabetically
//
void SList::addItemAlphabetically(const char* item)
    {
    int lo = 0, hi;
    XmStringTable items;
    char* list_item;

    XtVaGetValues(wList,
                  XmNitemCount, &hi,
                  XmNitems, &items,
                  NULL);
    --hi;

    // Binary search
    while (hi >= lo)
        {
        int i = lo + (hi - lo)/2;
        if (!XmStringGetLtoR(items[i], XmSTRING_DEFAULT_CHARSET, &list_item))
            break;
        int cmp = strcasecmp(list_item, item);
        if (!cmp)
            cmp = strcmp(list_item, item);
        if (cmp > 0)
            hi = i - 1;  // new item goes before this item.
        else
            lo = i + 1;  // new item goes after this item.
        XtFree(list_item);
        }

    XmString new_item = XmStringCreateSimple(const_cast<char*>(item));
    XmListAddItemUnselected(wList, new_item, lo+1);
    XmStringFree(new_item);
    }


//-h- void SList::addItem(char* item, int at)
//
//       item - item to be added
//       at   - index where the item to be added. 1 is the first element
//
//  Adds a new item to the list at the given index
//
void SList::addItem( const char* item, int at )
{
    int hi;
    int index = at;
    XtVaGetValues(wList,
                  XmNitemCount, &hi,
                  NULL);

    if( index < 0 ) index = 0; // last element
    if( index >= hi ) index = 0;

    XmString new_item = XmStringCreateSimple(const_cast<char*>(item));
    XmListAddItemUnselected(wList, new_item, index);
    XmStringFree(new_item);
}


//-h- void SList::deleteItem(char* item)
//
//       item - the item to be deleted
//
//  Deletes the specified item from the list.
//
void SList::deleteItem(char* item)
    {
    XmString string = XmStringCreateSimple(item);
    int item_pos = XmListItemPos(wList, string);
    XmStringFree(string);

    if (item_pos)
        XmListDeletePos(wList, item_pos);
    }

//-h- Boolean SList::inList(char* item)
//
//       item - the item to find
//
//  Returns True when the specified item exists in the list.
//
Boolean SList::inList(char* item)
    {
    XmString string = XmStringCreateSimple(item);
    Boolean exists = XmListItemExists(wList, string);
    XmStringFree(string);
    return exists;
    }

//-h- void SList::replaceItem(int item_pos, char* new_item)
//
//       item_pos - position of item to be selected. First position is 1.
//       new_item - new item
//
// Replace the item at position item_pos with the new item;
//
void SList::replaceItem(int item_pos, char* new_item)
    {
    XmString string = XmStringCreateSimple(new_item);
    XmListReplaceItemsPos(wList, &string, 1, item_pos);
    XmStringFree(string);
    }

void deleteSList(Widget, SList* me, XtPointer)
    {
    me->wMain = NULL;
    delete me;
    }
