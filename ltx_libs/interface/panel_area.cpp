/*  Revision History:
 *
 *  20-Sep-94  alb      post: do not post same panel twice
 *	91-Oct-15  judd		Updated to X11R4/Motif1.1.  Now using XtQueryGeomety
 *				to fix pane sizes better.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

#include <Xm/Form.h>

#include "panel_area.hxx"
#include "include/debug.hxx"
//#include "include/widget.h"

/*-h-*/
PANEL_AREA::PANEL_AREA (INTERFACE * parent_interface)
{
    TRACE trace = "PANEL_AREA::PANEL_AREA ()";
    this->parent_interface = parent_interface;

    this->widget = parent_interface->panel_widget;
    this->last_posted_panel = NULL;
}

/*-h-*/
PANEL_AREA::~PANEL_AREA ()
{
    TRACE trace = "PANEL_AREA::~PANEL_AREA ()";
}

/*-h-*/
Widget PANEL_AREA::wid ()
{
    TRACE trace = "Widget PANEL_AREA::wid ()";

    return this->widget;
};

/*-h-*/
void PANEL_AREA::post (Widget panel)
{
    TRACE trace = "void PANEL_AREA::post (Widget panel_widget)";

    if (this->last_posted_panel != NULL)
        {
        if (this->last_posted_panel == panel)
            return;
        else
            XtUnmanageChild (this->last_posted_panel);
        }
    XtUnmanageChild (this->widget);

    if (panel == NULL)     
        {
        this->last_posted_panel = NULL;
        return;                        
        }

    XtWidgetGeometry panelGeometry;
    panelGeometry.request_mode = (CWHeight | CWWidth | XtCWQueryOnly);    
    XtQueryGeometry (panel, NULL, &panelGeometry);
    
    ltx_debug ("panel", "Panel to map: %x <%d x %d>\n", panel,
           panelGeometry.width, panelGeometry.height);

    XtVaSetValues (this->widget,
                   XmNheight, panelGeometry.height,
                   XmNpaneMinimum, panelGeometry.height,
                   XmNpaneMaximum, panelGeometry.height,
                   NULL);
        
    XtManageChild (panel);
    XtManageChild (this->widget);

    last_posted_panel = panel;
};
