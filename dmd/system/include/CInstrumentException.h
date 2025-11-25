#pragma once
//****************************************************************************
//
//   Revision Information:
//
//****************************************************************************
//
//   $Workfile: CInstrumentException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           10/02/03
//
//   Author:         Karen Shi
//
//   Description: CInstrumentException class contains the definition of all types of
//                exception that are used (thrown) in the instrument layer.   
//
//-----------------------------------------------------------------------------
// Revision:
// 
// 10/02/03 KS Created
//
//*******************************************************************************
#ifndef __CINSTRUMENTEXCEPTION_H__
#define __CINSTRUMENTEXCEPTION_H__

#include <string>

#include "CErrorException.h"
#include "CWarningException.h"
#include "CFatalException.h"


// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidVRngException
//
// DESCRIPTIONS
//
//        The exception is for invalid voltage range error.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidVRngException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesHardwareNoFoundException
//
// DESCRIPTIONS
//
//        The exception is for Hardware No Found in Test Head Config
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesHardwareNoFoundException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesHardwareIOException
//
// DESCRIPTIONS
//
//        The exception is for Hardware I/O
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesHardwareIOException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorFailSiteMismatchException
//
// DESCRIPTIONS
//
//        The exception will happen if acquireFailStatus() is not called   
//        before acquireFailData(), it may cause fail site mismatched. 
//          
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorFailSiteMismatchException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesUnkownInstrumentType
//
// DESCRIPTIONS
//
//        The exception for UnkownInstrumentType
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesUnkownInstrumentType, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidResInfoException
//
// DESCRIPTIONS
//
//        The exception is for unable find resoure information.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidResInfoException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorSeqBusyException
//
// DESCRIPTIONS
//
//        Sequencer is busy exception.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorSeqBusyException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInstrTypeNotSupportAPIException
//
// DESCRIPTIONS
//
//        The exception is for not supported API on specified instrument.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInstrTypeNotSupportAPIException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidIRngException
//
// DESCRIPTIONS
//
//        The exception is for invalid current range error.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidIRngException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrSetChanIOModeException
//
// DESCRIPTIONS
//
//        The exception is for caller tried to set Drive channel to IO mode.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrSetChanIOModeException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesIOutOfRngException
//
// DESCRIPTIONS
//
//        The exception is for defined current value is out of specified range.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesIOutOfRngException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesVOutOfRngException
//
// DESCRIPTIONS
//
//        The exception is for defined voltage value is out of specified range.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesVOutOfRngException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDidNotCallAcquireFailDataException
//
// DESCRIPTIONS
//
//        The exception is for didn't call acquireFailData() before calling
//        any other getter for Pin PMU fail data information.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDidNotCallAcquireFailDataException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesSeqOutOfRangeException
//
// DESCRIPTIONS
//
//        Sequencer out of range exception
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesSeqOutOfRangeException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidLoadResMapException
//
// DESCRIPTIONS
//
//        The exception is for the invliad resource map 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidLoadResMapException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidResTypeException
//
// DESCRIPTIONS
//
//        The exception is for the DIBU invalid resource type
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidResTypeException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesConflictingBitAssignment
//
// DESCRIPTIONS
//
//        The exception is raised when a hardware is resource is assigned
//        conflicting values in the same call. Example a cbit on the dibu
//        is assignd a 0 and a 1 in the same setCbit call.
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesConflictingBitAssignment, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidDPS16FilterException
//
// DESCRIPTIONS
//
//        The exception is for the DPS16Type::setMeasFilter()

// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorInvalidDPS16FilterException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDPS16HardwareFailureException
//
// DESCRIPTIONS
//
//
//
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPS16HardwareFailureException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorNumPinsOnADCMeasException
//
// DESCRIPTIONS
//
//        The exception is for ADC Measurement. Only allows single channel on ADC 
//        measurement.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorNumPinsOnADCMeasException, CSCErrorException)
 
// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidDPS16IRangeException
//
// DESCRIPTIONS
//
//        The exception is for the DPS16Type::setIRange()
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorInvalidDPS16IRangeException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidDPS16IRangeException
//
// DESCRIPTIONS
//
//        The exception is for the DPS16Type::setIRange()
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPS16UndefinedCmdHandleException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorNoPinConnectADCException
//
// DESCRIPTIONS
//
//        Indicates no any pin is connected to ADC resource
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorNoPinConnectADCException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorNotAQualifiedSiteException
//
// DESCRIPTIONS
//
//        Indicates it is not a qualified site
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorNotAQualifiedSiteException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorRTLibFunctionFailed
//
// DESCRIPTIONS
//
//        An RTlib function returned ERROR status
//
// EXAMPLE
//      void foo{
//        string rtFuncName;
//        string callingFuncName;
//        CSCErrorRTLibFunctionFailed e("");
//        e.setFormattedMessage(e.getFormat(), 
//                              rtFuncName.c_str(), 
//                              callingFuncName.c_str());
//        THROW_FORMAT(e);
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorRTLibFunctionFailed, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorSignalIDNotMapToASite
//
// DESCRIPTIONS
//
//        A SignalID cannot be found amount all the resources mapped for
//        a site
//
// EXAMPLE
//      void foo{
//        csc::SignalID sigID;
//        csc::Site siteNum;
//        CSCErrorSignalIDNotMapToASite e("");
//        e.setFormattedMessage(e.getFormat(), 
//                              sigID, 
//                              siteNum);
//        THROW_FORMAT(e);
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorSignalIDNotMapToASite, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//
//      CSCWarningDPSNoCalDataException
// 
// DESCRIPTIONS
//
//      if no DPS Cal data loaded in the ERPOM, the warning message will be
//      displayed. 
//
// EXAMPLES
//       
CSC_DEFINE_EXCEPTION(CSCWarningDPSNoCalDataException, CSCWarningException)

// -------------------------------------------------------------------------
// CLASS
//
//      CSCWarningDPSCalDataVersionErrorException
// 
// DESCRIPTIONS
//
//      if no DPS Cal data loaded in the ERPOM, the warning message will be
//      displayed. 
//
// EXAMPLES
//       
CSC_DEFINE_EXCEPTION(CSCWarningDPSCalDataVersionErrorException, CSCWarningException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidVIS16FilterException
//
// DESCRIPTIONS
//
//        The exception is for the VIS16Type::setMeasFilter()
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorInvalidVIS16FilterException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidVIS16FilterException
//
// DESCRIPTIONS
//
//        The exception is for the VIS16Cardimp::getMeasuredValue() and
//                                 VIS16Cardimp::getSampledValues()
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorVIS16DigitizerTimeoutException, CSCErrorException)
 
// -------------------------------------------------------------------------
// CLASS
//        CSCErrorVIS16UnknownWaveformException
//
// DESCRIPTIONS
//
//        The exception is for not supported API on specified instrument.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorVIS16UnknownWaveformException, CSCErrorException)
 
CSC_DEFINE_EXCEPTION(CSCErrorMultiWaveException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorVIS16MemoryConfigurationException
//
// DESCRIPTIONS
//
//        The exception is for not supported API on specified instrument.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorVIS16MemoryConfigurationException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCInvalidCaptureModeException
//
// DESCRIPTION
//
//        The exception is for DPIN96CardImp::getCaptureMode()
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCInvalidCaptureModeException, CSCErrorException)

// CLASS
//
//      CSCWarningServicesBrdOffsetNoMatch
// 
// DESCRIPTIONS
//
//     If Board Offset doesn't Match with Test Head Config Map
//
CSC_DEFINE_EXCEPTION(CSCWarningServicesBrdOffsetNoMatch, CSCWarningException)

// CLASS
//
//      CSCWarningLoadInvalidCalData
// 
// DESCRIPTIONS
//
//     If the invalid bit occurs, the class will be called
//
CSC_DEFINE_EXCEPTION(CSCWarningServicesLoadInvalidCalData, CSCWarningException)

// CLASS
//
//      CSCWarningUnCalVRange
// 
// DESCRIPTIONS
//
//     If the uncalibrated range was set, the class will be called
//
CSC_DEFINE_EXCEPTION(CSCWarningUnCalVRange, CSCWarningException)

// CLASS
//
//      CSCFatalServicesDPIN96BoardInitException
// 
// DESCRIPTIONS
//
//     If DPIN96 Board init has error occur, the class will be throw
//
CSC_DEFINE_EXCEPTION(CSCFatalServicesDPIN96BoardInitException, CSCFatalException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorServicesInvalidQualifySiteCnt
//
// DESCRIPTIONS
//
//       This exception is for CSCInstrumentManager::setQualifySite
//                                
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorServicesInvalidQualifySiteCnt, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidDPS16MeasModeException
//
// DESCRIPTIONS
//
//        The exception is for the DPS16Type::setMeasMode()
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorInvalidDPS16MeasModeException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorTMSChannelIsNotUsedException
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96CardImp::getStartSignal()
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorTMSChannelIsNotUsedException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorTMSRunOutMuxer
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96CardImp::setStartSignal()/setStopSignal
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorTMSRunOutMuxer, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDIBUIOException
//
// DESCRIPTIONS
//
//        The exception is from DIBU I/O
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDIBUIOException, CSCErrorException)

// CLASS
//
//      CSCWarningDIBUNotSlot9
// 
// DESCRIPTIONS
//      DIBU not present at slot 9
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCWarningDIBUNotSlot9, CSCWarningException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorTMSNotValidFCPeriod
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96CardImp::tmsSetMeasPeriod()
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorTMSNotValidFCPeriod, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDCMTransferExecution
//## Description
//##        This is instrument service exception. It is thrown when DCM's
//## execurtion error was occur.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDCMTransferExecution,"Error Occur DCM Transfer Execution");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDCMTransferExecution, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDCMScrambleTable
//## Description
//##        This is instrument service exception. It is thrown when DCM's
//## scramble table creation error occurs.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDCMScrambleTable,"Error Occur DCM Scramble Table");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDCMScrambleTable, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDCMSoftwareScrambleTable
//## Description
//##        This is instrument service exception. It is thrown when DCM's
//## software scramble table creation error occurs.
//##
//## Example
//##      main ()
//##      {
//##         try {
//##            // do something
//##           THROW(CSCErrorDCMSoftwareScrambleTable,"Error Occur DCM Software Scramble Table");
//##         }
//##         catch (CSCErrorException &e) {
//##           CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##           msg->output(csc::Error_T, e.getMessage());
//##         }
//##       }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDCMSoftwareScrambleTable, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorDPIN96UnsupportSignalBaseLoad
//## Description
//##        This is service layer exception. It will be thrown when user
//## tries to load signal base pattern file without proper firmware version.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDPIN96UnsupportSignalBaseLoad,"Current firmware unsupport Signal base load");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96UnsupportSignalBaseLoad, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorInvalidPatternPVSHeader
//## Description
//##        This is service layer exception. It will be thrown when invalid 
//## PVS header occurs during pattern file loading.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorInvalidPatternPVSHeader,"Invalid PVS Header");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidPatternPVSHeader, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorInvalidPatternSVSHeader
//## Description
//##        This is service layer exception. It will be thrown when invalid 
//## SVS header occurs during pattern file loading.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorInvalidPatternSVSHeader,"Invalid PVS Header");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidPatternSVSHeader, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorFormatLogicRAMExhausted
//##Description
//##        Format Logic RAM has only 64 locations, compilation will enter a
//##        new format logic RAM definition for each unique event combination
//##        So depending on the test program, it is very possible to exhaust this
//##        resource
//##        
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorFormatLogicRAMExhausted, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorDMAXferTimeOut
//## Description
//##        This is service layer exception. It will be thrown when the time out occur
//## during DMA data transfer
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDMAXferTimeOut,"DMA data transfer time out");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDMAXferTimeOut, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorUnsupportVMCOperation
//## Description
//##        This is service layer exception. It will be thrown when unsupport VMC 
//## opeartion being called
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(CSCErrorUnsupportVMCOperation"unsupport VMC operation");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnsupportVMCOperation, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceInconsistentInMC
//## Description
//##        This is service layer exception. It will be thrown when the MC's field
//## is inconsistent between 2 MC ( memory controller )
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(CSCErrorServiceInconsistentInMC, "MC Inconsisten");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceInconsistentInMC, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceLoadAPGCounterGroups
//## Description
//##        This is service layer exception. It will be thrown when loading APG
//## counter groups.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW( CSCErrorServiceLoadAPGCounterGroups, "APG counter groups");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceLoadAPGCounterGroups, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceLoadAPGMiscCounters
//## Description
//##        This is service layer exception. It will be thrown when loading APG
//## Misc counter.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServiceLoadAPGMiscCounters, "APG Misc Counter");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceLoadAPGMiscCounters, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceLoadAPGDataGenInMuxes
//## Description
//##        This is service layer exception. It will be thrown when loading APG
//## Data generator Muxes. 
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServiceLoadAPGDataGenInMuxes, "APG Data Generator Muxes");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceLoadAPGDataGenInMuxes, CSCErrorException)

//## *********************************************************************
//## class 
//##       CSCErrorServiceAPGDataSetRAM
//## Description
//##        This is service layer exception. It will be thrown when seting APG
//## Data RAM. 
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServiceAPGDataSetRAM, "APG sets Data RAM");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceAPGDataSetRAM, CSCErrorException)

//## *********************************************************************
//## class 
//##       CSCErrorServiceAPGScramTopoInMuxes
//## Description
//##        This is service layer exception. It will be thrown when loading
//## Topo muxes
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW( CSCErrorServiceAPGScramTopoInMuxes, "APG loads Topo Muxes");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceAPGScramTopoInMuxes, CSCErrorException)

//## *********************************************************************
//## class 
//##       CSCErrorServiceLoadAPGScrambleRam
//## Description
//##        This is service layer exception. It will be thrown when loading
//## Scramble Topo RAM.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW( loadAPGScramTopoInMuxes, "APG loads Topo Scramble RAM");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceLoadAPGScrambleRam, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceAPGTopoRAM
//## Description
//##        This is service layer exception. It will be thrown when loading
//## Scramble Topo RAM.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW( CSCErrorServiceAPGTopoRAM, "APG loads Topo RAM");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceAPGTopoRAM, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceDPIN96InvalidJTCNumber
//## Description
//##        This is service layer exception. It will be thrown when loading invliad
//## JTC( Jump Target Catche) number
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(CSCErrorServiceDPIN96InvalidJTCNumber, "Invalid JTC Number");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceDPIN96InvalidJTCNumber, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServiceDPIN96InvalidJTCSize
//## Description
//##        This is service layer exception. It will be thrown when JTC size is
//## excced that DPIN96 hardware limitation
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(CSCErrorServiceDPIN96InvalidJTCSize, "Invalid JTC Number");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServiceDPIN96InvalidJTCSize, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorRFException
//
// DESCRIPTIONS
//
//        The exception is for the RF instrument
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorRFException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorLDISInvalidVectorSize
//
// DESCRIPTIONS
//
//       This exception is for LDISExpDataHandler::setExpectData
//                                
//
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorLDISInvalidVectorSize, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorLDISAcquireFailStatusNotCalled
//
// DESCRIPTIONS
//
//       This exception is for LDISFailDataMgr::getFailStatus() and so on
//                                
//
// -------------------------------------------------------------------------
//
CSC_DEFINE_EXCEPTION(CSCErrorLDISAcquireFailStatusNotCalled, CSCErrorException)
	
//## *********************************************************************
//## class 
//##      CSCErrorXferTimeOut
//## Description
//##        This is service layer exception. It will be thrown when transfer time outs.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW( CSCErrorXferTimeOut, "Transfer time out");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorXferTimeOut, CSCErrorException)

// for APG-APIs
//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGCounterGroupCounter
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group counter.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGCounterGroupCounter, "get APG Counter Group Counter");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGCounterGroupCounter, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGCounterGroupCounter
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## counter group counter.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetCounterGroupCounter, "set APG Counter Group Counter");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGCounterGroupCounter, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGCounterGroupIdx
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group index.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGCounterGroupIdx, "get APG Counter Group Index");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGCounterGroupIdx, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGCounterGroupIdx
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## counter group index.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetCounterGroupIdx, "set APG Counter Group Compare");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGCounterGroupIdx, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGCounterGroupCmp
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group compare.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGCounterGroupCmp, "get APG Counter Group Compare");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGCounterGroupCmp, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGCounterGroupCmp
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## counter group compare.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetCounterGroupCmp, "set APG Counter Group Compare");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGCounterGroupCmp, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGCounterGroupMsk
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group enable.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGCounterGroupMsk, "get APG Counter Group enable");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGCounterGroupMsk, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGCounterGroupMsk
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## counter group enable.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetCounterGroupMsk, "set APG Counter Group enable");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGCounterGroupMsk, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGCounterGroupPre
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group preset.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGCounterGroupPre, "get APG Counter Group preset");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGCounterGroupPre, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGCounterGroupPre
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## counter group preset.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetCounterGroupPre, "set APG Counter Group Preset");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGCounterGroupPre, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGLoopCounter
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## counter group counter.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGLoopCounter, "get APG Loop Counter");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGLoopCounter, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGLoopCounter
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## loop counter.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetLoopCounter, "set APG Loop Counter");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGLoopCounter, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetAPGDgramOutWord
//## Description
//##        This is service layer exception. It will be thrown when get APG
//## data generator out word.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetAPGDgramOutWord, "get APG DG ram out word");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetAPGDgramOutWord, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicesetAPGDgramOutWord
//## Description
//##        This is service layer exception. It will be thrown when set APG
//## data generator out word.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicesetDgramOutWord, "set APG DG ram out word");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicesetAPGDgramOutWord, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicemodifyUramLoadValField
//## Description
//##        This is service layer exception. It will be thrown when modify uram 
//## load value.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicemodifyUramLoadValField, "modify uram load value");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicemodifyUramLoadValField, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorServicegetUramLoadValField
//## Description
//##        This is service layer exception. It will be thrown when get uram load value
//## 
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorServicegetUramLoadValField, "get uram load value");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorServicegetUramLoadValField, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorNotEnoughEventLines
//
// DESCRIPTIONS
//
//       This exception is for DPIN96CardImp::rountEvents() and so on
//                                
//
// -------------------------------------------------------------------------
//
CSC_DEFINE_EXCEPTION(CSCErrorNotEnoughEventLines, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorNotSupportedEventForDPIN96
//
// DESCRIPTIONS
//
//       This exception is for DPIN96CardImp::rountEvents() and so on
//                                
//
// -------------------------------------------------------------------------
//
CSC_DEFINE_EXCEPTION(CSCErrorNotSupportedEventForDPIN96, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorOnlyOneChannelCanBeRouted
//
// DESCRIPTIONS
//
//       This exception is for DPIN96CardImp::rountEvents() and so on
//                                
//
// -------------------------------------------------------------------------
//
CSC_DEFINE_EXCEPTION(CSCErrorOnlyOneChannelCanBeRouted, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidEventLineConnection
//##Description
//##        This exception is thrown when a event line connection can't be established.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                int srcSlot, srcEvent, destSlot, destEvent, module;
//##                CSCErrorInvalidEventLineConnection e("");
//##                e.setFormattedMessage(e.getFormat(), srcSlot, srcEvent, destSlot, destEvent, module);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidEventLineConnection& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidEventLineConnection, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidEventLogTblConnection
//##Description
//##        This exception is thrown when a event logic table can't be connected to an event line.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                int logTbl, destSlot, destEvent, module;
//##                CSCErrorInvalidEventLogTblConnection e("");
//##                e.setFormattedMessage(e.getFormat(), logTbl, destSlot, destEvent, module);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidEventLogTblConnection& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidEventLogTblConnection, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidEventLogTblSetup
//##Description
//##        This exception is thrown when a event logic table can't be setup.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                int logTbl, module;
//##                CSCErrorInvalidEventLogTblSetup e("");
//##                e.setFormattedMessage(e.getFormat(), logTbl, module);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidEventLogTblSetup& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidEventLogTblSetup, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorRFNoIpAddrException
//
// DESCRIPTIONS
//
//        The exception is happened if IP address is not defined in the dmd.env file
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorRFNoIpAddrException, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCWarningNoCPUFrequency, CSCWarningException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidSystemEventType
//##Description
//##        This exception is thrown when a non-system event type is used for soft triggering.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                CSCEventType trigType;
//##                CSCErrorInvalidSystemEventType e("");
//##                e.setFormattedMessage(e.getFormat(), CSCEventTypeUtils::getEventTypeName(trigType));
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidSystemEventType& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidSystemEventType, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidTriggerNumber
//##Description
//##        This exception is thrown when trigger number specified is invalid.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                int triggerNumber;
//##                CSCErrorInvalidTriggerNumber e("");
//##                e.setFormattedMessage(e.getFormat(), triggerNumber);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidTriggerNumber& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidTriggerNumber, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorEventLinesExhausted
//## Description
//##        This is RTOM exception. It is thrown when all event lines are used
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorEventLinesExhausted, "Event lines are exhausted");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorEventLinesExhausted, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorInvalidEventTypeInstrument
//##Description
//##        This exception is thrown when a event type and resource specified are not from the same instrument type.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string eventType, instrumentTypeName;
//##                CSCErrorInvalidEventTypeInstrument e("");
//##                e.setFormattedMessage(e.getFormat(), eventType, instrumentTypeName);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidEventTypeInstrument& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidEventTypeInstrument, CSCErrorException)

// HDVI Exceptions
//## *********************************************************************
//## class
//##      CSCErrorHDVI_PASSelect
//## Description
//##      This error is thrown when the user tries to interact with the
//##      PAS while the PAS is in the wrong mode
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_PASSelect, "HDVI_PAS_MEMORY");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_PASSelect, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_VISSelect
//## Description
//##      This error is thrown when the user tries to interact with the
//##      VIS while the VIS is in the wrong mode
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_VISSelect, "HDVI_VIS_MEMORY");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_VISSelect, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_NoActiveChannels
//## Description
//##        This error is thrown when no active channels are available
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_NoActiveChannels );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_NoActiveChannels, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_acquire_NoSamples
//## Description
//##        This error is thrown when no samples are available
//##        Error is used in the function acquire
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_acquire_NoSamples );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_acquire_NoSamples, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_acquire_InvalidSampleSize
//## Description
//##        This error is thrown when the number of samples is out of bounds
//##        Error is used in the function acquire
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_acquire_InvalidSampleSize , samples, max_samples);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_acquire_InvalidSampleSize, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidAverageSampleCount
//## Description
//##        This error is thrown when the number of average sample count is out of bounds
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidAverageSampleCount , samples, max_samples);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidAverageSampleCount, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_NoDataAvailableForSite
//## Description
//##        This error is thrown when no captured data is available for the selected site
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_NoDataAvailableForSite , site);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_NoDataAvailableForSite, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidSlewRateOption
//## Description
//##        This error is thrown when the given slew rate option is invalid
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidSlewRateOption , slewrate);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidSlewRateOption, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidCompensationOption
//## Description
//##        This error is thrown when the given compensation option is invalid
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidCompensationOption , compensation);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidCompensationOption, CSCErrorException)
        
//## *********************************************************************
//## class 
//##      CSCErrorHDVI_ResetFailed
//## Description
//##        This error is thrown a reset function failes to excecute correctly
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_ResetFailed , site);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_ResetFailed, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_Internal
//## Description
//##        This error is used for anything that should never occur and the user cant force.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_Internal , "Error Description");
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_Internal, CSCFatalException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidAccuracyMode
//## Description
//##        This error is thrown an invalid VIS Accuracy mode is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidAccuracyMode );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//##      }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidAccuracyMode, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_IllegalAccuracyModeIF
//## Description
//##        This error is thrown when the user tries to check the accuracy 
//##        mode when the VIS channel is in IF mode.
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_IllegalAccuracyModeIF );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//##      }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_IllegalAccuracyModeIF, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_AlarmEnable
//## Description
//##        This error is used for enable alarm
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_AlarmEnable );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_AlarmEnable, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_AlarmDisable
//## Description
//##        This error is used for disable alarm
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_AlarmDisable );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_AlarmDisable, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidAlarmLimitKelvin
//## Description
//##        This error is when the kelvin alarm limit is out of bounds
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidAlarmLimitKelvin, value, min, max );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidAlarmLimitKelvin, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidAlarmLimitTemperature
//## Description
//##        This error is when the temperature alarm limit is out of bounds
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidAlarmLimitTemperature, value, min, max );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidAlarmLimitTemperature, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidAlarmType
//## Description
//##        This error is when an invalid alarm type is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidAlarmType, alarmtype );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidAlarmType, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidWaveformSize
//## Description
//##        This error is when an waveform is loaded that is to big
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidWaveformSize, size, max_size );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidWaveformSize, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidWFSampleOutOfRng
//## Description
//##        This error is when an waveform is loaded that is to big
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidWFSampleOutOfRng, sample_nr, value, range );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidWFSampleOutOfRng, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_WaveformMemoryExausted
//## Description
//##        This error is when an waveform is loaded while there is no space left for this waveform
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_WaveformMemoryExausted, waveform_name );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_WaveformMemoryExausted, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidTriggerEvents
//## Description
//##        This error is thrown when an trigger is given using multiple events (grouped signals)
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidTriggerEvents );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidTriggerEvents, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorHDVI_IllegalSignalMode
//##Description
//##    Exception thrown when the user tries to access PAS or VIS Function with signal not in the matching mode:
//##      
//##        
//##Example:
//##        void func(){
//##            unsigned long address;
//##            CSCErrorHDVI_IllegalSignalMode e("");
//##            e.setFormattedMessage(e.getFormat(), 
//##                                  mode);
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                func()
//##            }
//##            catch (CSCErrorException e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_IllegalSignalMode, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorChannelOutOfRangeException
//## Description
//##         It is thrown when site number is invalid.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorChannelOutOfRangeException, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidStartAddress
//## Description
//##        This error is thrown the start address lies pas the memory size
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidStartAddress, address, max_address );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidStartAddress, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidStopAddress
//## Description
//##        This error is thrown the stop address lies pas the memory size
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidStopAddress, address, max_address );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidStopAddress, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_InvalidPASSelect
//## Description
//##        This error is thrown an invalid PAS Select is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidPASSelect );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidPASSelect, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_InvalidVISSelect
//## Description
//##        This error is thrown an invalid VIS Select is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidVISSelect );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidVISSelect, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidRUNMode
//## Description
//##        This error is thrown an invalid RUN Mode is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidRUNMode );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidRUNMode, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_InvalidClockFrequency
//## Description
//##        This error is thrown an invalid RUN Mode is specified
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_InvalidClockFrequency, value, min, max );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_InvalidClockFrequency, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_DiffConnect_InvalidNrChannels
//## Description
//##        This error is thrown when the user tries to connect an sifferential signal pair contaning a different amount of channels
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_DiffConnect_InvalidNrChannels );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_DiffConnect_InvalidNrChannels, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_DiffConnect_IllegalChannels
//## Description
//##        This error is thrown when the user tries to connect an illegal differential signal pair
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_DiffConnect_IllegalChannels, "String with the channels" );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_DiffConnect_IllegalChannels, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_GangChannelShare
//## Description
//##        This error is thrown when a ganged shared channel is accessed illegaly
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_GangChannelShare );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_GangChannelShare, CSCErrorException)

// CLASS
//
//      CSCFatalServicesNoDibuException
// 
// DESCRIPTIONS
//
//     If DIBU Board does not exist, the exception will be thrown
//
// EXAMPLES
//       
CSC_DEFINE_EXCEPTION(CSCFatalServicesNoDibuException, CSCFatalException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_IllegalVRngException
//## Description
//##        This error is thrown when the user tries set a VRange that is not supported in the selected force mode
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_IllegalVRngException, vrange, "VFVM" );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_IllegalVRngException, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_IllegalIRngException
//## Description
//##        This error is thrown when the user tries set a IRange that is not supported in the selected force mode
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_IllegalIRngException, irange, "IFIM" );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_IllegalIRngException, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_NoSuchWaveform
//## Description
//##        This error is thrown when the specified waveform cannot be found
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_NoSuchWaveform );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_NoSuchWaveform, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_WaveformExists
//## Description
//##        This error is thrown a waveform already exists in the memory
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_WaveformExists );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_WaveformExists, CSCErrorException)

//## *********************************************************************
//## class
//##      CSCErrorHDVI_GroupModeOff
//## Description
//##        This error is thrown when the user tries to switch the
//##        group mode (HDVI_VIS/HDVI_PAS) while the channel is turned on
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_GroupModeOff );
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_GroupModeOff, CSCErrorException)

//## *********************************************************************
//## class 
//##      CSCErrorHDVI_VLimitOutOfRng
//## Description
//##        This error is when changing the range in VLimit will cause FV to be out of scale
//##
//## Example
//##      main ()
//##      {
//##           try {
//##                // do something
//##                THROW(  CSCErrorHDVI_VLimitOutOfRng, range, FVval);
//##           }
//##           catch (CSCErrorException &e) {
//##                  CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                  msg->output(csc::Error_T, e.getMessage());
//##           }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorHDVI_VLimitOutOfRng, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDibuPowerFaultException
//
// DESCRIPTIONS
//
//        The exception is for the DIBU power fault 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDibuPowerFaultException, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDPIN96DCMDeserializerExceed
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96 DCM Deserializer 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96DCMDeserializerExceed, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDPIN96DCMXferCRC
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96 DCM Deserializer 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96DCMXferCRC, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDPIN96DCMXferSetup
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96 DCM Deserializer 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96DCMXferSetup, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorDPIN96DCMXferTimeOut
//
// DESCRIPTIONS
//
//        The exception is for the DPIN96 DCM Xfer Time Out 
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96DCMXferTimeOut, CSCErrorException)

#endif   // __CINSTRUMENTEXCEPTION_H__
