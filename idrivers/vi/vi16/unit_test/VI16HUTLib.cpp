////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, Todor Petrov
// HUT for the VI16 driver
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include "Chicklet.h"
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

// This HUT uses the UILB with the corresponding chicklet. The chicklet is 
// applicable to OVI, VI16, VI16B, and HVVI. It has the following load:
// 1S-3.9k-1F-3.9k-9S-3.9k-9F-470-Ground
// 1S and 1F are the sence and force terminals for channel 1.
// 9S and 9F are the sence and force terminals for channel 9.
// There are 8 such loads on the chicklet for the corresponding pairs of 
// channels 1-9, 2-10, 3-11, ... 8-16
// The resistors' power rating is 1/16W. This means we can get up to 15.6V @ 4mA
// on the 3.9k and 5.4V @ 11.5mA on the 470.
// This means up to 33.08V @ 4mA on the low channels and 5.4V @ 11.5mA on the high
// channels.
// Note that the ground sense of the VI16 board is connected to a 211mV 
// potential on the chicklet, which affects the output current in FV mode
// Note that the resistors seem to be 5% and the test accuracy should be worse
// than that for everything that depends on it - MI in FV mode, MV with clamps 
// on in FV mode, etc. 

#define		Test_ChickletOn
#define		Test_EnableExtendedMode
#define		Test_AnalogPinBase
#define		Test_FVMVAverageAtomicSplit
#define		Test_FVMVAverageAtomic
//#define		Test_FVMVAverageAtomicVI16B
#define		Test_FVMVAverageComposite
#define		Test_FVMVSamplesAtomic
#define		Test_FVMVSamplesAtomicSplit
#define		Test_FVMVSamplesComposite
#define		Test_FVMVDiffAverageAtomicSplit
//#define		Test_FVMVDiffAverageAtomicSplitVI16B
#define		Test_FVMVDiffAverageAtomic
#define		Test_FVMVDiffAverageComposite
#define		Test_FVMVDiffSamplesAtomicSplit
#define		Test_FVMVDiffSamplesAtomic
#define		Test_FVMVDiffSamplesComposite
#define		Test_FVMVIAverageComposite
#define		Test_FVMVIAverageAtomicSplit
#define		Test_FVMVIAverageAtomic
//#define		Test_FVMVIAverageAtomicVI16B
#define		Test_FVMVISamplesAtomic
#define		Test_FVMVISamplesAtomicSplit
#define		Test_FVMVISamplesComposite
//#define		Test_FVMVISamplesCompositeVI16B
#define		Test_FIMVIAverageAtomicSplit
#define		Test_FIMVIAverageComposite
#define		Test_FIMVIAverageAtomic
//#define		Test_FIMVIAverageAtomicVI16B
#define		Test_FIMVISamplesAtomic
#define		Test_FIMVISamplesAtomicSplit
#define		Test_FIMVISamplesComposite
#define		Test_LocalMode
#define		Test_DelayAndSamples
#define		Test_TriggersAtomicSplit
#define		Test_TriggersCompositeSplit
#define		Test_VDiffTriggersAtomicSplit
#define		Test_VDiffTriggersComposite
#define		Test_Timeout
#define		Test_SerialAverageAtomic
#define		Test_SerialSamplesAtomic
#define		Test_VDiffSerialAverageAtomic
#define		Test_VDiffSerialSamplesAtomic
#define		Test_VM
#define		Test_ABUSConnection
#define		Test_FVMVSequence
#define		Test_FVMVDCtest
#define		Test_ChickletOff

// Load for pins 1..8:
const double LowPinsRload  = 2*3900 + 470;

// Load for pins 9..16:
const double HighPinsRload = 470;

// Ground sense voltage:
const double Vgs = 0.211;

struct test_values
{
	double 	force, force_range, 
    		high_clamp, low_clamp,
    		measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy;
    VICompensationTypeS comp;        
};

UTL::UTL_TIME UTL::TIME;

// Various accuracies in percent:
const double ACC1 = 0.05;
const double ACC2 = 0.1;
const double ACC3 = 0.2;
const double ACC4 = 0.7;

test_values FVMVTestValues[] = 
{
	{  1.9,		4, 	5e-6, 	-5e-6, 	2, 	5e-6, 	1.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ -1.9,		4, 	5e-5, 	-5e-5, 	2, 	5e-5,  -1.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{  3.9,		4, 	5e-4, 	-5e-4, 	4, 	5e-4, 	3.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ -3.9,		4, 	5e-3, 	-5e-3, 	4, 	5e-3,  -3.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{  7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,   7.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ -7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,  -7.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-6,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-5,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-4,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-3,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-2,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-6, -15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-5, -15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-4, -15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-3, -15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-2, -15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},

	{  1.9,		4, 	5e-6, 	-5e-6, 	2, 	5e-6, 	1.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ -1.9,		4, 	5e-5, 	-5e-5, 	2, 	5e-5,  -1.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{  3.9,		4, 	5e-4, 	-5e-4, 	4, 	5e-4, 	3.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ -3.9,		4, 	5e-3, 	-5e-3, 	4, 	5e-3,  -3.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{  7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,   7.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ -7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,  -7.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-6,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-5,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-4,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-3,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.1, 	-0.1,  16, 	5e-2,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-6, -15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-5, -15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-4, -15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-3, -15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{-15.9,	   16, 	0.1, 	-0.1,  16, 	5e-2, -15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
test_values FVMVTestValuesVI16B[] = 
{
	{  1.9,		4, 	5e-6, 	-5e-6, 	2, 	5e-6, 	1.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ -1.9,		4, 	5e-5, 	-5e-5, 	2, 	5e-5,  -1.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{  3.9,		4, 	5e-4, 	-5e-4, 	4, 	5e-4, 	3.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ -3.9,		4, 	5e-3, 	-5e-3, 	4, 	5e-3,  -3.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{  7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,   7.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-6,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-5,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-4,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-3,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-2,  15.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-6,  43.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-5,  43.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-4,  43.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-3,  43.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-2,  43.9,	ACC1, 0, 0, VI_COMP_MIN_SETTLING_TIME},

	{  1.9,		4, 	5e-6, 	-5e-6, 	2, 	5e-6, 	1.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ -1.9,		4, 	5e-5, 	-5e-5, 	2, 	5e-5,  -1.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{  3.9,		4, 	5e-4, 	-5e-4, 	4, 	5e-4, 	3.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ -3.9,		4, 	5e-3, 	-5e-3, 	4, 	5e-3,  -3.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{  7.9,		8, 	5e-2, 	-5e-2, 	8, 	5e-2,   7.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-6,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-5,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-4,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-3,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	   16, 	0.05,   -0.05,  16, 	5e-2,  15.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-6,  43.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-5,  43.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-4,  43.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-3,  43.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
	{ 43.9,	   44, 	0.05,   -0.05,  44, 	5e-2,  43.9,	ACC1, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

struct diff_test_values
{
	double 	force, force_range, ref_force, 
    		high_clamp, low_clamp,
    		measv_range, measi_range, meas_exp, meas_accuracy;
    VICompensationTypeS comp;        
};

diff_test_values FVMVDiffTestValues[] = 
{
	{  0.9,		4,	-1,	0.1,	-0.1,  	2, 	5e-2, 	1.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{  2.9,		4, 	-1, 0.1, 	-0.1,  	4, 	5e-2, 	3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{  6.9,		8, 	-1, 0.1, 	-0.1,  	8, 	5e-2,   7.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 14.9,	   16, 	-1, 0.1, 	-0.1,  16, 	5e-2,  15.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -0.9,		4,	1,	0.1,	-0.1,  	2, 	5e-2,  -1.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -2.9,		4, 	1,  0.1, 	-0.1,  	4, 	5e-2,  -3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -6.9,		8, 	1,  0.1, 	-0.1,  	8, 	5e-2,  -7.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{-14.9,	   16, 	1,  0.1, 	-0.1,  16, 	5e-2, -15.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
diff_test_values FVMVDiffTestValuesVI16B[] = 
{
	{  0.9,		4,	-1,	0.05,	-0.05,  2, 	5e-2, 	1.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{  2.9,		4, 	-1, 0.05, 	-0.05,  4, 	5e-2, 	3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{  6.9,		8, 	-1, 0.05, 	-0.05,  8, 	5e-2,   7.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 14.9,	   16, 	-1, 0.05, 	-0.05,  16, 5e-2,  15.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 42.9,	   44, 	-1, 0.05, 	-0.05,  44, 5e-2,  43.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -0.9,		4,	 1,	0.05,	-0.05,  2, 	5e-2,  -1.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -2.9,		4, 	 1, 0.05, 	-0.05,  4, 	5e-2,  -3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

test_values FVMVILowPinsValues[] = 
{
	{ 0.0331,  4, 5e-6, -5e-6,  2, 5e-6,  0.0331, ACC1,   4e-6, ACC4, VI_COMP_MIN_SETTLING_TIME},
	{ 0.3310,  4, 5e-5, -5e-5,  2, 5e-5,  0.3310, ACC1,   4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 3.3100,  4, 5e-4, -5e-4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 6.6200, 16, 5e-3, -5e-3,  8, 5e-3,  6.6200, ACC1,   8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{13.2400, 16, 5e-3, -5e-3, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 0.0331,  4, 5e-6, -5e-6,  2, 5e-6,  0.0331, ACC1,   4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{ 0.3310,  4, 5e-5, -5e-5,  2, 5e-5,  0.3310, ACC1,   4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 3.3100,  4, 5e-4, -5e-4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 6.6200, 16, 5e-3, -5e-3,  8, 5e-3,  6.6200, ACC1,   8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{13.2400, 16, 5e-3, -5e-3, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
// Clamps I:
	{  1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,   0.0331, ACC2,    4e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{  1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,   0.3310, ACC2,    4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  4.3100, 16,  4e-4,   -4e-4,  4, 5e-4,   3.3100, ACC2,    4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  7.6200, 16,  8e-4,   -8e-4,  8, 5e-3,   6.6200, ACC2,    8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3,  13.2400, ACC2,  1.6e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ -1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,  -0.0331, ACC2,   -4e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ -1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,  -0.3310, ACC2,   -4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ -4.3100, 16,  4e-4,   -4e-4,  4, 5e-4,  -3.3100, ACC2,   -4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ -7.6200, 16,  8e-4,   -8e-4,  8, 5e-3,  -6.6200, ACC2,   -8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{-14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3, -13.2400, ACC2, -1.6e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,   0.0331, ACC2,    4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{  1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,   0.3310, ACC2,    4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
	{  4.3100, 16,  4e-4,   -4e-4,  4, 5e-4,   3.3100, ACC2,    4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{  7.6200, 16,  8e-4,   -8e-4,  8, 5e-3,   6.6200, ACC2,    8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3,  13.2400, ACC2,  1.6e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ -1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,  -0.0331, ACC2,   -4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{ -1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,  -0.3310, ACC2,   -4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ -4.3100, 16,  4e-4,   -4e-4,  4, 5e-4,  -3.3100, ACC2,   -4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ -7.6200, 16,  8e-4,   -8e-4,  8, 5e-3,  -6.6200, ACC2,   -8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{-14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3, -13.2400, ACC2, -1.6e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
test_values FVMVILowPinsValuesVI16B[] = 
{
	{ 0.0331,  4, 5e-6, -5e-6,  2, 5e-6,  0.0331, ACC4,   4e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ 0.3310,  4, 5e-5, -5e-5,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 3.3100,  4, 5e-4, -5e-4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 6.6200,  8, 5e-3, -5e-3,  8, 5e-3,  6.6200, ACC1,   8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{13.2400, 16, 5e-3, -5e-3, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{33.0800, 44, 5e-3, -5e-3, 44, 5e-3, 33.0800, ACC1,   4e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 0.0331,  4, 5e-6, -5e-6,  2, 5e-6,  0.0331, ACC4,   4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{ 0.3310,  4, 5e-5, -5e-5,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 3.3100,  4, 5e-4, -5e-4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 6.6200,  8, 5e-3, -5e-3,  8, 5e-3,  6.6200, ACC1,   8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{13.2400, 16, 5e-3, -5e-3, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
	{33.0800, 44, 5e-3, -5e-3, 44, 5e-3, 33.0800, ACC1,   4e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
// Clamps I:
	{  1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,   0.0331, ACC4,    4e-6, ACC3, VI_COMP_MIN_SETTLING_TIME}, 
	{  1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,   0.3310, ACC4,    4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  4.3100,  8,  4e-4,   -4e-4,  4, 5e-4,   3.3100, ACC2,    4e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  7.6200,  8,  8e-4,   -8e-4,  8, 5e-3,   6.6200, ACC2,    8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3,  13.2400, ACC2,  1.6e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 36.0 /*34.0800*/, 44,  4e-3,   -4e-3, 44, 5e-3,  33.0800, ACC2,    4e-3, ACC2, VI_COMP_MIN_SETTLING_TIME}, //SPR151057
	{ -1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,  -0.0331, ACC4,   -4e-6, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ -1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,  -0.3310, ACC4,   -4e-5, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,   0.0331, ACC4,    4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{  1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,   0.3310, ACC4,    4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
	{  4.3100,  8,  4e-4,   -4e-4,  4, 5e-4,   3.3100, ACC2,    4e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{  7.6200,  8,  8e-4,   -8e-4,  8, 5e-3,   6.6200, ACC2,    8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 14.2400, 16,1.6e-3, -1.6e-3, 16, 5e-3,  13.2400, ACC2,  1.6e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
	{ 36.0 /*34.0800*/, 44,  4e-3,   -4e-3, 44, 5e-3,  33.0800, ACC1,    4e-3, ACC2, VI_COMP_MIN_OVERSHOOT},    //SPR151057
	{ -1.0331,  4,  4e-6,   -4e-6,  2, 5e-6,  -0.0331, ACC4,   -4e-6, ACC3, VI_COMP_MIN_OVERSHOOT},
	{ -1.3310,  4,  4e-5,   -4e-5,  2, 5e-5,  -0.3310, ACC4,   -4e-5, ACC2, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

test_values FVMVIHighPinsValues[] = 
{
	{ 5.4000, 16, 0.10, -0.10,  8, 0.10,  5.4000, ACC1, 0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 5.4000, 16, 0.10, -0.10,  8, 0.10,  5.4000, ACC1, 0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
// Clamps I:
	{ 6.4000, 16, 0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{-6.4000, 16, 0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ 6.4000, 16, 0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
	{-6.4000, 16, 0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC3, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
test_values FVMVIHighPinsValuesVI16B[] = 
{
	{ 5.4000, 8, 0.05, -0.05,  8, 0.05,  5.4000, ACC1, 0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 5.4000, 8, 0.05, -0.05,  8, 0.05,  5.4000, ACC1, 0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
// Clamps I:
	{ 6.4000, 8, 0.0115, -0.0115,  8, 0.05,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 6.4000, 8, 0.0115, -0.0115,  8, 0.05,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

test_values FIMVILowPinsValues[] = 
{
	{   4e-6,  5e-6,  2, - 2,  2, 5e-6,  0.0331, ACC1,   4e-6, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-5,  5e-5,  2, - 2,  2, 5e-5,  0.3310, ACC2,   4e-5, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-4,  5e-4,  4, - 4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ 1.6e-3,  5e-3, 15, -15, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-6,  5e-6,  2, - 2,  2, 5e-6,  0.0331, ACC1,   4e-6, ACC1, VI_COMP_MIN_OVERSHOOT},
	{   4e-5,  5e-5,  2, - 2,  2, 5e-5,  0.3310, ACC2,   4e-5, ACC1, VI_COMP_MIN_OVERSHOOT},
	{   4e-4,  5e-4,  4, - 4,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 1.6e-3,  5e-3, 15, -15, 16, 5e-3, 13.2400, ACC1, 1.6e-3, ACC1, VI_COMP_MIN_OVERSHOOT},
// Clamps V - very inaccurate at the 2V range:
	{   5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
	{   5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,  3.3100, ACC3,   4e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   1e-3,  5e-3,  6.6200, - 6.6200,  8, 5e-3,  6.6200, ACC3,   8e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   2e-3,  5e-3, 13.2400, -13.2400, 16, 5e-3, 13.2400, ACC3, 1.6e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-  5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,- 0.3310, ACC4,-  4e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
	{-  5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,- 3.3100, ACC3,-  4e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-  1e-3,  5e-3,  6.6200, - 6.6200,  8, 5e-3,- 6.6200, ACC3,-  8e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-  2e-3,  5e-3, 13.2400, -13.2400, 16, 5e-3,-13.2400, ACC3,-1.6e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
	{   5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,  3.3100, ACC3,   4e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   1e-3,  5e-3,  6.6200, - 6.6200,  8, 5e-3,  6.6200, ACC3,   8e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   2e-3,  5e-3, 13.2400, -13.2400, 16, 5e-3, 13.2400, ACC3, 1.6e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-  5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,- 0.3310, ACC4,-  4e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
	{-  5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,- 3.3100, ACC3,-  4e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-  1e-3,  5e-3,  6.6200, - 6.6200,  8, 5e-3,- 6.6200, ACC3,-  8e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-  2e-3,  5e-3, 13.2400, -13.2400, 16, 5e-3,-13.2400, ACC3,-1.6e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
test_values FIMVILowPinsValuesVI16B[] = 
{
	{   4e-6,  5e-6,  2, - 2,  2, 5e-6,  0.0331, ACC4,   4e-6, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-5,  5e-5,  2, - 2,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-4,  5e-4,  4, - 3,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ 1.6e-3,  5e-3, 15,  -3, 16, 5e-3, 13.2400, ACC2, 1.6e-3, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-3,  5e-3, 35,  -3, 44, 5e-3, 33.0800, ACC2,   4e-3, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{   4e-6,  5e-6,  2, - 2,  2, 5e-6,  0.0331, ACC4,   4e-6, ACC1, VI_COMP_MIN_OVERSHOOT},
	{   4e-5,  5e-5,  2, - 2,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC1, VI_COMP_MIN_OVERSHOOT},
	{   4e-4,  5e-4,  4, - 3,  4, 5e-4,  3.3100, ACC1,   4e-4, ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 1.6e-3,  5e-3, 15,  -3, 16, 5e-3, 13.2400, ACC2, 1.6e-3, ACC1, VI_COMP_MIN_OVERSHOOT},
	{   4e-3,  5e-3, 35,  -3, 44, 5e-3, 33.0800, ACC2,   4e-3, ACC1, VI_COMP_MIN_OVERSHOOT},
// Clamps V - very inaccurate at the 2V range:
//	{   5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC4, VI_COMP_MIN_SETTLING_TIME}, // Clamps don't like it around 0V
	{   5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,  3.3100, ACC3,   4e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   1e-3,  5e-3,  6.6200, - 3.0000,  8, 5e-3,  6.6200, ACC3,   8e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   2e-3,  5e-3, 13.2400, - 3.0000, 16, 5e-3, 13.2400, ACC3, 1.6e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   5e-3,  5e-3, 33.0800, - 3.0000, 44, 5e-3, 33.0800, ACC3,   4e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
//	{-  5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,- 0.3310, ACC4,-  4e-5, ACC4, VI_COMP_MIN_SETTLING_TIME}, // Clamps don't like it around 0V
	{-  5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,- 3.3100, ACC3,-  4e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
//	{   5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,  0.3310, ACC4,   4e-5, ACC4, VI_COMP_MIN_OVERSHOOT}, // Clamps don't like it around 0V
	{   5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,  3.3100, ACC3,   4e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   1e-3,  5e-3,  6.6200, - 3.0000,  8, 5e-3,  6.6200, ACC3,   8e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   2e-3,  5e-3, 13.2400, - 3.0000, 16, 5e-3, 13.2400, ACC3, 1.6e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   5e-3,  5e-3, 33.0800, - 3.0000, 44, 5e-3, 33.0800, ACC3,   4e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
//	{-  5e-5,  5e-5,  0.3310, - 0.3310,  2, 5e-5,- 0.3310, ACC4,-  4e-5, ACC4, VI_COMP_MIN_OVERSHOOT},// Clamps don't like it around 0V
	{-  5e-4,  5e-4,  3.3100, - 3.3100,  4, 5e-4,- 3.3100, ACC3,-  4e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

test_values FIMVIHighPinsValues[] = 
{
	{ 0.0115, 0.10, 7, -7,  8, 0.10, 5.4000, ACC1, 0.0115, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ 0.0115, 0.10, 7, -7,  8, 0.10, 5.4000, ACC1, 0.0115, ACC1, VI_COMP_MIN_OVERSHOOT},
// Clamps V:
	{ 0.014, 0.10, 5.4000, -5.4000,  8, 0.10, 5.4000, ACC3, 0.0115, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-0.014, 0.10, 5.4000, -5.4000,  8, 0.10,-5.4000, ACC3,-0.0115, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ 0.014, 0.10, 5.4000, -5.4000,  8, 0.10, 5.4000, ACC3, 0.0115, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-0.014, 0.10, 5.4000, -5.4000,  8, 0.10,-5.4000, ACC3,-0.0115, ACC3, VI_COMP_MIN_OVERSHOOT},
    {9999}
};

#if 0
test_values FIMVIHighPinsValuesVI16B[] = 
{
	{ 0.0115, 0.05, 7, -3,  8, 0.05, 5.4000, ACC2, 0.0115, ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ 0.0115, 0.05, 7, -3,  8, 0.05, 5.4000, ACC2, 0.0115, ACC1, VI_COMP_MIN_OVERSHOOT},
// Clamps V:
	{ 0.014, 0.05, 5.4000, -3.0000,  8, 0.05, 5.4000, ACC3, 0.0115, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ 0.014, 0.05, 5.4000, -3.0000,  8, 0.05, 5.4000, ACC3, 0.0115, ACC3, VI_COMP_MIN_OVERSHOOT},
    {9999}
};
#endif

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

#ifdef	Test_ChickletOn
TEST(ChickletOn)
{
	// Initialize chicklets
    Chicklet*  pchick;  
    for (int crate = 0; crate < 4; crate++)
    	for (int crate_slot = 1; crate_slot <= 21; crate_slot++)
    	{	
            pchick = new Chicklet(crate * 32 + crate_slot); 
            pchick->WritePort (0xFF); 
            delete pchick;
    	}

	// Set up test chicklet
    PinML vi16pins("allvi16pins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(vi16pins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;

#if 0
    PinML vi16bpins("allvi16bpins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(vi16bpins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;
#endif
}
#endif

#ifdef	Test_EnableExtendedMode
//TEST(EnableExtendedMode)
//{
//    PinML pins("allvi16bpins");
//    VI.Gate (pins, VI_GATE_OFF_LOZ);
//    VI.SetRailsV (pins, 44 V, -4 V);
//}
#endif

// Analog pins are one-based
#ifdef	Test_AnalogPinBase
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {3, 4}, {5, 6} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  std::cout << "VI16 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    std::cout << "VI16 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {3, 4, 5, 6};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    std::cout << "VI16 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif

#ifdef	Test_FVMVAverageAtomicSplit
TEST(FVMVAverageAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV average atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
                RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);	
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp);
            	measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp), measres);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif


#ifdef	Test_FVMVAverageAtomic
TEST(FVMVAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp), measres);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_FVMVAverageAtomicVI16B
TEST(FVMVAverageAtomicVI16B) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV average atomic API test (VI16B)...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvi16bpins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVTestValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValuesVI16B + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp), measres);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_FVMVAverageComposite 
TEST(FVMVAverageComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV average composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->force_range,
        	pvalues->high_clamp, pvalues->low_clamp);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE,        
        			pvalues->measv_range, 1, 5.04 usec);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp), measres);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_FVMVSamplesAtomic 
TEST(FVMVSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif


#ifdef	Test_FVMVSamplesAtomicSplit 
TEST(FVMVSamplesAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV samples atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_FVMVSamplesComposite 
TEST(FVMVSamplesComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV samples composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    UnsignedM1D meascount(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->force_range,
        	pvalues->high_clamp, pvalues->low_clamp);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        UnsignedM meascountval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,        
        			pvalues->measv_range, 10, 5.04 usec);        
				TIME.Wait (50.4 usec);
    			VI.ReadMeasureCount (lowpins[piter], meascountval, 10);
                meascount.SetValue(piter, meascountval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);

        CHECK(meascount == 10);
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif


#ifdef	Test_FVMVDiffAverageAtomicSplit 
TEST(FVMVDiffAverageAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff average atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measres(lowpins.GetNumPins());
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif

#ifdef	Test_FVMVDiffAverageAtomicSplitVI16B 
TEST(FVMVDiffAverageAtomicSplitVI16B) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff average atomic split API test (VI16B)...\n");
    int 		i;
    PinML 		lowpins("lowvi16bpins");
    PinML 		highpins("highvi16bpins");
    FloatM1D 	measres(lowpins.GetNumPins());
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVDiffTestValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValuesVI16B + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif

#ifdef	Test_FVMVDiffAverageAtomic 
TEST(FVMVDiffAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif

#ifdef	Test_FVMVDiffAverageComposite 
TEST(FVMVDiffAverageComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff average composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measres(lowpins.GetNumPins());
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
        			pvalues->measv_range, 1, 5.04 usec);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif

#ifdef	Test_FVMVDiffSamplesAtomicSplit 
TEST(FVMVDiffSamplesAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff samples atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif

#ifdef	Test_FVMVDiffSamplesAtomic 
TEST(FVMVDiffSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif


#ifdef	Test_FVMVDiffSamplesComposite 
TEST(FVMVDiffSamplesComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nFVMVDiff samples composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
        VI.SetBandwidthV (allpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
        VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}
#endif


#ifdef	Test_FVMVIAverageComposite 
TEST(FVMVIAverageComposite) 
{
	printf ("\nFVMVI average composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.Force (lowpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE,
                	pvalues->measi_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE,
                	pvalues->measv_range, 1, 5.04 usec);        

    	    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    	    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);

        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.Force (highpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE,
                	pvalues->measi_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE,
                	pvalues->measv_range, 1, 5.04 usec);        

    	    	VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    	    	VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVIAverageAtomicSplit 
TEST(FVMVIAverageAtomicSplit) 
{
	printf ("\nFVMVI average atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
        		VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        

    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
    			
                VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);

        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVIAverageAtomic 
TEST(FVMVIAverageAtomic) 
{
	printf ("\nFVMVI average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(lowpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
        	if (pvalues->force > pvalues->measv_exp)            
        		CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
	        else if (pvalues->force < pvalues->measv_exp)            
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
        	else    
        		CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }        
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(highpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	        if (pvalues->force > pvalues->measv_exp)            
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measv_exp)            
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else    
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }        
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVIAverageAtomicVI16B 
TEST(FVMVIAverageAtomicVI16B) 
{
	printf ("\nFVMVI average atomic API test (VI16B)...\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvi16bpins");
    PinML 		highpins("highvi16bpins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FVMVILowPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValuesVI16B + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (30 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);
    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);

		// Test alarms:
        alarms = VI.ReadAlarms(lowpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	        if (pvalues->force > pvalues->measv_exp)
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measv_exp)
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }
    }
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 50mA range:
    for (i = 0; FVMVIHighPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValuesVI16B + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(highpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	        if (pvalues->force > pvalues->measv_exp)
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
	        else if (pvalues->force < pvalues->measv_exp)
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }
	}

    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVISamplesAtomic 
TEST(FVMVISamplesAtomic) 
{
	printf ("\nFVMVI samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

    	VI.MeasureISamples (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    	VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

    	VI.MeasureISamples (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    	VI.MeasureVSamples (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVISamplesAtomicSplit 
TEST(FVMVISamplesAtomicSplit) 
{
	printf ("\nFVMVI samples atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceV (lowpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
        		VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        

    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        

    			VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVISamplesComposite 
TEST(FVMVISamplesComposite) 
{
	printf ("\nFVMVI samples composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

    // Low pins:
    for (i = 0; FVMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.Force (lowpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        

    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.Force (highpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FVMVISamplesCompositeVI16B 
TEST(FVMVISamplesCompositeVI16B) 
{
	printf ("\nFVMVI samples composite API test (VI16B)...\n");
    int 		i;
    PinML 		lowpins("lowvi16bpins");
    PinML 		highpins("highvi16bpins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

    // Low pins:
    for (i = 0; FVMVILowPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVILowPinsValuesVI16B + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.Force (lowpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        

    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 100mA range:
    for (i = 0; FVMVIHighPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValuesVI16B + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.Force (highpins, VI_FORCE_V, 
        	pvalues->force - Vgs, pvalues->force_range,
            pvalues->high_clamp, pvalues->low_clamp);
		// The following delay is needed because the load current slows down 
        // the output stage capacitor charge and the queued delays cannot
        // account for the load current. This affects mostly the low ranges.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
				TIME.Wait (50.4 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVIAverageAtomicSplit 
TEST(FIMVIAverageAtomicSplit) 
{
	printf ("\nFIMVI average atomic split API test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
        		VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
    			VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif


#ifdef	Test_FIMVIAverageComposite 
TEST(FIMVIAverageComposite) 
{
	printf ("\nFIMVI average composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The V range is needed for the clamps.
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.Force (lowpins, VI_FORCE_I, 
        	pvalues->force, pvalues->force_range,
            pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE,
        			pvalues->measi_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE,
        			pvalues->measv_range, 1, 5.04 usec);        

		    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
		    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp -Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp -Vgs, measresv, 
      		fabs((pvalues->measv_exp -Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp -Vgs), measresv);
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The V range is needed for the clamps.
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
    	VI.Force (highpins, VI_FORCE_I, 
        	pvalues->force, pvalues->force_range,
            pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE,
        			pvalues->measi_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE,
        			pvalues->measv_range, 1, 5.04 usec);        
    			VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measv_exp -Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp -Vgs, measresv, 
      		fabs((pvalues->measv_exp -Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp -Vgs), measresv);
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVIAverageAtomic 
TEST(FIMVIAverageAtomic) 
{
	printf ("\nFIMVI average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(lowpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
    	    if (pvalues->force > pvalues->measi_exp)            
	        	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measi_exp)            
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else    
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }        
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(highpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
    	    if (pvalues->force > pvalues->measi_exp)            
	        	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measi_exp)            
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else    
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }        
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVIAverageAtomicVI16B 
TEST(FIMVIAverageAtomicVI16B) 
{
	printf ("\nFIMVI average atomic API test (VI16B)...\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvi16bpins");
    PinML 		highpins("highvi16bpins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    // Low pins:
    for (i = 0; FIMVILowPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValuesVI16B + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);

		// Test alarms:
        alarms = VI.ReadAlarms(lowpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	        if (pvalues->force > pvalues->measi_exp)
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measi_exp)
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }
	}

    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 50mA range:
    for (i = 0; FIMVIHighPinsValuesVI16B[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValuesVI16B + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (lowpins);

    	VI.MeasureIAverage (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measres);

    	VI.MeasureVAverage (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measres);
            
		// Test alarms:
        alarms = VI.ReadAlarms(highpins);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	        if (pvalues->force > pvalues->measi_exp)
    	    	CHECK_EQUAL((VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP), alarms);
        	else if (pvalues->force < pvalues->measi_exp)
        		CHECK_EQUAL((VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP), alarms);
	        else
    	    	CHECK_EQUAL(UTL::VI_ALARM_NONE, alarms);
        }
	}

    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVISamplesAtomic 
TEST(FIMVISamplesAtomic) 
{
	printf ("\nFIMVI samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

    	VI.MeasureISamples (lowpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    	VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

    	VI.MeasureISamples (highpins, measres, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measres, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    	VI.MeasureVSamples (highpins, measres, pvalues->measv_exp - Vgs);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVISamplesAtomicSplit 
TEST(FIMVISamplesAtomicSplit) 
{
	printf ("\nFIMVI samples atomic split API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
        VI.SetClampsV (lowpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
        		VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
                TIME.Wait (50.4 usec);    
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
                TIME.Wait (50.4 usec);    
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    			VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif

#ifdef	Test_FIMVISamplesComposite 
TEST(FIMVISamplesComposite) 
{
	printf ("\nFIMVI samples composite API test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The V range is needed for the clamps.
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.Force (lowpins, VI_FORCE_I, 
        	pvalues->force, pvalues->force_range,
            pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
                TIME.Wait (50.4 usec);    
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        

    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 100mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
        // The V range is needed for the clamps.
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
    	VI.Force (highpins, VI_FORCE_I, 
        	pvalues->force, pvalues->force_range,
            pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM1D measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (highpins[piter]);
				VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        			pvalues->measi_range, 10, 5.04 usec);        
                TIME.Wait (50.4 usec);    
				VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        			pvalues->measv_range, 10, 5.04 usec);        

    			VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
		    	VI.ReadMeasureSamples (highpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	}
    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}
#endif


#ifdef	Test_LocalMode 
TEST(LocalMode) 
{
	printf ("\nLocal mode and gate off test...\n");
    int 		i;
    FloatM1D 	measres1;
    FloatM1D 	measres2;
    FloatM1D 	measres3;
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ (highpins, VI_MODE_LOCAL);
    VI.Gate    (highpins, VI_GATE_ON);

    pvalues = FIMVIHighPinsValues;

    VI.SetMeasureSamples (highpins, 10);
    VI.SetMeasureDelay (highpins, 5.04 usec);
	VI.SetBandwidthV (highpins, pvalues->comp, 0);
    // The V range is needed for the clamps.
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.Force (highpins, VI_FORCE_I, 
    	pvalues->force, pvalues->force_range,
        pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
	TIME.Wait (3 msec);

    VI.MeasureVAverage (highpins, measres1, pvalues->measv_exp);
    VI.ConnectDZ  (highpins, VI_MODE_REMOTE);
    VI.MeasureVAverage (highpins, measres2, pvalues->measv_exp - Vgs);

    VI.Gate (highpins, VI_GATE_OFF_LOZ);

    VI.MeasureVAverage (highpins, measres3, 0);

    CHECK_CLOSE(Vgs, measres1 - measres2, Vgs * ACC2);
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
    	FloatS(Vgs), measres1 - measres2);
    
    CHECK_CLOSE(0, measres3, Vgs + ACC1);
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
    	FloatS(0), measres3);

    VI.Disconnect (highpins);
}
#endif


#ifdef	Test_DelayAndSamples 
TEST(DelayAndSamples) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nMeasure delay and samples test...\n");
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");

    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 4096);

	VI.SetBandwidthV (lowpins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetClampsI (lowpins, 5 mA, -5 mA);
   	VI.ForceV (lowpins, 1 V);

	// Test min delay, max samples.
    VI.SetMeasureVRange (lowpins, 2 V);
    TIME.StartTimer();
    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK(TIME.StopTimer() > 4096 * 5.04 usec);
    CHECK_CLOSE(1 V, measres, 200 mV);
    

	// Test max delay
    VI.SetMeasureDelay (lowpins, 7.8642 msec);
    VI.SetMeasureSamples (lowpins, 100);
    measres.Resize(lowpins.GetNumPins(), 100);
    TIME.StartTimer();
    VI.MeasureVSamples (lowpins, measres, 1 V);
    if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK(TIME.StopTimer() > (100 * 7.8642 msec));
    CHECK_CLOSE(1 V, measres, 200 mV);


    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_TriggersAtomicSplit 
TEST(TriggersAtomicSplit) 
{
	printf ("\nTriggers atomic split API test...\n");
    PinML 		pins("highvi16pins");
    PinM 		trigpin("trigpin");
    FloatM2D 	measresi(pins.GetNumPins(), 1000);
    FloatM2D 	measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (pins, VI_GATE_ON);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVIHighPinsValues;

	VI.SetBandwidthV (pins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (pins, pvalues->measi_range);
    VI.ForceV (pins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (pins, pvalues->measv_range);
    VI.SetClampsI (pins, pvalues->high_clamp, pvalues->low_clamp);
	// The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
	TIME.Wait (3 msec);

	// Test start trigger:
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
    		VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
    		VI.ReadMeasureCount (pins[piter], meascountval, 0);
    		CHECK_EQUAL (0, meascountval);

    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (pins[piter], meascountval, 1000);
    		CHECK_EQUAL (1000, meascountval);

			VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (pins[piter], meascountval, 2000);
    		CHECK_EQUAL (2000, meascountval);

    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    
    CHECK_CLOSE(pvalues->measi_exp, measresi, 
    	fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
    	fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

	// Test step trigger:
    VI.SetMeasureSamples (pins, 10);
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
    		VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
            for (int i = 1; i <= 10; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

			VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
            for (int i = 11; i <= 20; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
    	CHECK_CLOSE(pvalues->measi_exp, measresi[piter].Slice(0,9), 
    		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
	    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv[piter].Slice(0,9), 
    		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	    	CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
    		CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
        }    
	}
    
    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
}
#endif

#ifdef	Test_TriggersCompositeSplit 
TEST(TriggersCompositeSplit) 
{
	printf ("\nTriggers composite split API test...\n");
    PinML 		pins("highvi16pins");
    PinM 		trigpin("trigpin");
    FloatM2D 	measresi(pins.GetNumPins(), 1000);
    FloatM2D 	measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (pins, VI_GATE_ON);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVIHighPinsValues;

	VI.SetBandwidthV (pins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (pins, pvalues->measi_range);
    VI.ForceV (pins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetClampsI (pins, pvalues->high_clamp, pvalues->low_clamp);
	// The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
	TIME.Wait (3 msec);

	// Test start trigger:
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
			VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        		pvalues->measi_range, 1000, 5.04 usec);        
    		VI.ReadMeasureCount (pins[piter], meascountval, 0);
    		CHECK_EQUAL (0, meascountval);

    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (pins[piter], meascountval, 1000);
    		CHECK_EQUAL (1000, meascountval);

			VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        		pvalues->measv_range, 1000, 5.04 usec);        
    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (pins[piter], meascountval, 2000);
    		CHECK_EQUAL (2000, meascountval);

    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    
    CHECK_CLOSE(pvalues->measi_exp, measresi, 
    	fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
    	fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

	// Test step trigger:
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
			VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES,
        		pvalues->measi_range, 10, 5.04 usec);        
            for (int i = 1; i <= 10; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

			VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES,
        		pvalues->measv_range, 10, 5.04 usec);        
            for (int i = 11; i <= 20; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
    	CHECK_CLOSE(pvalues->measi_exp, measresi[piter].Slice(0,9), 
    		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
	    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv[piter].Slice(0,9), 
    		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	    	CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
    		CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
        }    
	}
    
    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
}
#endif

#ifdef	Test_VDiffTriggersAtomicSplit 
TEST(VDiffTriggersAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nVDiff triggers atomic split API test...\n");
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    PinM 		trigpin("trigpin");
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
	
    VI.SetBandwidthV (allpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

	// Test start trigger:
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);
	// Need to serialize pins and sites that are on the same board:
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (lowpins[piter]);		
			VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        
    		VI.ReadMeasureCount (lowpins[piter], meascountval, 0);
    		CHECK_EQUAL (0, meascountval);

    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (lowpins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (lowpins[piter], meascountval, 1000);
    		CHECK_EQUAL (1000, meascountval);

    		VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    
	// Test step trigger:
    VI.SetMeasureSamples (lowpins, 10);
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_STEP, "MySyncRef1");

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (lowpins[piter]);		
			VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);        
            for (int i = 1; i <= 10; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (lowpins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

    		VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
    	CHECK_CLOSE(pvalues->meas_exp, measres[piter].Slice(0,9), 
    		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		    CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);
}
#endif

#ifdef	Test_VDiffTriggersComposite 
TEST(VDiffTriggersComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nVDiff triggers composite API test...\n");
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinM 		trigpin("trigpin");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
	
    VI.SetBandwidthV (allpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

	// Test start trigger:
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (lowpins[piter]);		
			VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES,
        		pvalues->measv_range, 1000, 5.04 usec);        
    		VI.ReadMeasureCount (lowpins[piter], meascountval, 0);
    		CHECK_EQUAL (0, meascountval);

    		SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (lowpins[piter]);
    		CHECK_EQUAL (false, timeoutstatus);
    		VI.ReadMeasureCount (lowpins[piter], meascountval, 1000);
    		CHECK_EQUAL (1000, meascountval);

    		VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    
	// Test step trigger:
    VI.SetMeasureSamples (lowpins, 10);
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_STEP, "MySyncRef1");

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (lowpins[piter]);		
			VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES,
        		pvalues->measv_range, 10, 5.04 usec);        
            for (int i = 1; i <= 10; i++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (lowpins[piter], meascountval, i);
    			CHECK_EQUAL (i, meascountval);
            }    

    		VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->meas_exp);
            measres.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    

    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    {
    	CHECK_CLOSE(pvalues->meas_exp, measres[piter].Slice(0,9), 
    		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		    CHECK_EQUAL(UTL_FAIL_VALUE, measres[piter].Slice(10, 999));
	}
    
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_STEP);
}
#endif

#ifdef	Test_Timeout 
TEST(Timeout) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nTimeout test...\n");
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinM 		trigpin("trigpin");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVDiffTestValues;
	
    VI.SetBandwidthV (allpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
	VI.SetTimeout (500 msec);
    
	// Test start trigger:
    VI.ConnectMeasureTrigger (lowpins, VI_TRIGGER_START, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (lowpins[piter]);		
			VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES,
        		pvalues->measv_range, 1000, 5.04 usec);        
    		TIME.StartTimer();
            timeoutstatus = VI.Wait (lowpins[piter]);
    		if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
            {
				CHECK(TIME.StopTimer() > 500 msec);
    			CHECK_EQUAL (true, timeoutstatus);
			}
            else
    			CHECK_EQUAL (false, timeoutstatus);
            	
    		VI.ReadMeasureSamples (lowpins[piter], measval, UTL_FAIL_VALUE);
            measres.SetValue(piter, measval);
		}
    RunTime.SetActiveSites (saved_sites);    
    CHECK_EQUAL(UTL_FAIL_VALUE, measres);

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
    VI.DisconnectMeasureTrigger (lowpins, VI_TRIGGER_START);
	VI.SetTimeout (1 sec);
}
#endif

#ifdef	Test_SerialAverageAtomic 
TEST(SerialAverageAtomic) 
{
	printf ("\nSerial average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);
	VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVIHighPinsValues;

	VI.SetBandwidthV (highpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (highpins, pvalues->measi_range);
    VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
	// The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
	TIME.Wait (3 msec);

    VI.MeasureIAverage (highpins, measres, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measres, 
    	fabs(pvalues->measi_exp * pvalues->measi_accuracy));
	IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
    	FloatS(pvalues->measi_exp), measres);

    VI.MeasureVAverage (highpins, measres, pvalues->measv_exp - Vgs);
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
    	fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
    	FloatS(pvalues->measv_exp - Vgs), measres);
        	
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
	VI.SetMeasureMethod (MEASURE_PARALLEL);
}
#endif

#ifdef	Test_SerialSamplesAtomic
TEST(SerialSamplesAtomic) 
{
	printf ("\nSerial samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		highpins("highvi16pins");
    test_values *pvalues;

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 10);
	VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVIHighPinsValues;

	VI.SetBandwidthV (highpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (highpins, pvalues->measi_range);
    VI.ForceV (highpins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.SetClampsI (highpins, pvalues->high_clamp, pvalues->low_clamp);
	// The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
	TIME.Wait (3 msec);

    VI.MeasureISamples (highpins, measres, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measres, 
    	fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    VI.MeasureVSamples (highpins, measres, pvalues->measv_exp - Vgs);
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measres, 
    	fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
	
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
	VI.SetMeasureMethod (MEASURE_PARALLEL);
}
#endif

#ifdef	Test_VDiffSerialAverageAtomic 
TEST(VDiffSerialAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nVDiff serial average atomic API test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);
	VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;
	
    VI.SetBandwidthV (allpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);
	VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
    	FloatS(pvalues->meas_exp), measres);
	
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
	VI.SetMeasureMethod (MEASURE_PARALLEL);
}
#endif

#ifdef	Test_VDiffSerialSamplesAtomic 
TEST(VDiffSerialSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\nVDiff serial samples atomic API test...\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvi16pins");
    PinML 		highpins("highvi16pins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.ForceV  (allpins, 0 V);
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);
	VI.SetMeasureMethod (MEASURE_SERIAL);

    pvalues = FVMVDiffTestValues;
	
    VI.SetBandwidthV (allpins, pvalues->comp, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (allpins, pvalues->measi_range);
    VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV (highpins, pvalues->ref_force);
    VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

    VI.SetMeasureVRange (lowpins, pvalues->measv_range);
	VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
	VI.SetMeasureMethod (MEASURE_PARALLEL);
}
#endif

#ifdef	Test_VM 
TEST(VM) 
{
	printf ("\nVM  test...\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins ("lowvi16pins");
    PinML 		highpins("highvi16pins");

    VI.ForceV  (lowpins + highpins, 0 V);
    VI.Gate    (highpins, VI_GATE_OFF_LOZ);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE); 
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_VM); 
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureSamples (highpins, 1);
	VI.SetBandwidthV (lowpins, VI_COMP_MIN_SETTLING_TIME, 0);
    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetClampsI (lowpins, 5 mA, -5 mA);
   	VI.ForceV (lowpins, 5 V - Vgs);

    VI.SetMeasureVRange (highpins, 3 V);
    double vexp = 5.0 V / (2 * 3900 + 470) * (3900 + 470) - Vgs;
   	VI.MeasureVAverage (highpins, measres, vexp);

    CHECK_CLOSE(vexp, measres, vexp * ACC2);
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vexp), measres);
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
    VI.Disconnect  (lowpins + highpins);
}
#endif

#ifdef	Test_ABUSConnection
TEST(ABUSConnection)
{
    printf ("\nTesting ABUS connection...\n");
#if 0
    printf ("Needs 'setenv LTX_GPIB_OPTIONS ignore_build_config' if run from a view!\n");
#endif
    PinM vi16pin 		("pin1");
#if 0
    PinM vi16bpin		("pin5");
#endif
    PinM vi16ABUSpin 	("pin9");
#if 0
    PinM vi16bABUSpin	("pin10");
#endif
    PinM dvmpin			("dvmpin");
    
    // Setup source:
    PinML vsrcpins = PinML(vi16pin) + vi16ABUSpin;
    VI.ForceV  			(vsrcpins, 0 V);
    VI.SetBandwidthV 	(vsrcpins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureIRange (vi16pin, 5 mA);
    VI.SetClampsI 		(vi16pin, 5 mA);
    VI.SetMeasureIRange (vi16ABUSpin, 50 uA);
    VI.SetClampsI 		(vi16ABUSpin, 50 uA);
    VI.Gate    			(vsrcpins, VI_GATE_ON);
    VI.ForceV  			(vi16pin, 5 V);

#if 0
    PinML isrcpins = PinML(vi16bpin) + vi16bABUSpin;
    VI.ForceI  			(vi16bpin, 1 mA);
    VI.ForceI  			(vi16bABUSpin, 20 uA);
    VI.SetClampsV 		(isrcpins, 6 V, -4 V);
    VI.Gate    			(isrcpins, VI_GATE_ON);
#endif
	// Setup measure
    DMM.Initialize    	  (dvmpin);
    DMM.SetMeasureMode    (dvmpin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmpin, 10);
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

		// Connect cal bus - pin to DVM -------------------------------------- 
	    SYS.Connect (vi16pin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	VIConnectPathM connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == VI_TO_ABUS);
    	VIConnectModeM connect_mode = VI.GetConnectMode (vi16pin); 
    	CHECK(connect_mode == VI_MODE_LOCAL);
    	connect_mode = VI.GetConnectDZMode (vi16pin); 
   		CHECK(connect_mode == VI_MODE_LOCAL);
        
		// Do a DVM measure:
        FloatM res;
    	DMM.Measure (dvmpin, 6.0 V, 0.0001 V, res, 5 V);
        CHECK_CLOSE (5 V, res, 5 V * ACC1);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), res);
		
	    SYS.Disconnect (vi16pin, dvmpin); 
    	connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == UTL::VI_DISCONNECTED);
    	connect_mode = VI.GetConnectDZMode (vi16pin); 
   		CHECK(connect_mode == VI_MODE_REMOTE);

		// Measure disconnected:
//    	DMM.Measure (dvmpin, 1 V, 0.0001 V, res, 0 V);
//        CHECK_CLOSE (0 V, res, 0.2 V);
//		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(0 V), res);

   		// This part was commented out for resolving SPR 154152 (see also SPR 154246)
//		// Cal bus: pin to pin local ----------------------------------------
//	    SYS.Connect (vi16pin,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
//    			     vi16bpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
//
//    	connect_path = VI.GetConnectPath (vi16pin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16pin);
//    	CHECK(connect_mode == VI_MODE_LOCAL);
//    	connect_path = VI.GetConnectPath (vi16bpin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16bpin);
//    	CHECK(connect_mode == VI_MODE_LOCAL);
//
//		// Do a measure:
//		VI.StartMeasure (vi16pin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 5 mA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16pin, res, -1 mA);
//        CHECK_CLOSE (-1 mA, res, 1 mA * ACC1);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-1 mA), res);
//
//    	VI.Gate    	   (PinML(vi16bpin)+vi16pin, VI_GATE_OFF_LOZ);
//	    SYS.Disconnect (vi16pin, vi16bpin);
//    	connect_path = VI.GetConnectPath (vi16pin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//    	connect_path = VI.GetConnectPath (vi16bpin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//
//		// Measure disconnected:
//		VI.StartMeasure (vi16pin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 5 mA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16pin, res, 0 mA);
//        CHECK_CLOSE (0 mA, res, 0.2 mA);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);
//
//        // ABUS bus: pin to pin local ---------------------------------------
//	    SYS.Connect (vi16ABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
//    			     vi16bABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
//
//    	connect_path = VI.GetConnectPath (vi16ABUSpin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16ABUSpin);
//    	CHECK(connect_mode == VI_MODE_LOCAL);
//    	connect_path = VI.GetConnectPath (vi16bABUSpin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16bABUSpin);
//    	CHECK(connect_mode == VI_MODE_LOCAL);
//
//		// Do a measure:
//		VI.StartMeasure (vi16ABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 50 uA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16ABUSpin, res, -20 uA);
//        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-20 uA), res);
//
//	    SYS.Disconnect (vi16ABUSpin, vi16bABUSpin);
//    	connect_path = VI.GetConnectPath (vi16ABUSpin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//    	connect_path = VI.GetConnectPath (vi16bABUSpin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//
//		// Measure disconnected:
//		VI.StartMeasure (vi16ABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 50 uA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16ABUSpin, res, 0 mA);
//        CHECK_CLOSE (0 mA, res, 0.2 mA);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);
//
//		// ABUS bus: pin to pin remote/vm ---------------------------------------
//        // Note that for some reason the measured voltages don't make sense
//        // and we will measure the current. That doesn't let us differentiate
//        // from the LOCAL/LOCAL case, but it was tested manually that if one
//        // of the channels is in VM and the other in LOCAL, there is no current
//        // flowing. We can't automate the latter, because the system driver
//        // would issue a message that such a connection is not possible, because
//        // the tro channels can't meet on a common line.
//	    SYS.Connect (vi16ABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM,
//    			     vi16bABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
//
//    	connect_path = VI.GetConnectPath (vi16ABUSpin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16ABUSpin);
//    	CHECK(connect_mode == VI_MODE_VM);
//    	connect_path = VI.GetConnectPath (vi16bABUSpin);
//    	CHECK(connect_path == VI_TO_ABUS);
//    	connect_mode = VI.GetConnectMode (vi16bABUSpin);
//    	CHECK(connect_mode == VI_MODE_REMOTE);
//
//		// Do a measure:
//		VI.StartMeasure (vi16ABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 50 uA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16ABUSpin, res, -20 uA);
//        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-20 uA), res);
//
//    	VI.Gate    	   (PinML(vi16bABUSpin)+vi16ABUSpin, VI_GATE_OFF_LOZ);
//	    SYS.Disconnect (vi16ABUSpin, vi16bABUSpin);
//    	connect_path = VI.GetConnectPath (vi16ABUSpin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//    	connect_path = VI.GetConnectPath (vi16bABUSpin);
//    	CHECK(connect_path == UTL::VI_DISCONNECTED);
//
//		// Measure disconnected:
//		VI.StartMeasure (vi16ABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,
//        				 50 uA, 1, 5.04 usec);
//    	VI.ReadMeasureAverage (vi16ABUSpin, res, 0 mA);
//        CHECK_CLOSE (0 mA, res, 0.2 mA);
//		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);
		
    }
    RunTime.SetActiveSites (saved_sites);    
}
#endif

#ifdef	Test_FVMVSequence 
TEST(FVMVSequence) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\nFVMV sequence test...\n");
    int 		i;
    PinML 		lowpins("lowvi16pins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

	VI.SetBandwidthV (lowpins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureIRange (lowpins, 5 mA);
    VI.SetMeasureVRange (lowpins, 16 V);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);
    VI.SetClampsI (lowpins, 5 mA);
    VI.ForceV  (lowpins, 0 V);
    VI.Disconnect (lowpins);  
    VI.Gate    (lowpins, VI_GATE_ON);

	VI.ClearMeasurements (lowpins);	
    Sites saved_sites = ActiveSites; 
    SEQ.BeginRecording ("Ramp");
    	double fv;
        for (fv = 1 V; fv < 6 V; fv += 0.5 V)
        	for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        		for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            	{
                	RunTime.SetActiveSites (*siter);
    				VI.ForceV (lowpins[piter], fv);
					VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
					// Wait for the ADC:
        			SEQ.Wait(5.04 usec);
				}
    SEQ.EndRecording();
    RunTime.SetActiveSites (saved_sites);  
    
	// Check the cache before the execution:
    FloatM1D force = VI.GetForceV (lowpins);
    CHECK_EQUAL(0 V, force);

    // Execute the sequence:
    SEQ.Start("Ramp");
    SEQ.Wait();
      
	// Check if the cache has been updated with the last value of the ramp:
    force = VI.GetForceV (lowpins);
    CHECK_EQUAL(fv - 0.5 V, force);

	// Read and test the measurements:    
    for (fv = 1 V; fv < 6 V; fv += 0.5 V)
    {
    	VI.ReadMeasureAverage (lowpins, measres, fv);
		CHECK_CLOSE (fv, measres, fv * ACC1);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(fv), measres);
    }    

	// Clean up:
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#ifdef	Test_FVMVDCtest 
TEST(FVMVDCtest) 
{
	printf ("\nFVMV DC test...\n");

#if 0
    PinML 	pins("pin9+pin10");
#endif
    PinML pins("pin4+pin9");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetMeasureIRange (pins, 5 mA);
    VI.ForceV (pins, 0 V);
    VI.Disconnect (pins); // Taking this out may fry the chicklet!
    VI.Gate (pins, VI_GATE_ON);

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  5 V, 6 V, 
    			  VI_MEASURE_V, 6 V,
                  5 mA, -5 mA, 
                  5 V * (1 + ACC1), 5 V * (1 - ACC1));

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);

    VI.Disconnect (pins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, 1 uV);
    CHECK_CLOSE(6 V, info.ForceRanges, 1 uV);
    CHECK_CLOSE(6 V, info.MeasureRanges, 1 uV);
    CHECK_CLOSE(-5 mA, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(5 mA, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_ChickletOff
TEST(ChickletOff)
{
    Chicklet*  pchick;  
    PinML vi16pins("allvi16pins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(vi16pins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;

#if 0
    PinML vi16bpins("allvi16bpins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(vi16bpins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;
#endif
}
#endif
