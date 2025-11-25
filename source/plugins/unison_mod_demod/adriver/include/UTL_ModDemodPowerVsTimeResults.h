#pragma once 
#include <Unison.h>
#include "UTL_ModDemodBaseResults.h"

namespace UTL {
    namespace APPS {

/// @brief PowerVsTimeResults is a Results class that retrieves the results computed by a PowerVsTimeCalc Setup.
class PowerVsTimeResults final : public BaseResults
{
    public:
    
    PowerVsTimeResults(const StringS &SetupName, const PinM &MeasurePin);
    /// @cond INTERNAL
    virtual ~PowerVsTimeResults();
    
    PowerVsTimeResults(const PowerVsTimeResults&) = delete;
    PowerVsTimeResults& operator=(PowerVsTimeResults&) = delete;
    PowerVsTimeResults(PowerVsTimeResults&& other) = delete;
    
    PowerVsTimeResults& operator=(PowerVsTimeResults&& a) = delete;
    /// @endcond
    
    /// @brief Retrieves the average power of a time domain envelope. Runs automatically as part of PowerVsTimeCalc
    FloatM GetAveragePower();
    
    /// @brief Retrieves the average power of a time domain envelope. Runs automatically as part of PowerVsTimeCalc
    /// 
    /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
    /// 
    FloatM GetAveragePower(const UnsignedS &CaptureNum);

    /// @brief Retrieves the peak power of a time domain envelope. Runs automatically as part of PowerVsTimeCalc
    FloatM GetPeakPower();
    
    /// @brief Retrieves the peak power of a time domain envelope. Runs automatically as part of PowerVsTimeCalc
    /// 
    /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
    /// 
    FloatM GetPeakPower(const UnsignedS &CaptureNum);

    void ReadAveragePower(FloatM1D &power);

    void ReadPeakPower(FloatM1D &power);

    // @cond INTERNAL
    private:
    class PowerVsTimeResultsImpl;

    auto result() -> PowerVsTimeResultsImpl*;
    auto result() const -> PowerVsTimeResultsImpl const*; 
    // @endcond
};    
    
    }
}