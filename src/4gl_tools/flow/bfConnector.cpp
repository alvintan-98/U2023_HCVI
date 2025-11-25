   
/*
---------------------------------------------------
FILE
        bfConnector.cxx

DESCRIPTION
       
      
     
    
   

UPDATES
  
-------------------------------------------------
*/

// line widths
#define DEFAULT_WIDTH 0
#define ALL_WIDTH 3
#define SOME_WIDTH 3

//#include "tool_globals.hxx"

#include "bfConnector.hxx"
#include "bfWindow.hxx"


extern bfWindow *graphicsObj;
extern int text_toggles[ITXT_LAST];  // 2-21-95 VG
extern int_resource *ArcPixels; // LTXun02509 4-15-99 VG
   
/*
---------------------------------------------------
METHOD
        bfConnector::~bfConnector


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
//------------------------- DESTRUCTOR ------------------
bfConnector::~bfConnector()
{

  //group()->erase();
  //_canvas.eraseGraphic(this);

  // Disable ourself so that when ~baseGraphic removes this from the _canvas
  // the _canvas won't try to do an erase - at that point there's no valid
  // reference for our virtual erase.
  // Note that this disable may be redundant depending on how/why this arc
  // is being deleted.
  //group()->disable();

  //if(sourcePort) sourcePort->removeFromGroup(group());
  //if(sinkPort) sinkPort->removeFromGroup(group());

  _labels.clearAndDestroy();
  
  // if (sourcePort  &&  sinkPort) {
  //   sourcePort->disconnect(*sinkPort);
  //   sinkPort->disconnect(*sourcePort);
  // }

  if (sourcePort)
    sourcePort->removeConnector(this);
    
  if (sinkPort)
    sinkPort->removeConnector(this);

  group()->removeFromCanvas();

  
  // The base class (baseGraphic) destructor does this...
  //_canvas.removeGraphic(this);


  XFreeGC(_canvas.theDisp, paintGC);
  XtReleaseGC(_canvas.parentDrawWin, eraseGC);

  // repair any damage from our delete
  repairDamage();
}


   
/*
---------------------------------------------------
METHOD
        bfConnector::bfConnector


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------


*/

bfConnector* bfConnector::menuContextObj = 0;

//------------------------- CONSTRUCTORS ----------------
bfConnector::bfConnector(
	baseCanvas& canv,
	bfPort *port,
	const basePoint &startPt     
	) : baseGraphic(canv), 
            sourcePort(NULL), sinkPort(NULL), _lineWidth(DEFAULT_WIDTH), _connectorStyle(LineNormal),
	    _siteCounts(0), _siteMax(0), _sites()
{ 
XtGCMask	values_mask;
XGCValues	values;

    // set are attributes so that we are not pickable, our bbox does not
    // contribute to our groups bbox, and we get painted on fragile damage calls
    _pickable = FALSE;
    _fragile = TRUE;
    _trackBbox = FALSE;

    // arrange the connection such that source -> sink is output -> input
    if(port->portIOType() == Output) sourcePort = port;
    else sinkPort = port;

    // we use shareable "read-only" GC's that we get from the Intrinsics
    // so consider them cheap...
    values.foreground = gcm->get_color(PORT_TEXT_COLOR);
    if ( ArcPixels ) // LTXun02509 legally blind person cant see arcs.
      {
	int width = ArcPixels->GetValue();
	values.line_width = ( width > -1 ? width : DEFAULT_WIDTH ); 
	_lineWidth = values.line_width; 
      }
    else values.line_width = DEFAULT_WIDTH;
    values_mask = GCForeground | GCLineWidth;  // GCLineWidth addd 4-15-99 VG
    // this one needs to be changeable so allocate it
    paintGC = XCreateGC( _canvas.theDisp, _canvas.theDrawable, values_mask, &values );
    // this one is always the same...
    values.foreground = graphicsObj->backgroundPixel();
    eraseGC = XtGetGC(_canvas.parentDrawWin, values_mask, &values);
    arcColor = gcm->get_color(PORT_TEXT_COLOR); // 1L; //ie black... port -> color();

    createGroup(SECONDARY);  // need to be a group for our labels

    _canvas.addGraphic(this, startPt);
}

//---------------------------------------------------------------------

int bfConnector::getLineWidth() 
{
  if ( _siteMax == 0 ) return _lineWidth;  // no sites, do user requested width
  if ( _siteCounts == 0 )return _lineWidth;  // no sites traversed, do user requested width
  if ( _siteCounts < _siteMax )return _lineWidth + SOME_WIDTH; // some sites traversed
  if ( _siteCounts == _siteMax )return _lineWidth + ALL_WIDTH; // all sites traversed
  return _lineWidth; // fallback
}

void  bfConnector::pushSite ( int sitenum )   // traversed
{
  _sites.push_back (sitenum);
}
int  bfConnector::numSites() 
{
  return _sites.size();
}

int bfConnector::getPushSite( int num )
{
  return _sites[num];
}

void bfConnector::clearPushSites()
{
  _sites.clear();
  _siteMax = 0;
  _siteCounts  = 0;
}

/*
---------------------------------------------------
METHOD
        bfConnector::drag


DESCRIPTION
       
      
     
    
   

UPDATES
  

---------------------------------------------------
*/
Boolean
bfConnector::drag(int mode)
{

  switch (mode)
  {
  case DRAG_OK:
	break;
  case BEGIN_DRAG:
	_dragging = TRUE;
	break;
  case END_DRAG:
	_dragging = FALSE;
	break;
  }
  return TRUE;
}

   
/*
---------------------------------------------------
METHOD
        bfConnector::refresh


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void
bfConnector::refresh()
{

    if(canvas().paintEnabled())
    {
        XSetLineAttributes(_canvas.theDisp, paintGC, getLineWidth(), LineSolid, CapButt, JoinMiter);
	switch(_connectorStyle)
	{
	case LineNormal:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineDouble:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineTriple:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineQuad:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[0],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[4],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case 5:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[0],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,conn[4],BEZIER_PTS +1, CoordModeOrigin);
		break;
	}
        XSetLineAttributes(_canvas.theDisp, paintGC, 0, LineSolid, CapButt, JoinMiter);
        LinkedListIterator<bfLabel> iter(_labels);
        bfLabel *l;
	while( l = iter()) 
	{
		canvas().refreshGraphic(l);
	}
    }
}


void
bfConnector::scaleFragile(float)
{
        SharedMemory::lock shmLock;
	updateText(&text_toggles[0]);

}

   
/*
---------------------------------------------------
METHOD
        bfConnector::paint


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void
bfConnector::paint()
{
baseGraphicBounds *source = NULL;
baseGraphicBounds *sink = NULL;
LinkedListIterator<bfLabel> iterator(_labels);
bfLabel *l=NULL;




	switch( graphicsObj->getConnectionType())
	{
	case AUTO_DIRECT:
	if( sourcePort ) 
		source = sourcePort -> directPts(); 
	else if(sinkPort)
		source = mousePts( sinkPort -> connectPt());

	if( sinkPort )
		sink = sinkPort -> directPts();
	else if(sourcePort)
		sink = mousePts( sourcePort -> connectPt());
	  switch( _connectorStyle )
	  {
	  case LineNormal:
		draw_direct_arc(
		conn[2],
		source[2].center(),
		sink[2].center());
		break;
	  case LineDouble:
	    draw_direct_arc(
		conn[1],
		source[1].center(),
		sink[1].center());
	    draw_direct_arc(
		conn[3],
		source[3].center(),
		sink[3].center());
		break;
	  case LineTriple:
	    draw_direct_arc(
		conn[2],
		source[2].center(),
		sink[2].center());
	    draw_direct_arc(
		conn[1],
		source[1].center(),
		sink[1].center());
	    draw_direct_arc(
		conn[3],
		source[3].center(),
		sink[3].center());
		break;
	  case LineQuad:
	    draw_direct_arc(
		conn[0],
		source[0].center(),
		sink[0].center());
	    draw_direct_arc(
		conn[1],
		source[1].center(),
		sink[1].center());
	    draw_direct_arc(
		conn[3],
		source[3].center(),
		sink[3].center());
	    draw_direct_arc(
		conn[4],
		source[4].center(),
		sink[4].center());
		break;
	  case 5:
	    draw_direct_arc(
		conn[2],
		source[2].center(),
		sink[2].center());
	    draw_direct_arc(
		conn[0],
		source[0].center(),
		sink[0].center());
	    draw_direct_arc(
		conn[1],
		source[1].center(),
		sink[1].center());
	    draw_direct_arc(
		conn[3],
		source[3].center(),
		sink[3].center());
	    draw_direct_arc(
		conn[4],
		source[4].center(),
		sink[4].center());
		break;
	  }
	  break;
        case AUTO_VERT:
        case AUTO_HORI:
        case AUTO_HORIZ_VERTI:   
	case AUTO_SPLINE:  
	if( sourcePort ) 
		source = sourcePort -> bezierPts( 
			sinkPort ? sinkPort -> connectPt() : _bbox.minXY());
	else if(sinkPort)
		source = mousePts( sinkPort -> connectPt());

	if( sinkPort )
		sink = sinkPort -> bezierPts(
			sourcePort ? sourcePort -> connectPt() : _bbox.minXY());
	else if(sourcePort)
		sink = mousePts( sourcePort -> connectPt());

	switch( _connectorStyle )
	{
	case LineNormal:
	    draw_bezier_arc(
		conn[2],
		source[2].minXY(),
		source[2].maxXY(),
		sink[2].maxXY(),
		sink[2].minXY());
		break;
	case LineDouble:
	    draw_bezier_arc(
		conn[1],
		source[1].minXY(),
		source[1].maxXY(),
		sink[1].maxXY(),
		sink[1].minXY());
	    draw_bezier_arc(
		conn[3],
		source[3].minXY(),
		source[3].maxXY(),
		sink[3].maxXY(),
		sink[3].minXY());
		break;
	case LineTriple:
	    draw_bezier_arc(
		conn[2],
		source[2].minXY(),
		source[2].maxXY(),
		sink[2].maxXY(),
		sink[2].minXY());
	    draw_bezier_arc(
		conn[1],
		source[1].minXY(),
		source[1].maxXY(),
		sink[1].maxXY(),
		sink[1].minXY());
	    draw_bezier_arc(
		conn[3],
		source[3].minXY(),
		source[3].maxXY(),
		sink[3].maxXY(),
		sink[3].minXY());
		break;
	case LineQuad:
	    draw_bezier_arc(
		conn[0],
		source[0].minXY(),
		source[0].maxXY(),
		sink[0].maxXY(),
		sink[0].minXY());
	    draw_bezier_arc(
		conn[1],
		source[1].minXY(),
		source[1].maxXY(),
		sink[1].maxXY(),
		sink[1].minXY());
	    draw_bezier_arc(
		conn[3],
		source[3].minXY(),
		source[3].maxXY(),
		sink[3].maxXY(),
		sink[3].minXY());
	    draw_bezier_arc(
		conn[4],
		source[4].minXY(),
		source[4].maxXY(),
		sink[4].maxXY(),
		sink[4].minXY());
		break;
	case 5:

	    draw_bezier_arc(
		conn[2],
		source[2].minXY(),
		source[2].maxXY(),
		sink[2].maxXY(),
		sink[2].minXY());
	    draw_bezier_arc(
		conn[0],
		source[0].minXY(),
		source[0].maxXY(),
		sink[0].maxXY(),
		sink[0].minXY());
	    draw_bezier_arc(
		conn[1],
		source[1].minXY(),
		source[1].maxXY(),
		sink[1].maxXY(),
		sink[1].minXY());
	    draw_bezier_arc(
		conn[3],
		source[3].minXY(),
		source[3].maxXY(),
		sink[3].maxXY(),
		sink[3].minXY());
	    draw_bezier_arc(
		conn[4],
		source[4].minXY(),
		source[4].maxXY(),
		sink[4].maxXY(),
		sink[4].minXY());
		break;
	}

	}

    while( l = iterator() )
    {
	l->enable();	// why is this False when we get here??
	_canvas.paintGraphic(l);
    }
    if( source ) delete[] source;
    if( sink ) delete[] sink;
}

   
/*
---------------------------------------------------
METHOD
        bfConnector::erase


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void
bfConnector::erase()
{
LinkedListIterator<bfLabel> iterator(_labels);
bfLabel *l=NULL;

    while( l = iterator() )
    {
	_canvas.eraseGraphic(l);
    }
    if(canvas().paintEnabled())
    {
        XSetLineAttributes(_canvas.theDisp, eraseGC, getLineWidth(), LineSolid, CapButt, JoinMiter);
	switch(_connectorStyle)
	{
	case LineNormal:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineDouble:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineTriple:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case LineQuad:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[0],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[4],BEZIER_PTS +1, CoordModeOrigin);
		break;
	case 5:
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[0],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[1],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[2],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[3],BEZIER_PTS +1, CoordModeOrigin);
  		XDrawLines(_canvas.theDisp,_canvas.theDrawable,eraseGC,conn[4],BEZIER_PTS +1, CoordModeOrigin);
		break;
	}
        XSetLineAttributes(_canvas.theDisp, eraseGC, 0, LineSolid, CapButt, JoinMiter);
    }

}

   
/*
---------------------------------------------------
METHOD
        bfConnector::restoreUnder


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void
bfConnector::restoreUnder()
{
  //_canvas.eraseGraphic(this);
  group()->erase();
  //erase();
  repairDamage();
}

void
bfConnector::repairDamage()
{
  switch (_connectorStyle)
  {
  case LineNormal:
  case LineTriple:
        _canvas.repairCrossingDamage(this,conn[2],BEZIER_PTS);
	break;
  case LineDouble:
  case LineQuad: 
        _canvas.repairCrossingDamage(this,conn[1],BEZIER_PTS);
	break;
  }
}


//-------------------------------- PRIVATE -------------------------------------------

#define ABS(x) ((x) < 0 ? -(x) : (x))

   
/*
---------------------------------------------------
METHOD
        bfConnector::mousePts


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
baseGraphicBounds*
bfConnector::mousePts( basePoint pt )
{

    baseGraphicBounds *bound = new baseGraphicBounds[5];
    bound[2] =  baseGraphicBounds(_bbox.minXY(), _bbox.minXY() - 
    		basePoint( (_bbox.minXY().x() - pt.x())/2,
    			   (_bbox.minXY().y() - pt.y())/4));
    bound[0] = bound[2];
    bound[1] = bound[2];
    bound[3] = bound[2];
    bound[4] = bound[2];

//    return( baseGraphicBounds(_bbox.minXY(), _bbox.minXY() - 
//		basePoint( (_bbox.minXY().x() - pt.x())/2,
//			   (_bbox.minXY().y() - pt.y())/4)));
return bound;
}



void 
bfConnector::draw_direct_arc(XPoint con[], basePoint pt1, basePoint pt2)
{

	
  four_points_to_bezier(con, pt1,pt1,pt2,pt2);

  if(canvas().paintEnabled())
    {
      XSetLineAttributes(_canvas.theDisp, paintGC, getLineWidth(), LineSolid, CapButt, JoinMiter);
      XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,con,BEZIER_PTS +1, CoordModeOrigin);
      XSetLineAttributes(_canvas.theDisp, paintGC, 0, LineSolid, CapButt, JoinMiter);
    }
}


   
/*
---------------------------------------------------
METHOD
        bfConnector::draw_bezier_arc


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void 
bfConnector::draw_bezier_arc(XPoint con[], basePoint pt1, basePoint pt2, basePoint pt3, basePoint pt4)
{


  four_points_to_bezier(con, pt1,pt2,pt3,pt4);

  if(canvas().paintEnabled())
    {
      XSetLineAttributes(_canvas.theDisp, paintGC, getLineWidth(), LineSolid, CapButt, JoinMiter);
      XDrawLines(_canvas.theDisp,_canvas.theDrawable,paintGC,con,BEZIER_PTS +1, CoordModeOrigin);
      XSetLineAttributes(_canvas.theDisp, paintGC, 0, LineSolid, CapButt, JoinMiter);
    }
}

   
/*
---------------------------------------------------
METHOD
        bfConnector::four_points_to_bezier


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void
bfConnector::four_points_to_bezier(XPoint con[], basePoint pt1,basePoint pt2,basePoint pt3,basePoint pt4 )
{
  float X[4],Y[4];
  float step,step2,step3;
  float dx,ddx,dddx,dy,ddy,dddy;
  int i;
  float x,y;

  X[0] = (    - (float)pt1.x() + 3.*(float)pt2.x() - 3.*(float)pt3.x() + (float)pt4.x());
  X[1] = ( 3. * (float)pt1.x() - 6.*(float)pt2.x() + 3.*(float)pt3.x() );
  X[2] = ( -3.* (float)pt1.x() + 3.*(float)pt2.x() );
  X[3] = (      (float)pt1.x() );

  Y[0] = (    - (float)pt1.y() + 3.*(float)pt2.y() - 3.*(float)pt3.y() + (float)pt4.y());
  Y[1] = ( 3. * (float)pt1.y() - 6.*(float)pt2.y() + 3.*(float)pt3.y() );
  Y[2] = ( -3.* (float)pt1.y() + 3.*(float)pt2.y() );
  Y[3] = (      (float)pt1.y() );
  
  step=  1./(float)BEZIER_PTS;
  step2= step*step;	
  step3= step2 * step;
  dx=X[0]*step3+X[1]*step2+step*X[2];
  dy=Y[0]*step3+Y[1]*step2+step*Y[2];
  ddx=6*X[0]*step3+2*X[1]*step2;
  ddy=6*Y[0]*step3+2*Y[1]*step2;
  dddx = 6 * X[0] * step3;
  dddy = 6 * Y[0] * step3;
  x = X[3]; y = Y[3];
  for(i=0; i <= BEZIER_PTS; i++)
    {
      con[i].x = (short)x;
      con[i].y = (short)y;
      x += dx;
      dx += ddx;
      ddx += dddx;

      y += dy;
      dy += ddy;
      ddy += dddy;
    }
}    



   
/*
---------------------------------------------------
METHOD
        bfConnector::btnEventHandler


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
Boolean 
bfConnector::btnEventHandler( baseCanvas& canv, XEvent& event )
{
  if( event.type == ButtonPress )
  {
    switch ( WHICH_BUTTON(event) )
    {
	case 1:
	case 2:
		std::cerr << "ERROR we shouldn't be here" << std::endl;
		break;
	case 3:
		break;
    }
  }
  
  else if( event.type == ButtonRelease )
  {
    switch ( WHICH_BUTTON(event) )
    {
    case Button1:
    {
      canv.dragUpHandler( MOUSE_POINT(event));
      group()->restoreUnder();

      // find a PortType within 50 pixels
      //
      // 97656 AE 110807 -- use PORT_BORDER instead of hardcoding '50'.
      //
      baseGraphic *obj = canv.onNearestGraphicType( PortType, PORT_BORDER, MOUSE_POINT(event));

	enable();  // group()->restoreUnder() disables us
      if (obj) ((bfPort*)obj)->addConnector(this);
      else 
      {
          obj = canv.onNearestGraphicType( NodeType, 10, MOUSE_POINT(event));
	  if(obj) (((bfNode *)obj)->inputPort(0))->addConnector(this);
          else {
          	disconnect();
          	delete this;
          }
      }
    }
    break;
      
    default:
      std::cerr << "bfConnector ButtonRelease button2/3 - WE SHOULDN'T BE HERE!!"
	   << std::endl;
      break;
    }
  }
  return TRUE;
}


   
/*
---------------------------------------------------
METHOD
        bfConnector::port


DESCRIPTION
       
      
     
    
   

---------------------------------------------------
*/
bfPort& bfConnector::port()
{
  // The intent is for this function to be called when an arc has only one
  // port connected and the other end is not yet attached. 
  // This routine was added so that bfPort::addConnector could call it to find
  // out what type of port it is being connected to.
  if (sourcePort)
    return *sourcePort;
  else
    return *sinkPort;
}


void bfConnector::connect(bfPort &port, Boolean update)
{
  if (sourcePort && sinkPort) {
    std::cerr << "BUG BUG BUG: bfConnector::connect already connected!!" << std::endl;
    return;
  }

  if (sourcePort)
    sinkPort = &port;
  else
    sourcePort = &port;


  // Connect the ports
  sourcePort->connect(*sinkPort, update);
  sinkPort->connect(*sourcePort, update);

  // paint to the new port
  // if( sourcePort -> color() != arcColor )
  {
    arcColor = gcm->get_color(PORT_TEXT_COLOR); // 1L; //sourcePort -> color();
    XSetForeground( _canvas.theDisp, paintGC, arcColor );
  }
  //group()->paint(); _canvas.paintGraphic(this);
  // the canvas is probably turned off at this point, but we need
  // to build the bezier, so call paint directly

  disable();  // defeat the refresh call resulting from label destruct
  updateText(&text_toggles[0]);
  enable();
  paint();

}


/*
---------------------------------------------------
METHOD
        bfConnector::disconnect


DESCRIPTION
       
      
     
    
   

UPDATES
  
---------------------------------------------------
*/
void bfConnector::disconnect(bfPort &port)
{
  bfPort *keepPort, **trashPort;
  

  if (&port == sourcePort) {
    trashPort = &sourcePort;
    keepPort = sinkPort;
  }
  else if (&port == sinkPort) {
    trashPort = &sinkPort;
    keepPort = sourcePort;
  }
  else {
    std::cerr << "BUG BUG BUG: bfConnector::disconnect not connected to port!!" << std::endl;
    return;
  }

  restoreUnder();

  // The only time keepPort should be null is if the arc is being deleted.
  if (keepPort) {
    keepPort->disconnect(**trashPort);
    (*trashPort)->disconnect(*keepPort);
    
    // When the arc was connected the bbox was left containing the last
    // mouse point. Reset it to be the point we are disconnecting from.
    // Note - I added baseGraphicBounds::operator=(basePoint) which is used here.
    _bbox = (*trashPort)->bbox().center();
  }

  *trashPort = NULL;
}

void bfConnector::disconnect()
{
  if (sourcePort  &&  sinkPort) {
    sourcePort->disconnect(*sinkPort);
    sinkPort->disconnect(*sourcePort);
  }
}

void
bfConnector::mainMenu( XEvent *event )
{
extern evm_multimenu *menu_control;

	// since we need context when we get called back, we must save "this" in a class static
	// that our callback can retrieve.
	menuContextObj = this;

       menu_control->popup_menu ( FT_MENU_ARC , (XButtonPressedEvent*)event );
}

void
bfConnector::connectorMenuCallback ( Widget, XtPointer client_data, XtPointer )
{
extern void manage_actionexpr();

   std::intptr_t cdata = reinterpret_cast<std::intptr_t>(client_data);
   switch (cdata)
   {
      case 2:
          manage_actionexpr();
       break;
   }
}

void 
bfConnector::map_action_expression(Widget, XtPointer, XtPointer)
{
   bfConnector *arc = menuContextObj;
   if(arc != NULL )
   {
	bfPort *port = arc->outputPort();
        EVO_FlowNode *fn = port->parentNode()->flownode();
        if ( fn ) // look up action expr
        {
            SharedMemory::lock shmLock;
            const Expr *expr = fn->GetActionExpr(port->portNumber() );     // throw in the text...
            set_motif_text ( actionExpressionText, expr->GetString() );
            set_motif_text ( actionValueText, expr->GetValue(NATURAL_FORMAT) );
        }
	
   }
}

void 
bfConnector::change_action_expression(Widget, XtPointer, XtPointer )
{
   bfConnector *arc = menuContextObj;
   if(arc != NULL )
   {
	bfPort *port = arc->outputPort();
        EVO_FlowNode *fn = port->parentNode()->flownode();
        if ( fn ) // look up action expr
        {
            SharedMemory::lock shmLock;     // change the text...
            char *str1 = XmTextGetString ( actionExpressionText );  // 2-12-95 VG
            fn->SetAction (port->portNumber(), str1);
            if ( str1 ) free ( (char*)str1 );
	    port->parentNode()->updateText ( &text_toggles[0] );
        }
   }
}

//////////////////////////////////////////////////////////////////
//
//  Sets a links color
//
//////////////////////////////////////////////////////////////////
void
bfConnector::color( Pixel newColor, LineStyle style )
{
    restoreUnder();
    XSetForeground( _canvas.theDisp, paintGC, newColor );
    _connectorStyle = style;
    paint();
}


void
bfConnector::updateText( int *toggles )
{
    SharedMemory::lock shmLock;
    if( sourcePort  && sinkPort )   // need both for this
    {

        // waste all our current labels
        _labels.clearAndDestroy();

        // figure out where we are
	int labelCenterX, labelCenterY, sourceX, sinkX, sourceY, sinkY;
	sourceX = sourcePort->bbox().center().x();
	sinkX = sinkPort->bbox().center().x();
	if(sourceX < sinkX) labelCenterX = sourceX + (sinkX - sourceX)/2;
	else		    labelCenterX = sinkX + (sourceX - sinkX)/2;

	sourceY = sourcePort->bbox().center().y();
	sinkY = sinkPort->bbox().center().y();
	if(sourceY < sinkY) labelCenterY = sourceY + (sinkY - sourceY)/2;
	else		    labelCenterY = sinkY + (sourceY - sinkY)/2;


        //font_resource *fnx = NULL;
        //fnx = gcm->get_font_resource( ARC_TEXT_FONT );    // new access methods
	font_resource *fnx = gcm->get_font_resource( graphicsObj->zoomFontIndex(ARC_TEXT_FONT + 1));

	if(!fnx) 
	{
		std::cerr << "ARC TEXT: INVALID FONT" << std::endl;
		return;
	}
        int labelHeight = 0;
        int labelSpacing = 0;

        LabelData labelData = { 0, 0, -1, static_cast<Pixel>(gcm->get_color(ARC_BG)),
                                static_cast<Pixel>(gcm->get_color(ARC_FG)), fnx->GetFont(), NULL, 0,
                                True, 0 };
        labelData.labelString = new char[256];
        labelData.labelString[0] = 0;

        //SPR152088 11.03.2014 Lidia Remove Count and Cumulative ToggleButton
            if (toggles[ITXT_ATIME] ) // arcelapse)
            {
                Expr *eed = sourcePort->parentNode()->flownode()->GetIntervalTimeExpr(sourcePort->portNumber());
                if ( eed )
                {
		    const char *s = eed->GetValue(NATURAL_FORMAT);
                    sprintf ( labelData.labelString, "%s", EV_NS(s) );
		    labelData.x = labelCenterX;
		    labelData.y = labelCenterY;
		    labelData.userData = ITXT_ATIME;
		    bfLabel *l = new bfLabel(canvas(), this, labelData, POSITION_TOP_LEFT_CORNER_ABSOLUTE );
		    labelHeight = l->height();
		    _labels.append(l);
		    l->paint();
		    l->setMenuContextObj(this);
		    labelCenterY += labelHeight + labelSpacing;
                }
             }
             if (toggles[ITXT_ACTIONE] ) // arcexpr)
             {
                    const Expr *eee = sourcePort->parentNode()->flownode()->GetActionExpr(sourcePort->portNumber());
                    if ( eee )
                    {
			    const char *s = eee->GetString();
                            sprintf ( labelData.labelString, "%s", EV_NS(s) );
			    labelData.x = labelCenterX;
			    labelData.y = labelCenterY;
			    labelData.userData = ITXT_ACTIONE;
			    bfLabel *l = new bfLabel(canvas(), this, labelData, POSITION_TOP_LEFT_CORNER_ABSOLUTE );
			    labelHeight = l->height();
			    _labels.append(l);
			    l->paint();
		    	    l->setMenuContextObj(this);
			    labelCenterY += labelHeight + labelSpacing;
                    }
             }
             if (toggles[ITXT_ACTIONV] ) // arcvalue)
             {
                    const Expr *eef = sourcePort->parentNode()->flownode()->GetActionExpr(sourcePort->portNumber());
                    if ( eef )
                    {
			 const char *s = eef->GetValue(NATURAL_FORMAT);
                         sprintf ( labelData.labelString, "%s", EV_NS(s) );
			labelData.x = labelCenterX;
			labelData.y = labelCenterY;
			labelData.userData = ITXT_ACTIONV;
			bfLabel *l = new bfLabel(canvas(), this, labelData, POSITION_TOP_LEFT_CORNER_ABSOLUTE );
			labelHeight = l->height();
			_labels.append(l);
			l->paint();
		    	l->setMenuContextObj(this);
			labelCenterY += labelHeight + labelSpacing;
                    }
              }
              if (toggles[ITXT_SAT] )  // 131274
              {
		sprintf ( labelData.labelString, " %d ", _siteCounts );
		labelData.x = labelCenterX;
		labelData.y = labelCenterY;
		labelData.userData = ITXT_SAT;
		bfLabel *l = new bfLabel(canvas(), this, labelData, POSITION_TOP_LEFT_CORNER_ABSOLUTE );
		labelHeight = l->height();
		_labels.append(l);
		l->paint();
		l->setMenuContextObj(this);
		labelCenterY += labelHeight + labelSpacing;
	      }
	      delete [] labelData.labelString;//104427 10-18-2005 MEM
	}
}


void
bfConnector::refreshText()
{
LinkedListIterator<bfLabel> iterator(_labels);
bfLabel *l=NULL;
char buf[128];

    if( sourcePort  && sinkPort )   // need both for this
    {

	while( l = iterator() )
	{
	switch( l->userData())
	{
        //SPR152088 11.03.2014 Lidia Remove Count and Cumulative ToggleButton
        case ITXT_ATIME:
        {
            Expr *eed = sourcePort->parentNode()->flownode()->GetIntervalTimeExpr(sourcePort->portNumber());
            if ( eed )
            {
		const char *s = eed->GetValue(NATURAL_FORMAT);
		if(strcmp(l->value(),(s != NULL ? s : "(NULL)")))
		{
		    l->setString((s != NULL ? s : "(NULL)"));
		}
            }
        }
	break;
        case ITXT_ACTIONE:
        {
            const Expr *eee = sourcePort->parentNode()->flownode()->GetActionExpr(sourcePort->portNumber());
            if ( eee )
            {
	        const char *s = eee->GetString();
                if(strcmp(l->value(), (s != NULL ? s : "(NULL)")))
		{
		    l->setString((s != NULL ? s : "(NULL)"));
		}
            }
        }
	break;
        case ITXT_ACTIONV:
        {
            const Expr *eef = sourcePort->parentNode()->flownode()->GetActionExpr(sourcePort->portNumber());
            if ( eef )
            {
	 	const char *s = eef->GetValue(NATURAL_FORMAT);
                if(strcmp(l->value(), (s != NULL ? s : "(NULL)")))
		{
		    l->setString((s != NULL ? s : "(NULL)"));
		}
	    }
        }
	break;
	case ITXT_SAT: // 131274
	  {
	    sprintf(buf," %d ", _siteCounts );
	    if(strcmp(l->value(), buf ))
	      {
		l->setString(buf);
	      }
	  }
	  break;
	}
	}
    }
}

