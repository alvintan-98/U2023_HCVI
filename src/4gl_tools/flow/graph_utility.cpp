////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// loox and enVision integration.

#ifndef EVO_ICON_HXX              // NEW! IMPROVED! color pixmap 10-30-90 VG
#endif
#include "bfWindow.hxx"
#include "bfConnector.hxx"
#include "include/pm_cache.hxx"


static const char *fn_dictionary[] =  // 2-22-95 VG
{
   "backgroundText",
   "emptyFlowNode",
   "emptyTest",
   "emptySubFlow",
   "emptyBin",
   "emptyC++Test",
   "emptyConcurrentTest",
   "emptyUTest",
   NULL
};

extern pm_cache *pmcache; // 7-9-98 evo_icon replacement VG
extern bfWindow* graphicsObj;
extern int TypeAutoLink;   /*Type of automatic Link*/
extern Gcm *gcm;
extern ev_SiteNumber siteNumber;  // 2-22-95 VG

int get_selected_entry_point(); // 1-4-94 VG
void map_subflow_list ( EVO_Flow *flow );
EVO_Flow *obtain_flow();  // get or create the current flow
EVO_SubFlow *get_selected_subflow();
int any_arcs_selected(); // 2-3-95 VG
int get_local_flash (); // 6-16-95 VG

// SPR152146, tasatrya, 2/27/2014
extern bool g_selectNodeAfterPaste;
extern std::vector<bfLabel*> copiedLabels;
extern std::vector<int> Array_sm_key;

#define PRINT_AREA_NAME "__print__area__"
#define SPACE 20
#define WIDTH_PTS 560 // 792
#define HEIGHT_PTS 680 // 612

//typedef int (*MyPrintMethodType)( FILE*, XaVElem );
static int (*StdPrintMethod)();


#if 0
void SetPrintArea( XaVGraph g, int x, int y, int width, int height )
{
    XaVObject obj;
    XaVElem elem;
    int xw,xh;

    XaVRecordRegions(False);
    // create the lines on the main map page
    xw = 0;
    while ( xw < width )
    {
        obj = XaVCreateObjLine(g, xw, y, xw, height);
        elem = XaVFirstElement(obj);
        XaVSetValue( elem, XaNforeground, gcm->get_color(GCM_BLACK), FALSE ); // colorize
        XaVSetValue( elem, XaNlineStyle, XA_LINE_DASHED, FALSE );
        XaVSetValue( elem, XaNname, PRINT_AREA_NAME, False);
        XaVRaiseObject(obj, False);
        xw+=WIDTH_PTS;
    }
    xh = 0;
    while ( xh < height )
    {
        obj = XaVCreateObjLine(g, x, xh, width, xh );
        elem = XaVFirstElement(obj);
        XaVSetValue( elem, XaNforeground, gcm->get_color(GCM_BLACK), FALSE ); // colorize
        XaVSetValue( elem, XaNlineStyle, XA_LINE_DASHED, FALSE );
        XaVSetValue( elem, XaNname, PRINT_AREA_NAME, False);
        XaVRaiseObject(obj, False);
        xh+=HEIGHT_PTS;
    }
    XaVRecordRegions(True);
}

////////////////////////////////////////////////////////////////
//  Destroys the all the line objects created in SetPrintArea
////////////////////////////////////////////////////////////////
void CleanPrintArea( XaVGraph g )
{
    XaVObject obj;     // remove the lines on the main map page

    XaVRecordRegions(False);
    while ( obj = XaVGetObjectFromName( g, PRINT_AREA_NAME) )
    {
        XaVDestroyObject(obj, False);
    }
    XaVRecordRegions(True);
}
#endif


//////////////////////////////////////////////////////////////////
//  get the old, but fast photos for loox bitmap replacements
//  dumping the contents of objects
//////////////////////////////////////////////////////////////////
Pixmap ft_find_icon(const char *name, const char *path )  // from old flowtool 3-16-95 VG
{
    int index = pmcache->find_name(name);
    if (index >= 0)
        return pmcache->get_pm_at (index);
    else if (pmcache->load_file(name, -1, path) == 0)
        return pmcache->get_pm(name);
    return None;
}

const char *get_fn_dictionary ( int entry )  // in loox_utility.cxx  2-22-95 VG
{
    if ((entry >= 0) && (entry < sizeof(fn_dictionary)/sizeof(fn_dictionary[0])))
        return fn_dictionary[entry];
    return NULL;
}

//////////////////////////////////////////////////////////////////
//
//  returns flownodes exec object's type or EV_NOTHING if none or null.
//
//////////////////////////////////////////////////////////////////
ev_type getFlowNodeExecType( EVO_FlowNode *flownode )  // 1-28-95 VG
{
    if ( flownode == NULL ) return EV_NOTHING;
    SharedMemory::lock shmLock;
    if ( flownode->GetExecuteObj() == NULL ) return EV_NOTHING;
    return ( flownode->GetExecuteObj()->GetType() );
}


//////////////////////////////////////////////////////////////////
//
// computes a relative angle to a point from an object
// Solution provided by Katie Scott,  katie@yeti.Stanford.EDU
// 3-3-95 VG
//
//////////////////////////////////////////////////////////////////

double get_angle ( int centeriod_x, int centeriod_y, int target_x, int target_y ) // 3-3-95 VG
{
   double xs = target_x - centeriod_x;
   double ys = target_y - centeriod_y;
   if ( xs == 0.0 ) xs = 0.0000001;  // get around division by zero bugs !!! 3-5-95 VG
   if ( ys == 0.0 ) ys = 0.0000001;
   double rads = atan ( ys / xs );
   double degrees = 90.0 + ( rads * ( 180.0 / M_PI ) );
   if ( target_x < centeriod_x )  degrees += 180.0;
   return degrees;
}

#define DEG_SPREAD 8

//////////////////////////////////////////////////////////////////
//
// Create flow Background objects
//
//////////////////////////////////////////////////////////////////
bfLabel *createBackgroundLabel ( int xx, int yy, char *text_string,
     int fg_index, int bg_pixel, int dtype, int zoomIndex, int sm_key  )
{
    TR_DEBUG8 ( FLOW_TOOL, BIT_8, 0, "createBackgroundObj ( %d, %d, %s, %d, %d, %d, %d, &d )",
       xx, yy, text_string, fg_index, bg_pixel, dtype, zoomIndex, sm_key );

       LabelData labelData ;
       labelData.labelString = text_string;
       labelData.x = xx;
       labelData.y = yy;
       labelData.maxLabelWidth = -1;
       labelData.imageString = dtype == 0;
       labelData.backgroundPixel = gcm->get_color(bg_pixel);
       labelData.foregroundPixel = gcm->get_color(fg_index);
       labelData.userData = sm_key;

    font_resource *fnx = NULL;
    if(zoomIndex < 0 ) zoomIndex = 0;
    else if(zoomIndex > MAX_SCALE_VALUES ) zoomIndex = MAX_SCALE_VALUES;
    labelData.zoomIndex = zoomIndex;
    fnx = gcm->get_font_resource( graphicsObj->getFontIndexFromZoomIndex(zoomIndex) );    // new access methods
    if ( fnx )
        labelData.fontP = fnx->GetFont();
    else
        labelData.fontP = NULL;

    bfLabel *label = new bfLabel( *(graphicsObj->canvas()), NULL, labelData, POSITION_TOP_LEFT_CORNER_ABSOLUTE  );

    if(label != NULL) label->gcmColorIndex(fg_index);

    graphicsObj->canvas()->paintGraphic(label);

    // SPR152146, tasatrya, 2/27/2014
    if ( g_selectNodeAfterPaste && label )
    {
        for (int i = 0; i < Array_sm_key.size(); i++ )
        {
            if ( Array_sm_key.at(i) == sm_key )
            {
                copiedLabels.at(i) = label;
            }
        }
    }
    return label;

}

//////////////////////////////////////////////////////////////////
//
//  Seeks all links and changes their color
//
//   -updated to use cache'd objects 3/96 BB
//////////////////////////////////////////////////////////////////
void reset_line_color (Boolean)
{
	    baseCanvasIterator iter(graphicsObj->canvas().get());
	    iter.setType(baseGraphic::ArcType);
	    bfConnector *arc = NULL;
	    while( arc = (bfConnector *)iter())
	    {
		arc->resetColor();
	    }
}

void find_max_extents ( int *max_width, int *max_height ) // 7-7-99 VG
{
  EVO_SubFlow *subflow = get_selected_subflow();
  *max_width = 1;
  *max_height = 1;
  if ( subflow )
    {
      SharedMemory::lock shmLock;
      // need to iterate the current canvas here for all flow nodes
      baseCanvasIterator iter(graphicsObj->canvas().get());
      iter.setType(baseGraphic::NodeType);
      bfNode *node = NULL;
      basePoint where;
      while( node = (bfNode *)iter())
	{
	  where = node->position();
	  if ( where.x() > *max_width ) *max_width = where.x();
	  if ( where.y() > *max_height ) *max_height = where.y();
	}
    }
}

//////////////////////////////////////////////////////////////////
//
//  computes the scaling factor that will make the bf graph
//  fit entrily into the scrolled window.  3-6-95 VG
//
//////////////////////////////////////////////////////////////////
float compute_best_autoscale () // 3-6-95 VG
{
    int mx = 0, my = 0;
    int intscale = 0, current_scale = 0;
    Dimension  width = 0, height = 0;
    float xscale=0.0, yscale=0.0, best_scale = 1.0;
    float win_width = 0.0, win_height = 0.0, sfact = 0.0;
    float min_grf_width = 0.0, min_grf_height = 0.0;

    find_max_extents ( &mx, &my );
    XtVaGetValues(mainGraphicsWindow, XmNwidth, &width, XmNheight, &height, NULL);
    sfact = graphicsObj->canvas()->currentScale();
    current_scale = (int) (sfact * 10) / 2;

    win_width = (float) width;
    win_height = (float) height;
    min_grf_width = (float)mx / current_scale;
    min_grf_height = (float)my / current_scale;

    xscale =  win_width / min_grf_width;
    yscale =  win_height / min_grf_height;
    TR_DEBUG4 ( DEVICE_TOOL, BIT_0, 0, "autofit_scale_callback() graph = %dx%d, window = %dx%d",
         mx, my, width, height );

    if ( xscale < yscale )
    {
       TR_DEBUG2 ( DEVICE_TOOL, BIT_0, 0,
	"autofit_scale_callback()  xscale = %f, yscale = %f choose xscale...", xscale, yscale );
       if ( xscale < 0.1 ) xscale = 0.1; // spr.534 9-21-92 VG
         else if ( xscale > 8.0 ) xscale = 8.0;
       best_scale = xscale;
    }
    else
    {
       TR_DEBUG2 ( DEVICE_TOOL, BIT_0, 0,
	"autofit_scale_callback() xscale = %f, yscale = %f choose yscale...", xscale, yscale );
       if ( yscale < 0.1 ) yscale = 0.1; // spr.534 9-21-92 VG
        else if ( yscale > 8.0 ) yscale = 8.0;
       best_scale = yscale;
    }
    if (best_scale >= 1.5)
      best_scale = ((best_scale - 1) * 2 ) / 10.0;
    else
      best_scale = 0.1;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_0, 0, "autofit_scale_callback() returning best_scale = %f", best_scale );
    return best_scale;
}
