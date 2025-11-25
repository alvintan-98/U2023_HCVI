#include "RFCommonFunctions.h"

namespace RFFunctions
{

    FloatS Noise(PinML msrPins, FloatS msrLevel, FloatS msrFreq)
    {
        if(Trace) std::cout << "Noise(" <<msrPins << ", " << msrLevel << ", " << msrFreq << ")" << std::endl;
        FloatS rdgS = 0;

        // SetSource
        // Measure PowerMeter

        return rdgS;
    } // Noise

} // namespace RFFunctions

