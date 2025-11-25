/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef SCALAR_FUNCTIONS_H
#define SCALAR_FUNCTIONS_H
double Round(double inVal);
double Ceil(double inVal);
double VoltsTodBm (double volts, double impedance, bool Vrms);
double dBmToVolts (double dBm, double impedance, bool Vrms );
double WattsTodBm (double watts, bool Pave);
double dBmToWatts (double dBm, bool Pave );
double DegToRad (double deg);
double RadToDeg (double rad);
int NextPowerOf2(double number);
int NextPowerOf2Exponent(double number);
double PowerGainTodB (double powerGain);
double VoltageGainTodB (double voltageGain);
double dBToPowerGain (double dBGain);
double dBToVoltageGain (double dBGain);
double Modulo(double inVal, double modulus);

float Round (float inVal);
float Ceil(float inVal);
float VoltsTodBm (float volts, float impedance, bool Vrms);
float dBmToVolts (float dBm, float impedance, bool Vrms );
float WattsTodBm (float watts, bool Pave);
float dBmToWatts (float dBm, bool Pave );
float DegToRad (float deg);
float RadToDeg (float rad);
int NextPowerOf2(float number);
int NextPowerOf2Exponent(float number);
int NextPowerOf2(int number);
int NextPowerOf2Exponent(int number);

float PowerGainTodB (float powerGain);
float VoltageGainTodB (float voltageGain);
float dBToPowerGain (float dBGain);
float dBToVoltageGain (float dBGain);
float Modulo(float inVal, float modulus);
#endif
