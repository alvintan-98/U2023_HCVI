/*
---------------------------------------------------

FILE
        bfLabel.cc

DESCRIPTION






UPDATES

-------------------------------------------------
*/

#define UI_COLOR_OFFSET 22 // LTXun01920 dialog does not make any sense.

#include <unistd.h>

#include "bfWindow.hxx"
#include "bfConnector.hxx"

extern bfWindow *graphicsObj;
extern EVO_SubFlow *get_selected_subflow();
extern bfLabel*  createBackgroundLabel ( int, int, String, int, int, int, int, int);
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

// SPR152146, tasatrya, 2/27/2014
extern bool g_selectNodeAfterPaste;
extern std::vector<bfLabel*> copiedLabels;
extern std::vector<int> Array_sm_key;

bfLabel* bfLabel::menuContextObj = 0;

/*
---------------------------------------------------
METHOD
        bfLabel::~bfLabel


DESCRIPTION


	delete the label

	NOTE: this should only be called from the view node, since
	it manages a list of labels for a node.  The label itself belongs
	to the bfNode's group -no explicit notification goes back to
	the view node from here.




UPDATES

---------------------------------------------------
*/
//------------------------- DESTRUCTOR ------------------
bfLabel::~bfLabel()
{
  //_canvas.eraseGraphic(this);

  removeFromCanvas();

  if(parent) parent->removeFromGroup(this);
  else
  {
               SharedMemory::lock shmLock;
               int sm_key = (int)_userData;
               if ( sm_key >= 0 ) // qualified !
               {
                  EVO_SubFlow *subtemp = get_selected_subflow();
                  if ( subtemp )
                  {
                     subtemp-> DeleteBack(sm_key);
                  }
               }
  }

  // Disable ourself so that when ~baseGraphic removes this from the canvas
  // the canvas won't try to do an erase - at that point there's no valid
  // reference for our virtual erase.
  // Note that this disable may be redundant depending on how/why this label
  // is being deleted.
  //disable();


  XFreeGC(canvas().theDisp,paintGC);
  XFreeGC(canvas().theDisp,eraseGC);

  _active = FALSE;
}



/*
---------------------------------------------------
METHOD
        bfLabel::bfLabel


DESCRIPTION






UPDATES

---------------------------------------------------
*/


//------------------------- COPY CONSTRUCTOR ----------------
bfLabel::bfLabel(
	baseCanvas& canv,
	bfLabel& l
	) : baseGraphic(canv),
           paintGC( 0 ),
           eraseGC( 0 ),
           _widthLimit( 0 ),
		parent(NULL) ,
		contextObj(0),
  		_baseX(l.baseX()),
		_baseY(l.baseY()),
  		_fontP(l.fontP()),
  		_fgColor(l.fgColor()),
  		_bgColor(l.bgColor()),
  		_pos_relative(l.pos_relative()),
  		_offsetX(l.offsetX()),
  		_offsetY(l.offsetY()),
  		_userData(l.userData()),
  		_zoomOffset(l.zoomOffset()),
  		_gcmColorIndex(l.gcmColorIndex()),
  		_imageString(l.imageString()),
		_str(l.value()),
		_len(l.len())
{
XtGCMask	values_mask ;
XGCValues	values ;

    _bbox = l.bbox();
    _active = FALSE;	// disable paints and erases from the canvas


        // we use shareable "read-only" GC's that we get from the Intrinsics
        // so consider them cheap...
        values.foreground = _fgColor;
        if(_imageString) values.background = _bgColor;
        values.font = _fontP->fid;
        values_mask = GCForeground;
        if(_imageString) values_mask |= GCBackground;
        values_mask |= GCFont;
        paintGC = XCreateGC( canvas().theDisp, canvas().theDrawable, values_mask, &values );
	values_mask = GCForeground | GCFont;
        values.foreground = graphicsObj->backgroundPixel();
        eraseGC = XCreateGC( canvas().theDisp, canvas().theDrawable, values_mask, &values );

       	createGroup(PRIMARY);
	_canvas.addGraphic(this,basePoint(0,0));

#if 0
	switch ( _pos_relative )
	{
	case POSITION_TOP_LEFT_CORNER_ABSOLUTE:
	  _canvas.addGraphic(this,basePoint(_offsetX,_offsetY));
	  break;
	case POSITION_CENTER_ABSOLUTE:
          _canvas.addGraphic(this,
	    basePoint(_offsetX - _bbox.center().x(),
		      _offsetY - _bbox.center().y() ));
	    break;

	case POSITION_CENTER_RELATIVE:
	  // position our center relative to our parents center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().center().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().center().y() - _bbox.center().y() ));
	    break;
	case POSITION_TOP_LEFT_CORNER_RELATIVE:
          _canvas.addGraphic(this,
	    basePoint( _offsetX + parent->bbox().minXY().x(),
		       _offsetY + parent->bbox().minXY().y()));
		break;
	case POSITION_X_CENTER_RELATIVE:
	  // position our center relative to our parents x center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().center().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().minXY().y() - _bbox.center().y() ));
		break;
	case POSITION_Y_CENTER_RELATIVE:
	  // position our center relative to our parents y center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().minXY().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().center().y() - _bbox.center().y() ));
		break;
	}
#endif


	_active = True;
}


//----------------------CONSTRUCTOR-----------
bfLabel::bfLabel(
	baseCanvas& canv,
	baseGraphic *obj,
	const LabelData &labelData,
	int position_relative
   ) : baseGraphic(canv),
           paintGC( 0 ),
           eraseGC( 0 ),
           _baseX( 0 ),
           _baseY( 0 ),
           _fontP( 0 ),
           _fgColor( 0 ),
           _bgColor( 0 ),
           _pos_relative(position_relative),
           _offsetX( 0 ),
           _offsetY( 0 ),
           _userData( 0 ),
           _zoomOffset( 0 ),
           _gcmColorIndex(FT_TXT_COLOR_0),
           _imageString( 0 ),
           contextObj(0) ,
           _str( 0 ),
           _len( 0 ),
           parent(obj) ,
           _widthLimit( 0 )
{
XtGCMask	values_mask;
XGCValues	values;

    if(parent != NULL )
    {
        _pickable = FALSE;
        //_fragile = TRUE;
        _trackBbox = FALSE;
    }
    _active = FALSE;	// disable paints and erases from the canvas

    if (labelData.labelString)
    {

	_zoomOffset = labelData.zoomIndex - graphicsObj->currentScale();
	_widthLimit = labelData.maxLabelWidth;
        _bgColor = labelData.backgroundPixel;
        _fgColor = labelData.foregroundPixel;
	_userData = labelData.userData;
	_imageString = labelData.imageString;
        _fontP = labelData.fontP;
        if( !_fontP )
        {
	    std::cerr << "ERROR -invalid label font specified" << std::endl;
	    return;

        }

        // we use shareable "read-only" GC's that we get from the Intrinsics
        // so consider them cheap...
        values.foreground = _fgColor;
        if(_imageString) values.background = _bgColor;
        values.font = _fontP->fid;
        values_mask = GCForeground;
        if(_imageString) values_mask |= GCBackground;
        values_mask |= GCFont;
        paintGC = XCreateGC( canvas().theDisp, canvas().theDrawable, values_mask, &values );
	values_mask = GCForeground | GCFont;
        values.foreground = graphicsObj->backgroundPixel();
        eraseGC = XCreateGC( canvas().theDisp, canvas().theDrawable, values_mask, &values );

        _str = labelData.labelString;
        _baseX = 0;
        _baseY =  _fontP->max_bounds.ascent;
	_len = _str.length();

        // truncate the string if we need to
	if(_widthLimit > 0)
	{
            while(_len && XTextWidth(_fontP,_str.value(),_len) > _widthLimit) _len--;
	    //_str.truncate(len);
	}

	// make sure we have a minimum bbox to keep X happy
	int textWidth = (int)XTextWidth(_fontP, _str.value(), _len);
	if(textWidth == 0) textWidth = 1;

        _bbox =
            baseGraphicBounds(basePoint(0,0),
	        basePoint(textWidth +2,
	    	    (int)(_fontP->max_bounds.ascent +
				_fontP->max_bounds.descent)));

	_offsetX = labelData.x;
	_offsetY = labelData.y;

       // add us to our parents group (if we have a parent)
       if(parent) parent->group()->addMember(this);
       else
       {
       	    createGroup(PRIMARY);
       }

	switch ( position_relative )
	{
	case POSITION_TOP_LEFT_CORNER_ABSOLUTE:
	  _canvas.addGraphic(this,basePoint(_offsetX,_offsetY));
	  break;
	case POSITION_CENTER_ABSOLUTE:
          _canvas.addGraphic(this,
	    basePoint(_offsetX - _bbox.center().x(),
		      _offsetY - _bbox.center().y() ));
	    break;

	case POSITION_CENTER_RELATIVE:
	  // position our center relative to our parents center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().center().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().center().y() - _bbox.center().y() ));
	    break;
	case POSITION_TOP_LEFT_CORNER_RELATIVE:
          _canvas.addGraphic(this,
	    basePoint( _offsetX + parent->bbox().minXY().x(),
		       _offsetY + parent->bbox().minXY().y()));
		break;
	case POSITION_X_CENTER_RELATIVE:
	  // position our center relative to our parents x center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().center().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().minXY().y() - _bbox.center().y() ));
		break;
	case POSITION_Y_CENTER_RELATIVE:
	  // position our center relative to our parents y center
          _canvas.addGraphic(this,
	    basePoint(_offsetX +
		parent->bbox().minXY().x() - _bbox.center().x(),
		      _offsetY +
		parent->bbox().center().y() - _bbox.center().y() ));
		break;
	}


	_active = True;
  }
}

//---------------------------------------------------------------------
// copy us to the given canvas
baseGraphic*
bfLabel::saveTo(baseCanvas &toCanv)
{
	SharedMemory::lock shmLock;

	bfLabel *l = new bfLabel(toCanv,*this);
	toCanv.selectObj(l->group(),False);
	return l;
}

//------------------------------------------------------------
baseGraphic*
bfLabel::copyTo(baseCanvas &,int x, int y)
{
   SharedMemory::lock shmLock;
   int i = 0, sm_key = -1;

   EVO_SubFlow *flowhead = get_selected_subflow();
   if ( flowhead )
   {
        sm_key = flowhead->AllocBack();
        if ( sm_key >=  0 )
        {
		int fontIndex = getZoomOffset() + graphicsObj->currentScale();
//	    int fontIndex = graphicsObj->zoomFontIndex(getZoomOffset()) + graphicsObj->currentScale();
            for ( i=0; i<16; i++ ) flowhead->PutBackInt( sm_key, i, 0 ); // clear it out
            flowhead->PutBackInt( sm_key, BGO_X, UNSCALED_INT(x /*_bbox.minXY().x()*/) );
            flowhead->PutBackInt( sm_key, BGO_Y, UNSCALED_INT(y /*_bbox.minXY().y()*/) );
            flowhead->PutBackInt( sm_key, BGO_FG, _gcmColorIndex );
            //flowhead->PutBackInt( sm_key, BGO_FG, FT_TXT_COLOR_0 );
            flowhead->PutBackInt( sm_key, BGO_BG, GCM_WHITE );
            flowhead->PutBackInt( sm_key, BGO_FONT, /*getZoomOffset()*/ fontIndex );
            flowhead->PutBackInt( sm_key, BGO_I12, 1 );
            flowhead->PutBackStr( sm_key, _str.value() );
            if (g_selectNodeAfterPaste)
            {
                Array_sm_key.push_back(sm_key);
                copiedLabels.push_back(NULL);
            }
            bfLabel *lab = createBackgroundLabel ( x /*_bbox.minXY().x()*/, y /*_bbox.minXY().y()*/, _str.value(), _gcmColorIndex, GCM_WHITE, 1, fontIndex /*getZoomOffset() + graphicsObj->currentScale()*/, sm_key );
	    return lab;
        }
   }
   return ((baseGraphic*)NULL);
}



/*
---------------------------------------------------
METHOD
        bfLabel::paint


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfLabel::paint()
{

  if(_imageString)
    XDrawImageString(_canvas.theDisp, _canvas.theDrawable, paintGC,
	_bbox.minXY().x() + _baseX, _bbox.minXY().y() + _baseY, _str.value(), _len);
  else
  XDrawString(_canvas.theDisp, _canvas.theDrawable, paintGC,
	_bbox.minXY().x() + _baseX, _bbox.minXY().y() + _baseY, _str.value(), _len);

  //canvas().paintBbox(_bbox);
}


/*
---------------------------------------------------
METHOD
        bfLabel::erase


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfLabel::erase()
{

	if(_imageString)
	   XFillRectangle(canvas().theDisp, canvas().theDrawable, eraseGC,
	    _bbox.minXY().x() + _baseX, _bbox.minXY().y() + _baseY - _fontP->max_bounds.ascent, _bbox.width(),
	    	_bbox.height());

	else
  	   XDrawString(canvas().theDisp, canvas().theDrawable, eraseGC,
	    _bbox.minXY().x() + _baseX, _bbox.minXY().y() + _baseY, _str.value(), _len);

  //canvas().eraseBbox(_bbox);
}




/*
---------------------------------------------------
METHOD
        bfLabel::btnEventHandler


DESCRIPTION






UPDATES

---------------------------------------------------
*/
Boolean
bfLabel::btnEventHandler( baseCanvas& /* canvas */, XEvent& event )
{
Boolean ret = TRUE;

  // pass it up the line if we're on top of another object
  //return ( parent->btnEventHandler( canvas, event ));

    if( event.type == ButtonPress )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	    pick();
	    break;
	case Button2:
	    _canvas.dragDownHandler( this, MOUSE_POINT(event));
	    break;
	case Button3:
		// since we only have 1 case where this is valid...
              _canvas.delSelectGroup();
	      if(contextObj != NULL) ((bfConnector *)contextObj)->mainMenu(&event);
	      else mainMenu(&event);
	    break;
	}
    }
    else if( event.type == ButtonRelease )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	      // only trigger on connection label and a label for ITXT_SAT 131274
	  if( contextObj != NULL &&  graphicsObj != NULL && _userData == ITXT_SAT )
	    {
	      //
	      // site traversal tooltip generator
	      //
	      // this will build a tooltip based of info collected
	      // from the port evaluation and will only be rendered
	      // into a string form if requested from the user by
	      // clicking on a arc text object.
	      bfConnector *conn = (bfConnector *)contextObj;
	      int nn = 0, ns = conn->numSites();
	      if ( ns > 0 ) // are there any sites traversed?
		{
		  int wrap_point = 7;
		  char buff[16];
		  std::string got;  // build the string up upon demand using cached data.
		  if (ns > 128) wrap_point = 15; // semiscale up the wrap point.
		  else if (ns > 256) wrap_point = 31;
		  else if (ns > 512) wrap_point = 63;

		  sprintf ( buff, "%d ", ns );
		  got = buff;
		  if (ns == 1) got.append( "Site:\n" );
		  else got.append( "Sites:\n" );
		  for ( nn=0; nn<ns; nn++)
		    {
		      sprintf ( buff, "%d", conn->getPushSite(nn) );
		      got.append ( buff );
		      if (nn < ns-1) got.append ( ", " );
		      if ( (nn % wrap_point) == 0 && nn > 0 ) got.append ( "\n" );
		    }
 		  graphicsObj->postToolTip ( got, event.xbutton.x, event.xbutton.y );
		  return ret;
		}
	      else // add no sites tool tip for consistancy.
		{
 		  graphicsObj->postToolTip ( "Sites: None", event.xbutton.x, event.xbutton.y );
		  return ret;
		}
	    }
	  ret = FALSE;
	    break;
	case Button2:
	    _canvas.dragUpHandler( MOUSE_POINT(event));
	    break;
	case Button3:
	    ret = FALSE;
	    break;
	}
    }
    return ret;
}



/*
---------------------------------------------------
METHOD
        bfLabel::drag


DESCRIPTION






UPDATES

---------------------------------------------------
*/
Boolean
bfLabel::drag( int mode )
{
Boolean status = TRUE;

    switch ( mode )
    {
    case DRAG_OK:
	// only non-parented labels can move
	if(parent != NULL) status = False;
	break;
    case BEGIN_DRAG:
	baseGraphic::drag(mode);
	break;
    case END_DRAG:
	baseGraphic::drag(mode);
	savePosition();
	break;
    }

  return status;
}


/*
---------------------------------------------------
METHOD
        bfLabel::setString


DESCRIPTION


UPDATES

---------------------------------------------------
*/
void
bfLabel::setString( const char* str )
{
    if (_str.value()) {
	_canvas.eraseGraphic(this);
    }
    _str = str;
    _len = _str.length();
    // truncate the string if we need to
    if(_widthLimit > 0)
    {
        while(_len && XTextWidth(_fontP,_str.value(),_len) > _widthLimit) _len--;
	//_str.truncate(len);
    }

    basePoint b;
    int myWidth = XTextWidth(_fontP, _str.value(), _len);
    int myHeight = _fontP->max_bounds.ascent + _fontP->max_bounds.descent;
    switch ( _pos_relative )
    {
	case POSITION_CENTER_RELATIVE:
	  // position our center relative to our parents center
	  b = basePoint(_offsetX + parent->bbox().center().x() - myWidth/2,
			  _offsetY + parent->bbox().center().y() - myHeight/2 );


	    break;
	case POSITION_TOP_LEFT_CORNER_RELATIVE:
	    b = basePoint( _offsetX + parent->bbox().minXY().x(),
		       _offsetY + parent->bbox().minXY().y());

		break;
	case POSITION_X_CENTER_RELATIVE:
	  // position our center relative to our parents x center
	    b = basePoint(_offsetX +
		parent->bbox().center().x() - myWidth/2,
		      _offsetY +
		parent->bbox().minXY().y() - myHeight/2 );
		break;
	case POSITION_Y_CENTER_RELATIVE:
	  // position our center relative to our parents y center
	    b = basePoint(_offsetX +
		parent->bbox().minXY().x() - myWidth/2,
		      _offsetY +
		parent->bbox().center().y() - myHeight/2 );
		break;
	default:
	    b = basePoint( _offsetX, _offsetY);
		break;
    }

    _bbox = baseGraphicBounds( b, b + basePoint(myWidth,myHeight));

    _canvas.paintGraphic(this);
}

void
bfLabel::setFont( XFontStruct *fontP )
{
	if(fontP)
	{
	    erase();
	    _fontP = fontP;
            _baseY =  _fontP->max_bounds.ascent;
	    XSetFont(_canvas.theDisp, paintGC, _fontP->fid);
	    XSetFont(_canvas.theDisp, eraseGC, _fontP->fid);
	    setString(_str.value());
	}
}


void
bfLabel::mainMenu ( XEvent *event )
{
        extern evm_multimenu *menu_control;
	// since we need context when we get called back, we must save "this" in a class static
	// that our callback can retrieve.
	menuContextObj = this;

        menu_control-> popup_menu ( FT_MENU_TEXT, (XButtonPressedEvent*)event );
}


void
bfLabel::labelMenuCallback ( Widget, XtPointer client_data, XmAnyCallbackStruct * ) // 2-22-95 VG
{

extern void manage_textTextBox();
extern void manage_textColorBox();
extern void manage_textSizeBox();

	bfLabel *label = menuContextObj;
    std::intptr_t cdata = reinterpret_cast<std::intptr_t>(client_data);

   switch (cdata)
   {
      case  2: // change text...
         if ( XtIsManaged ( textTextBox) )
              XtCallCallbacks ( textTextBox, XmNmapCallback, NULL );
          else manage_textTextBox();  // 2-22-95 VG
         break;
      case  3: // change color...
         if ( XtIsManaged (textColorBox ) )
              XtCallCallbacks ( textColorBox, XmNmapCallback, NULL );
          else  manage_textColorBox();  // 2-22-95 VG
         break;
      case  4: // change size
         if ( XtIsManaged (textSizeBox ) )
              XtCallCallbacks ( textSizeBox, XmNmapCallback, NULL );
          else  manage_textSizeBox();  // 2-22-95 VG
         break;
      case  5: // cut
         {
		graphicsObj->clearBufferCanvas();
		graphicsObj->createBufferCanvas();
		label->saveTo(*graphicsObj->bufferCanvas());
		label->safeDestruct();
         }
         break;
      case  6: // copy
         {
		graphicsObj->clearBufferCanvas();
		graphicsObj->createBufferCanvas();
		label->saveTo(*graphicsObj->bufferCanvas());
         }
         break;
      }
}



void
bfLabel::change_color_text(Widget, XtPointer, XtPointer cbd )
{
   XmSelectionBoxCallbackStruct *call = ( XmSelectionBoxCallbackStruct *)cbd;
   char *string = NULL;
   bfLabel *label = menuContextObj;
   int sm_key = (int) label->userData();

   if ( XmStringGetLtoR ( call->value, XmSTRING_DEFAULT_CHARSET, &string ) )
   {
       char isnum;
       for(int i=0;i<strlen(string);i++)
       {
          isnum =string[i];
          if (isalpha(isnum)) {
             AlertStatus("Invalid Color enterer, 0-10 accepted");
             return;
          }
       }
       int color = atoi(string);
       SharedMemory::lock shmLock;
       if (color < 0 || color > 10 ) {
         AlertStatus("Invalid Color enterer, 0-10 accepted");
         return;
       }
       color += UI_COLOR_OFFSET; // LTXun01920 add back offset in xdef list
       EVO_SubFlow *subtemp = get_selected_subflow();
       if ( sm_key >= 0 && subtemp )
       {
	 label->gcmColorIndex(color);
	 subtemp->PutBackInt( sm_key, BGO_FG, color );
       }
       XtFree ( string );
       label->color(gcm->get_color(color));
   }
}

void
bfLabel::color(Pixel p)
{
	//_fgPixel = p;
	XSetForeground(_canvas.theDisp, paintGC, p);
	paint();
}

void
bfLabel::map_color_text( Widget widget, XtPointer, XtPointer)
{
   bfLabel *label = menuContextObj;
   int sm_key = (int) label->userData();
   SharedMemory::lock shmLock;

          EVO_SubFlow *subtemp = get_selected_subflow();
          if ( subtemp )
          {
             Widget txt = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
	     char buf[30];
             int color = subtemp->GetBackInt( sm_key, BGO_FG );
	     color -= UI_COLOR_OFFSET; // LTXun01920 subtract offset in xdef list
	     if( color >= 0 )
	       {
	         sprintf(buf,"%d",color);
                 set_motif_text ( txt, buf );
		 label->gcmColorIndex(color);
	       }
             else
	       {
		 set_motif_text ( txt, "0" );
	       }
          }
}


void
bfLabel::map_displayed_text(Widget widget, XtPointer, XtPointer)
{
   bfLabel *label = menuContextObj;
   int sm_key = (int)label->userData ();
   if( sm_key >= 0 ) // qualified !
   {
          SharedMemory::lock shmLock;
          EVO_SubFlow *subtemp = get_selected_subflow();
          if ( subtemp )
          {
             Widget txt = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
             set_motif_text ( txt, subtemp->GetBackStr(sm_key) );
          }
   }
}


void
bfLabel::change_displayed_text(Widget, XtPointer, XtPointer cbd )
{
   XmSelectionBoxCallbackStruct *call = ( XmSelectionBoxCallbackStruct *)cbd;
   char *string = NULL;
   if ( XmStringGetLtoR ( call->value, XmSTRING_DEFAULT_CHARSET, &string ) )
   {
       bfLabel *label = menuContextObj;
       int sm_key = (int)label->userData ();
          if ( sm_key >= 0 ) // qualified !
          {
              SharedMemory::lock shmLock;
              EVO_SubFlow *subtemp = get_selected_subflow();
              if ( subtemp )
              {
                 subtemp->PutBackStr( sm_key, string );
              }
          }
	  label->setString(string);
       XtFree ( string );
   }
}

void
bfLabel::change_size_text(Widget, XtPointer, XtPointer cbd ) // 6-16-95 Vg
{
   XmSelectionBoxCallbackStruct *call = ( XmSelectionBoxCallbackStruct *)cbd;
   char *string = NULL;
   bfLabel *label = menuContextObj;
   int sm_key = (int)label->userData ();
   if ( XmStringGetLtoR ( call->value, XmSTRING_DEFAULT_CHARSET, &string ) )
   {
       char isnum;
       for(int i=0;i<strlen(string);i++)
       {
          isnum =string[i];
          if (isalpha(isnum)) {
             AlertStatus("Invalid Font size entered, 1 - 7 accepted");
             return;
          }
       }

       int fnt = atoi(string);
       if ( fnt < 0 || fnt > MAX_NUMBER_OF_FONTS )
       {
	   AlertStatus("Invalid Font size entered, 1 - 7 accepted");
	   return;
       }

       label->setZoomOffset(fnt - graphicsObj->currentScale());
       if ( sm_key >= 0 ) // qualified !
       {
              SharedMemory::lock shmLock;
              EVO_SubFlow *subtemp = get_selected_subflow();
              if ( subtemp )
              {
                  subtemp->PutBackInt( sm_key, BGO_FONT, fnt); //label->getZoomOffset() );
                  font_resource *fnx = gcm->get_font_resource( graphicsObj->zoomFontIndex(label->getZoomOffset()));    // new access methods
                  if ( fnx )
		  {
        		label->setFont(fnx->GetFont());
		  }
              }
       }
       XtFree ( string );
   }
}

void
bfLabel::map_size_text(Widget widget, XtPointer, XtPointer )  // 6-16-95 VG
{
    bfLabel *label = menuContextObj;
    int sm_key = (int)label->userData ();
    char num[20];
    if ( sm_key >= 0 ) // qualified !
    {
            SharedMemory::lock shmLock;
            EVO_SubFlow *subtemp = get_selected_subflow();
            if ( subtemp )
            {
                Widget txt = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
                //int fnt = subtemp->GetBackInt( sm_key, BGO_FONT );
                //if ( fnt < 0 || fnt > MAX_SCALE_VALUES ) fnt = 4; // badness trap 6-19-95 VG
                sprintf ( num, "%d", label->getZoomOffset() + graphicsObj->currentScale());
                set_motif_text ( txt, num );
          }
   }
}

void
bfLabel::savePosition()
{
    if(!parent)
    {
	// save position in 1:1 scale
        SharedMemory::lock shmLock;
        EVO_SubFlow *subtemp = get_selected_subflow();
        if ( subtemp )
        {
            subtemp->PutBackInt( (int)userData(), BGO_X,
		(int)((((float)_bbox.minXY().x())/_canvas.currentScale()) + .5));
            subtemp->PutBackInt( (int)userData(), BGO_Y,
		(int)((((float)_bbox.minXY().y())/_canvas.currentScale()) + .5) );
        }

	// update our internal offset values
	_offsetX = _bbox.minXY().x();
	_offsetY = _bbox.minXY().y();
    }
}


// scale our size by val
void
bfLabel::scale(float val)
{
	if(!parent)
	{
	    // the canvas has already erased us, so just fix our size


	    zoomOffsets(val);
    	    font_resource *fnx = gcm->get_font_resource(
		graphicsObj->zoomFontIndex(_zoomOffset));
	    if(fnx) setFont( fnx->GetFont());
	    // else maybe we zoomed the font out of reach.
	    else  if(_fontP) setFont(_fontP);
	}
}

