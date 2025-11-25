#ifndef SCALAR_FUNCTIONS_SV_H
#define SCALAR_FUNCTIONS_SV_H

#include "BasicVars.h"

UTL::FloatS Round (UTL::FloatS inVal);
UTL::FloatS Ceil(UTL::FloatS inVal);
UTL::FloatS VoltsTodBm (UTL::FloatS volts, UTL::FloatS impedance, bool Vrms);
UTL::FloatS dBmToVolts (UTL::FloatS dBm, UTL::FloatS impedance, bool Vrms );
UTL::FloatS WattsTodBm (UTL::FloatS watts, bool Pave);
UTL::FloatS dBmToWatts (UTL::FloatS dBm, bool Pave );
UTL::FloatS DegToRad (UTL::FloatS deg);
UTL::FloatS RadToDeg (UTL::FloatS rad);

UTL::IntS NextPowerOf2(UTL::FloatS number);
UTL::IntS NextPowerOf2Exponent(UTL::FloatS number);
UTL::IntS NextPowerOf2(UTL::IntS number);
UTL::IntS NextPowerOf2Exponent(UTL::IntS number);

UTL::FloatS PowerGainTodB (UTL::FloatS powerGain);
UTL::FloatS VoltageGainTodB (UTL::FloatS voltageGain);
UTL::FloatS dBToPowerGain (UTL::FloatS dBGain);
UTL::FloatS dBToVoltageGain (UTL::FloatS dBGain);
UTL::FloatS Modulo(UTL::FloatS inVal, UTL::FloatS modulus);
#endif
