/*
 *	Revision History
 *  ~~~~~~~~~~~~~~~~
 *
 *  97-03-31    sgorin  In addPage() alphabetical sort, sort pages that match
 *                      case insensistive case sensitive.  Use strcasecmp().
 *  96-11-22  jtao  SPR 8521: Updated functions: nextPage(), previousPage(),
 *                  firstPage(),lastPage(), addPage(), and removeExtraPages().
 *                  Added movePageToTop().
 *  96-10-07  tomb  Resolve compilation messages reported by insight of
 *                  insure++ 3.0 (SPR 9376).
 *  11-Jan-96 dano  SPR 7966.  Fixed FMRs in removeExtraPages.
 *  27-Feb-95 alb   added page data support
 *  20-Oct-94 alb   added page limit support
 *  14-Oct-94 alb   added findPage
 *  30-Jun-94 alb   pageChanged, pass back client_data even if selection is NULL
 *  07-Jun-94 alb   Added notifyCurrentPage and init bCurrent member in
 *                  constructor.  Call notify function when current page
 *                  selected if bCurrent is True (setCurrentPage)
 *  06-06-94 alb    Added client_data parameter to constructor and set 
 *                  clientData member, passed clientData to notifyCallback
 *                  in pageChanged method.
 *  03-21-94 alski  Changed the setCurrentPage method to check that a non-NULL
 *                  page was passed in.
 *  10-12-93 alski  Added the alphabetical and duplicate name functionality.
 *  10-12-93 alski  Made the setCurrentPage method call pageChanged only if the
 *                  page was truly changed.
 *  09-09-93 alski  Made removeAllPages make sure that we want to be notified
 *                  when there are no pages.
 */
#include <stdio.h>
#include <string.h>

#include "include/pagemgr.hxx"


 PageManagerType::PageManagerType (PageChangedCallbackType pccbt,
                                              XtPointer client_data)
{
    if ((notifyCallback = pccbt) == NULL)
		{
			bNotify = False;
		}
	else
		{
			bNotify = True;
		}
    pages = currentPage = NULL;
    lNumberOfPages = 0;
    bDebug = False;
	bDuplicatesAllowed = False;
	bAlphabeticalOrder = False; 
    bCurrent = False;
    clientData = client_data;
    page_limit = PM_DEFAULT_PAGE_LIMIT;
    oldest_page = NULL;
    preserve_current_pages = False;
}

Boolean PageManagerType::notifyCurrentPage (Boolean bOn)
    {  
    Boolean bCurrentVal = bCurrent;
    bCurrent = bOn; 
    return bCurrentVal;
    }

TEXT const *PageManagerType::getCurrentPage (VOID)
    {
        if (currentPage != NULL)
            return (currentPage->getPageName ());
        else
            return (NULL);
    }
    
Boolean PageManagerType::nextPage (VOID)
{
    if (currentPage != NULL) // If a page is current...
        {
            if (currentPage->nextPage == NULL) // If it doesn't have a next...
                {
                    if (pages == NULL) // If there are no pages...
                        {
                            currentPage = NULL;
                            return (False);
                        }
                    else // Otherwise, set the top page current.
                        {
                            if (lNumberOfPages == 1) // If this is the only page...
                                {
                                    return (True);
                                }
                            else
                                {
				currentPage = pages;
				movePageToTop(currentPage->getPageName());
				    pageChanged ();
                                    return (True);
                                }
                        }
                }
            else // Otherwise, set current to its next.
                {
		currentPage = currentPage->nextPage;
		movePageToTop(currentPage->getPageName());//spr 8521
		    pageChanged ();
                    return (True);
                }
        }
    else // Otherwise, see if there are even any pages.
        {
            if (pages != NULL)
                {
		 currentPage = pages;
		 movePageToTop(currentPage->getPageName());//spr 8521
		    pageChanged ();
                    return (True);
                }
            else
                {
                    currentPage = NULL;
		    pageChanged ();
                    return (False);
                }
        }
}
    

Boolean PageManagerType::addPage (TEXT const *pszPageName, XtPointer pdata, 
                                  BOOL real_order, BOOL offline_edit)
    {
    PageLinkType    *newPage;
    PageLinkType    *page = pages;

    // Make sure the page name is valid.
    if (pszPageName == NULL || strlen (pszPageName) == 0)
        {
	return (False);
        }

    if (preserve_current_pages && lNumberOfPages == page_limit)
        return False;
    
    // Make sure that the page doesn't exist if duplicates are not allowed.
    while (page != NULL && !bDuplicatesAllowed)
        {
	if (strcmp (page->getPageName(), pszPageName) == 0)
	    {
	    return (False);
	    }
	page = page->nextPage;
        }
    
    // Allocate a new one and set its name.
    if ((newPage = new PageLinkType) == NULL)
        {
	return (False);
        }
    newPage->setPageName (pszPageName); 
    newPage->protectPage (False); 
    newPage->setPageData (pdata);
    
    // Add it to the list in the appropriate manner.
    if (!bAlphabeticalOrder)
	{
	//default for real_order=0, i.e., add pages in stack model when
	//loading the chooser inititally.
	//Otherwise, move the top element to bottom and add the new one
	//at the top. - spr 8521
	if(real_order)
	    {
	    // move the header to the end 
	    if(pages && pages->nextPage)
		{
		PageLinkType *temp_ptr = pages->nextPage;
		pages->nextPage->previousPage = NULL;
		pages->nextPage = NULL;
		pages->previousPage = oldest_page;
		oldest_page->nextPage = pages;
		oldest_page = pages;
		pages = temp_ptr;
		}
	    }
	     
	
	// Set up the new page on the top of the pile.
	newPage->nextPage = pages;
	newPage->previousPage = NULL; // We are at the top.
			
	// Link in the new page. If there were already pages in the list, then
	// set the proper previous page for the pages in the list.
	if (pages != NULL)
	    {
	    pages->previousPage = newPage;
	    } 
	else
	    oldest_page = newPage;

	pages = newPage;
	}
    else
	{
	PageLinkType	*alphaPage = pages;
			
	// See if there are any pages in the list.
	if (alphaPage != NULL)
	    {
	    // Find where the new page fits in.
	    while (True)
		{
        int cmp;

        const char *name = alphaPage->getPageName();

		if (!(cmp = strcasecmp(name, (char *)pszPageName)))
            // Case-insensitive strings are the same, so compare case-sensitive
            cmp = strcmp(name, pszPageName);

        // See if it fits in.
		if (cmp > 0)
		    {
		    // Setup the new pages links.
		    newPage->previousPage =
			alphaPage->previousPage;
		    newPage->nextPage = alphaPage; 
									
		    // Reset the exisiting links.
		    if (newPage->previousPage != NULL)
			{
			newPage->previousPage->nextPage =
			    newPage;
			}
		    else
			{
			// Make the new page the top of the list.
			pages = newPage;
			}
		    if (newPage->nextPage != NULL)
			{
			newPage->nextPage->previousPage =
			    newPage;
			}
									
		    // We are done.
		    break;
		    }
							
		// See if we hit the bottom of the list.
		if (alphaPage->nextPage == NULL)
		    {
		    // Link it in the bottom.
		    alphaPage->nextPage = newPage;
		    newPage->previousPage = alphaPage;
		    newPage->nextPage = NULL;
		    oldest_page = newPage;    //for spr 8521							
		    // We are done.
		    break;
		    }
		else
		    {
		    // Go on to the next page.
		    alphaPage = alphaPage->nextPage;
		    }
		}  

                                      
	    }
	else // Make the new list -- adding alphabeticaly (sic)
	    {
	    pages = newPage;
	    newPage->nextPage = NULL;
	    newPage->previousPage = NULL;
	    oldest_page = newPage;
	    }
	}
    
    // Bump the page count.
    lNumberOfPages++;
    
    // Debug message.
    if (bDebug)
        {
	printf ("PM: Added page \"%s\"\n", pszPageName);
        }
    
    // If not an offline edit (which is the default), go to new page
    if (!offline_edit)
        setCurrentPage (newPage->getPageName (), pdata);
    removeExtraPages();
    
    return (True);
    }

Boolean PageManagerType::removePage (TEXT const *pszPageName, XtPointer pdata)
{
    PageLinkType    *page = pages;

    /*
     *    Make sure the page name is valid.
     */
    if (pszPageName == NULL || strlen (pszPageName) == 0)
        {
            return (False);
        }
    
    /*
     *    Debug message.
     */
    if (bDebug)
        {
            printf ("PM: Remove page \"%s\"\n", pszPageName);
        }

    /*
      *    Make sure that the page exists.
     */
    while (page != NULL)
        {
            if (strcmp (page->getPageName(), pszPageName) == 0)
                { 
                if (pdata && page->getPageData() != pdata) 
                    {
                    page = page->nextPage;
                    continue; 
                    }
                    /*
                     *    If there is a next page, make its previous page pointer correct.
                     */
                    if (page->nextPage != NULL)
                        {
                            page->nextPage->previousPage = page->previousPage;
                        }
                    
                    /*
                     *    If the is a previous page, make its next page correct. Otherwise,
                     *     make the next page the top of the list because the current page
                     *    was the top of the list.
                     */
                    if (page->previousPage != NULL)
                        {
                            page->previousPage->nextPage = page->nextPage;
                        }
                    else
                        {
                            pages = page->nextPage;
                        }

                    /*
                     *    If the current page is the page that was deleted, make the
                     *    next page the current page. If we don't have a next page,
                     *     then notify.
                     */
                    if (page == currentPage)
                        {
                            if (!nextPage ())
                                {
                                    pageChanged ();
                                }
                        }
                    
                    /*
                     *    Delete the page.
                     */ 
                    if (page == oldest_page)
                        oldest_page = page->previousPage;
                    delete page;

                    /*
                     *    Bump the page number count.
                     */
                    lNumberOfPages--;

                    return (True);
                }
            page = page->nextPage;
        }

    return (False);
}

PageManagerType::~PageManagerType ()
{
     PageLinkType    *nextPage;
    
    /*
     *    Delete the linked list.
     */
    reset ();
    while (currentPage != NULL)
        {
        nextPage = currentPage->nextPage;
        if (bDebug)
            {
                printf ("PM: Destructor deleted \"%s\"\n", currentPage->getPageName ());
            }
        delete currentPage;
        currentPage = nextPage;
        }
    oldest_page = NULL;
}
/* Boolean PageManagerType::movePageToTop(TEXT const *PageName)
 *
 *  PageName - the page to move to the top/front of the linked list
 *
 *  Moves the page PageName to the top/front of the linked list
 *  Added this method for spr 8521
 */

Boolean PageManagerType::movePageToTop(TEXT const *PageName)
    {

    if(!PageName||!pages)
	return False;

    PageLinkType *page = (PageLinkType *)locatePage ((TEXT*)PageName); 
    if(!page)
	return False;
	 
    if(!page->previousPage)
	return False;   // page is already at the top
    else
	{
	if(page->nextPage)  // not the last page
	    {
	    page->previousPage->nextPage = page->nextPage;
	    page->nextPage->previousPage = page->previousPage;
	    }
	else
	    {
	    page->previousPage->nextPage = NULL;
	    oldest_page = page->previousPage;
	    }

	//move the original header to the end
	if(pages->nextPage)
	    {
	    PageLinkType *temp_ptr = pages->nextPage;
	    pages->nextPage->previousPage = NULL;
	    pages->nextPage = NULL;
	    pages->previousPage = oldest_page;
	    oldest_page->nextPage = pages;
	    oldest_page = pages;  // set end pointer
	    pages = temp_ptr;
	    }
	     
	// move the page to header
	page->nextPage = pages;
	pages->previousPage = page;
	page->previousPage = NULL;
	pages = page;  // set head pointer
	return True;
	}   
    }


Boolean PageManagerType::setCurrentPage (TEXT const *pszPageName, XtPointer pdata)
{
    PageLinkType    *page = pages;
    
    /*
     *    Search from the top of the list for the given page.
     */
    while (page != NULL && pszPageName)
        {
            if (strcmp (page->getPageName (), pszPageName) == 0)
                { 
                if (pdata && pdata != page->getPageData())
                    {
                    page = page->nextPage;
                    continue;
                    }
                    /*
                     *    We found the page, call the notification call back
					 *    if it is not the current page.
                     */
		if (currentPage != page)
		    {
		    currentPage = page;
		    pageChanged ();
		    }
		else if (bCurrent)
		    pageChanged ();

		
		return (True);
                }
            page = page->nextPage;
        }
    
    /*
     *    We didn't find the specified page.
     */
    return (False);
}

Boolean PageManagerType::pageChanged (VOID)
{
    if (bNotify)
        {
        if (currentPage != NULL)
            {
            notifyCallback (currentPage->getPageName (), clientData);
            }
        else
            {
            notifyCallback (NULL, clientData);
            }
        }
    
    return (True);
}

Boolean PageManagerType::notifyOnChange (BOOL bOn)
{
    bNotify = (Boolean) bOn;
    
    return (True);
}

VOID PageManagerType::removeAllPages (VOID)
{
    BOOL    bOldNotify = bNotify;
    
    // Turn off the notification.
    bNotify = False;
    
    // Remove all of the pages.
    while (lNumberOfPages > 0)
        {
            removePage (currentPage->getPageName ());
        }
    
    // Restore the notification.
    bNotify = (Boolean) bOldNotify;
    
    // Make sure the current page is NULL.
    if (currentPage == NULL && bNotify)
        {
            pageChanged ();            
        }
} 


/*-h- XtPointer *locatePage (name)
 *    TEXT *name  -- name of page
 *
 *  Returns address of page named 'name'.  Returns NULL if no such page. 
 *  An opaque pointer is returned since otherwise the 6.9 compiler warns about
 *  accessing a nested class.  Caller casts return to (PageLinkType *).
 */

XtPointer PageManagerType::locatePage (TEXT *name)
    {
    if (!name)
        return NULL;

    for (PageLinkType *page = pages; page; page = page->nextPage)
        if (strcmp (name, page->getPageName()) == 0)
            return (XtPointer)page;

    return NULL;
    }


/*-h-   VOID removeExtraPages()
 *
 * Removes pages starting with the oldest until page limit is no longer exceeded.
 * Will not remove the current page or a protected page.
 */

VOID PageManagerType::removeExtraPages()
    {  

    PageLinkType *p, *p1;

    //original code removed to fix spr 8521
//     for (p = oldest_page; p && lNumberOfPages > page_limit; p = p1)
//         { 

//         p1 = p->previousPage;

//         if (p == currentPage || p->protectedPage())
//             continue; 

//         if (p1)
//             p1->nextPage = p->nextPage;
//         else  // This and the next line were added to fix FMRs in Purify
//             pages = p->nextPage; /* deleting top of list, make a new top */
            

//         if (p->nextPage)
//             p->nextPage->previousPage = p1;

//         if (p == oldest_page)
//             oldest_page = p1;  

//         delete p;

//         lNumberOfPages --;
//         }
    
    //following code was added for spr 8521
    if(!pages->nextPage)
	return;
    for (p = pages->nextPage; p && lNumberOfPages > page_limit; p = p1)
	{ 
	p1 = p->nextPage;
        if (p == currentPage || p->protectedPage())
            continue; 

        if (p1)
	    p1->previousPage = p->previousPage;
        else  
             oldest_page = p->previousPage;
	
	if (p->previousPage)
            p->previousPage->nextPage = p1;

        delete p;

        lNumberOfPages --;
	
        }
    }
