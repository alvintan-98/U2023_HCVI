#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_LoopBack.h
// Created: April 13, 2017
// Description:
//             Definition for SD1 common loopback functions.
//
//////////////////////////////////////////////////////////////////////////////////////

// The unit of freqVal is MHz
void runSd1LoopBack(const utl_IPinML& testPins, int freq_index, double freqVal, std::string freqName, bool externLoopBack, bool dlogFlags);

