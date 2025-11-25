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
// Module: MPT_TCalCommon.h
// Created: December 14, 2014
// Description:
//             Class defintion for MPT instrument common timing cal functions.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

//#include <string.h>

//#include "MPT_TCalBase.h"
//#include "phx_mp1/MP1Globals.h"
#include "dev/DcvTaskBase.h"

//namespace LTXC
//{
    struct freqInfo
    {
	std::string freqName;
	double freqVal;
	double perVal;
    };

    typedef std::map<int, freqInfo> freqList;
//};

class MPT_TCalFreqs
{
  public:
    freqList _calFreqs;

   MPT_TCalFreqs();
   virtual ~MPT_TCalFreqs() {};

   freqList &calFreqs() { return(_calFreqs); }
};
