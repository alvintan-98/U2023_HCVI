#ifndef _PAGEMGR_HXX
#define _PAGEMGR_HXX

#ifdef CLASSDOC

CLASS NAME    PageManagerType
    
USES        The page manager is used to handle a list of "pages" (actually
            strings). An owner can add and remove "page" to the list. He can
            also walk through the pages by using several navigation functions
            such as nextPage and previousPage. The page manager maintains a 
            context of what is the current "page". When ever the "current page"
            is changed, the object will inform the owner through a callback
            if the owner so chooses.
                
            An example usage of this might be in a debugger. The page manager
            could be used to maintain the current procedure that is being
            viewed. This procedure could be one of many procedures that the 
            debugger has given the page manager to manage.
    
PROPERTIES    Current Page -    TEXT *getCurrentPage (VOID)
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
    
METHODS     Construction - Requires a PageChangedCallbackType (see EVENTS),
                           which will be called, if the owner chooses, when
                           the current page is changed.

            Pages - Boolean addPage (TEXT *pszPageName)
                    Boolean removePage (TEXT *pszPageName) 
                    Boolean findPage (TEXT *name);
                    VOID removeAllPages (VOID);
                    Boolean nextPage (VOID)
                    Boolean previousPage (VOID)
                    Boolean firstPage (VOID)
                    Boolean lastPage (VOID) 
                    VOID pageLimit (LWORD limit);
                       -- sets maximum number of displayable pages to 'limit'
                       -- addPage will oldest pages if limit exceeded
                    LWORD pageLimit()
                       -- returns current page limit
                    VOID removeExtraPages()
                       -- removes oldest pages until pageLimit not exceeded.

                The owner can navigate through the list of pages that the object
                is managing. addPage will make the new page the current page. If
                removePage is called with the current page, then the current page
                will be changed to the next page. If notification is on, then
                anytime that these functions is called, the owner will be notified.
                Any changes made to the pages will be displayed real-time in the
                chooser widget.
                        
            Modes - VOID debug (BOOL bOn)
                        Toggle the production of debug output from the methods
                        in the class.
                    Boolean notifyOnChange (BOOL bOn)
                        Toggle whether to notify the owner when a page has been
                        changed.
                    Boolean allowDuplicatePageNames (Boolean bAllowThem)
                        Toggle the allowance of the owner to enter duplicate
                        pages to the list.
                    Boolean addPagesAlphabeticaly (Boolean bAlphabetical)
                        Toggle whether the pages should be maintained
                        alphabeticaly. If there is an existing list, though, it
                        is not put into alphabetical order. Only new pages added
                        will be sorted from the top.  
                    Boolean notifyCurrentPage (BOOL bOn)
                        Call notify function even when the current page is
                        selected.  Ordinarily, the notify function is not
                        called under these conditions.

    
EVENTS        Current Page Changed -
                When ever the current page is changed, either through the chooser
                widget or by the owner, the norification procedure set in the
                constructor will be called if the owner chooses. The callback
                type prototype for handling the notification is as follows:

                    Boolean (*PageChangedCallbackType)(TEXT const *pszPageName);
                
EXAMPLE        // See the test case for the class for a more comprehensive example    
    
            // Forward declarations
            PageChangedCallbackType    pageChanged;
            
            // Create our page manager
            PageManagerType            pm (pageChanged);

            main ()
            {
                // Manage some pages
                pm.addPage ("on_start");
                pm.addPage ("on_stop");
                pm.addPage ("on_load");
                pm.addPage ("on_halt");
                pm.addPage ("on_fault");
            
                // Go to the top page.
                pm.firstPage ();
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
                        
HISTORY

            97-02-28    jtao     SPR 9943: Added getAlphaPageOrder() to maintain
                                 alphabetic order in the chooser.
            96-11-22    jtao     SPR 8521: Added movePageToTop() and real_order 
                                 flag to addPage().
            27-Feb-95   alb      Added support for page data.
            20-Oct-94   alb      Added page_limit and oldest_page members,
                                 added page_number member to pagelink, added
                                 related prototypes
            14-Oct-94   alb      Added findPage
            06-06-94    alb      Added client_data parameter to 
                                 definition of PageChangecallback and
                                 client_data parameter to constructor.
                                 added clientData member to class;
                                 added notifyCurrentPage method and 
                                 bCurrent member.
            03-21-94    alski    Made the destructor virtual.
	        10-12-93    alski    Added the ability to make the page manager
                                 non-unique.
                                 Added the ability to add page in alphabetical
                                 order.
            06-16-93    alski    Made the pageChanged function virtual so that
                                 the derived classes can use their own.
            06-14-93    alski    Moved the widget stuff to the derived
                                 PageManagerWidgetType class.
            06-03-93    alski    Added removeAllPages () to the public interface.
            03-22-93    alski    Created.
    
#endif // CLASSDOC

    
#include <Xm/Xm.h>
#include <Xm/DialogS.h>
#include <Xm/MenuShell.h>
#include <Xm/SelectioB.h>

#include "stdlib.h"
#include "ltx_std.h"


/*
 *    Some implementation specific definitions.
 */
#define PM_MAX_PAGE_NAME_LEN    512 
#define PM_DEFAULT_PAGE_LIMIT 0xffffffff

    
/*
 *    Define the call back function type for the manager.
 */
typedef Boolean (*PageChangedCallbackType)(TEXT const *pszPageName, 
                                           XtPointer client_data);
#define STATIC_MEMBER static


/*
 *    Page Manager Class Definition.
 */
class PageManagerType
{
public:
    
    // Class Functions
    PageManagerType (PageChangedCallbackType pccbt = NULL,
                                 XtPointer client_data = NULL);
    virtual ~PageManagerType ();

    // Page Management Member Functions
    Boolean addPage (TEXT const *pszPageName, XtPointer pdata = NULL,
		     BOOL real_order = NO, BOOL offline_edit = NO);
    Boolean removePage (TEXT const *pszPageName, XtPointer pdata = NULL); 
    LWORD getNumberOfPages (VOID) {return (lNumberOfPages);};
    Boolean setCurrentPage (TEXT const *pszPageName, XtPointer pdata = NULL);
    TEXT const *getCurrentPage (VOID);
    VOID removeAllPages (VOID); 
    VOID removeExtraPages();
    
    // Mode Functions
    VOID debug (BOOL bOn) {bDebug = (Boolean) bOn;};
    Boolean notifyOnChange (BOOL bOn);
    Boolean notifyCurrentPage (Boolean bOn);

    // Page Navigation Member Functions
    Boolean nextPage (VOID);
    XtPointer locatePage (TEXT *name); 
    Boolean movePageToTop (TEXT const *PageName);//for spr 8521
    BOOL getAlphaPageOrder(VOID){return bAlphabeticalOrder;} 
        
protected:
    
    // Classes
    class PageLinkType
    {
    public:
        
        // Data
        PageLinkType    *nextPage;
        PageLinkType    *previousPage;     
        Boolean         protected_page;
        XtPointer       page_data;
        
        // Functions
        VOID setPageName (TEXT const *pszPageName)
            {
                // Don't overflow.  2004-08-13 jhj (spr 90952)
                strncpy ((char *)szPageName, (char *)pszPageName, sizeof(szPageName));
                szPageName[sizeof(szPageName)-1] = '\0';
            }
        TEXT const *getPageName (VOID) {return (szPageName);}; 
        VOID protectPage (Boolean protect)
            { protected_page = protect; } 
        Boolean protectedPage ()
            { return protected_page; }
        VOID setPageData (XtPointer pdata)
            { page_data = pdata; }
        XtPointer getPageData ()
            { return page_data; }
            
        
    private:
        
        // Data
        TEXT             szPageName [PM_MAX_PAGE_NAME_LEN];
    };
    
    // Data
    PageChangedCallbackType  notifyCallback;
    PageLinkType            *pages;
    PageLinkType            *currentPage;
    LWORD                    lNumberOfPages;
    XtPointer               clientData;  
    LWORD                   page_limit;
    PageLinkType           *oldest_page;
    Boolean                preserve_current_pages;
    
    // Mode Variables
    Boolean                  bAlphabeticalOrder;
    Boolean                  bDuplicatesAllowed;
    Boolean                  bDebug;
    Boolean                  bNotify; 
    Boolean                  bCurrent;
    
    // Functions
    VOID reset (VOID) {currentPage = pages;};
    virtual Boolean pageChanged (VOID);  
     
};

#endif // _PAGEMGR_HXX
