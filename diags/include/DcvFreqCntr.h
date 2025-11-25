//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: DcvFreqCntr.h
// Created: January 17, 2012
// Description:
//             Class definition for DcvFreqCntr.
//
// History:
//            2012/01/17  -mpb- Created.
//            2012/03/05  -mpb- SPR 141309 - Update for Unison.
//            2014/03/20  B.White  Renamed and adapted for use in libdiags.so
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once


class DcvFreqCntr
{
   private:
      signed int instrAddr;
      int  cntrType;
//      STISTATUS i_status;
      int  m_device;
      int  m_nSample;

      typedef int (*pibdev_type)(int, int, int, int, int, int);
      typedef int (*pibonl_type)(int, int);
      typedef int (*pibwrt_type)(int, void*, signed int);
      typedef int (*pibrd_type)(int, void*, signed int);

      pibdev_type  pibdev;
      pibonl_type  pibonl;
      pibwrt_type  pibwrt;
      pibrd_type   pibrd;

   public:
      enum freqCntrType
      {
         Type_HP_53132A,
         Type_Agilent_53220A,
         Type_NoType
      };

      //Consturctor
      //Sets instrAddr to specified gpibAddr (default address is
      //used if none specified) and sets cntrType to Type_NoType
      //
      DcvFreqCntr(signed int gpibAddr = -1);

      ~DcvFreqCntr();

      int openPort(int boardindex, int pad, int sad, int tmo);

      void closePort();

      int writePort(const char *strCmd);

      int readPort(char *strReponse,
                   int rdnum,
                   bool forceHwRead = false,
                   const char *sim="");

      //Init()
      //Probes for instrument at instrAddr and, if found, sets
      //cntrType to appropriate type.
      //
      bool Init();

      //Per_Meas()
      //Sets up counter and measures the period of the oscillator
      //
      double Per_Meas();
};

