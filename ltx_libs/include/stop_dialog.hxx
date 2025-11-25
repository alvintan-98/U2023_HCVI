// stop_dialog.hxx -- header for StopDialog class  

#ifndef STOP_DIALOG_HXX
#define STOP_DIALOG_HXX  


#ifdef CLASSDOC

NAME
    StopDialog

SYNOPSIS  
    A StopDialog is a non-modal message dialog with no symbol and a single button
labeled "Stop" by default.   Clicking the Stop button both dismisses the dialog 
and arranges that the isStopped() method described below will return True.  
StopDialogs are intended for use by applications offering lengthy operations which
the user may wish to cancel.  The application must call the isStopped() method
periodically in the code that implements the operation.  If the application
completes the operation without a stop request, it should dismiss the dialog
with the hide() method also described below.

    The main purpose of this class is to provide a way to cancel an operation
while its implementing code is running and before returning to the main
event loop.  Under normal conditions, the mouse click would not be seen while
this code was running.

METHODS
    StopDialog (Widget parent, TEXT *title = NULL, 
                            INT min_width = 400, TEXT *button_label = NULL);
        - parent: the widget that will serve as the parent of the dialog
        - title:  the title of the dialog
        - min_width: minimum width of dialog in pixels 
        - button_label: label of stop button (default "Stop")

    VOID setMessage (TEXT *format, ...)
        - format: printf-style format string

        Sets the message that will be displayed by the dialog.  Can be
        changed dynamically.  Takes variable number of arguments which match
        the format string.  The message can contain newlines.

    Boolean isStopped()

        Returns True after the user clicks the stop button.

    VOID display()

        Pops up the dialog.

    VOID hide()

        Pops down the dialog. 

    Boolean isDisplayed()

        Returns True if the dialog is displayed and False if not. 

    VOID setStopped (Boolean s)
        
        Sets stopped member to s.

EXAMPLE
       
#include <util/ltx_trans_path.h>
    #include "include/stop_dialog.hxx"
    VOID do_a_lengthy_task()
        {
        static StopDialog *sd = NULL; 
        extern Widget my_top_shell; 
        Boolean done = False;
        int count = 0;

        if (!sd)
            sd = new StopDialog (my_top_shell, "Cancel Lengthy Task");
        sd->setMessage ("Lengthy task in progress"); 
        sd->display();

        while (!done)
            {
            if (sd->isStopped()) // dialog hides itself
                break;
            sd->setMessage ("I have completed\n%0d loops", count); 
            count ++; 

            // do_something_that_takes_time() should not be so lengthy that
            // there is a visible delay between clicking stop button and
            // the task actually stopping which user sees as dialog going
            // away.  In practice, this time is about one-third of a second.
            // Longer than that is perceptible.

            done = do_something_that_takes_time ();
            }
         
        // If user did not click stop, dialog will remain until you dismiss
        // it.  If user clicked stop, dialog is already dismissed, but hide()
        // knows this and returns after doing nothing.

        sd->hide();
        }  

    #define INTERVAL 10000    // This is the crucial parameter determining
                              // how often isStopped() is called above.
    Boolean do_something_that_takes_time ()
        {
        static int count = 0;

        for (int i = 0; i < INTERVAL; i++) 
            {
            count++;
            if (count == 100 * INTERVAL)
                return True;
            }

        return False;
        }
            
NOTES
    The operation which will be potentially canceled should not itself generate
    X events unless variable delays can be tolerated between the time the
    stop button is pressed and the time that method isStopped() returns True.
    Generation of X events causes uncertain results.  While changing the
    message of the stop dialog dynamically generates events, this appears to
    work reliably.

    If the user dismisses the stop dialog with the MWM menu close item, 
    isStopped() will always return False; the operation runs to completion
    in this case.

HISTORY
    95-04-25    alb     Created.
    
#endif // CLASSDOC

#include <Xm/Xm.h>
#include "include/ltx_std.h"

class StopDialog
    {
    Widget sdiag;       // the message box dialog
    Widget ok_button;   // the dialog stop button
    Boolean displayed;  // set to True when dialog pops up
    Boolean stopped;    // True after stop button clicked
    XtAppContext app_context;
     
                  
    public: 

    StopDialog (Widget parent, TEXT *title=NULL, INT min_width = 400,
                 TEXT *button_label = NULL);

    ~StopDialog(){}
    Boolean isDisplayed()
        { return displayed; } 
    VOID hide();  
                
    // Following should not be called from external code.
    // They are public because they are called from callbacks.

    VOID stop()
        { stopped = True; }
        
    VOID setDisplayed (Boolean d)
        { displayed = d; } 

    VOID setStopped (Boolean s)
        { stopped = s; }

    };

#endif // STOP_DIALOG_HXX    
