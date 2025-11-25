#ifndef HSIO_TIMING_H
#define HSIO_TIMING_H

//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2011.  All rights reserved.
//
// File: hsio_timing.h
//
// Created:  Niraj Rangwala,  June, 2011
//
// Purpose: Support for HSIO timing tasks.
//
// History:
//
//------------------------------------------------------------------------------

#include <UnisonDriver.h>

#include <bitset>
// #include <reg_arrays.h>

// ---------------------------------------------------------------------------

typedef struct {
    unsigned int moonRefPeriod;
    unsigned int moon40_period;
    unsigned int moon20_period;
    unsigned int moon16_period;
    unsigned int moon40_sync_period;
    unsigned int moon40_sync_offset;
    unsigned int moon40_txp_phase;
    unsigned int moon40_tx_latency;
    unsigned int moon16_tx_offset;
    unsigned int moon16_tx_phase;
    unsigned int moon16_rx_offset;
    unsigned int moon16_rx_phase;
    unsigned int moon20_rx_offset;
    unsigned int moon20_rx_phase;
    unsigned int moon40_rx_latency;
    unsigned int oob_sysclks;
    unsigned int track_40eui;
} LapisMoonSettings;

// ---------------------------------------------------------------------------
// HSIO timing support
// 
// Note : All public APIs must be based on resource.
//        Private methods can be based on resource or boardIndex, sdIndex (lapisIndex).
// ---------------------------------------------------------------------------
class HsioTiming
{
public:
    // ---------------------------------------------------------------------------
    // Static method to return singleton instance of HsioTiming object
    // ---------------------------------------------------------------------------
    static HsioTiming *getInstance ();

    // ---------------------------------------------------------------------------
    // Method to cache the newly programmed RefClkPeriod value for given hsio resource
    // Note: Operates on HSIO board (32 resource) modularity
    // ---------------------------------------------------------------------------
    void SetHsioRefClkPeriod (const int boardResource, const double refClockPeriod);

    // ---------------------------------------------------------------------------
    // Method to get the last programmed RefClkPeriod value for given any hsio board resource
    // Note: Operates on HSIO board (32 resource) modularity
    // ---------------------------------------------------------------------------
    double GetHsioRefClkPeriod (const int resource) const;

    // ---------------------------------------------------------------------------
    // Method to set the last M/N/SubRate value for given hsio resource
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void SetHsioMNSubRateValue (const int resource, const int hsio_lapis_mnsubrate_value);

    // ---------------------------------------------------------------------------
    // Method to update the HSIO tester resource usage (HsioPinList) for the given Pgid
    // Used for identifying the resources to launch to HomeKeepAlive after the clock programming
    // ---------------------------------------------------------------------------
    void UpdateHsioResourceListUsage (const utl_IPinML &iPins);

    // ---------------------------------------------------------------------------
    // Method to clear the error flags for timing setup which needs reprogramming
    // ---------------------------------------------------------------------------
    void ClearFirstError ();

    // ---------------------------------------------------------------------------
    // Method to get the Hsio RefClk change flag for given hsio resource
    // Note: Operates on HSIO board (32 resource) modularity
    // ---------------------------------------------------------------------------
    bool HasHsioRefClkChanged (const int resource) const;

    // ---------------------------------------------------------------------------
    // Method to get the Lapis M/N/SubRate ratio change flag for given hsio resource
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    bool HasHsioRatioChanged (const int resource) const;

    // ---------------------------------------------------------------------------
    // Method to get the Lapis usage flag for given hsio resource
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    bool HasHsioLapisUsed (const int resource) const;

    // ---------------------------------------------------------------------------
    // Method to get the last M/N/SubRate value for given hsio resource
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    int GetHsioMNSubRateValue (const int resource) const;

    // ---------------------------------------------------------------------------
    // Method to reset the Lapis usage flag
    // Used at the end of clock programming to clear all board dirty usage bits
    // Also called at the end-of-test-program reset to clear the cache
    // ---------------------------------------------------------------------------
    void ResetLapisUsageArray (const bool endOfTestReset);

    // ---------------------------------------------------------------------------
    // Method to get a copy of the Lapis usage array HsioResourceList
    // Used by external program to access usage status of resources
    // ---------------------------------------------------------------------------
    void CopyLapisUsageArray (LTXC::Cosmos::BitMask &dest);

    // ---------------------------------------------------------------------------
    // Set the HSIO base (DDS) period. The expectation is that the init code
    // has the reference DDS already running, with it's period set to 2^30 hz.
    // This function just sets the main DDS for given hsio resource.
    // Note: Operates on HSIO board (32 resource) modularity
    // ---------------------------------------------------------------------------
    void SetBasePeriod (const int resource, const double period, const bool wait_to_lock = true);

    // ---------------------------------------------------------------------------
    // Program the clock and moon period, prepares Lapis (for given hsio resource) for clock start.
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void ProgramLapisClock (const int resource, const double userPeriod, const int N_Count, const int M_Count, const int subDiv);

    // ---------------------------------------------------------------------------
    // StartLapisClock Starts the Lapis (for given hsio resource) refclk.
    // This function programs all the used lapis channels identified by UpdateHsioResourceListUsage () call earlier.
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void StartLapisClock (const int resource);

    // ---------------------------------------------------------------------------
    // LaunchLapisHKA launches the SD/Lapis fpga resource into home keep alive (HKA)
    // This function launches all the used lapis channels to HKA, identified by UpdateHsioResourceListUsage () call earlier.
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void LaunchLapisHKA (const int resource);

    // ---------------------------------------------------------------------------
    // Dump of last used SD/Lapis clock registers for debug purpose
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void LapisDumpRegisters () const;

    // ---------------------------------------------------------------------------
    // Dump of SD/Lapis clock registers for debug purpose
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void LapisDumpRegisters (const int lapisFirstResource, double ddsPer) const;

    // ---------------------------------------------------------------------------
    // Returns the first error detected across all Sd/Lapis clock programming
    // ---------------------------------------------------------------------------
    int GetFirstError () const { return ErrorFlag; };

    // ---------------------------------------------------------------------------
    // Returns the first error detected on Sd/Lapis clock programming for given resource
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // When boardLevel == true, it returns first error status for the entier board
    // ---------------------------------------------------------------------------
    int GetFirstError (const int resource, const bool boardLevel = false) const;

    // ---------------------------------------------------------------------------
    // Method to return the tester channel usage for haio_lapis_index
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    int GetLapisChannelUsage (const int lapisIndex);

    // ---------------------------------------------------------------------------
    // Method to check and see if channels in this Lapis need to be launched into HKA.
    // If a test resource within this Lapis was not previously programmed, this
    // flag would be set.
    // ---------------------------------------------------------------------------
    bool IsHsioLapisLaunchNeeded (const int lapisIndex);

    // ---------------------------------------------------------------------------
    // Method to return handle used for given wfcId (previously set by SetMclHandle()).
    // Returns -1, if the wfcId did not register its MCL handle earlier.
    // ---------------------------------------------------------------------------
    int GetMclHandle (const int wfcId) const;

    // ---------------------------------------------------------------------------
    // Method to set the MCL handle used for given wfcId.
    // ---------------------------------------------------------------------------
    void SetMclHandle (const int wfcId, int mclHandle);

private:

    // ---------------------------------------------------------------------------
    // Sets the first error across all Sd/Lapis clock programming, if not set
    // ---------------------------------------------------------------------------
    int SetFirstError (int err) { return (ErrorFlag = (ErrorFlag == 0) ? err : ErrorFlag); };

    // ---------------------------------------------------------------------------
    // Sets the first error for given Sd/Lapis resource clock programming, if not set
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    int SetFirstError (const int resource, const int err, const bool boardLevel = false);

    // ---------------------------------------------------------------------------
    // Method to get the last programmed HsUiPeriod value for given Sd/Lapis
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    double GetHsioHsUiPeriod (const int lapisIndex);

    // ---------------------------------------------------------------------------
    // Method to cache the newly programmed RefClkPeriod value
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void SetHsioHsUiPeriod (const int lapisIndex, const double hsio_hsui_period);

    // ---------------------------------------------------------------------------
    // Method to convert the LapisChannelUsage for SLNCHCTL programming
    // LapisChannelUsage is obtained by GetLapisChannelUsage ()
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    int CovertLapisChannelsForSLNCHCTL (const int lapisChannelUsage, const bool add_wp = false);

    // ---------------------------------------------------------------------------
    // Internal APIs for computation and programming of clock module on the instrument
    // Note: Operates on HSIO SD/Lapis (16 resource) modularity
    // ---------------------------------------------------------------------------
    void CalcMoonParams (const double user_per, const int N_Count, const int M_Count, const int subrate, LapisMoonSettings &lms);
    void SetMoonRegisters (const int resource, const LapisMoonSettings &moons);
    int  LapisSubDivRegVal (const int subDivVal);
    void WaitForLapisSysClkLock (const int resource);
    bool WaitForLapisPllLock (const int resource);
    bool PollForState (const int reg_id, const int resource, const int mask, const int state);
    void ResetFifos (const int resource);
    bool VcoCalWorkaround (const int resource);
    void LapisCdrSetup (const int resource, const int subDiv);
    unsigned int Moon40TxpPhase (const int subrate);
    unsigned int Moon16RxPhase (const int subrate, const double moon16_period);
    unsigned int Moon20RxPhase (const int subrate, const double moon20_period, const double moon16_period);
    double TxLatencyEui (const int subrate);
    double RxLatencyEui (const int subrate, const double moon20_period, const double moon16_period);
    double OobLatencyHsui (const int subrate);
    double TrackLatency40Eui (const double period_in_ps, const int subrate);
    bool IsVcoHiRange (const double hsUi);

private:
    HsioTiming ();                                      // Constructor is private. Use getInstance () method to get instance.
    HsioTiming (const HsioTiming &other);               // Copy constructor (not implemented)
    HsioTiming &operator= (const HsioTiming &other);    // Assignment operator (not implemented)

    int MaxPhysicalInstrumentsPerSystem;
    int MaxLapisPerSystem;
    int MaxResourcePerSystem;
    bool CheckLapisLaunchNeeded;                        // flag to check if Lapis need to be launched due to change test channel usage

    // Start of class data members
    static HsioTiming *MyInstancePtr;                   // Static pointer to my singleton instance

    // Start of object data members
    int ErrorFlag;                                                // error status var
    std::vector<int> ErrorFlags;                                  // current error status per Lapis
    std::vector<double> HsioRefClkPeriods;                        // current RefClkPeriod setting per HSIO instrument
    std::vector<double> HsioHsUiPeriods;                          // current HsUi setting per Lapis
    std::vector<int> Hsio_M_N_SubRates;                           // current M/N/SubRate setting per Lapis
    std::map<int,int> WFCompilerMclHandles;                       // stores Mcl handle per wfcompiler for instrument row timing setup

    LTXC::Cosmos::BitMask HsioRefClkChanged;  // change status for RefClkPeriod setting per HSIO instrument
    LTXC::Cosmos::BitMask HsioRatioChanged;      // change status forM/N/SubRate setting per Lapis
    LTXC::Cosmos::BitMask HsioLapisUsageArray;   // indicates the whether given Lapis is used (true) or not (false)
    LTXC::Cosmos::BitMask HsioResourceList;   // bitset indicating the HSIO tester resource usage
    LTXC::Cosmos::BitMask HsioPrevResourceList;         // bitset of the previous resource list
    LTXC::Cosmos::BitMask HsioLapisLaunchNeeded;        // bitset indicating the HSIO Lapis needs to be launched

//    std::bitset<HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM> HsioRefClkChanged;  // change status for RefClkPeriod setting per HSIO instrument
//    std::bitset<HSIO_MAX_LAPIS_PER_SYSTEM> HsioRatioChanged;      // change status forM/N/SubRate setting per Lapis
//    std::bitset<HSIO_MAX_LAPIS_PER_SYSTEM> HsioLapisUsageArray;   // indicates the whether given Lapis is used (true) or not (false)
//    std::bitset<HSIO_MAX_RESOURCE_PER_SYSTEM> HsioResourceList;   // bitset indicating the HSIO tester resource usage

}; // HsioTiming

#endif // #ifndef HSIO_TIMING_H
