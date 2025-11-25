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

#ifndef     FX2_PPMU_DRVR_H
#define     FX2_PPMU_DRVR_H

#include <reg_arrays.h>
#include <FX1_tester_specific.hxx> // SHN contains EVr_PPMU_V_CLAMP_DIFF - need to check and see if this is the same for FX2
#include "target_name.h"
#include <xs_ppmu.h>

// Constant values associated with the FX2 PPMU.
// These end up in XS_PPMU_DRIVER.  If a new constant is necessary and you would like it to be used
// by one of the base class properties, PPMU_CONSTANTS in /vobs/idrivers/support_lib/xs_digital/xs_ppmu.h
// will need to be updated and the other X-Series instrument specific drivers.
const	char	*FX2_PPMU_NAME			=	"fx2_ppmu";
const	char	*FX2_PPMU_GENERIC_NAME		=       "vi";
const	char	*FX2_PPMU_VERSION		=	BUILD_ID;

// temporary values, don't know how to get FX2 values from reg_limits
const   double   FX2_MAX_V                      =       13.0;

const	double	 FX2_PPMU_MAX_VFORCE 		=	FX2_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FX2_PPMU_MIN_VFORCE 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FX2_PPMU_MAX_VRANGE		=	FX2_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FX2_PPMU_MIN_VRANGE		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FX2_PPMU_MAX_VMEAS 		=	FX2_MAX_V; //reg_limits[ PEPPMUFV ].max_limit;	//	 13V
const	double	 FX2_PPMU_MIN_VMEAS 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2V

const	double	 FX2_PPMU_MAX_VCLAMP		=	13.25; //reg_limits[ PEPPCH ].max_limit;	//	 13.25V
const	double	 FX2_PPMU_MIN_VCLAMP		=	-2.25; //reg_limits[ PEPPCH ].min_limit;	//	-2.25V
const	double	 FX2_PPMU_VCLAMP_DIFF_MIN	=	EVr_PPMU_V_CLAMP_DIFF;					//	 0.1  SHN - This is the value for FX1.  Is it the same for FX2?

const	double	 FX2_PPMU_MAX_IFORCE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FX2_PPMU_MIN_IFORCE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FX2_PPMU_MAX_IRANGE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FX2_PPMU_MIN_IRANGE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FX2_PPMU_MAX_IMEAS 		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FX2_PPMU_MIN_IMEAS 		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA

const	double	 FX2_PPMU_MAX_ICLAMP		=	reg_limits[ PEPPMUFI ].max_limit;	//	 25mA
const	double	 FX2_PPMU_MIN_ICLAMP		=	reg_limits[ PEPPMUFI ].min_limit;	//	-25mA
const	double	 FX2_PPMU_ICLAMP_DIFF_MIN	=	 0.000;

const   double   FX2_PPMU_IRANGE0           =   2e-6;                                           //       2uA
const   double   FX2_PPMU_IRANGE1           =   20e-6;                                          //       20uA
const   double   FX2_PPMU_IRANGE2           =   200e-6;                                         //       200uA
const   double   FX2_PPMU_IRANGE3           =   2e-3;                                           //       2mA
const   double   FX2_PPMU_IRANGE4           =   25e-3;                                          //       25mA

const	double	 FX2_PPMU_DEFAULT_IRANGE	=	FX2_PPMU_IRANGE0;

const   double   FX2_PPMU_IFORCE_RANGE0_DELAY     =   400e-6;                                   //       400us
const   double   FX2_PPMU_IFORCE_RANGE1_DELAY     =   130e-6;                                   //       130us
const   double   FX2_PPMU_IFORCE_RANGE2_DELAY     =   45e-6;                                    //       45us
const   double   FX2_PPMU_IFORCE_RANGE3_DELAY     =   35e-6;                                    //       35us
const   double   FX2_PPMU_IFORCE_RANGE4_DELAY     =   35e-6;                                    //       35us

const   double   FX2_PPMU_IMEAS_RANGE0_DELAY     =    620e-6;                                   //       620us
const   double   FX2_PPMU_IMEAS_RANGE1_DELAY     =    65e-6;                                    //       65us
const   double   FX2_PPMU_IMEAS_RANGE2_DELAY     =    45e-6;                                    //       45us
const   double   FX2_PPMU_IMEAS_RANGE3_DELAY     =    30e-6;                                    //       30us
const   double   FX2_PPMU_IMEAS_RANGE4_DELAY     =    30e-6;                                    //       30us


class FX2_PPMU_DRIVER : public XS_PPMU_DRIVER
{

    friend class FX2_PPMU_GDT_Instrument;

    static FX2_PPMU_DRIVER* FX2_PPMUDriver;

    static int HWTypeFX2;

public:

    // constructor creates single object 
    //
    FX2_PPMU_DRIVER( void  );

    //  return the hardware type
    //
    static int  GetHardwareType( void ) { return HWTypeFX2; }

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
