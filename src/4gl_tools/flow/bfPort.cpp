
/*
---------------------------------------------------
FILE
        bfPort.cxx

DESCRIPTION






UPDATES

---------------------------------------------------
*/
//-------------------------------------------------
#include "bfWindow.hxx"

#include <math.h>


#include "bfConnector.hxx"

//#include <tool_globals.hxx>
//extern Gcm *gcm;
int get_contrasting_fg ( int gcm_color_index ); // 130662


extern int evConnectFlownodes ( int from_state, int number, int  to_state);
extern void evDisconnectFlownode ( int from_state, int port_number );
extern int text_toggles[ITXT_LAST];
extern Gcm *gcm;
extern bfWindow *graphicsObj;
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

/*
---------------------------------------------------
METHOD
        bfPort::bfPort


DESCRIPTION






UPDATES

---------------------------------------------------
*/
//------------------------- CONSTRUCTORS ----------------
bfPort::bfPort(
	baseCanvas& canv,
	bfNode *parent,
	int num,
	const PortData &portData,
	PortIOType io
	) : baseGraphic(canv),
            _type(io),
	    _portNumber(num),
	    _parentNode(parent),
	    _label(0),
	    _endRotate(0),
	    _currentPos(0,0),
	    _showText(0),
	    _defaultColor(portData.color),
	    _shapeType(portData.shape),
            maxConnectors(portData.maxConnections)
{

  _controlPointExtension = 0; //integerResource("bezierControlPointExtension");
  if( !_controlPointExtension ) _controlPointExtension = 30;

  _controlPointAngled = False; //booleanResource("bezierControlPointAngled");

  // Took this out of shape - should ADD a constructor to the graphic
  // and pass in the bbox...
  _bbox =
    baseGraphicBounds(basePoint(0,0),
		    basePoint((int)(portData.width),
				(int)(portData.height)));

  // get a shape
  _shape = bfShape::makeShape ( canv,
			portData.shape,
			portData.color,
                        portData.width,
			portData.height,
                        portData.borderColor,
			portData.borderWidth
			);


  _currentAngle = portData.angle;  // were starting here

  // get our constraints obj
  if(parent)
  {
	_constraints = parent->constraints(*this);
    initialPosition = getPointPosition(portData.angle);
  }




  // need to create the group because addGraphic uses it
  // Tell base class to create a group for us, and add the port's group to
  if (parentNode())
      createGroup(SECONDARY);
  else
      createGroup(PRIMARY);

  //group()->showBbox(TRUE);

  // don't paint it yet, it might have to rotate
  _active = False;
  // this also creates a valid bbox
  canv.addGraphic(this, initialPosition);

  // add the label
  addLabel(portData.label);

  // don't display it if were too small
  if(_bbox.width() < 12) disableText();

  _active = True;
  _canvas.paintGraphic(this);


  // -moved to *below* addGraphic* so that the object has valid coordinates
  // in it's bbox *before* adding to a group, otherwise the group's bbox will
  // get railed to 0,0

  // our parent bfNode's group.
  if (parentNode())
    parentNode()->addToGroup(group());

    savePosition();
}


/*
---------------------------------------------------
METHOD
        bfPort::~bfPort


DESCRIPTION






UPDATES

---------------------------------------------------
*/
bfPort::~bfPort()
{
   // tell my connectors to delete
int i = 0;
   while( !_connectors.isEmpty())
   {
      delete _connectors.removeFirst();
   }

   // Remove our group from our parent bfNode's group
   if (parentNode())
     parentNode()->removeFromGroup(group());

   group() -> removeFromCanvas();

   //group() -> erase();
   //group() -> disable();




#ifndef USE_TATOO
   // delete our label
   if(_label) delete _label;
   _label = 0;
#endif

   // tell the shape to delete
   delete _shape;

   _active = FALSE;
}



/*
---------------------------------------------------
METHOD
        bfPort::color


DESCRIPTION

      Fetches or changes the port color.




---------------------------------------------------
*/

void bfPort::color(Pixel newColor)
{
  _shape->color(newColor);
  group()->refresh();
}


/*
---------------------------------------------------
METHOD
        bfPort::paint


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfPort::paint()
{
  _shape -> paint( bbox(), _canvas.theDrawable );
}


/*
---------------------------------------------------
METHOD
        bfPort::erase


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfPort::erase()
{
  _shape -> erase( bbox(), _canvas.theDrawable);
}


/*
---------------------------------------------------
METHOD
        bfPort::drag


DESCRIPTION






UPDATES


---------------------------------------------------
*/
Boolean
bfPort::drag( int mode )
{
Boolean status = TRUE;

    switch ( mode )
    {
    case DRAG_OK:
        status = moveable();
	break;
    case BEGIN_DRAG:
	baseGraphic::drag(mode);
	break;
    case END_DRAG:
	baseGraphic::drag(mode);

	updateArcText( &text_toggles[0] );  // hack those things...
	savePosition();

	break;
    }

  return status;
}


/*
---------------------------------------------------
METHOD
        bfPort::drag_constrain


DESCRIPTION






UPDATES

---------------------------------------------------
*/
basePoint
bfPort::drag_constrain( const basePoint& delta )
{

	basePoint pt = bbox().center() + delta;

	_currentAngle = (int)anglePosition(pt);
	basePoint pos = getPointPosition(_currentAngle);
	baseGraphicBounds newBbox(pos,pos + basePoint(bbox().width(),bbox().height()));
	basePoint newDelta = basePoint(pos - bbox().minXY());

	_bbox = newBbox;

	return newDelta;

}

#if 0
  if (parentNode() == NULL)
    return baseGraphic::drag_constrain(delta);


  basePoint newPos = _constraints->newPosition(_currentPos, delta );

  basePoint deltaPt(bbox().minXY());
  // deltaPt += delta;

  char originalOrientation = orientation();

  if( delta.x() )
  {
    //if( deltaPt.y() <= (parentNode().bbox().minXY().y() - bbox().height()+ 5) ||
    if( deltaPt.y() <= (parentNode()->bbox().minXY().y()) ||
	deltaPt.y() >= parentNode()->bbox().maxXY().y() - 5 )
    {
	if(deltaPt.y() <= (parentNode()->bbox().minXY().y()))
	  deltaPt.y(parentNode()->bbox().minXY().y() - bbox().height());
	if(deltaPt.y() >= parentNode()->bbox().maxXY().y() -5 )
	  deltaPt.y(parentNode()->bbox().maxXY().y());

	deltaPt.x(deltaPt.x() + delta.x());
  	if( deltaPt.x() > parentNode()->bbox().maxXY().x() )
	    deltaPt.x(parentNode()->bbox().maxXY().x() );
  	else if( deltaPt.x() < parentNode()->bbox().minXY().x() - bbox().width())
	    deltaPt.x(parentNode()->bbox().minXY().x() - bbox().width() );
        if( deltaPt.x() <= (parentNode()->bbox().minXY().x() - bbox().width() + 5))
	    deltaPt.x(parentNode()->bbox().minXY().x() - bbox().width());
	else if(deltaPt.x() >= parentNode()->bbox().maxXY().x() - 5)
	    deltaPt.x(parentNode()->bbox().maxXY().x());

    }
  }
  if ( delta.y() )
  {
//    if( deltaPt.x() <= (parentNode().bbox().minXY().x() - bbox().width() + 5) ||
    if( deltaPt.x() <= (parentNode()->bbox().minXY().x()) ||
	deltaPt.x() >=  parentNode()->bbox().maxXY().x() - 5)
    {
	if(deltaPt.x() <= (parentNode()->bbox().minXY().x()))
	  deltaPt.x(parentNode()->bbox().minXY().x() - bbox().width());
	if(deltaPt.x() >=  parentNode()->bbox().maxXY().x() - 5)
	  deltaPt.x(parentNode()->bbox().maxXY().x());

	deltaPt.y(deltaPt.y() + delta.y());
  	if( deltaPt.y() > parentNode()->bbox().maxXY().y() )
	    deltaPt.y(parentNode()->bbox().maxXY().y() );
  	else if( deltaPt.y() < parentNode()->bbox().minXY().y() - bbox().height())
	    deltaPt.y(parentNode()->bbox().minXY().y() - bbox().height() );
        if( deltaPt.y() <= (parentNode()->bbox().minXY().y() - bbox().height() + 5))
	    deltaPt.y(parentNode()->bbox().minXY().y() - bbox().height());
	else if(deltaPt.y() >= parentNode()->bbox().maxXY().y() - 5 )
	    deltaPt.y(parentNode()->bbox().maxXY().y());
    }
  }
  basePoint finalDelta(deltaPt - bbox().minXY());
  bbox() += finalDelta;

  // handle directional ports (like arrows)
  // if a rotation is required, then adjust our bbox
  char newOrientation = orientation();

  if(originalOrientation != newOrientation )
  {
	changeOrientation(originalOrientation, newOrientation );
  }
  return finalDelta;
}
#endif



/*
---------------------------------------------------
METHOD
        bfPort::btnEventHandler


DESCRIPTION

 this is the port's button event handler
 we are different from the default on in the handling of Button1 drag
 which is not available in the default.





UPDATES

---------------------------------------------------
*/
Boolean
bfPort::btnEventHandler( baseCanvas& canv,  XEvent& event)
{
Boolean ret = TRUE;
    if( event.type == ButtonPress )
    {
        switch ( WHICH_BUTTON(event) )
        {
        case Button1:
	    // Note that it is the arc that will get the ButtonRelease event
	    canv.dragDownHandler( getConnector(), MOUSE_POINT(event));
	    break;

        case Button2:

            canv.dragDownHandler( this, MOUSE_POINT(event));
            break;

        case Button3:
	    ret = FALSE;
            break;
        }
    }
    else if( event.type == ButtonRelease )
    {
        switch ( WHICH_BUTTON(event) )
        {
        case Button1:
	    ret = FALSE;
	    break;
        case Button2:
            canv.dragUpHandler( MOUSE_POINT(event));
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
        bfPort::bezierPts


DESCRIPTION

---------------------------------------------------------------------
 bezierPts
 return 2 basePoint values coded into a baseGraphicBounds as:
 minXY is the center of the port (end point of the bezier)
 maxXY is the control point which is calculated as follows:
 First calculate a line from the center of the parent node
 extending outward through the port center.  This will be the
 line along which the control point will be located.
 Next calculate the distance out the point will be.  This is
 based on the position of the other end of the bezier.
 We start with a fixed distance (CONTROL_POINT_EXTENSION) and then
 add to this value the amount that the other point is behind our
 port.  This causes the "U" to be exagerated so the line will draw
 out and away from the port instead of collapsing into the parent node.
---------------------------------------------------------------------





UPDATES

---------------------------------------------------
*/

baseGraphicBounds*
bfPort::bezierPts( basePoint pt )
{

int deltax = 0, deltay = 0;
int x = 0,y = 0;
int delta = 0;

// get our center
//basePoint centerPt(bbox().center());

// pull it out to the end
basePoint centerPt = connectPt();

// get the center of the bbox() of our parent node
basePoint parentCenter = basePoint();

if(parentNode() != NULL )
{
  if(_controlPointAngled)
  {
    parentCenter = parentNode()->bbox().center();
  }
  else
  {
    switch ( orientation() )
    {
    case 'T':
    case 'B':
      parentCenter = basePoint(bbox().center().x(), parentNode()->bbox().center().y());
      break;
    case 'L':
    case 'R':
      parentCenter = basePoint(parentNode()->bbox().center().x(), bbox().center().y());
      break;
    }
  }
}

   // now calculate an angle
   double angle = atan((double)(deltay = parentCenter.y() - centerPt.y()) /
		(double)(deltax = centerPt.x() - parentCenter.x() )) / RADIANS;

  // handle the undefined points
  if((deltax > 0 ) && (deltay >= 0)) angle = 90.0 - angle;
  else if(( deltax < 0) && (deltay == 0)) angle = 270.0;
  else if((deltax > 0 ) && (deltay < 0)) angle = -(angle - 90.0);
  else if((deltax < 0 ) && (deltay > 0)) angle = -(angle - 270.0);
  else if((deltax < 0 ) && (deltay < 0)) angle = -(angle - 270.0);
  else if((deltax == 0) && (deltay < 0)) angle = 180.0;
  else if((deltax == 0) && (deltay > 0)) angle = 0;

  if( angle > 180.0 ) angle -= 360.0;

  delta = centerPt.x() - pt.x();

  x =  (int)(double)((_controlPointExtension +
	(angle > 0 ? (delta > 0 ? delta : 0) : (delta < 0 ? -delta : 0))) *
	sin ( angle * RADIANS ) + .5);

  delta = pt.y() - centerPt.y();

  y =  (int)(double)(-(_controlPointExtension +
	(((angle < 90.0) && (angle > -90.)) ? ( delta > 0 ? delta : 0) : ( delta < 0 ? -delta : 0))) *
		sin(( M_PI / 2 ) + ( angle  * RADIANS)) + .5);


  baseGraphicBounds *bounds = new baseGraphicBounds[5];
  basePoint _0x(4,0);
  basePoint _1x(2,0);
  basePoint _0y(0,4);
  basePoint _1y(0,2);
  switch(orientation())
  {
  case 'T':
      bounds[0] = baseGraphicBounds(centerPt - _0x, centerPt + basePoint( x, y ) - _0x);
      bounds[1] = baseGraphicBounds(centerPt - _1x, centerPt + basePoint( x, y ) - _1x);
      bounds[2] = baseGraphicBounds(centerPt, centerPt + basePoint( x, y ));
      bounds[3] = baseGraphicBounds(centerPt + _1x, centerPt + basePoint( x, y ) + _1x);
      bounds[4] = baseGraphicBounds(centerPt + _0x, centerPt + basePoint( x, y ) + _0x);
      break;
  case 'L':
      bounds[0] = baseGraphicBounds(centerPt + _0y, centerPt + basePoint( x, y ) + _0y);
      bounds[1] = baseGraphicBounds(centerPt + _1y, centerPt + basePoint( x, y ) + _1y);
      bounds[2] = baseGraphicBounds(centerPt, centerPt + basePoint( x, y ));
      bounds[3] = baseGraphicBounds(centerPt - _1y, centerPt + basePoint( x, y ) - _1y);
      bounds[4] = baseGraphicBounds(centerPt - _0y, centerPt + basePoint( x, y ) - _0y);
      break;
  case 'R':
      bounds[0] = baseGraphicBounds(centerPt - _0y, centerPt + basePoint( x, y ) - _0y);
      bounds[1] = baseGraphicBounds(centerPt - _1y, centerPt + basePoint( x, y ) - _1y);
      bounds[2] = baseGraphicBounds(centerPt, centerPt + basePoint( x, y ));
      bounds[3] = baseGraphicBounds(centerPt + _1y, centerPt + basePoint( x, y ) + _1y);
      bounds[4] = baseGraphicBounds(centerPt + _0y, centerPt + basePoint( x, y ) + _0y);
      break;
  case 'B':
      bounds[0] = baseGraphicBounds(centerPt + _0x, centerPt + basePoint( x, y ) + _0x);
      bounds[1] = baseGraphicBounds(centerPt + _1x, centerPt + basePoint( x, y ) + _1x);
      bounds[2] = baseGraphicBounds(centerPt, centerPt + basePoint( x, y ));
      bounds[3] = baseGraphicBounds(centerPt - _1x, centerPt + basePoint( x, y ) - _1x);
      bounds[4] = baseGraphicBounds(centerPt - _0x, centerPt + basePoint( x, y ) - _0x);
      break;
  }


  //return ( baseGraphicBounds(centerPt, centerPt + basePoint( x, y )));
  return bounds;
}


baseGraphicBounds*
bfPort::directPts()
{

// get our center
basePoint centerPt(bbox().center());

  baseGraphicBounds *bounds = new baseGraphicBounds[5];
  basePoint _0x(4,0);
  basePoint _1x(2,0);
  basePoint _0y(0,4);
  basePoint _1y(0,2);
  switch(orientation())
  {
  case 'T':
      bounds[0] = baseGraphicBounds(centerPt - _0x, centerPt);
      bounds[1] = baseGraphicBounds(centerPt - _1x, centerPt);
      bounds[2] = baseGraphicBounds(centerPt, centerPt);
      bounds[3] = baseGraphicBounds(centerPt + _1x, centerPt);
      bounds[4] = baseGraphicBounds(centerPt + _0x, centerPt);
      break;
  case 'L':
      bounds[0] = baseGraphicBounds(centerPt + _0y, centerPt);
      bounds[1] = baseGraphicBounds(centerPt + _1y, centerPt);
      bounds[2] = baseGraphicBounds(centerPt, centerPt);
      bounds[3] = baseGraphicBounds(centerPt - _1y, centerPt);
      bounds[4] = baseGraphicBounds(centerPt - _0y, centerPt);
      break;
  case 'R':
      bounds[0] = baseGraphicBounds(centerPt - _0y, centerPt);
      bounds[1] = baseGraphicBounds(centerPt - _1y, centerPt);
      bounds[2] = baseGraphicBounds(centerPt, centerPt);
      bounds[3] = baseGraphicBounds(centerPt + _1y, centerPt);
      bounds[4] = baseGraphicBounds(centerPt + _0y, centerPt);
      break;
  case 'B':
      bounds[0] = baseGraphicBounds(centerPt + _0x, centerPt);
      bounds[1] = baseGraphicBounds(centerPt + _1x, centerPt);
      bounds[2] = baseGraphicBounds(centerPt, centerPt);
      bounds[3] = baseGraphicBounds(centerPt - _1x, centerPt);
      bounds[4] = baseGraphicBounds(centerPt - _0x, centerPt);
      break;
  }


  //return ( baseGraphicBounds(centerPt, centerPt + basePoint( x, y )));
  return bounds;
}



/*
---------------------------------------------------
METHOD
        bfPort::getConnector


DESCRIPTION






UPDATES

---------------------------------------------------
*/
bfConnector* bfPort::getConnector()
{
  bfConnector *arc = NULL;

  if (_connectors.isEmpty()) {
    arc = new bfConnector( _canvas, this, bbox().center() );
    group()->addMember( arc );  // arc will do this
    _connectors.append(arc);
  }
  else {
    arc = _connectors.get();
    arc->disconnect(*this);
    group()->delMember( arc );
  }

  return arc;
}


/*
---------------------------------------------------
METHOD
        bfPort::dropConnections


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void bfPort::dropConnections()
{
   // make a temp list to iterate while we blast the main list
   LinkedList<bfConnector>  tmpList(_connectors);

   LinkedListIterator<bfConnector> iter(tmpList);
   bfConnector *con = NULL;
   while((con = iter()) != NULL)
   {
	// this calls ~bfConnector which calls back to removeConnector
 	// to remove it from the list we started with.
    con->disconnect();
	delete con;
   }
}


/*
---------------------------------------------------
METHOD
        bfPort::addConnector


DESCRIPTION


     	Add an existing arc to our list



UPDATES

---------------------------------------------------
*/
void bfPort::addConnector(bfConnector *arc, Boolean updateServer)
{ Boolean okToAdd = True;

  // Make sure we are connecting an input to an output.
  if (arc->port()._type == _type)
  {
	//<> get a message out: infoMsg("Error, Illegal Port type");
    okToAdd = False;
  }

  // Make sure the limit on connections has not been exceeded.
  // Note that maxConnectors is negative if there is no limit.
  if (maxConnectors >= 0  &&  (int)(_connectors.entries()) == maxConnectors)
  {
    //<> get a message out: infoMsg("Error, connection limit exceeded");
    okToAdd = False;
  }

  // Make sure this doesn't produce a cycle.
  //if (okToAdd  /* &&  connectionCreatesCycle(arc->port()) */)
  //{
  //<> get a message out infoMsg("Error, loop detected");
  //okToAdd = False;
  //}
  // ok now ask if its ok (only if this is new)
  if (okToAdd && updateServer && !connectionIsValid(arc->port()))
  {
	okToAdd = False;
  }

  // Add the arc
  if (okToAdd) {
    _connectors.append(arc);
    arc->connect(*this, updateServer);
    group()->addMember( arc );
    group()->paint();		// damage repair
  }
  else
  {
    arc->disconnect();
    delete arc;
  }
}



/*
---------------------------------------------------
METHOD
        bfPort::removeConnector


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void bfPort::removeConnector(bfConnector *arc)
{
  if (!_connectors.isEmpty())
    _connectors.remove(arc);

    group()->delMember( arc );
}



/*
---------------------------------------------------
METHOD
        bfPort::connect


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void bfPort::connect(const bfPort &port,Boolean update)
{
	if(update && (_type == Output))
            if (! evConnectFlownodes(
			parentNode()->index(), portNumber(), port.parentNode()->index()
		) ) // in graph_enVision.cxx
	    AlertStatus("Connection invalid");
}



/*
---------------------------------------------------
METHOD
        bfPort::disconnect


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void bfPort::disconnect(const bfPort &)
{
	if(_type == Output)
	  evDisconnectFlownode ( parentNode()->index(), portNumber());  // 1-28-95 VG
}



void bfPort::makeConnection(bfPort &port)
{
  bfConnector *newConnector = getConnector();
  if (newConnector)
    port.addConnector(newConnector,False);   // hack for now, needs to be True if we are drawing
}


/*
---------------------------------------------------
METHOD
        bfPort::connectPt


DESCRIPTION

 	Return the point on the outside center of the bbox
	farthest from the parent node.




UPDATES

---------------------------------------------------
*/
basePoint bfPort::connectPt()
{
	switch ( orientation() )
	{
	case 'T':
		return (basePoint(bbox().center().x(),
					(_type == Output?
	    						bbox().minXY().y() :
								bbox().maxXY().y() )));
	case 'L':
    return (basePoint((_type == Output?
						bbox().minXY().x() :
						bbox().maxXY().x()),bbox().center().y()));
	case 'R':
    return (basePoint((_type == Output?
						bbox().maxXY().x() :
						bbox().minXY().x()),bbox().center().y()));
	case 'B':
	    return ( basePoint(bbox().center().x(),
					(_type == Output?
						bbox().maxXY().y() :
						bbox().minXY().y())));

  case 'N':
    return (basePoint(bbox().center().x(),bbox().center().y()));
	}

 return (basePoint(bbox().center().x(),bbox().center().y()));     //Added for Insure++

}


//-------------------------- PRIVATE ------------------------------------



/*
---------------------------------------------------
METHOD
        bfPort::anglePosition


DESCRIPTION


----------------------------------------------------------------------
   calculate an angle from a given xy point on the bbox.  the angle is
   0 for north and rotates through 360.  The x,y location is found at
   the intersection of the bbox and a line from the center of the bbox
   eminating out at the angle.
----------------------------------------------------------------------




UPDATES

---------------------------------------------------
*/

double
bfPort::anglePosition(const basePoint& pt )
{
  if (parentNode() == NULL)
    return 0.0;

  double dx = 0.0, dy = 0.0, da = 0.0, db = 0.0;
  // get the center of the bbox() of our parent node
  basePoint parentCenter = parentNode()->bbox().center();


  // split it into the quadrants
  if( pt.x() < parentCenter.x() )
  {
    if( pt.y() < parentCenter.y() )  // top left quadrant
    {
		dy = parentCenter.y() - pt.y();
		dx = parentCenter.x() - pt.x();
		da = atan ( dy / dx ) / RADIANS;
		db =  270 + da;
    }
    else // bottom left quadrant
    {
		dy = pt.y() - parentCenter.y();
		dx = parentCenter.x() - pt.x();
		da = atan ( dy / dx ) / RADIANS;
		db = 270 - da;
    }
  }
  else
  {
    if( pt.y() < parentCenter.y() )  // top right quadrant
    {
		dy = parentCenter.y() - pt.y();
		dx = pt.x() - parentCenter.x();
		da = atan ( dy / dx ) / RADIANS;
		db = 90 - da;
    }
    else	// bottom right quadrant
    {
		dy = pt.y() - parentCenter.y() ;
		dx = pt.x() - parentCenter.x();
		da = atan ( dy / dx ) / RADIANS;
		db = 90 + da;
    }
  }


  return( db );

}


/*
---------------------------------------------------
METHOD
        bfPort::orientation


DESCRIPTION


     return a char id telling where we are currently positioned
	relative to our parent node.
	.. T, L, R, or B

     or the inverse..


     return N (NONE) when there is no parent node

UPDATES

---------------------------------------------------
*/

char
bfPort::orientation()
{
  if (parentNode() == NULL) return _shape->orientation();

  if( _type == Input)
  {
    if( bbox().minXY().x() < parentNode()->bbox().minXY().x() ) return 'R';
    if( bbox().minXY().y() < parentNode()->bbox().minXY().y() ) return 'B';
    if( bbox().maxXY().x() > parentNode()->bbox().maxXY().x() ) return 'L';
    if( bbox().maxXY().y() > parentNode()->bbox().maxXY().y() ) return 'T';
  }
  else
  {
    if( bbox().minXY().x() < parentNode()->bbox().minXY().x() ) return 'L';
    if( bbox().minXY().y() < parentNode()->bbox().minXY().y() ) return 'T';
    if( bbox().maxXY().x() > parentNode()->bbox().maxXY().x() ) return 'R';
    if( bbox().maxXY().y() > parentNode()->bbox().maxXY().y() ) return 'B';
  }
  return ('N');
}






/*
---------------------------------------------------
METHOD
        bfPort::addLabel


DESCRIPTION


    	add a label
	currently supports only 1 label


UPDATES

---------------------------------------------------
*/
void
bfPort::addLabel( const LabelData &labelData )
{
  if(labelData.labelString)
  {
#ifndef USE_TATOO
      if( _label ) delete _label;

      _label = new bfLabel(_canvas, this, labelData, POSITION_CENTER_RELATIVE );
      _label->isAttached(True);
#else

      _shape->clearText();
      _shape->placeText(labelData.labelString,labelData.x, labelData.y,
      	labelData.fontP, labelData.foregroundPixel,_bbox.width() -8, POSITION_CENTER_RELATIVE);
#endif
  }
}

#if 0
/*
---------------------------------------------------
METHOD
        bfPort::changeOrientation


DESCRIPTION



UPDATES

---------------------------------------------------
*/
void
bfPort::changeOrientation( char originalOrientation, char newOrientation)
{
	int rotate = NO_ROTATION;
	basePoint center = bbox().center();
	int w = bbox().width();
	int h = bbox().height();
	// now adjust orientation of the port if it is directional

	switch ( newOrientation )
	{
	case 'T':
	    if((originalOrientation == 'L') ||
		(originalOrientation == 'R'))
	    {
		rotate = (originalOrientation == 'L' ?
					POS_90_ROTATION : NEG_90_ROTATION );

		if(_endRotate)
		{
		    bbox().minXY(basePoint(center.x() - h/2, bbox().minXY().y()));
		    bbox().maxXY(basePoint(center.x() + h/2, bbox().minXY().y() + w));
		}
		else
		{
	  	    // rotate about the center
	  	    bbox().minXY(basePoint(center.x() - h/2, center.y() - w/2));
	  	    bbox().maxXY(basePoint(center.x() + h/2, center.y() + w/2));
		}
		// make the canvas happy with our bbox change
		drag(END_DRAG);
		drag(BEGIN_DRAG);
		saveUnder();
	    }

		// dont support endRotation here, just center
		else  rotate = POS_180_ROTATION;

		_shape->changeOrientation('T', rotate);
		if(_label) _label->changeOrientation('T',rotate);
	    break;
	case 'L':
	    if((originalOrientation == 'T') ||
		(originalOrientation == 'B'))
	    {
		rotate = (originalOrientation == 'T' ?
			NEG_90_ROTATION : POS_90_ROTATION);

		// swap the bbox around
		if(_endRotate)
		{
		  // rotate such that the directional end remains fixed
		    bbox().minXY(basePoint(bbox().minXY().x(), center.y() - w/2));
		    bbox().maxXY(basePoint(bbox().minXY().x() + h, center.y() + w/2));
		}
		else  // default to center rotate
		{
		  // rotate about the center
		  bbox().minXY(basePoint(center.x() - h/2, center.y() - w/2));
		  bbox().maxXY(basePoint(center.x() + h/2, center.y() + w/2));
		}
		drag(END_DRAG);
		drag(BEGIN_DRAG);
		saveUnder();
	    }
	    else
	        rotate = POS_180_ROTATION;

		_shape->changeOrientation('L', rotate);
		if(_label) _label->changeOrientation('L',rotate);

	    break;
	case 'R':
	    if((originalOrientation == 'T') ||
		(originalOrientation == 'B'))
	    {
		rotate = (originalOrientation == 'T' ?
			POS_90_ROTATION : NEG_90_ROTATION);
		if(_endRotate)
		{

		    bbox().minXY(basePoint(bbox().maxXY().x() - h, center.y() - w/2));
		    bbox().maxXY(basePoint(bbox().maxXY().x(), center.y() + w/2));
		}
		else  // default to center rotate
		{
		  // rotate about the center
		  bbox().minXY(basePoint(center.x() - h/2, center.y() - w/2));
		  bbox().maxXY(basePoint(center.x() + h/2, center.y() + w/2));
		}
		drag(END_DRAG);
		drag(BEGIN_DRAG);
		saveUnder();
	    }
	    else
	        rotate = POS_180_ROTATION;

		_shape->changeOrientation('R', rotate);
		if(_label) _label->changeOrientation('R',rotate);

	    break;
	case 'B':
	    if((originalOrientation == 'L') ||
		(originalOrientation == 'R'))
	    {
		rotate = (originalOrientation == 'L' ?
			NEG_90_ROTATION : POS_90_ROTATION);
		if(_endRotate)
		{

		    bbox().minXY(basePoint(center.x() - h/2, bbox().maxXY().y() - w));
		    bbox().maxXY(basePoint(center.x() + h/2, bbox().maxXY().y()));
		}
		else  // default to center rotate
		{
		  // rotate about the center
		  bbox().minXY(basePoint(center.x() - h/2, center.y() - w/2));
		  bbox().maxXY(basePoint(center.x() + h/2, center.y() + w/2));
		}
		drag(END_DRAG);
		drag(BEGIN_DRAG);
		saveUnder();
	    }
	    else
	        rotate = POS_180_ROTATION;

		_shape->changeOrientation('B', rotate);
		if(_label) _label->changeOrientation('B',rotate);
	    break;
	}
}
#endif


void
bfPort::multiTrace(int range1, int range2 )
{
    SharedMemory::lock shmLock;
        extern ev_SiteNumber siteNumber;
	int exitCount = 0;
	int lastExitNum = 0;
	Boolean paintTrace = FALSE;
	int lastsite = EV_CURTP->GetSelectedSites().GetMaxSite(); // get largest selected site number
	EVO_FlowNode *fn = (parentNode() ? parentNode()->flownode(): NULL );
	bfConnector *conn = connector(0);
	if(conn != NULL)
	{
	  conn->clearPushSites();  // clear the traverse site capture array
	  if( text_toggles[ITXT_TRACER] ) // THE trace option 131274
	    {
	      for(int sitei = 1; sitei <= lastsite; sitei++)
		{
		  if( fn->GetPortSelect(sitei) == portNumber())
		    {
		      conn->pushSite ( sitei ); // capture the traversed site.
		      paintTrace = TRUE;        // we'll paint some | all traces
		      exitCount++;              // count the traversed site
		    }
		  lastExitNum++; // count the sites -- should this be active sites?
		}
	      conn->setSiteCounts( exitCount, lastExitNum ); // put the traverse number on the arc
	      updateArcText( &text_toggles[0] ); // refreshArcText(); // and push it out
	    }
	    else if(text_toggles[ITXT_MTRACE] == False)
	    {
                // MEM 2013-03-04 143507 Moved things around a bit so that we could get an appropriate count
                // and site information even though this is just showing the current displayable site
                if(fn->GetPortSelect(siteNumber) == portNumber())
                  {
                  lastExitNum = siteNumber;
                  exitCount = 1;
                  paintTrace = TRUE;
                  conn->pushSite ( lastExitNum ); // capture the traversed site.
                }
                conn->setSiteCounts( exitCount, lastExitNum ); // put the traverse number on the arc
                updateArcText( &text_toggles[0] ); // refreshArcText(); // and push it out

	    }
	    else
	    {
		for(int sitei = 1; sitei <= lastsite; sitei++)
		{
                    if(fn->GetPortSelect(sitei) == portNumber())
		    {
			    paintTrace = TRUE;
			    exitCount++;
			    lastExitNum = sitei;

			    // MEM 2013-03-04 143507 Here we want the sites added just like we did for the all sites
			    conn->pushSite ( sitei ); // capture the traversed site.

		    }
        // MEM 2013-03-04 143507 Make sure to update the label info even if we didn't pass through this
        // port
       conn->setSiteCounts( exitCount, lastExitNum ); // put the traverse number on the arc
       updateArcText( &text_toggles[0] ); // refreshArcText(); // and push it out

		}
	    }

       	    if ( paintTrace )
       	    {
	  	    int colorx = FT_TV_COLOR_0 + ( lastExitNum%10 );
		    LineStyle lineStyle = LineNormal;

 		    if(text_toggles[ITXT_MTRACE])
		    {
			//  Sets a links color for Multisite trace, added dynamic range dashing
			if ( exitCount > 1 && exitCount <= range1 )
				lineStyle = LineDouble;  // few hits
  	   		else if ( exitCount > range1 && exitCount <= range2 )
				lineStyle = LineTriple; // some hits
   	     		else if ( exitCount > range2 )
				lineStyle = LineQuad;
    		    }
		    else if (text_toggles[ITXT_TRACER]) // THE trace option 131274
		      {        // reuse the 1st two colors of the legacy traversal
			if (exitCount == lastExitNum) colorx = FT_TV_COLOR_0 + 0;
			else colorx = FT_TV_COLOR_0 + 1;
 		      }

		    conn->color(gcm->get_color(colorx), lineStyle);
		    color(gcm->get_color(colorx));
		    int ptxt = get_contrasting_fg (colorx ); //get complementary data for port text 130662
		    if (_label) _label->color(ptxt);

            }
	    else
	    {
		conn->resetColor();
	        resetColor();
	     }
	}
}


// if we have a connector, then give it some new text to display
void
bfPort::updateArcText( int *toggles )
{
    //char abuffer[128];
    //abuffer[0] = 0;

    SharedMemory::lock shmLock;
    for( int i =0; i < connectors(); i++ )
    {
	bfConnector *c = connector(i);
	if( c )
	{
		c->updateText(toggles);
	}
    }
}

// if we have a connector, then give it some new text to display
void
bfPort::refreshArcText()
{
    //char abuffer[128];
    //abuffer[0] = 0;

    SharedMemory::lock shmLock;
    for( int i =0; i < connectors(); i++ )
    {
	bfConnector *c = connector(i);
	if( c )
	{
		c->refreshText();
	}
    }
}

void
bfPort::savePosition()
{
   //int angle = (int)anglePosition(bbox().center());
   //cerr << "saving port position " << angle << endl;

   SharedMemory::lock shmLock;
   if( _type == Input )
   {
	parentNode()->flownode()->PutUIF(_currentAngle);
   }
   else
   {
	parentNode()->flownode()->PutPortUIF(portNumber(),_currentAngle);
   }
}

void
bfPort::enableText()
{
#ifndef USE_TATOO
	if(_label)
	{
	    _label->visible();
	}
#else
	_shape->enableText();
	_shape->replaceText();
#endif
}

void
bfPort::disableText()
{
#ifndef USE_TATOO
	if(_label)
	{
	    _label->invisible();
	}
#else
	_shape->clearText();
#endif
}


void
bfPort::setPosition(signed int angle)
{
	basePoint pos = getPointPosition(angle);
	_currentAngle = angle;

	basePoint delta = basePoint(pos - bbox().minXY());
	canvas().moveGraphic(this,delta);

	savePosition();
}



basePoint
bfPort::getPointPosition( int angle )
{
	basePoint pos;

	// get a position on the edge of our constraint shape
        pos = _constraints->newPosition(angle) + parentNode()->bbox().minXY();
        // compensate for the larget size of the constraint shape
        // and top left corner positioning
        pos -= basePoint(bbox().width(),bbox().height());

	return pos;
}




// scale our size by val
void
bfPort::scale(float val)
{
	// the canvas has already erased us, so just fix our size

  	bfShape *newShape = bfShape::makeShape(_canvas, shapeType(),
		_shape->color(),
		(int)(((float)_shape->width() * val) + .5),
		(int)(((float)_shape->height() * val) + .5),
		0, 2 );
	delete _shape;
	_shape = newShape;
	basePoint tlc(_bbox.minXY() * val);
	_bbox = baseGraphicBounds(tlc, tlc + basePoint(_shape->width(), _shape->height()));

	_constraints = parentNode()->constraints(*this);

	if(_label)
	{
	    if(_bbox.width() < 12) disableText();
	    else
	    {
		enableText();
		font_resource *fnx = gcm->get_font_resource( graphicsObj->zoomFontIndex(PORT_TEXT_FONT));
	        if(fnx)
		{
		    _label->setFont( fnx->GetFont());
		}
	    }
	}

}

