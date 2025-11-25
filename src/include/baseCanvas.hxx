/*
-----------------------------------------------------------------------------
FILE
 	baseCanvas.hxx

DESCRIPTION


	A class to manage a collection of baseGraphics
	provides:

		picking
		dragging
		scrolling
		scaling

UPDATES

------------------------------------------------------------------------
*/
#ifndef _baseCanvas
#define _baseCanvas

#include <X11/X.h>
#include "baseGraphic.hxx"
#include "include/LinkedList.hxx"
#include "baseGraphicGroup.hxx"
#include <memory>

#include <Xm/Xm.h>

#include <Xm/DrawingA.h>


#define BTN_DRAG	2
#define PTR_DRAG	4

#define BEGIN_DRAG	1
#define END_DRAG	0
#define DRAG_OK		2

#define WHICH_BUTTON(event) (event).xbutton.button
#define MOUSE_POINT(event) basePoint((event).xbutton.x, (event).xbutton.y)


class baseCanvasIterator {

	baseCanvas *_canv;
	baseGraphic::Type _type;
	int index;

public:
	baseCanvasIterator( baseCanvas *c )
		: _canv(c), _type(baseGraphic::AllTypes), index(0)  {};
	void setType( baseGraphic::Type type ) { _type = type; }
	baseGraphic* operator()();

};

class	baseCanvas : public std::enable_shared_from_this<baseCanvas> {

	friend class baseGraphic;
	friend class baseCanvasIterator;

        LinkedList<baseGraphic> graphics;
        LinkedList<baseGraphic> groups;

	int PickButton;
	int DragButton;
	int DragMode;   	/* BTN_DRAG or PTR_DRAG */
	baseGraphic *DragObj;
	basePoint LastPt;
	Cursor dragCursor;
	baseGraphicBounds _bbox;
	baseGraphicBounds rubberBbox;
	baseGraphicGroup *selectGroup;
 	GC BboxGC;
	int	width_;
	int	height_;
	int	minWidth;
	int	minHeight;
	Boolean _repairing;
	Boolean _active;	// if this canvas is on top (paintable)
	float   _currentScale;
	void (*_groupMenuCallback)(XButtonPressedEvent *, std::shared_ptr<baseCanvas>);
	static baseGraphicGroup *_globalGroup;

public:

	baseCanvas (Widget, Display *, Drawable, Screen *,  int, int, int, int, int);

	virtual ~baseCanvas ();

	Widget parentDrawWin;
	Boolean PaintEnabled;
	Display *theDisp;
	Drawable theDrawable;
	Screen *theScreen;
	int	theDepth;
	GC DragGC;

	Boolean btnEventHandler( XEvent& );
	Boolean keyEventHandler( XEvent& );
	int numGraphics() { return (graphics.isEmpty() ? 0 : graphics.entries()); }

	void addGraphic( baseGraphic *, const basePoint&);
	void deleteGraphic( baseGraphic *g ) { graphics.remove(g); }

	void addGroup( baseGraphicGroup * );
        void removeGroup( baseGraphicGroup *);

	void paintCanvas();
	Boolean paintEnabled() { return PaintEnabled; }
	void setPaintEnabled( Boolean on_off ) { PaintEnabled = on_off; }

	void eraseCanvas();

	baseGraphic *onGraphic( const basePoint& );

	baseGraphic *onNearestGraphicType( int, int, const basePoint& );

	Boolean pickGraphic( const basePoint& );

	void scaleCanvas(float);

	void scrollCanvas( const basePoint& );

	void repairDamage( baseGraphic * );
	void repairCrossingDamage( baseGraphic *, XPoint *, int );

	void refreshCanvas();
	void clearCanvas() { XClearWindow(theDisp,theDrawable); }

	void moveGraphic( baseGraphic *, const basePoint& );

	void paintGraphic( baseGraphic * );
	void refreshGraphic( baseGraphic * );

	void eraseGraphic( baseGraphic * );

	void beginDrag( baseGraphic *, const basePoint& );

	void endDrag( baseGraphic *, const basePoint& );

	void continueDrag( baseGraphic *, const basePoint& );

	void dragDownHandler( baseGraphic *, const basePoint&);

	void dragUpHandler( const basePoint& );

	void refreshGraphicsType( int );

	void refreshFragileGraphics();

	void setWidth(int);
	void setHeight(int);
        int getWidth() { return width_;};
        int getHeight() { return height_;};

	void paintBbox( const baseGraphicBounds & );
	void eraseBbox( const baseGraphicBounds & );
	void beginRubberBbox(const basePoint &);
	void continueRubberBbox(const basePoint &);
	void endRubberBbox(const basePoint &);

	Pixel allocColor(const char *);
	XFontStruct *allocFont(const char *);

	Boolean repairing()
		{ return _repairing; };

	void active(Boolean on_off)
		{_active = on_off; };

	Boolean active() { return _active; };

	Pixel getParentBackground() {
		Pixel v;
		XtVaGetValues(parentDrawWin, XmNbackground, &v, NULL );
		return v;
	}

	void setParentWidth(int width ) {
		XtVaSetValues(parentDrawWin, XmNwidth, width, NULL );
	}

	void setParentHeight(int height ) {
		XtVaSetValues(parentDrawWin, XmNheight, height, NULL );
	}


	void motionHintEventHandler();

	float currentScale() { return _currentScale; }

	void setGroupMenuCallback( void (*proc)(XButtonPressedEvent *, std::shared_ptr<baseCanvas>) )
		{ _groupMenuCallback = proc; }


	void callGroupMenu(XButtonPressedEvent *e, std::shared_ptr<baseCanvas> canv)
	    { (*_groupMenuCallback)(e,canv); }


	baseGraphicGroup *currentSelectGroup() { return selectGroup; }
	void delSelectGroup();

	//void cutFrom(baseGraphicGroup *);
	//void copyFrom(baseGraphicGroup *);
	void pasteFrom(baseCanvas &);

	Boolean selectObj(baseGraphic *, Boolean callSelect = True);

};


#endif
