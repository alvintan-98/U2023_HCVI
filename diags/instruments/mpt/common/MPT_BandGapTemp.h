//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2013 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Nat Greco
// Module: MPT_BandGapTemp.h
// Created: June 05, 2013
// Description:
//             Class definition for MPT Band-Gap Temperature Calibration.
//
// History:
//            2013/06/05  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class MPT_BandGapTemp : public LTXC::DCVAPI::DcvTaskBase
{
 public:
   int  TaskMode, OnOffTime, BG_TC_Adj_value1, BG_TC_Adj_value2;

   MPT_BandGapTemp() {};
   ~MPT_BandGapTemp() {};

   void InitParams(const utl_IPinML&); 
//   void GetParams();  
   void TaskSetup(const utl_IPinML&);
   LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
   void TaskCleanup(const utl_IPinML&);
   void UpdateCharParams(const utl_IPinML&);
};


