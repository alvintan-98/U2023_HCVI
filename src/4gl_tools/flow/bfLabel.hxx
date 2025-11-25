#ifndef _bflabel
#define _bflabel

/*
---------------------------------------------------
FILE
 	bfLabel.hxx

DESCRIPTION






UPDATES

---------------------------------------------------
*/
//------------------------------------------------------

#include "baseCanvas.hxx"
#include "strBase.hxx"

#define POSITION_CENTER_RELATIVE		1
#define POSITION_TOP_LEFT_CORNER_RELATIVE	2
#define POSITION_X_CENTER_RELATIVE		3
#define POSITION_Y_CENTER_RELATIVE		4
#define POSITION_CENTER_ABSOLUTE		5
#define POSITION_TOP_LEFT_CORNER_ABSOLUTE	6

#define NO_ROTATION				1
#define POS_90_ROTATION				2
#define NEG_90_ROTATION				3
#define POS_180_ROTATION			4
#define MAX_NUMBER_OF_FONTS                     7

typedef struct {
	int x;
	int y;
	int maxLabelWidth;
	Pixel backgroundPixel;
	Pixel foregroundPixel;
	XFontStruct *fontP;
	char *labelString;
	int userData;
	Boolean imageString;
	int zoomIndex;

}LabelData;

class bfLabel : public baseGraphic {

  static bfLabel* menuContextObj;

protected:

  GC	 paintGC;
  GC	 eraseGC;
  int _baseX, _baseY;
  XFontStruct *_fontP;
  Pixel _fgColor;
  Pixel _bgColor;
  int _pos_relative;
  int _offsetX;
  int _offsetY;
  int _userData;
  int _zoomOffset;		// offset from current zoomIndex
  int _gcmColorIndex;
  Boolean _imageString;
  baseGraphic *contextObj;

public:

  ~bfLabel();
  bfLabel(
	baseCanvas&,
	baseGraphic *,
	const LabelData&, int pos = 2);

  bfLabel(baseCanvas&, bfLabel&);

  Type isA() { return LabelType; }

  void  paint();
  void  erase();
  void  setString( const char* );
  void  setFont( XFontStruct *);
  Boolean  drag( int );

  void scale(float);
  void zoom(float);

  baseGraphic* copyTo(baseCanvas &,int,int);
  baseGraphic* saveTo(baseCanvas &);

  //virtual void repairDamage() { };

  Boolean btnEventHandler( baseCanvas&, XEvent& );


  void color( Pixel p);

  void invisible() {
	// this causes a repaintFragileGraphics which causes
	// connector refreshes -leaving ghost lines during zoom
	//canvas().eraseAndRepair(this);
	// this method doesn't
	erase();
   	_invisible = True;
	canvas().repairDamage(this);
		};
  void visible() { _invisible = False; _canvas.paintGraphic(this); }

  char *value() { return _str.value(); };
  Boolean isVisible() { return(!_invisible); }

  void mainMenu( XEvent *);
  void setMenuContextObj( baseGraphic *g  )
  	{ contextObj = g; _pickable = True; }

  void savePosition();

  static void labelMenuCallback( Widget, XtPointer, XmAnyCallbackStruct *);

  void isAttached( Boolean t )
	{  if(t) { _pickable = False;  _trackBbox = False; }
	   else  { _pickable = True;  _trackBbox = True; } }

  int height() { if( _fontP != NULL ) return ( _fontP->max_bounds.ascent + _fontP->max_bounds.descent );
  		 else return 0; };

    static void change_color_text(Widget, XtPointer, XtPointer cbd );
    static void map_color_text( Widget widget, XtPointer, XtPointer);
    static void map_displayed_text(Widget widget, XtPointer, XtPointer);
    static void change_displayed_text(Widget, XtPointer, XtPointer cbd );
    static void change_size_text(Widget, XtPointer, XtPointer cbd );
    static void map_size_text(Widget widget, XtPointer, XtPointer );

    void zoomOffsets(float val) {
	_offsetX = (int)(((float)_offsetX * val) + .5);
	_offsetY = (int)(((float)_offsetY * val) + .5);
	}

    void setOffsets( int x, int y )
        { _offsetX = x; _offsetY = y; };

    void setZoomOffset( int indx )
        { _zoomOffset = indx; };

    int getZoomOffset() { return _zoomOffset; }

    void gcmColorIndex( int val ) { _gcmColorIndex = val; }

    int baseX() { return _baseX; }
    int baseY() { return _baseY; }
    XFontStruct *fontP() { return _fontP; }
    Pixel fgColor() { return _fgColor; }
    Pixel bgColor() { return _bgColor; }
    int pos_relative() { return _pos_relative; }
    int offsetX() { return _offsetX; }
    int offsetY() { return _offsetY; }
    int userData() { return _userData; }
    int zoomOffset() { return _zoomOffset; }
    int gcmColorIndex() { return _gcmColorIndex; }
    Boolean imageString() { return _imageString; }
    int len() { return _len; }

private:

  strBase _str;
  int     _len;
  baseGraphic *parent;
  signed int _widthLimit;

};

#endif
