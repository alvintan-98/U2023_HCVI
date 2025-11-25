//
// pmon - a tool to passivly monitor X properties.
//
// Revision History
// ~~~~~~~~~~~~~~~~
// 96-10-07    tomb     Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
// 05-20-94    alb      changed cast on arg 5 of XtAppInitialize from Cardinal *
//                      to int * 
// 05-16-94    alski    Fixed bug on the Sun platform.
// 05-16-94    alski    Created.

#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>

#include "include/context.hxx"
#include "include/sts.hxx"

TEXT    *szPropertyName = NULL;
TEXT    *szDefaultPropertyValue = (TEXT *) "";
INT      nInterval = 10000;
CONTEXT  cProps;
BOOL     bVerbose = NO;

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Called when the property is to be refreshed
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
VOID updateCallback (XtPointer cd, XtIntervalId *)
    {
    TEXT     *szPropertyValue, *szPropertyValueOrg;
    Widget    w = (Widget) cd;
    XmString  xmsCurrentPropertyValue;
    TEXT     *szCurrentPropertyValue;

    // Get the current value.
    XtVaGetValues (w,
                   XmNlabelString, &xmsCurrentPropertyValue,
                   NULL);
    XmStringGetLtoR (xmsCurrentPropertyValue, XmSTRING_DEFAULT_CHARSET,
                     &szCurrentPropertyValue);
    XmStringFree (xmsCurrentPropertyValue);
    
    if (bVerbose)
        {
        printf ("update: \"%s\" (\"%s\") ", szPropertyName,
                szCurrentPropertyValue);
        }
    
    cProps.get_property (szPropertyName, &szPropertyValueOrg);
    if (szPropertyValueOrg == NULL)
        {
        szPropertyValue = szDefaultPropertyValue;
        }
    else
        {
        szPropertyValue = szPropertyValueOrg;
        }

    // If they are not the same, set it.
    if (szPropertyValue != NULL &&
        strcmp (szCurrentPropertyValue, szPropertyValue) != 0)
        {
        XmString     xmsLabel;
        
        xmsLabel = XmStringCreateSimple (szPropertyValue);
        XtVaSetValues (w,
                       XmNlabelString, xmsLabel,
                       NULL);
        XmStringFree (xmsLabel);

        if (bVerbose)
            {
            printf ("set to \"%s\"\n", szPropertyValue);
            }
        }
    else
        {
        if (bVerbose)
            {
            printf ("is the same\n");
            }
        }
    
    // Free what we have to.
    if (szPropertyValueOrg != NULL)
        {
        XFree (szPropertyValue);
        }
    XtFree (szCurrentPropertyValue);
    
    XtAppAddTimeOut (XtWidgetToApplicationContext (w), nInterval,
                     updateCallback, (XtPointer)w);
    }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Processes the command line arguments
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
VOID getArgs (INT argc, TEXT **argv)
    {
    BOOL bUsage = NO;

    //
    // -interval <interval> - set the refresh interval (in seconds)
    // <property>           - specifies the property to monitor
    // -default <string>    - specifies what to show when there is no value set
    //
    
    // Get the arguments.
    while (--argc)
        {
        argv++;
        if (strcmp (*argv, "-interval") == 0)
            {
            if (argc == 1)
                {
                fprintf (stderr, "Error: the \"-interval\" switch requires an interval value in seconds\n");
                bUsage = YES;
                break;
                }
            else
                {
                argv++;
                argc--;
                nInterval = atoi (*argv) * 1000;
                }
            }
        else if (strcmp (*argv, "-default") == 0)
            {
            if (argc == 1)
                {
                fprintf (stderr, "Error: the \"-default\" switch requires a string\n");
                bUsage = YES;
                break;
                }
            else
                {
                argv++;
                argc--;
                szDefaultPropertyValue = *argv;
                }
            }
        else if (strcmp (*argv, "-v") == 0)
            {
            bVerbose = YES;
            }
        else if (strcmp (*argv, "-?") == 0 || strcmp (*argv, "-help") == 0)
            {
            bUsage = YES;
            }
        else if (*argv [0] == '-')
            {
            fprintf (stderr, "Error: unknown switch \"%s\"\n", *argv);
            bUsage = YES;
            break;
            }
        else
            {
            if (szPropertyName != NULL)
                {
                fprintf (stderr, "Error: can only monitor one property, you tried \"%s\" and \"%s\"\n", szPropertyName, *argv);
                bUsage = YES;
                break;
                }
            else
                {
                szPropertyName = *argv;
                }
            }
        }

    // Do the usage if we need to.
    if (bUsage || szPropertyName == NULL)
        {
        fprintf (stderr, "\nUsage: pmon <property> [-interval <interval>] [-default <string>]\n");
        fprintf (stderr, "\nSwitches: -interval - specifies the refresh interval in seconds.\n");
        fprintf (stderr, "          -default  - specifies the default string to display if the\n");
        fprintf (stderr, "                      property is not set\n");
        fprintf (stderr, "\npmon is used to monitor X properties. It will update the\n");
        fprintf (stderr, "property every time the interval expires (default is 10 seconds).\n");
        exit (1);
        }
    
    }

//~~~~~~~~~~~~~~~~~~~~~~~~
// Application entry point
//~~~~~~~~~~~~~~~~~~~~~~~~
int main (INT argc, TEXT **argv)
    {
    Widget		  wTopLevel;
	XtAppContext  appContext;
    Widget        wLabel;
	
	// Create the top level.
	wTopLevel = XtAppInitialize (&appContext, "Pmon", NULL, 0,
								 (int *) &argc, argv, NULL, NULL, 0);

    // Get the arguments.
    getArgs (argc, argv);

    // Output some info.
    if (bVerbose)
        {
        INT    nSeconds = nInterval / 1000;
        
        printf ("Monitoring \"%s\" every %i seconds (default is \"%s\")...\n",
                szPropertyName, nSeconds, szDefaultPropertyValue);
        }

    wLabel = XmCreateLabel (wTopLevel, (char *) "label", NULL, 0);
    XtManageChild (wLabel);

    updateCallback ((XtPointer)wLabel, NULL);

    XtRealizeWidget (wTopLevel);
    
    XtAppMainLoop (appContext);

    return (0);

    }


