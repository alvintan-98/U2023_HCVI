//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// fx1_ppmu.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical fx1_ppmu DC power (VI) instrument driver wrappers the CX libraries ovi instrumment driver.
// 
// IMPLEMENTATION:
// FX1_PPMU_IDRIVER in managed by the UTL driver managers and used by the generic VI driver.
// Base class overides below, all other implementation in ovi.cpp.
// 
// 2008-03-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef     FX1_PPMU_DRVR_H
#define     FX1_PPMU_DRVR_H

#include <reg_arrays.h>
#include <FX1_tester_specific.hxx>
#include "target_name.h"
#include <xs_ppmu.h>

// Constant values associated with the FX1 PPMU.
// These end up in XS_PPMU_DRIVER.  If a new constant is necessary and you would like it to be used
// by one of the base class properties, PPMU_CONSTANTS in /vobs/idrivers/support_lib/xs_digital/xs_ppmu.h
// will need to be updated and the other X-Series instrument specific drivers.
const	char	*FX1_PPMU_NAME			=	"fx1_ppmu";
const	char	*FX1_PPMU_GENERIC_NAME		=       "vi";
const	char	*FX1_PPMU_VERSION	        =	BUILD_ID;

const	double	 FX1_PPMU_MAX_VFORCE 		=	reg_limits[ PEPPMUFV ].max_limit;	//	 7.0
const	double	 FX1_PPMU_MIN_VFORCE 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2.0

const	double	 FX1_PPMU_MAX_VRANGE		=	reg_limits[ PEPPMUFV ].max_limit;	//	 7.0
const	double	 FX1_PPMU_MIN_VRANGE		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2.0

const	double	 FX1_PPMU_MAX_VMEAS 		=	reg_limits[ PEPPMUFV ].max_limit;	//	 7.0
const	double	 FX1_PPMU_MIN_VMEAS 		=	reg_limits[ PEPPMUFV ].min_limit;	//	-2.0

const	double	 FX1_PPMU_MAX_VCLAMP		=	reg_limits[ PEPPCH ].max_limit;	//	 7.0
const	double	 FX1_PPMU_MIN_VCLAMP		=	reg_limits[ PEPPCH ].min_limit;	//	-2.0
const	double	 FX1_PPMU_VCLAMP_DIFF_MIN	=	EVr_PPMU_V_CLAMP_DIFF;					//	 0.1

const	double	 FX1_PPMU_MAX_IFORCE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 0.025
const	double	 FX1_PPMU_MIN_IFORCE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-0.025

const	double	 FX1_PPMU_MAX_IRANGE		=	reg_limits[ PEPPMUFI ].max_limit;	//	 0.025
const	double	 FX1_PPMU_MIN_IRANGE		=	reg_limits[ PEPPMUFI ].min_limit;	//	-0.025

const	double	 FX1_PPMU_MAX_IMEAS 		=	reg_limits[ PEPPMUFI ].max_limit;	//	 0.025
const	double	 FX1_PPMU_MIN_IMEAS 		=	reg_limits[ PEPPMUFI ].min_limit;	//	-0.025

const	double	 FX1_PPMU_MAX_ICLAMP		=	reg_limits[ PEPPMUFI ].max_limit;	//	 0.025
const	double	 FX1_PPMU_MIN_ICLAMP		=	reg_limits[ PEPPMUFI ].min_limit;	//	-0.025
const	double	 FX1_PPMU_ICLAMP_DIFF_MIN	=	 0.000;

const   double   FX1_PPMU_IRANGE0           =   2e-6;
const   double   FX1_PPMU_IRANGE1           =   20e-6;
const   double   FX1_PPMU_IRANGE2           =   200e-6;
const   double   FX1_PPMU_IRANGE3           =   2e-3;
const   double   FX1_PPMU_IRANGE4           =   25e-3;

const	double	 FX1_PPMU_DEFAULT_IRANGE	=	FX1_PPMU_IRANGE0;

const   double   FX1_PPMU_IFORCE_RANGE0_DELAY     =   400e-6;
const   double   FX1_PPMU_IFORCE_RANGE1_DELAY     =   130e-6;
const   double   FX1_PPMU_IFORCE_RANGE2_DELAY     =   45e-6;
const   double   FX1_PPMU_IFORCE_RANGE3_DELAY     =   35e-6;
const   double   FX1_PPMU_IFORCE_RANGE4_DELAY     =   35e-6;

const   double   FX1_PPMU_IMEAS_RANGE0_DELAY     =   620e-6;
const   double   FX1_PPMU_IMEAS_RANGE1_DELAY     =   65e-6;
const   double   FX1_PPMU_IMEAS_RANGE2_DELAY     =   45e-6;
const   double   FX1_PPMU_IMEAS_RANGE3_DELAY     =   30e-6;
const   double   FX1_PPMU_IMEAS_RANGE4_DELAY     =   30e-6;

PPMU_CONSTANTS *FX1_PPMU_CONSTANTS;  // this is passed to the XS_PPMU_DRIVER constructor

//class FX1_PPMU_DRIVER : public UTL_DRIVER
class FX1_PPMU_DRIVER : public XS_PPMU_DRIVER
{

    friend class FX1_PPMU_GDT_Instrument;

    static FX1_PPMU_DRIVER* FX1_PPMUDriver;

    static int HWTypeFX1;

public:

    // constructor creates single object 
    //
    FX1_PPMU_DRIVER( void );

    //	return the hardware type
    //
    static int  GetHardwareType( void ) { return HWTypeFX1; }

    // create and register resource and properties
    //
    void Initialize (UTL_DRIVER_MODE driver_mode );

    //	get board inventory from tester
    //
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );

    // handle each event accordingly
	//
    void ProcessEvent( UTL_DRIVER_EVENT driver_event );

};

#endif

