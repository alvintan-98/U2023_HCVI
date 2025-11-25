//
//	Revision History
//	~~~~~~~~~~~~~~~~
//
//  97-05-01    tomb    Resolve Insure++ run-time messages.
//  97-03-24    sgorin  SPR 10069: In popupChooser(), do not highlight the
//                      currentPage, because the currentPage may not always be
//                      the selected item; for instance, in Get Routine when the
//                      selected module is not current module, none of the
//                      routines in the routine list should appear selected.
//                      Add showCurrentPage() and showPosition().
//                      Removed comment that erroneously stated that
//                      enableApply() and disableApply() are not called anywhere.
//  97-03-12    jtao    Modified popupChooser() to properly highlight currentPage.
//  97-02-28    jtao    SPR 9943 - Added getAlphaPageOrder() call in
//                      chooserApplyCallback(). 
//  96-11-22    jtao    SPR 8521 - Modified chooserApplyCallback(), addPage(),
//                      and popupChooser().Added if-condition in distructor. 
//  96-11-04    shm     Added isComplete and related lines to create a
//                      selection box with no label, text, and apply button.
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
//  96-04-01    inna    SPR 8495 - in case of one module, forced the routine
//                      chooser dialog to pop up automatically.
//  96-03-19    inna    SPRS 7667/8208 - made default button user selectable
//  96-03-18    inna    SPR 6780 - fixed chooser's size for the first invocation
//  95-11-02    jfs     Removed unused procedure popupCallback () for SPR 7726.
//  27-Feb-95   alb     added page data support
//  08-Oct-94   alb     added cancelCurrentPage()
//  30-Jun-94   alb     converted static member call backs to ordinary C 
//                      functions so you can have more than one object
//                      on the screen at the same time, added resetTitle
//  08-Jun-94   alb     Added enableApply and disableApply methods
//  06-Jun-94   alb     Added XtPointer parameter to constructor, passed its
//                      value to parent pagemgr class
//  20-May-94   alb     Changed second param of freeXmStringTable from
//                      LWORD to LCOUNT -- caused gnu warnings
//  11-17-93	alski	Added and leveraged buildXmStringTable.
//						Added freeXmStringTable.
//

#include <stdio.h>
#include <Xm/List.h>
#include <Xm/Text.h>

#include "include/pagemgrw.hxx"

typedef struct
 {
   char which_button;
 }
BUTTON_CHOICE;
static BUTTON_CHOICE buttonChoice;
enum {Apply = 'A', Dismiss = 'D'};


 PageManagerWidgetType::PageManagerWidgetType
    (PageChangedCallbackType pccbt, XtPointer client_data, BOOL isBoxComplete) :
        PageManagerType (pccbt, client_data)    
{
    // Setup the widget.
    wPageChooser = (Widget)NULL;

    // Create the default chooser labels.
    xsTitle = XmStringCreateSimple ((char *) "Page Chooser");
    xsListLabel = XmStringCreateSimple ((char *) "Pages:");
    xsTextLabel = XmStringCreateSimple ((char *) "Selected Page:");
    
    //Is it a complete selection box or not
    isComplete = isBoxComplete;  
}

 PageManagerWidgetType::~PageManagerWidgetType ()
{    
    // Free the chooser strings.
if(xsTitle)
    XmStringFree (xsTitle);
if(xsListLabel)
    XmStringFree (xsListLabel);
if(xsTextLabel)
    XmStringFree (xsTextLabel);
}



///////////////////////////////////////////////////////////////////////////
// This function is no longer used at 95-11-02. It was formerly called
// from createChooser below.
///////////////////////////////////////////////////////////////////////////
#ifdef OBSOLETE
static VOID popupCallback (Widget, XtPointer cd, XmAnyCallbackStruct *)
                                           
    {
    PageManagerWidgetType *pmw = (PageManagerWidgetType *)cd;
    Widget                 wList = XmSelectionBoxGetChild (pmw->wPageChooser,
                                                           XmDIALOG_LIST);
    INT                   *nPositionList;
    INT                    nPositions;
    short                  sRows;

    // Get the number of rows in the list.
    XtVaGetValues (wList,
                   XmNvisibleItemCount, &sRows,
                   NULL);

    XmListGetSelectedPos (wList, &nPositionList, &nPositions);
    if (nPositions)
        {
        XmListSetPos (wList, *nPositionList);
        }
    }
#endif // OBSOLETE
////////////////////////////////////////////////////////////////////////////


static VOID chooserApplyCallback (Widget w, XtPointer cd,
                                  XmSelectionBoxCallbackStruct *cbs)
{
    TEXT            *pszPageName;
    // PageManagerType    *cpp_this = (PageManagerType *) cd;
    PageManagerWidgetType *cpp_this = (PageManagerWidgetType *) cd;
    // See why we were called.
    switch (cbs->reason)
        {
            case XmCR_APPLY:
                /*
                 *    Get the string and set it as the current page.
                 */
                XmStringGetLtoR (cbs->value, XmSTRING_DEFAULT_CHARSET, &pszPageName);
                cpp_this->setCurrentPage (pszPageName);
		// the following are needed for spr 8521
		if(!(cpp_this->getAlphaPageOrder()))
		    {
		    //if the pages should be maintained alphabetically,
                    //don't move the current page to top.
		    cpp_this->movePageToTop(cpp_this->PageManagerType::getCurrentPage());
		    cpp_this->chooserSetPages ();
		    cpp_this->listUpdateSelectedList(w);
		    }
		
                XtFree (pszPageName);
                break;

            case XmCR_OK:
                /*
                 *    Get the string and set it as the current page.
                 */

                XmStringGetLtoR (cbs->value, XmSTRING_DEFAULT_CHARSET, &pszPageName);
                cpp_this->setCurrentPage (pszPageName);
		// the following are needed for spr 8521
		if(!(cpp_this->getAlphaPageOrder()))
		    {
		    //if the pages should be maintained alphabetically,
                    //don't move the current page to top.
		    cpp_this->movePageToTop(cpp_this->PageManagerType::getCurrentPage());
		    cpp_this->chooserSetPages ();
		    cpp_this->listUpdateSelectedList(w);
		    }
		
                XtFree (pszPageName);
                break;
            
            case XmCR_CANCEL:
                break;
        }
}  

VOID PageManagerWidgetType::resetDialogTitle (TEXT *title)
    {
    if (xsTitle)
        XmStringFree (xsTitle);
    xsTitle = XmStringCreateSimple (title);
    XtVaSetValues (wPageChooser, XmNdialogTitle, xsTitle, NULL);
    }

Boolean PageManagerWidgetType::createChooser (Widget wParent, 
                                              TEXT const *pszTitle,
                                              TEXT const *pszListLabel, 
                                              TEXT const *pszTextLabel)
{
    Widget        pageChooserShell;
    XmString    xsCancelLabel, xsCurrentPage;

              // Declared static to avoid Apollo's compiler bug
    static XtResource resources[] = {{(char *) "defaultButton", (char *) "DefaultButton",
                                       XmRChar, sizeof(char),
                                       XtOffset (BUTTON_CHOICE *, which_button),
                                       XmRString, (XtPointer) "Apply"}};

    // Build the strings if we are asked to.
    if (pszTitle != NULL)
        {
            XmStringFree (xsTitle);
            xsTitle = XmStringCreateSimple ((char *)pszTitle);
        }
    if (pszListLabel != NULL)
        {
            XmStringFree (xsListLabel);
            xsListLabel = XmStringCreateSimple ((char *)pszListLabel);
        }
    if (pszTextLabel != NULL)
        {
            XmStringFree (xsTextLabel);
            xsTextLabel = XmStringCreateSimple ((char *)pszTextLabel);
        }

    // Create the dialog shell widget.
    pageChooserShell = XtVaCreatePopupShell( "pageChooserShell",
            xmDialogShellWidgetClass, wParent,
            XmNshellUnitType, XmPIXELS,
            XmNtitle, "PageSelector",
            NULL );

    // Create the scrolled list widget.
    xsCancelLabel = XmStringCreateSimple ((char *) "Dismiss");
    xsCurrentPage = XmStringCreateSimple ((char *) getCurrentPage ());
    wPageChooser = XtVaCreateWidget( "pageChooser",
            xmSelectionBoxWidgetClass, pageChooserShell,
            XmNlistLabelString, xsListLabel,
            XmNcancelLabelString, xsCancelLabel,
            XmNdialogType, XmDIALOG_SELECTION,
            XmNdialogTitle, xsTitle,
     //       XmNheight, 450,
     //       XmNwidth, 479,
            XmNunitType, XmPIXELS,
            XmNmustMatch, True,
            NULL );
    if(isComplete)
        XtVaSetValues(wPageChooser,
                      XmNselectionLabelString, xsTextLabel,
                      XmNtextString, xsCurrentPage,
                      NULL);
    XmStringFree (xsCancelLabel);
    XmStringFree (xsCurrentPage);

    // Add the callbacks.
    if(isComplete)
        {
        XtAddCallback (wPageChooser, XmNapplyCallback,
                       (XtCallbackProc)chooserApplyCallback, (XtPointer)this);
        }
    XtAddCallback (wPageChooser, XmNokCallback,
                   (XtCallbackProc)chooserApplyCallback, (XtPointer)this);
    XtAddCallback (wPageChooser, XmNcancelCallback, 
                   (XtCallbackProc)chooserApplyCallback, (XtPointer)this);

// this callback blows up and I don't understand what it's trying to do(alb) 
//  XtAddCallback (pageChooserShell, XmNpopupCallback,
//                 (XtCallbackProc)popupCallback, (XtPointer)this);
    
    // Unmanage the help button and set apply as the default.
    XtUnmanageChild (XmSelectionBoxGetChild (wPageChooser,
					     XmDIALOG_HELP_BUTTON));

    if(!isComplete)
        {
        XtUnmanageChild (XmSelectionBoxGetChild (wPageChooser,
						 XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild (XmSelectionBoxGetChild (wPageChooser,
						 XmDIALOG_TEXT));
        XtUnmanageChild (XmSelectionBoxGetChild (wPageChooser,
						 XmDIALOG_APPLY_BUTTON));
        }
    else
       {
      //this was taken out so that APPLY button is not hard coded to the 
      //default button. Setting the default button is done based on  
      //the user's choice declared in the resource file.
//        XtVaSetValues (wPageChooser,
//                       XmNdefaultButton, XmSelectionBoxGetChild (wPageChooser, XmDIALOG_APPLY_BUTTON),
//                       NULL);

      //Set default button.
        XtGetSubresources(wPageChooser, (XtPointer) &buttonChoice, "subpartname",
                      "SubpartClass", resources, XtNumber(resources), NULL, 0);
        switch(buttonChoice.which_button)
            {
            case Apply:
            XtVaSetValues(wPageChooser, XmNdefaultButton,
                    XmSelectionBoxGetChild(wPageChooser, XmDIALOG_APPLY_BUTTON),
                    NULL);
            break;
            case Dismiss:
            XtVaSetValues(wPageChooser, XmNdefaultButton,
                    XmSelectionBoxGetChild(wPageChooser,XmDIALOG_CANCEL_BUTTON),
                    NULL);
            break;
            default:
            XtVaSetValues(wPageChooser, XmNdefaultButton,
                    XmSelectionBoxGetChild(wPageChooser, XmDIALOG_OK_BUTTON),
                    NULL);
            };
        }
    
    // Set the list items in the chooser.
    chooserSetPages ();
    
    // Select the current item in the list.
    chooserHighlightCurrentPage ();
    
    return (True);
}

Boolean PageManagerWidgetType::chooserSetPages (VOID)
    {
    XmStringTable    pageList;

    // Only do it if the chooser has been built.
    if (wPageChooser == NULL)
        {
            return (False);
        }
	
    // Get the page list as a string table.
    pageList = buildXmStringTable ();
    
    XtVaSetValues (wPageChooser,
                   XmNlistItemCount, lNumberOfPages,
                   XmNlistItems, pageList,
                   NULL);
    
    // Free the table.
    freeXmStringTable (pageList);
    
    return (True);
    }

//-h- int PageManagerWidgetType::getItemCount(Widget list_w)
//
//       list_w - list widget
//
//  Gets list item count
//
int PageManagerWidgetType::getItemCount(Widget list_w)
{
  int itemCount = 0;
  
  if (list_w != (Widget)NULL)
    {
      XtVaGetValues(list_w,
		    XmNitemCount, &itemCount,
		    NULL);
    }
  
  return (itemCount);
}

//-h- void PageManagerWidgetType::listUpdateSelectedList(Widget list_w)
//
//       list_w - list widget
//
//  XmListUpdateSelectedList() wrapper
//
void PageManagerWidgetType::listUpdateSelectedList(Widget list_w)
{
  if (getItemCount(list_w) > 0)
    { // Update selected list
      XmListUpdateSelectedList(list_w);
    }
  else
    { // Free selected list
      XtVaSetValues (list_w,
		     XmNselectedItems, NULL,
		     XmNselectedItemCount, 0,
		     NULL);
    }
}

VOID PageManagerWidgetType::freeXmStringTable (XmStringTable xmstItems,
                                               
                         LCOUNT lwItemCount)
{
	// Get the item count.
	if (lwItemCount == -1)
		{
			lwItemCount = lNumberOfPages;
		}
	
	// Free the strings in the table.
	while (lwItemCount--)
		{
			XmStringFree (xmstItems [lwItemCount]);
		}
	
	// Free the table.
	delete [] xmstItems;
}

XmStringTable PageManagerWidgetType::buildXmStringTable (VOID)
{
    XmString        *pageListOrg, *pageList;
    PageLinkType    *page = pages;
    LWORD             lPage;

    // Create the array of XmStrings for the list.
    if ((pageListOrg = new XmString [lNumberOfPages]) == NULL)
        {
            return (False);
        }

    // Build the list.
    pageList = pageListOrg;
    for (lPage = 0;
          lPage < lNumberOfPages;
          lPage++, pageList++, page = page->nextPage)
        {
            *pageList = XmStringCreateSimple ((char *) page->getPageName ());
        }
	
	// Return the table.
	return (pageListOrg);
}

Boolean PageManagerWidgetType::popupChooser (VOID)
   {
   if (wPageChooser != NULL)
      {
      int item_count;  // number of items in the Dialog List
      
      XtManageChild(wPageChooser);
      XtPopup(XtParent(wPageChooser), XtGrabNone);
      XtVaGetValues(XmSelectionBoxGetChild(wPageChooser, XmDIALOG_LIST),
                    XmNitemCount, &item_count, NULL);
      if(item_count == 1) // Special case - only one item in the list
          setCurrentPage((char *)currentPage->getPageName(),
                         currentPage->getPageData());

      return(True);
      }
   else
      {
      return (False);
      }
   }


Boolean PageManagerWidgetType::chooserHighlightCurrentPage (VOID)
{
    if (wPageChooser != NULL)
        {
        XmString    xsSelection;
        Widget        wList;
            
     // Select the current item in the chooser window.
        if (currentPage != NULL)
            {
            xsSelection = XmStringCreateSimple ((TEXT *) currentPage->getPageName ());
            wList = XmSelectionBoxGetChild (wPageChooser, XmDIALOG_LIST);
            XmListSelectItem (wList, xsSelection, True);
            XmStringFree (xsSelection);
					
            return (True);
            }
        else
            {
            return (False);
            }
        }
    else
        {
        return (False);
        }
}


Boolean PageManagerWidgetType::cancelCurrentPage()
    {
    if (wPageChooser == NULL || currentPage == NULL)
        return False;

    Widget wList = XmSelectionBoxGetChild (wPageChooser, XmDIALOG_LIST);
    XmListDeselectAllItems (wList); 
    Widget wText = XmSelectionBoxGetChild (wPageChooser, XmDIALOG_TEXT);
    XmTextSetString (wText, (char *) "");
    return True;
    }

Boolean PageManagerWidgetType::addPage (TEXT const *pszPageName, XtPointer pdata, 
                                        BOOL real_order, BOOL offline_edit)
{
    // Add the page.
    if (PageManagerType::addPage (pszPageName, pdata, real_order, offline_edit))
        {
        // If not an offline edit (which is the default), set the chooser's page list
        if (!offline_edit)
            {
            chooserSetPages ();
            chooserHighlightCurrentPage ();  // for Plot when pressing chooser
            }
        return (True);
        }
    else
        {
        return (False);
        }
}

Boolean PageManagerWidgetType::pageChanged (VOID)
{
    // Call the page managers function.
    PageManagerType::pageChanged ();
    
    return (chooserHighlightCurrentPage ());
}

Boolean PageManagerWidgetType::removePage (TEXT const *pszPageName, 
                                           XtPointer pdata)
{
    // Remove the page from the page manager.
    if (PageManagerType::removePage (pszPageName, pdata))
        {
            chooserSetPages ();
            return (True);
        }
    else
        {
            return (False);
        }
}


/*-h-   void disableApply ()
 *
 *  Removes the APPLY button.
 *  Should only be called before the Chooser comes up, I think.
 */

void PageManagerWidgetType::disableApply ()
    { 
    if(buttonChoice.which_button == Apply)
        XtVaSetValues(wPageChooser, XmNdefaultButton,
                      XmSelectionBoxGetChild(wPageChooser, XmDIALOG_OK_BUTTON),
                      NULL);
    XtUnmanageChild(XmSelectionBoxGetChild(wPageChooser, XmDIALOG_APPLY_BUTTON));
    }

/*-h-   void enableApply ()
 *
 *  Restores the apply button. If it was the default button, puts it back.
 */

void PageManagerWidgetType::enableApply ()
    {  
    if(buttonChoice.which_button == Apply)
      XtVaSetValues(wPageChooser, XmNdefaultButton,
                    XmSelectionBoxGetChild(wPageChooser, XmDIALOG_APPLY_BUTTON),
                    NULL);
    XtManageChild(XmSelectionBoxGetChild(wPageChooser, XmDIALOG_APPLY_BUTTON));
    }
