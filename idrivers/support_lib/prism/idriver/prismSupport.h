#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers to AWGPRISM, DIGPRISM and MTXPRISM physical idrivers for PHX_PRISM

#include <cmath>                  // for round()
#include "dev/UTLDspSupport.h"    // for UTL_DSP_PR
#include "dev/UTLPropertyPM1D.h"
#include "dev/UTLPropertyS.h"

namespace LTXC {
    namespace PHX_PRISM {

        // -----------------------------------------------------------------
        // caches used in AWGPRISM_PR_PREPARE but cannot be part contained in it because they are to be modified in constant Validate()
        struct DdsSetting {
            double tone;
            double phase;
            double amplitude;
            double amplitudeHw;

            DdsSetting(double tone = 0.0, double phase = 0.0, double amplitude = 0.0, double amplitudeHw = 0.0) :
                tone(tone), phase(phase), amplitude(amplitude), amplitudeHw(amplitudeHw)
            { /* Intentionally left blank */ }
        };
        typedef std::vector<DdsSetting> DdsSettingList;

        struct ChannelSetting { // per channel resID
            // AWG:
            double offsetDc;
            double impedance;
            double impedanceFactor;
            double offsetCm;
            DSPOffsetModeS offsetMode;
            DdsSettingList ddsSettings;
            // DIG:
            unsigned points;
            unsigned utpAvg;
            unsigned loops;
            unsigned decimRatio;
            double srate;
            // AWG & DIG:
            double range;
            bool isPrepared;
            bool isSequence; // true if sequence, false if waveform
            StringS waveformOrSequenceName;
            bool isAwg;      // true if AWG channel, false if DIG channel

            ChannelSetting(double range = -DBL_MAX, double offsetDc = 0.0, double impedance = DBL_MAX, double impedanceFactor = 1.0, double offsetCm = 0.0, DSPOffsetModeS offsetMode = DSP_OFFSET_GROUND, bool isPrepared = false, unsigned points = 0, unsigned utpAvg = 1, unsigned loops = 1, unsigned decimRatio = 1, double srate = 0.0, bool isSequence = false, StringS waveformOrSequenceName = "") :
                range(range), offsetDc(offsetDc), impedance(impedance), impedanceFactor(impedanceFactor), offsetCm(offsetCm), offsetMode(offsetMode), isPrepared(isPrepared), points(points), utpAvg(utpAvg), loops(loops), decimRatio(decimRatio), srate(srate), isSequence(isSequence), waveformOrSequenceName(waveformOrSequenceName), ddsSettings()
            { /* Intentionally left blank */ }
        };
        typedef std::map<int, ChannelSetting> ChannelSettingMap; // <chan resID, ChannelSetting>

        // -----------------------------------------------------------------

        // ---------------------------------------------------------------------------
        // class PrismWaveformSupport - stores a global cache of waveform/sequence
        // settings per channel. Updated by AWG/DIG driver and used by GDTs.
        // For each channel, the testerbus resource id of the first resource is used
        // as the channel's unique identifier (resId)
        // ---------------------------------------------------------------------------
        class PrismWaveformSupport {
        public:
            // ---------------------------------------------------------------------------
            // One-time instantiator - one per driver
            // ---------------------------------------------------------------------------
            static PrismWaveformSupport *getAwgInstance();
            static PrismWaveformSupport *getDigInstance();

            // ---------------------------------------------------------------------------
            // Methods used to update the channelSettings for the given channel
            // ---------------------------------------------------------------------------
            void deleteChannelSetting(const int resId);
            void setChannelSettings(const int resId, const ChannelSetting &setting);
            void updateChannelSettingsPrepared(const int resId, const bool isPrepared);
            void updateChannelSettingsAmplitude(const int resId, const unsigned waveletIdx, const double amplitudeHw);

            // ---------------------------------------------------------------------------
            // Methods used to get ChannelSettings information for the given channel
            // ---------------------------------------------------------------------------
            ChannelSetting const &getChannelSetting(const int resId) const;
            bool isChannelPrepared(const int resId) const;

            // ---------------------------------------------------------------------------
            // ChannelSetting dumpers
            // ---------------------------------------------------------------------------
            void dumpChannelSetting(const int resId) const;
            void dumpAllChannelSettings() const;

        private:
            ChannelSettingMap channelSettings; // warning: use lock for thread safety
            PrismWaveformSupport();            // use getInstance() for singleton access
        };

        // ---------------------------------------------------------------------------
        // class PrismSupport - Idriver Support helper services
        // ---------------------------------------------------------------------------
        class PrismSupport {
        public:
            // ---------------------------------------------------------------------------
            // support service to convert the floating-point value to corresponding binary DAC value
            //     fval: floating point value to convert
            //     lsb : LSB value to use for conversion
            // Note: Adds 1/2 LSB to fval to round the value to always +ve side.
            // ---------------------------------------------------------------------------
            static unsigned convertDouble2Int(double fval, double lsb);

            // ---------------------------------------------------------------------------
            // support service to convert the floating-point value to corresponding binary DAC value
            //     dac_value: floating point value to convert
            //     dac_lsb  : LSB value to use for conversion
            // Note: Uses round() method to round the dac_value, so operates on both +ve and -ve conversion.
            // ---------------------------------------------------------------------------
            static unsigned int encodeDAC(double dac_value, double dac_lsb);

            // ---------------------------------------------------------------------------
            // support service to convert the binary ADC value to corresponding floating-point value
            //     adc_value: ADC binary value read from hardware
            //     lshift   : Position of the sign-bit (used for moving adc_value left to make it signed value)
            //     rshift   : How much to shift right once sign-bit extension has occured (typically sign-bit + offset)
            //     adc_lsb  : LSB value to use for conversion
            // ---------------------------------------------------------------------------
            static double decodeADC(int adc_value, unsigned int lshift, unsigned int rshift, double adc_lsb);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to a P-sided resource (instance%2 == 0)
            // ---------------------------------------------------------------------------
            static bool isPpin(int instance);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to a N-sided resource (instance%2 == 1)
            // ---------------------------------------------------------------------------
            static bool isNpin(int instance);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to an AP resource (instance%4 == 0)
            // ---------------------------------------------------------------------------
            static bool isAPpin(int instance);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to an AN resource (instance%4 == 1)
            // ---------------------------------------------------------------------------
            static bool isANpin(int instance);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to an BP resource (instance%4 == 2)
            // ---------------------------------------------------------------------------
            static bool isBPpin(int instance);

            // ---------------------------------------------------------------------------
            // returns true if the instance refers to an BN resource (instance%4 == 3)
            // ---------------------------------------------------------------------------
            static bool isBNpin(int instance);

            // ---------------------------------------------------------------------------
            // converts internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
            // ---------------------------------------------------------------------------
            static DSPWaveformTypeS UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType);

            // ---------------------------------------------------------------------------
            // returns max variation of PRISM instrument installed is the system
            // ---------------------------------------------------------------------------
            static int MaxPrismVariation();

            // ---------------------------------------------------------------------------
            // returns string representing decoded Propperty Descriptor value
            // ---------------------------------------------------------------------------
            static std::string DecodePropDesc(int desc);

            // ---------------------------------------------------------------------------
            // returns string representing decoded Propperty ValueType value
            // ---------------------------------------------------------------------------
            static std::string DecodeValueType(int value_type);

            // ---------------------------------------------------------------------------
            // Dumps basic property information (Id, Name, Desc, ValueType)
            // ---------------------------------------------------------------------------
            static void DumpBasicPropInfo(UTL_PROPERTY *prop);

            // ---------------------------------------------------------------------------
            // Dump property information (Basic + additional supported)
            // ---------------------------------------------------------------------------
            static void DumpPropInfo(UTL_PROPERTY *prop);

            // ---------------------------------------------------------------------------
            // Enable warning messages for changing MEMs switches while DACs are non-zero
            // ---------------------------------------------------------------------------
            static void EnableHotSwitchDetection();

            // ---------------------------------------------------------------------------
            // Disable warning messages for changing MEMs switches while DACs are non-zero
            // ---------------------------------------------------------------------------
            static void DisableHotSwitchDetection();

            // ---------------------------------------------------------------------------
            // Read the values of AWG VCM, VOS, and ASF DACs and give warning if non-zero
            // ---------------------------------------------------------------------------
            static void CheckAwgDacs(Core::Register &reg, const std::string &method);

            // ---------------------------------------------------------------------------
            // Read the value of DIG VCM DAC and give warning if non-zero
            // ---------------------------------------------------------------------------
            static void CheckDigDacs(Core::Register &reg, const std::string &method);

            // ---------------------------------------------------------------------------
            // Read either AWG or DIG DACs, based on the hardware type of the pin passed
            // ---------------------------------------------------------------------------
            static void CheckDacs(Core::Register &reg, const utl_PinSRec& pin, const int hwTypeAwg, const std::string &method);
        }; // class PrismSupport

        // ---------------------------------------------------------------------------

        struct ChannelResources {
            UTL::StringS APpin;
            UTL::StringS ANpin;
            UTL::StringS BPpin;
            UTL::StringS BNpin;
            UTL::StringS ALTPpin;
            UTL::StringS ALTNpin;
            UTL::StringS VCM1pin;
            UTL::StringS VCM2pin;
            UTL::StringS VCMALTpin;
        };

        // ---------------------------------------------------------------------------
        // class PrismAdapterboardSupport - Mapping PRISM resource to adapterboard pin name
        // ---------------------------------------------------------------------------
        class PrismAdapterboardSupport {
        public:
            // -----------------------------------------------------------------
            // One-time instantiator
            // -----------------------------------------------------------------
            static PrismAdapterboardSupport *getInstance();

            // -----------------------------------------------------------------
            // Goes through all adapterboard pins and for each channel, assigns
            // each resource (AP/AN/BP/etc...) to an adapterboard pin name
            // -----------------------------------------------------------------
            void InitializePinMap(const int hwTypeAwg, const int hwTypeDig, const int hwTypeAwgAlt, const int hwTypeDigAlt, const int hwTypeAwgVcm, const int hwTypeDigVcm, const int hwTypeAwgVcmAlt, const int hwTypeDigVcmAlt);

            // ---------------------------------------------------------------------------
            // Returns the adapterboard rsrc names (AP/AN/BP/etc...) for the given channel
            // ---------------------------------------------------------------------------
            const ChannelResources &GetChannelResources(const utl_PinSRec &pin) const;

            // ---------------------------------------------------------------------------
            // Dumper that displays all channel resources
            // ---------------------------------------------------------------------------
            void DumpChannelResources() const;

        private:
            // ---------------------------------------------------------------------------
            // Constructor [Use the getInstance() to return singleton object]
            // ---------------------------------------------------------------------------
            PrismAdapterboardSupport();

            // ---------------------------------------------------------------------------
            // Map of ChannelResources per channel
            // ---------------------------------------------------------------------------
            std::map<int, ChannelResources> channelResourcesMap;
        }; // class PrismAdapterboardSupport

        // ---------------------------------------------------------------------------

        // Helper class to get user pin type constraints and validate (amplitude,Vdc,Vcm) against it
        class PTConstraintHelper {
        public:
            PTConstraintHelper();
            virtual ~PTConstraintHelper();

            // get user pin type constraints (defaulted to UTL_VOID)
            void getPTConstraints(utl_PinSRec const &pinSRec, FloatS &csmin, FloatS &csmax);

        private:
            struct Constraint {
                FloatS csmin;
                FloatS csmax;

                Constraint(FloatS const &csmin, FloatS const &csmax) :
                    csmin(csmin), csmax(csmax) {
                }
            };
            typedef std::map<unsigned, Constraint> ConstraintMap; // map<pinTypeId, {csmin, csmax}>
            ConstraintMap constraints;

            PTConstraintHelper(PTConstraintHelper const &) = delete;
            PTConstraintHelper &operator=(PTConstraintHelper const &) = delete;
        };

        // ********** Prism Indexer Class **********
        // PRISMIndexer class: Used by PrismConnectState for per-channel cache
        class PRISMIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        public:
            PRISMIndexer(Core::InstrumentTypeInfo const &tInfoPRISM);
            ~PRISMIndexer();

            virtual int GetPinInstance(utl_PinSRec const &pinSRec) const;
            int GetNumInstances(int numInstances) const;
            void RegisterHwTypes(int hwTypeAwg, int hwTypeDig, int hwTypeAwgAlt, int hwTypeDigAlt, int hwTypeAwgVcm, int hwTypeDigVcm, int hwTypeAwgVcmAlt, int hwTypeDigVcmAlt);

        private:
            int itemsPerInstr;
            int HwTypeAwg;
            int HwTypeDig;
            int HwTypeAwgAlt;
            int HwTypeDigAlt;
            int HwTypeAwgVcm;
            int HwTypeDigVcm;
            int HwTypeAwgVcmAlt;
            int HwTypeDigVcmAlt;

            typedef std::vector<int> IndexOffsetBySlot; // [slot] = cache offset
            IndexOffsetBySlot slotOffset;
            int cacheSize;

            PRISMIndexer(PRISMIndexer const &) = delete;
            PRISMIndexer &operator=(PRISMIndexer const &) = delete;
        }; // class PRISMIndexer


        // ---------------------------------------------------------------------------

        // ********** Idriver Property helpers **********
        template<typename TBase, typename TValue>
            class PRISM_PR_NUM_MUX_PM1D : public TBase
        {
            typedef typename TBase::TFund TFund;
        public:
            PRISM_PR_NUM_MUX_PM1D(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, unsigned muxMax) :
                TBase(propertyId, usageFlags, maxRsrcPerBucket, init, muxMax),
                _min(mini), _max(maxi) {
            }

                void GetConstraints(TFund &mini, TFund &maxi) const {
                    mini = _min; maxi = _max; }

                // trick to be able to define template<> void xxx::Write(...)
                void Write(utl_IPinML const &pins, TValue const &value) {
                    TBase::Write(pins, value);
                }

        private:
                TFund _min, _max;
        };


        // ---------------------------------------------------------------------------

        typedef PRISM_PR_NUM_MUX_PM1D<UTL_PROPERTY_FLOAT_MUX_PM1D, FloatM1D> PRISM_PR_FLOAT_MUX_PM1D;
        typedef PRISM_PR_NUM_MUX_PM1D<UTL_PROPERTY_INT_MUX_PM1D, IntM1D> PRISM_PR_INT_MUX_PM1D;
        typedef PRISM_PR_NUM_MUX_PM1D<UTL_PROPERTY_UNSIGNED_MUX_PM1D, UnsignedM1D> PRISM_PR_UNSIGNED_MUX_PM1D;

        // Connect
        typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> PRISM_PR_CONNECT_STATE;
        typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_MODE> PRISM_PR_CONNECT_MODE;
        typedef UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION> PRISM_PR_RESOLUTION;

        // Sample Clock
        typedef UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> PRISM_PR_CLOCK_SOURCE;
        typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CLOCK_REF> PRISM_PR_CLOCK_REF;

        // Gain and Range
        double const DIGPRISM_RANGE_2V = 2.0;
        double const DIGPRISM_RANGE_1V = 1.0;
        double const DIGPRISM_RANGE_0p2V = 0.2;
        double const DIGPRISM_RANGE_MIN = -2.0;
        double const DIGPRISM_RANGE_MAX = DIGPRISM_RANGE_2V;
        double const DIGPRISM_RANGE_DEF = DIGPRISM_RANGE_MAX;

        double const AWGPRISM_RANGE_1V = 1.0;
        double const AWGPRISM_RANGE_0p5V = 0.5;
        double const AWGPRISM_RANGE_0p1V = 0.1;
        double const AWGPRISM_RANGE_MIN = -1.0;
        double const AWGPRISM_RANGE_MAX = AWGPRISM_RANGE_1V;
        double const AWGPRISM_RANGE_DEF = AWGPRISM_RANGE_MAX;

        // ---------------------------------------------------------------------------

        // Trigger
        typedef UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> PRISM_PR_TRIGGER_STATE;
        typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_EVENT> PRISM_PR_TRIGGER_EVENT;
        typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_SOURCE> PRISM_PR_TRIGGER_SOURCE;

        class PRISM_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_MUX_PM1D
        {
        public:
            PRISM_PR_TRIGGER_SYNCREF(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, unsigned muxMax, StringS init = "") :
                UTL_PROPERTY_STRING_MUX_PM1D(property_id, description, maxRsrcPerBucket, init, muxMax) {
            }
        };

        // ---------------------------------------------------------------------------

        class PRISM_PR_TRIGGER_SYNCLINE : public UTL_PROPERTY_INT_MUX_PM1D
        {
        public:
            PRISM_PR_TRIGGER_SYNCLINE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, int init, unsigned paths) :
                UTL_PROPERTY_INT_MUX_PM1D(property_id, description, maxRsrcPerBucket, init, paths)
            { /* Intentionally left blank */ }

            bool Validate(const utl_IPinML& pins, const IntM1D& syncRefLine) const;
        };

        // ---------------------------------------------------------------------------

        // Execution
        double const PRISM_TIMEOUT_MIN = 0.0;   // global property: do not modify
        double const PRISM_TIMEOUT_MAX = 120.0; // global property: do not modify
        double const PRISM_TIMEOUT_DEF = 1.0;   // global property: do not modify

        class PRISM_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
        {
        public:
            PRISM_PR_TIMEOUT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double init) :
                UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, init),
                _min(mini), _max(maxi)
            { /* Intentionally left blank */
            }
            void GetConstraints(double &mini, double &maxi) const
            {
                mini = _min; maxi = _max;
            }

        private:
            double _min, _max;
        };

        // ---------------------------------------------------------------------------

        // unsupported DSP properties, should be in dsp core
        // Connect

        // unsupported properties/apis

        // ---------------------------------------------------------------------------

        class UNSUPPORTED_PR_STRUCT_PINML : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            UNSUPPORTED_PR_STRUCT_PINML(int property_id, char const *boardName = "", char const *apiName = "");
            ~UNSUPPORTED_PR_STRUCT_PINML() { /* Intentionally left blank */ }

            bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;

        private:
            char const *const boardName;
            char const *const apiName;
        };

        // ---------------------------------------------------------------------------

        class UNSUPPORTED_PR_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            UNSUPPORTED_PR_FLOAT_PM1D(int property_id, int maxRsrcPerBucket, double init, char const *boardName = "", char const *apiName = "");
            ~UNSUPPORTED_PR_FLOAT_PM1D() { /* Intentionally left blank */ }

            bool Validate(utl_IPinML const &pins, FloatM1D const &value) const;
            void GetConstraints(double &min, double &max) const;

        private:
            char const *const boardName;
            char const *const apiName;
        };

        // ---------------------------------------------------------------------------

    } // namespace PHX_PRISM
} // namespace LTXC
