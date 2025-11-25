////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2008 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: spc_DataFuncs.cxx
// Created: May 27, 2008
// Description:
//         Test method functions to gather tester SPC data.
//
// History:
//           080527  -mpb- Created.
//
////////////////////////////////////////////////////////////////////////////////////


#if !defined(SPC_DATAFUNCS_HXX)
#include <spc_DataFuncs.hxx>
#endif

#if !defined(_MATH_H)
#include <math.h>  //For sqrt function
#endif

//################################################################################


//################################################################################
// Database structure - Copied from original SPC TM
void ev_DBValues::
Update (ev_DBValues &other)
{
    SumOfValuesSquared += other.SumOfValuesSquared;
    SumOfValues += other.SumOfValues;
    Count += other.Count;
    if (other.Min < Min) Min = other.Min;
    if (other.Max > Max) Max = other.Max;
    Spread = Max - Min;
}

void ev_DBValues::
Init ()
{
    SumOfValuesSquared = SumOfValues = Mean = StandardDeviation = Spread = Count = 0.0;
    Min = 1000.0e-12;
    Max = -1000.0e-12;
    CountAtLastCalc = -1.0;
}

void ev_DBValues::
Calc ()
{
    if (Count > CountAtLastCalc) {
	if (Count > 1.0) {
	    Mean = SumOfValues / Count;
	    double temp = ((Count * SumOfValuesSquared) - (SumOfValues * SumOfValues)) / (Count * (Count - 1));
	    if (temp < 0.0) temp *= -1.0;
	    StandardDeviation = sqrt (temp);
	}
	else
	    Mean = SumOfValues;
	CountAtLastCalc = Count;
    }
}

void ev_DBValues::
AddValue (double Val)
{
    Count++;
    SumOfValuesSquared += (Val * Val);
    SumOfValues += Val;
    if (Val < Min) Min = Val; 
    if (Val > Max) Max = Val; 
    Spread = Max - Min;
}

