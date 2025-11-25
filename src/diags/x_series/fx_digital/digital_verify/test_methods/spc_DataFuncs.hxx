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
// Module: spc_DB_Funcx.hxx
// Created: May 27, 2008
// Description:
//         Functions to gather tester SPC data.
//
// History:
//           080527  -mpb- Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(SPC_DATAFUNCS_HXX)
#define SPC_DATAFUNCS_HXX


//################################################################################
// Global vars to be passed around
struct spc_Globs {

};
//################################################################################
// Database structure - Copied from original SPC TM

struct ev_DBValues {
    double SumOfValuesSquared;		//Used in the cals of Standard Deviation
    double SumOfValues;          	//Used in the cals of Standard Deviation and Mean
    double Mean;                 	//Average value
    double Min;                  	//Minimum Value
    double Max;                  	//Maximum value measured
    double StandardDeviation;
    double Spread;
    double Count;
    double CountAtLastCalc;

    void Init ();
    void Calc ();
    void Update (ev_DBValues &other);
    void AddValue (double Val);
};

void Update (ev_DBValues &other);

void Init ();

void Calc ();

void AddValue (double Val);

#endif
