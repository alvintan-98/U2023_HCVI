/*
---------------------------------------------------
FILE
 	bfPort.hxx

DESCRIPTION






UPDATES

---------------------------------------------------
*/

#ifndef _bfport
#define _bfport

#include <math.h>


//#include "tool_globals.hxx"
#include "bfShape.hxx"
#include "bfLabel.hxx"

#ifndef PI      /* may be found in <math.h> */
# define PI (3.14159265358979323846)
#endif

/* 97656 AE 110807 - a little extra room for GUI grabability */
#define PORT_BORDER 50

#define PORT_WIDTH	18
#define PORT_HEIGHT	18
#define RADIANS   (1.0 / (360.0 / (2.0 * PI)))

enum PortIOType { Input, Output };

typedef struct {
	ShapeType 	shape;
	unsigned int	width;
	unsigned int	height;
	Pixel		color;
	Pixel		borderColor;
	unsigned int	borderWidth;
	int		angle;
	LabelData	label;
	int		maxConnections;
}PortData;

class bfConnector;
class bfShape;
class bfNode;
class Constraints;

class bfPort : public baseGraphic {



protected:

    PortIOType _type;
    bfShape *_shape;
    basePoint initialPosition;
    bfNode *_parentNode;
    bfLabel *_label;
    Boolean _endRotate;
    int _portNumber;
    Pixel _defaultColor;
    int _currentAngle;
    ShapeType _shapeType;

    Constraints *_constraints;
    signed int maxConnectors;
    LinkedList<bfConnector> _connectors;
    basePoint	_currentPos;		// current constrained position
    Boolean _showText;

public:

  ~bfPort();

  bfPort( baseCanvas &, bfNode *, int, const PortData &, PortIOType);

  void color(Pixel newColor);

  Boolean moveable() { return True; }

  void resetColor() { color(_defaultColor); }

  bfConnector *connector(int n) { return (_connectors.isEmpty() ? NULL  : _connectors.at(n)); }
  int connectors() { return _connectors.entries(); };

  bfNode* parentNode() const { return _parentNode; }

  PortIOType portIOType() const { return _type; }

  Boolean isInput() { return _type == Input; }

  basePoint connectPt();

  void setPosition(signed int);

  void savePosition();

  Boolean connectionIsValid(bfPort& )  { return True; }

  int portNumber() const { return _portNumber; };

  Type isA() { return PortType; }

  void  paint();
  void  erase();
  void  scale(float);
  Boolean  drag( int );
  basePoint drag_constrain( const basePoint& );

  Boolean btnEventHandler( baseCanvas&, XEvent& );

  baseGraphicBounds* bezierPts( basePoint );
  baseGraphicBounds* directPts();

  // These are not a simple accessors so I decided to name them with "get"
  // and "add" to help make that clear.
  // getConnector disconnects the first _connector in the list and returns it.
  // addConnector adds the given connector if more connectorconnector are allowed on this port,
  // otherwise the given connector is deleted.
  bfConnector* getConnector();
  void addConnector(bfConnector*, Boolean updateServer = TRUE);
  void removeConnector(bfConnector*);
  void restoreConnector( bfPort& );

  void connect(const bfPort&, Boolean updateServer = TRUE);
  void disconnect(const bfPort&);

  // Makes a connection to the given port - differs from connect in that
  // connect is called only to do the last step resulting from creating
  // or moving an connector in the user interface. This does all the steps
  // necessary to create and connect the connector without the user interface
  // interaction.
  void makeConnection(bfPort&);

  void addMenu( const char *, char **, unsigned int );
  void delMenu( );

  void flipX();
  void flipY();
  char orientation();
  char inverseOrientation();

  void addLabel( const LabelData &);

  void changeOrientation( char, char );

  double anglePosition(const basePoint& );

  basePoint getPointPosition( int );

  void dropConnections();

  // The _connections list needs this so that remove() can be called for it.
  Boolean operator==(const baseGraphic &port) const
           { return (bfPort *)&port == this; };

  void multiTrace( int, int );

  void updateArcText( int *);
  void refreshArcText( );

  void enableText();
  void disableText();

  ShapeType shapeType() { return _shapeType; }

private:

//  int max( int a, int b ) { return  ( a >= b ? a : b ); }
//  int min( int a, int b ) { return  ( a <= b ? a : b ); }

  void initialize();
  basePoint xyPosition( int );

    signed int _controlPointExtension;
    Boolean _controlPointAngled;
};


#endif
