//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDIBUInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: July 26, 2005
//
// Author: Regine Tai
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCDIBUINTERFACE_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDIBUINTERFACE_H_HEADER_INCLUDED_BF3ECA24

#include <map>
#include <vector>
#include <string>
#include "CSCDIBUPerSignalInterface.h"

/**
   Description:
   \n The DUT Interface Board (DIB) Utility interface class defines the interfaces allowing the user to access DIBU APIs. 
   It is a pure abstract interface class which gets exposed and included in the end 
   user's test program to allow access to the DIBU APIs.
*/
class CSCDIBUInterface
{
 public:
     virtual ~CSCDIBUInterface() {}

   /**
      Retrieves the per signal DIBU object with the given signal name or signal group. 
      The returned pointer can be used to access the CSCDIBUPerSignalInterface API's.
      \par Synopsis cscTester->DIBU()->Signal(const std::string & name)
      \param name - specified signal name or group
      \return CSCDIBUPerSignalInterface* - returns the pointer for the Per Signal DIBU object. 
      \par Example
      \code
      CSCDIBUPerSignalInterface *DIBUSig;
      DIBUSig = cscTester->DIBU()->Signal("P5V");
      DIBUSig->turnOnCBits()

      //or it can be used in combination as follows:
      cscTester->VFM()->Signal("SignalA")->turnOnCBits();
      \endcode
   */ 
   virtual CSCDIBUPerSignalInterface* Signal(
      const std::string &name) = 0;

};



#endif /* INCLUDE_RTOM_CSCDIBUINTERFACE_H_HEADER_INCLUDED_BF3ECA24 */
