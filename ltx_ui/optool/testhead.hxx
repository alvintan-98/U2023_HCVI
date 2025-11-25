#ifndef TESTHEAD_HXX
#define TESTHEAD_HXX

#include <Xm/Xm.h>

#include "evxa/TestheadConnection.hxx"

typedef enum {
    TesterNotReady,
    TesterBooting,
    TesterIdle,  /* no process program is downloaded into the tester yet */
    TesterReady, /* a process program has been downloaded into the tester */
    TesterShuttingDown,
    TesterRecalibrating,
    ProgramRunDone, 
    TesterRunning,
    TesterUnloading,
    TesterAborting,
    TesterAlarmPaused,
    TesterPaused
} TesterState;

extern TestheadConnection* testhead;
extern const char* selected_tester;
extern int selected_head;
extern int selected_timeout;
extern Boolean is_simulator;
extern Boolean tester_ready;
extern TesterState prev_tester_state, cur_tester_state;

extern void check_testhead_connection();
extern void update_tester_ready_status();
extern void display_testhead_connection(TesterState state);
extern void init_testhead_connection(Boolean force_restart);
extern void tester_info_message(TesterState state);
extern void kill_tester();
extern void recalibrate();
extern void restart_tester();
extern void show_kill_tester_box();
extern void show_restart_tester_box();

void update_software_rev_title();
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

