#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This file provides the RuntimeManager for the PD3x instrument HW.
//
// It maintains per-instrument knowledge of what is loaded and executing on the HW.

#include <UnisonDriver.h>
#include "cosmlib/thread_support/AtomicCounter.h"
#include "primitives.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "testerbus/resource/ResourceManager.h"
#include "include/user/UnisonDriversCommon.h"
#include "VMemString.hxx"
#include "testerbus/hwaccess/HWContext.h"
#include "include/dev/UTLWaveformManager.h"
#include "EV_String.hxx"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/Mutex.h"
#include "dev/PinSupport.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/resource/Resource.h"
#include "config/phx_pd3x/PD3xGlobals.h"

namespace LTXC {
namespace PD3x {

    typedef enum {
        COMPLIANCE_MODE_INVALID, // need invalid state for test program unload and reload
        COMPLIANCE_MODE_12p5V,
        COMPLIANCE_MODE_25V
    } ComplianceMode;
    typedef EnumS<ComplianceMode>    ComplianceModeS;
    typedef EnumM<ComplianceMode>    ComplianceModeM;
    typedef EnumM1D<ComplianceMode>  ComplianceModeM1D;

    const double MAX_COMPLIANCE_MODE_12p5V(12.5);
    const double MIN_COMPLIANCE_MODE_12p5V(-12.5);
    const double MAX_COMPLIANCE_MODE_25V(25.0);
    const double MIN_COMPLIANCE_MODE_25V(-2.0);

    class RuntimeManager {
    private:
        //--------------------------------------
        // Internal Hw structure per instrument.
        class PerInstrumentInfo { // RuntimeManager::PerInstrumentInfo
            const Core::InstrumentInfo &_iInfo;

            ComplianceMode _complianceMode;
            int _boardRevision;

        public:
            PerInstrumentInfo(const Core::InstrumentInfo &iInfo);
            ~PerInstrumentInfo();

            const Core::InstrumentInfo &getInstrInfo() const { return _iInfo; }

            // return true if compliance mode is changed; otherwise, false
            bool setComplianceMode(ComplianceMode complianceMode);
            bool reEnforceComplianceMode();
            ComplianceMode getComplianceMode() const;        // returns _complianceMode
            void waitStatus(
                Core::Register &reg,
                const std::string &statItem,
                Core::HwStatus::Condition status,
                int timeout,
                int delay = 0);
            void setBoardRevision(int boardRevision) { _boardRevision = boardRevision; }
            int getBoardRevision() const { return _boardRevision; }

        private: // Disallow copies.
            PerInstrumentInfo(const PerInstrumentInfo&);
            PerInstrumentInfo &operator=(const PerInstrumentInfo&);
        }; // RuntimeManager::PerInstrumentInfo

        //------------------------------------------------------------
        typedef std::map<int, PerInstrumentInfo*> PerInstrTable; // index is SlotID.
        mutable Cosmos::Mutex _mutex;

        PerInstrTable  _instrTable;

        RuntimeManager(); // Singleton existence.
        ~RuntimeManager();
    public:
        static RuntimeManager &Reference(); // Get Singleton reference.

        // No wait for mode switching but it returns true if the mode changes
        // to allow caller knows if it needs to wait.
        bool setComplianceMode(int slot, const ComplianceModeS &complianceMode);
        bool getComplianceMode(int slot, ComplianceModeS &complianceMode) const;
        // The wait for mode switching is included
        bool setComplianceMode(const utl_IPinML &pins, const ComplianceModeS &complianceMode);
        bool reEnforceComplianceMode(const utl_IPinML &pins);
        bool getComplianceMode(const utl_IPinML &pins, ComplianceModeM1D & complianceMode) const;
        // this function inclues the 2 second wait, ADC reset, and MasterDac Cal reload
        void waitForComplianceModeSwitching(const utl_IPinML &pins);
        int getBoardRevision(int slot) const;
        bool getBoardRevision(const utl_IPinML &pins, IntM1D &boardRevision) const;

    private: // Disallow copies.
        RuntimeManager(const RuntimeManager&);
        RuntimeManager &operator=(const RuntimeManager&);
    }; // RuntimeManager

} // PD3x
} // LTXC
