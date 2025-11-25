//
// Revision History
// ~~~~~~~~~~~~~~~~
// 01-10-00    VG       LTXun08637 Some tool icons don't display head number
// 03-07-95    sherryl  Added optional trying parameter to setAppTitle
// 04-25-94    alski    Made the tester name use only the leafname in
//                      setAppTitle.
// 04-22-94    alski    Created.
//

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "include/app_title.hxx"


/*-h- VOID setIconTitle (w, szAppName, nHead )
 *
 *    Widget w        - any widget in the application
 *    TEXT *szAppName - the name of the application
 *    INT nHead       - head of the tester
 *
 *  Set the standard icon title for the application.
 *
 */
VOID setIconTitle (Widget w, const char *szAppName, INT nHead )
{
    TEXT szTitle [1024];


    // Make sure we got a widget.
    if (w == NULL)
        {
        return;
        }
    
    // Get the applications shell.
    while (!XtIsShell (w))
        {
        w = XtParent (w);
        }
    
    // Form the icon title string.
    TEXT szRealApp [1024];

    sprintf ( szRealApp, "%s", szAppName );

    // convert head 2 icon names to all caps.
    if ( nHead > 1 )
      {
	int len = strlen (szRealApp);
	for ( int nn=0; nn<len; nn++ )
	  szRealApp[nn] = (char) toupper ( szRealApp[nn] );
      }
    
    // generate the string
    sprintf (szTitle, "%s head %i", szRealApp, nHead );
    
    // Set the resource.
    XtVaSetValues (w, XmNiconName, szTitle, NULL);
}

