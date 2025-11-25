   
/*
-----------------------------------------------------------------------------
FILE
        baseGraphic.cxx

DESCRIPTION
       
      
	This is the base graphic class, an object which lives in a baseCanvas
	which knows how to render itself and react to events.
     

UPDATES
  
-----------------------------------------------------------------------------
*/
#include "baseCanvas.hxx"

using namespace std;

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::baseGraphic

DESCRIPTION
       
UPDATES
  
-----------------------------------------------------------------------------
*/
       baseGraphic::baseGraphic ( baseCanvas& canv ) :
                        _group(0),
                        _canvas(canv),
                        _active(TRUE),
                        dragBackingStore(0),
                        _fragile(FALSE),
                        _pickable(TRUE),
                        _trackBbox(TRUE),
                        _dragging(FALSE),
                        _invisible(FALSE),
                        _selected(FALSE),
                        _bbox() {};


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::baseGraphic

DESCRIPTION
       
UPDATES
  
-----------------------------------------------------------------------------
*/

baseGraphic::baseGraphic ( baseGraphic& g ) :
                        _group(g.group()),
                        _canvas(g.canvas()),
                        _active(g.active()),
                        dragBackingStore(0),
                        _fragile(g.fragile()),
                        _pickable(g.pickable()),
                        _trackBbox(g.trackBbox()),
                        _dragging(g.dragging()),
                        _invisible(g.invisible()),
                        _selected(g.selected()),
                        _bbox(g.bbox()) {};


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::~baseGraphic


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
baseGraphic::~baseGraphic()
{ 
    // remove us from the _canvas

    // 3-99 BB this is causing some problems for
    // those cases where we didn't put the graphic in the graphic list
    //_canvas.removeGraphic( this );

    // if we have a group pointer, then delete it
    // since group derives from graphic, we'll get called again on the
    // group object to remove it from the _canvas. -the group destructor 
    // dosen't need to worry about it.
    if(_group) delete _group; 
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::repairDamage


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::repairDamage()
{
    _canvas.repairDamage( this );
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::drag


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
Boolean
baseGraphic::drag( int mode )
{
    switch ( mode )
    {
    case DRAG_OK:
	break;
    case BEGIN_DRAG:
	_dragging = TRUE;
	if(!_invisible) dragBackingStore = XCreatePixmap( 
		_canvas.theDisp, 
		_canvas.theDrawable, 
		_bbox.width(),
		_bbox.height(), _canvas.theDepth);
	break;
    case END_DRAG:
	_dragging = FALSE;
	if( dragBackingStore)
	    XFreePixmap( _canvas.theDisp, dragBackingStore);
	dragBackingStore = 0;
	break;
    }
    return TRUE;
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::saveUnder


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::saveUnder()
{
  if(!_invisible)
  {
	       /* get a new snapshot */
	       XCopyArea( _canvas.theDisp, 
			_canvas.theDrawable, dragBackingStore, 
			_canvas.DragGC,
			_bbox.minXY().x(), _bbox.minXY().y(),
			_bbox.width(),
			_bbox.height(), 0,0);
  }
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::restoreUnder


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::restoreUnder()
{
  if(!_invisible && dragBackingStore)
  {
	       /* restore underneath */
	       XCopyArea( _canvas.theDisp, dragBackingStore, 
			_canvas.theDrawable, _canvas.DragGC,
			0,0,
			_bbox.width(),
			_bbox.height(), 
			_bbox.minXY().x(),
			_bbox.minXY().y());
  }
}



   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::btnEventHandler


DESCRIPTION
       
 default button event handler
  set up for button1 -> pick
             button2 -> drag
	       button3 -> menu
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
Boolean
baseGraphic::btnEventHandler( baseCanvas& canv, XEvent& event )
{
Boolean ret = FALSE;
    if( event.type == ButtonPress )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	    pick();
	    break;
	case Button2:
	    canv.dragDownHandler( this, MOUSE_POINT(event));
	    ret = TRUE;
	    break;
	case Button3:
	    break;
	}
    }
    else if( event.type == ButtonRelease )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	    break;
	case Button2:
	    canv.dragUpHandler( MOUSE_POINT(event));
	    ret = TRUE;
	    break;
	case Button3:
	    break;
	}
    }
    return ret;
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::keyEventHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
Boolean
baseGraphic::keyEventHandler( baseCanvas& , XEvent& )
{
    return FALSE;
}

void baseGraphic::connect_ports()
{

}


   
/*
-----------------------------------------------------------------------------
METHOD
        ostream& operator<<


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
ostream& operator<<(ostream &strm, baseGraphic::Type ty)
{
  switch (ty)
  {
  case baseGraphic::NodeType:
    strm << "NodeType"; break;
  case baseGraphic::PortType:
    strm << "PortType"; break;
  case baseGraphic::ArcType:
    strm << "ArcType"; break;
  case baseGraphic::IconType:
    strm << "IconType"; break;
  case baseGraphic::GroupType:
    strm << "GroupType"; break;
  case baseGraphic::LabelType:
    strm << "LabelType"; break;
  default:
    strm << ty << " is not a defined baseGraphic::Type";
  }
  
  return strm;
}

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::group


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
baseGraphicGroup *
baseGraphic::group()
{
    return _group;
}


/* 
void 
baseGraphic::group( baseGraphicGroup *grp ) 
{ 
	_group = grp; 
} 
*/

   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::createGroup


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void 
baseGraphic::createGroup( int level )
{ 
  _group = new baseGraphicGroup(_canvas, level, this );
}


   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::addToGroup


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::addToGroup(baseGraphic *graphic)
{
  if (_group && graphic)
    _group->addMember(graphic);
}


   
/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::removeFromGroup


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::removeFromGroup(baseGraphic *graphic)
{
  if (_group && graphic)
    _group->delMember(graphic);
}

/*
-----------------------------------------------------------------------------
METHOD
        baseGraphic::removeFromCanvas


DESCRIPTION
       
      
     
    
   

UPDATES
  
-----------------------------------------------------------------------------
*/
void
baseGraphic::removeFromCanvas()
{
	_canvas.eraseGraphic(this);
	_canvas.deleteGraphic(this);
}

// stick this here because of problems putting it in the hxx file
void 
baseGraphic::refresh() 
{ _canvas.paintGraphic(this); };

