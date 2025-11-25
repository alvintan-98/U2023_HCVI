#ifndef INFO_HXX
#define INFO_HXX

#include <Xm/Xm.h>

extern Widget tester_status_area;
extern Widget progress_bar;

extern void info_message(const char* format, ...);
extern void info_message_timeout(int timeout, const char * format, ...);
extern void init_info_area(Widget parent);
extern void PrintTimeMessages(const char* filename, Boolean debug_continue);
extern void PrintTimeMessage(const char *format, ...);
extern void show_progress_bar(const char *action_name = NULL);
extern void show_tester_status_area(void);
extern void set_progress_value (int); 

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

