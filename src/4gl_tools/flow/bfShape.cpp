/*
---------------------------------------------------

FILE
        bfShape.cxx

DESCRIPTION






UPDATES
   LTXtr14224, 24bit enabling... 1-13-97 VG

---------------------------------------------------
*/

#include <stdlib.h>

#include <X11/Xlib.h>

#include <X11/X.h>
#include "bfShape.hxx"
#include "bfLabel.hxx"

extern Gcm *gcm;

//--------------------- STATIC MAKE SHAPE FUNCTIONS ---------------------


/*
---------------------------------------------------
METHOD
        bfShape::makeShape


DESCRIPTION






UPDATES

---------------------------------------------------
*/
bfShape* bfShape::makeShape(baseCanvas &canv, ShapeType shapeType,
			        Pixel color,
				unsigned int wd,
				unsigned int ht,
			        Pixel borderColor,
				unsigned int bW )
{
  bfShape *shape = NULL;
  const char *orientation = "T";
  const char *size = "5";		// for arrow head size

  int w = (int)wd;
  int h = (int)ht;
  int bWidth = (int)bW;

  switch (shapeType) {

  case FilledBox:
    shape = new bfFilledBox(canv, color, w, h, (Boolean)False);
    break;

  case FilledBox3D:
    shape = new bfFilledBox(canv, color, w, h, (Boolean)True);
    break;

  case FilledRoundBox:
    shape = new bfFilledRoundBox(canv, color, w, h);
    break;

  case HollowBox:
    shape = new bfHollowBox(canv, color, w, h, bWidth);
    break;

  case HollowRoundBox:
    shape = new bfHollowRoundBox(canv, color, w, h, bWidth);
    break;

  case BorderedBox:
    shape = new bfBorderedBox(canv, color, w, h, borderColor, bWidth, (Boolean)False);
    break;

  case BorderedBox3D:
    shape = new bfBorderedBox(canv, color, w, h, borderColor, bWidth, (Boolean)True);
    break;

  case BorderedRoundBox:
    shape = new bfBorderedRoundBox(canv, color, w, h, borderColor, bWidth);
    break;

  case FilledDiamond:
    shape = new bfFilledDiamond(canv, color, w, h, False);
    break;

  case FilledDiamond3D:
    shape = new bfFilledDiamond(canv, color, w, h, True);
    break;

  case HollowDiamond:
    shape = new bfHollowDiamond(canv, color, w, h, bWidth);
    break;

  case BorderedDiamond:
    shape = new bfBorderedDiamond(canv, color, w, h, borderColor, bWidth);
    break;

  case FilledTriangle:
    shape = new bfFilledTriangle(canv, color, w, h);
    break;

  case HollowTriangle:
    shape = new bfHollowTriangle(canv, color, w, h, bWidth);
    break;

  case BorderedTriangle:
    shape = new bfBorderedTriangle(canv, color, w, h, borderColor, bWidth);
    break;

  case FilledCircle:
    shape = new bfFilledCircle(canv, color, w, h, False);
    break;

  case FilledCircle3D:
    shape = new bfFilledCircle(canv, color, w, h, True);
    break;

  case HollowCircle:
    shape = new bfHollowCircle(canv, color, w, h, bWidth);
    break;

  case BorderedCircle:
    shape = new bfBorderedCircle(canv, color, w, h, borderColor, bWidth);
    break;

  case FilledEnvelope:
    shape = new bfFilledEnvelope(canv, color, w, h, orientation, (Boolean)False);
    break;

  case FilledEnvelope3D:
    shape = new bfFilledEnvelope(canv, color, w, h, orientation, (Boolean)True);
    break;

  case HollowEnvelope:
    shape = new bfHollowEnvelope(canv, color, w, h, bWidth, orientation);
    break;

  case BorderedEnvelope:
    shape = new bfBorderedEnvelope(canv, color, w, h, borderColor, bWidth, orientation,(Boolean)False);
    break;

  case BorderedEnvelope3D:
    shape = new bfBorderedEnvelope(canv, color, w, h, borderColor, bWidth, orientation,(Boolean)True);
    break;
  case FilledArrow:
    shape = new bfFilledArrow(canv, color, w, h, orientation, size);
    break;

  case HollowArrow:
    shape = new bfHollowArrow(canv, color, w, h, bWidth, orientation, size);
    break;

  case BorderedArrow:
    shape = new bfBorderedArrow(canv, color, w, h, borderColor, bWidth, orientation, size);
    break;

  case FilledOctagon:
    shape = new bfFilledOctagon(canv, color, w, h, (Boolean)False);
    break;

  case FilledOctagon3D:
    shape = new bfFilledOctagon(canv, color, w, h, (Boolean)True);
    break;

  case HollowOctagon:
    shape = new bfHollowOctagon(canv, color, w, h, bWidth);
    break;

  case BorderedOctagon:
    shape = new bfBorderedOctagon(canv, color, w, h, borderColor, bWidth, (Boolean)False);
    break;

  case BorderedOctagon3D:
    shape = new bfBorderedOctagon(canv, color, w, h, borderColor, bWidth, (Boolean)True);
    break;

  case FilledBin:
    shape = new bfFilledBin(canv, color, w, h, (Boolean)False);
    break;

  case FilledBin3D:
    shape = new bfFilledBin(canv, color, w, h, (Boolean)True);
    break;

  case BorderedBin:
    shape = new bfBorderedBin(canv, color, w, h, borderColor, bWidth, (Boolean)False);
    break;

  case BorderedBin3D:
    shape = new bfBorderedBin(canv, color, w, h, borderColor, bWidth, (Boolean)True);
    break;
    default:
	std::cerr << "ERROR, shape type not implemented\n" << std::endl;
	break;
  }

  return shape;
}


/*
---------------------------------------------------
METHOD
        bfShape::bfShape


DESCRIPTION






UPDATES

---------------------------------------------------
*/
//------------------------- CONSTRUCTOR ----------------

bfShape::bfShape(baseCanvas &canv, Pixel color, int w, int h,
		   Boolean clip, Boolean showRelief)
: _canvas(canv), _width(w), _height(h), tmpImage(NULL), useClip(clip),
  _showRelief(showRelief), baseColor(color), _icon(0), _iconX(0), _iconY(0),
  _textX(0), _textY(0), _textGC(0), _textEnable(0)
{

  basePixmap = XCreatePixmap( _canvas.theDisp,
			      _canvas.theDrawable,
			      _width,
			      _height,
			      _canvas.theDepth);

  baseGC = XCreateGC( _canvas.theDisp, basePixmap, 0,0);

  XSetForeground( _canvas.theDisp, baseGC, baseColor );

  /* write in the background color */
  XFillRectangle( _canvas.theDisp, basePixmap, baseGC,
		  0, 0, _width, _height);

  // prepare the clipMask and stencilGC if the subclass is using them
  if (useClip) {
    clipMask = XCreatePixmap(_canvas.theDisp, _canvas.theDrawable,
			     _width, _height, 1);

    stencilGC = XCreateGC( _canvas.theDisp, clipMask, 0, 0);
    XSetFunction(_canvas.theDisp, stencilGC, GXclear);
    XFillRectangle(_canvas.theDisp,
		   clipMask, stencilGC, 0, 0, _width, _height);

    XSetFunction(_canvas.theDisp, stencilGC, GXset);
  }

  // no known orientation unless base class sets it or changeOrientation
  // is called
  _orientation = 'N';  // N = none
}



/*
---------------------------------------------------
METHOD
        bfShape::~bfShape


DESCRIPTION






UPDATES

---------------------------------------------------
*/
bfShape::~bfShape()
{
  XFreeGC(_canvas.theDisp, baseGC);
  XFreePixmap(_canvas.theDisp, basePixmap);

  if (useClip)
  {
    XFreeGC(_canvas.theDisp, stencilGC);
    XFreePixmap(_canvas.theDisp, clipMask);
  }
}



/*
---------------------------------------------------
METHOD
        bfShape::color


DESCRIPTION

      Changes the shape's color.




UPDATES

---------------------------------------------------
*/
//---------------------------------------------------------------------

void bfShape::color(Pixel newColor)
{
  baseColor = newColor;

  XSetForeground( _canvas.theDisp, baseGC, baseColor );

  XSetClipOrigin( _canvas.theDisp, baseGC, 0, 0);
  // write in the background color and tell the subclass to reinitialize.
  XFillRectangle( _canvas.theDisp, basePixmap, baseGC,
		  0, 0, _width, _height);
  reinitialize();
  if(_icon) replacePixmap();
  if(_text.value()) replaceText();
}


/*
---------------------------------------------------
METHOD
        bfShape::paint


DESCRIPTION






UPDATES

---------------------------------------------------
*/
//---------------------------------------------------------------------
void
bfShape::paint(const baseGraphicBounds &bbox, Window drawable)
{
    XSetClipOrigin( _canvas.theDisp, baseGC, bbox.minXY().x(), bbox.minXY().y());
    XCopyArea(
		_canvas.theDisp,
		basePixmap,
		drawable,
		baseGC,
                0, 0,
		bbox.width(), bbox.height(),
		bbox.minXY().x(), bbox.minXY().y()
                );


}


/*
---------------------------------------------------
METHOD
        bfShape::erase


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfShape::erase(const baseGraphicBounds &bbox, Window drawable)
{
    XClearArea( _canvas.theDisp,
		drawable,
		bbox.minXY().x(),bbox.minXY().y(),
		bbox.width(),bbox.height(),False);
}




/*
---------------------------------------------------
METHOD
        bfShape::placePixmap


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
bfShape::placePixmap(Pixmap p, int x, int y, int w, int h)
{
    _icon = p;
    _iconX = x;
    _iconY = y;
    _iconW = w;
    _iconH = h;
    XSetClipOrigin( _canvas.theDisp, baseGC, 0, 0);
    XCopyArea(
		_canvas.theDisp,
		p,
		basePixmap,
		baseGC,
                0, 0,
		w, h,	// pixmap width and height
		x, y	// dest position
                );


}

void
bfShape::replacePixmap()
{
    XSetClipOrigin( _canvas.theDisp, baseGC, 0, 0);
    XCopyArea(
		_canvas.theDisp,
		_icon,
		basePixmap,
		baseGC,
                0, 0,
		_iconW, _iconH,	// pixmap width and height
		_iconX, _iconY	// dest position
                );


}

void bfShape::replacePixmap(Pixmap pm)
{
    _icon = pm;
    replacePixmap();
}

void
bfShape::placeText(char *txt, int x, int y, XFontStruct *fontP, Pixel color, int max_width, int relative )
{
XtGCMask	values_mask;
XGCValues	values;

	_text = txt;
	_textX = x;
	_textY = y;
	_textEnable = True;
        if( !fontP )
        {
	    std::cerr << "ERROR -invalid text font specified" << std::endl;
	    return;

        }

        // truncate the string if we need to
	int len = _text.length();
	if(max_width > 0)
	{
            while(len && XTextWidth(fontP,_text.value(),len) > max_width) len--;
	    _text.truncate(len);
	}
        _textY += fontP->max_bounds.ascent;

	int wide = XTextWidth(fontP,_text.value(),len);
	int high = fontP->max_bounds.ascent + fontP->max_bounds.descent;

	switch ( relative )
	{
	case POSITION_TOP_LEFT_CORNER_ABSOLUTE:
	case POSITION_TOP_LEFT_CORNER_RELATIVE:
	  break;
	case POSITION_CENTER_ABSOLUTE:
	    _textX -= wide/2;
	    _textY -= high/2;
	    break;

	case POSITION_CENTER_RELATIVE:
	    _textX += (width()/2 - wide/2);
	    _textY += (height()/2 - high/2);
	    break;
	}

        values.foreground = color;
        values.font = fontP->fid;
        values_mask = GCForeground | GCFont;

	// use intrinsics cached GC's
	if(_textGC) XtReleaseGC(_canvas.parentDrawWin, _textGC);
        _textGC = XtGetGC(_canvas.parentDrawWin, values_mask,&values);

	replaceText();
}

void
bfShape::replaceText()
{
    if(_textEnable)
        XDrawString(_canvas.theDisp, basePixmap, _textGC, _textX, _textY, _text.value(), _text.length());
}

XImage *
bfShape::getFilledImage()
{
    Pixmap tmpPixmap = XCreatePixmap( _canvas.theDisp,
			      _canvas.theDrawable,
			      _width,
			      _height,
			      _canvas.theDepth);


    XSetForeground( _canvas.theDisp, baseGC, 0);
    XSetClipMask( _canvas.theDisp, baseGC, None );
    XFillRectangle(_canvas.theDisp,tmpPixmap,baseGC,0,0,_width,_height);
    if(useClip)
    {
        XSetClipMask( _canvas.theDisp, baseGC, clipMask );
        XSetClipOrigin( _canvas.theDisp, baseGC, 0, 0);
    }
    XSetForeground( _canvas.theDisp, baseGC, 1 );

    // this will color a clipped shape
    XCopyArea( _canvas.theDisp,
		basePixmap,
		tmpPixmap,
		baseGC,
        0, 0, _width, _height, 0,0);

	XImage *im = XGetImage( _canvas.theDisp, tmpPixmap,
		0,0,_width,_height,AllPlanes ,ZPixmap);

    XSetForeground( _canvas.theDisp, baseGC, baseColor );
    XFreePixmap(_canvas.theDisp, tmpPixmap);
	return( im );

}

int
bfShape::getImageData(unsigned char *image_data)
{
  Pixmap tmpPixmap = XCreatePixmap( _canvas.theDisp,
				    _canvas.theDrawable,
				    _width,
				    _height,
				    _canvas.theDepth);

  XSetForeground( _canvas.theDisp, baseGC, 0 );
  XSetClipMask( _canvas.theDisp, baseGC, None );
  XFillRectangle(_canvas.theDisp,tmpPixmap,baseGC,0,0,_width,_height);
  if(useClip)
    {
      XSetClipMask( _canvas.theDisp, baseGC, clipMask );
      XSetClipOrigin( _canvas.theDisp, baseGC, 0, 0);
    }
  XSetForeground( _canvas.theDisp, baseGC, 1 );

  // this will color a clipped shape
  XCopyArea( _canvas.theDisp,
	     basePixmap,
	     tmpPixmap,
	     baseGC,
	     0, 0, _width, _height, 0,0);

  // decompose image line by line because XGetImage FAILS in non-8bit xservers.
  if ( image_data != NULL ) // Well, it doesnt fail, it just returns 4 bytes in a TrueColor
    {                       // visual, instead of one byte in a PseudoColor visual.
      int cols = 0, n = 0;
      XImage *im = NULL;
      for ( int rows = 0; rows < _height; rows++) // decompose
	{
	  im = XGetImage( _canvas.theDisp, tmpPixmap,
			  0, rows, _width, 1, AllPlanes, ZPixmap ); // get 1 liner
	  // fold in data
	  for ( cols=0; cols<_width; cols++ ) // build the "expected" data structure...
	    {
	      if ( _canvas.theDepth == 8  ) // 1 byte of data/pixel
		{
		  if ( im->data[cols] == 0 ) image_data[n] = 0;
		  else image_data[n] = 1;
		}
	      else if ( _canvas.theDepth == 16 ) // 2 bytes of data/pixel
		{
		  if ( im->data[cols*2] == 0 && im->data[cols*2+1] == 0 )
		    image_data[n] =0;
		  else image_data[n] = 1;
		}
	      else if ( _canvas.theDepth >= 24 ) // 4 bytes of data/pixel
		{
		  if ( im->data[cols*4] == 0 && im->data[cols*4+1] == 0
		       && im->data[cols*4+2] == 0 && im->data[cols*4+3] == 0 )
		    image_data[n] =0;
		  else image_data[n] = 1;
		}
	      n++;
	    }
	  if(im) XDestroyImage(im);	  //cleanup
	  im = NULL;
	}
    }
  XSetForeground( _canvas.theDisp, baseGC, baseColor );
  XFreePixmap(_canvas.theDisp, tmpPixmap);
  return( True );
}


/*
---------------------------------------------------
METHOD
        bfShape::RoundBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
/*----------------------------------------------------------------------------
 * Routine:	RoundBox (pr, x, y, width, height, radius, filled, lineWidth,  gc)
 *
 * Results:	Plots a filled (if requested) box of the specified radius
 *		(for corners) and color centered about (x, y).
 *		actual width of box is width as with height...
 *		a width and height of 2 * radius gives a circle.
 *---------------------------------------------------------------------------*/

void
bfShape :: RoundBox(
     baseCanvas &canv,
     Drawable w,		/* drawable to draw into */
     int x,
     int y,
     int radius,
     int width,
     int height,
     Boolean filled,
     int lineWidth,
     GC gc
     )
{
  int b_width = 0, b_height = 0;
  Display *d = canv.theDisp;
  XSegment side[4];  /* start at top (0) -> right (1) bottom (2) left (3) */
  XArc corner[4];    /* start at top left and go clockwise */

  if (radius <= 1) {
	std::cerr << "ERROR invalid parameters\n" << std::endl;
    return;
  }

  if ((width < 0) || (height < 0)) {
    std::cerr << "ERROR invalid parameters\n" << std::endl;
    return;
  }

  b_width = width - 2*radius;
  b_height = height - 2*radius;

  if((b_width < 0) || (b_height < 0)) {
    std::cerr << "ERROR invalid parameters\n" << std::endl;
    return;
  }

  if ( b_width ) {
    if ( filled ) {
      XFillRectangle(d,w,gc,x+radius,y,b_width,height);
    }
    else {
      side[0].x1 = x+radius;
      side[0].y1 = y + lineWidth/2;
      side[0].x2 = x+(width - radius);
      side[0].y2 = y + lineWidth/2;

      side[2].x1 = x+radius;
      side[2].y1 = y + height - lineWidth/2;
      side[2].x2 = x+(width - radius);
      side[2].y2 = y + height - lineWidth/2;
    }
  }
  if ( b_height ) {
    if ( filled ) {
      XFillRectangle(d,w,gc,x,y+radius,width,b_height);
    }
    else {
      side[1].x1 = x + width - lineWidth/2;
      side[1].y1 = y + radius;
      side[1].x2 = x + width - lineWidth/2;
      side[1].y2 = y + (height - radius);

      side[3].x1 = x + lineWidth/2;
      side[3].y1 = y + radius;
      side[3].x2 = x + lineWidth/2;
      side[3].y2 = y + (height - radius);
    }
  }

  if ( !filled ) XDrawSegments(d,w,gc,side,4);

  corner[0].x = x + lineWidth/2;
  corner[0].y = y + lineWidth/2;
  corner[0].width = corner[0].height = 2*radius;
  corner[0].angle1 = 90*64;
  corner[0].angle2 = 90*64;

  corner[1].x = x + b_width - lineWidth/2;
  corner[1].y = y + lineWidth/2;
  corner[1].width = corner[1].height = 2*radius;
  corner[1].angle1 = 90*64;
  corner[1].angle2 = -90*64;

  corner[2].x = x + b_width - lineWidth/2;
  corner[2].y = y + b_height - lineWidth/2;
  corner[2].width = corner[2].height = 2*radius;
  corner[2].angle1 = 270*64;
  corner[2].angle2 = 90*64;

  corner[3].x = x + lineWidth/2;
  corner[3].y = y + b_height - lineWidth/2;
  corner[3].width = corner[3].height = 2*radius;
  corner[3].angle1 = 270*64;
  corner[3].angle2 = -90*64;

  if ( filled ) {
    XFillArcs(d,w,gc,corner,4);
  }
  else {
    XDrawArcs(d,w,gc,corner,4);
  }
}  /* end RoundBox */;




/*
---------------------------------------------------
METHOD
        bfFilledBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledBox
//
///////////////////////////////////////////////////////////////////////////

bfFilledBox::~bfFilledBox()
{
}


void bfFilledBox::initialize()
{
  if (_showRelief)
  {
  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;
    int w = _width;
    int h = _height;

    XSetLineAttributes(_canvas.theDisp, baseGC, 1, LineSolid,
		       CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	w--;
	h--;
	XPoint pts[4];
	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );
	pts[0].x = w;
	pts[0].y = 0;
	pts[1].x = w;
	pts[1].y = h;
	pts[2].x = 0;
	pts[2].y = h;
	XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	w--;
	h--;
	pts[0].x = w;
	pts[0].y = 0;
	pts[1].x = w;
	pts[1].y = h;
	pts[2].x = 0;
	pts[2].y = h;
	XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	w++;
	h++;
	pts[0].x = 1;
	pts[0].y = h;
	pts[1].x = 1;
	pts[1].y = 1;
	pts[2].x = w;
	pts[2].y = 1;
	XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	w++;
	h++;
	pts[0].x = 0;
	pts[0].y = h;
	pts[1].x = 0;
	pts[1].y = 0;
	pts[2].x = w;
	pts[2].y = 0;
	XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);
  }
}


bfFilledBox::bfFilledBox(baseCanvas &canv, Pixel color, int w, int h,
			   Boolean showRelief)
: bfShape(canv, color, w, h, FALSE, showRelief)
{
  initialize();
}


/*
---------------------------------------------------
METHOD
        bfFilledRoundBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledRoundBox
//
///////////////////////////////////////////////////////////////////////////


bfFilledRoundBox::~bfFilledRoundBox()
{
}

bfFilledRoundBox::bfFilledRoundBox(baseCanvas &canv, Pixel color,
				     int w, int h)
: bfShape(canv, color, w, h, (Boolean)True)
{
  int corner = ((_width + _height)>>4) + (min(_width,_height)>>4);

  RoundBox(_canvas, clipMask, 0, 0, corner,
	   _width, _height, TRUE, 2, stencilGC);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}




/*
---------------------------------------------------
METHOD
        bfHollowBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowBox
//
///////////////////////////////////////////////////////////////////////////

bfHollowBox::~bfHollowBox()
{
}


bfHollowBox::bfHollowBox(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{

  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);

  XDrawRectangle( _canvas.theDisp, clipMask, stencilGC,
		  borderWidth/2, borderWidth/2,
		  _width - borderWidth,
		  _height - borderWidth);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}



/*
---------------------------------------------------
METHOD
        bfHollowRoundBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowRoundBox
//
///////////////////////////////////////////////////////////////////////////

bfHollowRoundBox::~bfHollowRoundBox()
{
}


bfHollowRoundBox::bfHollowRoundBox(baseCanvas &canv, Pixel color,
				     int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
  int corner = ((_width + _height)>>4) + (min(_width,_height)>>4);

  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);

  RoundBox(_canvas, clipMask, 0, 0, corner, _width, _height,
	   FALSE, borderWidth, stencilGC);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}



/*
---------------------------------------------------
METHOD
        bfBorderedBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedBox
//
///////////////////////////////////////////////////////////////////////////
bfBorderedBox::~bfBorderedBox()
{
}

bfBorderedBox::bfBorderedBox(baseCanvas &canv, Pixel color,
			       int w, int h, Pixel bColor, int bW,
			       Boolean showRelief)
: bfFilledBox(canv, color, w, h, showRelief), border(canv, bColor, w, h, bW)
{
}


void bfBorderedBox::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledBox::paint(bbox, drawable);
  border.paint(bbox, drawable);
}




/*
---------------------------------------------------
METHOD
        bfBorderedRoundBox


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedRoundBox
//
///////////////////////////////////////////////////////////////////////////

bfBorderedRoundBox::~bfBorderedRoundBox()
{
}

bfBorderedRoundBox::bfBorderedRoundBox(baseCanvas &canv, Pixel color,
					 int w, int h, Pixel bColor, int bW)
: bfFilledRoundBox(canv, color, w, h), border(canv, bColor, w, h, bW)
{
}


void bfBorderedRoundBox::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledRoundBox::paint(bbox, drawable);
  border.paint(bbox, drawable);
}






/*
---------------------------------------------------
METHOD
        bfFilledDiamond


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledDiamond
//
///////////////////////////////////////////////////////////////////////////

bfFilledDiamond::~bfFilledDiamond()
{
}

bfFilledDiamond::bfFilledDiamond(baseCanvas &canv, Pixel color, int w, int h, Boolean showRelief)
: bfShape(canv, color, w, h, True, showRelief)
{
XPoint pts[4];
  // set the clip mask to the shape, then fill with color
  pts[0].x = w/2;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = h/2;
  pts[2].x = w/2;
  pts[2].y = h;
  pts[3].x = 0;
  pts[3].y = h/2;
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 4, Convex, CoordModeOrigin);

  if(_showRelief)
  {
  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;

  	XSetLineAttributes( _canvas.theDisp, baseGC, 1,
		      LineSolid, CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );

	pts[0].x = w -1;
	pts[0].y = h/2;
	pts[1].x = w/2 -1;
	pts[1].y = h;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w/2;
	pts[0].y = h;
	pts[1].x = 0;
	pts[1].y = h/2;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	pts[0].x = w-2;
	pts[0].y = h/2;
	pts[1].x = w/2 -2;
	pts[1].y = h; // -2
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w/2 +1;
	pts[0].y = h; // -2
	pts[1].x = 1;
	pts[1].y = h/2;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	pts[0].x = 0;
	pts[0].y = h/2;
	pts[1].x = w/2;
	pts[1].y = 0;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w/2;
	pts[0].y = 1;
	pts[1].x = w ;
	pts[1].y = h/2 +1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	pts[0].x = 1;
	pts[0].y = h/2;
	pts[1].x = w/2;
	pts[1].y = 1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w/2;
	pts[0].y = 2;
	pts[1].x = w; // -2
	pts[1].y = h/2 + 2;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
  }

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}


/*
---------------------------------------------------
METHOD
        bfHollowDiamond


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowDiamond
//
///////////////////////////////////////////////////////////////////////////

bfHollowDiamond::~bfHollowDiamond()
{
}


bfHollowDiamond::bfHollowDiamond(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
XPoint pts[4];

  pts[0].x = w/2;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = h/2;
  pts[2].x = w/2;
  pts[2].y = h;
  pts[3].x = 0;
  pts[3].y = h/2;
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 4, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}

/*
---------------------------------------------------
METHOD
        bfBorderedDiamond


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedDiamond
//
///////////////////////////////////////////////////////////////////////////
bfBorderedDiamond::~bfBorderedDiamond()
{
}

bfBorderedDiamond::bfBorderedDiamond(baseCanvas &canv, Pixel color,
			       int w, int h, Pixel bColor, int bW)
: bfFilledDiamond(canv, color, w, h, False), border(canv, bColor, w, h, bW )
{
}


void bfBorderedDiamond::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledDiamond::paint(bbox, drawable);
  border.paint(bbox, drawable);
}


/*
METHOD
        bfFilledCircle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledCircle
//
///////////////////////////////////////////////////////////////////////////

bfFilledCircle::~bfFilledCircle()
{
}

bfFilledCircle::bfFilledCircle(baseCanvas &canv, Pixel color, int w, int h, Boolean showRelief)
: bfShape(canv, color, w, h, TRUE, showRelief)
{
  // set the clip mask to the shape, then fill with color
  XFillArc( _canvas.theDisp, clipMask, stencilGC, 0,0,w,h,0,64*360);
  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  initialize();
}

void
bfFilledCircle::initialize()
{
  if(_showRelief)
  {
  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;

  int w = _width;
  int h = _height;

  	XSetLineAttributes( _canvas.theDisp, baseGC, 1,
		      LineSolid, CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );

        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 0,0,w,h,64*30,-64*180);
        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 1,1,w-2,h-2,64*30,-64*180);
        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 2,2,w-4,h-4,64*30,-64*180);

	XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );

        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 0,0,w,h,30*64,64*180);
        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 1,1,w-2,h-2,30*64,64*180);
        XDrawArc( _canvas.theDisp, basePixmap, baseGC, 2,2,w-4,h-4,30*64,64*180);
  }


}


/*
---------------------------------------------------
METHOD
        bfHollowCircle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowCircle
//
///////////////////////////////////////////////////////////////////////////

bfHollowCircle::~bfHollowCircle()
{
}


bfHollowCircle::bfHollowCircle(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);
  XDrawArc( _canvas.theDisp, clipMask, stencilGC, 0,0,w,h,0,64*360);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}


/*
---------------------------------------------------
METHOD
        bfBorderedCircle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedCircle
//
///////////////////////////////////////////////////////////////////////////
bfBorderedCircle::~bfBorderedCircle()
{
}

bfBorderedCircle::bfBorderedCircle(baseCanvas &canv, Pixel color,
			       int w, int h, Pixel bColor, int bW)
: bfFilledCircle(canv, color, w, h, False), border(canv, bColor, w, h, bW)
{
}


void bfBorderedCircle::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledCircle::paint(bbox, drawable);
  border.paint(bbox, drawable);
}

/*
---------------------------------------------------
METHOD
        bfFilledEnvelope


DESCRIPTION

        This is a shape like an open envelope.
	specify width and height and angle side (T,B,L,R) | (N,S,E,W)




UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledEnvelope
//
///////////////////////////////////////////////////////////////////////////

bfFilledEnvelope::~bfFilledEnvelope()
{
}

void bfFilledEnvelope::initialize()
{
  if (_showRelief)
  {
    XPoint pts[4];
    int w = _width;
    int h = _height;
  int w_2 = w/2;
  int h_2 = h/2;
  int w_4 = w/4;
  int h_4 = h/4;

  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;

    XSetLineAttributes(_canvas.theDisp, baseGC, 1, LineSolid,
		       CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );

    switch ( _orientation )
        {
        case 'N':
        case 'T':
	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = h_4;
            pts[1].x = w;
            pts[1].y = h;
            pts[2].x = 0;
            pts[2].y = h;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = h_4;
            pts[1].x = w;
            pts[1].y = h;
            pts[2].x = 0;
            pts[2].y = h;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	    XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	    h++;
	    w++;
	    pts[0].x = 1;
	    pts[0].y = h;
	    pts[1].x = 1;
	    pts[1].y = h_4;
	    pts[2].x = w_2;
	    pts[2].y = 1;
	    pts[3].x = w;
	    pts[3].y = h_4;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);

	    h++;
	    w++;
	    pts[0].x = 0;
	    pts[0].y = h;
	    pts[1].x = 0;
	    pts[1].y = h_4;
	    pts[2].x = w_2;
	    pts[2].y = 0;
	    pts[3].x = w;
	    pts[3].y = h/4;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);
            break;

        case 'S':
        case 'B':
	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = 0;
            pts[1].x = w;
            pts[1].y = h - h_4;
            pts[2].x = w_2;
            pts[2].y = h;
	    pts[3].x = 0;
	    pts[3].y = h - h_4;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);

	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = 0;
            pts[1].x = w;
            pts[1].y = h - h_4;
            pts[2].x = w_2;
            pts[2].y = h;
	    pts[3].x = 0;
	    pts[3].y = h - h_4;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC,pts, 4, CoordModeOrigin);

	    XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	    h++;
	    w++;
	    pts[0].x = 1;
	    pts[0].y = h - h_4;
	    pts[1].x = 1;
	    pts[1].y = 1;
	    pts[2].x = w;
	    pts[2].y = 1;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	    h++;
	    w++;
	    pts[0].x = 0;
	    pts[0].y = h - h_4;
	    pts[1].x = 0;
	    pts[1].y = 0;
	    pts[2].x = w;
	    pts[2].y = 0;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);
            break;

        case 'E':
        case 'R':
            pts[0].x = w;
            pts[0].y = h_2;
            pts[1].x = w - w_4;
            pts[1].y = h-1;
            pts[2].x = 0;
            pts[2].y = h-1;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

            pts[0].x = w-1;
            pts[0].y = h_2;
            pts[1].x = w - w_4-1;
            pts[1].y = h-1;
            pts[2].x = 1;
            pts[2].y = h-1;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	    XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	    pts[0].x = 1;
	    pts[0].y = h-1;
	    pts[1].x = 1;
	    pts[1].y = 1;
	    pts[2].x = w - w_4-1;
	    pts[2].y = 1;
	    pts[3].x = w-1;
	    pts[3].y = h_2;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);

	    pts[0].x = 0;
	    pts[0].y = h;
	    pts[1].x = 0;
	    pts[1].y = 0;
	    pts[2].x = w - w_4;
	    pts[2].y = 0;
	    pts[3].x = w;
	    pts[3].y = h_2;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);
            break;

        case 'W':
        case 'L':
	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = 0;
            pts[1].x = w;
            pts[1].y = h;
            pts[2].x = w_4;
            pts[2].y = h;
	    pts[3].x = 0;
	    pts[3].y = h_2;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);

	    w--;
	    h--;
            pts[0].x = w;
            pts[0].y = 0;
            pts[1].x = w;
            pts[1].y = h;
            pts[2].x = w_4;
            pts[2].y = h;
	    pts[3].x = 0;
	    pts[3].y = h_2;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 4, CoordModeOrigin);

	    XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	    h++;
	    w++;
	    pts[0].x = 1;
	    pts[0].y = h_2;
	    pts[1].x = w_4;
	    pts[1].y = 1;
	    pts[2].x = w;
	    pts[2].y = 1;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);

	    h++;
	    w++;
	    pts[0].x = 0;
	    pts[0].y = h_2;
	    pts[1].x = w_4;
	    pts[1].y = 0;
	    pts[2].x = w;
	    pts[2].y = 0;
      XDrawLines(_canvas.theDisp, basePixmap, baseGC, pts, 3, CoordModeOrigin);
            break;
        }
    }
}


bfFilledEnvelope::bfFilledEnvelope(baseCanvas &canv, Pixel color,
				     int w, int h, const char *orientation,
				     Boolean showRelief)
: bfShape(canv, color, w, h, TRUE, showRelief)
{
  XPoint pts[5];
  int w_2 = w/2;
  int h_2 = h/2;
  int w_4 = w/4;
  int h_4 = h/4;

  // set the clip mask to the shape, then fill with color
  if (orientation && *orientation)
  {
    switch ( *orientation )
    {
    case 'N':
    case 'T':
      _orientation = 'T';
      pts[0].x = w_2;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = h_4;
      pts[2].x = w;
      pts[2].y = h;
      pts[3].x = 0;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h_4;
      break;
    case 'S':
    case 'B':
      _orientation = 'B';
      pts[0].x = 0;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h - h_4;
      pts[3].x = w_2;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h - h_4;
      break;
    case 'E':
    case 'R':
      _orientation = 'R';
      pts[0].x = 0;
      pts[0].y = 0;
      pts[1].x = w - w_4;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h_2;
      pts[3].x = w - w_4;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h;
      break;
    case 'W':
    case 'L':
      _orientation = 'L';
      pts[0].x = w_4;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h;
      pts[3].x = w_4;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h_2;
      break;
    }

    XFillPolygon(_canvas.theDisp, clipMask, stencilGC, pts, 5,
		 Convex, CoordModeOrigin);

    XSetClipMask(_canvas.theDisp, baseGC, clipMask );
  }

  initialize();
}


/*
---------------------------------------------------
METHOD
        bfHollowEnvelope


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowEnvelope
//
///////////////////////////////////////////////////////////////////////////

bfHollowEnvelope::~bfHollowEnvelope()
{
}


bfHollowEnvelope::bfHollowEnvelope(baseCanvas &canv, Pixel color,
			   int w, int h, int bW, const char *orientation)
: bfShape(canv, color, w, h, True), borderWidth(bW)
{
XPoint pts[5];
  if(orientation && *orientation)
  {
  switch ( *orientation )
  {
  case 'N':
  case 'T':
      _orientation = 'T';
      pts[0].x = w/2;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = h/4;
      pts[2].x = w;
      pts[2].y = h;
      pts[3].x = 0;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h/4;
      break;
  case 'S':
  case 'B':
      _orientation = 'B';
      pts[0].x = 0;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h*3/4;
      pts[3].x = w/2;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h*3/4;
      break;
  case 'E':
  case 'R':
      _orientation = 'R';
      pts[0].x = 0;
      pts[0].y = 0;
      pts[1].x = w*3/4;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h/2;
      pts[3].x = w*3/4;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h;
      break;
  case 'W':
  case 'L':
      _orientation = 'L';
      pts[0].x = w/4;
      pts[0].y = 0;
      pts[1].x = w;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h;
      pts[3].x = w/4;
      pts[3].y = h;
      pts[4].x = 0;
      pts[4].y = h/2;
      break;
  }
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 5, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  }

}


/*
---------------------------------------------------
METHOD
        bfBorderedEnvelope


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedEnvelope
//
///////////////////////////////////////////////////////////////////////////
bfBorderedEnvelope::~bfBorderedEnvelope()
{
}

bfBorderedEnvelope::bfBorderedEnvelope(baseCanvas &canv, Pixel color,
					 int w, int h, Pixel bColor,
					 int bW, const char *orientation,
					 Boolean showRelief)
: bfFilledEnvelope(canv, color, w, h, orientation, showRelief),
	border(canv, bColor, w, h, bW, orientation)
{
}


void bfBorderedEnvelope::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledEnvelope::paint(bbox, drawable);
  border.paint(bbox, drawable);
}


/*
---------------------------------------------------
METHOD
        bfFilledArrow


DESCRIPTION

	specify width and height and arrow direction (T,B,L,R) | (N,S,E,W)




UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledArrow
//
///////////////////////////////////////////////////////////////////////////

bfFilledArrow::~bfFilledArrow()
{
}

bfFilledArrow::bfFilledArrow(baseCanvas &canv, Pixel color, int w, int h, const char *orientation, const char *headSize)
: bfShape(canv, color, w, h, TRUE)
{
XPoint pts[7];
  // set the clip mask to the shape, then fill with color
  if(orientation && *orientation )
  {
  int f = 0;
    if(headSize) f = strtol(headSize,NULL,10);
  factor = f;
  if( f < 1 || f > 9 ) f = 3;
  switch ( *orientation )
  {
  case 'N':
  case 'T':
      _orientation = 'T';
      pts[0].x = 0;
      pts[0].y = h/f;
      pts[1].x = w/2;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h/f;
      pts[3].x = w - w/3;
      pts[3].y = h/f;
      pts[4].x = w - w/3;
      pts[4].y = h;
      pts[5].x = w/3;
      pts[5].y = h;
      pts[6].x = w/3;
      pts[6].y = h/f;
      break;
  case 'S':
  case 'B':
      _orientation = 'B';
      pts[0].x = w/3;
      pts[0].y = 0;
      pts[1].x = w - w/3;
      pts[1].y = 0;
      pts[2].x = w - w/3;
      pts[2].y = h - h/f;
      pts[3].x = w;
      pts[3].y = h - h/f;
      pts[4].x = w/2;
      pts[4].y = h;
      pts[5].x = 0;
      pts[5].y = h - h/f;
      pts[6].x = w/3;
      pts[6].y = h - h/f;
      break;
  case 'E':
  case 'R':
      _orientation ='R' ;
      pts[0].x = 0;
      pts[0].y = h/3;
      pts[1].x = w - w/f;
      pts[1].y = h/3;
      pts[2].x = w - w/f;
      pts[2].y = 0;
      pts[3].x = w;
      pts[3].y = h/2;
      pts[4].x = w - w/f;
      pts[4].y = h;
      pts[5].x = w - w/f;
      pts[5].y = h - h/3;
      pts[6].x = 0;
      pts[6].y = h - h/3;
      break;
  case 'W':
  case 'L':
      _orientation = 'L';
      pts[0].x = 0;
      pts[0].y = h/2;
      pts[1].x = w/f;
      pts[1].y = 0;
      pts[2].x = w/f;
      pts[2].y = h/3;
      pts[3].x = w;
      pts[3].y = h/3;
      pts[4].x = w;
      pts[4].y = h - h/3;
      pts[5].x = w/f;
      pts[5].y = h - h/3;
      pts[6].x = w/f;
      pts[6].y = h;
      break;
  }
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 7, Convex, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  }
  //else error...
}

void bfFilledArrow::changeOrientation( char c, int rotate )
{
XPoint pts[7];

    if (rotate == POS_90_ROTATION  ||  rotate == NEG_90_ROTATION)
    {
	int tmp = _width;
	_width = _height;
	_height = tmp;

	XFreePixmap(_canvas.theDisp,basePixmap);
  	basePixmap = XCreatePixmap( _canvas.theDisp,
			      _canvas.theDrawable,
			      _width,
			      _height,
			      _canvas.theDepth);

  	//// write in the background color
  	XSetForeground( _canvas.theDisp, baseGC, baseColor );
        XSetClipMask( _canvas.theDisp, baseGC, None );
  	XFillRectangle( _canvas.theDisp, basePixmap, baseGC,
		  0, 0, _width, _height);

	XFreePixmap(_canvas.theDisp,clipMask);
        clipMask = XCreatePixmap(_canvas.theDisp, _canvas.theDrawable,
			     _width, _height, 1);

    }

    XSetFunction(_canvas.theDisp, stencilGC, GXclear);
    XFillRectangle(_canvas.theDisp,
		   clipMask, stencilGC, 0, 0, _width, _height);

    XSetFunction(_canvas.theDisp, stencilGC, GXset);

  // set the clip mask to the shape, then fill with color
  int w = _width;
  int h = _height;
  int f = factor;
  switch ( c )
  {
  case 'N':
  case 'T':
      _orientation = 'T';
      pts[0].x = 0;
      pts[0].y = h/f;
      pts[1].x = w/2;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h/f;
      pts[3].x = w - w/3;
      pts[3].y = h/f;
      pts[4].x = w - w/3;
      pts[4].y = h;
      pts[5].x = w/3;
      pts[5].y = h;
      pts[6].x = w/3;
      pts[6].y = h/f;
      break;
  case 'S':
  case 'B':
      _orientation = 'B';
      pts[0].x = w/3;
      pts[0].y = 0;
      pts[1].x = w - w/3;
      pts[1].y = 0;
      pts[2].x = w - w/3;
      pts[2].y = h - h/f;
      pts[3].x = w;
      pts[3].y = h - h/f;
      pts[4].x = w/2;
      pts[4].y = h;
      pts[5].x = 0;
      pts[5].y = h - h/f;
      pts[6].x = w/3;
      pts[6].y = h - h/f;
      break;
  case 'E':
  case 'R':
      _orientation = 'R';
      pts[0].x = 0;
      pts[0].y = h/3;
      pts[1].x = w - w/f;
      pts[1].y = h/3;
      pts[2].x = w - w/f;
      pts[2].y = 0;
      pts[3].x = w;
      pts[3].y = h/2;
      pts[4].x = w - w/f;
      pts[4].y = h;
      pts[5].x = w - w/f;
      pts[5].y = h - h/3;
      pts[6].x = 0;
      pts[6].y = h - h/3;
      break;
  case 'W':
  case 'L':
      _orientation = 'L';
      pts[0].x = 0;
      pts[0].y = h/2;
      pts[1].x = w/f;
      pts[1].y = 0;
      pts[2].x = w/f;
      pts[2].y = h/3;
      pts[3].x = w;
      pts[3].y = h/3;
      pts[4].x = w;
      pts[4].y = h - h/3;
      pts[5].x = w/f;
      pts[5].y = h - h/3;
      pts[6].x = w/f;
      pts[6].y = h;
      break;
  }
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 7, Convex, CoordModeOrigin);
  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}


/*
---------------------------------------------------
METHOD
        bfHollowArrow


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowArrow
//
///////////////////////////////////////////////////////////////////////////

bfHollowArrow::~bfHollowArrow()
{
}


bfHollowArrow::bfHollowArrow(baseCanvas &canv, Pixel color,
			   int w, int h, int bW, const char *orientation,
				const char *headSize)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
XPoint pts[7];
  // set the clip mask to the shape, then fill with color
  if(orientation && *orientation)
  {
  int f = 0;
    if(headSize) f = strtol(headSize,NULL,10);
  if( f < 1 || f > 9 ) f = 3;
  factor = f;
  switch ( *orientation )
  {
  case 'N':
  case 'T':
      _orientation = 'T';
      pts[0].x = 0;
      pts[0].y = h/f;
      pts[1].x = w/2;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h/f;
      pts[3].x = w - w/3;
      pts[3].y = h/f;
      pts[4].x = w - w/3;
      pts[4].y = h;
      pts[5].x = w/3;
      pts[5].y = h;
      pts[6].x = w/3;
      pts[6].y = h/f;
      break;
  case 'S':
  case 'B':
      _orientation = 'B';
      pts[0].x = w/3;
      pts[0].y = 0;
      pts[1].x = w - w/3;
      pts[1].y = 0;
      pts[2].x = w - w/3;
      pts[2].y = h - h/f;
      pts[3].x = w;
      pts[3].y = h - h/f;
      pts[4].x = w/2;
      pts[4].y = h;
      pts[5].x = 0;
      pts[5].y = h - h/f;
      pts[6].x = w/3;
      pts[6].y = h - h/f;
      break;
  case 'E':
  case 'R':
      _orientation = 'R';
      pts[0].x = 0;
      pts[0].y = h/3;
      pts[1].x = w - w/f;
      pts[1].y = h/3;
      pts[2].x = w - w/f;
      pts[2].y = 0;
      pts[3].x = w;
      pts[3].y = h/2;
      pts[4].x = w - w/f;
      pts[4].y = h;
      pts[5].x = w - w/f;
      pts[5].y = h - h/3;
      pts[6].x = 0;
      pts[6].y = h - h/3;
      break;
  case 'W':
  case 'L':
      _orientation = 'L';
      pts[0].x = 0;
      pts[0].y = h/2;
      pts[1].x = w/f;
      pts[1].y = 0;
      pts[2].x = w/f;
      pts[2].y = h/3;
      pts[3].x = w;
      pts[3].y = h/3;
      pts[4].x = w;
      pts[4].y = h - h/3;
      pts[5].x = w/f;
      pts[5].y = h - h/3;
      pts[6].x = w/f;
      pts[6].y = h;
      break;
  }
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 7, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  }
  //else error...

}

void bfHollowArrow::changeOrientation( char c, int rotate )
{
XPoint pts[7];
    if(rotate)
    {
	int tmp = _width;
	_width = _height;
	_height = tmp;

	XFreePixmap(_canvas.theDisp,basePixmap);
  	basePixmap = XCreatePixmap( _canvas.theDisp,
			      _canvas.theDrawable,
			      _width,
			      _height,
			      _canvas.theDepth);

  	/* write in the background color */
        XSetClipMask( _canvas.theDisp, baseGC, None );
  	XFillRectangle( _canvas.theDisp, basePixmap, baseGC,
		  0, 0, _width, _height);

	XFreePixmap(_canvas.theDisp,clipMask);
        clipMask = XCreatePixmap(_canvas.theDisp, _canvas.theDrawable,
			     _width, _height, 1);

    }
    XSetFunction(_canvas.theDisp, stencilGC, GXclear);
    XFillRectangle(_canvas.theDisp,
		   clipMask, stencilGC, 0, 0, _width, _height);

    XSetFunction(_canvas.theDisp, stencilGC, GXset);
  // set the clip mask to the shape, then fill with color
  int w = _width;
  int h = _height;
  int f = factor;
  switch ( c )
  {
  case 'N':
  case 'T':
      _orientation = 'T';
      pts[0].x = 0;
      pts[0].y = h/f;
      pts[1].x = w/2;
      pts[1].y = 0;
      pts[2].x = w;
      pts[2].y = h/f;
      pts[3].x = w - w/3;
      pts[3].y = h/f;
      pts[4].x = w - w/3;
      pts[4].y = h;
      pts[5].x = w/3;
      pts[5].y = h;
      pts[6].x = w/3;
      pts[6].y = h/f;
      break;
  case 'S':
  case 'B':
      _orientation = 'B';
      pts[0].x = w/3;
      pts[0].y = 0;
      pts[1].x = w - w/3;
      pts[1].y = 0;
      pts[2].x = w - w/3;
      pts[2].y = h - h/f;
      pts[3].x = w;
      pts[3].y = h - h/f;
      pts[4].x = w/2;
      pts[4].y = h;
      pts[5].x = 0;
      pts[5].y = h - h/f;
      pts[6].x = w/3;
      pts[6].y = h - h/f;
      break;
  case 'E':
  case 'R':
      _orientation = 'R';
      pts[0].x = 0;
      pts[0].y = h/3;
      pts[1].x = w - w/f;
      pts[1].y = h/3;
      pts[2].x = w - w/f;
      pts[2].y = 0;
      pts[3].x = w;
      pts[3].y = h/2;
      pts[4].x = w - w/f;
      pts[4].y = h;
      pts[5].x = w - w/f;
      pts[5].y = h - h/3;
      pts[6].x = 0;
      pts[6].y = h - h/3;
      break;
  case 'W':
  case 'L':
      _orientation = 'L';
      pts[0].x = 0;
      pts[0].y = h/2;
      pts[1].x = w/f;
      pts[1].y = 0;
      pts[2].x = w/f;
      pts[2].y = h/3;
      pts[3].x = w;
      pts[3].y = h/3;
      pts[4].x = w;
      pts[4].y = h - h/3;
      pts[5].x = w/f;
      pts[5].y = h - h/3;
      pts[6].x = w/f;
      pts[6].y = h;
      break;
  }
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 7, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}


/*
---------------------------------------------------
METHOD
        bfBorderedArrow


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedArrow
//
///////////////////////////////////////////////////////////////////////////
bfBorderedArrow::~bfBorderedArrow()
{
}

bfBorderedArrow::bfBorderedArrow(baseCanvas &canv, Pixel color,
		       int w, int h, Pixel bColor, int bW, const char *orientation, const char *headSize)
: bfFilledArrow(canv, color, w, h, orientation, headSize),
	border(canv, bColor, w, h, bW, orientation, headSize)
{
}


void bfBorderedArrow::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledArrow::paint(bbox, drawable);
  border.paint(bbox, drawable);
}

void bfBorderedArrow::changeOrientation( char c , int rotate)
{
  bfFilledArrow::changeOrientation(c, rotate);
  border.changeOrientation(c, rotate);
}



/*
---------------------------------------------------
METHOD
        bfFilledOctagon


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledOctagon
//
///////////////////////////////////////////////////////////////////////////

bfFilledOctagon::~bfFilledOctagon()
{
}

bfFilledOctagon::bfFilledOctagon(baseCanvas &canv, Pixel color,  int w,
				   int h, Boolean showRelief)
: bfShape(canv, color, w, h, TRUE, showRelief)
{
XPoint pts[8];
  // set the clip mask to the shape, then fill with color
  int w_3 = w/3 - 5;
  int h_3 = h/3 - 5;
  pts[0].x = w_3;
  pts[0].y = 0;
  pts[1].x = w - w_3;
  pts[1].y = 0;
  pts[2].x = w;
  pts[2].y = h_3;
  pts[3].x = w;
  pts[3].y = h - h_3;
  pts[4].x = w - w_3;
  pts[4].y = h;
  pts[5].x = w_3;
  pts[5].y = h;
  pts[6].x = 0;
  pts[6].y = h - h_3;
  pts[7].x = 0;
  pts[7].y = h_3;
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 8, Convex, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  initialize();
}

void
bfFilledOctagon::initialize()
{
XPoint pts[8];
  int w = _width;
  int h = _height;
  int w_3 = _width/3 - 5;
  int h_3 = _height/3 - 5;

  if(_showRelief)
  {
  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;

  	XSetLineAttributes( _canvas.theDisp, baseGC, 1,
		      LineSolid, CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );

	pts[0].x = w-1;
	pts[0].y = h_3;
	pts[1].x = w-1;
	pts[1].y = h - h_3;
	pts[2].x = w - w_3;
	pts[2].y = h-1;
	pts[3].x = w_3-1;
	pts[3].y = h-1;
	pts[4].x = 0;
	pts[4].y = h - h_3;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 5, CoordModeOrigin);

	pts[0].x = w-2;
	pts[0].y = h_3+1;
	pts[1].x = w-2;
	pts[1].y = h - h_3;
	pts[2].x = w - w_3;
	pts[2].y = h-2;
	pts[3].x = w_3-1;
	pts[3].y = h-2;
	pts[4].x = 1;
	pts[4].y = h - h_3;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 5, CoordModeOrigin);

	XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	pts[0].x = 1;
	pts[0].y = h - h_3;
	pts[1].x = 1;
	pts[1].y = h_3;
	pts[2].x = w_3;
	pts[2].y = 1;
	pts[3].x = w - w_3-1;
	pts[3].y = 1;
	pts[4].x = w-1;
	pts[4].y = h_3+1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 5, CoordModeOrigin);

	pts[0].x = 0;
	pts[0].y = h - h_3+1;
	pts[1].x = 0;
	pts[1].y = h_3;
	pts[2].x = w_3;
	pts[2].y = 0;
	pts[3].x = w - w_3-1;
	pts[3].y = 0;
	pts[4].x = w-1;
	pts[4].y = h_3;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 5, CoordModeOrigin);
  }

}

/*
---------------------------------------------------
METHOD
        bfHollowOctagon


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowOctagon
//
///////////////////////////////////////////////////////////////////////////

bfHollowOctagon::~bfHollowOctagon()
{
}


bfHollowOctagon::bfHollowOctagon(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
XPoint pts[8];
  // set the clip mask to the shape, then fill with color
  pts[0].x = w/3;
  pts[0].y = 0;
  pts[1].x = w - w/3;
  pts[1].y = 0;
  pts[2].x = w;
  pts[2].y = h/3;
  pts[3].x = w;
  pts[3].y = h - h/3;
  pts[4].x = w - w/3;
  pts[4].y = h;
  pts[5].x = w/3;
  pts[5].y = h;
  pts[6].x = 0;
  pts[6].y = h - h/3;
  pts[7].x = 0;
  pts[7].y = h/3;

  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 8, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}


/*
---------------------------------------------------
METHOD
        bfBorderedOctagon


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedOctagon
//
///////////////////////////////////////////////////////////////////////////
bfBorderedOctagon::~bfBorderedOctagon()
{
}

bfBorderedOctagon::bfBorderedOctagon(baseCanvas &canv, Pixel color,
				       int w, int h, Pixel bColor,
				       int bW, Boolean showRelief)
: bfFilledOctagon(canv, color, w, h, showRelief),
  border(canv, bColor, w, h, bW)
{
}


void bfBorderedOctagon::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledOctagon::paint(bbox, drawable);
  border.paint(bbox, drawable);
}

/*
---------------------------------------------------
METHOD
        bfFilledBin


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledBin
//
///////////////////////////////////////////////////////////////////////////

bfFilledBin::~bfFilledBin()
{
}

bfFilledBin::bfFilledBin(baseCanvas &canv, Pixel color, int w,
				   int h, Boolean showRelief)
: bfShape(canv, color, w, h, TRUE, showRelief)
{
XPoint pts[8];
  // set the clip mask to the shape, then fill with color
  pts[0].x = 0;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = 0;
  pts[2].x = w - w/4;
  pts[2].y = h;
  pts[3].x = w/4;
  pts[3].y = h;
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 4, Convex, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

  if(_showRelief)
  {
  Pixel topShadowPixel = (Pixel)0;
  Pixel bottomShadowPixel = (Pixel)0;

  	XSetLineAttributes( _canvas.theDisp, baseGC, 1,
		      LineSolid, CapButt, JoinMiter);

	topShadowPixel = gcm->get_color(TOP_SHADOW);
	bottomShadowPixel = gcm->get_color(BOTTOM_SHADOW);

	XSetForeground(_canvas.theDisp, baseGC, bottomShadowPixel );

	pts[0].x = w-1;
	pts[0].y = 1;
	pts[1].x = w - w/4;
	pts[1].y = h-1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w - w/4;
	pts[0].y = h-1;
	pts[1].x = w/4;
	pts[1].y = h-1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	pts[0].x = w-2;
	pts[0].y = 1;
	pts[1].x = w - w/4 -1;
	pts[1].y = h-1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = w - w/4 -2;
	pts[0].y = h-2;
	pts[1].x = w/4;
	pts[1].y = h-2;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	XSetForeground(_canvas.theDisp, baseGC, topShadowPixel );
	pts[0].x = w;
	pts[0].y = 0;
	pts[1].x = 0;
	pts[1].y = 0;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = 0;
	pts[0].y = 0;
	pts[1].x = w/4;
	pts[1].y = h;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);

	pts[0].x = w-1;
	pts[0].y = 1;
	pts[1].x = 1;
	pts[1].y = 1;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
	pts[0].x = 1;
	pts[0].y = 1;
	pts[1].x = w/4 +1;
	pts[1].y = h;
  	XDrawLines( _canvas.theDisp, basePixmap, baseGC, pts, 2, CoordModeOrigin);
  }

}

/*
---------------------------------------------------
METHOD
        bfHollowBin


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowBin
//
///////////////////////////////////////////////////////////////////////////

bfHollowBin::~bfHollowBin()
{
}


bfHollowBin::bfHollowBin(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
XPoint pts[8];
  // set the clip mask to the shape, then fill with color
  pts[0].x = 0;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = 0;
  pts[2].x = w - w/4;
  pts[2].y = h;
  pts[3].x = w/4;
  pts[3].y = h;

  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 4, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}


/*
---------------------------------------------------
METHOD
        bfBorderedBin


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedBin
//
///////////////////////////////////////////////////////////////////////////
bfBorderedBin::~bfBorderedBin()
{
}

bfBorderedBin::bfBorderedBin(baseCanvas &canv, Pixel color,
				       int w, int h, Pixel bColor,
				       int bW, Boolean showRelief)
: bfFilledBin(canv, color, w, h, showRelief),
  border(canv, bColor, w, h, bW)
{
}


void bfBorderedBin::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledBin::paint(bbox, drawable);
  border.paint(bbox, drawable);
}



/*
---------------------------------------------------
METHOD
        bfFilledTriangle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfFilledTriangle
//
///////////////////////////////////////////////////////////////////////////

bfFilledTriangle::~bfFilledTriangle()
{
}

bfFilledTriangle::bfFilledTriangle(baseCanvas &canv, Pixel color, int w, int h)
: bfShape(canv, color, w, h, TRUE)
{
XPoint pts[4];
  // set the clip mask to the shape, then fill with color
  pts[0].x = 0;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = 0;
  pts[2].x = w/2;
  pts[2].y = h;
  XFillPolygon( _canvas.theDisp, clipMask, stencilGC, pts, 3, Convex, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );

}


/*
---------------------------------------------------
METHOD
        bfHollowTriangle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfHollowTriangle
//
///////////////////////////////////////////////////////////////////////////

bfHollowTriangle::~bfHollowTriangle()
{
}


bfHollowTriangle::bfHollowTriangle(baseCanvas &canv, Pixel color,
			   int w, int h, int bW)
: bfShape(canv, color, w, h, TRUE), borderWidth(bW)
{
XPoint pts[4];

  pts[0].x = 0;
  pts[0].y = 0;
  pts[1].x = w;
  pts[1].y = 0;
  pts[2].x = w/2;
  pts[2].y = h;
  XSetLineAttributes( _canvas.theDisp, stencilGC, borderWidth,
		      LineSolid, CapButt, JoinMiter);


  XDrawLines( _canvas.theDisp, clipMask, stencilGC,
		  pts, 3, CoordModeOrigin);

  XSetClipMask( _canvas.theDisp, baseGC, clipMask );


}

/*
---------------------------------------------------
METHOD
        bfBorderedTriangle


DESCRIPTION






UPDATES

---------------------------------------------------
*/
///////////////////////////////////////////////////////////////////////////
//
//                    bfBorderedTriangle
//
///////////////////////////////////////////////////////////////////////////
bfBorderedTriangle::~bfBorderedTriangle()
{
}

bfBorderedTriangle::bfBorderedTriangle(baseCanvas &canv, Pixel color,
			       int w, int h, Pixel bColor, int bW)
: bfFilledTriangle(canv, color, w, h), border(canv, bColor, w, h, bW)
{
}


void bfBorderedTriangle::paint( const baseGraphicBounds &bbox, Window drawable)
{
  bfFilledTriangle::paint(bbox, drawable);
  border.paint(bbox, drawable);
}

