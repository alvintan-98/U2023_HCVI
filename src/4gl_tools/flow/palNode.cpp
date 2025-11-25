
/*
---------------------------------------------------
FILE
        palNode.cxx

DESCRIPTION






UPDATES

---------------------------------------------------
*/
//-------------------------------------------------
#define ICON_WH 48



#include "palNode.hxx"
#include "include/pm_cache.hxx"
#include "palWindow.hxx"

extern pm_cache *pmcache; // 7-9-98 evo_icon replacement VG
extern Gcm *gcm;
extern palWindow* graphicsObj;
extern ev_type getFlowNodeExecType( EVO_FlowNode *flownode );
extern void watch_cursor();
extern void apply_flownode_text_changes();
extern void change_start_node_colors ( int new_state  );
void manage_exitexpr();
extern void manage_nodecal();
extern int text_toggles[];
extern void match_ports_to_object ( EVO_FlowNode *flownode );
void change_suspend_flownode_context(); // 3-21-95 VG
extern void manage_portNumberBox();
extern EV_Comm *bin_comm;

extern ev_SiteNumber siteNumber;
extern void reset_known_flownode (); // caching mechanism 6-9-95 VG
extern void set_known_flownode (palNode *); // caching mechanism 6-9-95 VG
extern double get_angle ( int centeriod_x, int centeriod_y, int target_x, int target_y ); // 3-3-95 VG
extern void put_object_cursor();
extern int inserting_object;

extern ev_type LastEvType;


/*
---------------------------------------------------
METHOD
        palNode::palNode


DESCRIPTION






UPDATES

---------------------------------------------------
*/

palNode::palNode( baseCanvas& canv, NodeData& nodeData)
:  baseGraphic(canv), _ev_icon(None)//, _label(0)
{
  // make our specific shape
  _shape = bfShape::makeShape(_canvas, nodeData.shape, nodeData.color, nodeData.width, nodeData.height, 0, 2 );
  if(_shape)
  {
      // make our specific bbox
      _bbox =
        baseGraphicBounds(basePoint(0,0),
		    basePoint((int)(_shape->width()), (int)(_shape->height())));

      // Tell the base class to create a group for this node (createGroup puts
      // "this" in the group).
      createGroup(PRIMARY);
      _canvas.addGraphic(this, basePoint(nodeData.x,nodeData.y));
  }


}


/*
---------------------------------------------------
METHOD
        palNode::~palNode


DESCRIPTION






UPDATES

---------------------------------------------------
*/
palNode::~palNode()
{

	group()->erase();
   //_canvas.eraseGraphic(this);

   // Disable the group so that _canvas removal of its object doesn't try
   // to do an erase.
   group()->disable();

   //delete _label;

   // tell the shape to delete
   delete _shape;

   _active = FALSE;
}



//---------------------------------------------------------------------


/*
---------------------------------------------------
METHOD
        palNode::paint


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
palNode::paint()
{
  _shape -> paint( _bbox, _canvas.theDrawable );
}


/*
---------------------------------------------------
METHOD
        palNode::erase


DESCRIPTION






UPDATES

---------------------------------------------------
*/
void
palNode::erase()
{
  _shape -> erase( _bbox, _canvas.theDrawable);
}


/*
---------------------------------------------------
METHOD
        palNode::drag


DESCRIPTION






UPDATES

---------------------------------------------------
*/
Boolean
palNode::drag( int mode )
{
Boolean status = FALSE;

    switch ( mode )
    {
    case DRAG_OK:
        status = False;
	break;
    case BEGIN_DRAG:
	break;
    case END_DRAG:
	break;
    }

  return status;
}


/*
---------------------------------------------------
METHOD
        palNode::btnEventHandler


DESCRIPTION






UPDATES

---------------------------------------------------
*/
// button event handler
//  set up for button1 -> pick
//             button2 -> drag
//	       button3 -> menu
Boolean
palNode::btnEventHandler( baseCanvas&, XEvent& ev )
{
Boolean ret = TRUE;
XEvent *e = &ev;
XButtonEvent *event = (XButtonEvent *)e;

    if( event->type == ButtonPress )
    {
	switch ( WHICH_BUTTON(ev))
	{
	case Button1:
	    ret = False;
	    break;
	case Button2:
	    ret = False;
	    break;
	case Button3:
	    ret = False;
	    break;
	}
    }
    else if( event->type == ButtonRelease )
    {
	switch ( WHICH_BUTTON(ev))
	{
	case Button1:
	    ret = FALSE;
	    break;
	case Button2:
	    ret = False;
	    break;
	case Button3:
	    ret = FALSE;
	    break;
	}
    }
    return ret;
}

void
palNode::pick()
{
}

void
palNode::setIcon( Pixmap icon, int x, int y )
{
	_ev_icon = icon;
	if(_ev_icon != None )
	    _shape->placePixmap(  _ev_icon,
	    	x,y,ICON_WH, ICON_WH );
	else
	    std::cerr << "ICON not loaded" << std::endl;
}


//////////////////////////////////////////////////////////////////
//
// changes the text in a flownode and changes port text visibility
//
//////////////////////////////////////////////////////////////////
void
palNode::setLabel (char *text )
{
    font_resource *fnx = NULL;
    fnx = gcm->get_font_resource( FONT_10pt );    // new access methods

    int labelX = 5;
    int labelY = 5;
    _labelStr = text;

    if(_ev_icon != None) labelY += ICON_WH + 4;
    labelX = _shape->labelXPos();

    /*  use a tatoo instead...
    LabelData labelData;
    labelData.x = labelX;
    labelData.y = labelY;
    labelData.maxLabelWidth = width() -10;   // clip !!!
    labelData.backgroundPixel = 0;
    labelData.foregroundPixel = gcm->get_color(ICON_TEXT_COLOR);
    labelData.fontP = fnx->GetFont();
    labelData.labelString = text;
    labelData.userData = False;
    labelData.imageString = False;

	// waste all our current labels
    delete _label;

    bfLabel *l = new bfLabel(canvas(), this, labelData, POSITION_TOP_LEFT_CORNER_RELATIVE );
    _label = l;
    canvas().paintGraphic(l);
    */


    _shape->placeText(_labelStr.value(), labelX, labelY, fnx->GetFont(), gcm->get_color(ICON_TEXT_COLOR),width() -10, POSITION_TOP_LEFT_CORNER_RELATIVE);
}


void
palNode::select()
{
        set_motif_text( iconNameText, paletteFlavorForm->GetSelection(_labelStr.value()) );
	inserting_object = True;
	put_object_cursor();
}
