#ifndef _TPAD_HXX_
#define _TPAD_HXX_

/* NAME: TranscriptPad */
#include <Xm/Xm.h>

#include "include/opad.hxx"
#include "include/ipad.hxx"
   
class TranscriptPad
{
   /* DESCRIPTION:
   
   A transcript pad consists of a manager widget wrapped around an output 
   pad and an input pad.  It provides no additional functionality above
   the input and output pads with the exception of the again member function.
   
   It gives public access to the manager widget which is created to 
   constrain the input pad and output pad.  This allows the owner to
   augment the contents of the transcript pad.
   
   Input that is activated in the input pad is not automatically appended
   into the output pad.  This must be done by the owner.  See the example 
   below.
   
   */

public:
   
   // Class Functions
   TranscriptPad (Widget wParent,
                              const char* szNameTemplate,
                              XtCallbackProc icbt,
                              XtPointer client_data,
                              String szInputPadLabel = NULL,
                              Boolean showInputPad = True,
                              Widget (*ipad_hook_proc) (
                                  const InputPad *pad,
                                  const char* class_prefix,
                                  Boolean *manage_text) = NULL);
       /*
        * The constructor will create the paned window as a child of the 
        * specified parent. The paned window will then be used as the parent
        * of the pads. The additional parameters are passed along to the 
    * pads.  The names for the widgets are derived from the name 
    * template as follows:
        *
        *  1) <name>PanedWindow (XmPanedWindow)
        */
   
   ~TranscriptPad ()
       /* Destroy the widgets created for the class.
        */
    {
    // Delete the pads.
    delete ipad;
    delete opad;
    XtDestroyWidget(wPanedWindow);
    }
   
   // Manager Widgets
   Widget wPanedWindow;
  
   // The Pads
   InputPad  * ipad;
   OutputPad * opad;
   
    // Manage/unmanage InputPad
    VOID   manageInputPad ()
    {
    XtManageChild (ipad->wForm);
    isInputPadManaged = True;
    if (XtIsManaged(ipad->wTextField))
        XmProcessTraversal(ipad->wTextField, XmTRAVERSE_CURRENT);
    }


    VOID unmanageInputPad ()
    {
    XtUnmanageChild (ipad->wForm);
    isInputPadManaged = False;
    }

   VOID   toggleInputPad ()
    {
    if (isInputPadManaged)
        unmanageInputPad ();
    else
        manageInputPad ();
    }
   
   
    // Widget Check

    // Given a widget, returns a boolean indicating whether the widget 
    // was created as part of the class.   

    Boolean isWidgetMember (Widget w)
    {
    return ((wPanedWindow == w) ||
            ipad->isWidgetMember(w) ||
            opad->isWidgetMember(w));
    }

    Boolean isInputPadManaged;

   /* CALLBACKS: None */

   /* ACTIONS: None */
                
   /* EXAMPLES:
      
   TranscriptPad * tpad;
   
   main ()
   {            
      wTopLevel = XtAppInitialize (...);
      wMainWindow = XtCreateManagedWidget ("main", xmMainWindowWidgetClass,
                       wTopLevel, ...);
      tpad = new TranscriptPad (wMainWindow, "Input", 
                (XtCallbackProc)inputCallback, NULL,
                "Input:");
      XtAppMainLoop (...);
   }
   
   VOID inputCallback (Widget, String szInput, XtPointer)
   {
      printf ("Input: %s\n", szInput);
      
      // Append the text to the output pad in the transcript pad.
      tpad->opad->appendTextWithNewLine (szInput);
      
      return (True);
   }
   
   */
            
private:
   
};

/* SEE ALSO: 
   
    XmPanedWindow
    InputPad
    OutputPad
    
KEYWORDS
    TranscriptPad
            
REVISION HISTORY
    96-10-28    sgorin  Made isInputPadManaged public for tif upgrade.
    96-10-23    sgorin  Added ipad_hook_proc to TranscriptPad prototype.
                        The following are now inline functions: destructor,
                        manageInputPad(), unmanageInputPad(), toggleInputPad(),
                        and isWidgetMember()
                        Destroy paned window in destructor.
                        Give input pad focus when it is managed.
    11-30-93    judd    Added support to manage/unmanage/toggle the
                        input pad.
    10-06-93    judd    Stripped *WidgetType suffix.
                        Removed szOutputPadMenuTitle from CTOR.
    08-24-93    judd    Changed InputCallbackType to XtCallbackProc and
                        added client_data parameter.
    06-29-93    Alski   Added isWidgetMember.
    06-23-93    Alski   Big Bang!
                        
*/
            
#endif // _TPAD_HXX_
