#ifndef INCLUDE_RTOM_CSCDSMPatternInterface_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDSMPatternInterface_H_HEADER_INCLUDED_BF3ECA24

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  
//  $Author:    hhovsepy $
//
//**************************************************************
//
//  $Workfile:   CSCDSMPatternInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2007
//
//  Version:    1.0
//
//  Date:       19/12/07
//
//  Author:     Hayk Hovsepyan
//
//  Description:    The CSCDSMPatternInterface class defines an abstract interface
//                  to give access to DSM pattern features. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------
#include "CscDmdApi.h"

/**
 The DSM pattern interface class defines the interfaces allowing users to get
 pattern information as well as apply it to the hardware.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to DSM pattern-related API's.
*/
class CSCDSMPatternInterface
{
 public:
     virtual ~CSCDSMPatternInterface() {}

   /**
      Returns attributes of the DSM pattern.
      \par Synopsis cscTester->DSM()->Pattern("patternName")->getAttributes( unsigned int& wordSize, unsigned int& size, CSCBitOrder& bitOrder )
      \return void
      \param wordSize - 
      \param size - 
      \param bitOrder
      \arg DSM_BITORDER_LSB - little endian
      \arg DSM_BITORDER_MSB - big endian
      \par Example
      \code
      unsigned int wordSize;
      unsigned int size;
      CSCBitOrder bitOrder;
      cscTester->DSM()->Pattern("patternName")->getAttributes( wordSize, size, bitOrder );
      std::cout << "The DSM pattern wordSize=" << wordSize << " size=" << size << " bitOrder=" << (DSM_BITORDER_LSB==bitOrder? "\"Little Endian\"": "\"Big Endian\"") << std::endl;
      \endcode
   */ 
   virtual void getAttributes( unsigned int& wordSize, unsigned int& size, CSC::DMD::CSCDSMBitOrder& bitOrder ) = 0;
};



#endif /* INCLUDE_RTOM_CSCDSMPatternInterface_H_HEADER_INCLUDED_BF3ECA24 */
