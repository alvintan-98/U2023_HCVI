#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FXTMP.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical FXTMP instrument driver wrappers the existing FXTMP driver in /vobs/ltx_drivers/msd/etic.
// 
// IMPLEMENTATION:
// FXTMP_IDRIVER in managed by the UTL driver managers and used by the generic TMU driver.
// Base class overides below, all other implementation in tmu.cpp.
// 
// 2010-1-4 kRL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UTLDriver.h"

#ifndef     FXTMP_DRIVER_H
#define     FXTMP_DRIVER_H

//TO DO:  Review these
#define FXTMP_MIN_VOLTAGE  -100.0
#define FXTMP_MAX_VOLTAGE   100.0
#define FXTMP_MIN_FILTER_FREQ  -100.0
#define FXTMP_MAX_FILTER_FREQ    100.
#define FXTMP_MIN_TRIGGER_TIME_DELAY 25.0e-9
#define FXTMP_MAX_TRIGGER_TIME_DELAY 1.677
#define FXTMP_MIN_TRIGGER_EVENT_DELAY 0
#define FXTMP_MAX_TRIGGER_EVENT_DELAY 0xffffffff
#define FXTMP_MAX_PERIODS 8388606
#define FXTMP_MAX_SAMPLES 4194303
#define FXTMP_MAX_DIGITIZE_EVENTS 4194304
#define FXTMP_MAX_DUTY_CYCLE_SAMPLES 2097152
#define FXTMP_MAX_EVENTS 0xffffffff
#define FXTMP_MAX_EXP_FREQ 80.0e+6
#define FXTMP_MIN_EXP_FREQ 1000.0
#define	FXTMP_MIN_EXP_FREQ_BY_COUNT 10.0

#define START_PIN  0x01
#define REF_PIN    0x02
#define TRIG_PIN   0x04

class FXTMP_DRIVER : public UTL_DRIVER
{

friend class FXTMP_GDT_Instrument;

    static FXTMP_DRIVER* FXTMPDriver;

    static	int HWTypeFXTMP ;
    static	int HWTypeFX1;
    static	int HWTypeFX2;
    static	int HWTypeFXHV;
    static	int HWTypeFXHS;
public:

    // constructor creates single object 
    FXTMP_DRIVER( void  );

	//	return the hardware type
	//
	static int  GetHardwareType( void ) { return HWTypeFXTMP ; }

        // create and register resource and properties
        void Initialize( UTL_DRIVER_MODE driver_mode);
	//	get board inventory from tester
	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
        
        // handle each event accordingly
        void ProcessEvent( UTL_DRIVER_EVENT driver_event );

private:
    void InitializeEntirePropertyCache (void);
};

class fxtmp_meas_element
    {
public:
    
    ~fxtmp_meas_element ();
    
    fxtmp_meas_element (UTL::PinM& dpin, UTL::PinM& rpin, UTL::PinM& tpin, int tmask, int pindex, bool site_serial, bool pin_serial);
   
    fxtmp_meas_element (const fxtmp_meas_element& me);
    
    fxtmp_meas_element ();
    
    fxtmp_meas_element (int tmask, bool site_serial, bool pin_serial);
    
    
    //protected:
    UTL::PinML DigPinML;
    UTL::PinML RefPinML;
    UTL::PinML TrigPinML;
    
    int   tmuMask;
    int   numpins;
    int   pinIndex[4];  // Maximum number of measurement pins
    bool  siteSerialize;
    bool  pinSerialize;
    };

#endif

