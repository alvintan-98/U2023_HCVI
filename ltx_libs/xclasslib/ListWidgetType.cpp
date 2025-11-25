// ListWidgetType member functions

/*  Revision History
 *
 *  96-11-04    shm     Added isComplete argument to be passed to
 *                      pagemgrw class.
 *  06-Jun-94   alb     Passed second XtPointer argument to parent class in
 *                      constructor.  Call notifyCurrentPage in constructor.
 *  25-May-94   alb     Created
 *
 */


#include "include/ListWidgetType.hxx"

/*-h-    ListWidgetType ( parent, dialogTitle, listTitle,
 *                                   textTitle, notifier, builder) 
 *
 *      Widget parent --                parent of displayed dialog
 *      TEXT const *dialogTitle --      title of displayed dialog window
 *      TEXT const *listTitle --        title of displayed list
 *      TEXT const *textTitle --        title of displayed text area
 *      PageChangedCallbackType notifier  -- function called when selection made
 *      ListBuildFunction builder --    function called to build the list
 * (Last 2 arguments default to NULL)
 *      BOOL        isComplete --       whether the selection box should
 *                                      contain apply, text, and label.
 *
 *  Creates a ListWidgetType object.
 */

ListWidgetType::ListWidgetType (Widget parent, 
                                TEXT const *dialogTitle,
                                TEXT const *listTitle,
                                TEXT const *textTitle,
                                PageChangedCallbackType notifier,
                                ListBuildFunction builder,
                                BOOL  isComplete):
              PageManagerWidgetType (notifier, this, isComplete)
    {
    lbuilder = builder;
    createChooser (parent, dialogTitle, listTitle, textTitle); 
    notifyCurrentPage (True);
    }


/*-h-   VOID update (builder, sts)
 *      ListBuildFunction builder       -- list building function (default NULL)
 *      STS &sts                        -- error object (default sts_die)
 *  Uses the builder function to create a list to be displayed by the
 *  PageManagerWidgetType parent.  If builder is NULL, uses the builder
 *  set by the constructor.  If both are NULL, does nothing.
 *
 *  Note: caller has to pass in STS, no more default
 */

Boolean ListWidgetType::update (ListBuildFunction builder, STS &sts)
    {
 
    listBuildSuccess = False;

    notifyOnChange (False);
    removeAllPages ();  

    if (builder == NULL && lbuilder == NULL)
        {
        sts.error (STS_ERROR, "ListWidgetType:update: no list build function specified\n");
        return False; 
        }

    if (builder)
        builder (this, sts);
    else
        lbuilder (this, sts);

    if (sts.ok())
        listBuildSuccess = True;
    
    return listBuildSuccess;
    }

/*-h- VOID display ()
 *
 *  Displays the newly built list.
 */

VOID ListWidgetType::display()
    {
    if (!listBuildSuccess)
        return;

    notifyOnChange (True);
    popupChooser();
    }

    
              
