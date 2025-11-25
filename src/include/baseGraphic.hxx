   
/*
-----------------------------------------------------------------------------
FILE
        
	baseGraphic.hxx

DESCRIPTION
       
      
	A class for independant graphic objects
     
    
   

UPDATES
  
-----------------------------------------------------------------------
*/

#ifndef _baseGraphic
#define _baseGraphic

#include <X11/X.h>

#include <X11/Intrinsic.h>
#include "baseGeom.hxx"

#include <mtplib/ev_iostream.hxx>


class baseGraphicGroup;
class baseCanvas;


class	baseGraphic {

	friend class baseCanvas;


private:
        // keep group control here in the base class. Subclasses
        // should call createGroup to create it and group() to access it.
	baseGraphicGroup *_group;
	
protected:

        baseGraphicBounds _bbox;
	Boolean _active;
	Boolean _pickable;
	Boolean _trackBbox;
 	Boolean _fragile;
	Boolean _invisible;
	Boolean _selected;
	baseCanvas& _canvas;
	// this establishes paint dependencies
	// 0 - none, 1 - 1 level, 2 - 2 levels etc
	//int	_dependencyLevel;

	// this points to a real pixmap only when we are dragging
	Pixmap	dragBackingStore;

	// this is true only when we are being dragged
	Boolean _dragging;

	void createGroup( int );
  
public:

	enum Type { AllTypes, NodeType, PortType, ArcType, IconType, GroupType, LabelType, PalNodeType };
  
	baseGraphicBounds &bbox() { return _bbox; }


	baseGraphic ( baseCanvas& canv );

	baseGraphic ( baseGraphic& g );

	virtual	~baseGraphic ();

	virtual Type isA()  = 0;

	Boolean fragile() { return _fragile; };
	Boolean pickable() { return _pickable; };
	Boolean trackBbox() { return _trackBbox; };
	Boolean dragging() { return _dragging; };
	Boolean active() { return _active; };
	Boolean invisible() { return _invisible; };
	Boolean selected() { return _selected; };

	virtual void trackBbox( Boolean state ) { _trackBbox = state; }

	virtual void refresh();

	virtual void paint()  = 0;

	virtual void erase()  = 0;

	virtual void saveUnder(); 

	virtual void restoreUnder();

	virtual void repairDamage();

	virtual void pick() {};

	virtual baseGraphic* saveTo(baseCanvas &) {return NULL;};
	virtual baseGraphic* copyTo(baseCanvas &,int,int) {return NULL;};
        virtual void connect_ports();

	virtual void select() { _selected = True; }

	virtual void unselect() { _selected = False; }

	virtual void scale(float) {};
	virtual void scaleFragile(float) {};

	virtual Boolean btnEventHandler( baseCanvas&, XEvent& );
	virtual Boolean keyEventHandler( baseCanvas&, XEvent& );

	virtual Boolean drag( int );

	virtual basePoint drag_constrain( const basePoint& delta) 
			{ _bbox += delta; return delta; }

	virtual void drag_unconstrain( const basePoint& delta) 
			{ _bbox += delta; }

	virtual baseGraphicGroup *group();
  
        // want to control this by only allowing the baseGraphic 
        // to create its group - see protected function createGroup.
        //virtual void group( baseGraphicGroup *grp );

        virtual void addToGroup( baseGraphic * );
        virtual void removeFromGroup( baseGraphic *);
	virtual void removeFromCanvas();

	virtual void disable() { _active = FALSE; }
	virtual void enable() { _active = TRUE; }

        // Added for removal of items from a rogue wave list
        virtual Boolean operator==(const baseGraphic &item) const
               { return this == &item; }

	baseCanvas& canvas() { return _canvas; };

	virtual void safeDestruct() { delete this; }

};

extern std::ostream& operator<<(std::ostream&, baseGraphic::Type);

#endif
