#ifndef ENGR_PROD_HXX
#define ENGR_PROD_HXX


typedef enum {
    ProductionUserMode,
    AnyUserMode
} UserMode;

extern UserMode restricted_user_mode;
extern UserMode selected_user_mode;

extern void base_user_mode();
extern void set_production_mode();
extern void set_engr_mode();
extern void show_engr_mode_box();
extern void testhead_operation_mode();

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

