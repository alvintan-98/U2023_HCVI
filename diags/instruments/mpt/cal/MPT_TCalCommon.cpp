//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_TCalCommon.cpp
// Created: December 14, 2014
// Description:
//             Class implemnation for MPT instrument common timing cal functions.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "MPT_TCalCommon.h"

MPT_TCalFreqs::MPT_TCalFreqs()
{
    // ======================================
    // Initialize cal frequency data
    // ======================================
    //NOTE: For the following
    //FTW = (2^Bits * FOut) / RefClk
    //FTW = (2^48 * 12.5MHz) / RefClk

    //NOTE: User FTW LSB is bit 32 or 4294967296
    //NOTE: RefClk is a Freq / 4
    //533MHz  FTW = (281474976710656 * 12500000) / 133.333333MHz = 26388279066626
    //1066MHz FTW = (281474976710656 * 12500000) / 266.666666MHz = 13194139533312

                           //Freq               UI                  FTW
    _calFreqs[0].freqName = "533MHz";
    _calFreqs[0].freqVal  =  533333333.3333;   //1.875000000e-9    26388279066626

    _calFreqs[1].freqName = "640MHz";
    _calFreqs[1].freqVal  =  640000000.0000;   //1.562500000e-9    21990232555520

    _calFreqs[2].freqName = "800MHz";
    _calFreqs[2].freqVal  =  800000000.0000;   //1.250000000e-9    17592186044416

    _calFreqs[3].freqName = "1066MHz";
    _calFreqs[3].freqVal  =  1066666666.6666;  //0.937500000e-9    13194139533312

    //Populate UI values (periods)
    for (freqList::iterator flItr = _calFreqs.begin(); flItr != _calFreqs.end(); flItr++)
	(*flItr).second.perVal   = 1 / (*flItr).second.freqVal;
}
