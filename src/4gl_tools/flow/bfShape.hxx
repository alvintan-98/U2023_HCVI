
/*
---------------------------------------------------
FILE
 	bfShape.hxx

DESCRIPTION






UPDATES

---------------------------------------------------
*/

#ifndef _bfshape
#define _bfshape

#include <X11/X.h>
#include <Xm/Xm.h>

#include "strBase.hxx"

class baseGraphicBounds;
class baseCanvas;

// all the shapes we know about, not all of these are implemented.
enum ShapeType {
			FilledBox,
			FilledBox3D,
			FilledRoundBox,
			FilledRoundBox3D,
			HollowBox,
			HollowBox3D,
			HollowRoundBox,
			HollowRoundBox3D,
			BorderedBox,
			BorderedBox3D,
			BorderedRoundBox,
			BorderedRoundBox3D,
			FilledDiamond,
			FilledDiamond3D,
			HollowDiamond,
			HollowDiamond3D,
			BorderedDiamond,
			BorderedDiamond3D,
			FilledTriangle,
			FilledTriangle3D,
			HollowTriangle,
			HollowTriangle3D,
			BorderedTriangle,
			BorderedTriangle3D,
			FilledCircle,
			FilledCircle3D,
			HollowCircle,
			HollowCircle3D,
			BorderedCircle,
			BorderedCircle3D,
			FilledEnvelope,
			FilledEnvelope3D,
			HollowEnvelope,
			HollowEnvelope3D,
			BorderedEnvelope,
			BorderedEnvelope3D,
			FilledArrow,
			FilledArrow3D,
			HollowArrow,
			HollowArrow3D,
			BorderedArrow,
			BorderedArrow3D,
			FilledOctagon,
			FilledOctagon3D,
			HollowOctagon,
			HollowOctagon3D,
			BorderedOctagon,
			BorderedOctagon3D,
			FilledBin,
			FilledBin3D,
			HollowBin,
			HollowBin3D,
			BorderedBin,
			BorderedBin3D
		};


class bfShape {


public:

  static bfShape* makeShape(
	baseCanvas &canv, ShapeType type, Pixel color,
        unsigned int wd, unsigned int ht, Pixel borderColor,
        unsigned int bW );


  virtual ~bfShape();

  virtual ShapeType isA() const = 0;

  virtual ShapeType constraintsType() const = 0;
  void color(Pixel);
  int width() { return _width; }
  int height() { return _height; }
  Pixel color() const { return baseColor; };

  void enableText() { _textEnable = TRUE; }
  void disableText() { _textEnable = FALSE; }


  virtual void paint( const baseGraphicBounds&, Window );
  virtual void erase( const baseGraphicBounds&, Window );

  virtual void changeOrientation( char orient, int ) {_orientation = orient;};

  char orientation() const { return _orientation; };

  void  placePixmap(Pixmap, int, int, int, int);
  void  replacePixmap();
  void  replacePixmap(Pixmap);
  void  placeText(char *, int , int, XFontStruct *, Pixel, int, int );
  void  replaceText();

  void  scale(float);

  virtual XImage *getFilledImage();
  virtual int getImageData( unsigned char * );  // LTXtr14224 Make enVision work in 24 bit color mode.

  virtual int labelXPos() { return 5; };

protected:

  bfShape(baseCanvas &, Pixel, int, int, Boolean, Boolean showRelief = False );

  virtual void reinitialize() {};

  baseCanvas &_canvas;
  int _width, _height;
  Pixel baseColor;
  GC	 baseGC;		// read write private
  GC	 stencilGC;		// readonly shared
  Pixmap basePixmap;
  Pixmap clipMask;
  Boolean useClip;
  Pixmap _icon;
  int    _iconX;
  int	 _iconY;
  int 	 _iconW;
  int	 _iconH;
  strBase _text;
  int	_textX;
  int	_textY;
  Boolean _textEnable;
  GC	_textGC;


  char _orientation;
  Boolean _showRelief;

  //Pixmap borderStencil;

  XImage *tmpImage;
  //XpmAttributes *xpmAttr;


  void RoundBox(
	     baseCanvas &,
	     Drawable ,		/* drawable to draw into */
	     int,
	     int,
	     int,
	     int,
	     int,
	     Boolean,
	     int,
	     GC
	     );


    Boolean readPixmap(const char * );
    int min( int a, int b ) { return  ( a <= b ? a : b ); }
};



class bfFilledBox : public bfShape {

public:
  virtual ~bfFilledBox();
  bfFilledBox(baseCanvas &, Pixel, int, int, Boolean);

  virtual ShapeType isA() const { return FilledBox; }
  virtual ShapeType constraintsType() const { return FilledBox; }

protected:

  virtual void reinitialize() { initialize(); };
  void initialize();
};


class bfFilledRoundBox : public bfShape {

public:
  virtual ~bfFilledRoundBox();
  bfFilledRoundBox(baseCanvas &, Pixel, int, int);

  virtual ShapeType isA() const { return FilledRoundBox; }
  virtual ShapeType constraintsType() const { return FilledRoundBox; }

protected:

};


class bfHollowBox : public bfShape {

public:
  virtual ~bfHollowBox();
  bfHollowBox(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowBox; }
  virtual ShapeType constraintsType() const { return FilledBox; }

protected:

  int borderWidth;
};


class bfHollowRoundBox : public bfShape {

public:
  virtual ~bfHollowRoundBox();
  bfHollowRoundBox(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowRoundBox; }
  virtual ShapeType constraintsType() const { return FilledRoundBox; }

protected:

  int borderWidth;
};



class bfBorderedBox : public bfFilledBox {

public:
  virtual ~bfBorderedBox();
  bfBorderedBox(baseCanvas &, Pixel, int, int, Pixel, int, Boolean );

  virtual ShapeType isA() const { return BorderedBox; }
  virtual ShapeType constraintsType() const { return FilledBox; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowBox border;
};


class bfBorderedRoundBox : public bfFilledRoundBox {

public:
  virtual ~bfBorderedRoundBox();
  bfBorderedRoundBox(baseCanvas &, Pixel, int, int, Pixel, int);

  virtual ShapeType isA() const { return BorderedRoundBox; }
  virtual ShapeType constraintsType() const { return FilledRoundBox; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowRoundBox border;
};

class bfFilledDiamond : public bfShape {

public:
  virtual ~bfFilledDiamond();
  bfFilledDiamond(baseCanvas &, Pixel, int, int, Boolean);

  virtual ShapeType isA() const { return FilledDiamond; }
  virtual ShapeType constraintsType() const { return FilledDiamond; }

protected:

};

class bfHollowDiamond : public bfShape {

public:
  virtual ~bfHollowDiamond();
  bfHollowDiamond(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowDiamond; }
  virtual ShapeType constraintsType() const { return FilledDiamond; }

protected:

  int borderWidth;
};

class bfBorderedDiamond : public bfFilledDiamond {

public:
  virtual ~bfBorderedDiamond();
  bfBorderedDiamond(baseCanvas &, Pixel, int, int, Pixel, int);

  virtual ShapeType isA() const { return BorderedDiamond; }
  virtual ShapeType constraintsType() const { return FilledDiamond; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowDiamond border;
};

class bfFilledTriangle : public bfShape {

public:
  virtual ~bfFilledTriangle();
  bfFilledTriangle(baseCanvas &, Pixel, int, int);

  virtual ShapeType isA() const { return FilledTriangle; }
  virtual ShapeType constraintsType() const { return FilledTriangle; }

protected:

};

class bfHollowTriangle : public bfShape {

public:
  virtual ~bfHollowTriangle();
  bfHollowTriangle(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowTriangle; }
  virtual ShapeType constraintsType() const { return FilledTriangle; }

protected:

  int borderWidth;
};

class bfBorderedTriangle : public bfFilledTriangle {

public:
  virtual ~bfBorderedTriangle();
  bfBorderedTriangle(baseCanvas &, Pixel, int, int, Pixel, int);

  virtual ShapeType isA() const { return BorderedTriangle; }
  virtual ShapeType constraintsType() const { return FilledTriangle; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowTriangle border;
};

class bfFilledCircle : public bfShape {

public:
  virtual ~bfFilledCircle();
  bfFilledCircle(baseCanvas &, Pixel, int, int, Boolean);

  virtual ShapeType isA() const { return FilledCircle; }
  virtual ShapeType constraintsType() const { return FilledCircle; }

  virtual void reinitialize() { initialize(); };
  void initialize();

protected:

};

class bfHollowCircle : public bfShape {

public:
  virtual ~bfHollowCircle();
  bfHollowCircle(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowCircle; }
  virtual ShapeType constraintsType() const { return FilledCircle; }

protected:

  int borderWidth;
};

class bfBorderedCircle : public bfFilledCircle {

public:
  virtual ~bfBorderedCircle();
  bfBorderedCircle(baseCanvas &, Pixel, int, int, Pixel, int);

  virtual ShapeType isA() const { return BorderedCircle; }
  virtual ShapeType constraintsType() const { return FilledCircle; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowCircle border;
};

class bfFilledEnvelope : public bfShape {

public:
  virtual ~bfFilledEnvelope();
  bfFilledEnvelope(baseCanvas &, Pixel, int, int, const char*, Boolean);

  virtual ShapeType isA() const { return FilledEnvelope; }
  virtual ShapeType constraintsType() const { return FilledEnvelope; }

protected:

  virtual void reinitialize() { initialize(); };
  void initialize();
};

class bfHollowEnvelope : public bfShape {

public:
  virtual ~bfHollowEnvelope();
  bfHollowEnvelope(baseCanvas &, Pixel, int, int, int, const char *);

  virtual ShapeType isA() const { return HollowEnvelope; }
  virtual ShapeType constraintsType() const { return FilledEnvelope; }

protected:

  int borderWidth;
};

class bfBorderedEnvelope : public bfFilledEnvelope {

public:
  virtual ~bfBorderedEnvelope();
  bfBorderedEnvelope(baseCanvas &, Pixel, int, int, Pixel, int, const char *, Boolean);

  virtual ShapeType isA() const { return BorderedEnvelope; }
  virtual ShapeType constraintsType() const { return FilledEnvelope; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowEnvelope border;
};

class bfFilledArrow : public bfShape {

public:
  virtual ~bfFilledArrow();
  bfFilledArrow(baseCanvas &, Pixel, int, int, const char *, const char *);

  virtual ShapeType isA() const { return FilledArrow; }
  virtual ShapeType constraintsType() const { return FilledArrow; }

  virtual void changeOrientation( char, int );

protected:
  int factor;

};

class bfHollowArrow : public bfShape {

public:
  virtual ~bfHollowArrow();
  bfHollowArrow(baseCanvas &, Pixel, int, int, int, const char *, const char *);

  virtual ShapeType isA() const { return HollowArrow; }
  virtual ShapeType constraintsType() const { return FilledArrow; }

  virtual void changeOrientation( char, int );

protected:

  int borderWidth;
  int factor;
};

class bfBorderedArrow : public bfFilledArrow {

public:
  virtual ~bfBorderedArrow();
  bfBorderedArrow(baseCanvas &, Pixel, int, int, Pixel, int, const char*, const char *);

  virtual ShapeType isA() const { return BorderedArrow; }
  virtual ShapeType constraintsType() const { return FilledArrow; }

  virtual void paint( const baseGraphicBounds &, Window );

  virtual void changeOrientation( char, int );

protected:

  bfHollowArrow border;
};

class bfFilledOctagon : public bfShape {

public:
  virtual ~bfFilledOctagon();
  bfFilledOctagon(baseCanvas &, Pixel, int, int, Boolean);

  virtual ShapeType isA() const { return FilledOctagon; }
  virtual ShapeType constraintsType() const { return FilledOctagon; }

  virtual void reinitialize() { initialize(); };

  void initialize();

  int labelXPos() { return _width/4; };

protected:

};

class bfHollowOctagon : public bfShape {

public:
  virtual ~bfHollowOctagon();
  bfHollowOctagon(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowOctagon; }
  virtual ShapeType constraintsType() const { return FilledOctagon; }

protected:

  int borderWidth;
};

class bfBorderedOctagon : public bfFilledOctagon {

public:
  virtual ~bfBorderedOctagon();
  bfBorderedOctagon(baseCanvas &, Pixel, int, int, Pixel, int, Boolean);

  virtual ShapeType isA() const { return BorderedOctagon; }
  virtual ShapeType constraintsType() const { return FilledOctagon; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowOctagon border;
};

class bfFilledBin : public bfShape {

public:
  virtual ~bfFilledBin();
  bfFilledBin(baseCanvas &, Pixel, int, int, Boolean);

  virtual ShapeType isA() const { return FilledBin; }
  virtual ShapeType constraintsType() const { return FilledBin; }

  int labelXPos() { return 10; };

protected:

};

class bfHollowBin : public bfShape {

public:
  virtual ~bfHollowBin();
  bfHollowBin(baseCanvas &, Pixel, int, int, int);

  virtual ShapeType isA() const { return HollowBin; }
  virtual ShapeType constraintsType() const { return FilledBin; }

protected:

  int borderWidth;
};

class bfBorderedBin : public bfFilledBin {

public:
  virtual ~bfBorderedBin();
  bfBorderedBin(baseCanvas &, Pixel, int, int, Pixel, int, Boolean);

  virtual ShapeType isA() const { return BorderedBin; }
  virtual ShapeType constraintsType() const { return FilledBin; }

  virtual void paint( const baseGraphicBounds &, Window );

protected:

  bfHollowBin border;
};
#endif

