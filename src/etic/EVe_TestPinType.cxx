//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_TestFloat.cxx
// Created: Jan 16, 1995
// Description:
//
// History:
//     6- 1-95  JFA  Added support for Callbacks, and fixed trace problems.
//     7-02-95  JWY  Added ParamCheck()
//     9-04-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     6- 1-95  JFA  Removed disconnected Traceback.
//     8-31-04  glm  Added validate functions

#include <etic/EVe_TestPinType.hxx>
#include "include/etic/EVe_Utilities.hxx"

ETIC_DEFINITIONS(EVe_TestPinType);

#if !TPA
EVe_TestPinType::
EVe_TestPinType(const EV_Pgid& pin_def,
		ev_RTLS_pin_type_flags wanted,
		ev_RTLS_pin_type_flags actual,
		ev_RTLS_expected expect,
		const ev_MinorId& minor_id,
		const char *file,
		unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    PinDef(pin_def),
    Wanted(wanted),
    Actual(actual),
    Expected(expect),
    Result(FALSE)
{
    COPY_ETIC_DATA(EVe_TestPinType);
}
#endif

#if !TPA

// this data is used to figure out whether the ppmu is compatible with the required specs
//
// use these as indexes into this array rather than numbers
 /*
#define PEC_HF	0
#define PEC_VX	1
#define PEC_JX	2
struct ppmu_limits {
	evC_board_types_t pec;
	float forceV_min;
	float forceV_max;
	float measureV_min;
	float measureV_max;
	float forceI_min;
	float forceI_max;
	float measureI_min;
	float measureI_max;
} PPMU_Limits[] = {
	{ EVb_PECHF, -5.0, 15.0, -5.0, 15.0, 0, 0, -.0049, .0049 },
	{ EVb_PECVX, -3.0,  7.0, -3.0,  7.0, 0, 0, -.0020, .0020 },
	{ EVb_JPEC,  -3.0,  7.0, -3.0,  7.0, -.0020, .0020, -.0020, .0020 }
};

*/

/* ***************************************************************************** */

/* ***************************************************************************** */
/* ***************************************************************************** */

boolean
test_pin_type(const EV_Pgid& pin_def,
	      ev_RTLS_pin_type_flags wanted,
	      ev_RTLS_pin_type_flags& actual,
	      ev_RTLS_expected expect,
	      const ev_MinorId& minor_id,
	      const char *,
	      unsigned32)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    actual = (ev_RTLS_pin_type_flags)(EV_CURTP->GetPinFlag(pin_def) & PT_MAX_FLAG);
 
    boolean result = TRUE;
    if (wanted & PT_TFIELD) {                   /* check pin_type */
        if ((wanted & PT_POWER) && (actual & (PT_POWER | PT_DC | PT_HIGHPOWER))) { // DC (or HighPower) ok if POWER needed LTXun10801
            wanted = (ev_RTLS_pin_type_flags)(wanted | (PT_POWER | PT_DC | PT_HIGHPOWER));
            actual = (ev_RTLS_pin_type_flags)(actual | (PT_POWER | PT_DC | PT_HIGHPOWER));
        }
        if ((wanted & PT_TFIELD) != (actual & PT_TFIELD))
            result = FALSE;
    }
    if (wanted & PT_DFIELD)                     /* check pin_dir */
        if ((wanted & PT_DFIELD) != (actual & PT_DFIELD))
            result = FALSE;
    if (wanted & PT_MFIELD)                     /* check pin_mode */
        if ((wanted & PT_MFIELD) != (actual & PT_MFIELD))
            result = FALSE;
 
    switch (expect) {
  	case EV_DONT_CARE:
	    result = TRUE;
	    break;
  	case EV_EX_FAIL:
	    result = (boolean)(result == FALSE);
	    break;
  	case EV_EX_PASS:
	default:
	    break;
    }

    return result;
}

/* ***************************************************************************** */

boolean EVe_TestPinType::
AllSitesPassed() const
{
    // This function is called by TriggerAfter() and sets the overall PASS/FAIL result
    // for all sites for trigger use according to the "Expected Result" parameter:
    //       EV_DONT_CARE or EX_NC: a PASS condition is forced for trigger processing

    if ((Expected == EV_DONT_CARE) || (Expected == EX_NC))
        return TRUE;
    else
        return Result;
}


#endif
	    

#if TPA
void EVe_TestPinType::
Execute()
{
}
#endif

