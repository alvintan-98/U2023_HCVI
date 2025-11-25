#pragma once

/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "helios.h"
#include "testerbus/resource/ResourceMemory.h"

namespace LTXC {

    // ---------------------------------------------------------------------------
    // Helios timing support
    // ---------------------------------------------------------------------------
    class HeliosTiming
    {
    public:
        // ---------------------------------------------------------------------------
        // Static method to return singleton instance of HeliosTiming object
        // ---------------------------------------------------------------------------
        static HeliosTiming *GetInstance ();

        // ---------------------------------------------------------------------------
        // Method to set the MCL handle used for given pattern setup (setup_id)
        // ---------------------------------------------------------------------------
        void SetMclHandle (HeliosDriverType drv_type, int setup_id, int mcl_handle);

        // ---------------------------------------------------------------------------
        // Method to return handle used for given pattern setup (setup_id)
        // Returns -1, if the setup_id did not register its MCL handle earlier.
        // ---------------------------------------------------------------------------
        int GetMclHandle (HeliosDriverType drv_type, int setup_id) const;

        // ---------------------------------------------------------------------------
        // Method to set the data rate(s) for a given set of pins. This API sets 
        // data rate and commits the changes to hardware.
        // ---------------------------------------------------------------------------
        bool SetDataRate (const utl_IPinML &pins, const FloatM1D &data_rate_values);

        // ---------------------------------------------------------------------------
        // Method to obtaining the data rate(s) of a given set of pins. The data is
        // obtained from the Helios run time hardware manager. The value returned is
        // the currently active data rate value
        // ---------------------------------------------------------------------------
        bool GetDataRate (const utl_IPinML &pins, FloatM1D &data_rate_values) const;

        // ---------------------------------------------------------------------------
        // ValidDataRate is a parameter check routine for HELIOS::SV3D::SYS_DATA_RATE
        // ---------------------------------------------------------------------------
        bool ValidDataRate (const Core::Resource &res, const UTL::FloatM &data_rate);

        // ---------------------------------------------------------------------------
        // Method to commit the cached data-rate value to the Helios HW (via the 
        // RuntimeManager)
        // ---------------------------------------------------------------------------
        void ExecDataRate ();

        // ---------------------------------------------------------------------------
        // Method to validate and set the timing values to the Helios RuntimeManager
	// Also see ExecDataRate
        // ---------------------------------------------------------------------------
        void StageDataRate (const Core::SitelessHwResource &lanes, const UTL::FloatM &value);

        // ---------------------------------------------------------------------------
        // Method to dispatch various timing related setups 
        // ---------------------------------------------------------------------------
        void ExecTiming (int param, const utl_IPinML &pins, const UTL::FloatM &value);

        // ---------------------------------------------------------------------------
        // Method for processing StoredState events
        // ---------------------------------------------------------------------------
        bool ProcessSSEvent (int task, unsigned int ssid);

        // ---------------------------------------------------------------------------
        // Method for checking if usage model is Serdes.
        // ---------------------------------------------------------------------------
        static bool SerdesUsageModelCheck (const utl_IPinML &pins);

        // ---------------------------------------------------------------------------
        // Set the usage model for the specified lanes.
        // ---------------------------------------------------------------------------
        void SetUsageModel(const Core::SitelessHwResource &lanes, int usage);

    private:
        HeliosTiming ();                                         // Constructor is private. Use getInstance () method to get instance.
        HeliosTiming (const HeliosTiming &other);                // Copy constructor (not implemented)
        HeliosTiming &operator= (const HeliosTiming &other);     // Assignment operator (not implemented)
        static HeliosTiming *InstancePtr;                        // Static pointer to my singleton instance
        std::vector<std::map<int, int> > PatSetupMclHandles;     // Stores Mcl handle per driver type (HSI1x, HSI2x), per pattern setup, for instrument-row timing values

        // Stored State containers
        struct SSContents {
            int Param;
            LTXC::Core::Resource Res;
            UTL::FloatM Value;
            SSContents(int param, const LTXC::Core::Resource &res, const UTL::FloatM &value);
        };
        int CurrentSSId;                                         // if >= 0 then we are currently recording StoredStates
        std::vector<int> SSId2Index;                             // indexed by StoredState ID, contains local index
        std::vector<int> SSIdStack;                              // Available localids that were deleted
        std::vector<std::vector<SSContents> > SSContent;         // Content for StoredStates
    };
}
