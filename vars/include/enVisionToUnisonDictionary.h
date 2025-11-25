#ifndef ENV_TO_UNI_H
#define ENV_TO_UNI_H
// Description:
//  Provides a set of envToUni() functions for converting enVision types to Unison types.
//  The impetus for this is to allow the existing diag code (which calls the etics) to be
//  useable under Unison without converting all the etic calls to UTL calls.
//  This will initially be done for the HSIO diags.  It is anticipated additional etics will
//  need this feature as native X-Series instruments are added to Phoenix.  When this happens,
//  there will need to be Unison based DCV to run these.  By being able to use the etic calls,
//  this will be a simpler DCV conversion task.
//
// History: Jul 28, 2011 - SHN - Created


// enVision includes
#include <rtls_bit_codes.h>
//#include <Multi_Float.hxx>

// Unison includes
#include <Unison.h>

class EV_Pgid;
class ev_multi_float;

//namespace enVisionToUnison {
//}
//};

FloatM envToUni(tr_float_t val);

const ev_multi_float & uniToEnv(FloatM1D uniVal);

const PinML envToUni(const EV_Pgid &pin_def);

const PinML envToUni(const EV_Pgid &pin_def, bool addRx);

FloatM envToUni(const ev_multi_float &value);

#endif

