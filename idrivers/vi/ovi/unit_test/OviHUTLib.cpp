////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Katie Levis
// HUT for the OVI driver
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include "Chicklet.h"
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

#define         FVMVTesting

#define         FVMVDiffTesting 

#define         FVMVITesting  // issues with FVMVIHighPinsValues

#define         FIMVITesting
#define         LocalTesting  
#define         DelaySampleTesting
#define         TriggerTesting   
#define         TimeoutTesting
#define         SerialTesting
#define         VMTesting
#define         ABUSTesting
#define         SequenceTesting
//	#define         DCTestTesting



UTL_DELAY_MANAGER* delay_man = UTL_DELAY_MANAGER::GetDelayManager();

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
// Note that the ground sense of the OVI board is connected to a 211mV 
// potential on the chicklet, which affects the output current in FV mode
// Note that the resistors seem to be 5% and the test accuracy should be worse
// than that for everything that depends on it - MI in FV mode, MV with clamps 
// on in FV mode, etc. 

// Load for pins 1..8:
const double LowPinsRload  = 2*3900 + 470;

// Load for pins 9..16:
const double HighPinsRload = 470;

// Ground sense voltage:
const double Vgs = 0.0; // .120; 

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
const double ACC4 = 0.8;

test_values FVMVTestValues[] = 
{
//  force, force_range, high_clamp, low_clamp, measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy,        comp
	{  1.9,		    4, 	    0.1, 	      -0.1,      	 2, 	      5e-6, 	      1.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{  3.9,		    4, 	    5e-2, 	      -5e-2, 	     4, 	      5e-4, 	      3.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-6,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-5,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-4,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-3,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-2,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{  7.9,		    8, 	    0.1, 	      -0.1, 	     8, 	      5e-2,         7.9,	      ACC2,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ -1.9,		    4, 	    0.1, 	      -0.1, 	     2, 	      5e-5,        -1.9,	      ACC2,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ -3.9,		    4, 	    5e-2, 	      -5e-2, 	     4, 	      5e-3,        -3.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ -7.9,		    8, 	    5e-2, 	      -5e-2, 	     8, 	      5e-2,        -7.9,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{ -9.0,	      15, 	    5e-2, 	      -5e-2, 	    15, 	    5e-2,        -9.0,	      ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},
	{-15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-6,         -15.9,	    ACC1,         0,          0,          VI_COMP_MIN_SETTLING_TIME},

	{  1.9,		    4, 	    0.2, 	      -0.2,      	 2, 	      5e-6, 	      1.9,	      ACC2,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{  3.9,		    4, 	    5e-2, 	      -5e-2, 	     4, 	      5e-4, 	      3.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-6,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-5,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-4,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-3,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ 15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-2,         15.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{  7.9,		    8, 	    0.1, 	      -0.1, 	     8, 	      5e-2,         7.9,	      ACC2,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ -1.9,		    4, 	    0.1, 	      -0.1, 	     2, 	      5e-5,        -1.9,	      ACC2,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ -3.9,		    4, 	    5e-2, 	      -5e-2, 	     4, 	      5e-3,        -3.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ -7.9,		    8, 	    5e-2, 	      -5e-2, 	     8, 	      5e-2,        -7.9,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{ -9.0,	      15, 	    5e-2, 	      -5e-2, 	    15, 	    5e-2,        -9.0,	      ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},
	{-15.9,	      16, 	    0.1, 	      -0.1,         16, 	    5e-6,         -15.9,	    ACC1,         0,          0,          VI_COMP_MIN_OVERSHOOT},

  {9999},

 
};

struct diff_test_values
{
	double 	force, force_range, ref_force, 
    		high_clamp, low_clamp,
    		measv_range, measi_range, meas_exp, meas_accuracy;
    VICompensationTypeS comp;        
};

diff_test_values FVMVDiffTestValues[] = 
{
  /*
	{  0.9,		4,	-1,	0.1,	-0.1,  	2, 	5e-2, 	1.9,	ACC2, VI_COMP_MIN_SETTLING_TIME},
	{  2.9,		4, 	-1, 0.1, 	-0.1,  	4, 	5e-2, 	3.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
	{  6.9,		8, 	-1, 0.1, 	-0.1,  	8, 	5e-2,   7.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ 14.9,	    16, -1, 0.1, 	-0.1,  16, 	5e-2,  15.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ -0.9,		4,	 1,	0.1,	-0.1,  	2, 	5e-2,  -1.9,	ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ -2.9,		4, 	 1, 0.1, 	-0.1,  	4, 	5e-2,  -3.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
	{ -6.9,		8, 	 1, 0.1, 	-0.1,  	8, 	5e-2,  -7.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
	{-14.9,	    16,  1, 0.1, 	-0.1,  16, 	5e-2, -15.9,	ACC1, VI_COMP_MIN_SETTLING_TIME},
  {9999},
*/
	{  0.9,		4,	-1,	0.1,	-0.1,  	2, 	5e-2, 	1.9,	ACC2, VI_COMP_MIN_OVERSHOOT},
	{  2.9,		4, 	-1, 0.1, 	-0.1,  	4, 	5e-2, 	3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{  6.9,		8, 	-1, 0.1, 	-0.1,  	8, 	5e-2,   7.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ 14.9,	    16, -1, 0.1, 	-0.1,  16, 	5e-2,  15.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -0.9,		4,	 1,	0.1,	-0.1,  	2, 	5e-2,  -1.9,	ACC2, VI_COMP_MIN_OVERSHOOT},
	{ -2.9,		4, 	 1, 0.1, 	-0.1,  	4, 	5e-2,  -3.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{ -6.9,		8, 	 1, 0.1, 	-0.1,  	8, 	5e-2,  -7.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
	{-14.9,	    16,  1, 0.1, 	-0.1,  16, 	5e-2, -15.9,	ACC1, VI_COMP_MIN_OVERSHOOT},
  {9999},


};


test_values FVMVILowPinsValues[] = 
{
//  force, force_range, high_clamp, low_clamp, measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy,        comp
//	{ 0.0331,  4,         5e-6,       -5e-6,        2,          5e-6,     0.0331,         ACC3,       4e-6,       ACC2,         VI_COMP_MIN_SETTLING_TIME},
// cbits closed
	{ 1.0000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.00,          ACC3,       230e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.1000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.10,          ACC3,       270e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.2000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.20,          ACC3,       310e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.3000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.30,          ACC3,       350e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.4000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.40,          ACC3,       390e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.5000,   4,          1e-3,       -1e-3,        4,          1e-3,     1.50,          ACC3,       420e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 2.0000,   4,          1e-3,       -1e-3,        3,          1e-3,     2.00,          ACC3,       620e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 3.2000,   4,          1e-3,       -1e-3,        4,          1e-3,     3.20,          ACC3,       1.00e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 4.0000,   5,          2e-3,       -2e-3,        5,          2e-3,     4.00,          ACC3,       1.4e-3,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 5.0000,   6,          4e-3,       -4e-3,        6,          4e-3,     5.00,          ACC3,       1.80e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ 5.4000,   8,	        4e-3,	    -4e-3,	      8,          4e-3,     5.400,         ACC3,       1.95e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},


	{ -1.000,  -4,          1e-3,       -1e-3,        4,          1e-3,    -1.00,          ACC3,      -470e-6,     ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ -2.000,  -4,          1e-3,       -1e-3,        3,          1e-3,    -2.00,          ACC3,      -1.00e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ -3.000,  -4,          2e-3,       -2e-3,        4,          2e-3,    -3.00,          ACC3,      -1.60e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ -4.000,  -5,          2e-3,       -2e-3,        5,          3e-3,    -4.00,          ACC3,      -2.20e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{ -5.000,  -6,          4e-3,       -4e-3,        6,          4e-3,    -5.00,          ACC3,      -2.80e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},

	{ -5.400,  -6,          4e-3,       -4e-3,        6,          4e-3,    -5.40,          ACC3,      -2.80e-3,    ACC3,         VI_COMP_MIN_SETTLING_TIME},
	

    {9999},

};

test_values FVMVIHighPinsValues[] = 
{
// cbits closed

	{ 5.4000,  8,	4e-3,	-4e-3,	  8, 4e-3,  5.4000, ACC3, 0.0036, ACC4, VI_COMP_MIN_SETTLING_TIME},	
	{ 5.4000,  8,	4e-3,	-4e-3,	  8, 4e-3,  5.4000, ACC3, 0.0036, ACC4, VI_COMP_MIN_OVERSHOOT},		
/*
// Clamps I:
	{ 6.4000,  8,	0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{-1.4000,  8,	0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 6.4000,  8,	0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
	{-1.4000,  8,	0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
*/
   {9999},

// cbits open

	{ 5.4000,  8,	0.10,	-0.10,	  8, 0.10,  5.4000, ACC2, 0.0036, ACC4, VI_COMP_MIN_SETTLING_TIME},	
/*
	{ 5.4000,  8,	0.10,	-0.10,	  8, 0.10,  5.4000, ACC2, 0.0036, ACC4, VI_COMP_MIN_OVERSHOOT},		

// Clamps I:
	{ 6.4000,  8,	0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{-1.4000,  8,	0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_SETTLING_TIME},
	{ 6.4000,  8,	0.0115, -0.0115,  8, 0.10,  5.4000, ACC2,  0.0115, ACC2, VI_COMP_MIN_OVERSHOOT},
	{-1.4000,  8,	0.0115, -0.0115,  8, 0.10, -5.4000, ACC2, -0.0115, ACC2, VI_COMP_MIN_OVERSHOOT}
*/
   {9999}
};


test_values FIMVILowPinsValues[] = 
{

//  force, force_range, high_clamp, low_clamp, measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy,        comp
// cbits closed
	{   4e-6,  5e-6,        2,          -2.0,       2,          5e-6,       0.450,       ACC2,         4e-6,       ACC4,         VI_COMP_MIN_SETTLING_TIME},	
	{   4e-5,  5e-5,        2,          -2.0,       2,          5e-5,       0.560,       ACC2,         4e-5,       ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{   4e-4,  5e-4,        4,          -2.0,       4,          5e-4,       1.51,        ACC2,         4e-4,       ACC2,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.0e-3,  5e-3,        8,          -2.0,       8,          5e-3,       3.25,        ACC2,         1.0e-3,     ACC2,         VI_COMP_MIN_SETTLING_TIME},

	{   4e-6,  5e-6,        4,          -2.0,       4,          5e-6,       0.450,       ACC2,         4e-6,       ACC4,         VI_COMP_MIN_OVERSHOOT},		
	{   4e-5,  5e-5,        4,          -2.0,       4,          5e-5,       0.560,       ACC2,         4e-5,       ACC3,         VI_COMP_MIN_OVERSHOOT},
	{   4e-4,  5e-4,        4,          -2.0,       4,          5e-4,       1.51,        ACC2,         4e-4,       ACC2,         VI_COMP_MIN_OVERSHOOT},
	{ 1.0e-3,  5e-3,        8,          -2.0,       8,          5e-3,       3.25,        ACC2,         1.0e-3,     ACC2,         VI_COMP_MIN_OVERSHOOT},

//  force, force_range, high_clamp, low_clamp, measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy,        comp
/*
	{   5e-5,  5e-5,      0.3310,     -0.3310,       4,        5e-5,       0.0720,       ACC2,         5e-5,       ACC4,       VI_COMP_MIN_SETTLING_TIME},
	{   5e-4,  5e-4,      3.3100,     -1.7000,       4,        5e-4,       0.7200,       ACC2,         5e-4,       ACC3,       VI_COMP_MIN_SETTLING_TIME},
	{ 1.2e-3,  5e-3,      1.2500,     -1.7000,       8,        5e-3,       1.5000,       ACC2,         1.0e-3,     ACC3,       VI_COMP_MIN_SETTLING_TIME},
	{   2e-3,  5e-3,      8.0000,     -1.7000,       8,        5e-3,       3.0000,       ACC2,         2.0e-3,     ACC3,       VI_COMP_MIN_SETTLING_TIME},
	{-  5e-5,  5e-5,      0.3310,     -0.3310,       4,        5e-5,      -0.0720,       ACC2,        -5e-5,       ACC4,       VI_COMP_MIN_SETTLING_TIME},
	{-  5e-4,  5e-4,      3.3100,     -1.7000,       4,        5e-4,      -0.7200,       ACC2,        -5e-4,       ACC3,       VI_COMP_MIN_SETTLING_TIME},
	{-1.1e-3,  5e-3,      6.6200,     -2.0000,       8,        5e-3,      -1.5000,       ACC2,        -1.1e-3,     ACC3,       VI_COMP_MIN_SETTLING_TIME},
	{-  2e-3,  5e-3,      8.0000,     -1.7000,       8,        5e-3,      -2.1000,       ACC2,        -1.5e-3,     ACC3,       VI_COMP_MIN_SETTLING_TIME},

	{   5e-5,  5e-5,      0.3310,     -0.3310,      4,        5e-5,        0.0720,      ACC2,         5e-5,       ACC4,         VI_COMP_MIN_OVERSHOOT},
	{   5e-4,  5e-4,      3.3100,     -1.7000,      4,        5e-4,        0.7200,      ACC2,         5e-4,       ACC3,         VI_COMP_MIN_OVERSHOOT},
	{ 1.2e-3,  5e-3,      1.2500,     -1.7000,      8,        5e-3,        1.5000,      ACC2,         1.0e-3,     ACC3,         VI_COMP_MIN_OVERSHOOT},
	{   2e-3,  5e-3,      8.0000,     -1.7000,      8,        5e-3,        3.0000,      ACC2,         2.0e-3,     ACC3,         VI_COMP_MIN_OVERSHOOT},
	{-  5e-5,  5e-5,      0.3310,     -0.3310,      4,        5e-5,       -0.0720,      ACC2,        -5e-5,       ACC4,         VI_COMP_MIN_OVERSHOOT},
	{-  5e-4,  5e-4,      3.3100,     -1.7000,      4,        5e-4,       -0.7200,      ACC2,        -5e-4,       ACC3,         VI_COMP_MIN_OVERSHOOT},
	{-1.1e-3,  5e-3,      6.6200,     -2.0000,      8,        5e-3,       -1.5000,      ACC2,        -1.1e-3,     ACC3,         VI_COMP_MIN_OVERSHOOT},
	{-  2e-3,  5e-3,      8.0000,     -1.7000,      8,        5e-3,       -2.1000,      ACC2,        -1.5e-3,     ACC3,         VI_COMP_MIN_OVERSHOOT},
*/
   {9999},
// cbits open
	{   4e-6,  5e-6,        2,          -2.0,       2,          5e-6,       0.250,       ACC2,         4e-6,       ACC4,         VI_COMP_MIN_SETTLING_TIME},	
	{   4e-5,  5e-5,        2,          -2.0,       2,          5e-5,       0.320,       ACC2,         4e-5,       ACC3,         VI_COMP_MIN_SETTLING_TIME},
	{   4e-4,  5e-4,        4,          -2.0,       4,          5e-4,       1,           ACC2,         4e-4,       ACC2,         VI_COMP_MIN_SETTLING_TIME},
	{ 1.0e-3,  5e-3,        8,          -2.0,       8,          5e-3,       2.1,         ACC2,         1.0e-3,     ACC2,         VI_COMP_MIN_SETTLING_TIME},

	{   4e-6,  5e-6,        4,          -2.0,       4,          5e-6,       0.250,       ACC2,         4e-6,       ACC4,         VI_COMP_MIN_OVERSHOOT},		
	{   4e-5,  5e-5,        4,          -2.0,       4,          5e-5,       0.320,       ACC2,         4e-5,       ACC3,         VI_COMP_MIN_OVERSHOOT},
	{   4e-4,  5e-4,        4,          -2.0,       4,          5e-4,       1,           ACC2,         4e-4,       ACC2,         VI_COMP_MIN_OVERSHOOT},
	{ 1.0e-3,  5e-3,        8,          -2.0,       8,          5e-3,       2.1,         ACC2,         1.0e-3,     ACC2,         VI_COMP_MIN_OVERSHOOT},



/*
// Clamps V - very inaccurate at the 2V range:
	{   5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,  0.0720, ACC2,   5e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
	{   5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,  0.7200, ACC2,   5e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{ 1.2e-3,  5e-3,  1.2500, - 1.7000,  8, 5e-3,  1.5000, ACC2, 1.0e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{   2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,  3.0000, ACC2, 2.0e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-  5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,- 0.0720, ACC2,-  5e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
	{-  5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,- 0.7200, ACC2,-  5e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-1.1e-3,  5e-3,  6.6200, - 2.0000,  8, 5e-3,- 1.5000, ACC2,-1.1e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
	{-  2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,- 2.1000, ACC2,-1.5e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},

	{   5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,  0.0720, ACC2,   5e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
	{   5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,  0.7200, ACC2,   5e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{ 1.2e-3,  5e-3,  1.2500, - 1.7000,  8, 5e-3,  1.5000, ACC2, 1.0e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
	{   2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,  3.0000, ACC2, 2.0e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-  5e-5,  5e-5,  0.3310, - 0.3310,  4, 5e-5,- 0.0720, ACC2,-  5e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
	{-  5e-4,  5e-4,  3.3100, - 1.7000,  4, 5e-4,- 0.7200, ACC2,-  5e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-1.1e-3,  5e-3,  6.6200, - 2.0000,  8, 5e-3,- 1.5000, ACC2,-1.1e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
	{-  2e-3,  5e-3,  8.0000, - 1.7000,  8, 5e-3,- 2.1000, ACC2,-1.5e-3, ACC3, VI_COMP_MIN_OVERSHOOT}
*/
   {9999}
};


test_values FIMVIHighPinsValues[] = 
{
//  force, force_range, high_clamp, low_clamp, measv_range, measi_range, measv_exp, measv_accuracy, measi_exp, measi_accuracy,        comp

	{ 0.0115,   0.05,         7,          -2,       8,          0.05,        7.9000,     ACC2,          0.004,        ACC4,           VI_COMP_MIN_OVERSHOOT},
	{ 0.0115,   0.05,         7,          -2,       8,          0.05,        7.9000,     ACC2,          0.004,        ACC4,           VI_COMP_MIN_SETTLING_TIME},

// Clamps V:

	{ 0.014,    0.05,         5.4000,     -1.7000,  8,          0.05,        6.1000,     ACC2,          0.003,        ACC4,           VI_COMP_MIN_OVERSHOOT},
	{-0.014,    0.05,         5.4000,     -6.000,   8,          0.05,       -6.8000,     ACC2,         -0.003,        ACC4,           VI_COMP_MIN_OVERSHOOT},

	{ 0.014,    0.05,         5.4000,     -1.7000,  8,          0.05,        6.1000,     ACC2,          0.003,        ACC4,           VI_COMP_MIN_SETTLING_TIME},
	{-0.014,    0.05,         5.4000,     -6.000,   8,          0.05,       -6.8000,     ACC2,         -0.003,        ACC4,           VI_COMP_MIN_SETTLING_TIME},
   {9999}
};


//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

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
    PinML ovipins("allovipins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(ovipins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;

    PinML ovibpins("allovipins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(ovibpins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  // adapterChanExpect[pinIdx][siteIdx]
  int adapterChanExpect[2][2] = { {1, 1}, {2, 2} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
    CHECK_EQUAL(adapterChanExpect[pinIdx][*siteItr-1], chans[*siteItr]);
    //std::cout << "OVI GetSlotChannel, PinM: chans: " << chans[*siteItr] << std::endl;
  }

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
      CHECK_EQUAL(adapterChanExpect[pinIdx][*siteItr-1], chans[*siteItr]);
      //std::cout << "OVI GetSlotChannel, PinML: chans: " << chans[*siteItr] << std::endl;
    }
  }
  //  chanExpects[siteIdx][chanIdx]
  int chanExpects[2][2] = { {1, 2}, {1, 2} };
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
    for (chanId = 0, ipinItr = ipins.Begin(*siteItr); !ipinItr.End(); ++ipinItr, ++chanId) {
      int chan = (*ipinItr).GetBoardChannel();
      CHECK_EQUAL(chanExpects[*siteItr-1][chanId], chan);
      //std::cout << "OVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
    }
  }
}

#ifdef  FVMVTesting

TEST(FVMVAverageAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	  printf ("\n ------FVMV average atomic split API test using FVMVTestValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins);

    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
 
		TIME.Wait ( 1.5 msec);

    	//	VI.SetMeasureVRange (lowpins, pvalues->measv_range);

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
//	cout << "Delay =" <<  delay_man->GetLastQueuedDelay() << endl ; 
          measres.SetValue(piter, measval);
			  }
        RunTime.SetActiveSites (saved_sites);    

		TIME.StopTimer();

      CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		  IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(pvalues->measv_exp), measres);
//	cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	  }
   
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}


TEST(FVMVAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
    printf ("\n ------FVMV average atomic API test using FVMVTestValues---------\n");;
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvipins");
    test_values *pvalues;

    VI.Initialize  (lowpins);

    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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
 
		TIME.Wait ( 1.5 msec);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
    	VI.MeasureVAverage (lowpins, measres, pvalues->measv_exp);
// cout << "Delay =" <<  delay_man->GetLastQueuedDelay() << endl ;
      CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		  IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(pvalues->measv_exp), measres);
//	      cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}

TEST(FVMVAverageComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
    printf ("\n ------FVMV average composite API test using FVMVTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins);


    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate    (lowpins, VI_GATE_ON);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);

        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.Force (lowpins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

		TIME.Wait ( 1.5 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				VI.ClearMeasurements (lowpins[piter]);		
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);      

    			VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp), measres);
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}



TEST(FVMVSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
    printf ("\n ------FVMV samples atomic API test  using FVMVTestValues---------\n");;
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvipins");
    test_values *pvalues;


    VI.Initialize  (lowpins);

    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
//    VI.SetMeasureSamples (lowpins, 10);
    VI.SetMeasureSamples (lowpins, 2);

    for (i = 0; FVMVTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVTestValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
        // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
        VI.SetClampsI (lowpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		TIME.Wait ( 1.5 msec);

    	VI.MeasureVSamples (lowpins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, 
      		fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;

	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}

TEST(FVMVSamplesAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
    printf ("\n ------FVMV samples atomic split API test using FVMVTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.Initialize  (lowpins);


    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

		TIME.Wait ( 1.5 msec);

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
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}

#if 1
TEST(FVMVSamplesComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
    printf ("\n ------FVMV samples composite API test using FVMVTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    UnsignedM1D meascount(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins);

    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

		TIME.Wait ( 1.5 msec);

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
				TIME.Wait ( 60 usec);
    			VI.ReadMeasureCount (lowpins[piter], meascountval, 10);
                meascount.SetValue(piter, meascountval);
    			VI.ReadMeasureSamples (lowpins[piter], measval, pvalues->measv_exp);
                measres.SetValue(piter, measval);
                measres.SetValue(piter, measval);
			}
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;

        CHECK_EQUAL(10, meascount );
	}
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif

#endif //  #ifdef  FVMVTesting


#ifdef  FVMVDiffTesting

TEST(FVMVDiffAverageAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff average atomic split API test using FVMVDiffTestValues---------\n");
// cout << " WHY ARE MY PRINTS NOT SHOWING UP!!!!"  << endl ;

    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");

    FloatM1D 	measres(lowpins.GetNumPins());
    PinML 		allpins(lowpins+highpins);  
    diff_test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate    (allpins, VI_GATE_ON);

    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
      VI.SetBandwidthV (allpins, pvalues->comp, 0);
      VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
       CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, comp_type);

    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
      VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
// cout << " highpins Delay =" <<  delay_man->GetLastQueuedDelay() << endl ;
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);
// cout << " lowpins Delay =" <<  delay_man->GetLastQueuedDelay() << endl ;

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);

		TIME.Wait ( 1.5 msec);

		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				      VI.ClearMeasurements (lowpins[piter]);		
				      VI.StartMeasureDiff (lowpins[piter], highpins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);  
// cout << " StartMeasureDiff =" <<  delay_man->GetLastQueuedDelay() << endl ;
    			      VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->meas_exp);
                measres.SetValue(piter, measval);
			      }
        RunTime.SetActiveSites (saved_sites);    

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
//	            cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	 }

   VI.Gate (allpins, VI_GATE_OFF_LOZ);
   VI.ForceV (allpins, 0 V);
}


TEST(FVMVDiffAverageComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff average composite API test using FVMVDiffTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM1D 	measres(lowpins.GetNumPins());
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate    (allpins, VI_GATE_ON);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
		
      VI.SetBandwidthV (allpins, pvalues->comp, 0);
      VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
       CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, comp_type);

      // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
      VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		TIME.Wait ( 1.5 msec);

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
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	}
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}


TEST(FVMVDiffAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff average atomic API test using FVMVDiffTestValues---------\n");;
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate    (allpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

    for (i = 0; FVMVDiffTestValues[i].force < 9999; i++)
    {
    	pvalues = FVMVDiffTestValues + i;
      VI.SetBandwidthV (allpins, VI_COMP_MIN_SETTLING_TIME, 0);   	
      VI.SetBandwidthV (allpins, pvalues->comp, 0);
      VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
       CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, comp_type);

      // The I range is needed here for the correct settling time calculation:
    	VI.SetMeasureIRange (allpins, pvalues->measi_range);
      VI.SetClampsI (allpins, pvalues->high_clamp, pvalues->low_clamp);
    	VI.ForceV (highpins, pvalues->ref_force);
    	VI.ForceV (lowpins, pvalues->force, pvalues->force_range);

		TIME.Wait ( 1.5 msec);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		  VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);
//        TIME.Wait (300 usec);
        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->meas_exp), measres);
//	        cout << " After Check Close =" <<  delay_man->GetLastQueuedDelay()*1e6 << endl ;
	}   
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}




TEST(FVMVDiffSamplesAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff samples atomic split API test using FVMVDiffTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    diff_test_values *pvalues;


    VI.Initialize  (lowpins+highpins);
    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

		TIME.Wait ( 1.5 msec);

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

TEST(FVMVDiffSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff samples atomic API test using FVMVDiffTestValues---------\n");;
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

		TIME.Wait ( 1.5 msec);

    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
		  VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

        CHECK_CLOSE(pvalues->meas_exp, measres, 
      		fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	}  
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
}


TEST(FVMVDiffSamplesComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
    printf ("\n ------FVMVDiff samples composite API test using FVMVDiffTestValues---------\n");;
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		cbitpins("allovicbitpins");
    FloatM2D 	measres(lowpins.GetNumPins(), 10);
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

		TIME.Wait ( 1.5 msec);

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

#endif // #ifdef  FVMVDiffTesting


#ifdef  FVMVITesting
TEST(FVMVIAverageComposite) 
{
	printf ("\n ------FVMVI average composite API test using FVMVILowPinsValues and FVMVIHighPinsValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    PinML 		cbitpins("allovicbitpins");
    test_values *pvalues;

  	CBIT.Close( cbitpins );
		TIME.Wait (1 msec);

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);


cout << "FVMVILowPinsValues" << endl;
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
				VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measi_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);   

    	    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
                measresi.SetValue(piter, measval);
   	    	VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
                measresv.SetValue(piter, measval);


				TIME.Wait (5.04 usec);
				VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        
				TIME.Wait (5.04 usec);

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

cout << "FVMVIHighPinsValues" << endl;
    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 1A range:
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
		    TIME.Wait (3 msec);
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
	CBIT.Open( cbitpins );
}


TEST(FVMVIAverageAtomicSplit) 
{
	printf ("\n ------FVMVI average atomic split API test using FVMVILowPinsValues and FVMVIHighPinsValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

cout << "FVMVILowPinsValues" << endl;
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
  		TIME.Wait (3 msec);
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

#ifdef failures
cout << "FVMVIHighPinsValues" << endl;  
    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 1000mA range: 
    for (i = 0; FVMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FVMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);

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
    		      TIME.Wait (3 msec);	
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
#endif    
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}

TEST(FVMVIAverageAtomic) 
{
	printf ("\n ------FVMVI average atomic API test using FVMVILowPinsValues and FVMVIHighPinsValues---------\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

cout << "FVMVILowPinsValues" << endl;  
 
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


cout << "FVMVIHighPinsValues" << endl;     
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 1000mA range:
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
		TIME.Wait (5 msec);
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

#endif // #ifdef  FVMVITesting


#ifdef  FIMVITesting

TEST(FIMVIAverageAtomicSplit) 
{
	printf ("\n ------FIMVI average atomic split API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		cbitpins("allovicbitpins");

    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

//	  CBIT.Close( cbitpins );
	
cout << "FIMVILowPinsValues" << endl;

    // Low pins:
    for (i = 0; FIMVILowPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVILowPinsValues + i;

		VI.SetBandwidthV (lowpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (lowpins, pvalues->measi_range);
// cout << "   SetMeasureIRange  = " << pvalues->measi_range   ;
    	VI.ForceI (lowpins, pvalues->force, pvalues->force_range);
// cout << "   ForceI  = " << pvalues->force  << " range = " << pvalues->force_range ;
    	VI.SetMeasureVRange (lowpins, pvalues->measv_range);
// cout << "   SetMeasureVRange  = " << pvalues->measv_range   ;
        VI.SetClampsV (lowpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
// cout << "   SetClampsV  hiclamp = " << pvalues->high_clamp -Vgs  << "  low clamp "<< pvalues->low_clamp -Vgs  ;
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (3 msec);
// EV_BreakPoint( "FIMVIAverageAtomicSplit low pins" );
		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				      VI.ClearMeasurements (lowpins[piter]);		
              VI.StartMeasure (lowpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				      TIME.Wait (300 usec);
				      VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
    	        VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measi_exp);
              measresi.SetValue(piter, measval);
// cout << "   ReadMeasureAverage current = " << measval ;
    		      VI.ReadMeasureAverage (lowpins[piter], measval, pvalues->measv_exp - Vgs);
              measresv.SetValue(piter, measval);
// cout << "   ReadMeasureAverage voltage = " << measval;
			      }
        RunTime.SetActiveSites (saved_sites);    
// cout  <<  endl;
    CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
// cout  << endl << endl;
	}
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

cout << "FIMVIHighPinsValues" << endl;
    // High pins - just to test the 1000mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		  VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
// cout << "SetMeasureIRange  = " << pvalues->measi_range   ;
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
// cout << "   ForceI  = " << pvalues->force  << " range = " << pvalues->force_range ;
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
// cout << "   SetMeasureVRange  = " << pvalues->measv_range   ;
      VI.SetClampsV (highpins, pvalues->high_clamp -Vgs, pvalues->low_clamp -Vgs);
// cout << "   SetClampsV  hiclamp = " << pvalues->high_clamp -Vgs  << "  low clamp "<< pvalues->low_clamp -Vgs  ;
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (6 msec);
// EV_BreakPoint( "FIMVIAverageAtomicSplit high pins" );
		// Need to serialize pins and sites that are on the same board:
        Sites saved_sites = ActiveSites; 
        FloatM measval;
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
            {
            	RunTime.SetActiveSites (*siter);
				      VI.ClearMeasurements (highpins[piter]);
				      VI.StartMeasure (highpins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE);        
				      TIME.Wait (300 usec);
				      VI.StartMeasure (highpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
    			    VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measi_exp);
              measresi.SetValue(piter, measval);
// cout << "   ReadMeasureAverage current = " << measval;
    			    VI.ReadMeasureAverage (highpins[piter], measval, pvalues->measv_exp - Vgs);
              measresv.SetValue(piter, measval);
// cout << "   ReadMeasureAverage voltage = " << measval ;

// EV_BreakPoint( "FIMVIAverageAtomicSplit\n");

			      }
// cout << endl;
        RunTime.SetActiveSites (saved_sites);    
        CHECK_CLOSE(pvalues->measi_exp, measresi, 
      		fabs(pvalues->measi_exp * pvalues->measi_accuracy));
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", 
        	FloatS(pvalues->measi_exp), measresi);
        CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, 
      		fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
        	FloatS(pvalues->measv_exp - Vgs), measresv);
// cout << endl  << endl;
	}
//    CBIT.Open( cbitpins );
    VI.Gate 	  (highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (highpins);
}


TEST(FIMVIAverageComposite) 
{
	printf ("\n ------FIMVI average composite API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM1D 	measresi(lowpins.GetNumPins());
    FloatM1D 	measresv(lowpins.GetNumPins());
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

cout << "FIMVILowPinsValues" << endl;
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

cout << "FIMVIHighPinsValues" << endl;
    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 1000mA range:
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
		TIME.Wait (6 msec);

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

TEST(FIMVIAverageAtomic) 
{
	printf ("\n ------FIMVI average atomic API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    FloatM1D 	measres;
    IntM1D 		alarms;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 1);

cout << "FIMVILowPinsValues" << endl;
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
    
    VI.Gate       (lowpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (lowpins);

cout << "FIMVIHighPinsValues" << endl;
    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);
    VI.SetMeasureDelay (highpins, 5.04 usec);
    VI.SetMeasureSamples (highpins, 1);

    // High pins - just to test the 1000mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (6 msec);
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


TEST(FIMVISamplesAtomic) 
{
	printf ("\n ------FIMVI samples atomic API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

cout << "FIMVILowPinsValues" << endl;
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

cout << "FIMVIHighPinsValues" << endl;
    // High pins - just to test the 1000mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (6 msec);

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

TEST(FIMVISamplesAtomicSplit) 
{
	printf ("\n ------FIMVI samples atomic split API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);
    VI.SetMeasureDelay (lowpins, 5.04 usec);
    VI.SetMeasureSamples (lowpins, 10);

cout << "FIMVILowPinsValues" << endl;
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

cout << "FIMVIHighPinsValues" << endl;
    // High pins - just to test the 1000mA range:
    for (i = 0; FIMVIHighPinsValues[i].force < 9999; i++)
    {
    	pvalues = FIMVIHighPinsValues + i;

		VI.SetBandwidthV (highpins, pvalues->comp, 0);
    	VI.SetMeasureIRange (highpins, pvalues->measi_range);
    	VI.ForceI (highpins, pvalues->force, pvalues->force_range);
    	VI.SetMeasureVRange (highpins, pvalues->measv_range);
        VI.SetClampsV (highpins, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (6 msec);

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

TEST(FIMVISamplesComposite) 
{
	printf ("\n ------FIMVI samples composite API test using FIMVILowPinsValues and FIMVIHighPinsValues---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    FloatM2D 	measresi(lowpins.GetNumPins(), 10);
    FloatM2D 	measresv(lowpins.GetNumPins(), 10);
    test_values *pvalues;

    VI.Initialize  (lowpins+highpins);

    VI.ForceV  (lowpins, 0 V);
    VI.Connect (lowpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (lowpins, VI_GATE_ON);

cout << "FIMVILowPinsValues" << endl;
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

cout << "FIMVIHighPinsValues" << endl;

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (highpins, VI_GATE_ON);

    // High pins - just to test the 1000mA range:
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
		TIME.Wait (6 msec);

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

#endif // #ifdef  FIMVITesting


#ifdef  LocalTesting

TEST(LocalMode) 
{
	printf ("\n ------Local mode and gate off test using localValues---------\n");
    int 		idx;
    FloatM1D 	measres1;
    FloatM1D 	measres2;
    FloatM1D 	measres3;
    FloatM1D 	measres4;
    FloatM1D 	measres5;
    PinML 		highpins("highvipins");
    PinML 		cbitpins("allovicbitpins");

    VI.Initialize  (highpins);


	test_values localValues = { 0.0010, 0.050, 7, -2,  8, 0.10, 3.0, ACC2, 0.0001, ACC2, VI_COMP_MIN_OVERSHOOT};
  test_values *pvalues = &localValues;

	CBIT.Close( cbitpins );

    VI.ForceV  (highpins, 0 V);
    VI.Connect (highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ (highpins, VI_MODE_LOCAL);
    VI.Gate    (highpins, VI_GATE_ON);

    VI.SetMeasureSamples (highpins, 10);
    VI.SetMeasureDelay (highpins, 5.04 usec);
	VI.SetBandwidthV (highpins, pvalues->comp, 0.1 uF);

    // The V range is needed for the clamps.
	//
    VI.SetMeasureVRange (highpins, pvalues->measv_range);
    VI.Force (highpins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp - Vgs, pvalues->low_clamp - Vgs);
	TIME.Wait (15 msec);
    VI.MeasureVAverage (highpins, measres1, pvalues->measv_exp);

    VI.ConnectDZ  (highpins, VI_MODE_REMOTE);
	TIME.Wait (15 msec);
    VI.MeasureVAverage (highpins, measres2, pvalues->measv_exp);

    VI.Connect (highpins, VI_TO_DUT, VI_MODE_LOCAL);
	TIME.Wait (15 msec);
    VI.MeasureVAverage (highpins, measres3, 0);

	CBIT.Open( cbitpins );

    VI.Gate (highpins, VI_GATE_OFF_LOZ);
	TIME.Wait (15 msec);
    VI.MeasureVAverage (highpins, measres4, 0);

    CHECK_CLOSE(pvalues->measv_exp, measres1, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(pvalues->measv_exp, measres2, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(pvalues->measv_exp, measres3, fabs( pvalues->measv_exp * pvalues->measv_accuracy ));
    CHECK_CLOSE(500 mV,             measres4, fabs( 5.0 * pvalues->measv_accuracy ));

    
	IO.Print (IO.Stdout, "Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres1);
	IO.Print (IO.Stdout, "Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres2);
	IO.Print (IO.Stdout, "Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres3);
	IO.Print (IO.Stdout, "Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0.76), measres4);

    VI.Force (highpins, VI_FORCE_I, 0.0, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

	CBIT.Open( cbitpins );

    VI.ConnectDZ (highpins, VI_MODE_LOCAL);
    VI.Disconnect (highpins);

//	EV_BreakPoint( "Local mode and gate off test...\n");
}
#endif // #ifdef  LocalTesting



#ifdef  DelaySampleTesting
TEST(DelayAndSamples) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\n ------Measure delay and samples test---------\n");
    FloatM2D 	measres;
    PinML 		lowpins("lowvipins");

    VI.Initialize  (lowpins);

    VI.ForceV  (lowpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (lowpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

#endif // #ifdef  DelaySampleTesting


#ifdef  TriggerTesting

TEST(TriggersAtomicSplit) 
{
	printf ("\n ------Triggers atomic split API test using FVMVIHighPinsValues---------\n");
    PinML 		pins("highvipins");
    PinM 		  trigpin("trigpin");
    PinML 		cbitpins("allovicbitpins");

    FloatM2D 	measresi(pins.GetNumPins(), 1000);
    FloatM2D 	measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

	//	IO.Print (IO.Stdout, "\n***** Data Set : FVMVIHighPinsValues\n\n" );

    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate    (pins, VI_GATE_ON);
    VI.SetMeasureDelay (pins, 5.04 usec);
    VI.SetMeasureSamples (pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

	CBIT.Close( cbitpins );

    pvalues = FVMVIHighPinsValues;

	VI.SetBandwidthV (pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
	//
    VI.SetMeasureIRange (pins, pvalues->measi_range);
    VI.ForceV (pins, pvalues->force - Vgs, pvalues->force_range);
    VI.SetMeasureVRange (pins, pvalues->measv_range);
    VI.SetClampsI (pins, pvalues->high_clamp, pvalues->low_clamp);

	// The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
	//
	TIME.Wait (25 msec);

	// Test start trigger:
	//
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
	//
    Sites saved_sites = ActiveSites; 
    FloatM1D measval;
    UnsignedM meascountval;
    BoolM timeoutstatus;
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
	{
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
    		VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
    		VI.ReadMeasureCount (pins[piter], meascountval, 0);
    		CHECK_EQUAL (0, meascountval);

			SYS.GenerateTrigger (trigpin);
            timeoutstatus = VI.Wait (pins[piter]);

			///////////////////////////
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
	}
    RunTime.SetActiveSites (saved_sites);    

    CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv, fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

	// Test step trigger:
	//
    VI.SetMeasureSamples (pins, 10);
    VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");

	// Need to serialize pins and sites that are on the same board:
	//
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
	{
    	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
        {
        	RunTime.SetActiveSites (*siter);
			VI.ClearMeasurements (pins[piter]);		
    		VI.StartMeasure (pins[piter], VI_MEASURE_I, VI_MEASURE_SAMPLES);        
            for (int idx = 1; idx <= 10; idx++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, idx);
    			CHECK_EQUAL (idx, meascountval);
            }    

			VI.StartMeasure (pins[piter], VI_MEASURE_V, VI_MEASURE_SAMPLES);        
            for (int idx = 11; idx <= 20; idx++)
            {
    			SYS.GenerateTrigger (trigpin);
            	TIME.Wait (5.04 usec);
    			VI.ReadMeasureCount (pins[piter], meascountval, idx);
    			CHECK_EQUAL (idx, meascountval);
            }    

    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measi_exp);
            measresi.SetValue(piter, measval);
    		VI.ReadMeasureSamples (pins[piter], measval, pvalues->measv_exp - Vgs);
            measresv.SetValue(piter, measval);
		}
	}
    RunTime.SetActiveSites (saved_sites);    
    for (int piter = 0; piter < pins.GetNumPins(); ++piter)
    {
    	CHECK_CLOSE(pvalues->measi_exp, measresi[piter].Slice(0,9), fabs(pvalues->measi_exp * pvalues->measi_accuracy));
	    CHECK_CLOSE(pvalues->measv_exp - Vgs, measresv[piter].Slice(0,9), fabs((pvalues->measv_exp - Vgs) * pvalues->measv_accuracy));

    	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
        {
	    	CHECK_EQUAL(UTL_FAIL_VALUE, measresi[piter].Slice(10, 999));
    		CHECK_EQUAL(UTL_FAIL_VALUE, measresv[piter].Slice(10, 999));
        }    
	}
    
	CBIT.Open( cbitpins );

    VI.Gate       (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
}



TEST(TriggersCompositeSplit) 
{
	printf ("\n ------Triggers composite split API test using FVMVIHighPinsValues---------\n");
    PinML 		pins("highvipins");
    PinM 		trigpin("trigpin");
    FloatM2D 	measresi(pins.GetNumPins(), 1000);
    FloatM2D 	measresv(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.Initialize  (pins);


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

			////////////////////////////////////////////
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

TEST(VDiffTriggersAtomicSplit) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\n ------VDiff triggers atomic split API test using FVMVDiffTestValues---------\n");
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    PinM 		trigpin("trigpin");
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.Initialize  (allpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////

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

			////////////////////////////////////////////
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

TEST(VDiffTriggersComposite) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\n ------VDiff triggers composite API test using FVMVDiffTestValues---------\n");
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinM 		trigpin("trigpin");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.Initialize  (allpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

			////////////////////////////////////////////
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
#endif // #ifdef  TriggerTesting


#ifdef  TimeoutTesting
TEST(Timeout) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\n ------Timeout test using FVMVDiffTestValues---------\n");
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinM 		  trigpin("trigpin");
    PinML 		allpins(lowpins+highpins);
    FloatM2D 	measres(lowpins.GetNumPins(), 1000);
    diff_test_values *pvalues;

    VI.Initialize  (allpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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
#endif // #ifdef  TimeoutTesting


#ifdef  SerialTesting
TEST(SerialAverageAtomic) 
{
	printf ("\n ------Serial average atomic API test using FVMVIHighPinsValues---------\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		highpins("highvipins");
    test_values *pvalues;

    VI.Initialize  (highpins);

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

TEST(SerialSamplesAtomic) 
{
	printf ("\n ------Serial samples atomic API test using FVMVIHighPinsValues---------\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		highpins("highvipins");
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

TEST(VDiffSerialAverageAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\n ------VDiff serial average atomic API test using FVMVDiffTestValues---------\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (allpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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

	  TIME.Wait (3 msec);
	  VI.MeasureVdiffAverage (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	  IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", 
    	FloatS(pvalues->meas_exp), measres);
	
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
	  VI.SetMeasureMethod (MEASURE_PARALLEL);
}

TEST(VDiffSerialSamplesAtomic) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
{
	printf ("\n ------VDiff serial samples atomic API test using FVMVDiffTestValues---------\n");
    int 		i;
    FloatM2D 	measres;
    PinML 		lowpins("lowvipins");
    PinML 		highpins("highvipins");
    PinML 		allpins(lowpins+highpins);
    diff_test_values *pvalues;

    VI.Initialize  (allpins);

    VI.ForceV  (allpins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (allpins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
/////////////////////////////////////////////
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
	  TIME.Wait (3 msec);
	  VI.MeasureVdiffSamples (lowpins, highpins, measres, pvalues->meas_exp);

    CHECK_CLOSE(pvalues->meas_exp, measres, 
    	fabs(pvalues->meas_exp) * pvalues->meas_accuracy);
	
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.ForceV (allpins, 0 V);
	  VI.SetMeasureMethod (MEASURE_PARALLEL);
}
#endif // #ifdef  SerialTesting


#ifdef  VMTesting
TEST(VM) 
{
	printf ("\n ------VM  test---------\n");
    int 		i;
    FloatM1D 	measres;
    PinML 		lowpins ("lowvipins");
    PinML 		highpins("highvipins");

    VI.Initialize  (lowpins+highpins);

    PinML 		cbitpins("allovicbitpins");
    CBIT.Close( cbitpins );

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
    double vexp = 0.172;// 5.0 V / (2 * 3900 + 470) * (3900 + 470) - Vgs;
   	VI.MeasureVAverage (highpins, measres, vexp);

    CHECK_CLOSE(vexp, measres, vexp * ACC2);
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vexp), measres);
    
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
    VI.Disconnect  (lowpins + highpins);
    CBIT.Open( cbitpins );
}
#endif // #ifdef  VMTesting


#ifdef   ABUSTesting

TEST(ABUSConnection)
{
    printf ("\n ------Testing ABUS connection---------\n");
    printf ("Needs 'setenv LTX_GPIB_OPTIONS ignore_build_config' if run from a view!\n");
    PinM  ovipin 		  ("pin3");
    PinM  ovibpin		  ("pin5");
    PinM  oviABUSpin 	("pin1");
    PinM  ovibABUSpin	("pin2");
    PinM  dvmpin			("dvmpin");
    PinML lowpins     ("lowvipins");
    PinML highpins    ("highvipins");


//    VI.Initialize  (ovibpin);


   
    // Setup source:
    PinML vsrcpins = PinML(ovipin) + oviABUSpin;
    VI.ForceV  			    (vsrcpins, 0 V);
    VI.SetBandwidthV 	  (vsrcpins, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureIRange (ovipin, 5 mA);
    VI.SetClampsI 		  (ovipin, 5 mA);
    VI.SetMeasureIRange (oviABUSpin, 50 uA);
    VI.SetClampsI 	   	(oviABUSpin, 50 uA);
    VI.Gate    			    (vsrcpins, VI_GATE_ON);
    VI.ForceV  			    (ovipin, 5 V);

    PinML isrcpins = PinML(ovibpin) + ovibABUSpin;
    VI.ForceI  			(ovibpin, 1 mA);
    VI.ForceI  			(ovibABUSpin, 20 uA);
    VI.SetClampsV 	(isrcpins, 6 V, -4 V);
    VI.Gate    			(isrcpins, VI_GATE_ON);

	// Setup measure
    DMM.Initialize    	  (dvmpin);
    DMM.SetMeasureMode    (dvmpin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples (dvmpin, 10);
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

    	VIConnectPathM connect_path;
    	VIConnectModeM connect_mode;
        FloatM res;
#if 0
		// Connect cal bus - pin to DVM -------------------------------------- 
	    SYS.Connect (ovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	connect_path = VI.GetConnectPath (ovipin); 
    	CHECK(connect_path == VI_TO_ABUS);
    	connect_mode = VI.GetConnectMode (ovipin); 
    	CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    	connect_mode = VI.GetConnectDZMode (ovipin); 
   		CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
       
		// Do a DVM measure:
    	DMM.Measure (dvmpin, 6.0 V, 0.0001 V, res, 5 V);
        CHECK_CLOSE (5 V, res, 5 V * ACC1);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), res);
		
	    SYS.Disconnect (ovipin, dvmpin); 
    	connect_path = VI.GetConnectPath (ovipin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
    	connect_mode = VI.GetConnectDZMode (ovipin); 
   		CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);
#endif

		// Measure disconnected:
//    	DMM.Measure (dvmpin, 1 V, 0.0001 V, res, 0 V);
//        CHECK_CLOSE (0 V, res, 0.2 V);
//		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(0 V), res);

		// Cal bus: pin to pin local ----------------------------------------
	    SYS.Connect (ovipin,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     ovibpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
    	connect_path = VI.GetConnectPath (ovipin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (ovipin); 
    	CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    	connect_path = VI.GetConnectPath (ovibpin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (ovibpin); 
    	CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

                TIME.Wait( 25 msec );

		// Do a measure:
		VI.StartMeasure (ovipin, VI_MEASURE_I, VI_MEASURE_AVERAGE,        
        				 5 mA, 1, 5.04 usec);  
    TIME.Wait(50 usec);      
    	VI.ReadMeasureAverage (ovipin, res, -1 mA);
        CHECK_CLOSE (-1 mA, res, 1 mA * ACC1);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-1 mA), res);
		
    	VI.Gate    	   (PinML(ovibpin)+ovipin, VI_GATE_OFF_LOZ);
	    SYS.Disconnect (ovipin, ovibpin); 
    	connect_path = VI.GetConnectPath (ovipin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
    	connect_path = VI.GetConnectPath (ovibpin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

                TIME.Wait( 25 msec );

		// Measure disconnected:
		VI.StartMeasure (ovipin, VI_MEASURE_I, VI_MEASURE_AVERAGE,        
        				 5 mA, 1, 5.04 usec);   
    TIME.Wait(50 usec);       
    	VI.ReadMeasureAverage (ovipin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);

        // ABUS bus: pin to pin local ---------------------------------------
	    SYS.Connect (oviABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     ovibABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 

    	connect_path = VI.GetConnectPath (oviABUSpin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (oviABUSpin); 
    	CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    	connect_path = VI.GetConnectPath (ovibABUSpin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (ovibABUSpin); 
    	CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

                TIME.Wait( 25 msec );

		// Do a measure:
		VI.StartMeasure (oviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,        
        				 50 uA, 1, 5.04 usec);     
    TIME.Wait(150 usec);     
    	VI.ReadMeasureAverage (oviABUSpin, res, -20 uA);
        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-20 uA), res);

	    SYS.Disconnect (oviABUSpin, ovibABUSpin); 
    	connect_path = VI.GetConnectPath (oviABUSpin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
    	connect_path = VI.GetConnectPath (ovibABUSpin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

                TIME.Wait( 25 msec );

		// Measure disconnected:
		VI.StartMeasure (oviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,        
        				 50 uA, 1, 5.04 usec);   
    TIME.Wait(50 usec);       
    	VI.ReadMeasureAverage (oviABUSpin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);
#if(0)
		// ABUS bus: pin to pin remote/vm ---------------------------------------
        // Note that for some reason the measured voltages don't make sense
        // and we will measure the current. That doesn't let us differentiate
        // from the LOCAL/LOCAL case, but it was tested manually that if one 
        // of the channels is in VM and the other in LOCAL, there is no current
        // flowing. We can't automate the latter, because the system driver
        // would issue a message that such a connection is not possible, because
        // the tro channels can't meet on a common line.
	    SYS.Connect (oviABUSpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM, 
    			     ovibABUSpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE); 

    	connect_path = VI.GetConnectPath (oviABUSpin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (oviABUSpin); 
    	CHECK_EQUAL(VI_MODE_VM, connect_mode);
    	connect_path = VI.GetConnectPath (ovibABUSpin); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_mode = VI.GetConnectMode (ovibABUSpin); 
    	CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);

		// Do a measure:
		VI.StartMeasure (oviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);        
    	VI.ReadMeasureAverage (oviABUSpin, res, -20 uA);
        CHECK_CLOSE (-20 uA, res, 20 uA * ACC3);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(-20 uA), res);

    	VI.Gate    	   (PinML(ovibABUSpin)+oviABUSpin, VI_GATE_OFF_LOZ);
	    SYS.Disconnect (oviABUSpin, ovibABUSpin); 
    	connect_path = VI.GetConnectPath (oviABUSpin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);
    	connect_path = VI.GetConnectPath (ovibABUSpin); 
    	CHECK_EQUAL(UTL::VI_DISCONNECTED, connect_path);

		// Measure disconnected:
		VI.StartMeasure (oviABUSpin, VI_MEASURE_I, VI_MEASURE_AVERAGE,        
        				 50 uA, 1, 5.04 usec);        
    	VI.ReadMeasureAverage (oviABUSpin, res, 0 mA);
        CHECK_CLOSE (0 mA, res, 0.2 mA);
		IO.Print (IO.Stdout, "Exp: %gA, Meas: %gA\n", FloatS(0 mA), res);
#endif		
    }
    RunTime.SetActiveSites (saved_sites);    
}
#endif // #ifdef  ABUSTesting


#ifdef   SequenceTesting
TEST(FVMVSequence) 
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
{
	printf ("\n ------FVMV sequence test ---------\n");
    int 		i;
    PinML 		lowpins("lowvipins");
    FloatM1D 	measres(lowpins.GetNumPins());
    test_values *pvalues;

    PinML 		cbitpins("allovicbitpins");
    CBIT.Close( cbitpins );
    TIME.Wait(1 msec);
    VI.Initialize  (lowpins);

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
        			SEQ.Wait(1 msec);
					VI.StartMeasure (lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
					// Wait for the ADC:
        			SEQ.Wait(100 usec);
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
		CHECK_CLOSE (fv, measres, fv * ACC2);
		IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(fv), measres);
    }    

	// Clean up:
    CBIT.Open( cbitpins );
    VI.Gate (lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV (lowpins, 0 V);
}
#endif // #ifdef  SequenceTesting


#ifdef   DCTestTesting
TEST(FVMVDCtest) 
{
	printf ("\n ------FVMV DC test---------\n");

    PinML 	pins("pin1+pin2");
    int 	num_pins = pins.GetNumPins();
    
    VI.Initialize  (pins);

    // Setup an initial condition
    VI.SetMeasureIRange (pins, 5 mA);
    VI.ForceV (pins, 0 V);
/////////////////////////////////////////////
    VI.Disconnect (pins);  // DON'T REMOVE THAT - YOU MAY BLOW UP THE CHICKLET!
/////////////////////////////////////////////
    VI.Gate (pins, VI_GATE_ON);

	DCTEST.Setup (pins, VI_FORCE_V, 5 V, 6 V, VI_MEASURE_V, 6 V, 5 mA, -5 mA, 5 V * (1 + ACC2), 5 V * (1 - ACC2));
  
  TIME.Wait (900 usec);
cout << "Test parallel" << endl;
	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && measurements < DCTEST.GetHighLimits(pins));

cout << "Test serial" << endl;
	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
	IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(5 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(pins) && measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);

    VI.Disconnect (pins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK_EQUAL(VI_RESOURCE_LOCAL, info.ResourceTypes);
    CHECK_EQUAL(VI_FORCE_V, info.ForceTypes);
    CHECK_EQUAL(VI_MEASURE_V, info.MeasureTypes);
    CHECK_EQUAL(VI_NO_BREAK, info.Sequence);
    CHECK_CLOSE(5 V, info.ForceValues, 1 uV);
    CHECK_CLOSE(6 V, info.ForceRanges, 1 uV);
    CHECK_CLOSE(6 V, info.MeasureRanges, 1 uV);
    CHECK_CLOSE(-5 mA, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(5 mA, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
}

#endif // #ifdef  DCTestTesting


TEST(ChickletOff)
{
    Chicklet*  pchick;  
    PinML ovipins("allovipins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(ovipins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;

    PinML ovibpins("allovipins");
    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML(ovibpins).Begin()).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;
}

