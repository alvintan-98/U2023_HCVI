#pragma once
#include <Unison.h>
#include <dev/UTLPropertyManager.h>
#include <algorithm>
#include <vector>
#include <set>
#include <string>

namespace UTL {
    namespace SureTest {
        class SureTestHelpers {
            public:
                static FloatS    ChooseMeasureRange(const PinML &pins, const VIMeasureTypeS &measure_type, const FloatS &measure_range, const FloatS &max_allowed, const LimitStruct &limits);
                static void      ChooseClampRange(const PinML &pins, const VIForceTypeS &force_type, const FloatS &measure_range, const FloatS &max_allowed, const LimitStruct &limits, FloatS &max_clamp, FloatS &min_clamp);
                static void      GetHighLowLimit(const LimitStruct &limits, FloatS &high_limit, FloatS &low_limit);
                static FloatS    GetRangeConstraint(const PinML &pins, const VIMeasureTypeS &measure_type);
                static void      GetClampConstraints(const PinML &pins, const VIForceTypeS &force_type, FloatS &max_upper_clamp, FloatS &min_upper_clamp, FloatS &max_lower_clamp, FloatS &min_lower_clamp);
                static StringS   CreateValueDisplay(const PinML &pins, const FloatM1D &value, const StringS &paramName="Value");
                static StringS   CreateValueDisplay(const TMResultM &value, const StringS &paramName="Result");
                static void      DisplayBasicData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const FloatS userMeasureDelay, const FloatM1D rowValue = UTL_VOID, const TMResultM1D rowResult = UTL_VOID);
                static void      DisplayBasicData(const PinML &pins, const PinML &refPins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const FloatS userMeasureDelay, const FloatM1D measValues = UTL_VOID, const FloatM1D refValues = UTL_VOID, const TMResultM1D rowResult = UTL_VOID);
                static void      DisplayBasicTmuData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &tabName, const StringS &footNote, const std::vector<std::string> &params, const UnsignedS userNumSamples, const FloatS userMeasureDelay, const FloatM1D rowValue = UTL_VOID, const TMResultM1D rowResult = UTL_VOID);
                static void      DisplaySamplesPlot(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, VIMeasureTypeS measureType, FloatS measureRange, const IntS numAverages, const FloatS userMeasureDelay, const FloatM1D &expectValue, const LimitStruct &limitStruct, const TMResultM1D &result= UTL_VOID);
                static void      DisplayPatternPerPinData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, const StringS &patternBurst);
                static void      DisplayPatternData(const PinML &pins, int rowNo, const StringS &workspaceName, const StringS &viewName, const StringS &footNote, const StringS &patternBurst);
                static StringS   GetParameter(int rowNo,  const StringS& parameter);
                static StringS   GetTag(int rowNo,  const StringS& parameter);
                static int       GetTagLength(const StringS& parameter);
                static bool      CheckSupportedInstruments(const PinML& pins, const std::set<std::string>& driverNames);
                static StringS   SupportedInstrumentsToStringS(const std::set<std::string>& driverNames);
                static void      AutoConnectToVM(const PinML& pins, const FloatS& vClamp);
                static void      AutoDisconnectFomVM(const PinML& pins);
                static void      TmuConnect(const PinML& pins);
                static void      TmuDisconnect(const PinML& pins);
                static bool      CheckUnits(const StringS& text, const std::string& unit);

            protected:
                static UnsignedS MultisiteMin(const UnsignedM &value);
                static IntS      MultisiteMin(const IntM &value);
                static FloatS    MultisiteMin(const FloatM &value);
                static UnsignedS MultisiteMax(const UnsignedM &value);
                static IntS      MultisiteMax(const IntM &value);
                static FloatS    MultisiteMax(const FloatM &value);
                static FloatS    GetFloatSFromBasicVar(const BasicVar &bv, const bool use_max = true);
                static UTL_PROPERTY_MANAGER* GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model);
            private:
                SureTestHelpers();
                static bool debugSureTestHelpers;
        };

        // returns values if minValue <= value <= maxValue, otherwise  minValue or maxValue
        template<typename T, typename Tmin, typename Tmax>
        T clip(T value, Tmin minValue, Tmax maxValue)
        {
            value = std::max((T) value, (T) minValue);
            return std::min((T) value, (T) maxValue);
        }
    }
}
