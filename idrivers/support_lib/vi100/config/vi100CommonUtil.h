#pragma once
/**************************************************************************
 * (c) Copyright 2021-2024, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: vi100CommonUtil.h
//
// Purpose: Utility functions for use by VI100 diags and VI100 UT.
//
// For the Visio Diagrams (with the algorithm)
// See the "FI/MI New" Tab
// https://teams.microsoft.com/l/file/802FE5D2-ED23-441F-9340-DF1685617917?tenantId=eacc2a35-1498-4748-8d1f-03fb953672f8&fileType=vsd&objectUrl=https%3A%2F%2Fcohuinc.sharepoint.com%2Fsites%2FProjNG-VI%2FShared%20Documents%2FGeneral%2FPhase%204%20-%20Design-Verify%2FHW%2FBlock%20Diagrams%2FDCV%20Block%20Diagrams%20Old%20Format%20Rich.vsd&baseUrl=https%3A%2F%2Fcohuinc.sharepoint.com%2Fsites%2FProjNG-VI&serviceName=teams&threadId=19:a0c871f5a68a4978b9eea0776fb5a145@thread.tacv2&groupId=b9b0c9cb-7b43-49bf-a911-e766843e968c
//
//////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h"                   // for UTL::PinML
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "vi100BasicTable.h"
#include "vi/apps/VI.h"
#include <unordered_map>
#include <math.h>
#include <thread>
#include <chrono>
#include <atomic>

// ---------------------------------------------------------------------------
namespace LTXC { namespace Core { class HWContext; } } // forward declaration

class VI100_CommonUtil {
public:

    enum VI100SwitchState {
        DISCONNECT = 0,
        CONNECT = 1,
    };

    // CalBus to BackPlane
    enum VI100CalRly {
        HF                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_HF,
        LF                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_LF,
        HS                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_HS,
        LS                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_LS,
        GUARD                 = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_G,
        CALBUS_ALL            = HF | LF | HS | LS,
        CALBUS_ALL_WITH_GUARD = HF | LF | HS | LS | GUARD,
    };

    // Segment Connections
    enum VI100SwCalRly {
        SW_HS_LS = LTXC::PHX_VI100::SEG1::VIC::SW_CAL_HS_LS_CAL_L,
        SW_HF_LF = LTXC::PHX_VI100::SEG1::VIC::SW_CAL_HF_LF_CAL,
        SW_CAL_ALL = SW_HS_LS | SW_HF_LF,
    };

    //
    enum VI100KelvinSwitches {
        LS_GND = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_LS_GND_L,
        HS_LCL = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_HS_LCL,
        HS_LS  = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_HS_LS_L,
        KELVIN_RLY_ALL = LS_GND | HS_LCL | HS_LS,
    };

    // VI100 Channel Connections
    enum VI100IORly {
        HS_CLS  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HS_CLS_L,
        HF_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HF_CAL,
        HS_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HS_CAL_L,
        LS_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_LS_CAL_L,
        B_HF    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_B_HF,
        A_HF    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_HF,
        B_HS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_B_HS_L,
        A_HS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_HS_L,
        A_LS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_LS_L,
        IO_RLY_ALL = HS_CLS | HF_CAL | HS_CAL | LS_CAL | B_HF | A_HF | B_HS | A_HS | A_LS,
    };

    // Cal Resistor Set
    enum VI100CalRloadSet {
        HF_CAL_RLOAD      = 0,
        HS_CAL_RLOAD      = 1,
        HS_LS_MUX         = 2,
        CAL_RLOAD_ALL_SET = 3,
    };

    // This function connects the VI100 channel to Kelvin.
    // ARGS:
    //   pins
    //     specifies which VI100 channel to connect to the Kelvin.  The
    //     connection will be made for all channels represented in the
    //     pin list.
    //   kelvinSwitch
    //     Relays to be closed/open. Use the VI100KelvinSwitches enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.
    //    RETURN:
    //      Void.
    static void ConnectKelvinSwitches(utl_IPinML const &iPins, int kelvinSwitch, VI100SwitchState state);
    static void ConnectKelvinSwitches(const LTXC::Core::Resource &groupRsrc, int kelvinSwitch, VI100SwitchState state);

    // This function connects the VI100 channel to DutIO.
    // ARGS:
    //   pins
    //     specifies which VI100 channel to connect to DutIO.  The
    //     connection will be made for all channel  represented in
    //     the pin list.
    //   chSwitch
    //     Relays to be closed/open. Use the VI100IORly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.
    //    RETURN:
    //      Void.
    static void ConnectChannelSwitches(utl_IPinML const &iPins, int chSwitch, VI100SwitchState state);
    static void ConnectChannelSwitches(const LTXC::Core::Resource &groupRsrc, int chSwitch, VI100SwitchState state);

    // This function connects the VI100 segment to the board cal bus.
    // ARGS:
    //   pins
    //     specifies which VI100 segment to connect to the cal bus.  The
    //     connection will be made for all segment represented in the
    //     pin list.  Multiple pins on the same board (slot) will be ignored.
    //   segSwitch
    //     Relays to be closed/open. Use the VI100SwCalRly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.
    //    RETURN:
    //      Void.
    static void ConnectSegmentCalSwitches(utl_IPinML const &iPins, int segSwitch, VI100SwitchState state);
    // 07.31.2024 David Lam: caller manages hwc, callee manages setResource()
    static void ConnectSegmentCalSwitches(LTXC::Core::HWContext &hwc, int segSwitch, VI100SwitchState state);

    // This function connects the VI100 board cal bus to the backplane calbus.
    // ARGS:
    //   pins
    //     specifies which VI100 board to connect to the cal bus.  The
    //     connection will be made for all boards (slots) represented in the
    //     pin list.  Multiple pins on the same board (slot) will be ignored.
    //   calbusRly
    //     Relays to be closed/open. Use the VI100CalRly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.
    //    RETURN:
    //      Void. Error conditions are reported via UTL_ReportError.
    static void ConnectCalBusToBackplane(utl_IPinML const &iPins, int calbusRly, VI100SwitchState state);
    // 07.31.2024 David Lam: caller manages hwc, callee manages setResource()
    static void ConnectCalBusToBackplane(LTXC::Core::HWContext &hwc, int calbusRly, VI100SwitchState state);

    // This function connects the VI100 channel to the calResistor.
    // ARGS:
    //   pins
    //     specifies which cal resistor connect to the VI100 channel.  The
    //     connection will be made for all channels represented in the
    //     pin list. The resistor only connect to one channel at one time.
    //   resistor
    //     Relays to be closed/open. Use the actual resistor value to select
    //     resistor and choose only one resistor at a time.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.
    //    RETURN:
    //      Void.
    static void ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state);
    static void ConnectVI100CalResistor(const LTXC::Core::Resource &groupRsrc, double resistor, VI100SwitchState state);

    // Argument 'VI100CalRloadSet selSet' for single relay control.
    static void ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state, VI100CalRloadSet rlySet);
    // 07.31.2024 David Lam: caller manages hwc, callee manages setResource()
    static void ConnectVI100CalResistor(LTXC::Core::HWContext &hwc, double resistor, VI100SwitchState state, VI100CalRloadSet rlySet);

    // Checks if cal resistor is connected from cache and if the voltage is within range of maxVoltage for the resistor.
    // returns false if cal resistor is not connected for the given resource or if cal resistor is connected and the given voltage is within the max voltage allowed for the resistor.
    // returns true if cal resistor is connected and the given voltage is greater than the max voltage allowed for that resistor.
    // If the return value is false maxVoltage will contain the max allowed voltage if a resistor is connected.
    // If a resistor is not connected maxVoltage will contain the voltage value.
    // if the return value is true maxVoltage will contain the max voltage allowed across the resistor.
    static bool CheckOverVoltageForCalResistor(const LTXC::Core::ResourceItem &rsrcItem, double voltage, double &maxVoltage, double &resistorValue);

    static bool CheckOverCurrentForCalResistor(const LTXC::Core::ResourceItem &rsrcItem, double current, double &maxCurrent, double &resistorValue);

    // Clear the ACT_SETTLE_TIMEOUT bit in the ACT_SETTLE register.
    static void ClearActSettleTimeout(utl_IPinML const &iPins);
    static void ClearActSettleTimeout(const LTXC::Core::Resource &rsrcs);
    // LB_PRESENT Bypass
    static void LbPresentBypass(utl_IPinML const &iPins);
    static void LbPresentBypass(const LTXC::Core::Resource &rsrcs);
    static void LbPresentReset(utl_IPinML const &iPins);
    static void LbPresentReset(const LTXC::Core::Resource &rsrcs);
    static void LbPresentOverride(utl_IPinML const &iPins, bool overrideValue);
    static void LbPresentOverride(const LTXC::Core::Resource &rsrcs, bool overrideValue);

    // This function is copied from VI100_ProgrammableRailLinearity.cpp, the formula is provided from HW eng.
    // This function provides the Max/Min Pos/Neg Rail Range which is calculated from HW spec.
    static void GetRailSpec(double vOutSet, double &vsRailMin, double &vsRailMax, bool isPos);
};

namespace LTXC {
    namespace VI100_SUP_LIB {

        template<class T>
        T constexpr constmax(T const& a, T const& b)
        {
            return (a > b) ? a : b;
        }

        template<class T>
        T constexpr constmin(T const& a, T const& b)
        {
            return (a < b) ? a : b;
        }

        template <typename T, size_t LEN>
        size_t constexpr GetArrayLen(const T (&arr)[LEN]) { return sizeof(arr)/sizeof(T); }

        // Vclamp Twiddle is 0.25% + 0.25V
        double constexpr VI100_VCLAMPS_COERCION_RATIO(1.0025);
        double constexpr VI100_VCLAMPS_COERCION_OFFSET(0.25);
        // Iclamp Twiddle is 0.25% + 0.4% * Range (except on 5uA range is 0.25% + 0.8%* Range and 500nA is 0.25% + 4% * Range)
        double constexpr VI100_ICLAMPS_COERCION_RATIO(1.0025);
        double constexpr VI100_ICLAMPS_COERCION_OFFSET[] = { 0.040, 0.008, 0.004, 0.004, 0.004, 0.004, 0.004 }; // for each range
        double constexpr VI100_ICLAMPS_COERCION_MIN_RATIO(0.04);
        // TODO: not explicit enough since available force and measure vranges are differ
        double constexpr HW_VRANGE[] = { 1.25, 2.5, 5.0, 10.0, 25.0, 50.0, 100.0 };
        double constexpr HW_IRANGE[] = { 500e-9, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 500e-3 };
        size_t constexpr HW_VRANGE_ARRAY_SIZE = GetArrayLen(HW_VRANGE);
        size_t constexpr HW_IRANGE_ARRAY_SIZE = GetArrayLen(HW_IRANGE);
        double constexpr EPSILON = 1.0e-12;
        double constexpr VI100_WAVEFORM_TRGTIMER_OFFSET(2e-6);
        unsigned constexpr Expanded_10_percent_irngIdx = 1;

        // Cal limits are derived from the standard system checker limits. 
        // They include the max hardware overhead that can be calibrated 
        // These limits must be approved by HWENGR
        // Using for Focus Cal (Limits approved by Rich Liggiero)
        double constexpr mvdOffsetLimits[] = { 0.06,  // Unipolar 3V, Index 0
                                               0.06,  // Bipolar 3V,  Index 1
                                               0.12 };// Bipolar 6V   Index 2
        double constexpr fvOffsetLimits[] = { 0.1,  // 2.5V, Index 0
                                              0.2,  // 5V,   Index 1
                                              0.4,  // 10V,  Index 2
                                              1.0,  // 25V,  Index 3
                                              2.0,  // 50V,  Index 4
                                              4.0 };// 100V, Index 5
        double constexpr mvOffsetLimits[] = { 0.05,  // 1.25V, Index 0
                                               0.1,  // 2.5V,  Index 1
                                               0.2,  // 5V,    Index 2
                                               0.4,  // 10V,   Index 3
                                               1.0,  // 25V,   Index 4
                                               2.0,  // 50V,   Index 5
                                               4.0 };// 100V,  Index 6

        class HwFVRangeInfo {
            public:
                enum { Number = 6 }; // number of HW FVRanges (FCM_CSR:FV_RNG)
                enum : unsigned { DefaultMask = 0x7FFFFFFFUL };
                static double const MaxFullScaleValue;

                HwFVRangeInfo(double userValue); // construct by FV value

                bool IsValid  () const { return arrayIndex < Number; }
                bool IsInvalid() const { return !IsValid(); }
                unsigned GetIndex() const { return arrayIndex; } // return (FCM_CSR:FV_RNG - 1)
                unsigned GetFvRng() const { return arrayIndex + 1; }
                double   GetLSB  () const; // FV_REF:SET_VAL:LSB
                double   GetRange() const; // HW promoted FV range
                double   GetFullScaleValue() const; // Full scale value range

            protected:
                uint8_t arrayIndex; // keeps (FCM_CSR:FV_RNG - 1), ignored reserved (0)
        };

        class HwMVRangeInfo {
            public:
                enum { Number = 7 }; // number of HW MVRanges (FCM_CSR:MV_RNG)
                enum : unsigned { DefaultMask = 0x7FFFFFFFUL };
                static double const MaxFullScaleValue;

            public:
                HwMVRangeInfo(double userValue); // construct by MV value

                bool IsValid  () const { return range < Number; }
                bool IsInvalid() const { return !IsValid(); }
                unsigned GetIndex() const { return range; } // FCM_CSR:MV_RNG
                double   GetLSB  () const; // DIG_MV_DATA:LSB
                double   GetRange() const; // HW promoted MV range
                double   GetFullScaleValue() const; // Full scale value range

                // to/from DIG_MV_DATA:DATA[30:0]
                int ConvertDouble2Int(double val, unsigned mask = DefaultMask) const;
                double ConvertInt2Double(int val, unsigned mask = DefaultMask) const;

            protected:
                uint8_t range; // index of internal range info
        };

        class HwMVDRangeInfo {
            public:
                enum { Number = 3 }; // number of HW MVRanges (FCM_CSR:MVD_RNG)
                enum : unsigned { DefaultMask = 0x7FFFFFFFUL };
                static double const MaxFullScaleValue;

            public:
                // construct by MVD measure range and accuracy
                HwMVDRangeInfo(double measVRng, UTL::VI_ACCURACY_MODE accuracy);

                bool IsValid  () const { return range < Number; }
                bool IsInvalid() const { return !IsValid(); }
                unsigned GetIndex() const { return range; } // FCM_CSR:MVD_RNG
                double   GetLSB  () const; // DIG_MVD_DATA:LSB
                double   GetRange() const; // HW promoted MVD range
                double   GetFullScaleValue() const; // Full scale value range

                // to/from DIG_MVD_DATA:DATA[30:0]
                int ConvertDouble2Int(double val, unsigned mask = DefaultMask) const;
                double ConvertInt2Double(int val, unsigned mask = DefaultMask) const;

            protected:
                uint8_t range; // index of internal range info
        };

        // this class support ganging
        class HwIRangeInfo {
            public:
                enum { Number = 7 }; // number of HW IRanges (FCM_CSR:IRNG)

            public:
                // use ganged current value
                HwIRangeInfo(double userValue, unsigned gangFactor = 1, bool isFIrng = true);

                bool IsValid  () const { return range < Number; }
                bool IsInvalid() const { return !IsValid(); }
                unsigned GetIndex     () const { return range; } // FCM_CSR:IRNG
                double   GetRange     () const; // HW promoted current range
                int      GetGangFactor() const { return factor; }
                double   GetGangRange () const { return GetRange() * factor; } // return ganged range

                // spr 192277, force current range endpoints are not changed but Iclamp and Measure IRange endpoints for the 5uA range is expanded by 10%;
                // the other ranges endpoints remain unchanged in terms of FI, Iclamp and MI.
                double   IsExpanded()    const { return !isFIrng && GetIndex() == Expanded_10_percent_irngIdx; } // 5uA need expanded by 10%
                double   GetAllowRange() const { return IsExpanded() ? GetRange() * 1.1 : GetRange(); }
                double   GetAllowGangRange() const { return GetAllowRange() * factor; }

            protected:
                uint8_t range  : 4;
                uint8_t factor : 4; // gang factor
                bool isFIrng;
        };

        // this class support encode/decode MI data
        class HwMIRangeInfo: public HwIRangeInfo {
            public:
                enum : unsigned { DefaultMask = 0x7FFFFFFFUL }; // DIG_MI_DATA:DATA[30:0] mask

                // use MI ganged value
                HwMIRangeInfo(double userValue, unsigned gangFactor = 1):
                    HwIRangeInfo(userValue, gangFactor, false) {}

                double GetLSB() const; // DIG_MI_DATA:LSB
                // to/from DIG_MI_DATA:DATA[30:0]
                int ConvertDouble2Int(double val, unsigned mask = DefaultMask) const;
                double ConvertInt2Double(int val, unsigned mask = DefaultMask) const;
        };

        // TODO: need review, can we use HwIRangeInfo instead?
        uint32_t GetIrngIndex(const double userRange, const double gangFactor, bool isFIrng = true);
        double GetAcqTime(const double sampleCount, const double avgCount, const double delay, const bool shouldConsiderOptimization, bool printMsg = true);
        double GetAcqTime(const double sampleCount, const double avgCount, const double delay, const int mvdSampleInt, const bool shouldConsiderOptimization, bool printMsg = true);
        bool WillMeasureAcquisitionBeOptimized(const double sampleCount, const double avgCount, const double delay);
        bool WillMeasureAcquisitionBeOptimized(const double sampleCount, const double avgCount, const double delay, const int mvdSampleInt);

        class ClampsV
        {
        public:
            static constexpr double GetAdjustedClampVmax(const double clampVmax)
            {
                return (VI100_VCLAMPS_COERCION_RATIO * clampVmax + VI100_VCLAMPS_COERCION_OFFSET);
            }

            static constexpr double GetAdjustedClampVmin(const double clampVmin)
            {
                return (VI100_VCLAMPS_COERCION_RATIO * clampVmin - VI100_VCLAMPS_COERCION_OFFSET);
            }

            static constexpr double GetUnadjustedClampVmax(const double adjustedClampVmax)
            {
                return constmax(0.0, (adjustedClampVmax - VI100_VCLAMPS_COERCION_OFFSET) / VI100_VCLAMPS_COERCION_RATIO);
            }

            static constexpr double GetUnadjustedClampVmin(const double adjustedClampVmin)
            {
                return constmin(0.0, (adjustedClampVmin + VI100_VCLAMPS_COERCION_OFFSET) / VI100_VCLAMPS_COERCION_RATIO);
            }

            static uint32_t CalVclHiDac(const double adjustedClampVmax)
            {
                return constmin((uint32_t)(LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI >> LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_OFFSET),
                                (uint32_t)llround(adjustedClampVmax / LTXC::PHX_VI100::SEG1::VIC::VCL_REF_HI_LSB));
            }

            static uint32_t CalVclLoDac(const double adjustedClampVmin)
            {
                return constmin((uint32_t)(LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO >> LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_OFFSET),
                                (uint32_t)llround(adjustedClampVmin / LTXC::PHX_VI100::SEG1::VIC::VCL_REF_LO_LSB));
            }

            static uint32_t GetVclHi(const double clampVmax)
            {
                return CalVclHiDac(GetAdjustedClampVmax(clampVmax));
            }

            static uint32_t GetVclLo(const double clampVmin)
            {
                return CalVclLoDac(GetAdjustedClampVmin(clampVmin));
            }

            static uint32_t GetSlaveVclHi(const double forcev, const double railVmax)
            {
                return GetVclHi(std::min(railVmax, std::max(std::min(100.0, forcev * 1.5), 0.5)));
            }

            static uint32_t GetSlaveVclLo(const double forcev, const double railVmin)
            {
                return GetVclLo(std::max(railVmin, std::min(std::max(-45.0, forcev * 1.5), -0.5)));
            }
        };

        class ClampsI
        {
        public:
            static double GetAdjustedClampImax(const double clampPerCh, const double rng)
            {
                const unsigned rngIndex(HwIRangeInfo(rng).GetIndex());
                return constmax(VI100_ICLAMPS_COERCION_MIN_RATIO * rng, VI100_ICLAMPS_COERCION_RATIO * clampPerCh + VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng);
            }

            static double GetAdjustedClampImin(const double clampPerCh, const double rng)
            {
                const unsigned rngIndex(HwIRangeInfo(rng).GetIndex());
                return constmin(-VI100_ICLAMPS_COERCION_MIN_RATIO * rng, VI100_ICLAMPS_COERCION_RATIO * clampPerCh - VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng);
            }

            static double GetUnadjustedClampImax(const double adjustedClampImax, const double rng)
            {
                const unsigned rngIndex(HwIRangeInfo(rng).GetIndex());
                return constmax(0.0, (adjustedClampImax - VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng) / VI100_ICLAMPS_COERCION_RATIO);
            }

            static double GetUnadjustedClampImin(const double adjustedClampImin, const double rng)
            {
                const unsigned rngIndex(HwIRangeInfo(rng).GetIndex());
                return constmin(0.0, (adjustedClampImin + VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng) / VI100_ICLAMPS_COERCION_RATIO);
            }

            static double GetUnadjustedClampImax(const double adjustedClampImax, const double promotedRange, const double gangFactor)
            {
                const unsigned rngIndex(HwIRangeInfo(promotedRange, gangFactor).GetIndex());
                return constmax(0.0, (adjustedClampImax - VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * promotedRange) / VI100_ICLAMPS_COERCION_RATIO / gangFactor);
            }

            static double GetUnadjustedClampImin(const double adjustedClampImin, const double promotedRange, const double gangFactor)
            {
                const unsigned rngIndex(HwIRangeInfo(promotedRange, gangFactor).GetIndex());
                return constmin(0.0, (adjustedClampImin + VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * promotedRange) / VI100_ICLAMPS_COERCION_RATIO / gangFactor);
            }

            static uint32_t GetIclSrc(const double clampImax, const double promotedRange, const double gangFactor)
            {
                const unsigned rngIndex(HwIRangeInfo(promotedRange, gangFactor).GetIndex());
                return constmin((uint32_t)(LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC >> LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_OFFSET),
                                (uint32_t)llround(GetAdjustedClampImax(clampImax / gangFactor, promotedRange / gangFactor, rngIndex) / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB_arr[rngIndex]));
            }

            static uint32_t GetIclSnk(const double clampImin, const double promotedRange, const double gangFactor)
            {
                const unsigned rngIndex(HwIRangeInfo(promotedRange, gangFactor).GetIndex());
                return constmin((uint32_t)(LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK >> LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_OFFSET),
                                (uint32_t)llround(GetAdjustedClampImin(clampImin / gangFactor, promotedRange / gangFactor, rngIndex) / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB_arr[rngIndex]));
            }

        private:
            static double GetAdjustedClampImax(const double clampPerCh, const double rng, const unsigned rngIndex)
            {
                return constmax(VI100_ICLAMPS_COERCION_MIN_RATIO * rng, VI100_ICLAMPS_COERCION_RATIO * clampPerCh + VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng);
            }

            static double GetAdjustedClampImin(const double clampPerCh, const double rng, const unsigned rngIndex)
            {
                return constmin(-VI100_ICLAMPS_COERCION_MIN_RATIO * rng, VI100_ICLAMPS_COERCION_RATIO * clampPerCh - VI100_ICLAMPS_COERCION_OFFSET[rngIndex] * rng);
            }
        };

        class Waveform
        {
        public:
            static uint32_t GetNonArbWfAwgStart(const double wfStartValue, const UTL::VI_FORCE_TYPE forceType, const double forceRange)
            {
                if (forceType == UTL::VI_FORCE_V) return ((uint32_t)llround(wfStartValue/LTXC::PHX_VI100::SEG2::VIC::AWG_START_VAL_LSB_arr[HwFVRangeInfo(forceRange).GetIndex()])) & 0x0000FFFFUL;
                else return ((uint32_t)llround(wfStartValue/LTXC::PHX_VI100::SEG2::VIC::AWG_START_VAL_LSB_arr[HwIRangeInfo(forceRange).GetIndex()+(HwIRangeInfo(forceRange).Number-1)])) & 0x0000FFFFUL;
            }

            static uint32_t GetNonArbWfAwgEnd(const double wfStopOrPeakValue, const UTL::VI_FORCE_TYPE forceType, const double forceRange)
            {
                if (forceType == UTL::VI_FORCE_V) return ((uint32_t)llround(wfStopOrPeakValue/LTXC::PHX_VI100::SEG2::VIC::AWG_START_VAL_LSB_arr[HwFVRangeInfo(forceRange).GetIndex()])) & 0x0000FFFFUL;
                else return ((uint32_t)llround(wfStopOrPeakValue/LTXC::PHX_VI100::SEG2::VIC::AWG_START_VAL_LSB_arr[HwIRangeInfo(forceRange).GetIndex()+(HwIRangeInfo(forceRange).Number-1)])) & 0x0000FFFFUL;
            }

            static uint32_t GetRampWfAwgStepSz(const double wfStartValue, const double wfStopValue, const UTL::VI_FORCE_TYPE forceType, const double forceRange, const unsigned wfSamples)
            {
                if (forceType == UTL::VI_FORCE_V) return (uint32_t)llround(((wfStopValue-wfStartValue)/(wfSamples-1))/LTXC::PHX_VI100::SEG1::VIC::AWG_STEP_SZ_VAL_LSB_arr[HwFVRangeInfo(forceRange).GetIndex()]);
                else return (uint32_t)llround(((wfStopValue-wfStartValue)/(wfSamples-1))/LTXC::PHX_VI100::SEG1::VIC::AWG_STEP_SZ_VAL_LSB_arr[HwIRangeInfo(forceRange).GetIndex()+(HwFVRangeInfo(forceRange).Number)]);
            }

            static uint32_t GetTriWfAwgStepSz(const double wfStartValue, const double wfPeakValue, const UTL::VI_FORCE_TYPE forceType, const double forceRange, const unsigned wfSamples)
            {
                if (forceType == UTL::VI_FORCE_V) return (uint32_t)llround(((wfPeakValue-wfStartValue)/(wfSamples/2))/LTXC::PHX_VI100::SEG1::VIC::AWG_STEP_SZ_VAL_LSB_arr[HwFVRangeInfo(forceRange).GetIndex()]);
                else return (uint32_t)llround(((wfPeakValue-wfStartValue)/(wfSamples/2))/LTXC::PHX_VI100::SEG1::VIC::AWG_STEP_SZ_VAL_LSB_arr[HwIRangeInfo(forceRange).GetIndex()+(HwFVRangeInfo(forceRange).Number)]);
            }

            static uint32_t GetAwgNumPoints(const unsigned wfSamples, const UTL::VI_WAVEFORM_TYPE wfType)
            {
                if (wfType == UTL::VI_WAVEFORM_RAMP) return (uint32_t)llround(wfSamples);
                else return (uint32_t)llround(wfSamples/2);
            }

            static uint32_t GetWfAwgTrgTimer(double wfSampleRate)
            {
                if (wfSampleRate==0) wfSampleRate = 500000;
                return (uint32_t)llround((1/(wfSampleRate) - VI100_WAVEFORM_TRGTIMER_OFFSET)/LTXC::PHX_VI100::SEG1::VIC::AWG_TRG_TIMER_VAL_LSB);
            }
        };

        enum class FakeBusyType {
            CAPTURE_BSY,
            AWG_BSY
        };

        template <FakeBusyType TYPE>
        class FakeBusy {
            FakeBusy()
                : flag(false)
                , busyTimeUs(500)
            { }
            FakeBusy(const FakeBusy&) = delete;
            FakeBusy& operator = (const FakeBusy&) = delete;
            ~FakeBusy() = default;

            mutable std::atomic<bool> flag;
            std::chrono::steady_clock::time_point busyBegin;
            unsigned           busyTimeUs;
            Core::SitelessHwResource busyRsrcs;
            std::unordered_map<std::string, Core::Resource> namedBusyRsrcs;

        public:
            static FakeBusy& GetInstance() {
                static FakeBusy instance;
                return instance;
            }

            const Core::Resource& GetBusyRsrcs() const {
                return busyRsrcs;
            }

            const Core::Resource& GetBusyRsrcs(const std::string& name) const {
                static Core::Resource emptyRsrcs{};
                auto iteF = namedBusyRsrcs.find(name);
                return (iteF == namedBusyRsrcs.end()) ? emptyRsrcs : iteF->second;
            }

            void ResetBusyRsrcs(const Core::Resource& rsrcs = {}, const std::string& name = "") {
                busyRsrcs.clear();
                namedBusyRsrcs.clear();

                AddBusyRsrcs(rsrcs, name);
            }

            void AddBusyRsrcs(const Core::Resource& rsrcs, const std::string& name = "") {
                busyRsrcs += rsrcs;
                if (name.size())
                    namedBusyRsrcs[name] += rsrcs;
            }

            bool EnableBusy() {
                if (flag.load(std::memory_order_relaxed))
                    return false;
                else {
                    busyBegin = std::chrono::steady_clock::now();
                    flag.store(true, std::memory_order_release);
                    return true;
                }
            }

            void DisableBusy() {
                flag.store(false, std::memory_order_relaxed);
                return;
            }

            void SetBusyTimeUs(unsigned val) {
                busyTimeUs = val;
            }

            bool IsBusy() const {
                if (!flag.load(std::memory_order_acquire)) return false;

                const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
                const int64_t elapsedUs =  std::chrono::duration_cast<std::chrono::microseconds>(now - busyBegin).count();
                if (elapsedUs > (int64_t)busyTimeUs) {
                    flag.store(false, std::memory_order_relaxed);
                    return false;
                }

                return true;
            }
        };

        class VicDigTrStatSim {
        public:
            enum {
                BUSY = 1,
                UNARMED = 2,
                DIG_NOT_READY = 3,
            };

            static VicDigTrStatSim& GetInstance() {
                static VicDigTrStatSim instance;
                return instance;
            }

            const Core::Resource& GetRsrcsBusy() const {
                return rsrcBusy;
            }

            const Core::Resource& GetRsrcsUnarmed() const {
                return rsrcUnarmed;
            }

            const Core::Resource& GetRsrcDigNotReady() const {
                return rsrcDigNotReady;
            }

            void AddRsrcs(const Core::Resource& rsrcs, const int err) {
                if (err == BUSY) {
                    rsrcBusy |= rsrcs;
                }
                else if (err == UNARMED) {
                    rsrcUnarmed |= rsrcs;
                }
                else if (err == DIG_NOT_READY) {
                    rsrcDigNotReady |= rsrcs;
                }
            }

            void ClearAllRsrcs() {
                rsrcBusy.clear();
                rsrcUnarmed.clear();
                rsrcDigNotReady.clear();
            }

            bool Enable() {
                if (!flag.load(std::memory_order_relaxed)) {
                    flag.store(true, std::memory_order_relaxed);
                    return true;
                }
                return false;
            }

            void Disable() {
                flag.store(false, std::memory_order_relaxed);
            }

            bool IsEnable() const {
                return flag.load(std::memory_order_relaxed);
            }

        protected:
            VicDigTrStatSim() : flag(false) {}
            VicDigTrStatSim(const VicDigTrStatSim&) = delete;
            VicDigTrStatSim& operator = (const VicDigTrStatSim&) = delete;
            ~VicDigTrStatSim() = default;

            std::atomic<bool> flag;
            Core::SitelessHwResource rsrcBusy;        // SAMPLE_CNT:DIG_TR_ERR = 1
            Core::SitelessHwResource rsrcUnarmed;     // SAMPLE_CNT:DIG_TR_ERR = 2
            Core::SitelessHwResource rsrcDigNotReady; // SAMPLE_CNT:DIG_TR_ERR = 3
        };
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        class ActiveSettleControl {
        private:
            static ActiveSettleControl& _GetInstance();

            ActiveSettleControl();
            ~ActiveSettleControl() = default;
            ActiveSettleControl(const ActiveSettleControl&) = delete;
            ActiveSettleControl& operator = (const ActiveSettleControl&) = delete;

            bool settleEnabled;
            bool utInControl;
            bool isDcv;
            bool isUnitTestProgram; // LtxUnitTestProgram undefined in cmiService so need our own version.
            bool isTestKelvinProgram;

        public:
            static ActiveSettleControl& GetInstance() ;
            void SetActiveSettle();     // if utInControl return without doing work, else set settleEnabled appropriately. (Existing)
            bool SetActiveSettle(const unsigned& ActSettleTime_us);    // new, set utInControl to true.  Set settleEnabled appropriately.
            bool IsActiveSettleEnabled() const;
            void SetIsDcv(bool isUDSProgram);
            void SetIsUnitTestProgram(bool isUnitTestProg);
            void SetIsTestKelvinTestProgram(bool isUnitTestProg);
        };
#endif
        namespace N_AlarmInfo {
            using namespace UTL; //for the enum defined in VI.h

            constexpr unsigned UNKNOWN_ALARM = 1 << 31;
            constexpr unsigned DEF_ALARM_CONDITION = 0;

            //this checks if V is 1 << n;

            constexpr bool IsSingleSetBit(uint64_t VAL) {
                return (VAL!=0) && ((((VAL-1)^VAL) + 1) >> 1 == VAL);
            }

            template <uint64_t VAL>
                constexpr bool IsSingleSetBit() {
                return (VAL!=0) && ((((VAL-1)^VAL) + 1) >> 1 == VAL);
            }

            template <unsigned VAL>
                constexpr unsigned GenMask() {
                static_assert(IsSingleSetBit<VAL>(), "the value must be 1 << n");
                return VAL;
            }

            template <unsigned VAL1, unsigned VAL2, unsigned ... REST>
                constexpr unsigned GenMask() {
                static_assert(VAL1 < VAL2, "VAL2 must be greater than VAL1");
                return GenMask<VAL1>() | GenMask<VAL2, REST...>();
            }

            template <unsigned VAL>
                constexpr unsigned UnionMask() {
                return VAL;
            }

            template <unsigned VAL1, unsigned VAL2, unsigned... REST>
                constexpr unsigned UnionMask() {
                static_assert(!(VAL1&VAL2), "VAL1 and VAL2 should not contain any same bit");
                static_assert(VAL1 < VAL2, "VAL2 must be greater than VAL1");
                return UnionMask<VAL1>() | UnionMask<VAL2, REST...>();
            }

#define GEN_ENUM_INFO(e) e, #e

            //default: for the non-supported AlarmType
            template <VI_ALARMS E>
                struct AlarmConditionInfo {
                    static constexpr size_t sz = 0;
                    static constexpr unsigned mask = 0;
                };

            struct CondInfo {
                unsigned eV;
                const char *eStr;
                const char *reportStr;
                const char *dlogStr;
            };

            template <typename D>
                struct CRTPBase {
                    static constexpr bool isUnion = false;

                    static std::vector<const CondInfo*> GetCondition(unsigned conditions) {
                        std::vector<const CondInfo*> retVect;
                        retVect.reserve(D::sz);
                        for (size_t i = 0; i < D::sz; ++i)
                            if (conditions & D::table[i].eV)
                                retVect.push_back(&D::table[i]);
                        return retVect;
                    }

                    //single-bit value
                    static const CondInfo* GetCondInfo(unsigned cond) {
                        for (size_t i = 0; i < D::sz; ++i)
                            if (cond == D::table[i].eV)
                                return &D::table[i];
                        return nullptr;
                    }

                    static void Display() {
                        for (size_t i = 0; i < D::sz; ++i) {
                            const CondInfo& entry = D::table[i];
                            printf("%s = %d, msg: %s %s\n", entry.eStr, entry.eV, entry.reportStr, entry.dlogStr);
                        }
                    }
                };

            template <>
                struct AlarmConditionInfo<VI_ALARM_CLAMP_MAX>: public CRTPBase<AlarmConditionInfo<VI_ALARM_CLAMP_MAX>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_CLAMP_MAX_V     ) , " Y   ", "Vmax"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_CLAMP_MAX_I     ) , " Y   ", "Imax"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_CLAMP_MAX_V,
                    VI_ALARM_CONDITION_CLAMP_MAX_I>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_CLAMP_MIN>: public CRTPBase<AlarmConditionInfo<VI_ALARM_CLAMP_MIN>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_CLAMP_MIN_V     ) , " Y   ", "Vmin"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_CLAMP_MIN_I     ) , " Y  " , "Imin"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_CLAMP_MIN_V,
                    VI_ALARM_CONDITION_CLAMP_MIN_I>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_CLAMP>{
                static constexpr bool isUnion = true;
                static constexpr unsigned mask = UnionMask<
                    AlarmConditionInfo<VI_ALARM_CLAMP_MAX>::mask,
                    AlarmConditionInfo<VI_ALARM_CLAMP_MIN>::mask>();
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_GATE>: public CRTPBase<AlarmConditionInfo<VI_ALARM_GATE>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER               ) , " HC  ", "HC"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD            ) , " Y "  , "!LB"  },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED) , " Y "  , "HV"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT               ) , " Y   ", "Temp" },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT                  ) , " Y "  , "SFW"  },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED              ) , "!PV  ", "!PV"  },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT                    ) , " Y "  , "HS"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_OSCILLATION    ) , " Y  "  , "ASF:Osc"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_CLAMP          ) , " Y  "  , "ASF:Clamp" },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_RANGE          ) , " Y  "  , "ASF:Range" },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT        ) , " Y  "  , "ASF:Timeout" },
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER               ,
                    VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD            ,
                    VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED,
                    VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT               ,
                    VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT                  ,
                    VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED              ,
                    VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT                    ,
                    VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_OSCILLATION    ,
                    VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_CLAMP          ,
                    VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_RANGE          ,
                    VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT        >();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_TEMP>: public CRTPBase<AlarmConditionInfo<VI_ALARM_TEMP>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC) , " Cal  ", "Cal"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_TEMP_SENSOR_MALFUNCTIONED         ) , "Check " , "Check" },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_TEMP_EXCEEDED_VALID_REGION        ) , "Check " , "Check" },
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC,
                    VI_ALARM_CONDITION_TEMP_SENSOR_MALFUNCTIONED         ,
                    VI_ALARM_CONDITION_TEMP_EXCEEDED_VALID_REGION        >();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW>: public CRTPBase<AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_OVERFLOW_V    ) , " Y   ", "Vmax"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_OVERFLOW_I    ) , " Y   ", "Imax"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_OVERFLOW_VDIFF) , " Y   ", "Dmax"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_MEASURE_OVERFLOW_V    ,
                    VI_ALARM_CONDITION_MEASURE_OVERFLOW_I    ,
                    VI_ALARM_CONDITION_MEASURE_OVERFLOW_VDIFF>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>: public CRTPBase<AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_UNDERFLOW_V    ) , " Y   ", "Vmin"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_UNDERFLOW_I    ) , " Y  " , "Imin"},
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_UNDERFLOW_VDIFF) , " Y   ", "Dmin"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_MEASURE_UNDERFLOW_V    ,
                    VI_ALARM_CONDITION_MEASURE_UNDERFLOW_I    ,
                    VI_ALARM_CONDITION_MEASURE_UNDERFLOW_VDIFF>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_KELVIN_LOW>: public CRTPBase<AlarmConditionInfo<VI_ALARM_KELVIN_LOW>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_KELVIN_LOW) , " Y ", "KL"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_KELVIN_LOW>();
                static N_BasicTableDerivative::RsrcNumTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_KELVIN_HIGH>: public CRTPBase<AlarmConditionInfo<VI_ALARM_KELVIN_HIGH>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_KELVIN_HIGH) , " Y ", "KH"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_KELVIN_HIGH>();
                static N_BasicTableDerivative::RsrcNumTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER>: public CRTPBase<AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING                  ) , "Busy   ", "Busy"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_TRIGGER_CHANNEL_NOT_ARMED                ) , "!Armed ", "!Armed" },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_MEASURE_TRIGGER_NEGATIVE_TRIG_DELAY_NOT_COMPLETE ) , "-Delay ", "-Delay" },
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING                 ,
                    VI_ALARM_CONDITION_MEASURE_TRIGGER_CHANNEL_NOT_ARMED               ,
                    VI_ALARM_CONDITION_MEASURE_TRIGGER_NEGATIVE_TRIG_DELAY_NOT_COMPLETE>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER>: public CRTPBase<AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING) , "Busy   ", "Busy"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_SOURCE_TRIGGER_FREQ_TOO_HIGH           ) , "Freq   ", "Freq"   },
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_SOURCE_TRIGGER_CHANNEL_NOT_ARMED       ) , "!Armed ", "!Armed" },
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING,
                    VI_ALARM_CONDITION_SOURCE_TRIGGER_FREQ_TOO_HIGH           ,
                    VI_ALARM_CONDITION_SOURCE_TRIGGER_CHANNEL_NOT_ARMED       >();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_TRIGGER> {
                static constexpr bool isUnion = true;
                static constexpr unsigned mask = UnionMask<
                    AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER>::mask,
                    AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER >::mask>();
            };

            template <>
                struct AlarmConditionInfo<VI_ALARM_OVERCURRENT>: public CRTPBase<AlarmConditionInfo<VI_ALARM_OVERCURRENT>> {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CONDITION_OVERCURRENT_DETECTED     ) , "   Y   ", "Fclamp"},
                };
                static constexpr size_t sz = GetArrayLen(table);
                static constexpr unsigned mask = GenMask<
                    VI_ALARM_CONDITION_OVERCURRENT_DETECTED>();
                static N_BasicTableDerivative::AbsChnIdTable<unsigned> fakeAlarmTable;
            };

            //helper
            template <VI_ALARMS VAL>
                constexpr unsigned GenMaskIfSupported() {
                static_assert(IsSingleSetBit<VAL>(), "the value must be 1 << n");
                return AlarmConditionInfo<VAL>::mask ? VAL : 0;
            }

            template <VI_ALARMS VAL1, VI_ALARMS VAL2, VI_ALARMS... REST>
                constexpr unsigned GenMaskIfSupported() {
                static_assert(VAL1 < VAL2, "Ascending in value is requried");
                return GenMaskIfSupported<VAL1>() | GenMaskIfSupported<VAL2, REST...>();
            }

            //All the alarm types are put here do not mean they're all supported.
            //An alarm type XXX is supported iff. AlarmConditionInfo<XXX>::mask is not zero.
            //Once we define AlarmConditionInfo<XXX> for an alarm type well, it determines if
            // the alarm type is suporrted. CODE FOR SPEC EXISTS UNIQUELY.
            struct AlarmTypesInfo {
                static constexpr CondInfo table[] = {
                    {GEN_ENUM_INFO(VI_ALARM_CLAMP_MAX          ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_CLAMP_MIN          ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_CLAMP              ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_DUTY_CYCLE         ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_GATE               ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_UNDERCURRENT       ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_TEMP               ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_MEASURE_OVERFLOW   ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_MEASURE_UNDERFLOW  ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_TRANSIENT_HIGHLIMIT), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_TRANSIENT_LOWLIMIT ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_KELVIN_LOW         ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_KELVIN_HIGH        ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_TRIGGER            ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_MEASURE_TRIGGER    ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_SOURCE_TRIGGER     ), "", ""},
                    {GEN_ENUM_INFO(VI_ALARM_OVERCURRENT        ), "", ""},
                };

                static constexpr unsigned mask = GenMaskIfSupported<
                    VI_ALARM_CLAMP_MAX          ,
                    VI_ALARM_CLAMP_MIN          ,
                    VI_ALARM_CLAMP              ,
                    VI_ALARM_DUTY_CYCLE         ,
                    VI_ALARM_GATE               ,
                    VI_ALARM_UNDERCURRENT       ,
                    VI_ALARM_TEMP               ,
                    VI_ALARM_MEASURE_OVERFLOW   ,
                    VI_ALARM_MEASURE_UNDERFLOW  ,
                    VI_ALARM_TRANSIENT_HIGHLIMIT,
                    VI_ALARM_TRANSIENT_LOWLIMIT ,
                    VI_ALARM_KELVIN_LOW         ,
                    VI_ALARM_KELVIN_HIGH        ,
                    VI_ALARM_TRIGGER            ,
                    VI_ALARM_MEASURE_TRIGGER    ,
                    VI_ALARM_SOURCE_TRIGGER     ,
                    VI_ALARM_OVERCURRENT        >();
            };

#undef GEN_ENUM_INFO

            //======================== Unit Test zones Begin ============================================
            //supported alarm types
            static_assert(AlarmTypesInfo::mask & VI_ALARM_CLAMP_MAX          , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_CLAMP_MIN          , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_CLAMP              , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_GATE               , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_TEMP               , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_MEASURE_OVERFLOW   , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_MEASURE_UNDERFLOW  , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_KELVIN_LOW         , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_KELVIN_HIGH        , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_TRIGGER            , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_MEASURE_TRIGGER    , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_SOURCE_TRIGGER     , "");
            static_assert(AlarmTypesInfo::mask & VI_ALARM_OVERCURRENT        , "");
            //unsupported alarm types
            static_assert(!(AlarmTypesInfo::mask & VI_ALARM_DUTY_CYCLE         ), "");
            static_assert(!(AlarmTypesInfo::mask & VI_ALARM_UNDERCURRENT       ), "");
            static_assert(!(AlarmTypesInfo::mask & VI_ALARM_TRANSIENT_HIGHLIMIT), "");
            static_assert(!(AlarmTypesInfo::mask & VI_ALARM_TRANSIENT_LOWLIMIT ), "");
            //======================== Unit Test zones End   ============================================

            //raise the conditions. The set bits in alarmConditons will raise.
            void RaiseFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType, unsigned alarmConditions = ~UNKNOWN_ALARM);
            //clear the conditions. The set bits in alarmCondtitions will cause clearing.
            void ClearFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType, unsigned alarmConditions = ~UNKNOWN_ALARM);
            //get the conditions.
            unsigned GetFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType);

            struct TestPlayGround {
                void TestFun() {
                    AlarmConditionInfo<VI_ALARM_CLAMP_MAX          >::Display();
                    AlarmConditionInfo<VI_ALARM_CLAMP_MIN          >::Display();
                    //AlarmConditionInfo<VI_ALARM_CLAMP              >::Display();  //union
                    //AlarmConditionInfo<VI_ALARM_DUTY_CYCLE         >::Display();  //not supported
                    AlarmConditionInfo<VI_ALARM_GATE               >::Display();
                    //AlarmConditionInfo<VI_ALARM_UNDERCURRENT       >::Display();  //not supported
                    AlarmConditionInfo<VI_ALARM_TEMP               >::Display();
                    AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW   >::Display();
                    AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW  >::Display();
                    //AlarmConditionInfo<VI_ALARM_TRANSIENT_HIGHLIMIT>::Display();  //not supported
                    //AlarmConditionInfo<VI_ALARM_TRANSIENT_LOWLIMIT >::Display();  //not supported
                    AlarmConditionInfo<VI_ALARM_KELVIN_LOW         >::Display();
                    AlarmConditionInfo<VI_ALARM_KELVIN_HIGH        >::Display();
                    //AlarmConditionInfo<VI_ALARM_TRIGGER            >::Display();  //union
                    AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER    >::Display();
                    AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER     >::Display();
                    AlarmConditionInfo<VI_ALARM_OVERCURRENT        >::Display();

                    AlarmConditionInfo<VI_ALARM_CLAMP_MAX          >::Display();
                    AlarmConditionInfo<VI_ALARM_CLAMP_MIN          >::Display();
                    AlarmConditionInfo<VI_ALARM_GATE               >::Display();
                    AlarmConditionInfo<VI_ALARM_TEMP               >::Display();
                    AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW   >::Display();
                    AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW  >::Display();
                    AlarmConditionInfo<VI_ALARM_KELVIN_LOW         >::Display();
                    AlarmConditionInfo<VI_ALARM_KELVIN_HIGH        >::Display();
                    AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER    >::Display();
                    AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER     >::Display();
                    AlarmConditionInfo<VI_ALARM_OVERCURRENT        >::Display();
                }
            };
        } //end of namespace N_AlarmInfo
    } // VI100_SUP_LIB
} // LTXC
