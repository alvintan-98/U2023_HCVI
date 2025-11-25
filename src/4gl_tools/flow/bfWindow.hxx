
/*
--------------------------------------------------------

FILE
 	bfWindow.hxx

DESCRIPTION


	This is the top level event handler for bf




UPDATES

--------------------------------------------------------
*/
#ifndef _bfWINDOW__
#define _bfWINDOW__

#include "tool_globals.hxx"
#include "include/primitives.h"
#include "include/UTL_UTest.h"
#include "include/evm_multimenu.hxx"
#include "include/evm_menu.hxx"
#include "include/coord.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/motif_common.hxx"
#include "include/common_code.hxx"
#include "include/ev_motif_common.hxx"
#include "include/bgo_base.hxx"
#include "include/expr.hxx"
#include "include/symtab.hxx"
#include "include/l_list.hxx"
#include "include/fm_tool_help.h"
#include "include/Spec.hxx"
#include "include/gcm_enh.hxx"
#include "include/char_list.hxx"
#include "include/bgo_types.hxx"
#include "include/matrix_frame.hxx"
#include "include/tr_typedefs.h"
#include "include/ProgRes.hxx"
#include "include/VMemString.hxx"
#include "include/GhostExec.hxx"
#include "include/char_list_xt.hxx"
#include "include/cosu.hxx"
#include "evxa/ProgramControl.hxx"
#include "4gl_tools/flow/globalWid.hxx"
#include "include/EVO_CTest.hxx"
#include "include/statement_id.h"
#include "Xm/Xm.h"
#include "Xm/DrawingA.h"
#include "baseCanvas.hxx"
#include "bfNode.hxx"
#include "LinkedList.hxx"
#include "constraints.hxx"

// SPR 136036
enum UpdateMode { Update_Off, Update_Once, Update_On };

#include <string>

class bfNode;

// scale macro
#define SCALED_INT(x) ((int)(((float)x * graphicsObj->canvas()->currentScale()) + .5))
#define UNSCALED_INT(x) ((int)((((float)x + .5 )/ graphicsObj->canvas()->currentScale())))

// maps flownode state numbers to bfNodes
// loaded when the bfNodes are created in a canvas

typedef struct
{
  bfNode *node;
} IndexTable;

static struct {
  float zoomFactor;
  int   fontIndex;
} zoomTable[] = {
  { .2 , FONT_6pt  },
  { .4 , FONT_6pt  },
  { .6 , FONT_6pt  },
  { .8 , FONT_8pt  },
  { 1.0, FONT_10pt },
  { 1.2, FONT_12pt },
  { 1.4, FONT_14pt },
  { 1.6, FONT_18pt },
  { 1.8, FONT_24pt },
  { 2.0, FONT_34pt }
};

#define MAX_SCALE_VALUES 9
#define INITIAL_SCALE	4		// 1:1

extern Gcm *gcm;

//-----------------------------------------------------------------------------

class bfWindow
{
  int my_free_indexTable;   // Is the index table used ? 1=yes, 0=no. Why?
  IndexTable *_indexTable;  // the table of flownodes
  int _indexTableSize;      // size of the table

  std::shared_ptr<baseCanvas> _topCanvas;
  std::shared_ptr<baseCanvas> _bufferCanvas;
  LinkedList<Constraints> _constraints;
  LinkedList<flownode_momento> _nodeBuffer;  // old school cut/copy/paste

  Widget bfDrawWin;
  int _scale;
  int _connectionType;
  void clear_indexTable( void );
  signed int local_transaction;

  Widget m_popUpShell; // tooltip popup shell
  Widget m_tipLabel;  // tooltip label
  int m_pop_duration; // how long we show the tooltip
  std::string m_tipString; // string to show in tip, may have CRs to add lines
  XtIntervalId m_HideTimerdb; // timerid to hide tip

public:
  bfWindow(const bfWindow& );
  virtual ~bfWindow();

  bfWindow(Widget );

  Widget drawWin() { return bfDrawWin; };

  void clearTopCanvas();
  void clearBufferCanvas();
  void createBufferCanvas();
  std::shared_ptr<baseCanvas> bufferCanvas() { return _bufferCanvas;};

  void popupBackgroundMenu(XButtonPressedEvent *);

  void setInputCallback ()
    {
      XtAddCallback(bfDrawWin, XmNinputCallback, (XtCallbackProc)bfWindowInputHandler, (XtPointer)this );
    }
  void setMotionCallback ()
    {
      XtAddEventHandler( bfDrawWin, PointerMotionHintMask | ButtonMotionMask,
			 True, (XtEventHandler)bfWindowMotionHandler, (XtPointer)this );
    }
  void setExposeCallback ()
    {
      XtAddCallback(bfDrawWin, XmNexposeCallback, (XtCallbackProc)bfWindowExposeHandler, (XtPointer)this );
    }
  void setResizeCallback ()
    {
      XtAddCallback(bfDrawWin, XmNresizeCallback, (XtCallbackProc)bfWindowResizeHandler, (XtPointer)this );
    }

  void addNode( int );

  // set the current canvas and return it
  std::shared_ptr<baseCanvas> canvas( std::shared_ptr<baseCanvas> canv );

  // return the current canvas
  std::shared_ptr<baseCanvas> canvas() { return _topCanvas; };

  void indexTable( EVO_SubFlow *, IndexTable *&tab, int& size);
  void indexTable( PrivacyWrapper<EVO_SubFlow> );
  IndexTable *indexTable() { return _indexTable; };
  void addNodeToIndexTable( int index, bfNode *node );
  bfNode *getNodeFromIndex( int index );
  signed int get_trans_count() { return local_transaction; }  // return last local_transaction
  void set_trans_count( signed int count ){ local_transaction = count; }

  Pixel backgroundPixel()
    { return gcm->get_color(FT_GRAPHICS_BACKGROUND); }
  //Pixel ret;
  //XtVaGetValues(bfDrawWin,XmNbackground, &ret, NULL );
  //return ret; }

  void autoRoute();

  // simple constraints object cache
  Constraints * getConstraintObj(bfShape &shape, int width, int height );

  // zoom the top canvas
  void zoomOut()
    {
      if(_scale)
	{
	  _scale--;
	  canvas()->scaleCanvas(zoomTable[_scale].zoomFactor);
	}
    };
  void zoomIn()
    {
      if(_scale + 1 < MAX_SCALE_VALUES) //AA. SPR 139153
	{
	  _scale++;
	  canvas()->scaleCanvas(zoomTable[_scale].zoomFactor);
	}
    };
  void autoFit();

  int getFontIndexFromZoomIndex(int zoomIndex)
    {
      if(zoomIndex < 0) zoomIndex = 0;
      else if(zoomIndex > MAX_SCALE_VALUES) zoomIndex = MAX_SCALE_VALUES;
      return zoomTable[zoomIndex].fontIndex;
    }

  int zoomFontIndex(int v);

  void setScaleSize(double size);

  void setConnectionType(int conn)
    {
      _connectionType = conn;
    }

  int getConnectionType() { return _connectionType; }
  int  currentScale() { return _scale; }

  static void popupGroupMenu(XButtonPressedEvent *event, std::shared_ptr<baseCanvas>);
  static void groupSelectMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );
  static void flownodeUnisonNewNodeMenuCallback( Widget, XtPointer client_data, XmAnyCallbackStruct * );

  // our event handlers
  static XtCallbackProc bfWindowInputHandler(
					     Widget ,
					     XtPointer,
					     XmDrawingAreaCallbackStruct *
					     );

  static XtEventHandler bfWindowMotionHandler(
					      Widget ,
					      caddr_t,
					      XEvent *
					      );

  static XtCallbackProc bfWindowExposeHandler(
					      Widget ,
					      XtPointer,
					      XmDrawingAreaCallbackStruct *
					      );

  static XtCallbackProc bfWindowResizeHandler(
					      Widget ,
					      caddr_t,
					      XEvent *
					      );


  void postToolTip ( const std::string &str, int xx, int yy ); //set and forget tooltip 131274
  static void hideTooltip(XtPointer, XtIntervalId *);  // auto hide tooltip
  Widget getTooltipShell() const { return m_popUpShell; } // to hide the tooltip
  void cancelTooltip(); // general cancel

  static void cutActionCallback( Widget, XtPointer, XtPointer );  // 138994

  static void MoveActionCallback( Widget, XtPointer, XtPointer );  // 2014_03_28 vsargsya 152554

  static void CheckGroupStartPoint(Widget, XtPointer client, XtPointer ); // 2014_03_28 vsargsya 152554

private:
  bfWindow& operator= (const bfWindow& );

};

#endif //_bfWINDOW__
