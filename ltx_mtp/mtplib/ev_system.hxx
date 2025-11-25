#ifndef EV_SYSTEM_HXX
#define EV_SYSTEM_HXX
#include <stdlib.h>
#include <signal.h>


inline int ev_system(const char * cmd)
{
    return system(cmd);
}


#endif
