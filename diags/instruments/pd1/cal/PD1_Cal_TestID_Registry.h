//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014-2015 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: PD1_Check_TestID_Registry.h
// Created: October 28, 2014
// Description:
//             TestIDs for PD cal.
//
// History:
//            10/28/2014  -Anthony T. - Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>
static DiagRegistry PD_cal_Registry[]
= {

//////////////////////////////////////////////////////////////////////////
// Description                                        	First          	Last
// --------------------------------------------        	-----          	------
   { "Load Calfile",                             	100000000,      110000000 },
   { "Save Calfile",                              	110000000,      120000000 },
   { "Continuity DAC Cal",                        	120000000,      130000000 },
   { "Leakage DAC Cal",                         	130000000,      135000000 },
   { "High Voltage DAC Cal",                       	135000000,      140000000 },
   { "ADC Cal",                                 	140000000,      150000000 },
   { "High Voltage ADC Cal",                            150000000,      160000000 },

   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};
