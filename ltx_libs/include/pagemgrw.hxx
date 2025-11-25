#ifndef _PAGEMGRW_HXX
#define _PAGEMGRW_HXX

#ifdef CLASSDOC

CLASS NAME    PageManagerWidgetType
    
BASES        PageManagerType
    
USES   The page manager is used to handle a list of "pages" (actually
    strings). An owner can add and remove "pages" to the list. He can
    also walk through the pages by using several navigation functions
    such as nextPage and previousPage. The page manager maintains a 
    context of what is the current "page". When ever the "current page"
    is changed, the object will inform the owner through a callback
    if the owner so chooses.
            
    The page manager also offers a unique Motif widget called a
    "chooser". The chooser allows the user to graphically select the
    "page" that he wants to make the "current page".
          
    The page manager widget can also be used as an XmStringTable
    construction tool. It will build and free them using the pages
    being managed by the class. All tables built should be freed by
    the class or by a method similar to what the class does (free all
    strings in the table and then free the table itself).
				
    An example usage of this might be in a debugger. The page manager
    could be used to maintain the current procedure that is being
    viewed. This procedure could be one of many procedures that the 
    debugger has given the page manager to manage. The debugger
    interface could have a "Change Procedure..." button that causes the
    page managers chooser to be poped up so that the user could select
    the procedure he wishes to view.
    
PROPERTIES
    Current Page -    TEXT *getCurrentPage (VOID)
                     Boolean setCurrentPage (TEXT *pszPage)
         The current page is a concept that is maintained by the
         object.    The owner of the object may either set or get the
         current page by name.
    
    Number of Pages - LWORD getNumberOfPages (VOID)
         The owner can get information on the number of pages that the
         object is currently managing.
    
    Notification - Boolean notifyOnChange (BOOL bOn)
         The owner can tell the object whether he wants to be notified
         when the current page has changed.
    
    Chooser -   Boolean createChooser (Widget wTopLevel, TEXT *pszTitle,
                                       TEXT *pszListLabel, TEXT *pszTextLabel)
         The owner can tell the object to build a chooser widget with
         the specified top level widget and owner specfied label strings.
    
METHODS
    Construction -    Asks for a PageChangedCallbackType (see EVENTS),
         which will be called, if the owner chooses, when
         the current page is changed. If not specified, no
         page changed callbacks are done. NOTE: do not
	 call notifyOnChange with a True value!
	 If the last argument (isBoxComplete)is False, the widget will not have
	 selection textfiled, apply button, and the label. This argument is
	 used to set the isComplete member.

    Pages -     Boolean addPage (TEXT *pszPageName)
                Boolean removePage (TEXT *pszPageName)
                VOID removeAllPages (VOID);
                Boolean nextPage (VOID)
                Boolean previousPage (VOID)
                Boolean firstPage (VOID)
                Boolean lastPage (VOID)
         The owner can navigate through the list of pages that the object
         is managing. addPage will make the new page the current page. If
         removePage is called with the current page, then the current page
         will be changed to the next page. If notification is on, then
         anytime that these functions is called, the owner will be notified.
         Any changes made to the pages will be displayed real-time in the
         chooser widget.
    
    Chooser -    Boolean popupChooser (VOID)
                 Boolean popdownChooser (VOID)
         The owner can choose whether to pop up or pop down the chooser
         widget, but only if the widget property has been built through
         createChooser.
                        void disableApply ()
                        void enableApply ()
         Removes and restores the APPLY button which is present by
         default.  When removed, the default button is the OK button.
         When present, the APPLY button is the default.
					
    String Tables - XmStringTable buildXmStringTable ()
                    VOID freeXmStringTable (XmStringTable xmst,
					    LWORD lwItemCount = -1)
	 Allows the owner to build a Motif string table out of the pages.
	 This is handy for list managerment and is used internally. If
	 the item count is not specified, it assumes that the number of
	 pages in the table is the number of pages being managed by the
	 class.
                    
EVENTS
    Current Page Changed -
         When ever the current page is changed, either through the chooser
         widget or by the owner, the norification procedure set in the
         constructor will be called if the owner chooses. The callback
         type prototype for handling the notification is as follows:

                 Boolean (*PageChangedCallbackType)(TEXT const *pszPageName);
                
EXAMPLE        // See the test case for the class for a more comprehensive example    
    
            // Forward declarations
            XtCallbackProc            pop, chooser;
            PageChangedCallbackType    pageChanged;
            
            // Create our page manager
            PageManagerWidgetType            pm (pageChanged);

            main ()
            {
                Widget                 wTopLevel, wPopButton, wChooserButton;
            
                // Create the interface
                wTopLevel = XtAppIntitialize (...);
                .
                .
                .
                wPopButton = XtVaCreateManagedWidget ("popButton", XmPushButtonClass,...);
                wChooserButton = XtVaCreateManagedWidget ("chooserButton", XmPushButtonClass,...);
            
                // Add some callbacks
                XtAddCallback (wPopButton, XmNactivateCallback, pop);
                XtAddCallback (wChooserButton, XmNactivateCallback, chooser);
                .
                .
                .
                    
                // Manage some pages
                pm.addPage ("on_start");
                pm.addPage ("on_stop");
                pm.addPage ("on_load");
                pm.addPage ("on_halt");
                pm.addPage ("on_fault");
            
                // Build the chooser
                pm.createChooser (wTopLevel, "Standard Procedure Chooser",
                                  "Procedures:", "Selected Procedure:");
                
                // Go into our event loop
                XtAppMainLoop (...);
            }
            
            // Callback for our PageManagerType instance
            pageChanged (TEXT *pszPageName)
            {
                if (pszPageName != NULL)
                    {
                        printf ("Page changed to %s\n", pszPageName);
                    }
                else
                    {
                        printf ("No pages left in list");
                    }
            }
            
            // Callback for when the "Pop Next Procedure" button is pressed
            pop (...)
            {
                pm.nextPage ();
            }
            
            // Callback for when the "Popup Chooser..." button is pressed
            chooser (...)
            {
                pm.popupChooser ();
            }
                        
HISTORY
            97-03-24    sgorin   SPR 10069: Add showCurrentPage() and
                                 showPosition();        
            96-12-02    jtao     added real_order flag to addPage().
            96-11-04    shm      added isComplete member and last arg to constructor
            27-Feb-95   alb      added page data support
            25-Feb-95   alb      made chooserSetPages public
            20-Jan-95   alb      Changed chooserHighlightCurrentPage from
                                 protected to public
            08-Oct-94   alb      Added cancelCurrentPage  and setNotifier
            30-Jun-94   alb      Added resetDialogTitle prototype, removed
                                 prototypes for STATIC_MEMBER callbacks
            29-Jun-94   alb      Added getClientData inline
            06-09-94    alski    Added popup callback.
            08-Jun_94   alb      Added methods disableApply and enableApply
            06-Jun-94   alb      Added XtPointer parameter to constructor
            20-May-94   alb      Changed param 2 of freeXmStringTable from
                                 LWORD to LCOUNT: caused problems with gnu
            03-28-94    alski    Made the page chooser widget public.
            03-21-94    alski    Made the destructor virtual.
			11-17-93    alski    Added the functions buildXmStringTable,
								 freeXmStringTable.
            06-16-93    alski    Created.
    
#endif // CLASSDOC


#include "include/pagemgr.hxx"


#define STATIC_MEMBER static


class PageManagerWidgetType : public PageManagerType
{
public:
    
    // Data
    Widget                     wPageChooser;
    
    // Class Functions
    PageManagerWidgetType (PageChangedCallbackType pccbt = NULL,
                                       XtPointer client_data = NULL, BOOL isBoxComplete = True);
    virtual ~PageManagerWidgetType ();

    // Chooser Functions
    Boolean createChooser (Widget wParent, TEXT const *pszTitle, 
                           TEXT const *pszListLabel, TEXT const *pszTextLabel);
    Boolean popupChooser (VOID);
    Boolean popdownChooser (VOID);
	
    // Utility Functions
    XmStringTable buildXmStringTable ();
    VOID freeXmStringTable (XmStringTable xmstItems, LCOUNT lwItemCount = -1);
    int  getItemCount(Widget list_widget);
    void listUpdateSelectedList(Widget list_widget);
  
    // Overloaded Page Management Functions
    Boolean addPage (TEXT const *pszPageName, XtPointer pdata = NULL,
		     BOOL real_order = NO, BOOL offline_edit = NO);
    Boolean removePage (TEXT const *pszPageName, XtPointer pdata = NULL);
    void disableApply ();
    void enableApply ();
    Boolean cancelCurrentPage();
    XtPointer getClientData ()
        { return clientData; } // protected member in parent class
    VOID resetDialogTitle (TEXT *title);  
    VOID setNotifier (PageChangedCallbackType notifier)
        { notifyCallback = notifier; }
    Boolean chooserHighlightCurrentPage (VOID);
    Boolean chooserSetPages (VOID);

protected:
    
    // Data
    XmString                 xsTitle;
    XmString                 xsListLabel;
    XmString                 xsTextLabel;
    BOOL                     isComplete;
    
    // Overloaded Page Management Functions
    Boolean pageChanged (VOID);
};

#endif // _PAGEMGRW_HXX
