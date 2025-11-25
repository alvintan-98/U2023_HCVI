// busy.hxx  -- Facility to give apps a working dialog

#ifndef BUSY_HXX_
#define BUSY_HXX_

#ifdef CLASSDOC

NAME

    Busy

BASE CLASS

    None

DESCRIPTION

    Class Busy allows an application to cancel an operation in process.

METHODS

   Busy(Widget widget)

    widget   - is the top level shell widget that will serve as the parent
               of the working dialog.

    Initializes the data members.

  void BusyStart(char *busy_label)

    *busy_label   - contains the message that will be displayed in the
                    dialog box.

    Calling this function will pop up the dialog.

  Boolean BusyCanceled()

    This function returns True if the user clicks cancel button, which means the
    user wants to stop the operation in process, False otherwise.

  void BusyComplete()

    This function pops down dialog when the operation runs to completion.

EXAMPLE

#include <util/ltx_trans_path.h>
    #include <assert.h>

    
    int main(int argc, char **argv)
     {
     XtAppContext app;
 
     Widget shell = XtVaAppInitialize(&app, "demo", NULL,0,
				      &argc, argv,NULL,
				      XmNmappedWhenManaged, FALSE, NULL);
     if (argc !=2 )
	 {
	 printf("/n Error: demo message-string command");
	 exit(1);
	 }

     Busy *dialogbox = new Busy(shell);   
     assert(dialogbox);
 
     dialogbox->BusyStart("running on_load");

     for(int i=0; i<1000;i++)
	 {
	 puts("busy loop ---- Please wait...");
  
	 if( dialogbox->BusyCanceled())
	     break;
	 }
   
     dialogbox->BusyComplete();  
     
     XtRealizeWidget(shell);
     XtAppMainLoop(app);

     }



REVISION HISTORY

    96-10-28     jtao    Made 'Cancel' be default in BusyStart()
                         and added support for dismissing dialog box.
    96-08-22     jtao    Created


#endif // CLASSDOC



#include <Xm/Xm.h>
#include <Xm/LabelG.h>
#include <Xm/MessageB.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

class Busy
    {
public:

    Busy(Widget widget) { toplevel = widget; stopped = False;
                          msg_box = 0; popup=0;}
    
    ~Busy(){}
     
    void BusyStart(const char *busy_label, const char *stopbutton = "Cancel");
    
    Boolean BusyCanceled();
    
    void BusyComplete();
    
private:

    Boolean   stopped;
    
    Widget    msg_box, toplevel, popup;
  
    void WaitUntilViewable(Widget w);
    
    void WaitUntilNotViewable(Widget w);

    void stop_callback();
    
    void dismisscallback();
    
    static void dis_callback (Widget, XtPointer, XtPointer);
    
    static void st_callback (Widget, XtPointer, XtPointer);
    
    void busy_destroyed();

    static void b_destroyed(Widget, XtPointer, XtPointer);
    
    };
    
#endif // BUSY_HXX_
