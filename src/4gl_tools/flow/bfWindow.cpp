
/*
--------------------------------------------------------
FILE
        bfWindow.cxx

DESCRIPTION






UPDATES

    Changes flow object fixes 5-29-01 VG

--------------------------------------------------------
*/


#include <X11/keysym.h>
#include <X11/Intrinsic.h>
#include <Xm/DragDrop.h>
#include <Xm/MessageB.h>

#include "bfWindow.hxx"
#include "findTestGroupSubFlow.h"	//SPR143462, tasatrya, 11/19/2013

// SPR 136036
UpdateMode _updateMode = Update_On;

#ifndef UTL_FLOW_SUPPORT_HXX
#include <utlSupport.hxx>
#endif

extern UTL_MomentoGroup * m_momentoGroupStore; // 145836 new class to handle the cut/copy/paste

static basePoint currentMousePoint;
// We don't need to clean up the canvas on exit
static std::shared_ptr<baseCanvas> & canvasContext()
{
  static std::shared_ptr<baseCanvas> instance;
  return instance;
}
Display *theDisp;
extern Gcm *gcm;

extern void reset_tool_cursor ();  // 1-27-95 VG
extern void watch_cursor();
extern int inserting_object;
extern bfNode* attempt_object_paste( char *, int,int );
float compute_best_autoscale ();
//138994 global service to cut a group of nodes
void cut_group_warning( bfWindow *me, XtCallbackProc action_taken );
void MoveToSubflow ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );  //129353 Callback for OK button on Subflow Finder 10.10.2013 Lidia
extern EVO_SubFlow* get_selected_subflow();
extern bfNode *get_known_flownode ();
extern bfNode *unpackFlowNode ( EVO_FlowNode *flownode );
extern FindTestGroupSubFlow gFindTGSF;	//SPR143462, tasatrya, 11/19/2013

extern int g_last_mouse_pop_x;
extern int g_last_mouse_pop_y;
extern int_resource *TooltipDuration;

void CreateStartPointWarning(XtCallbackProc callbackProc, XtPointer client); // 2014_03_28 vsargsya 152554

/*
--------------------------------------------------------
METHOD
        bfWindow::bfWindow


DESCRIPTION






UPDATES
--------------------------------------------------------
*/
bfWindow::bfWindow(Widget drawWin ) :
   my_free_indexTable( 0 ),
				_topCanvas(NULL),
				_bufferCanvas(0),
				bfDrawWin(drawWin),
				_indexTable(0),
				_indexTableSize(0),
				_connectionType(AUTO_SPLINE),
				_scale(INITIAL_SCALE),
                                local_transaction (0),

   m_popUpShell(NULL), // tooltip popup shell
   m_tipLabel(NULL),  // tooltip label
   m_pop_duration(4000), // how long we show the tooltip (4000 ms)
   m_tipString(),
   m_HideTimerdb(0)
{



	setInputCallback ();
	setMotionCallback ();
	setExposeCallback ();
	setResizeCallback ();

	theDisp = XtDisplay(bfDrawWin);

	// create popup and tooltip label (stole from evm_fast_help)
        Cardinal ac = 0;
        Arg args[20];

        // create a transient window contain a label
        ac = 0;
        XtSetArg(args[ac], XmNmwmDecorations, 0); ac++;
        XtSetArg(args[ac], XmNsaveUnder, True); ac++;
        XtSetArg(args[ac], XmNinput, False); ac++;
        XtSetArg(args[ac], XmNallowShellResize, True); ac++;
        m_popUpShell = XtCreatePopupShell("popupShell",
					  transientShellWidgetClass, bfDrawWin, args, ac);
        ac = 0;
        XtSetArg(args[ac], XmNtraversalOn, False); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
        Widget popUpForm = XtCreateManagedWidget( "popUpForm",
                                                  xmFormWidgetClass, m_popUpShell, args, ac);
        XColor colorDef, exact;
        XAllocNamedColor( XtDisplay(bfDrawWin), DefaultColormapOfScreen(XtScreen(bfDrawWin)),
			  //  "Light Yellow", &colorDef, &exact);
                  "Yellow", &colorDef, &exact);

        ac = 0;
        XtSetArg(args[ac], XmNbackground, colorDef.pixel); ac++;
        XtSetArg(args[ac], XmNresizeWidth, True); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        m_tipLabel = XtCreateManagedWidget( "tipLabel", xmLabelWidgetClass, popUpForm, args, ac);

	if ( TooltipDuration ) // process xdefaults setting 131274
	  {
	    m_pop_duration = TooltipDuration->GetValue();
	  }

    m_momentoGroupStore = new UTL_MomentoGroup(); // 145836 new class to handle the cut/copy/paste

}


bfWindow::~bfWindow()
{
  clear_indexTable();
  if ( m_HideTimerdb > 0 )
    XtRemoveTimeOut(m_HideTimerdb);
  m_HideTimerdb = 0;

  // 145836 MEM  delete the stored flow nodes.
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_momentoGroupStore && tryShmLock)
  {
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

    delete m_momentoGroupStore;
    m_momentoGroupStore = NULL;

    XFlush(gcm->get_display());            // now flush that message out quickly
    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we don't want the flow tool
                                                        // to do any further processing when this message is recieved
  }
}


/*
--------------------------------------------------------
METHOD
        bfWindow::bfWindowInputHandler


DESCRIPTION






UPDATES

--------------------------------------------------------
*/
XtCallbackProc
bfWindow::bfWindowInputHandler(
	Widget,
 	XtPointer obj,
	XmDrawingAreaCallbackStruct *cb
	)
{
XEvent *event = cb->event;
bfWindow *window = (bfWindow *)obj;
auto canvas = window -> canvas();

if( ! canvas ) return 0;

    if(cb->reason == XmCR_INPUT)
    {
	currentMousePoint = MOUSE_POINT(*event);

	switch (event->xany.type)
	{
	case ButtonPress:
	    if((WHICH_BUTTON(*event) == Button1) && inserting_object)
	    {
   		char *text = XmTextGetString( iconNameText );   // what did we get ???
		attempt_object_paste( text, event->xbutton.x,event->xbutton.y );
                if( text ) XtFree(( char* )text );
		break;
	    }
	case ButtonRelease:
	    if(!canvas->btnEventHandler(*event))
	    {

		if(event->xany.type == ButtonPress)
		{
		    if(WHICH_BUTTON(*event) == Button3 )
		        window->popupBackgroundMenu((XButtonPressedEvent *)event);
		}
	    }
		if (XtIsManaged(findTestGroupSubFlowSelectionBox))
		{
			gFindTGSF.RefreshFindTestGroupSubFlow();   //SPR143462, tasatrya, 11/19/2013
		}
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
        bfWindow::bfWindowMotionHandler


DESCRIPTION






UPDATES

--------------------------------------------------------
*/
XtEventHandler
bfWindow::bfWindowMotionHandler(
	Widget ww,
 	caddr_t obj,
	XEvent *event
	)
{
    if( event->type == MotionNotify )
    {

	if((event->xmotion.is_hint == NotifyHint) && ((event->xmotion.state & Button2Mask) || (event->xmotion.state & Button1Mask)))
	{
bfWindow *window = (bfWindow *)obj;
auto canvas = window -> canvas();
if( !canvas ) return 0;

	    //canvas->motionEventHandler(*event);
	    canvas->motionHintEventHandler();
	}
    }

return 0;
}


/*
--------------------------------------------------------
METHOD
        bfWindow::bfWindowExposeHandler


DESCRIPTION






UPDATES

--------------------------------------------------------
*/
XtCallbackProc
bfWindow::bfWindowExposeHandler(
	Widget,
	XtPointer obj,
	XmDrawingAreaCallbackStruct *cb
	)
{
static Boolean firstTime = TRUE;
bfWindow *window = (bfWindow *)obj;

extern void enVisionInitialization ( const char *, Widget );
XEvent *event = cb->event;

  /* we need our window realized to construct the canvas */
  if(firstTime)
  {
  	window->canvas( NULL );  // create the top canvas
	window->canvas()->active(False);

  	firstTime = FALSE;

	enVisionInitialization( "FlowTool", flowTool );

	XtVaSetValues(window->drawWin(),XmNbackground,gcm->get_color(FT_GRAPHICS_BACKGROUND),NULL);
	window->canvas()->active(True);

	//XSynchronize(XtDisplay(flowTool),TRUE);


  }
  // compress expose events
  XExposeEvent   *ev = (XExposeEvent *) event;
  if (ev->count > 0) return 0;
  //-----------------------

  window->canvas()->refreshCanvas();  // lite-weight repaint

return 0;
}


/*
--------------------------------------------------------
METHOD
        bfWindow::bfWindowResizeHandler


DESCRIPTION






UPDATES

--------------------------------------------------------
*/
XtCallbackProc
bfWindow::bfWindowResizeHandler(
	Widget,
 	caddr_t obj,
	XEvent *
	)
{
bfWindow *window = (bfWindow *)obj;
auto canvas = window -> canvas();
if(!canvas) return 0;

//		canvas->event(*event);
  		canvas->refreshCanvas();
return 0;
}


// set or create the current canvas
std::shared_ptr<baseCanvas>
bfWindow::canvas( std::shared_ptr<baseCanvas> canv )
{
        int canwidth = 2048;
        int canheight = 2048;

	if((_topCanvas != NULL) && (_topCanvas == canv)) return canv;

	if(_topCanvas && canv != NULL)
	{
           canheight = _topCanvas->getHeight();
           canwidth = _topCanvas->getWidth();
           _topCanvas->active(False);
	   _topCanvas->eraseCanvas();
	}
	if(canv == NULL )
	{
       _topCanvas = NULL; // 145917 MEM 11-30-2012 under certain circumstances, _topCanvas has already been deleted but
                          //  _topCanvas was not set to NULL. during the baseCanvas constructor, it will cause the ResizeHandler
                          // to be called and we'll use this old stale pointer.  Set it to NULL.
  	   _topCanvas = std::make_shared<baseCanvas> (
				  bfDrawWin,
				  XtDisplay(bfDrawWin),
				  XtWindow(bfDrawWin),
				  XtScreen(bfDrawWin),
				  canwidth, canheight,
	 			  Button1, Button2, BTN_DRAG );

	   _topCanvas->PaintEnabled = TRUE;
	   _topCanvas->setGroupMenuCallback(popupGroupMenu);
	}
	else _topCanvas = canv;
	_topCanvas->active(True);
	return _topCanvas;
}

/*
--------------------------------------------------------
METHODS
  clear_indexTable( void )
  indexTable( EVO_SubFlow *subf, IndexTable *& tab, int& size )
  indexTable( EVO_SubFlow *subf )
  addNodeToIndexTable( int index, bfNode *node )
  getNodeFromIndex( int index )

DESCRIPTION

   IndexTable operations

UPDATES

 Q: how do we incrementally maintain the indextable?

--------------------------------------------------------
*/

void bfWindow::clear_indexTable( void )
{
  if( my_free_indexTable && _indexTable )
    delete[] _indexTable;
  _indexTable = NULL;
  my_free_indexTable = 0;
}

void bfWindow::addNodeToIndexTable( int index, bfNode *node )
{
  if((_indexTable != NULL) && (index < _indexTableSize))
    _indexTable[index].node = node;
}

bfNode *bfWindow::getNodeFromIndex( int index )
{
  if(( _indexTable != NULL ) && ( index < _indexTableSize))
    return _indexTable[index].node;
  else return NULL;
}

void bfWindow::indexTable( EVO_SubFlow *subf, IndexTable *& tab, int& size )
{
  if( tab == NULL ) // oops, subf->GetNumberOfNodes() not fixed 5-29-01 VG
    {
      // see below... size = _indexTableSize = subf->GetNumberOfNodes() +1;
      const EVO_FlowNodeArray* fred = subf->GetFlowNodeArray();
      if ( fred != NULL )
	size = _indexTableSize = fred->GetSize(); // the REAL size, 2-18-97 VG
      else // well, were wrong anyway, so fall back to this.
	size = _indexTableSize = subf->GetNumberOfNodes() +1;

      clear_indexTable();
      tab = _indexTable = new IndexTable[_indexTableSize];
      my_free_indexTable = 1;

      // need to initialize it -well you don't want to know...
      for (int i = 0; i < size; i++ )
	_indexTable[i].node = (bfNode *)NULL;
    }
  else
    {
      clear_indexTable();
      _indexTable = tab;
      _indexTableSize = size;
    }
}

void bfWindow::indexTable( PrivacyWrapper<EVO_SubFlow> subf )
{
  if (subf)
    {
      //  _indexTableSize  = subf->GetNumberOfNodes() +1;
      // Due to a "Day One" bug in the EVO_SharedSubflow object, the call
      // GetNumberOfNodes() does not, in fact, return the number of nodes
      // in a subflow, believe it or not! Anyway, this is the cure...
      const EVO_FlowNodeArray* fred = subf->GetFlowNodeArray();
      if ( fred )
	_indexTableSize = fred->GetSize();  // the REAL size, 2-18-97 VG
      else // well, were wrong anyway, so fall back to this.
	_indexTableSize = subf->GetNumberOfNodes() +1;

      clear_indexTable();
      _indexTable = new IndexTable[_indexTableSize];
      my_free_indexTable = 1;

      // need to initialize it -well you don't want to know...
      for (int i = 0; i < _indexTableSize; i++ )
	_indexTable[i].node = (bfNode *)NULL;
    }
  // else - if the subf is NULL, does this imply
  // a clear operation on the IndexTable ??? 5-29-01 VG
}



void  bfWindow::popupBackgroundMenu(XButtonPressedEvent *event)
{
  extern evm_multimenu *menu_control;
  if( menu_control )
  {
     // save the place where the background menu was popped from. This will be where we create
     // the new node if the user decides to create one.
     g_last_mouse_pop_x = event->x;
     g_last_mouse_pop_y = event->y;

     menu_control->popup_menu ( FT_MENU_BACKGROUND, (XButtonPressedEvent*)event );
  }
}
void bfWindow::autoFit()

{
   float sfact = compute_best_autoscale(); // 3-6-95 VG
   canvas()->scaleCanvas(sfact);
}

// auto route the current canvas by re-mapping all the ports
void
bfWindow::autoRoute()
{
	watch_cursor();
	bfNode *node = NULL;

	if( canvas()->numGraphics() != 0 )  // make sure the canvas has been stocked...
	{
	    // need to iterate the current canvas here for all flow nodes
	    baseCanvasIterator iter(canvas().get());
	    iter.setType(baseGraphic::NodeType);

	    while( node = (bfNode *)iter())
	    {
		node->autoPlacePorts();
	    }


	}
        reset_tool_cursor();  // 4-1-95 VG

}

// moved here from the hxx file, they dont need to
// be inlined. 5-29-01 VG
void bfWindow::clearBufferCanvas()
{
  if( _bufferCanvas != NULL )
    {
      // SPR 194136 - ~baseCanvas will handle node deletion
      // delete _bufferCanvas; 96314 peh, 98281 VG
      _bufferCanvas = NULL;
    }
//WN.SetBlockNotify(False);
}


// simple constraints object cache
Constraints *
bfWindow::getConstraintObj(bfShape &shape, int width, int height )
{
	Constraints *c = NULL;
	LinkedListIterator<Constraints> iter(_constraints);
	while( c = iter())
	{
		if( c->type() == shape.constraintsType())
		    if(( width == c->width() ) && ( height == c->height()))
		    	return c;
	}

	    // make a constraints object, but first we need a shape thats
	    // bigger by a port width and height
	    bfShape *constraintsShape =  bfShape::makeShape(
		*canvas(),
		shape.constraintsType(),
		shape.color(),
		width, height, 0,2);

		c = new Constraints(*constraintsShape);

		_constraints.append(c);

		delete constraintsShape;

	return c;
}


int
bfWindow::zoomFontIndex( int v )
{

	int index = zoomTable[_scale].fontIndex;

	if(index + v < FONT_6pt) return FONT_6pt;
	if(index + v > FONT_34pt) return FONT_34pt;

	return index + v;
}
void
bfWindow::setScaleSize(double size)
{
	    _scale = MAX_SCALE_VALUES -1;
	    for(int i = 0; i < MAX_SCALE_VALUES; i++)
	    if(zoomTable[i].zoomFactor >= size)
	    {
		_scale = i;
		break;
	    }

	    if(canvas())
	    	canvas()->scaleCanvas(zoomTable[_scale].zoomFactor);
}

void
bfWindow::popupGroupMenu(XButtonPressedEvent *event, std::shared_ptr<baseCanvas> canv)
{
extern evm_multimenu *menu_control;
    canvasContext() = canv;
    menu_control->popup_menu ( FT_MENU_GROUP, (XButtonPressedEvent*)event );
}

void
bfWindow::groupSelectMenuCallback ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
extern bfWindow *graphicsObj;

   if(!canvasContext()->currentSelectGroup()) return;
   std::intptr_t cdata = reinterpret_cast<std::intptr_t>(client_data);

   switch (cdata)
   {
   case 2:   // cut
	   // 2014_03_28 vsargsya 152554
		cut_group_warning( graphicsObj, bfWindow::CheckGroupStartPoint); // 138994
		break;
     case 3:   // copy
      graphicsObj->clearBufferCanvas();
      graphicsObj->createBufferCanvas();

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      // copy the selected group to the bufferCanvas at their cur pos
      canvasContext()->currentSelectGroup()->saveTo(*graphicsObj->bufferCanvas());

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_DO_NOTHING);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we don't want the flow tool
                                                         // to do any further processing when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

        break;

   case 4: //129353 Move To 10.10.2013 Lidia

	   Widget subflow_local = NULL;
	  subflow_local = enVision_object_list ( subflow_local, main_window, EV_SUBFLOW,
      (XtCallbackProc)MoveToSubflow, NULL, "SubFlow2_enVisionObjectDialog" );

   break;
   }
}
void
bfWindow::flownodeUnisonNewNodeMenuCallback ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    {
        SharedMemory::lock shmLock;
        PrivacyWrapper<EVO_SubFlow> subFlow = get_selected_subflow();
        if (subFlow && !subFlow->IsDisplayAccessAllowed())
        {
          UpdateStatus("Current Selected SubFlow is Set to Private and cannot be Modified");
          return;
        }
    }
extern bfWindow *graphicsObj;

  Window root, child;
  int root_x = 0, root_y = 0, win_x = 0, win_y = 0;
  unsigned int keys_buttons = 0;
  auto c = graphicsObj->canvas();
    // The problem with using the XQueryPointer, is that the mouse is no longer where the user originally started the
  // create new node task. Instead, the user has manipulated the mouse over the menu button indicating what type of
  // new node they want to create. So, instead of using the results of XQueryPointer, I'm going to use the cached
  // mouse x,y when the user initially did the mouse down for the back ground menu. MEM 2009-02-17 124564
  win_x = g_last_mouse_pop_x;
  win_y = g_last_mouse_pop_y;

   if(win_x < 0 || win_x > 32600 ) win_x = 32600;
   if(win_y < 0 || win_y > 32600) win_y = 32600;

   std::intptr_t cdata = reinterpret_cast<std::intptr_t>(client_data);

   switch (cdata)
   {
      case 0:   // test
      {
        // EMPTY_TEST was causing test object to be created twice
//         const char *t = get_fn_dictionary(EMPTY_FLOWNODE);
//         char *nt = new char[strlen(t) +1];
//         strcpy(nt,t);
//         bfNode *node = attempt_object_paste( nt, win_x, win_y);
//         if( nt ) delete[] nt;

//         if(node != NULL)
//         {
//           node->selNewUnisonTest( (int)client_data);
//         }
	selNewUnisonTest(cdata);
      }
      break;
   case 1:
 	selNewUnisonCCTest(cdata);
	break;
      case 2:   // subflow
      {
//         const char *t = get_fn_dictionary(EMPTY_SUBFLOW);
//         char *nt = new char[strlen(t) +1];
//         strcpy(nt,t);
//         bfNode *node = attempt_object_paste( nt, win_x, win_y );
//         if( nt ) delete[] nt;

//         if(node != NULL)
//         {
//           node->selNewSubflow();
//         }
	selNewSubflow();
      }
      break;
    case 3:   // bin
      {
//         const char *t = get_fn_dictionary(EMPTY_BIN);
//         char *nt = new char[strlen(t) +1];
//         strcpy(nt,t);
//         bfNode *node = attempt_object_paste( nt, win_x, win_y );
//         if( nt ) delete[] nt;

//         if(node != NULL)
//         {
//           node->selNewBin();
//         }
	selNewBin();
      }
      break;
    case 4:   // empty flownode
      {
        const char *t = get_fn_dictionary(EMPTY_FLOWNODE);
        char *nt = new char[strlen(t) +1];
        strcpy(nt,t);
        attempt_object_paste( nt, win_x, win_y );
        if( nt ) delete[] nt;

      }
      break;
  }
}

void
bfWindow::createBufferCanvas()
{
  int canvasWidth = 0, canvasHeight = 0;
  if ((canvasWidth = _topCanvas -> getWidth()) < 2048) canvasWidth = 2048;
  if ((canvasHeight =  _topCanvas -> getHeight()) < 2048) canvasHeight = 2048;

  _bufferCanvas = std::make_shared<baseCanvas> ( bfDrawWin,
				   XtDisplay(bfDrawWin),
				   XtWindow(bfDrawWin),
				   XtScreen(bfDrawWin),
				   canvasWidth, canvasHeight,
				   Button1, Button2, BTN_DRAG );

  _bufferCanvas->PaintEnabled = False;
  //_bufferCanvas->setGroupMenuCallback(popupGroupMenu);

  // SPR 136036
  _updateMode = Update_Once;
}

//set and forget tooltip 131274
void bfWindow::postToolTip ( const std::string &str, int xx, int yy )
{
  static XmFontList font_list = NULL;
  XmString tip = XmStringCreateLtoR((char*)str.c_str(), XmSTRING_DEFAULT_CHARSET);
  if (font_list == NULL)
    {
      XtVaGetValues(m_tipLabel, XmNfontList, &font_list, NULL);
    }

  Dimension str_height = 0, str_width = 0;
  XmStringExtent(font_list, tip, &str_width, &str_height);
  XtVaSetValues(m_tipLabel, XmNlabelString, tip,
		XmNalignment, XmALIGNMENT_BEGINNING,
		XmNwidth, str_width+6,
		XmNheight, str_height+4,
		NULL);

  XmStringFree(tip);

  Position global_x = 0, global_y = 0;
  XtTranslateCoords(  bfDrawWin, (Position)xx, (Position)yy, &global_x, &global_y );

  XtVaSetValues( m_popUpShell, XmNx, global_x+8, XmNy, global_y+5, NULL );

  XtPopup( m_popUpShell, XtGrabNone);

  if ( m_HideTimerdb > 0 ) XtRemoveTimeOut(m_HideTimerdb);

  m_HideTimerdb = XtAppAddTimeOut( XtWidgetToApplicationContext(main_window),
				   m_pop_duration,
				   (XtTimerCallbackProc)bfWindow::hideTooltip,
				   this);

  Window focus_return; // why do we do this?
  int revert_to_return;
  XGetInputFocus(XtDisplay(main_window), &focus_return, &revert_to_return);

  if (focus_return != XtWindow(XtParent(main_window)))
    {
      return;
    }
}

// auto hide tooltip
void bfWindow::hideTooltip(XtPointer bfwin, XtIntervalId *)
{
  bfWindow *mywin = (bfWindow *)bfwin;
  if (mywin)
    {
      mywin->cancelTooltip();
    }
}

// general cancel function
void bfWindow::cancelTooltip()
{
  if (getTooltipShell())
    XtPopdown( getTooltipShell() );
}


void bfWindow::cutActionCallback( Widget, XtPointer client, XtPointer )  // 138994
{
  bfWindow *me = (bfWindow *)client;
  if ( me && canvasContext())
    {
      watch_cursor(); // 2014_03_28 vsargsya 152554

      me->clearBufferCanvas();
      me->createBufferCanvas();

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      canvasContext()->currentSelectGroup()->cutTo(*me->bufferCanvas());
	  //Delete this code and move SPR150513 Lidia 20.01.2014

	  // 152294 MEM 2014-03-07 We need to make sure that the EV_TP_NT_STARTBATCH is paired with a EV_TP_NT_ENDBATCH
	  if (!EV_CURTP->DoNotify())
	  {
		EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
		EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
															 // Note that we're sort of hacking this but, we want the flow tool
															 // to reread the subflow when this message is recieved
		XFlush(gcm->get_display());            // now flush that message out quickly
	  }

	  reset_tool_cursor(); // 2014_03_28 vsargsya 152554
    }
}

// 2014_03_28 vsargsya 152554
void bfWindow::CheckGroupStartPoint(Widget, XtPointer client, XtPointer )
{
	if( canvasContext()->currentSelectGroup()->HasStartPoint())
		CreateStartPointWarning(bfWindow::cutActionCallback, client);
	else
		bfWindow::cutActionCallback(NULL, client, NULL);
}

// 2014_03_28 vsargsya 152554
void MoveToSubflow ( Widget, XtPointer client, XmSelectionBoxCallbackStruct *callback_data )
{
  char *destSubFlowName = NULL;
  static std::string strDestSubFlowName;

  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &destSubFlowName );

  strDestSubFlowName = destSubFlowName;

  if( canvasContext()->currentSelectGroup()->HasStartPoint())
	  CreateStartPointWarning(bfWindow::MoveActionCallback, &strDestSubFlowName);
  else
	  bfWindow::MoveActionCallback(NULL, &strDestSubFlowName, NULL);

  XtFree ( destSubFlowName );
}

// 2014_03_28 vsargsya 152554
void bfWindow::MoveActionCallback( Widget, XtPointer client, XtPointer )
{
	extern bfWindow *graphicsObj;
	std::string* destSubFlowName = (string *)client;
	watch_cursor();

	SharedMemory::lock shmLock;
	EVO_SubFlow *subflow = get_selected_subflow();

	//cannot move to a subflow if the user didn't give us a name. Also, the move to the new subflow won't happen
	//if the current SubFlow doesn't have a name -user should use cut/copy/past in this case.
	if (destSubFlowName->empty() || subflow->GetDisplayName() == NULL)
	{
		reset_tool_cursor();
		return;
	}

	//Check to see if we are trying to move the selected nodes to the same subflow.
	// If we are,then there is no need to continue since the selected
	//nodes are already in the current node.
	if ( !destSubFlowName->compare(subflow->GetDisplayName()))
	{
		reset_tool_cursor();
		return;
	}

	g_last_mouse_pop_x = canvasContext()->currentSelectGroup()->bbox().minXY().x();
	g_last_mouse_pop_y = canvasContext()->currentSelectGroup()->bbox().minXY().y();

	//SPR150513 Lidia 20.01.2014
	EV_CURTP->Notify(EV_TP_NT_STARTBATCH);
	EV_CURTP->SetDoNotify(FALSE);
	XFlush(gcm->get_display());

	if (graphicsObj && canvasContext())
	{
		graphicsObj->clearBufferCanvas();
		graphicsObj->createBufferCanvas();

		canvasContext()->currentSelectGroup()->cutTo(*graphicsObj->bufferCanvas());

		EVO_SubFlow *destSubFlow = establish_subflow(destSubFlowName->c_str());
		if (destSubFlow && destSubFlow->GetDisplayName())
		{
			subflow_holder->object_change_tool_own((BaseSymbol *)destSubFlow);
			UpdateVerifyBinDisplay();

			if (graphicsObj->bufferCanvas())
				graphicsObj->canvas()->pasteFrom(*graphicsObj->bufferCanvas());
		}
	}

	// 152294 MEM 2014-03-07 We need to make sure that the EV_TP_NT_STARTBATCH is paired with a EV_TP_NT_ENDBATCH
	if (!EV_CURTP->DoNotify())
	{
		EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
		EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST); // MEM 146032 01-15-2013 Tell who ever is listening to START listening
																// Note that we're sort of hacking this but, we want the flow tool
																// to reread the subflow when this message is recieved
		XFlush(gcm->get_display());            // now flush that message out quickly
	}
	reset_tool_cursor();
}

