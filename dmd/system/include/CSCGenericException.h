#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 1 $
//   $Date: 08/15/03 3:25p $
//   $Author: Rtai $
//
//****************************************************************************
//
//   $Workfile: CSCGenericException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           08/15/03
//
//   Author:         Regine Tai
//
//   Description: This is the file includes all the generic exceptions that
//   may happen across differnet layers. There is no .cpp file. 
//   All function is inlined. Only defines the constructors and getClassName().
//
//-----------------------------------------------------------------------------

#ifndef INCLUDE_COMMON_CSCGENERICEXCEPTION_H_HEADER_INCLUDED
#define INCLUDE_COMMON_CSCGENERICEXCEPTION_H_HEADER_INCLUDED
#include "CErrorException.h"
#include "CWarningException.h"

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorOutOfRangeException
//
// DESCRIPTIONS
//
//        The exception is for out of range error.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorOutOfRangeException, CSCErrorException)

// CLASS
//        CSCErrorValueOutOfRangeException
//
// DESCRIPTIONS
//
//        The exception is for out of range error.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorValueOutOfRangeException, CSCErrorException)

// CLASS
//        CSCErrorInvalidResolutionException
//
// DESCRIPTIONS
//
//        The exception is for invalid resolution  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorInvalidResolutionException, CSCErrorException)

// CLASS
//        CSCErrorInvalidRangeException
//
// DESCRIPTIONS
//
//        The exception is for invalid range used by setIClamp and setVForce 
// 
// -------------------------------------------------------------------------
//##ModelId=40214A1B0129
CSC_DEFINE_EXCEPTION(CSCErrorInvalidRangeException, CSCErrorException)


// CLASS
//        CSCErrorOutOfRangeInStrException
//
// DESCRIPTIONS
//
//        The exception is for out of range, the display format is using string
//        instead of digit.  
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorOutOfRangeInStrException, CSCErrorException)


// CLASS
//        CSCWarningOutOfRangeException
//
// DESCRIPTIONS
//
//        The exception is for out of range warning. No throw and 
//        try catch, just need to display the warning message.  
// 
// -------------------------------------------------------------------------
//##ModelId=3F45709B0109
CSC_DEFINE_EXCEPTION(CSCWarningOutOfRangeException, CSCWarningException)

// CLASS
//
//      CSCErrorHardwareFailureException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if hardware failure
//      For example, the exception will be thrown if updating
//      qualified sites to the hardware registers gets fail  
//       
// -------------------------------------------------------------------------
//##ModelId=3F45709B002D
CSC_DEFINE_EXCEPTION(CSCErrorHardwareFailureException, CSCErrorException)

// CLASS
//
//      CSCErrorJobNotLoadException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if no job file is loaded
//      For example, the site status is initialized at the job load
//      if job is not load, all the site API can not be accessed
//       
// -------------------------------------------------------------------------
//##ModelId=3F45709B0055
CSC_DEFINE_EXCEPTION(CSCErrorJobNotLoadException, CSCErrorException)

// CLASS
//
//      CSCErrorOutOfMemoryException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if out of memory
//      This exception is used for error not fatal
//      For example, when perform the fail data capture
//      and create the VFM, if it got out of memory,
//      The VFM creation needs to be stopped, and clean up
//      its local memory, then jump to EOT 
// -------------------------------------------------------------------------
//##ModelId=3F45709B0073
CSC_DEFINE_EXCEPTION(CSCErrorOutOfMemoryException, CSCErrorException)


// CLASS
//
//      CSCErrorDPIN96CalTypeException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if 
//      some dpins in the job have new timing cal and some are old timing cal.  
//
// -------------------------------------------------------------------------
//
CSC_DEFINE_EXCEPTION(CSCErrorDPIN96CalTypeException, CSCErrorException)


//## *********************************************************************
//## class 
//##         CSCErrorFileNotAccessible
//## Description
//##         This is the generic exception. It is thrown when a file is not accessible.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string fileName;
//## 
//##                  CSCErrorFileNotAccessible e();
//##                  e.setFormattedMessage(e.getFormat(), fileName, "Write");
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F56862701A9
CSC_DEFINE_EXCEPTION(CSCErrorFileNotAccessible, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDirectoryNotAccessible
//## Description
//##         This is the generic exception. It is thrown when a file is not accessible.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string fileName;
//## 
//##                  CSCErrorDirectoryNotAccessible e();
//##                  e.setFormattedMessage(e.getFormat(), fileName, "Write");
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F56862701A9
CSC_DEFINE_EXCEPTION(CSCErrorDirectoryNotAccessible, CSCErrorException)
//##Documentation
//## class 
//##         CSCErrorInvalidParam
//## Description
//##         This is the generic exception. It is thrown when function parameter is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string description;
//## 
//##                  CSCErrorInvalidParam e();
//##                  e.setFormattedMessage(e.getFormat(), description);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F5686270217
CSC_DEFINE_EXCEPTION(CSCErrorInvalidParam, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorParseException
//## Description
//##         This is the generic exception. It is thrown when parsing fails.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 line, column;            
//##                  std::string fileName, description;
//## 
//##                  CSCErrorParseException e();
//##                  e.setFormattedMessage(e.getFormat(), fileName.c_str(), line, column, description.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F5686270268
CSC_DEFINE_EXCEPTION(CSCErrorParseException, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidFileFormat
//## Description
//##         This is the generic exception. It is thrown when file format is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string fileName, description;
//## 
//##                  CSCErrorInvalidFileFormat e();
//##                  e.setFormattedMessage(e.getFormat(), fileName, description);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F5E459C01D4
CSC_DEFINE_EXCEPTION(CSCErrorInvalidFileFormat, CSCErrorException)

// -------------------------------------------------------------------------
// CLASS
//        CSCWarningInvalidFile
//
// DESCRIPTIONS
//
//        The class warns the Invalid File. 
//        
// 
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCWarningInvalidFile, CSCWarningException)

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateSignal
//## Description
//##         This is generic exception. It is thrown when specified signal is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sigName;
//## 
//##                  CSCErrorDuplicateSignal e("");
//##                  e.setFormattedMessage(e.getFormat(), sigName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D5032F
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateSignal, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownSignal
//## Description
//##         This is RTOM exception. It is thrown when specified signal doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sigName;
//## 
//##                  CSCErrorUnknownSignal e("");
//##                  e.setFormattedMessage(e.getFormat(), sigName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D8009F
CSC_DEFINE_EXCEPTION(CSCErrorUnknownSignal, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDuplicateScanChain
//## Description
//##         This is RTOM exception. It is thrown when specified scan chain is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string chainName;
//## 
//##                  CSCErrorDuplicateScanChain e("");
//##                  e.setFormattedMessage(e.getFormat(), chainName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D50307
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateScanChain, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownScanChain
//## Description
//##         This is RTOM exception. It is thrown when specified scan chain name doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string scanChainName;
//## 
//##                  CSCErrorUnknownScanChain e("");
//##                  e.setFormattedMessage(e.getFormat(), scanChainName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D80045
CSC_DEFINE_EXCEPTION(CSCErrorUnknownScanChain, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDuplicatePatternBlock
//## Description
//##         This is RTOM exception. It is thrown when specified pattern block is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string blockName;
//## 
//##                  CSCErrorDuplicatePatternBlock e("");
//##                  e.setFormattedMessage(e.getFormat(), blockName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D5025D
CSC_DEFINE_EXCEPTION(CSCErrorDuplicatePatternBlock, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownPatternBlockName
//## Description
//##         This is RTOM exception. It is thrown when specified pattern block name 
//##         is not found in any of the patterns.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string blockName;
//## 
//##                  CSCErrorUnknownPatternBlockName e("");
//##                  e.setFormattedMessage(e.getFormat(), blockName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D7031E
CSC_DEFINE_EXCEPTION(CSCErrorUnknownPatternBlockName, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidRTOPersistency
//## Description
//##         This is RTOM exception. It is thrown when RTO persistency is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string rtoPath;
//## 
//##                  CSCErrorInvalidRTOPersistency e("");
//##                  e.setFormattedMessage(e.getFormat(), rtoPath.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FD6604C014B
CSC_DEFINE_EXCEPTION(CSCErrorInvalidRTOPersistency, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownInstrumentType
//## Description
//##         This is RTOM exception. It is thrown when specified instrument type ID doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::teInstrumentType instrumentType;
//## 
//##                  CSCErrorUnknownInstrumentType e("");
//##                  e.setFormattedMessage(e.getFormat(), instrumentType);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D7029C
CSC_DEFINE_EXCEPTION(CSCErrorUnknownInstrumentType, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidCmdLineArgNum
//## Description
//##         This is the STIL compiler exception. It is thrown when command line is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorInvalidCmdLineArgNum, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFF380B01AB
CSC_DEFINE_EXCEPTION(CSCErrorInvalidCmdLineArgNum, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownCmdLineKey
//## Description
//##         This is RTOM exception. It is thrown when command line key
//##         is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  char cKey;
//## 
//##                  CSCErrorUnknownCmdLineKey e("");
//##                  e.setFormattedMessage(e.getFormat(), cKey);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFF380B031E
CSC_DEFINE_EXCEPTION(CSCErrorUnknownCmdLineKey, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidCmdLineArg
//## Description
//##         This is RTOM exception. It is thrown when command line argument is invalid
//##         is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sValue, sKey;
//## 
//##                  CSCErrorInvalidCmdLineArg e("");
//##                  e.setFormattedMessage(e.getFormat(), sValue.c_str(), sKey.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFF380B0179
CSC_DEFINE_EXCEPTION(CSCErrorInvalidCmdLineArg, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidCmdLine
//## Description
//##         This is the STIL compiler exception. It is thrown when command line is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorInvalidCmdLine, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFF380B0147
CSC_DEFINE_EXCEPTION(CSCErrorInvalidCmdLine, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownVersion
//## Description
//##         This is RTOM exception. It is thrown when specified version is nopt defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 version;
//##                  string sInstrType;
//## 
//##                  CSCErrorUnknownVersion e("");
//##                  e.setFormattedMessage(e.getFormat(), sInstrType.c_str(), version);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFC805601E9
CSC_DEFINE_EXCEPTION(CSCErrorUnknownVersion, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorNotSupportedInstrument
//## Description
//##         This is RTOM exception. It is thrown when specified instrument type is not supported.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sInstrType;
//## 
//##                  CSCErrorNotSupportedInstrument e("");
//##                  e.setFormattedMessage(e.getFormat(), sInstrType.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FFF380B026A
CSC_DEFINE_EXCEPTION(CSCErrorNotSupportedInstrument, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorInvalidPointerException, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownInstrumentTypeName
//## Description
//##         This is RTOM exception. It is thrown when specified instrument type ID doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string instrumentType;
//## 
//##                  CSCErrorUnknownInstrumentTypeName e("");
//##                  e.setFormattedMessage(e.getFormat(), instrumentType.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D7026A
CSC_DEFINE_EXCEPTION(CSCErrorUnknownInstrumentTypeName, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidInstallation
//## Description
//##         This is a generic exception thrown when the installation
//##         of the Diamond software is not complete.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorInvalidInstallation, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=403BBB4C018B
CSC_DEFINE_EXCEPTION(CSCErrorInvalidInstallation, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorNoPatternInJob
//## Description
//##         This is a generic exception thrown when the installation
//##         of the Diamond software is not complete.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorNoPatternInJob, "Job file should have at least one pattern");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=40C4F1920193
CSC_DEFINE_EXCEPTION(CSCErrorNoPatternInJob, CSCErrorException)
//##Documentation
//## class 
//##         CSCErrorXMLException
//## Description
//##         This is XML related exception. It will show the error message 
//##         came from XML parser/init..
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorXMLException, "XML init exception");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=40B689990020
CSC_DEFINE_EXCEPTION(CSCErrorXMLException, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCWarningInvalidMasterBoard
//## Description
//##         This class warning the invalid Master Board set up
//##         
//##
//## Example
//## 
//## ********************************************************************

//##ModelId=414B75ED0086
CSC_DEFINE_EXCEPTION(CSCWarningNoMasterBoard, CSCErrorException)


//## *********************************************************************
//## class 
//##         CSCErrorDuplicateDCLevelsSignalException
//## Description
//##         This is for duplicate signal defined in same DC levels block. In one block can not have same signal defined twice. even if the signal is in two groups.
//## The exception will be thrown. This should be detected at compiler and linker time.
//##       
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorDuplicateDCLevelsSignalException, "DuplicateDCLevelsSignal init exception");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=417941670278
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateDCLevelsSignalException, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorDuplicateDCLevel, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorConflicDCLevels
//## Description
//##         This is for conflic signal defined in same DC levels block. This should be detected at linker time.
//##       
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorConflicDCLevels, "DuplicateDCLevelsSignal init exception");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=41794167016B
CSC_DEFINE_EXCEPTION(CSCErrorConflicDCLevels, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCUserAbortException, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidVectorLength
//## Description
//##         This is the STIL compiler exception. It is thrown when procedure 
//##         or macro parameter is incomplete.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//## 
//##                  THROW(CSCErrorInvalidVectorLength, "Invalid vector data length");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F5686270254
CSC_DEFINE_EXCEPTION(CSCErrorInvalidVectorLength, CSCErrorException)

// CLASS
//
//      CSCWarningNoActiveSitesException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if no active sites are available
//       
// -------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCWarningNoActiveSitesException, CSCWarningException)

CSC_DEFINE_EXCEPTION(CSCErrorSiteOutOfRangeException, CSCErrorException)

// --------------------------------------------------------------------------
// class
//      CSCErrorExecInvalidSiteNumException 
// Description
//         This is the Test executive invalid control mode exception.
// --------------------------------------------------------------------------
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidSiteNumException, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorDuplicateResourceID, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorUnknownResourceID, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorResourceLockException, CSCErrorException)

//## Description
//##   This is the STIL compiler exception. It is thrown when APG resource name is invalid.
CSC_DEFINE_EXCEPTION(CSCErrorInvalidApgResource, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidEmptyStringParam
//## Description
//##         This is for empty string passing parameter for user API         
//##       
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string command;
//## 
//##                  THROW(CSCErrorInvalidEmptyStringParam, "");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOuputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidEmptyStringParam, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorInvalidLocation, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDuplicateSourceFile
//## Description
//##         This is for job parser caused by duplicate source file in prog block         
//##       
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateSourceFileException, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidMacroDefException
//## Description
//##         This is for job parser caused by invalid macro synatx         
//##       
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidMacroDefException, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorCmdInvalidParamException, CSCErrorException)

//
// This is invalid patternExec for current DCLevels or timing block.
// Timing/DCLevels binds the patternExec in patternExec statement.
//
CSC_DEFINE_EXCEPTION(CSCErrorInvalidPatternExec, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidRepeatCount
//## Description
//##         This is generic exception. It is thrown when repeat count
//##         is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int value, minLimit, maxLimit;
//## 
//##                  CSCErrorInvalidRepeatCount e("");
//##                  e.setFormattedMessage(e.getFormat(), value, minLimit, maxLimit);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//CSC_DEFINE_EXCEPTION(CSCErrorInvalidRepeatCount, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorInvalidMatchLoopCount, CSCErrorException)

//CSC_DEFINE_EXCEPTION(CSCErrorInvalidLoopCount, CSCErrorException)

//## *********************************************************************
// CLASS
//
//      CSCErrorFailDataNotMatchException
// 
// DESCRIPTIONS
//
//      if no fail pin found for the specified site, the error message will be
//      displayed.
//      The exception will be used when VFM()->getCycleCount, getVmemAddr, 
//      or getFailSignals is called
//
// EXAMPLES
//       

CSC_DEFINE_EXCEPTION(CSCErrorFailDataNotMatchException, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidLoopLevel
//## Description
//##         This is generic exception. It is thrown when loop nesting is not supported.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int value, maxLevel;
//## 
//##                  CSCErrorInvalidLoopLevel e("");
//##                  e.setFormattedMessage(e.getFormat(), value, maxLevel);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidLoopLevel, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorLowBoundValueExceed
//## Description
//##         This is generic exception. It is thrown when loop cycle coun exeeds lower bound.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int value, maxLevel;
//## 
//##                  CSCErrorLowBoundValueExceed e("");
//##                  e.setFormattedMessage(e.getFormat(), value, maxLevel);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorLowBoundValueExceed, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUpperBoundValueExceed
//## Description
//##         This is generic exception. It is thrown when loop cycle coun exeeds lower bound.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int value, maxLevel;
//## 
//##                  CSCErrorUpperBoundValueExceed e("");
//##                  e.setFormattedMessage(e.getFormat(), value, maxLevel);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//CSC_DEFINE_EXCEPTION(CSCErrorUpperBoundValueExceed, CSCErrorException)

CSC_DEFINE_EXCEPTION(CSCErrorDmdPriorityException, CSCErrorException)

// This exception is thrown when error on set priority for dmd_exe process 
CSC_DEFINE_EXCEPTION(CSCWarningSetPriorityException, CSCWarningException)

//## *********************************************************************
//## class 
//##         CSCErrorChannelSharingViolation
//## Description
//##         This is generic exception. It is thrown when channel sharing rules are violated.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sSignal, sSharingType, sInstrumentType;
//## 
//##                  CSCErrorChannelSharingViolation e("");
//##                  e.setFormattedMessage(e.getFormat(), sSignal.c_str(), sSharingType.c_str(), sInstrumentType.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorChannelSharingViolation, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownMnemonic
//## Description
//##         This is generic exception. It is thrown when channel mnemonic is not found.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sMnemonic;
//## 
//##                  CSCErrorUnknownMnemonic e("");
//##                  e.setFormattedMessage(e.getFormat(), sMnemonic.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnknownMnemonic, CSCErrorException)

// *********************************************************************
// class 
//         CSCErrorMajorVersion
// Description
//         This is a Services exception. It is thrown when the instrument major
// version does not match the software version.
// 
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  std::string module;
//                  unsigned long swVer;
//                  unsigned long hwVer;
// 
//                  CSCErrorMajorVersion e("");
//                  e.setFormattedMessage(e.getFormat(), module, swVer, hwVer);
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
// 
// ********************************************************************
//##ModelId=4355575003CA
CSC_DEFINE_EXCEPTION(CSCErrorMajorVersion, CSCErrorException)

// class 
//         CSCWarningMinorVersion
// Description
//         This is a Services exception. It is thrown when the instrument minor
// version does not match the software version.
// 
// Example
//       main ()
//       {
//            // do something
//            std::string module;
//            unsigned long swVer;
//            unsigned long hwVer;
// 
//            CSCWarningMinorVersion e("");
//            e.setFormattedMessage(e.getFormat(), module, swVer, hwVer);
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
// }
// 
// ********************************************************************
//##ModelId=435558FA02CC
CSC_DEFINE_EXCEPTION(CSCWarningMinorVersion, CSCWarningException)

//## *********************************************************************
//## class 
//##         CSCErrorInvalidPatVersion
//## Description
//##         This is for invalid pattern format parameter.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int fileVer;
//## 
//##                  CSCErrorInvalidPatVersion e("");
//##                  e.setFormattedMessage(e.getFormat(), fileVer);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidPatVersion, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorLoopNesting
//## Description
//##        This is compilet exception. It is thrown when max loop nesting is exceeded.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorLoopNesting, "Max loop nesting level supported is 4");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorLoopNesting, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorStopAfterRepeat
//## Description
//##        This is compilet exception. It is thrown when Stop statement comes right after repeat statement.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorStopAfterRepeat, "Stop after Repeat");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorStopAfterRepeat, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorGotoAfterRepeat
//## Description
//##        This is compiler exception. It is thrown when Goto statement comes right after repeat statement.
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorGotoAfterRepeat, "Goto after Repeat");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorGotoAfterRepeat, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorScanBusLimitExceeded
//## Description
//##         This is the Linker exception. It is thrown when number of 
//##         scan chains per LVM exceeds 8.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string resName;
//##                  UINT32 uiChanFrom, uiChanTo, uiLimit;
//## 
//##                  CSCErrorScanBusLimitExceeded e("");
//##                  e.setFormattedMessage(e.getFormat(), uiChanFrom, uiChanTo, resName.c_str(), uiLimit);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorScanBusLimitExceeded, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorScanChainLimitExceeded
//## Description
//##         This is the Linker exception. It is thrown when number of 
//##         scan chains per job exceeds 256.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 uiLimit;
//## 
//##                  CSCErrorScanChainLimitExceeded e("");
//##                  e.setFormattedMessage(e.getFormat(), uiLimit);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorScanChainLimitExceeded, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorJumpLimitExceeded
//## Description
//##         This is a compiler exception. It is thrown when number of 
//##         jumps in the pattern exceeds 4.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string resName;
//##                  UINT32  uiLimit;
//## 
//##                  CSCErrorScanBusLimitExceeded e("");
//##                  e.setFormattedMessage(e.getFormat(),  uiLimit);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorJumpLimitExceeded, CSCErrorException)

// *********************************************************************
// class 
//         CSCWarningMajorVersion
// Description
//         This is a Services exception. It is thrown when the instrument major
// version does not match the software version but execution can continue
// safely or version check exceptions have been overridden.
// 
// Example
//       main ()
//       {
//            // do something
//            std::string module;
//            unsigned long swVer;
//            unsigned long hwVer;
// 
//            CSCWarningMajorVersion e("");
//            e.setFormattedMessage(e.getFormat(), module, swVer, hwVer);
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Warning_T, e.getMessage().c_str());
// }
// 
// ********************************************************************
//##ModelId=435558FA02CC
CSC_DEFINE_EXCEPTION(CSCWarningMajorVersion, CSCWarningException)

// class 
//         CSCErrorMinorVersion
// Description
//         This is a Services exception. It is thrown when the instrument minor
// version is less than the software version.
// 
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  std::string module;
//                  unsigned long swVer;
//                  unsigned long hwVer;
// 
//                  CSCErrorMinorVersion e("");
//                  e.setFormattedMessage(e.getFormat(), module, swVer, hwVer);
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
// 
// ********************************************************************
//##ModelId=446253B402E7
CSC_DEFINE_EXCEPTION(CSCErrorMinorVersion, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorApgSteeringNameConflict
//## Description
//##         This is the Linker exception. It is thrown when the same APG steering name is used
//##         in multiple files to denote different steering data.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sAPGSteerName;
//## 
//##                  CSCErrorApgSteeringNameConflict e("");
//##                  e.setFormattedMessage(e.getFormat(), sAPGSteerName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorApgSteeringNameConflict, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownApgSteering
//## Description
//##         This is the STIL compiler exception. It is thrown when APGSteering is not found.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sName;
//## 
//##                  CSCErrorUnknownApgSteering e("");
//##                  e.setFormattedMessage(e.getFormat(), sName.c_set());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnknownApgSteering, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorApgSteeringNotDefined
//## Description
//##         This is a generic exception. It is thrown when starting an APG pattern 
//##         without applying an APG steering.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorApgSteeringNotDefined, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorApgSteeringNotDefined, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnexpectedError
//## Description
//##        This is generic exception. It is thrown when unexpected error occures
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorUnexpectedError, "Unexpected error");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnexpectedError, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorIncompatibleCmdLineKeys
//## Description
//##         This is RTOM exception. It is thrown when command line keys are
//##         incompatible.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sKey1, sKey2;
//## 
//##                  CSCErrorIncompatibleCmdLineKeys e("");
//##                  e.setFormattedMessage(e.getFormat(), sKey1.c_str(), sKey2.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

CSC_DEFINE_EXCEPTION(CSCErrorIncompatibleCmdLineKeys, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidForceMeasMode
//## Description
//##         This is exeutil exception. It is thrown when measure or force mode  are
//##         invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sKey1, sKey2;
//## 
//##                  CSCErrorInvalidForceMeasMode e("");
//##                  e.setFormattedMessage(e.getFormat(), sKey1.c_str(), sKey2.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorInvalidForceMeasMode, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDuplicateDSMPattern
//## Description
//##         This is generic exception. It is thrown when more than one DSM pattern has the same name.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patName;
//## 
//##                  CSCErrorDuplicateDSMPattern e("");
//##                  e.setFormattedMessage(e.getFormat(), patName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateDSMPattern, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDuplicateDSMConfig
//## Description
//##         This is generic exception. It is thrown when more than one DSM config has the same name.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string cfgName;
//## 
//##                  CSCErrorDuplicateDSMConfig e("");
//##                  e.setFormattedMessage(e.getFormat(), cfgName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDuplicateDSMConfig, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownDSMPattern
//## Description
//##         This is STIL compiler exception. It is thrown when DSM pattern name is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patName;
//## 
//##                  CSCErrorUnknownDSMPattern e("");
//##                  e.setFormattedMessage(e.getFormat(), patName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnknownDSMPattern, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownDSMConfig
//## Description
//##         This is STIL compiler exception. It is thrown when DSM configuration name is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string cfgName;
//## 
//##                  CSCErrorUnknownDSMConfig e("");
//##                  e.setFormattedMessage(e.getFormat(), cfgName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnknownDSMConfig, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDSMCfgSignalUnknown
//## Description
//##         This is STIL compiler exception. It is thrown when DSM signal does not exist in a DSM configuration.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sigName, cfgName;
//## 
//##                  CSCErrorDSMCfgSignalUnknown e("");
//##                  e.setFormattedMessage(e.getFormat(), sigName.c_str(), cfgName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDSMCfgSignalUnknown, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorDSMCfgSignalAlreadyExists
//## Description
//##         This is STIL compiler exception. It is thrown when signal is added into 
//##         DSM config and another signal with the same name already exists.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sigName, cfgName;
//## 
//##                  CSCErrorDSMCfgSignalAlreadyExists e("");
//##                  e.setFormattedMessage(e.getFormat(), sigName.c_str(), cfgName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorDSMCfgSignalAlreadyExists, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorEmptyDSMInterlacedPattern
//## Description
//##         This is STIL compiler exception. It is thrown when DSM interlaced pattern is empty.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patName;
//## 
//##                  CSCErrorEmptyDSMInterlacedPattern e("");
//##                  e.setFormattedMessage(e.getFormat(), patName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorEmptyDSMInterlacedPattern, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorSystemInternalError
//## Description
//##         This is a generic error. It is thrown when an unexpected system error occures.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//##                  THROW(CSCErrorSystemInternalError, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorSystemInternalError, CSCErrorException)

//## *********************************************************************
//## class 
//##         CSCErrorUnknownAPGCaptureConfig
//## Description
//##         This is STIL compiler exception. It is thrown when APG capture configuration name is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string cfgName;
//## 
//##                  CSCErrorUnknownAPGCaptureConfig e("");
//##                  e.setFormattedMessage(e.getFormat(), cfgName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorUnknownAPGCaptureConfig, CSCErrorException)





//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorCantEnableConcurrentCycleChecking
//## Description
//##         This exception is thrown when user requests concurrent cycle checking, but patterns are
//##         not compiled with concurrent cycle counting switch.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorCantEnableConcurrentCycleChecking, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorCantEnableConcurrentCycleChecking, CSCErrorException)

#endif
