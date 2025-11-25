#ifndef OBJECT_HXX
#define OBJECT_HXX

#include "evxa/EVX_Types.hxx"

extern void set_activeobject();
extern void show_adapter_board_box();
extern void show_bin_map_box();
extern void show_flow_box();
extern void show_trigger_box();
extern void show_wafer_box();
extern void show_pattern_map_box();
extern void show_limittable_box();
extern void update_object_status();
extern void update_object_status(EVX_ACTIVEOBJECT_TYPE, const char *);




//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

