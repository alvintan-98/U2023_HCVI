   
/*
--------------------------------------------------------
FILE
        palWindow.cxx

DESCRIPTION
       
      
	manages the palette window graphics
     
    
   

UPDATES
  
--------------------------------------------------------
*/


#include <X11/keysym.h>

#include <X11/Intrinsic.h>
#include <Xm/DragDrop.h>


#include "palWindow.hxx"

extern Display *theDisp;
extern Gcm *gcm;

extern void reset_tool_cursor ();  // 1-27-95 VG
extern void watch_cursor(); 



   
/*
--------------------------------------------------------
METHOD
        palWindow::palWindow


DESCRIPTION
       
      
     
    
   

UPDATES
--------------------------------------------------------
*/
palWindow::palWindow(Widget drawWin ) :
				_topCanvas(0),
				palDrawWin(drawWin)
{

	setInputCallback (); 
	setMotionCallback ();
	setExposeCallback ();
	setResizeCallback ();



	theDisp = XtDisplay(palDrawWin);


}

   
/*
--------------------------------------------------------
METHOD
        palWindow::palWindowInputHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
--------------------------------------------------------
*/
XtCallbackProc
palWindow::palWindowInputHandler(
	Widget,
 	XtPointer obj,
	XmDrawingAreaCallbackStruct *cb
	)
{
XEvent *event = cb->event;
palWindow *window = (palWindow *)obj;
auto canvas = window -> canvas();

if( ! canvas ) return 0;

    if(cb->reason == XmCR_INPUT)
    {

	switch (event->xany.type)
	{
	case ButtonPress:
	case ButtonRelease:
		canvas->btnEventHandler(*event);
		/*
	    if(!canvas->btnEventHandler(*event) &&
		(event->xany.type == ButtonPress) &&
		(WHICH_BUTTON(*event) == Button3 )) 
		    window->popupBackgroundMenu((XButtonPressedEvent *)event);
		    */
	    break;
	case KeyPress:
	case KeyRelease:
	    (void) canvas->keyEventHandler(*event);
	    break;
	}
    }
return 0;
}

   
/*
--------------------------------------------------------
METHOD
        palWindow::palWindowMotionHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
--------------------------------------------------------
*/
XtEventHandler
palWindow::palWindowMotionHandler(
	Widget,
 	caddr_t obj,
	XEvent *event
	)
{

palWindow *window = (palWindow *)obj;
auto canvas = window -> canvas();
if( !canvas ) return 0;

    if( event->type == MotionNotify )
    {
	if((event->xmotion.is_hint == NotifyHint) && ((event->xmotion.state & Button2Mask) || (event->xmotion.state & Button1Mask)))
	{
	    //canvas->motionEventHandler(*event);
	    canvas->motionHintEventHandler();
	}
    }

return 0;
}

   
/*
--------------------------------------------------------
METHOD
        palWindow::palWindowExposeHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
--------------------------------------------------------
*/
XtCallbackProc
palWindow::palWindowExposeHandler(
	Widget,
	XtPointer obj,
	XmDrawingAreaCallbackStruct *
	)
{
  palWindow *window = (palWindow *)obj;
  window->canvas()->refreshCanvas();
  return 0;
}

   
/*
--------------------------------------------------------
METHOD
        palWindow::palWindowResizeHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
--------------------------------------------------------
*/
XtCallbackProc
palWindow::palWindowResizeHandler(
	Widget,
 	caddr_t obj,
	XEvent *
	)
{
palWindow *window = (palWindow *)obj;
auto canvas = window -> canvas();
if(!canvas) return 0;

//		canvas->event(*event);
  		canvas->refreshCanvas();
return 0;
}


   
   
// set or create the current canvas
std::shared_ptr<baseCanvas>
palWindow::canvas( std::shared_ptr<baseCanvas> canv )
{
	if((_topCanvas != NULL) && (_topCanvas == canv)) return canv;

	if(_topCanvas) 
	{
	   _topCanvas->eraseCanvas();
	   _topCanvas->active(False);
	}
	if(canv == NULL )
	{
  	   _topCanvas = std::make_shared<baseCanvas> (  
				  palDrawWin,
				  XtDisplay(palDrawWin), 
				  XtWindow(palDrawWin),
				  XtScreen(palDrawWin),
				  2048,2048,
	 			  Button1, Button2, BTN_DRAG );

	   _topCanvas->PaintEnabled = TRUE;
	}
	else _topCanvas = canv;
	_topCanvas->active(True);
	return _topCanvas;
}

	

