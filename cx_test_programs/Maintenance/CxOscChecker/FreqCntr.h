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
// Module: FreqCntr.h
// Created: January 17, 2012
// Description:
//             Class definition for FreqCntr.
//
// History:
//            2012/01/17  -mpb- Created.
//            2012/03/05  -mpb- SPR 141309 - Update for Unison.
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(FREQCNTR_H)
#define FREQCNTR_H

//#include "TestExecApi.h"  //For STISTATUS

class FreqCntr
{
   private:
      signed int instrAddr;
      int  cntrType;
//      STISTATUS i_status;
      int  m_device;
      int  m_nSample;
	  int  m_port;
	  int  m_fd;
	  bool m_usb_on;
	  bool m_meter_found;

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
      FreqCntr(signed int gpibAddr = -1);

      ~FreqCntr();

      bool openPort(int boardindex, int pad, int sad, int tmo);

      void closePort();

      int writePort(const char *strCmd);

      int readPort(char *strReponse, int rdnum);


      //Init()
      //Probes for instrument at instrAddr and, if found, sets
      //cntrType to appropriate type.
      //
      bool Init();

      //Busy_Check();
      //Currently just a wait statement.  The original code had
      //reads of the instrument but this was commented out.
      //
      void Busy_Check();

      //Freq_Meas()
      //Sets up counter and measures the frequency of the oscillator
      //
      bool Freq_Meas();

      //Max_Voltage_Meas()
      //Sets up counter and measures maximum voltage level of the oscillator
      //
      bool Max_Voltage_Meas();

      //Min_Voltage_Meas()
      //Sets up counter and measures momimum voltage level of the oscillator
      //
      bool Min_Voltage_Meas();
};

#endif
