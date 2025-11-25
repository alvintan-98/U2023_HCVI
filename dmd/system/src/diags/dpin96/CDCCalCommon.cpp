//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCalCommon.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describe stuff common for variete DPIN128 DC calibration procedures
//             
//
// 01/02/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include "CDCCalCommon.h"


using namespace std;
using namespace pate;
using namespace csc;



// VREF & ADC DC CAL settings
// CPx stand for CalibrationPoint; TPx stand for TestPoint
const double VREF_AND_ADC_CP1 = -0.5;       // -0.5 [V]
const double VREF_AND_ADC_CP2 = +5.5;       // +5.5 [V]
const double VREF_AND_ADC_TP0 = +2.5;       // +2.5 [V]
const double VREF_AND_ADC_TP1 = -1.5;       // -1.5 [V]
const double VREF_AND_ADC_TP2 = +6.5;       // +6.5 [V]
const double VREF_AND_ADC_MAX_OFFSET = 0.1; // 100 [mV]


//----------------------------------------------------------------------------------------
// COMMON DATA
//----------------------------------------------------------------------------------------
// GND_OFS is used to compensate for the difference between 'CalBus GND' and 'DUT GND'
// for all 'output' levels (VIH, VIL, VTT, FV)
// MUST BE -2.0 mV to do characterization (thru Calbus) 'right'  
// MUST BE +0.7mV to do all 'output' levels 'right' with REFERENCE=connector_GND
double GND_OFS           = +0.002817;//+0.002864;     // +2.864 mV 

int    NUM_ADC_SAMPLES   = 20;
double VR_min[NUM_VR]    = {VR_MIN_VR0, VR_MIN_VR1, VR_MIN_VR2, VR_MIN_IR};
double VR_mid[NUM_VR]    = {VR_MID_VR0, VR_MID_VR1, VR_MID_VR2, VR_MID_IR};
double VR_range[NUM_VR]  = {VR_RANGE_VR0, VR_RANGE_VR1, VR_RANGE_VR2, VR_RANGE_IR};
double VR_res[NUM_VR]    = {VR_RES_VR0/*61.0352e-6*/, VR_RES_VR1/*122.07e-6*/, 
                            VR_RES_VR2/*244.141e-6*/, VR_RES_IR/*30.5176e-6*/};
double IR_range[NUM_IR]  = {2e-6, 8e-6, 32e-6, 128e-6, 512e-6, 2e-3, 8e-3, 32e-3};
double R_sense[NUM_IR]   = {500e3, 125e3, 31.25e3, 7.81e3, 1.95e3, 487.5, 121.8, 31.25};
static const double dv   = 0.5; // [V]

SLevels Levels[] =
   {{Level_VIH, "VIH"}  , {Level_VIL,  "VIL"}, {Level_VTT,   "VT" }, {Level_VOH,  "VOH"}, {Level_VOL,  "VOL"},
    {Level_VOH_PPMU,  "VOHP"}, {Level_VOL_PPMU,  "VOLP"}, {Level_V_VForce,   "FV" }, {Level_V_IForce,   "FI" },
    {Level_V_ClampHi,  "CLH"}, {Level_V_ClampLo,  "CLL"} };
SPpmuModes PpmuModes[] =
   {{FVMV,  "FVMV"}, {FVMI,  "FVMI"}, {FIMV,  "FIMV"}, {FIMI,  "FIMI"}};
SIrs  Irs[] = {
   {IRangeSelect_IR0,  "2uA"}, {IRangeSelect_IR1,  "8uA"},
   {IRangeSelect_IR2,  "32uA"}, {IRangeSelect_IR3,  "128uA"},
   {IRangeSelect_IR4,  "512uA"}, {IRangeSelect_IR5,  "2mA"},
   {IRangeSelect_IR6,  "8mA"}, {IRangeSelect_IR7,  "32mA"}};

TDCLvlParam DCLvlParam[NUM_LEVEL][NUM_VR] = {
//   double CP1,   CP2,  TP0,  TP1,     TP2; // CPx/TPx- Cal/Test Points
/*Level_VIH (DVH)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  5.0,  3.0,  -1.5+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -2.0+dv,    14.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_VIL (DVL)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  5.0,  3.0,  -1.5+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -2.0+dv,    14.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_VTT */
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  5.0,  3.0,  -1.5+dv,    7.0-dv },
   /*VR2*/ {0.0,  6.0,  3.0,  -2.0+dv,    14.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_VOH(CVA)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  6.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_VOL(CVB)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  6.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_VOH_PPMU (PPMU-MV)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  6.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {-0.8, +0.8, 0.0,  -1.0+dv,    +1.0-dv} },
/*Level_VOL_PPMU (PPMU-MV)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  6.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {-0.8, +0.8, 0.0,  -1.0+dv,    +1.0-dv} },
/*Level_V_VForce (PPMU-FV....)*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  6.0,  3.0,  -1.5+dv,    7.0-dv },
   /*VR2*/ {0.0,  7.0,  4.0,  -1.0+dv,    7.5-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_V_IForce (PPMU-FI)*/
//   double CP1,   CP2,  TP0,  TP1,     TP2; // CPx/TPx- Cal/Test Points
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   // (CP1=-0.3*Imax, CP2=+0.8*Imax), because we can't force large negative
   // current without an external Isource.
   /*VR1*/ {-0.3, 0.8,  0.0,  -0.3,       0.8 },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {-0.3, 0.8,  0.0,  -0.3+dv,    0.8-dv } },   // not used
   // TODO:  We might need to add another data set for MI cal via the PMU
   // comparators.
/*Level_V_ClampHi*/
{  /*VR0*/ {0.5,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.5,  5.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.5,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } },   // not used
/*Level_V_ClampLo*/
{  /*VR0*/ {0.0,  3.0,  1.5,  -0.5+dv,    3.5-dv },
   /*VR1*/ {0.0,  5.0,  3.0,  -1.0+dv,    7.0-dv },
   /*VR2*/ {0.0,  10.0, 6.0,  -1.0+dv,    11.0-dv},
   /*IR */ {0.0,  0.0,  0.0,  0.0+dv,     0.0-dv } }   // not used
};


double * DUT_GND = NULL;    // store DUT_GND voltage per pin with respect to ADC_GND


//----------------------------------------------------------------------------------------
// COMMON FUNCTIONS
//----------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------


// Changed from 300 to 3000, 6/24/05, BJW.  We may want to change
// it back at some time, when we understand the cause of the 
// settling time errors.
void REAL_TIME_SET_VOLT()               { TIME_DELAY_us(3000); }

//----------------------------------------------------------------------------------------

// Changed from 100 to 1000, 6/24/05, BJW.  We may want to change
// it back at some time, when we understand the cause of the 
// settling time errors.
void REAL_TIME_SET_ADC()               { TIME_DELAY_us(1000); }

//----------------------------------------------------------------------------------------
//##ModelId=4090515801AE
template <class T>
double TAdcMeasVolt<T>::operator()(const T * dpin, const unsigned NUM_MEAS) const
{
    double ret, result, ave=0.0;
    TIME_DELAY_us ( ADC_DELAY_PRE );
    for (int i=0; i<NUM_MEAS; i++) {
        dpin->startADCConversion();
        TIME_DELAY_us ( ADC_DELAY_SAMPLE );
        dpin->getADCMeasResult(result);
        if (i==0) { 
            _max = _min = result;
        } else {
            if (result > _max) _max = result;
            if (result < _min) _min = result;
        }                      
        ave += result;
    }
    ret = ave/NUM_MEAS;
//    cout << "measAdc(): " << ret << "  range=" << _max - _min << endl;
    return ret;
}


csc::UINT16 CSCDCCalCommon::getNumCh(void)
{

#if defined(TED_SPECIAL)
   return(5);
#else
   return(NUM_CH_D96);
#endif

}


