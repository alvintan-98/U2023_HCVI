#ifndef PAT_SETUP_CACHE_HXX
#define PAT_SETUP_CACHE_HXX

/***************************************************************************
	Copyright (C) LTX 2007. All rights reserved.

	Module: PatSetupCache.hxx

	Purpose: 

	History:
 ***************************************************************************/

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTER_CONFIG_H)
#endif

#ifndef BSO_HXX
#endif

#ifndef STAGE_DEPENDENCIES
#endif

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif


// PatSetupCache class for msdi cadence statements

#define EV_PATSETUP_NUM_GLTSA_WORDS (TOTAL_WAVEFORM_SETS / TOTAL_TIMING_SETS)
#define EV_PATSETUP_MAX_CACHE_PINS  1024
#define EV_MAX_SECTION_NO           16
#define EV_MAX_SYNCBUS_LINE         8
#define EV_MAX_A0_IDX_NO            (MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE)
#define EV_MAX_PINMODE_CACHE        512

class PatSetupCache : public BaseSharedObject {
 public:

    // Constructor
    PatSetupCache();
    
    // Destructor
    ~PatSetupCache();

    //-------------------------------------------------------------------------------------------------------------------
    // APIs
    //-------------------------------------------------------------------------------------------------------------------
    void UpdateHardwareWithCache ();    // Update the hardware on base of the current cache value.
    void UpdateHwTimingEventCache ();   // Update the hardware with Timing Event.
    void UpdateHwPeriodCache ();        // Update the hardware with Period cache
    void UpdateHwPinModeCache ();       // Update the hardware with PinMode Cache

    void ResetCache ();                 // Reset PatSetupCache
    void ResetPinMode ();               // Reset PinMode Cache
    void ResetTiming ();                // Reset PinEvent and Timing
    void ResetClock ();                 // Reset T0 C0 A0 Period

    // Update PatSetupCache with tg no and tg value
    void SetPinTimingEvent (int gltsa_no, int chan_no, reg_names reg_name, float tg_value, int site_no = 0);
    // Return the value saved in the PatSetupCahe for the given inputs. If no valid value is present, it returns TR_NO_FLOAT.
    float GetPinTiming (int gltsa_no, int chan_no, reg_names reg_name, int site_no = 0) const;

    // Update the T0 & C0 and A0
    void SetPeriodCache (int pltsa, const double t0_value, const double c0_value);
    void SetA0PeriodCache (int sync_ts_index, const double a0_value);
    // Return the value saved in the PatSetupCahe for the given inputs. If no valid value is present, it returns TR_NO_FLOAT in returned parameters.
    void GetPeriodCache (int pltsa, double &return_t0_value, double &return_c0_value) const;
    void GetA0PeriodCache (int ch_no, double &a0_value);

    // Update the Pin Mode Cache & Hardware
    void SetPinModeCache (const EV_Pgid pgid, ev_RTLS_driver_mode driver, ev_RTLS_strobe_mode strobe, ev_RTLS_pin_mode load);
    bool GetPinModeCache (int chan_no, ev_RTLS_driver_mode &driver, ev_RTLS_strobe_mode &strobe, ev_RTLS_pin_mode &load) const;
    bool GetPinModeCacheDirtyFlag (int chan_no = -1) const; // retrieve per-pin dirty flag (-1 retrieves the global flag)

    // ---------------------------------------------------------------------------
    // Used to dump the object contents under shmem command
    // ---------------------------------------------------------------------------
    void DebugDump (FILE *fout, int indent) const;

 private:
    // Methods
    bool GetGltsaFlag(int gltsa_no) const;
    void ResetGltsaFlag();

    int16 GetAllocSite(int ch_no) const;
    void  ResetAllocSite();

    bool GetGltsaPinFlag(int gltsa_no, int chan_no, int marker) const;
    void ResetGltsaPinFlag();
    void ResetPinTiming();
    void ResetPinEvent();

    void ResetT0Period();
    void ResetC0Period();
    void ResetA0Period();

    // Members
    // Waveset exception
    int64     GltsaFlag   [EV_PATSETUP_NUM_GLTSA_WORDS];                                         // GltsaFlag[0] = waveset 0 ~ 63, GltsaFlag[1] = waveset 64 ~ 127
    int16     AllocSite   [EV_PATSETUP_MAX_CACHE_PINS];                                          // 0 = No-site bit0 = site1 bit1 = site2 ...
    int8      GltsaPinFlag[TOTAL_WAVEFORM_SETS][EV_PATSETUP_MAX_CACHE_PINS];                     // 128 waveset & 1024 channels (8 bits, one for each TG, 4-drive, 4-compare)
    float     PinTiming   [TOTAL_WAVEFORM_SETS][EV_PATSETUP_MAX_CACHE_PINS][EVc_MAX_TG_MARKERS]; // 128 waveset & 1024 channels & (4 TGD / 4 TGR)
    reg_names PinEvent    [TOTAL_WAVEFORM_SETS][EV_PATSETUP_MAX_CACHE_PINS][EVc_MAX_TG_MARKERS]; // 128 waveset & 1024 channels & (4 TGD / 4 TGR)

    // T0 and C0 clock exception - Section base
    double T0SectionPeriod[TOTAL_GLOBAL_PERIODS][EV_MAX_SECTION_NO];
    double C0SectionPeriod[TOTAL_GLOBAL_PERIODS][EV_MAX_SECTION_NO];

    // A0 clock exception - Board base
    double A0Period[EV_MAX_A0_IDX_NO];                 // A0BdPeriod array contains the updated A0 period for each board.

    // PinMode exception - Channel base
    bool pinModeCacheDirtyFlag;                                     // global dirty flag for all channels
    bool pinModeCacheChanDirtyFlag[EV_PATSETUP_MAX_CACHE_PINS];     // per-pin dirty flag
    ev_RTLS_driver_mode driverCache[EV_PATSETUP_MAX_CACHE_PINS];    // driver mode exceptions per-channel
    ev_RTLS_strobe_mode strobeCache[EV_PATSETUP_MAX_CACHE_PINS];    // strobe mode exceptions per-channel
    ev_RTLS_pin_mode loadCache[EV_PATSETUP_MAX_CACHE_PINS];         // load mode exceptions per-channel
};

#endif /* of ifndef PAT_SETUP_CACHE_HXX */
