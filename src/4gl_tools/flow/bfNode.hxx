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

#ifndef _bfnode
#define _bfnode

#include "bfPort.hxx"
#include "4gl/privacy_wrappers/Wrap_EVO_SubFlow.h"

typedef struct
{
  int x;
  int y;
  int width;
  int height;
  int color;
  ShapeType shape;
} NodeData;

class bfNode : public baseGraphic
{
  EVO_FlowNode *_flownode;
  Pixmap _ev_icon;
  LinkedList<bfPort> _inputPorts;
  LinkedList<bfPort> _outputPorts;
  LinkedList<bfLabel> _labels;

  static bfNode* menuContextObj;
  ShapeType _shapeType;
  int my_handle;  // cctest has a handle instead of flownode_momento*

protected:
    bfShape *_shape;
    Constraints *_constraints;

public:

  bfNode( baseCanvas &, flownode_momento *, int, int);
  bfNode( baseCanvas &,  int , int, int, int, int ); // cctest
  bfNode( EVO_FlowNode *, baseCanvas & /* the canvas */, NodeData & );

  // Lists of nodes need this so that remove() can be called for them.
  Boolean operator==(const baseGraphic &node) const
    {
      return (bfNode *)&node == this;
    }

  virtual Type isA() { return NodeType; }

  ~bfNode();

  basePoint position() { return _bbox.minXY(); }

  void savePosition();

  EVO_FlowNode *flownode() { return _flownode; };

  const char *iconName() { return ( "none"); } // hack 7-9-98 VG

  void addPort( PortIOType, int, PortData& );

  baseGraphic* saveTo(baseCanvas &);
  // 145836 MEM removed bfNode's copyTo() - aka Paste - since we don't use it any more

  void connect_ports(); // to connect the exit ports for copy and paste.

  void setIcon( Pixmap, float, int, int);
  void setIcon(Pixmap pm);

  int index() { return _flownode ? _flownode->GetState() : -1; }

  Boolean moveable() { return True; }
  void  paint();
  void  erase();
  void  pick();
  void  scale(float);
  Boolean  drag( int );
  Boolean btnEventHandler( baseCanvas&, XEvent& );

  void select();
  void unselect();

  void connectOutputs();

  void addExitPort(int);
  void deleteExitPort(int n);
  void match_ports_to_object();

  bfPort* inputPort(int n) { return _inputPorts.at(n); };

  void mainMenu( XEvent *);

  static void flownodeMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );
  static void subflowMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );
  static void emptyMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );
  static void binMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );
  static void flownodeSuspendMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );

  static void change_port_number(Widget, XtPointer, XtPointer cbd );
  static void map_port_number(Widget widget, XtPointer, XtPointer);

  void setBackground( Pixel p ) { if(_shape) _shape->color( p ); };

  void updateArcText( int * );

  Constraints *constraints(bfPort&);

  void updateText( int *);
  void refreshText( );

  void autoPlacePorts();

  ShapeType shapeType() { return _shapeType; }
  void safeDestruct() ;


  void InsertTestGroup ( EVO_FlowNode * );  // 138372
  static void cutActionCallback( Widget, XtPointer, XtPointer );  // 138994

  // 2014_03_28 vsargsya 152554
  static void CheckStartPoint(Widget, XtPointer client, XtPointer );

private:
  int min( int a, int b ) { return  ( a <= b ? a : b ); }

};

#endif
