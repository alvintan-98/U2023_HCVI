   
/*
--------------------------------------------------------

FILE
 	palWindow.hxx       

DESCRIPTION
       
      
    
   

UPDATES
  
--------------------------------------------------------
*/
#ifndef _palWINDOW__
#define _palWINDOW__

#include "tool_globals.hxx"
#include "include/primitives.h"
#include "include/UTL_UTest.h"
#include "include/evm_multimenu.hxx"
#include "include/evm_menu.hxx"
#include "include/coord.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/motif_common.hxx"
#include "include/common_code.hxx"
#include "include/ev_motif_common.hxx"
#include "include/bgo_base.hxx"
#include "include/expr.hxx"
#include "include/symtab.hxx"
#include "include/l_list.hxx"
#include "include/fm_tool_help.h"
#include "include/Spec.hxx"
#include "include/gcm_enh.hxx"
#include "include/char_list.hxx"
#include "include/bgo_types.hxx"
#include "include/matrix_frame.hxx"
#include "include/tr_typedefs.h"
#include "include/ProgRes.hxx"
#include "include/VMemString.hxx"
#include "include/GhostExec.hxx"
#include "include/char_list_xt.hxx"
#include "include/cosu.hxx"
#include "evxa/ProgramControl.hxx"
#include "4gl_tools/flow/globalWid.hxx"
#include "include/EVO_CTest.hxx"
#include "include/statement_id.h"
#include "Xm/Xm.h"
#include "Xm/DrawingA.h"
#include "baseCanvas.hxx"
//#include "palNode.hxx"

class palNode;

extern Gcm *gcm;

//-----------------------------------------------------------------------------

class palWindow  {

	std::shared_ptr<baseCanvas> _topCanvas;

	Widget palDrawWin;

public:
	palWindow(const palWindow& );
	virtual ~palWindow() {};

	palWindow(Widget );

	Widget drawWin() { return palDrawWin; };

	void clearCanvas() { _topCanvas.reset(); }

	void setInputCallback () {
		XtAddCallback(palDrawWin, XmNinputCallback, (XtCallbackProc)palWindowInputHandler, (XtPointer)this );
	}
	void setMotionCallback () {
		XtAddEventHandler(palDrawWin, PointerMotionHintMask | ButtonMotionMask, True, (XtEventHandler)palWindowMotionHandler, (XtPointer)this );
	}
	void setExposeCallback () {
		XtAddCallback(palDrawWin, XmNexposeCallback, (XtCallbackProc)palWindowExposeHandler, (XtPointer)this );
	}
	void setResizeCallback () {
		XtAddCallback(palDrawWin, XmNresizeCallback, (XtCallbackProc)palWindowResizeHandler, (XtPointer)this );
	}
	

	// our event handlers
	static XtCallbackProc palWindowInputHandler(
				Widget ,
 				XtPointer,
				XmDrawingAreaCallbackStruct *
				);

	static XtEventHandler palWindowMotionHandler(
				Widget ,
 				caddr_t,
				XEvent *
				);

	static XtCallbackProc palWindowExposeHandler(
				Widget ,
				XtPointer,
				XmDrawingAreaCallbackStruct *
				);

	static XtCallbackProc palWindowResizeHandler(
				Widget ,
 				caddr_t,
				XEvent *
				);


  	void backgroundMenuCallback(
				Widget ,
 				XtPointer,
				XmPushButtonCallbackStruct *
				);

	// set the current canvas and return it
	std::shared_ptr<baseCanvas> canvas( std::shared_ptr<baseCanvas> canv );

	// return the current canvas
	std::shared_ptr<baseCanvas> canvas() { return _topCanvas; };

	Pixel backgroundPixel() 
		{ return gcm->get_color(FT_GRAPHICS_BACKGROUND); }
		//Pixel ret;
		//XtVaGetValues(bfDrawWin,XmNbackground, &ret, NULL );
		//return ret; }


private:
	palWindow& operator= (const palWindow& );

	};

#endif //_palWINDOW__
