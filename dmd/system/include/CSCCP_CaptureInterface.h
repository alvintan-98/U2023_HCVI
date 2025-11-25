#if 0

#ifndef __CAPTUREINTERFACE_H__
#define __CAPTUREINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 1.1 $
//   $Date: 6/23/04 9:30a $
//   $Author: gschaps $
//
//****************************************************************************
//
//   $Workfile: CaptureInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:       1.0
//
//   Description:   CSCCaptureInterface class defines an abstract interface that
//                  represents the Capture user API.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   3/3/04	1.0	    gls     Created
//   6/23/04	1.1	    gls     Added get capture mode
//
//=============================================================================

#include <string>
#include <vector>
#include <stdexcept>
#include <iostream>
#include "CException.h"
#include "CscDmdApi.h"

/**
 * \brief Class CSCCaptureInterface
 *
 * CSCCaptureInterface is the abstract class that the User uses to access
 * the Capture API.
 * This class documents the contract between the user and the system for
 * the Capture API
 */

class CSCCaptureInterface{
public:

   /**
    * \brief Set the capture mode for data aquisition.
    *
    * \test cscTester->Capture()->setCaptureMode(CaptureAll);
    */
   virtual void setCaptureMode(const CSC::DMD::CSCCaptureMode mode) throw(std::exception) = 0;

   
   /**
    * \brief Get the capture mode for data aquisition 
    *
    * \test cscTester->Capture()->getCaptureMode(mode);
    */
   virtual void getCaptureMode(CSC::DMD::CSCCaptureMode &mode) throw(std::exception) = 0;

   /**
    * \brief Add a signal to the capture object.
    *  Data collected from the signals in the capture object
    *  is used to create a VCD file. 
    *
    * \test cscTester->Capture()->addSignal(signalName);
    */
   virtual void addSignal(const std::string& signalName) throw(std::exception) = 0;

   /**
    * \brief Release a signal from the capture object.
    *  Data collected from the signals in the capture object is used to
    * create a VCD file. 
    *
    * \test cscTester->Capture()->releaseSignal(signalName);
    */
   virtual void releaseSignal(const std::string& signalName) throw(std::exception) = 0;

   /**
    * \brief Release all signals from the capture object. 
    *
    * \test cscTester->Capture()->clearSignals();
    */
   virtual void clearSignals() throw(std::exception) = 0;

   /**
    * \brief Use data collected from the objects signals to create a VCD file.  
    * 
    \test cscTester->Capture()->writeFile(fileName, patternName, 0, 63);
    */
   virtual void writeFile(const std::string& filename, const std::string& patternName,
        unsigned long startCycle, unsigned long depth) throw(std::exception) = 0;

};

#endif

#endif
