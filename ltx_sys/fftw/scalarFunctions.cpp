/*
 * Copyright (c) 2000 StepTech Inc.
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"

template <class T>
T RoundTemplate(T inVal)
{
	return( ((int)(inVal + 0.5)));
}
template <class T>
T CeilTemplate(T inVal)
{
	T iPart,outVal;
	iPart = (T)((int) inVal);
	if (inVal == iPart)
		outVal = inVal;
	else
		outVal = iPart + (T)1.0;
	return(outVal);
}

template <class T>
T VoltsTodBmTemplate (T volts, T impedance, bool Vrms)
{
// This function returns 10*log10(watts/mwatt), where watts = vrms^2/impedance
// In a 50ohm system 0.707 Vrms = +10.0dBm as a point of reference. The flag Vrms
// tells the function if the voltage argument is in rms or peak.

	if (Vrms)
		return((10.0*log10((volts*volts/impedance)/1.0e-3)));
	else
		return((10.0*log10((volts*volts/(impedance*2.0))/1.0e-3)));
}
template <class T>
T dBmToVoltsTemplate (T dBm, T impedance, bool Vrms )
{
// This function returns vrms from 10*log10(watts/mwatt), where watts = vrms^2/impedance
// In a 50ohm system +10.0dBm = 0.707 Vrms as a point of reference. The flag Vrms tells
// the function to return volts peak or volts rms

	if (Vrms)	
		return( (sqrt((pow(10.0,(dBm/10.0))*1.0e-3)*impedance)));
	else
		return( (sqrt((pow(10.0,(dBm/10.0))*1.0e-3)*impedance*2.0)));
}

template <class T>
T WattsTodBmTemplate (T watts, bool Pave)
{
// This function returns 10*log10(watts/mwatt), where watts = vrms^2/impedance
// In a 50ohm system 0.707 Vrms = +10.0dBm as a point of reference. The flag Pave
// tells the function if the watts argument is in peak or average power.

	if (Pave)
		return( (10.0*log10(watts/1.0e-3)));
	else
		return( (10.0*log10((watts/2.0)/1.0e-3)));  
}

template <class T>
T dBmToWattsTemplate (T dBm, bool Pave )
{
// This function returns watts from 10*log10(watts/mwatt), where watts = vrms^2/impedance
// In a 50ohm system +10.0dBm = 0.707 Vrms as a point of reference. The flag Pave tells
// the function to return peak or average power

	if (Pave)	
		return( (pow(10.0,(dBm/10.0))*1.0e-3));
	else
		return( (pow(10.0,(dBm/10.0))*1.0e-3)*2.0);
}

template <class T>
T DegToRadTemplate (T deg)
{
// This takes in a phase domain array in degrees and returns the phase domain array
	// in radians
	return( ((deg/180.0)*MLIB_PI));
}

template <class T>
T RadToDegTemplate (T rad)
{
// This takes in a phase domain array in degrees and returns the phase domain array
	// in radians
	return( ((rad/MLIB_PI)*180.0));
}
template <class T>
int NextPowerOf2Template(T number)
// This function returns the number if the input number is a power of 2 otherwise
// it returns the first power of 2 number greater than the input number.
{
	double z,exp;
	int value;

	z = log((double)number)/log(2.0);
	exp = (T)((int)(z));

	if (exp == z)
		value = (int)number;
	else
		value = (int)pow(2.0,exp+1.0);
	return(value);

}
template <class T>
int NextPowerOf2ExponentTemplate(T number)
// This function returns the exponent of 2^n where 2^n is greater than or equal to
// the input number
{
	double z,exp;
	int value;

	z = log((double)number)/log(2.0);
	exp = (T)((int)(z));
	if (exp==z)
		value = (int)exp;
	else
		value = (int)(exp+1.0);
	return(value);
}
template <class T>
T PowerGainTodBTemplate (T powerGain)
{
// This function returns dB gain of a power ratio.  
		return( (10.0*log10(powerGain)));
}
template <class T>
T VoltageGainTodBTemplate (T voltageGain)
{
// This function returns dB gain of a voltage ratio.  
		return( (20.0*log10(voltageGain)));
}
template <class T>
T dBToPowerGainTemplate (T dBGain)
{
// This function returns the linear power ratio of dBGain.  
		return( pow(10.0,(dBGain/10.0)));
}
template <class T>
T dBToVoltageGainTemplate (T dBGain)
{
// This function returns the linear voltage gain of dBGain.  
		return( pow(10.0,(dBGain/20.0)));
}
template <class T>
T ModuloTemplate(T inVal, T modulus)
{
	T intPart,fracPart;
// This function returns the fractional remainder of inVal divided by modulus 
	intPart = (T)((int)(inVal/modulus));
	fracPart = (inVal-(intPart*modulus));
	return( fracPart);
}

// define header functions using templates

double Round(double inVal)
{
	return(RoundTemplate(inVal));
}
float Round(float inVal)
{
	return(RoundTemplate(inVal));
}

double Ceil(double inVal)
{
	return(CeilTemplate(inVal));
}
float Ceil(float inVal)
{
	return(CeilTemplate(inVal));
}

double VoltsTodBm (double volts, double impedance, bool Vrms)
{
	return(VoltsTodBmTemplate (volts,impedance,Vrms));
}
float VoltsTodBm (float volts, float impedance, bool Vrms)
{
	return(VoltsTodBmTemplate (volts,impedance,Vrms));
}

double dBmToVolts (double dBm, double impedance, bool Vrms )
{
	return(dBmToVoltsTemplate (dBm, impedance, Vrms ));
}
float dBmToVolts (float dBm, float impedance, bool Vrms )
{
	return(dBmToVoltsTemplate (dBm, impedance, Vrms ));
}

double WattsTodBm (double watts, bool Pave)
{
	return(WattsTodBmTemplate (watts,Pave));
}
float WattsTodBm (float watts, bool Pave)
{
	return(WattsTodBmTemplate (watts,Pave));
}

double dBmToWatts (double dBm, bool Pave )
{
	return(dBmToWattsTemplate (dBm,Pave));
}
float dBmToWatts (float dBm, bool Pave )
{
	return(dBmToWattsTemplate (dBm,Pave));
}

double DegToRad (double deg)
{
	return(DegToRadTemplate(deg));
}
float DegToRad (float deg)
{
	return(DegToRadTemplate(deg));
}
double RadToDeg (double rad)
{
	return(RadToDegTemplate (rad));
}
float RadToDeg (float rad)
{
	return(RadToDegTemplate (rad));
}

int NextPowerOf2(double number)
{
	return(NextPowerOf2Template(number));
}
int NextPowerOf2(float number)
{
	return(NextPowerOf2Template(number));
}
int NextPowerOf2(int number)
{
	return(NextPowerOf2Template(number));
}

int NextPowerOf2Exponent(double number)
{
	return(NextPowerOf2ExponentTemplate(number));
}
int NextPowerOf2Exponent(float number)
{
	return(NextPowerOf2ExponentTemplate(number));
}
int NextPowerOf2Exponent(int number)
{
	return(NextPowerOf2ExponentTemplate(number));
}
double PowerGainTodB (double powerGain)
{
	return(PowerGainTodBTemplate(powerGain));
}
float PowerGainTodB (float powerGain)
{
	return(PowerGainTodBTemplate(powerGain));
}
double VoltageGainTodB (double voltageGain)
{
	return((double)VoltageGainTodBTemplate(voltageGain));
}
float VoltageGainTodB (float voltageGain)
{
	return(VoltageGainTodBTemplate(voltageGain));
}
double dBToPowerGain (double dBGain)
{
	return(dBToPowerGainTemplate(dBGain));
}
float dBToPowerGain (float dBGain)
{
	return(dBToPowerGainTemplate(dBGain));
}
double dBToVoltageGain (double dBGain)
{
	return(dBToVoltageGainTemplate(dBGain));
}
float dBToVoltageGain (float dBGain)
{
	return(dBToVoltageGainTemplate(dBGain));
}
double Modulo(double inVal, double modulus)
{
	return(ModuloTemplate(inVal,modulus));
}
float Modulo(float inVal, float modulus)
{
	return(ModuloTemplate(inVal,modulus));
}
