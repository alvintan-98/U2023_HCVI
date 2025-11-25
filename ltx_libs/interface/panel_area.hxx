#ifndef PANEL_AREA_HXX
#define PANEL_AREA_HXX

#include <Xm/Xm.h>

#include "object.hxx"
#include "include/ltx_std.hxx"
#include "include/interface.hxx"

class PANEL_AREA : public OBJECT {
public:

            CTOR  PANEL_AREA (INTERFACE * parent_interface);
    virtual DTOR ~PANEL_AREA (); 

    const char *class_name() { return "PANEL_AREA"; };

    Widget wid (); // returns .widget
    INTERFACE * parent_interface;

    void post (Widget panel);

private:
    
    Widget  last_posted_panel;
    Widget  widget; //comes from or goes to interface???
};

#endif /* PANEL_AREA_HXX */
