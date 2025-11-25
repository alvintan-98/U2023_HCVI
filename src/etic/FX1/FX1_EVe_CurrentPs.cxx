// Create: Rajshri Kumar 
// Module: FX1_EVe_CurrentPs.cxx
// 
// Description:
//
// History:

#include <etic/EVe_CurrentPs.hxx>
#include <math.h>
#if !TPA
#include <ev_datalog.hxx>
#endif

#if TPA
#endif

extern tr_error_codes_t eve_get_voltage_ps(EV_Pgid , ev_multi_float& , float& , float& , ev_RTLS_on_off& , float& );

ETIC_DEFINITIONS(EVe_CurrentPs);

#if TPA
#endif


#if !TPA


/**************************************************************************************/


#endif
