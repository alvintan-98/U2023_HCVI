#ifndef _SLIST_HXX_
#define _SLIST_HXX_

// Revision History

// 97-06-13    sgorin  SPR 10450: Added method inList().
// 97-04-11    sgorin  Created

#include "/usr/include/X11/Intrinsic.h"

#ifdef CLASSDOC

CLASS NAME    SList

BASES         None

USES          This is a scrolled list widget and a label widget.  The label
    is attached to the top of the list widget.
             There are a number of methods for adding items to the list,
    including an alphabetical sort.  An item in the list may be selected and when
    it is, the selected item is positioned so that it is visible in the scrolled
    window.  Optionally a routine supplied by the caller can be called when the
    item is selected.  A selected item may be de-selected, which also positions
    the first item at the top of the scrolled window.

PROPERTIES    The list and label widgets, as well as their parent, are public
    data.

METHODS
    SList(Widget parent,
                      char* labelv,
                      void (*Selection_cb)(char* selction, void* data),
                      void* data);
        parent       - the Widget to contain the SList
        labelv       - the list label
        Selection_cb - function to be called when an item is selected, or NULL.
        data         - data passed to Selection_cb


    ~SList() {}

    void addItemAlphabetically(char* item);
        item - item to be added.
    Inserts a new item into the list, which must already be sorted alphabetically

    void setItems(int num_items, char** items);
        num_items - number of items to add to the list
        items     - pointer to an array of items
    Deletes any existing items from the list and adds the new ones, if any

    void setItemsAlphabetically(int num_items, char** items);
        num_items - number of items to add to the list
        items     - pointer to an array of items
    Sorts the list of items, which is passed to setItems(int, char**).
    Note that the items are sorted in the passed-in array.

    void setItemsAlphabetically(int num_items, char* (*getitem) (int));
        num_items - number of items to add to the list
        getitem   - routine to return an item, given its numeric position in the
                    unsorted list
    Fetches the items one at a time, accumulating them in an array, which is
    passed to setItemsAlphabetically(char**, int).
    Note that the items returned by getitem must be non-volatile until this
    routine returns.

    void deleteItem(char* item);
        item - the item to be deleted
    Deletes the specified item from the list.

    void deselect();
    Set the selected item count to 0 and sets the first item as the first visible
    item in the list.

    void label(char* labelv);
        label - list label
    Sets the list label with the specified value

    void selectItem(char* item, Boolean notify);
        item   - item to be selected
        notify - True to call the selection callback
    Selects the first item in the list that matches the specified item and
    positions the scroll window so that the item is visible.

    Boolean SList::inList(char* item)
        item - the item to find
    Returns True when the specified item exists in the list.

EVENTS

EXAMPLE

#endif // CLASSDOC


class SList
    {
    friend void browse_select (Widget, XtPointer, XtPointer);
    friend void deleteSList(Widget, SList* me, XtPointer);
    void (*selection_cb)(char* selection, void* cd);
    void* client_data;

public:

    // Data
    Widget wMain;       // the parent widget of wLabel and wList
    Widget wList;       // list widget
    Widget wLabel;      // label widget
    Dimension vsb_width;

    // Methods
    SList(Widget parent,
                      const char* label,
                      void (*Selection_cb)(char* selction, void* data) = NULL,
                      void* data = NULL);
    ~SList();
    void addItemAlphabetically(const char* item);
    void addItem(const char* item, int item_pos);
    void setItems(int num_items, char** items);
    void setItems(int num_items, char* (*getitem) (int));
    void deleteItem(char* item);
    void deselect();
    void label(char* labelv);
    void replaceLabel(Widget widget);
    void selectItem(const char* item, Boolean notify);
    void replaceItem(int item_pos, char* new_item);
    void selectItem(int item_pos, Boolean notify);
    Boolean inList(char* item);
    };

// Friend doesn't constitute a declaration in the new compiler.
void browse_select (Widget, XtPointer, XtPointer);
void deleteSList(Widget, SList* me, XtPointer);

#endif // _SLIST_HXX_
