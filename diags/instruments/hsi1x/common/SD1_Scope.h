//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Cheng-Wei Lee
// Module: SD1_Scope.h
// Created: Febuary 16, 2018
// Description:
//             Class definition for SD1_Scope.
//
// History:
//            2018/02/16  -cwl- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(SD1_SCOPE_H)
#define SD1_SCOPE_H

//#include "TestExecApi.h"  //For STISTATUS

class Scope
{
   private:
	  int  m_fd;
	  int  m_port;
	  bool m_meter_found;

      signed int instrAddr;
      int  cntrType;
//      STISTATUS i_status;
      int  m_device;
      int  m_nSample;

   public:
      enum ScopeType 
      {
         Type_Tektronix_tps2000,
         Type_NoType
      };

      //Consturctor
      //Sets instrAddr to specified gpibAddr (default address is
      //used if none specified) and sets cntrType to Type_NoType
      //
      Scope();

      ~Scope();

      bool openPort();

      void closePort();

      int writePort(const char *strCmd);

      int readPort(char *strReponse, int rdnum);
};

#endif
