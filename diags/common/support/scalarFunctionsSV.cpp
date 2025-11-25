#include "UnisonDiag.h"
#include "vector"
#include "iomanip"
#include "fstream"
#include "mathConstants.h"

FloatS Round (FloatS inVal)
{
	double lValue = inVal;
	return(Round(lValue));
}
FloatS Ceil(FloatS inVal)
{
	double lValue = inVal;
	return(Ceil(lValue));
}
FloatS VoltsTodBm (FloatS volts, FloatS impedance, bool Vrms)
{
	double lValue = volts, lValue2 = impedance;
	return(VoltsTodBm(lValue,lValue2,Vrms));
}
FloatS dBmToVolts (FloatS dBm, FloatS impedance, bool Vrms )
{
	double lValue = dBm, lValue2 = impedance;
	return(dBmToVolts(lValue,lValue2,Vrms));
}
FloatS WattsTodBm (FloatS watts, bool Pave)
{
	double lValue = watts;
	return(WattsTodBm(lValue,Pave));
}
FloatS dBmToWatts (FloatS dBm, bool Pave )
{
	double lValue = dBm;
	return(dBmToWatts(lValue,Pave));
}

FloatS DegToRad (FloatS deg)
{
	double lValue = deg;
	return(DegToRad(lValue));
}
FloatS RadToDeg (FloatS rad)
{
	double lValue = rad;
	return(RadToDeg(lValue));
}

IntS NextPowerOf2(FloatS number)
{
	double lValue = number;
	return(NextPowerOf2(lValue));
}
IntS NextPowerOf2Exponent(FloatS number)
{
	double lValue = number;
	return(NextPowerOf2Exponent(lValue));
}
IntS NextPowerOf2(IntS number)
{
	int lValue = number;
	return(NextPowerOf2(lValue));
}
IntS NextPowerOf2Exponent(IntS number)
{
	int lValue = number;
	return(NextPowerOf2Exponent(lValue));
}

FloatS PowerGainTodB (FloatS powerGain)
{
	double lValue = powerGain;
	return(PowerGainTodB(lValue));
}
FloatS VoltageGainTodB (FloatS voltageGain)
{
	double lValue = voltageGain;
	return(VoltageGainTodB(lValue));
}
FloatS dBToPowerGain (FloatS dBGain)
{
	double lValue = dBGain;
	return(dBToPowerGain(lValue));
}
FloatS dBToVoltageGain (FloatS dBGain)
{
	double lValue = dBGain;
	return(dBToVoltageGain(lValue));
}
FloatS Modulo(FloatS inVal, FloatS modulus)
{
	double lValue = inVal, lValue2 = modulus;
	return(Modulo(lValue,lValue2));
}
