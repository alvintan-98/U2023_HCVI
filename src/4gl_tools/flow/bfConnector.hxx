   
/*
---------------------------------------------------
FILE
 	bfConnector.hxx       

DESCRIPTION
       
      
  class for graphical bezier connectors
     
    
   

UPDATES
  
---------------------------------------------------
*/

#ifndef _bfConnector
#define _bfConnector

#include "bfLabel.hxx"
#include <vector>

#define BEZIER_PTS	32

class bfPort;

enum LineStyle {
	LineNormal = 1,
	LineDouble,
	LineTriple,
	LineQuad
};

class bfConnector : public baseGraphic {

static bfConnector *menuContextObj;


protected:

  	GC	 paintGC;
  	GC	 eraseGC;
  	baseGraphicBounds bounds;
  	Pixel arcColor;
  	Pixel backgroundColor;
  	bfPort *sourcePort;
  	bfPort *sinkPort;
  	XPoint conn[5][BEZIER_PTS +1];		/* hold our current points */
	int _lineWidth;
	LinkedList<bfLabel> _labels;
	LineStyle _connectorStyle;
        int _siteCounts; // number of sites that travsersed this arc 131274
        int _siteMax; //max number of sites for arc 131274
        std::vector <int>_sites; // array of traversed sites

public:

  ~bfConnector();
  bfConnector( baseCanvas&, bfPort *, const basePoint &);

  // Lists of bfConnectors need operator== this so that remove() can be called for
  // them. baseGraphic::operator== does the job.

  Type isA() { return ArcType; } 

  void  refresh();
  void  paint();
  void  erase();
  Boolean  drag( int );

  void repairDamage(); 

  //  When the arc is being dragged, it becomes the DragObj in the
  // canvas and that is the btn handler the canvas will call when the
  // the button is released.
  Boolean btnEventHandler( baseCanvas&, XEvent& );

  bfPort& port();

  void scaleFragile(float);

  bfPort *outputPort() { return sourcePort; };

  bfPort *inputPort() { return sinkPort; };
  
  void connect(bfPort&, Boolean updateServer = TRUE);
  void disconnect(bfPort&);

  void disconnect();

  void saveUnder() {};

  void restoreUnder();

  void mainMenu( XEvent *);

  void color( Pixel newColor, LineStyle style );
  void resetColor() { color(arcColor, LineNormal); }

  static void connectorMenuCallback( Widget, XtPointer, XtPointer );
  static void map_action_expression(Widget, XtPointer, XtPointer);
  static void change_action_expression(Widget, XtPointer, XtPointer );

  void updateText( int* );
  void refreshText( );

  int getSiteCount () const { return _siteCounts; } // 131274
  int getSiteMax () const { return _siteMax; }
  void setSiteCounts ( int num, int smax ) { _siteCounts = num; _siteMax = smax; }
  int getLineWidth();
  void pushSite ( int );  // traversed sites 131274
  int numSites();
  int getPushSite( int );
  void clearPushSites(); 

private:

  baseGraphicBounds* mousePts(basePoint);

  void draw_direct_arc( XPoint *, basePoint, basePoint );

  void draw_bezier_arc( XPoint *,
	basePoint, 
	basePoint, 
	basePoint, 
	basePoint );

void four_points_to_bezier(XPoint *,
	basePoint, 
	basePoint, 
	basePoint, 
	basePoint );


};

#endif
