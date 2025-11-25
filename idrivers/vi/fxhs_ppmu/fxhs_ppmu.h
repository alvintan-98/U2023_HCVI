//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// fxhs_ppmu.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical fxhs_ppmu DC power (VI) instrument driver
// 
// IMPLEMENTATION:
// FXHS_PPMU_DRIVER in managed by the UTL driver managers and used by the generic VI driver.
// 
// 2010-12-09
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef     FXHS_PPMU_DRVR_H
#define     FXHS_PPMU_DRVR_H

#include <reg_arrays.h>
#include <FX1_tester_specific.hxx> // SHN contains EVr_PPMU_V_CLAMP_DIFF - need to check and see if this is the same for FXHS
#include "target_name.h"
#include <xs_ppmu.h>

// Constant values associated with the FXHS PPMU.
// These end up in XS_PPMU_DRIVER.  If a new constant is necessary and you would like it to be used
// by one of the base class properties, PPMU_CONSTANTS in /vobs/idrivers/support_lib/xs_digital/xs_ppmu.h
// will need to be updated and the other X-Series instrument specific drivers.
const	char	*FXHS_PPMU_NAME			=	"fxhs_ppmu";
const	char	*FXHS_PPMU_GENERIC_NAME		=       "vi";
const	char	*FXHS_PPMU_VERSION		=	BUILD_ID;

// temporary values, don't know how to get FXHS values from reg_limits
const   double   FXHS_MAX_V                      =       13.0;

const	double	 FXHS_PPMU_MAX_VFORCE 		=	FXHS_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FXHS_PPMU_MIN_VFORCE 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FXHS_PPMU_MAX_VRANGE		=	FXHS_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FXHS_PPMU_MIN_VRANGE		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FXHS_PPMU_MAX_VMEAS 		=	FXHS_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FXHS_PPMU_MIN_VMEAS 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FXHS_PPMU_MAX_VCLAMP		=	13.25; //reg_limits[ PEPPCH ].max_limit;	//	 13.25V
const	double	 FXHS_PPMU_MIN_VCLAMP		=	-2.25; //reg_limits[ PEPPCH ].min_limit;	//	-2.25V
const	double	 FXHS_PPMU_VCLAMP_DIFF_MIN	=	EVr_PPMU_V_CLAMP_DIFF;					//	 0.1  SHN - This is the value for FX1.  Is it the same for FXHS?

const	double	 FXHS_PPMU_MAX_IFORCE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FXHS_PPMU_MIN_IFORCE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FXHS_PPMU_MAX_IRANGE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FXHS_PPMU_MIN_IRANGE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FXHS_PPMU_MAX_IMEAS 		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FXHS_PPMU_MIN_IMEAS 		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FXHS_PPMU_MAX_ICLAMP		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FXHS_PPMU_MIN_ICLAMP		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA
const	double	 FXHS_PPMU_ICLAMP_DIFF_MIN	=	 0.000;

const   double   FXHS_PPMU_IRANGE0           =   2e-6;                                           //       2uA
const   double   FXHS_PPMU_IRANGE1           =   20e-6;                                          //       20uA
const   double   FXHS_PPMU_IRANGE2           =   200e-6;                                         //       200uA
const   double   FXHS_PPMU_IRANGE3           =   2e-3;                                           //       2mA
const   double   FXHS_PPMU_IRANGE4           =   25e-3;                                          //       25mA

const	double	 FXHS_PPMU_DEFAULT_IRANGE	=	FXHS_PPMU_IRANGE0;

const   double   FXHS_PPMU_IFORCE_RANGE0_DELAY     =   400e-6;                                   //       400us
const   double   FXHS_PPMU_IFORCE_RANGE1_DELAY     =   130e-6;                                   //       130us
const   double   FXHS_PPMU_IFORCE_RANGE2_DELAY     =   45e-6;                                    //       45us
const   double   FXHS_PPMU_IFORCE_RANGE3_DELAY     =   35e-6;                                    //       35us
const   double   FXHS_PPMU_IFORCE_RANGE4_DELAY     =   35e-6;                                    //       35us

const   double   FXHS_PPMU_IMEAS_RANGE0_DELAY     =    620e-6;                                   //       620us
const   double   FXHS_PPMU_IMEAS_RANGE1_DELAY     =    65e-6;                                    //       65us
const   double   FXHS_PPMU_IMEAS_RANGE2_DELAY     =    45e-6;                                    //       45us
const   double   FXHS_PPMU_IMEAS_RANGE3_DELAY     =    30e-6;                                    //       30us
const   double   FXHS_PPMU_IMEAS_RANGE4_DELAY     =    30e-6;                                    //       30us


class FXHS_PPMU_DRIVER : public XS_PPMU_DRIVER
{

    friend class FXHS_PPMU_GDT_Instrument;

    static int HWTypeFXHS;

public:

    // constructor creates single object 
    //
    FXHS_PPMU_DRIVER( void  );

    //  return the hardware type
    //
    static int  GetHardwareType( void ) { return HWTypeFXHS; }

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
