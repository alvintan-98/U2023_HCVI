/*
------------------------------
   
FILE
        

DESCRIPTION
       
      
     
    
   

UPDATES
  
*/
//
//  this class is a graphic flow node
//
//-------------------------------------

#ifndef _palnode
#define _palnode

#include "bfNode.hxx"


class palNode : public baseGraphic {

	 Pixmap _ev_icon;

	//bfLabel * _label;
	strBase _labelStr;

protected:

    bfShape *_shape;

    
public:

  palNode(
		baseCanvas &,		        // the canvas
		NodeData &
	);

  // Lists of nodes need this so that remove() can be called for them.
  Boolean operator==(const baseGraphic &node) const
          { return (palNode *)&node == this; };


  Type isA() { return PalNodeType; }

  ~palNode();


  void setIcon( Pixmap, int, int);

  void  paint();
  void  erase();
  void  pick();
  Boolean  drag( int );
  Boolean btnEventHandler( baseCanvas&, XEvent& );

  void setBackground( Pixel p ) { if(_shape) _shape->color( p ); };

  void setLabel( char * );

  int height() { return _shape->height(); }
  int width() { return _shape->width(); }

  void select();


private:
  int min( int a, int b ) { return  ( a <= b ? a : b ); }

};

#endif
