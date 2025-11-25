#pragma once
#include "UTL_ModDemodBaseCalc.h"

namespace UTL {
namespace APPS {

/// @brief PowerVsTimeCalc is a Calc class that computes the power envelope of an RF capture and computes envelope based measurements.
/*!
    Using the PowerVsTimeCalc, a user can set up an envelope calculation on captured time domain data and perform
    measurements on that data without explicitly reading back the capture samples.The calculation is started by passing 
    the object into the StartCalcs() api, and the results can be read back using the PowerVsTimeResults object.
    The calculation is performed in background threads, and the user can read back the results immediately after
    running StartCalcs or at a later time in the program, allowing other tasks to be performed while the calculation runs.
    
    A Calc object behaves like a global accessor to a calculation setup defined by an RF pin and a name string. Any time
    the user creates a calc object with an identical pin/string combination, it is modifying the same calculation setup.
    After StartCalcs is called using the object, the results can accessed with the corresponding Results object defined 
    using the same pin/string combination used for the calculation setup.
*/
class PowerVsTimeCalc final : public BaseCalc
{
    public:
    PowerVsTimeCalc(const StringS &SetupName, const PinM &MeasurePin);
    /// @cond INTERNAL
    virtual ~PowerVsTimeCalc();
    
    PowerVsTimeCalc(const PowerVsTimeCalc&) = delete;
    PowerVsTimeCalc& operator=(PowerVsTimeCalc&) = delete;
    PowerVsTimeCalc(PowerVsTimeCalc&& other) = delete;
    
    PowerVsTimeCalc& operator=(PowerVsTimeCalc&& a) = delete;
    /// @endcond
    
    /// @brief Sets the number of measure samples used for calculation.
    void SetCalcSamples(const UnsignedS &Samples);
    
    /// @brief Sets the number of expected captures to be processed by the calc.
    /// 
    /// Each capture will be treated as a separate calculation, with it's own set of
    /// results. The size of each capture will be determined by the number of samples
    /// set in the calc. This is designed to be used with the digitizer loop feature
    /// where a single RF measurement is started and the digitizer is triggered multiple
    /// times, taking a single capture each time, and saved as a continuous block of samples
    /// in memory. The most common use case is to set the number of of captures equal to the 
    /// number of digitizer loops in the measure setup, however they can be set independently,  
    /// allowing for flexibility in determining how the block of samples is processed.
    /// 
    /// This feature is only supported by certain results types, unsupported
    /// result types will run without error but give invalid data. Supported measurement
    /// types will be noted explicitly in the api description.
    void SetNumCaptures(const UnsignedS &NumCaptures);
    
    /// @cond INTERNAL
    private:
    class PowerVsTimeCalcImpl;
    auto calc() -> PowerVsTimeCalcImpl*;
    auto calc() const -> PowerVsTimeCalcImpl const*; 
    
    /// @endcond
};

}
}