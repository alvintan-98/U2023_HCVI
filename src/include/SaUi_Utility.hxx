#ifndef SAUI_UTILITY_HXX
#define SAUI_UTILITY_HXX

#include <assert.h>
#include <ev_ns.hxx>
#include <statement_id.h>
#include <limits.h>
#include <stdlib.h>
#include <strings.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <X11/Xlib.h>       
#include <inttypes.h>

extern Display * DisplayP;
extern Window WindowID;

typedef  int ExprFundementalType;
typedef uint64_t int64;
typedef int ev_SiteNumber;

typedef enum ev_ExprDisplayMode {
        ev_ShowValue = 0,
        ev_ShowExpr,
        ev_ShowMultiValue,
        ev_ShowMultiRange
};


inline int ev_system(const char * cmd)
{
    return system(cmd);
}

typedef enum ev_type {
  EV_NOTHING = 0  
};
#define TR 0
#define ADVISORY 1

#define BIT_8 8
#define BIT_9 9
#define BIT_10 10
#define BIT_11 11
#define BIT_12 15
#define BIT_13 15
#define BIT_14 15
#define BIT_15 15
#define BIT_17 17
#define BIT_20 20
#define BIT_21 21
#define BIT_22 22
#define BIT_23 23
#define BIT_29 29

#define FOR_DEBUG(x) x

#define Severity int
#define EVERROR 1
#define err_type int

#define tr_assert(x)  assert(x)
#define EV_ASSERT0(a,b) assert(a)

#define TR_DEBUG(stmnt_id,bit_switch,suspend)  (0)
#define TR_DEBUG0(stmnt_id,bit_switch,suspend,fmt)  (0)
#define TR_DEBUG1(stmnt_id,bit_switch,suspend,fmt,p1) (0)
#define TR_DEBUG2(stmnt_id,bit_switch,suspend,fmt,p1,p2) (0)
#define TR_DEBUG3(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3) (0)
#define TR_DEBUG4(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4) (0)
#define TR_DEBUG5(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5) (0)
#define TR_DEBUG6(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6) (0)
#define TR_DEBUG7(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7) (0)
#define TR_DEBUG8(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8) (0)
#define TR_DEBUG9(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9) (0)
#define TR_DEBUG10(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10) (0)
#define TR_DEBUG11(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11) (0)
#define TR_DEBUG12(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12) (0)

int tr_error_handler(Severity severity, statement_id module, err_type error_type,
                     const char *err_string, int uxerrno, const char *sccs, int lineno,
                     ...);
char * tr_find_file  ( const char *search_paths, const char *filename);
extern "C"  {
int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error );
int fatal_X11_errors ( Display *dP );

typedef int (*NON_FATAL_X_FUNC_PTR)(Display *, XErrorEvent *);
typedef int (*FATAL_FUNC_X_PTR)(Display *);
}
void ev_setup_X11_error_handlers();      
void ev_reset_X11_error_handlers();     

void evSetupX11ErrorHandlers(void * non_fatal_func, void* fatal_func);

#ifndef EV_IOSTREAMS_HXX
#define EV_IOSTREAMS_HXX

#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

#endif // end ifdef EV_IOSTREAMS_HXX

#endif  // end ifdef SAUI_UTILITY_HXX
