//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hsio_ppmu.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical hsio_ppmu DC power (VI) instrument driver.
// 
// IMPLEMENTATION:
// HSIO_PPMU_IDRIVER in managed by the UTL driver managers and used by the generic VI driver.
// Base class overides below, all other implementation in ovi.cpp.
// 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

/* #include <FX1_tester_specific.hxx> */
#include "target_name.h"
#include "UTLDriver.h"

#ifndef     HSIO_PPMU_DRVR_H
#define     HSIO_PPMU_DRVR_H

// Spec data from http://pdeng.ltx.com/projects/HSIO/HSIO_Spec_SVM.xls
// \u\kbunce\Envision\Hsio\SpecCompare\HSIO_Specifications.xls

const    char    *HSIO_PPMU_NAME              =   "hsio_ppmu";
const    char    *HSIO_PPMU_GENERIC_NAME      =   "vi";
const    char    *HSIO_PPMU_VERSION           =   BUILD_ID;

const    double   HSIO_PPMU_MAX_VFORCE        =   3.5 ;  // limit when ac coupled
const    double   HSIO_PPMU_MIN_VFORCE        =  -1.2 ;  //
const    double   HSIO_PPMU_DEFAULT_VFORCE    =   0   ;  //

const    double   HSIO_PPMU_DC_MAX_VFORCE     =   1.5 ;  // limit Lodi driver's sink/source
const    double   HSIO_PPMU_DC_MIN_VFORCE     =   0   ;  // current when dc coupled

const    double   HSIO_PPMU_MAX_VCLAMP_HI     =   4.0  ;
const    double   HSIO_PPMU_MAX_VCLAMP_LO     =   1.0  ;
const    double   HSIO_PPMU_MIN_VCLAMP_HI     =   3.5  ;
const    double   HSIO_PPMU_MIN_VCLAMP_LO     =  -1.5  ;

const    double   HSIO_PPMU_VCLAMP_DIFF_MIN   =   0.1  ;

const    double   HSIO_PPMU_MAX_IFORCE        =   0.032 ;
const    double   HSIO_PPMU_MIN_IFORCE        =  -0.032 ;
const    double   HSIO_PPMU_DEFAULT_IFORCE    =   0.0   ;

const    double   HSIO_PPMU_MAX_IRANGE        =   0.032 ;
const    double   HSIO_PPMU_MIN_IRANGE        =  -0.032 ;
const    double   HSIO_PPMU_IRANGE0           =    8e-3 ;
const    double   HSIO_PPMU_IRANGE1           =   32e-3 ;
const    double   HSIO_PPMU_IRANGE2           =    8e-6 ;

const    double   HSIO_PPMU_DEFAULT_IRANGE    =   0.0   ;

const    double   HSIO_PPMU_MAX_IMEAS         =   0.032 ;
const    double   HSIO_PPMU_MIN_IMEAS         =  -0.032 ;
const    double   HSIO_PPMU_DEFAULT_IMEAS     =   0.0   ;

const    double   HSIO_PPMU_MAX_ICLAMP_HI     =   0.040 ;
const    double   HSIO_PPMU_MAX_ICLAMP_LO     =   0.0   ;
const    double   HSIO_PPMU_MIN_ICLAMP_HI     =   0.0   ;
const    double   HSIO_PPMU_MIN_ICLAMP_LO     =  -0.040 ;
const    double   HSIO_PPMU_ICLAMP_DIFF_MIN   =   0.0   ; //???


//class HSIO_PPMU_DRIVER : public UTL_DRIVER
class HSIO_PPMU_DRIVER : public UTL_DRIVER
{

friend class HSIO_TX_PPMU_GDT_Instrument;
friend class HSIO_RX_PPMU_GDT_Instrument;

    static HSIO_PPMU_DRIVER* HSIO_PPMUDriver;

    static int HWTypeHSIO;
    static int HWTypeHSIOTx;
    static int HWTypeHSIORx;

public:

    // constructor creates single object 
    //
    HSIO_PPMU_DRIVER( void );

    //    return the hardware type
    //
    static int  GetHardwareType( void ) { return HWTypeHSIOTx; }

    // create and register resource and properties
    //
    void Initialize (UTL_DRIVER_MODE driver_mode );

    //    get board inventory from tester
    //
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );

    // handle each event accordingly
    //
    void ProcessEvent( UTL_DRIVER_EVENT driver_event );
};

#endif

