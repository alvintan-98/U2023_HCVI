
/*
-----------------------------------------------------------------------------
FILE
 	baseCanvas.cc

DESCRIPTION


	This class manages a collection of baseGraphic objects in a
	drawable (canvas).  Group operations can be performed on the
	objects (paint, erase, scale, scroll etc) as well as individual
	operations (drag, pick).


-----------------------------------------------------------------------------
*/

#include <stdio.h>

#include <X11/X.h>
#include <X11/cursorfont.h>
#include <X11/keysym.h>
#include <X11/XKBlib.h>

#include <Xm/Xm.h>

#include <Xm/DrawingA.h>

#include "bfPort.hxx" // 97656 AE 110807 - for PORT_BORDER
#include "bfNode.hxx"

#include "findTestGroupSubFlow.h"	//SPR143462, tasatrya, 11/19/2013

extern Gcm *gcm;
int get_contrasting_fg ( int gcm_color_index ); // 130662
extern int g_last_mouse_pop_x; //139715
extern int g_last_mouse_pop_y;
extern FindTestGroupSubFlow gFindTGSF;	//SPR143462, tasatrya, 11/19/2013

// SPR152146, tasatrya, 2/27/2014
bool g_selectNodeAfterPaste = false;

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::baseCanvas

DESCRIPTION

      CONSTRUCTOR - create an instance of a baseCanvas

	Requires a parent widget Drawing area pointer, a display pointer
	a drawable (window ID) and a screen pointer.  Other arguments are
	defaulted Button1 = select (pick), Button2 = drag, and drag mode
	is BTN_DRAG (mouse down drag),  Alternative is PTR_DRAG for track-ball
	style dragging (mouse press to initiate, mouse press to end)

UPDATES


-----------------------------------------------------------------------------
*/


baseGraphicGroup *baseCanvas::_globalGroup = 0;


baseCanvas :: baseCanvas ( Widget drawWin,
			   Display *_display,
			   Drawable _drawable,
			   Screen *_screen,
			   int width,
			   int height,
			   int _pickButton = Button1,
			   int _dragButton = Button2,
			   int _dragMode = BTN_DRAG ) :

  parentDrawWin( drawWin ),
  theDisp(_display),
  theDrawable( _drawable),
  theScreen( _screen ),
  PickButton(_pickButton),
  DragButton(_dragButton),
  PaintEnabled(TRUE),
  selectGroup(0),
  _bbox(0),
  width_(0),
  height_(0),
  minWidth(0),
  minHeight(0),
  _repairing(0),
  _active(False),
  _currentScale(1),
  _groupMenuCallback(0)

{
  XGCValues values;

  theDepth = DisplayPlanes( theDisp, XScreenNumberOfScreen(theScreen));
  DragMode = _dragMode;   /* BTN_DRAG or PTR_DRAG */
  DragObj = 0;
  dragCursor = XCreateFontCursor(theDisp,XC_fleur);

  // "we" are going to assume that the getParentBackground color has been
  // set to gcm->get_color(FT_GRAPHICS_BACKGROUND) instead of fishing it
  // out of the widget directly 130662

  values.line_style = LineOnOffDash;
  values.line_width = 2;
  values.foreground = get_contrasting_fg(FT_GRAPHICS_BACKGROUND);
  values.function = GXcopy;
  values.graphics_exposures = False;
  BboxGC = XCreateGC( theDisp, theDrawable,
		      GCLineStyle |
		      GCLineWidth |
		      GCForeground |
		      GCFunction |
		      GCGraphicsExposures,
		      &values);

  _bbox = baseGraphicBounds(basePoint(0, 0), basePoint(width, height));  // 97656 AE 07/16/07

  setWidth(width);
  setHeight(height);

  DragGC = XCreateGC( theDisp, theDrawable, 0,0);
  XSetGraphicsExposures( theDisp, DragGC, False );


  	//XSynchronize(theDisp,1);
}

baseCanvas::~baseCanvas()
{
  _active = false;

  // SPR194136
  // Delete selectGroup first as its groupList might be referencing other groups
  // that will be deleted when the bfNode that owns that group goes away
  if( selectGroup )
    {
      delete selectGroup;
      selectGroup = 0;
    }

  LinkedListIterator<baseGraphic> iterator(graphics);
  LinkedList<baseGraphicGroup> delList;
  baseGraphic *p = NULL;
  baseGraphicGroup *g = NULL;

  std::vector<bfNode*> nodes;

  while( p = iterator() )
    {
      if(p->isA() == baseGraphic::GroupType)
	{
	  if(((baseGraphicGroup *)p)->level() == PRIMARY)
	    delList.append((baseGraphicGroup *)p);
	}
  else if (p->isA() == baseGraphic::NodeType)
    nodes.push_back((bfNode*)p);

    }

    for(auto && nodePtr : nodes)
      delete nodePtr;

  LinkedListIterator<baseGraphicGroup> iter(delList);
  while( g = iter() )
    {
      g->safeDestruct();
    }

  //if(graphics.entries()) graphics.clearAndDestroy();
  XFreeGC(theDisp, DragGC);
  XFreeGC(theDisp, BboxGC);
}

/*
  -----------------------------------------------------------------------------
  METHOD

  baseCanvas:: btnEventHandler

  DESCRIPTION

  Btn event handler for all mouse events


  UPDATES


  -----------------------------------------------------------------------------
  */
Boolean baseCanvas :: btnEventHandler( XEvent& event )
{
  baseGraphic *obj = (DragObj ? DragObj : onGraphic( MOUSE_POINT(event)));
  baseGraphicGroup *p = (obj != NULL ? obj->group() : NULL);
  XButtonEvent *ev = (XButtonEvent *)&event;
  XEvent *e = &event;
  XButtonEvent *xev = (XButtonEvent *)e;
  static unsigned int press_time = 0;
#define MIN_DBL_CLICK_TIME	300
  static boolean button_press = false;

  if(!obj)
    {
      if(selectGroup)
	{
	  delete selectGroup;
	  selectGroup = 0;
	}
      if(WHICH_BUTTON(event) == Button1)
	{
	  basePoint pt(event.xbutton.x, event.xbutton.y);
	  switch(event.xany.type)
	    {
	    case ButtonPress:
	      beginRubberBbox(pt);
	      return TRUE;
	    case ButtonRelease:
	      endRubberBbox(pt);
	      return TRUE;
	    }
	}
      return False;
    }
  // select the group if we selected any of its members
  else if((event.xany.type == ButtonPress) && selectGroup
	  && (obj != selectGroup)
	  && selectGroup->onMember(MOUSE_POINT(event))) obj = selectGroup;

  switch( WHICH_BUTTON(event))
    {
    case Button1:
      {
        if(button_press) return true;
	basePoint pt(event.xbutton.x, event.xbutton.y);
	switch(event.xany.type)
	  {
	  case ButtonPress:
	    if(xev->time - press_time < MIN_DBL_CLICK_TIME )
	      {
		baseGraphic *o = obj;
		if(selectGroup)
		  {
		    o = selectGroup->onMember(pt);
		    delete selectGroup;
		    selectGroup = 0;
		  }
		if (o != NULL) o->pick();  // added check for to null to prevent the seg fault; 23-Jun-00 peh
		return True;
	      }

	    press_time = xev->time;


	    if( p && p -> level() == PRIMARY )
	      {
		if(!selectGroup)
		  {
		    selectGroup  = new baseGraphicGroup(*this, TRANSIENT, p);
		    if( selectGroup )
		      {
			p->select();
			selectGroup -> trackBbox(False);
			selectGroup -> showIndividualBboxes(True);
			selectGroup -> showBbox(TRUE);
			addGraphic( selectGroup, 0);
		      }
		    return True;
		  }
		else if( obj != selectGroup )
		  {
		    if( ev->state & ShiftMask )
		      {
			selectGroup -> addMember(p);
			p->select();
			return True;
		      }
		    else
		      {
			delete selectGroup;
			selectGroup = 0;
			selectGroup  = new baseGraphicGroup(*this, TRANSIENT, p);
			if( selectGroup )
			  {
			    p->select();
			    selectGroup -> showIndividualBboxes(True);
			    selectGroup -> trackBbox(False);
			    selectGroup -> showBbox(TRUE);
			    addGraphic( selectGroup, 0);
			  }
			return True;
		      }
		  }
		else
		  {
		    delete selectGroup;
		    selectGroup = 0;
		    press_time = xev->time;

		    //return(obj -> btnEventHandler( *this, event));
		    return True;
		  }
	      }
	    else if(p) return(obj -> btnEventHandler( *this, event));
	    else return False;
	  case ButtonRelease:  // in case we finished on top of an object
	    if(rubberBbox != NullBounds) endRubberBbox(pt);
	    else return(obj -> btnEventHandler( *this, event));
	    return TRUE;
	  }
      }
    case Button2:
      switch(event.xany.type)
        {
        case ButtonPress:
           button_press = true;
           if(selectGroup && (obj != selectGroup))
	   {
	      delete selectGroup;
	      selectGroup = 0;
	   }
           return(obj -> btnEventHandler( *this, event));
        case ButtonRelease:
           button_press = false;
           return (obj -> btnEventHandler( *this, event));
        }
    case Button3:
      if(button_press) return true;
      if(selectGroup && (obj != selectGroup))
	{
	  delete selectGroup;
	  selectGroup = 0;
	}
      return(obj -> btnEventHandler( *this, event));
    }

    return false;
}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::keyEventHandler


DESCRIPTION



UPDATES

-----------------------------------------------------------------------------
*/
Boolean
baseCanvas :: keyEventHandler( XEvent& event )
{
  baseGraphic *obj = 0;

  // look for an object under the pointer
  if(obj = onGraphic( MOUSE_POINT(event)))
    {

      if(obj -> keyEventHandler( *this, event)) return TRUE;

    }

  KeySym keySym = XkbKeycodeToKeysym( theDisp, event.xkey.keycode, 0, event.xkey.state & ShiftMask ? 1 : 0);
  switch (keySym)
    {
    case XK_Left:
      {
	basePoint pt(-20,0);
	scrollCanvas(pt);
	break;
      }
    case XK_Right:
      {
	basePoint pt(20,0);
	scrollCanvas(pt);
	break;
      }
    case XK_Up:
      {
	basePoint pt(0,-20);
	scrollCanvas(pt);
	break;
      }
    case XK_Down:
      {
	basePoint pt(0,20);
	scrollCanvas(pt);
	break;
      }
    default:
      return FALSE;
    }
  return TRUE;
}


/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::dragDownHandler

DESCRIPTION


UPDATES

 	First Release 9/16/94

-----------------------------------------------------------------------------
*/

void
baseCanvas::dragDownHandler( baseGraphic *obj, const basePoint& pt)
{

  if( obj -> drag( DRAG_OK ))
    {

      if( DragMode == PTR_DRAG )
	{
	  if( DragObj )
	    {
	      XUngrabPointer( theDisp, CurrentTime);
	      DragObj = 0;
	      endDrag( obj, pt );
	    }
	  else
	    {
	      /* grab the pointer */
	      /*
		XGrabPointer(theDisp, theDrawable, True, PointerMotionMask,
		GrabModeAsync, GrabModeAsync,
		theDrawable, dragCursor,
		CurrentTime);
		*/
	      DragObj = obj;
	      beginDrag(obj, pt );

	    }
	}
      else
	{
	  XDefineCursor( theDisp, theDrawable, dragCursor);
	  beginDrag(obj, pt );
	  DragObj = obj;
	}
    }
}

/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::dragUpHandler

DESCRIPTION


UPDATES

-----------------------------------------------------------------------------
*/

void
baseCanvas::dragUpHandler( const basePoint& pt)
{
  if(DragObj )
    {
      if( DragMode == BTN_DRAG )
	{
	  continueDrag(DragObj,pt);
	  XUndefineCursor( theDisp, theDrawable );
	  endDrag(DragObj, pt );
	  refreshCanvas();
	  DragObj = 0;
	}
    }
}


/*
-----------------------------------------------------------------------------

METHOD

	baseCanvas::motionHintEventHandler


DESCRIPTION

UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas :: motionHintEventHandler()
{

  if( DragObj )
    {
      Window root = Window(), child = Window();
      int root_x = 0, root_y = 0, win_x = 0, win_y = 0;
      unsigned int keys = 0;
      XQueryPointer(theDisp,theDrawable,&root,&child,&root_x,&root_y,&win_x,&win_y,&keys);
         // Xquery may return a negitive number.  This is because the location it read for the pointer was about
         // 100-200 pixels off from the actual location.  This is causing the drawing area to behave badly. I am
         // going to just use the maximum value - 200 this will be close to the original location. At least it won't
         // force the user to reload the program.  peh 03-23-04
         if(win_x < 0 || win_x > 32600 ) win_x = 32600;
         if(win_y < 0 || win_y > 32600) win_y = 32600;
      basePoint pt(win_x, win_y);
      continueDrag( DragObj, pt );
    }
  else if(rubberBbox != NullBounds)
    {
      Window root = Window(), child = Window();
      int root_x = 0, root_y = 0, win_x = 0, win_y = 0;
      unsigned int keys = 0;
      XQueryPointer(theDisp,theDrawable,&root,&child,&root_x,&root_y,&win_x,&win_y,&keys);
         // Xquery may return a negitive number.  This is because the location it read for the pointer was about
         // 100-200 pixels off from the actual location.  This is causing the drawing area to behave badly. I am
         // going to just use the maximum value - 200 this will be close to the original location. At least it won't
         // force the user to reload the program.  peh 03-23-04
         if(win_x < 0 || win_x > 32600 ) win_x = 32600;
         if(win_y < 0 || win_y > 32600) win_y = 32600;

      basePoint pt(win_x, win_y);
      continueRubberBbox( pt );
    }
}


/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::addGraphic


DESCRIPTION






UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: addGraphic( baseGraphic  *obj, const basePoint& pt )
{

  // place it at pt coord -assumming it's starting at 0
  obj->bbox() += pt;

  if(obj->trackBbox())
    {

      if(obj->group()) obj->group()->bbox() += pt;

      // 97656 AE 110707 start
      //
      // Fixed the computations to allow for the extra border space.
      // Then update the width and height of the canvas.
      //
      //
      baseGraphicBounds tmpBbox(obj->bbox().minXY(), obj->bbox().maxXY() + PORT_BORDER);
      _bbox = _bbox.max(tmpBbox);

      setWidth( _bbox.maxXY().x());
      setHeight( _bbox.maxXY().y());
      //
      //
      // 97656 AE 110707 end
    }

  /* add object to the end of the list */
  graphics.append(obj);
  paintGraphic(obj);

  // scroll the canvas to keep our objects all in positive territory
  if(_bbox.minXY() < 0)
    scrollCanvas( basePoint(  _bbox.minXY().x() < 0 ? -_bbox.minXY().x() : 0,
			      _bbox.minXY().y() < 0 ? -_bbox.minXY().y() : 0  ) );

}

/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::addGroup


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas :: addGroup( baseGraphicGroup *obj )
{
  /* add object to the end of the list */
  groups.append(obj);
}


/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::removeGroup


DESCRIPTION






UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: removeGroup( baseGraphicGroup  *obj)
{
  obj->unselect();
  eraseGraphic( obj );
  repairDamage( obj );
  groups.remove(obj);
  graphics.remove(obj);
  if(selectGroup == obj)
  {
     selectGroup = 0;
  }
}


/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::paintCanvas()


DESCRIPTION

      paints only PRIMARY groups




UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: paintCanvas()
{
  baseGraphicGroup *p = NULL;
  LinkedListIterator<baseGraphic> iterator(groups);

  if(!PaintEnabled) return;

  XClearWindow(theDisp,theDrawable);

  /* call the paint routines for all the objects */
  while(p = (baseGraphicGroup *)iterator())
    {
      if( p->level() == PRIMARY ) paintGraphic(p);
    }
}


/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::eraseCanvas()

SYNOPSIS BELOW

DESCRIPTION

      	erases only PRIMARY groups




UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: eraseCanvas()
{
  LinkedListIterator<baseGraphic> iterator(groups);

  /* call the erase routines for all the objects */

  // advance the iterator to the last entry and iterate from the end.
  if (!groups.isEmpty()) {
    iterator += groups.entries();
    do
      {
	baseGraphicGroup *p = (baseGraphicGroup *)iterator.key();
	if( p -> level() == PRIMARY ) eraseGraphic( p );
      } while (--iterator);
  }
}

void
baseCanvas::refreshCanvas()
{
  baseGraphicGroup *p = NULL;
  LinkedListIterator<baseGraphic> iterator(groups);

  if(!PaintEnabled) return;

  clearCanvas();

  /* call the paint routines for all the objects */
  while(p = (baseGraphicGroup *)iterator())
    {
      if( p->level() == PRIMARY ) refreshGraphic(p);
    }

  if(selectGroup != NULL)
    selectGroup->paintGroupBbox();

  if (XtIsManaged(findTestGroupSubFlowSelectionBox))
  {
	  gFindTGSF.RefreshFindTestGroupSubFlow();   //SPR143462, tasatrya, 11/19/2013
  }

}

/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::onGraphic


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/

baseGraphic *
baseCanvas :: onGraphic( const basePoint& pt )
{
  // check all individual graphics
  LinkedListIterator<baseGraphic> iter(graphics);

  /* find the first group which is at this position */

  // advance the iter to the last entry and iterate from the end.
  if (!graphics.isEmpty()) {
    iter += graphics.entries();
    do
      {
	baseGraphic *p = iter.key();
	if( p -> pickable() &&
	    p -> bbox().contains( pt ))
	  {
	    if( p -> group() )
	      return( p -> group() -> onMember( pt ));
	    else
	      return p;
	  }
      } while (--iter);
  }


  return (baseGraphic *)0;
}

/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::onNearestGraphicType


DESCRIPTION

      find the closest given type graphic within the given range of pixels




UPDATES


-----------------------------------------------------------------------------
*/

baseGraphic *
baseCanvas :: onNearestGraphicType( int type, int range, const basePoint& pt )
{
  LinkedListIterator<baseGraphic> iterator(graphics);
  baseGraphic *p = NULL, *best = 0;
  int closest = 9999;
  basePoint diff;

  while(p = iterator())
    {
      if(p -> isA() == type)
	{
	  diff = abs(pt - p->bbox().center());
	  if((diff.x() < range) && (diff.y() < range) &&
	     (diff.x() + diff.y()) < closest )
	    {
	      closest = diff.x() + diff.y();
	      best = p;
	    }
	}
    }


  return best;
}



/*
-----------------------------------------------------------------------------
METHOD

	baseCanvas::scaleCanvas


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/

void
baseCanvas :: scaleCanvas(float val)
{
  baseGraphicGroup *p = NULL;
  //LinkedListIterator<baseGraphic> iterator(graphics);
  LinkedListIterator<baseGraphic> iterator(groups);

  /* erase all the objects */
  clearCanvas();
  PaintEnabled = FALSE;
  float scaleFactor = val / _currentScale;

  setWidth((int)(width_ * scaleFactor) );
  setHeight((int)(height_ * scaleFactor) );

  /* call the scale routines for all the objects */
  while(p = (baseGraphicGroup *)iterator())
    {
      if( p->level() == PRIMARY )
	{
	  p -> scale(scaleFactor);
	}
    }

  /* call the scaleFragile routines for all the objects */
  LinkedListIterator<baseGraphic> iter(graphics);
  baseGraphic *g = NULL;

  while(g = iter())
    {
      if( g -> fragile() && g -> _active )
	g -> scaleFragile(scaleFactor);
    }

  _currentScale = val;
  // now re-fit the group bboxes
  iterator.reset();
  while(p = (baseGraphicGroup *)iterator())
    {
      if( p->level() == PRIMARY )
	{
	  p -> fitBbox();
	}
    }

  PaintEnabled = TRUE;
  /* now paint the whole list */
  paintCanvas();
}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::scrollCanvas


DESCRIPTION

      scroll the canvas.  Make sure to keep all the object in positive
      territory, and stretch the canvas if needed to keep them from falling
      off the edge.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas :: scrollCanvas( const basePoint& delta )
{
  baseGraphic *p = NULL;
  LinkedListIterator<baseGraphic> iterator(graphics);
  basePoint minPt = _bbox.minXY() + delta;
  basePoint pt;

  /* erase all the objects */
  eraseCanvas();
  PaintEnabled = FALSE;

  if(minPt < 0)
    pt = delta + basePoint(
			   (minPt.x() < 0 ? -minPt.x() : 0),
			   (minPt.y() < 0 ? -minPt.y() : 0)
			   );
  else
    pt = delta;

  //eraseBbox(_bbox);
  _bbox += pt;
  //paintBbox(_bbox);


  // stretch the canvas if we need to
  if(_bbox.maxXY().x() > width_) setWidth(_bbox.maxXY().x());

  if(_bbox.maxXY().y() > height_) setHeight(_bbox.maxXY().y());


  while(p = iterator())
    {
      p->bbox() += pt;

      // groups are graphics, but are not in the graphics list
      // so move the bbox along with  everyone
      if( p -> group() )
	p -> group() -> bbox() += pt;

    }


  PaintEnabled = TRUE;
  /* now paint the whole list */
  paintCanvas();
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::repairDamage


DESCRIPTION

      repaint graphics intersected by the offending bbox




UPDATES


-----------------------------------------------------------------------------
*/

void
baseCanvas :: repairDamage( baseGraphic  *obj)
{
  baseGraphic *p = NULL;
  if(!PaintEnabled) return;

  LinkedListIterator<baseGraphic> iterator(graphics);

  _repairing = TRUE;

  while(p = iterator())
    {
      //if(!p->isMember(obj))
      if( p != obj )
	{
	  /* if geom's touch */
	  if( p -> bbox().intersects ( obj -> bbox() ))
    	    {
	      //------------------------------------------------------
	      // -this still has problems, ghosts objects (extra paints)
	      if( p->group() && !p->group()->isMember(obj))
		paintGraphic( p->group());
	      else
		if(!p->group()) paintGraphic(p);
	      //------------------------------------------------------

	      //		paintGraphic(p);
	    }
	}
    }

  _repairing = FALSE;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::repairCrossingDamage


DESCRIPTION

	repairCrossingDamage

	given an array of XPoints, paint all graphics
	intersected by the line connecting all points





UPDATES


-----------------------------------------------------------------------------
*/

void
baseCanvas::repairCrossingDamage(baseGraphic *obj, XPoint *pts, int nPts)
{
  LinkedList<baseGraphic> damageList;
  baseGraphic *g = NULL;
  baseGraphicGroup *parentGroup = obj->group();
  baseGraphicBounds box;

  for ( int i = 0; i < nPts -1; i++ )
    {
      baseGraphicBounds region(basePoint( (pts+i)->x, (pts+i)->y),
			       basePoint((pts+i+1)->x,(pts+i+1)->y));

      box = region.abs_zoom(4);

      {
	// find all the graphics intersected by this box
	LinkedListIterator<baseGraphic> iterator(graphics);

	while( g = iterator() )
	  {
	    if(parentGroup && parentGroup->isMember(g)) continue;

	    if( g != obj && /*g -> pickable() &&*/
		g -> bbox().intersects( box ))
	      {

		// just put groups on the to paint list
		// but make sure they don't include the instigator (obj)
		baseGraphic *grp = (baseGraphic *)g->group();


#if 0
		if(!grp ||
		   ( grp && !((baseGraphicGroup *)grp)->isMember(obj)))
		  {
#endif

		    if(!grp) grp = g;


		    if( damageList.isEmpty() )
		      damageList.append( grp );
		    else if( !damageList.find( grp ))
		      damageList.append( grp );
#if 0
		  }
		// this patch was put in 7/10/95 to clean up
		// corruption of ports when arcs are initiated.
		// since the arc is a member of the port group
		// we'll just add the port itself to the damage
		// list.
		else if(grp)  // group contains obj
		  {
		    if( damageList.isEmpty() )
		      damageList.append( g );
		    else if( !damageList.find( g ))
		      damageList.append( g );

		  }
#endif
	      }
	  }
      }
    }
  {
    LinkedListIterator<baseGraphic> iterator(damageList);

    _repairing = TRUE;

    /* call the paint routines for all the objects */
    while(g = iterator())
      {
	paintGraphic(g);
      }

    _repairing = FALSE;
  }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::beginDrag


DESCRIPTION

      prepare to drag an object, create a GC then erase the object,
      repair any damage caused, load the backing store, and then
      repaint the graphic. -Just like nothing happened...




UPDATES


-----------------------------------------------------------------------------
*/

void
baseCanvas :: beginDrag( baseGraphic *obj, const basePoint& pt )
{

  baseGraphic *p = (baseGraphic *)obj->group();

  // if we have a PRIMARY group, then stick it on top
  if(p && ((baseGraphicGroup *)p)->level() == PRIMARY)
    {
      groups.remove(p);
      groups.append(p);
    }

  if( !p ) p = obj;


  // first put the object on the top of the display list
  graphics.remove(obj);
  graphics.append(obj);

  // tell it we're going to drag it
  p -> drag( BEGIN_DRAG );

  /* erase the group */
  eraseGraphic( p );


  // disable the group we're dragging so they don't get
  // painted by a repairDamage call
  p -> disable();

  /* clean up any damage */
  // anybody touched by the group will repaint
  p -> repairDamage();
  refreshFragileGraphics();

  // now tell the group to grab a snapshot of a clean window
  p -> saveUnder();

  // ok, now it's ok to be painted
  p -> enable();

  /* repaint it */
  paintGraphic( p );


  LastPt = pt;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::endDrag


DESCRIPTION

      end the drag operation.  Repair any fragile graphics that may have
      been disturbed and not repaired, Then resize the canvas to enclose the
      drawing.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas :: endDrag( baseGraphic *obj, const basePoint&)
{
  baseGraphic *g = (baseGraphic *)obj->group();

  if( !g ) g = obj;

  // special case a selectGroup
  if( g == selectGroup )
    {
      selectGroup->showBbox(False);
    }


  // tell the group we're done dragging
  g -> drag ( END_DRAG );

  // refresh the group
  DragObj = 0;

  // wait and refresh the whole canvas...
  /*
    paintGraphic(g);

    // repaint any graphics which may have been damaged and not repaired
    refreshFragileGraphics();
    */

  refreshCanvas();

  // special case a selectGroup
  if( g == selectGroup )
    {
      selectGroup->showBbox(True);
    }



  // resize the canvas to fit around PRIMARY groups
  LinkedListIterator<baseGraphic> iterator(groups);
  baseGraphicGroup *grp = NULL;
  baseGraphicBounds tmpBbox(0, 0); // 97656 AE 110707
  			                       // Initialize this var so we don't have to keep checking it in the code!

  // make a list of intersectors
  while(grp = (baseGraphicGroup *)iterator())
    {
      if( grp -> level() == PRIMARY )
      {
         tmpBbox = tmpBbox.max(grp->bbox()); // 97656 AE 110707 -- per above
      }
    }
  tmpBbox = baseGraphicBounds(tmpBbox.minXY(), tmpBbox.maxXY() + PORT_BORDER); // 97656 AE 11/02/07 ...
  _bbox = _bbox.max(tmpBbox); // 97656 AE 11/02/07 ...fix the computation so _bbox doesn't keep growing

  setWidth( _bbox.maxXY().x());
  setHeight( _bbox.maxXY().y());
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::continueDrag


DESCRIPTION

      This is the meat of the drag operation for graphics.
      Notice that the object is dragged left into negative territory,
      the canvas is scrolled right to compensate (except for the dragged object)
      and if the object is dragged off the end of the current canvas edge
      (right or bottom) then the canvas is resized to compensate.



UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: continueDrag( baseGraphic *obj, const basePoint& cursor_pt )
{

  basePoint pt = cursor_pt;

  if(pt.x() < 0) pt.x(0);
  if(pt.y() < 0) pt.y(0);

  basePoint delta = pt - LastPt;

  baseGraphic *g = (baseGraphic *)obj->group();
  //basePoint npt = pt;

  LastPt = pt;

  basePoint  min_delta;
  min_delta.x( obj->bbox().minXY().x());
  min_delta.y( obj->bbox().minXY().y());
  if ((min_delta.x() + delta.x()) < 0) delta.x(-min_delta.x());
  if ((min_delta.y() + delta.y()) < 0) delta.y(-min_delta.y());
  // now assure that the cursor is positive with respect to the object
  // otherwise 0 that component of the delta changed to the min value to assure
  // that the object remain visible on the screen.  23-Jun-00 peh
  if(delta.x() > 0)
    {
      if(pt.x() < obj->bbox().center().x()) delta.x(0);
    }
  else
    {
      if(pt.x() > obj->bbox().center().x()) delta.x(0);
    }

  if( delta.y() > 0)
    {
      if( pt.y() < obj->bbox().center().y()) delta.y(0);
    }
  else
    {
      if( pt.y() > obj->bbox().center().y()) delta.y(0);
    }


  if(!delta) return;

  if(!g) g = obj;


  // disable the group so we don't get painted by a repairDamage call
  g -> disable();

  // refresh the window the way it was
  g -> restoreUnder();


  /* move it's geom */
  // the primary group is under constrain control
  (void)g->drag_constrain(delta );

  // this code will cause the canvas to scroll or grow as we move negative
  // There are some problems however,
  // first, the user will find this somewhat unexpected and can scroll
  // objects off the screen quickly, -it's hard to get them back
  // Secondly, there are some bugs, if the driver group has an
  // arc connected to the "pushed" group, then arc turds are left
  // in some situations the canvas is not resized large enough to contain
  // the newly scrolled objects and they cannot be retrieved.
  // so for now, we'll take this feature out.... 1/95
  /*
    if((g->isA() == baseGraphic::GroupType) &&
    (((baseGraphicGroup *)g)->level() == PRIMARY))
    {

    // test a bbox that encloses everyone
    baseGraphicBounds test_bbox = _bbox.max(g -> bbox());


    // scroll the canvas to keep our objects all in positive territory
    if(test_bbox.minXY() < 0)
    {
    basePoint delta(
    test_bbox.minXY().x() < 0 ? -test_bbox.minXY().x() : 0,
    test_bbox.minXY().y() < 0 ? -test_bbox.minXY().y() : 0
    );
    // scroll the canvas
    scrollCanvas( delta );
    // compensate for our driver to keep him stationary
    (void)g -> drag_constrain(-delta);
    }
    }
    */

  //eraseBbox(_bbox);
  // adjust our bbox to enclose everyone
  _bbox = _bbox.max(g -> bbox());
  //paintBbox(_bbox);

  // stretch the canvas if we need to
  if(_bbox.maxXY().x() > width_) setWidth(_bbox.maxXY().x());

  if(_bbox.maxXY().y() > height_) setHeight(_bbox.maxXY().y());


  /* get a new snapshot */
  g -> saveUnder();

  // ok it's ok to paint now
  g -> enable();

  /* repaint it */
  paintGraphic( g );



}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::moveGraphic


DESCRIPTION


     move a graphic



UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: moveGraphic( baseGraphic  *obj, const basePoint &delta)
{
  /* erase the graphic or it's group */
  baseGraphic *p = (baseGraphic *)obj->group();
  if( !p ) p = obj;
  eraseGraphic( p );


	// disable the group we're moving so they don't get
	// painted by a repairDamage call
  p -> disable();

  /* clean up any damage */
  // anybody touched by the group will repaint
  p -> repairDamage();
  refreshFragileGraphics();

  /* move it's geom */
  p->drag_unconstrain(delta);

  // adjust our bbox to enclose everyone
  _bbox = _bbox.max(p -> bbox());

  // stretch the canvas if we need to
  if(_bbox.maxXY().x() > width_) setWidth(_bbox.maxXY().x());
  if(_bbox.maxXY().y() > height_) setHeight(_bbox.maxXY().y());

    // ok it's ok to paint now
  p -> enable();

  /* repaint it */
  paintGraphic( p );

}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::paintGraphic


DESCRIPTION


     paint a graphic object, first check for pertinent flags



UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas :: paintGraphic( baseGraphic  *obj)
{
  if(_active && PaintEnabled && obj -> _active && !obj -> _invisible)
    {
      obj -> paint();
    }
}

void
baseCanvas :: refreshGraphic( baseGraphic  *obj)
{
  if(_active && PaintEnabled && obj -> _active && !obj -> _invisible)
    {
      obj -> refresh();
    }
}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::eraseGraphic


DESCRIPTION

      erase a graphic object, first check for pertinent flags




UPDATES


-----------------------------------------------------------------------------
*/
void
baseCanvas :: eraseGraphic( baseGraphic  *obj)
{
  if(_active && PaintEnabled && obj -> _active && !obj -> _invisible)
    {
      obj -> erase();
    }
}



/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::refreshFragileGraphics

SYNOPSIS BELOW

DESCRIPTION

      This routine is used to paint graphic objects which set
      the fragile flag. (Arcs)  This type of refresh is not based
      on bbox damage assessment but is used for graphics which can
      be damaged without being notified through the normal damage control.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::refreshFragileGraphics()
{
  LinkedListIterator<baseGraphic> iterator(graphics);
  baseGraphic *g = NULL;

  // If this canvas is not active then there is nothing to repair
  if (!_active)
    return;

  // call the refresh routines for all the objects registered as fragile
  while(g = iterator())
    {
      if( g -> fragile() && g -> _active )
	g -> refresh();
    }

}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::setWidth


DESCRIPTION


      This routine sets the drawing window height.  This then
      causes the scrollWindow to resize the scrollbars to match.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::setWidth(int w)
{
  if(!minWidth)
    {
      minWidth = w;
      width_ = w;
      setParentWidth(w);
    }
  else if((w >  width_) && (w > minWidth))
    {
      if ( w > 32600) // don't let anything bigger be used will corrupt the canvas.
         width_= 30000;
      else
         width_ = w;
      setParentWidth(w);
    }
}


/*
METHOD
  	baseCanvas::setHeight


DESCRIPTION

      This routine sets the drawing window height.  This then
      causes the scrollWindow to resize the scrollbars to match.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::setHeight(int h)
{
  if(!minHeight)
    {
      minHeight = h;
      height_ = h;
      setParentHeight(h);
    }
  else if((h != height_) && (h > minHeight))
    {
      height_ = h;
      setParentHeight(h);
    }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::paintBbox

SYNOPSIS BELOW

DESCRIPTION

      This routine paints a bbox on the screen using BboxGC




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::paintBbox( const baseGraphicBounds &box )
{
  //XSetFunction(theDisp,BboxGC,GXinvert );
  XSetForeground(theDisp,BboxGC, get_contrasting_fg(FT_GRAPHICS_BACKGROUND));
  if(!_active) return;
  XDrawRectangle(theDisp,theDrawable,BboxGC,
		 box.minXY().x(),
		 box.minXY().y(),
		 box.width(),
		 box.height());
}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::eraseBbox


DESCRIPTION

      This routine erases a bbox on the screen using BboxGC




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::eraseBbox( const baseGraphicBounds &box )
{
  //XSetFunction(theDisp,BboxGC,GXcopy );
  XSetForeground(theDisp,BboxGC, gcm->get_color(FT_GRAPHICS_BACKGROUND));
  if(!_active) return;

  XDrawRectangle(theDisp,theDrawable,BboxGC,
		 box.minXY().x(),
		 box.minXY().y(),
		 box.width(),
		 box.height());
}


/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::beginRubberBbox


DESCRIPTION

      This begins the drawing of a new rubber bbox.  If one
      currently exists, delete it first.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::beginRubberBbox(const basePoint &pt)
{
  rubberBbox = pt;
}

/*
-----------------------------------------------------------------------------
METHOD
        baseCanvas::continueRubberBbox


DESCRIPTION

      This is the motion event routine called during the drawing of
      of a rubber bbox.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::continueRubberBbox(const basePoint &pt)
{
  eraseBbox(rubberBbox);
  if (rubberBbox < pt )
     rubberBbox.maxXY(pt);
  else
     rubberBbox.minXY(pt);
  rubberBbox = rubberBbox.abs();
  paintBbox(rubberBbox);
}


/*
-----------------------------------------------------------------------------
METHOD
  	baseCanvas::endRubberBbox


DESCRIPTION

      Creates a temporary group of objects intersected by the drawn
      rubber bbox.  This new group can be dragged as another object.
      The group is deleted when the next group is created.
      If no objects are found inside or intersected by the bbox, then
      the group is not created.




UPDATES

-----------------------------------------------------------------------------
*/
void
baseCanvas::endRubberBbox(const basePoint &pt)
{
  LinkedListIterator<baseGraphic> iterator(groups);
  baseGraphicGroup *g = NULL;

  if(!rubberBbox) return;

  eraseBbox(rubberBbox);
  if (rubberBbox < pt )
     rubberBbox.maxXY(pt);
  else
     rubberBbox.minXY(pt);
  rubberBbox = rubberBbox.abs();
  // make a list of intersectors
  while(g = (baseGraphicGroup *)iterator())
    {
      if( g -> level() == PRIMARY )
	{
	  if(rubberBbox.intersects(g->bbox()))
	    {
	      if(!selectGroup)
	        {
		  selectGroup  = new baseGraphicGroup(*this, TRANSIENT, g);
	        }
	      else
		{
		  selectGroup -> addMember(g);
		  g->select();   // notify the object
		}
	    }
	}
    }
  rubberBbox = 0;
  if( selectGroup )
    {
      selectGroup->showIndividualBboxes(True);
      selectGroup->trackBbox(False);
      selectGroup -> showBbox(TRUE);
      addGraphic( selectGroup, 0);
    }

  refreshCanvas();  // damage control
}



/*
-----------------------------------------------------------------------------
METHOD
  	baseCanvas::allocColor


DESCRIPTION



UPDATES

-----------------------------------------------------------------------------
*/


baseGraphic *
baseCanvasIterator::operator() ()
{
  baseGraphic *o = NULL;
  while (index < _canv->graphics.entries())
    {

      baseGraphic *g = _canv->graphics.at(index++);
      if(!g) break;
      if( _type == baseGraphic::AllTypes ) return g;
      else if( _type == g->isA() ) return g;
    }
  return o;
}



//------------------
// cut, copy, paste
//------------------


// paste all items in the given canvas into ours
void
baseCanvas::pasteFrom(baseCanvas& canv)
{
  baseGraphicGroup *g = NULL;

//   Window root = Window(), child = Window();
//   int root_x = 0, root_y = 0, win_x = 0, win_y = 0;
//   unsigned int keys_buttons = 0;
//   XQueryPointer(theDisp,theDrawable,&root,&child,&root_x,&root_y,&win_x,&win_y,&keys_buttons);
//          // Xquery may return a negitive number.  This is because the location it read for the pointer was about
//          // 100-200 pixels off from the actual location.  This is causing the drawing area to behave badly. I am
//          // going to just use the maximum value - 200 this will be close to the original location. At least it won't
//          // force the user to reload the program.  peh 03-23-04
//          if(win_x < 0 || win_x > 32600 ) win_x = 32600;
//          if(win_y < 0 || win_y > 32600) win_y = 32600;

// this gets is close to where the Paste menu entry is, but
// it should be where the menu started.

  if(g = canv.currentSelectGroup())
    {
      // SPR152146, tasatrya, 2/27/2014
      g_selectNodeAfterPaste = true;

      g->copyTo(*this, g_last_mouse_pop_x, g_last_mouse_pop_y); //139715
	  if (XtIsManaged(findTestGroupSubFlowSelectionBox))
	  {
		  gFindTGSF.RefreshFindTestGroupSubFlow();   //SPR143462, tasatrya, 11/19/2013
	  }
    }
}


// make an obj selected
Boolean
baseCanvas::selectObj(baseGraphic *p, Boolean callSelect)
{
  if(!selectGroup)
    {
      delete selectGroup;
      selectGroup  = new baseGraphicGroup(*this, TRANSIENT, p);
      if( selectGroup )
	{
	  if(callSelect) p->select();
	  selectGroup -> trackBbox(True);
	  selectGroup -> showIndividualBboxes(True);
	  selectGroup -> showBbox(TRUE);
	  addGraphic( selectGroup, 0);
	}
      return True;
    }
  else
    {
      selectGroup -> addMember(p);
      if(callSelect) p->select();
      return True;
    }
}

//To delete selected group
void baseCanvas::delSelectGroup()
{
  if(selectGroup != NULL)
    delete selectGroup; selectGroup = 0;
}

