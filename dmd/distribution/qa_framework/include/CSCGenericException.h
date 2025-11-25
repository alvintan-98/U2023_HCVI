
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

//##ModelId=3F45709B0091
#ifndef INCLUDE_COMMON_CSCGENERICEXCEPTION_H_HEADER_INCLUDED
#define INCLUDE_COMMON_CSCGENERICEXCEPTION_H_HEADER_INCLUDED
#include "CErrorException.h"
#include "CWarningException.h"
#include "CFatalException.h"

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorOutOfRangeException
//
// DESCRIPTIONS
//
//        The exception is for out of range error.  
// 
// -------------------------------------------------------------------------
class CSCErrorOutOfRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B027C
   std::string getClassName() { return "CSCErrorOutOfRangeException"; }

   //##ModelId=40C4F1960031
   CSCErrorOutOfRangeException() {};

   //##ModelId=40C4F196003B
   CSCErrorOutOfRangeException(const std::string &message):CSCErrorException(message) {};

};

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorValueOutOfRangeException
//
// DESCRIPTIONS
//
//        The exception is for out of range error.  
// 
// -------------------------------------------------------------------------
//##ModelId=40C4F193013A
class CSCErrorValueOutOfRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=40C4F19602B3
   std::string getClassName() { return "CSCErrorValueOutOfRangeException"; }

   //##ModelId=40C4F19602BC
   CSCErrorValueOutOfRangeException() {};

   //##ModelId=40C4F19602BD
   CSCErrorValueOutOfRangeException(const std::string &message):CSCErrorException(message) {};

};


// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidResolutionException
//
// DESCRIPTIONS
//
//        The exception is for invalid resolution  
// 
// -------------------------------------------------------------------------
//##ModelId=40214A1B015B
class CSCErrorInvalidResolutionException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=40214A1D012C
   std::string getClassName() { return "CSCErrorInvalidResolutionException"; }

   //##ModelId=40214A1D012D
   CSCErrorInvalidResolutionException() {};

   //##ModelId=40214A1D0135
   CSCErrorInvalidResolutionException(const std::string &message):CSCErrorException(message) {};

};

// -------------------------------------------------------------------------
// CLASS
//        CSCErrorInvalidRangeException
//
// DESCRIPTIONS
//
//        The exception is for invalid range used by setIClamp and setVForce 
// 
// -------------------------------------------------------------------------
//##ModelId=40214A1B0129
class CSCErrorInvalidRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=40214A1D010E
   std::string getClassName() { return "CSCErrorInvalidRangeException"; }

   //##ModelId=40214A1D010F
   CSCErrorInvalidRangeException() {};

   //##ModelId=40214A1D0117
   CSCErrorInvalidRangeException(const std::string &message):CSCErrorException(message) {};

};


// -------------------------------------------------------------------------
// CLASS
//        CSCErrorOutOfRangeInStrException
//
// DESCRIPTIONS
//
//        The exception is for out of range, the display format is using string
//        instead of digit.  
// 
// -------------------------------------------------------------------------
class CSCErrorOutOfRangeInStrException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=41784DBE02F3
   std::string getClassName() { return "CSCErrorOutOfRangeInStrException"; }

   //##ModelId=41784DBE02F4
   CSCErrorOutOfRangeInStrException() {};

   //##ModelId=41784DBE02FD
   CSCErrorOutOfRangeInStrException(const std::string &message):CSCErrorException(message) {};

};


// -------------------------------------------------------------------------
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
class CSCWarningOutOfRangeException : public CSCWarningException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B0309
   std::string getClassName() { return "CSCWarningOutOfRangeException"; }
   //##ModelId=3F45709B0312
   CSCWarningOutOfRangeException() {};

   //##ModelId=3F45709B0313
   CSCWarningOutOfRangeException(const std::string message):CSCWarningException(message) {};

};

// -------------------------------------------------------------------------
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
class CSCErrorHardwareFailureException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B0223
   std::string getClassName() { return "CSCErrorHardwareFailureException"; }
   
   //##ModelId=3F45709B022C
   CSCErrorHardwareFailureException() {};

   //##ModelId=3F45709B022D
   CSCErrorHardwareFailureException(const std::string message):CSCErrorException(message) {};

};

// -------------------------------------------------------------------------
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
class CSCErrorJobNotLoadException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B0241
   std::string getClassName() { return "CSCErrorJobNotLoadException"; }
   
   //##ModelId=3F45709B024A
   CSCErrorJobNotLoadException() {};

   //##ModelId=3F45709B024B
   CSCErrorJobNotLoadException(const std::string message):CSCErrorException(message) {};

};

// -------------------------------------------------------------------------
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
class CSCErrorOutOfMemoryException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B025F
   std::string getClassName() { return "CSCErrorOutOfMemoryException"; }
   
   //##ModelId=3F45709B0268
   CSCErrorOutOfMemoryException() {};

   //##ModelId=3F45709B0269
   CSCErrorOutOfMemoryException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorFileNotAccessible : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3F568627038B
   std::string getClassName() { return "CSCErrorFileNotAccessible"; }

   //##ModelId=3F5686270394
   CSCErrorFileNotAccessible():CSCErrorException() {};

   //##ModelId=3F5686270395
   CSCErrorFileNotAccessible(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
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
class CSCErrorInvalidParam : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3F5686280011
   std::string getClassName() { return "CSCErrorInvalidParam"; }

   //##ModelId=3F568628001A
   CSCErrorInvalidParam():CSCErrorException() {};

   //##ModelId=3F568628001B
   CSCErrorInvalidParam(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorParseException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3F5686280074
   std::string getClassName() { return "CSCErrorParseException"; }

   //##ModelId=3F5686280075
   CSCErrorParseException():CSCErrorException() {};

   //##ModelId=3F568628007E
   CSCErrorParseException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidFileFormat : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3F5E459D0349
   std::string getClassName() { return "CSCErrorInvalidFileFormat"; }

   //##ModelId=3F5E459D0352
   CSCErrorInvalidFileFormat():CSCErrorException() {};

   //##ModelId=3F5E459D035C
   CSCErrorInvalidFileFormat(const std::string message):CSCErrorException(message) {};
};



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
class CSCWarningInvalidFile : public CSCWarningException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=40C4F19400A6
   std::string getClassName() { return "CSCWarningInvalidFile"; }
   //##ModelId=40C4F197017D
   CSCWarningInvalidFile() {};

   //##ModelId=40C4F197017E
   CSCWarningInvalidFile(const std::string message):CSCWarningException(message) {};

};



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
class CSCErrorDuplicateSignal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2D90246
   std::string getClassName() { return "CSCErrorDuplicateSignal"; }

   //##ModelId=3FCBE2D90247
   CSCErrorDuplicateSignal():CSCErrorException() {};

   //##ModelId=3FCBE2D9024F
   CSCErrorDuplicateSignal(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownSignal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2DB020C
   std::string getClassName() { return "CSCErrorUnknownSignal"; }

   //##ModelId=3FCBE2DB020D
   CSCErrorUnknownSignal():CSCErrorException() {};

   //##ModelId=3FCBE2DB0216
   CSCErrorUnknownSignal(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorDuplicateScanChain : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2D90228
   std::string getClassName() { return "CSCErrorDuplicateScanChain"; }

   //##ModelId=3FCBE2D90231
   CSCErrorDuplicateScanChain():CSCErrorException() {};

   //##ModelId=3FCBE2D90232
   CSCErrorDuplicateScanChain(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownScanChain : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2DB01D1
   std::string getClassName() { return "CSCErrorUnknownScanChain"; }

   //##ModelId=3FCBE2DB01D2
   CSCErrorUnknownScanChain():CSCErrorException() {};

   //##ModelId=3FCBE2DB01DA
   CSCErrorUnknownScanChain(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorDuplicatePatternBlock : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2D901B0
   std::string getClassName() { return "CSCErrorDuplicatePatternBlock"; }

   //##ModelId=3FCBE2D901B9
   CSCErrorDuplicatePatternBlock():CSCErrorException() {};

   //##ModelId=3FCBE2D901BA
   CSCErrorDuplicatePatternBlock(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownPatternBlockName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2DB011C
   std::string getClassName() { return "CSCErrorUnknownPatternBlockName"; }

   //##ModelId=3FCBE2DB0125
   CSCErrorUnknownPatternBlockName():CSCErrorException() {};

   //##ModelId=3FCBE2DB0126
   CSCErrorUnknownPatternBlockName(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidRTOPersistency : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FD6604D0291
   std::string getClassName() { return "CSCErrorInvalidRTOPersistency"; }

   //##ModelId=3FD6604D0292
   CSCErrorInvalidRTOPersistency():CSCErrorException() {};

   //##ModelId=3FD6604D0293
   CSCErrorInvalidRTOPersistency(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownInstrumentType : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2DB00CB
   std::string getClassName() { return "CSCErrorUnknownInstrumentType"; }

   //##ModelId=3FCBE2DB00CC
   CSCErrorUnknownInstrumentType():CSCErrorException() {};

   //##ModelId=3FCBE2DB00D5
   CSCErrorUnknownInstrumentType(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidCmdLineArgNum : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFF380C0366
   std::string getClassName() { return "CSCErrorInvalidCmdLineArgNum"; }

   //##ModelId=3FFF380C0367
   CSCErrorInvalidCmdLineArgNum():CSCErrorException() {};

   //##ModelId=3FFF380C036F
   CSCErrorInvalidCmdLineArgNum(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownCmdLineKey : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFF380D01D6
   std::string getClassName() { return "CSCErrorUnknownCmdLineKey"; }

   //##ModelId=3FFF380D01D7
   CSCErrorUnknownCmdLineKey():CSCErrorException() {};

   //##ModelId=3FFF380D01E0
   CSCErrorUnknownCmdLineKey(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidCmdLineArg : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFF380C0348
   std::string getClassName() { return "CSCErrorInvalidCmdLineArg"; }

   //##ModelId=3FFF380C0351
   CSCErrorInvalidCmdLineArg():CSCErrorException() {};

   //##ModelId=3FFF380C0352
   CSCErrorInvalidCmdLineArg(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidCmdLine : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFF380C032A
   std::string getClassName() { return "CSCErrorInvalidCmdLine"; }

   //##ModelId=3FFF380C0333
   CSCErrorInvalidCmdLine():CSCErrorException() {};

   //##ModelId=3FFF380C0334
   CSCErrorInvalidCmdLine(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownVersion : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFC80580193
   std::string getClassName() { return "CSCErrorUnknownVersion"; }

   //##ModelId=3FFC8058019C
   CSCErrorUnknownVersion():CSCErrorException() {};

   //##ModelId=3FFC8058019D
   CSCErrorUnknownVersion(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorNotSupportedInstrument : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FFF380D00B4
   std::string getClassName() { return "CSCErrorNotSupportedInstrument"; }

   //##ModelId=3FFF380D00BD
   CSCErrorNotSupportedInstrument():CSCErrorException() {};

   //##ModelId=3FFF380D00BE
   CSCErrorNotSupportedInstrument(const std::string message):CSCErrorException(message) {};
};

//##ModelId=40214A1B00F7
class CSCErrorInvalidPointerException : public CSCErrorException
{
 public:
    //##Documentation
   //## Return the class name.
   //##ModelId=40214A1D00EF
   std::string getClassName() { return "CSCErrorInvalidPointerException"; }
   //##ModelId=40214A1D00F0
   CSCErrorInvalidPointerException():CSCErrorException() {};
   //##ModelId=40214A1D00F1
   CSCErrorInvalidPointerException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownInstrumentTypeName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2DB00AE
   std::string getClassName() { return "CSCErrorUnknownInstrumentTypeName"; }

   //##ModelId=3FCBE2DB00AF
   CSCErrorUnknownInstrumentTypeName():CSCErrorException() {};

   //##ModelId=3FCBE2DB00B7
   CSCErrorUnknownInstrumentTypeName(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidInstallation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=403BBB4D036D
   std::string getClassName() { return "CSCErrorInvalidInstallation"; }

   //##ModelId=403BBB4D036E
   CSCErrorInvalidInstallation():CSCErrorException() {};

   //##ModelId=403BBB4D0377
   CSCErrorInvalidInstallation(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorNoPatternInJob : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=40C4F1950397
   std::string getClassName() { return "CSCErrorNoPatternInJob"; }

   //##ModelId=40C4F1950398
   CSCErrorNoPatternInJob():CSCErrorException() {};

   //##ModelId=40C4F19503A1
   CSCErrorNoPatternInJob(const std::string message):CSCErrorException(message) {};
};
//##Documentation
//## *********************************************************************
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
class CSCErrorXMLException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=40B6899900B7
   std::string getClassName() { return "CSCErrorXMLException"; }

   //##ModelId=40B6899900B8
   CSCErrorXMLException():CSCErrorException() {};

   //##ModelId=40B6899900C0
   CSCErrorXMLException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCWarningNoMasterBoard : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=414B75F20250
   std::string getClassName() { return "CSCWarningNoMasterBoard"; }

   
   //##ModelId=414B75F20251
   CSCWarningNoMasterBoard():CSCErrorException() {};

   
   //##ModelId=414B75F2025A
   CSCWarningNoMasterBoard(const std::string message):CSCErrorException(message) {};
};


//##Documentation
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
class CSCErrorDuplicateDCLevelsSignalException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=417941690181
   std::string getClassName() { return "CSCErrorDuplicateDCLevelsSignalException"; }

   //##ModelId=41794169018A
   CSCErrorDuplicateDCLevelsSignalException():CSCErrorException() {};

   //##ModelId=41794169018B
   CSCErrorDuplicateDCLevelsSignalException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorConflicDCLevels : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=417941690109
   std::string getClassName() { return "CSCErrorConflicDCLevels"; }

   //##ModelId=417941690112
   CSCErrorConflicDCLevels():CSCErrorException() {};

   //##ModelId=417941690113
   CSCErrorConflicDCLevels(const std::string message):CSCErrorException(message) {};
};

//##ModelId=417941680387
class CSCUserAbortException : public CSCErrorException
{
 public:
   //##ModelId=4179416B00DA
   std::string getClassName() { return "CSCUserAbortException"; }
   //##ModelId=4179416B00E3
   CSCUserAbortException() : CSCErrorException() {};
   //##ModelId=4179416B00E4
   CSCUserAbortException(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorInvalidVectorLength : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3F568628004D
   std::string getClassName() { return "CSCErrorInvalidVectorLength"; }

   //##ModelId=3F5686280056
   CSCErrorInvalidVectorLength():CSCErrorException() {};

   //##ModelId=3F5686280060
   CSCErrorInvalidVectorLength(const std::string message):CSCErrorException(message) {};
};

// -------------------------------------------------------------------------
// CLASS
//
//      CSCWarningNoActiveSitesException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if no active sites are available
//       
// -------------------------------------------------------------------------
class CSCWarningNoActiveSitesException: public CSCWarningException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   std::string getClassName() { return "CSCWarningNoActiveSitesException"; }
   
   CSCWarningNoActiveSitesException() {};

   CSCWarningNoActiveSitesException(const std::string message):CSCWarningException(message) {};

};

//##Documentation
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
class CSCErrorInvalidEmptyStringParam : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidEmptyStringParam"; }
   
   CSCErrorInvalidEmptyStringParam():CSCErrorException() {};
   
   CSCErrorInvalidEmptyStringParam(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateSourceFile
//## Description
//##         This is for job parser caused by duplicate source file in prog block         
//##       
//## ********************************************************************
class CSCErrorDuplicateSourceFileException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDuplicateSourceFileException"; }
   
   CSCErrorDuplicateSourceFileException():CSCErrorException() {};
   
   CSCErrorDuplicateSourceFileException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidMacroDefException
//## Description
//##         This is for job parser caused by invalid macro synatx         
//##       
//## ********************************************************************
class CSCErrorInvalidMacroDefException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidMacroDefException"; }
   
   CSCErrorInvalidMacroDefException():CSCErrorException() {};
   
   CSCErrorInvalidMacroDefException(const std::string message):CSCErrorException(message) {};
};

class CSCErrorCmdInvalidParamException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************

   std::string getClassName() { return "CSCErrorCmdInvalidParamException"; }

   CSCErrorCmdInvalidParamException () {};

   CSCErrorCmdInvalidParamException(const std::string &message):CSCErrorException(message) {};
};

//
// This is invalid patternExec for current DCLevels or timing block.
// Timing/DCLevels binds the patternExec in patternExec statement.
//
class CSCErrorInvalidPatternExec: public CSCErrorException
{
  public:
     std::string getClassName() { return "CSCErrorInvalidPatternExec"; }
     CSCErrorInvalidPatternExec() {}
     CSCErrorInvalidPatternExec(const std::string &message):CSCErrorException(message) {}
};

//##Documentation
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
class CSCErrorInvalidRepeatCount : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidRepeatCount"; }

   CSCErrorInvalidRepeatCount():CSCErrorException() {};

   CSCErrorInvalidRepeatCount(const std::string message):CSCErrorException(message) {};
};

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
class CSCErrorInvalidLoopLevel : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidLoopLevel"; }

   CSCErrorInvalidLoopLevel():CSCErrorException() {};

   CSCErrorInvalidLoopLevel(const std::string message):CSCErrorException(message) {};
};

// This exception is for dmd_pri daemon use
class CSCErrorDmdPriorityException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDmdPriorityException"; }

   CSCErrorDmdPriorityException():CSCErrorException() {};

   CSCErrorDmdPriorityException(const std::string message):CSCErrorException(message) {};
};

// This exception is thrown when error on set priority for dmd_exe process 
class CSCWarningSetPriorityException : public CSCWarningException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCWarningSetPriorityException"; }

   CSCWarningSetPriorityException():CSCWarningException() {};

   CSCWarningSetPriorityException(const std::string message):CSCWarningException(message) {};
};

//##Documentation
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
class CSCErrorChannelSharingViolation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorChannelSharingViolation"; }

   CSCErrorChannelSharingViolation() : CSCErrorException() {};

   CSCErrorChannelSharingViolation(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownMnemonic : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorUnknownMnemonic"; }

   CSCErrorUnknownMnemonic() : CSCErrorException() {};

   CSCErrorUnknownMnemonic(const std::string message):CSCErrorException(message) {};
};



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
class CSCErrorMajorVersion : public CSCErrorException
{
 public:
   // Return the class name.
   //##ModelId=4355585B00C3
   std::string getClassName() { return "CSCErrorMajorVersion"; }

   //##ModelId=4355585E0018
   CSCErrorMajorVersion() {}

   //##ModelId=43555860025A
   CSCErrorMajorVersion(const std::string message):CSCErrorException(message) {}

};

// *********************************************************************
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
class CSCWarningMinorVersion : public CSCWarningException
{
 public:
   // Return the class name.
   //##ModelId=43555955022C
   std::string getClassName() { return "CSCWarningMinorVersion"; }

   //##ModelId=435559570346
   CSCWarningMinorVersion() {}

   //##ModelId=4355595A0096
   CSCWarningMinorVersion(const std::string message):CSCWarningException(message) {}

};

//##Documentation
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
class CSCErrorInvalidPatVersion : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidPatVersion"; }

   CSCErrorInvalidPatVersion() : CSCErrorException() {};

   CSCErrorInvalidPatVersion(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorLoopNesting : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorLoopNesting"; }

   CSCErrorLoopNesting():CSCErrorException() {};

   CSCErrorLoopNesting(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorStopAfterRepeat : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorStopAfterRepeat"; }

   CSCErrorStopAfterRepeat():CSCErrorException() {};

   CSCErrorStopAfterRepeat(const std::string message):CSCErrorException(message) {};
};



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
class CSCErrorGotoAfterRepeat : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorGotoAfterRepeat"; }

   CSCErrorGotoAfterRepeat():CSCErrorException() {};

   CSCErrorGotoAfterRepeat(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorScanBusLimitExceeded : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorScanBusLimitExceeded"; }

   CSCErrorScanBusLimitExceeded():CSCErrorException() {};

   CSCErrorScanBusLimitExceeded(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorScanChainLimitExceeded : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorScanChainLimitExceeded"; }

   CSCErrorScanChainLimitExceeded():CSCErrorException() {};

   CSCErrorScanChainLimitExceeded(const std::string message):CSCErrorException(message) {};
};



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
class  CSCErrorJumpLimitExceeded : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return " CSCErrorJumpLimitExceeded"; }

    CSCErrorJumpLimitExceeded():CSCErrorException() {};

    CSCErrorJumpLimitExceeded(const std::string message):CSCErrorException(message) {};
};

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
class CSCWarningMajorVersion : public CSCWarningException
{
 public:
   // Return the class name.
   //##ModelId=43555955022C
   std::string getClassName() { return "CSCWarningMajorVersion"; }

   //##ModelId=435559570346
   CSCWarningMajorVersion() {}

   //##ModelId=4355595A0096
   CSCWarningMajorVersion(const std::string message):CSCWarningException(message) {}

};

// *********************************************************************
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
class CSCErrorMinorVersion : public CSCErrorException
{
 public:
   // **********************************************************************************
   // Name
   //      getClassName()
   // Synopsis
   //      std::string getClassName()
   // Description
   //      Each derived exception class needs to define this method. Here is
   // abstract method. The class name will be need to identify the message.
   // 
   // ***********************************************************************************
   //##ModelId=446254230150
   virtual std::string getClassName()  { return "CSCErrorMinorVersion";   }

   //##ModelId=4462542803C1
   CSCErrorMinorVersion():CSCErrorException()  {};

   //##ModelId=4462542C00D3
   CSCErrorMinorVersion(const std::string message):CSCErrorException(message) {};

};

//##Documentation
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
class CSCErrorApgSteeringNameConflict : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorApgSteeringNameConflict"; }

   CSCErrorApgSteeringNameConflict():CSCErrorException() {};

   CSCErrorApgSteeringNameConflict(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnknownApgSteering : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorUnknownApgSteering"; }

   CSCErrorUnknownApgSteering():CSCErrorException() {};

   CSCErrorUnknownApgSteering(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorApgSteeringNotDefined : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorApgSteeringNotDefined"; }
   
   CSCErrorApgSteeringNotDefined():CSCErrorException() {};
   
   CSCErrorApgSteeringNotDefined(const std::string message):CSCErrorException(message) {};
};

//##Documentation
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
class CSCErrorUnexpectedError : public CSCErrorException
{
 public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorUnexpectedError"; }

    CSCErrorUnexpectedError() : CSCErrorException() {}

    CSCErrorUnexpectedError(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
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
class CSCErrorIncompatibleCmdLineKeys : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorIncompatibleCmdLineKeys"; }

   CSCErrorIncompatibleCmdLineKeys():CSCErrorException() {};

   CSCErrorIncompatibleCmdLineKeys(const std::string message):CSCErrorException(message) {};
};

#endif /* INCLUDE_COMMON_CSCGENERICEXCEPTION_H_HEADER_INCLUDED */
