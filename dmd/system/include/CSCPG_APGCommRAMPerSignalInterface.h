#ifndef __APGCOMMRAMPERSIGNALINTERFACE_H__
#define __APGCOMMRAMPERSIGNALINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCPG_APGCommRAMPerSignalInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          May, 23, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCAPGCommRAMPersignalInterface class defines an abstract 
//                  interface to the user for accessing the PG Communication RAM
//                  through a specified user-defined signal 
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   05/23/06 1.0          hcai    Created
//
//=============================================================================
#include <string>
#include <vector>
#include <iostream>

/**
 Description:
 \n CSCAPGCommRAMPerSignalInterface is the abstract class through which the user 
 can access the Algorithmic Pattern Generator (APG) Communication RAM API's.
 This class documents the contract between the user and the system for
 APG Communication RAM access.
*/
class CSCAPGCommRAMPerSignalInterface{
public:
    virtual ~CSCAPGCommRAMPerSignalInterface() {}

    /**
       Clears the contents of the signals APG Communication RAM.
       \par Synopsis cscTester->APGCommRAM()->Signal()->clear()
       \return void
       \par Example
       \code
       cscTester->APGCommRAM() ->Signal("APGSig049")->clear();
       \endcode
    */
  virtual void clear() = 0;

    /**
       Clears a specific entry in a signals APG Communication RAM.
       \par Synopsis cscTester->APGCommRAM()->Signal()->clear(const unsigned long address)
       \param[in] address - the RAM address to clear
       \return void
       \par Example 
       \code
       //clear out the Comm RAM content at decimal address 234
       cscTester->APGCommRAM() ->Signal("APGSig049")->clear(234); 
       \endcode
  */
  virtual void clear(const unsigned long address) = 0;

    /**
       Retrieves the contents of the APG Communication RAM at a specified address
       \par synopsis cscTester->APGCommRAM()->Signal()->get(const unsigned long address)
       \param[in] address - RAM address to read
       \arg MIN - 0
       \arg MAX - 1023
       \par Example 
       \code
       CSCAPGCommRAMPerSignalInterface* pCommRAMPerSignal; 
       unsigned long long content;
       content = cscTester->APGCommRAM()->Signal("APGSig049")->get(456);
       \endcode
    */
  virtual unsigned long long get(const unsigned long address) = 0;


};

#endif
