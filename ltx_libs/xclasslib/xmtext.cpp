/* Revision History
 *
 *  23-May-94   alb     fixed gnu warnings
 *
 */


#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <string.h>

#include "include/ltx_std.hxx"
#include "include/ltx_std.h"


//-----------------------------------------------------------------------------
//
// Functions to support the Motif standard text widget.
//
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//
// Return a boolean indicating whether the specified search for text within a
// text widget was successful.
//
//-----------------------------------------------------------------------------

Boolean xmtextFindText (Widget wTextWidget, String pszSearchText,
						Boolean bCaseSensitive, Boolean bForward,
						Boolean bSelect)
{
    CompareFunc compare = NULL; 
    TEXT    *pTextOrg, *pText, *pTextEnd;
    Boolean  bFound = False;
    INT      nSearchTextLength = strlen (pszSearchText);
	
	// Make sure it is a text widget.
	if (!XmIsText (wTextWidget))
		{
			return (False);
		}
    
    // Setup the search function.
    compare = (bCaseSensitive ? strncmp : strncasecmp);
    
    // Get the text.
    XtVaGetValues (wTextWidget, XmNvalue, &pTextOrg, NULL);
    
    // Set up the pointers.
    pText = pTextOrg + XmTextGetInsertionPosition (wTextWidget);
    bForward ? pText++ : pText--;
    pTextEnd = (bForward ? pTextOrg + XmTextGetLastPosition (wTextWidget) -
                nSearchTextLength : pTextOrg - 1);
    
    // Search for the string.
    while (pText != pTextEnd && !bFound)
        {
            // Do the comparison.
            if (compare (pText, pszSearchText, nSearchTextLength) == 0)
                {
                    bFound = True;
                }
            else // Bump the search position.
                {
                    bForward ? pText++ : pText--;
                }
        }
    
    // If we found something, then set the position and highlight the text.
    if (bFound)
        {
            // Set the new selection if we are asked to.
            if (bSelect)
                {
                    XmTextSetSelection (wTextWidget, pText - pTextOrg,
                                        pText - pTextOrg + nSearchTextLength,
                                        CurrentTime);
                }
            
            // Position the insert so that the cursor is at the front.
            XmTextSetInsertionPosition (wTextWidget, pText - pTextOrg);
        }
    
    // Free the text.
    XtFree (pTextOrg);
    
    return (bFound);
}

