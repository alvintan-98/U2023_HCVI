//  REVISION HISTORY
//
//  96-10-23    sgorin  Added ipad_hook_proc to TranscriptPad prototype.
//                      Changed PANE_HEIGHT and i_height to Dimension.
//                      The following are now inline functions: destructor,
//                      manageInputPad(), unmanageInputPad(), toggleInputPad(),
//                      and isWidgetMember().
//                      Indented according to the LTX standard.
//  95-Feb-3    shm     Added PANE_HEIGHT constant ande
//                      set the XmNpaneMinimum value, inorder
//                      to have at least one line of output
//                      pad showing all the time.
//  93-Nov-30   judd    Changed outer manager to be a paned window
//                      and not a form.  Added manage/unmanage/
//                      toggleInputPad member functions.
//  93-Aug-24   judd    Changed InputCallbackType to XtCallbackProc
//                      and added client_data.
//  93-???-??   alski   Big bang!!!
//
#include <Xm/PanedW.h>
#include <Xm/Text.h>

#include "include/tpad.hxx"

 TranscriptPad::TranscriptPad (Widget wParent,
                                          const char* szNameTemplate,
                                          XtCallbackProc icbt,
                                          XtPointer client_data,
                                          String szInputPadLabel,
                                          Boolean showInputPad,
                                          Widget (*ipad_hook_proc) (
                                              const InputPad *pad,
                                              const char* class_prefix,
                                              Boolean *manage_text))
    {
    char szName[1024];
    const Dimension PANE_HEIGHT = 110; // magic number found by trial and error
   
    // Create the paned window.
    sprintf (szName, "%sPanedWindow", szNameTemplate);
    wPanedWindow = 
        XtVaCreateManagedWidget (szName, xmPanedWindowWidgetClass, wParent,
                                 XmNsashHeight, 1,
                                 XmNsashWidth,  1,
                                 XmNsashShadowThickness, 1,
                                 XmNsashIndent, 0,
                                 NULL);

    // Have at least 1 line of output pad showing
    XtVaSetValues(wPanedWindow,
                  XmNpaneMinimum, PANE_HEIGHT,
                  XmNallowResize, TRUE,
                  NULL);
   
    // Create the output pad.
    sprintf (szName, "%sOutput", szNameTemplate);
    opad = new OutputPad (wPanedWindow, szName);

    // Create the input pad.
    sprintf (szName, "%sInput", szNameTemplate);
    ipad = new InputPad (wPanedWindow, szName,
                         icbt,
                         client_data,
                         szInputPadLabel,
                         ipad_hook_proc);
    isInputPadManaged = True;
    if (!showInputPad) 
        unmanageInputPad ();
   
    XtWidgetGeometry size;
    size.request_mode = CWHeight;
    XtQueryGeometry(ipad->wForm, NULL, &size);
    XtVaSetValues (ipad->wForm,
                   XmNpaneMinimum, size.height,
                   XmNpaneMaximum, size.height,
                   XmNallowResize, True,
                   NULL);
    }

