//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// fx2_ppmu.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical fx2_ppmu DC power (VI) instrument driver
// 
// IMPLEMENTATION:
// FX2_PPMU_DRIVER in managed by the UTL driver managers and used by the generic VI driver.
// 
// 2010-12-09
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef     FXHV_PPMU_DRVR_H
#define     FXHV_PPMU_DRVR_H

//#include <register_names.h>
#include <FX1_tester_specific.hxx> // SHN contains EVr_PPMU_V_CLAMP_DIFF - need to check and see if this is the same for FX2
#include "target_name.h"
#include <xs_ppmu.h>

// Constant values associated with the FXHV PPMU.
// These end up in XS_PPMU_DRIVER.  If a new constant is necessary and you would like it to be used
// by one of the base class properties, PPMU_CONSTANTS in /vobs/idrivers/support_lib/xs_digital/xs_ppmu.h
// will need to be updated and the other X-Series instrument specific drivers.
const	char	*FXHV_PPMU_NAME			= "fxhv_ppmu";
const	char	*FXHV_PPMU_GENERIC_NAME		= "vi";
const	char	*FXHV_PPMU_VERSION		= BUILD_ID;

const   double   FXHV_PPMU_MAX_VFORCE           = 24.0;    // 24.0V
const   double   FXHV_PPMU_MIN_VFORCE           = -2.0;    // -2.0V

const   double   FXHV_PPMU_MAX_VRANGE           = 24.0;    // 24.0V
const   double   FXHV_PPMU_MIN_VRANGE           = -2.0;    // -2.0V

const   double   FXHV_PPMU_MAX_VMEAS            = 24.0;    // 24.0V
const   double   FXHV_PPMU_MIN_VMEAS            = -2.0;    // -2.0V

const   double   FXHV_PPMU_MAX_VCLAMP_HI        = 20.0;    // 20.0V
const   double   FXHV_PPMU_MIN_VCLAMP_HI        = 1.0;    // 1V
const   double   FXHV_PPMU_MAX_VCLAMP_LO        = 17.5;    // 20.0V
const   double   FXHV_PPMU_MIN_VCLAMP_LO        = -1.5;    // -1.5V
const   double   FXHV_PPMU_VCLAMP_DIFF_MIN      =  2.5;    //  2.5V

const   double   FXHV_PPMU_MAX_IFORCE           =  25e-3;  //  25mA
const   double   FXHV_PPMU_MIN_IFORCE           = -25e-3;  // -25mA

const   double   FXHV_PPMU_MAX_IRANGE           =  25e-3;  //  25mA
const   double   FXHV_PPMU_MIN_IRANGE           = -25e-3;  // -25mA

const   double   FXHV_PPMU_MAX_IMEAS            =  25e-3;  //  25mA
const   double   FXHV_PPMU_MIN_IMEAS            = -25e-3;  // -25mA

const   double   FXHV_PPMU_MAX_ICLAMP           =  25e-3;   //  25mA
const   double   FXHV_PPMU_MIN_ICLAMP           = -25e-3;   // -25mA
const   double   FXHV_PPMU_ICLAMP_DIFF_MIN      =  0.0;

const   double   FXHV_PPMU_IRANGE1           =   20e-6;     // 20uA
const   double   FXHV_PPMU_IRANGE2           =   200e-6;    // 200uA
const   double   FXHV_PPMU_IRANGE3           =   2e-3;      // 2mA
const   double   FXHV_PPMU_IRANGE4           =   25e-3;     // 25mA

const	double	 FXHV_PPMU_DEFAULT_IRANGE	=	FXHV_PPMU_IRANGE1;

const   double   FXHV_PPMU_IFORCE_RANGE1_DELAY    =   130e-6; // 130us
const   double   FXHV_PPMU_IFORCE_RANGE2_DELAY    =   45e-6;  // 45us
const   double   FXHV_PPMU_IFORCE_RANGE3_DELAY    =   35e-6;  // 35us
const   double   FXHV_PPMU_IFORCE_RANGE4_DELAY    =   35e-6;  // 35us

const   double   FXHV_PPMU_IMEAS_RANGE1_DELAY     =   65e-6;  // 130us
const   double   FXHV_PPMU_IMEAS_RANGE2_DELAY     =   45e-6;  // 45us
const   double   FXHV_PPMU_IMEAS_RANGE3_DELAY     =   30e-6;  // 30us
const   double   FXHV_PPMU_IMEAS_RANGE4_DELAY     =   30e-6;  // 30us


class FXHV_PPMU_DRIVER : public XS_PPMU_DRIVER
{

friend class FXHV_PPMU_GDT_Instrument;

    static int HWTypeFXHV;

public:

    // constructor creates single object 
    //
    FXHV_PPMU_DRIVER( void  );

    //	return the hardware type
    //
    static int  GetHardwareType( void ) { return HWTypeFXHV; }

    // create and register resource and properties
    //
    void Initialize( UTL_DRIVER_MODE driver_mode );

    //	get board inventory from tester
    //
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );

    // handle each event accordingly
    //
    void ProcessEvent( UTL_DRIVER_EVENT driver_event );

};

#endif
