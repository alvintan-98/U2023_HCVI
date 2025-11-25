#pragma once
#ifdef __OBSOLETE_DONOTUSE_CSCRTOMEXCEPTION_H__


//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorAPINotImplementedException
//##Description
//##        API not implemented exception, this is the exception that will be 
//##        thrown inside an API function that has not been completely implemented
//##        Once the API is completely implemented this exception will be taken
//##        away
//##        
//##Example:
//##        void someNotImplementedAPI(){
//##            CSCErrorAPINotImplementedException e("");
//##            e.setFormattedMessage(e.getFormat(), APIName.c_str());
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                cscTester->someNotImplementedAPI();
//##            }
//##            catch (CSCErrorAPINotImplementedException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************

class CSCErrorAPINotImplementedException : public CSCErrorException{
public:
   // Return the class name.

   std::string getClassName(){return "CSCErrorAPINotImplementedException";}


    CSCErrorAPINotImplementedException(){}


    CSCErrorAPINotImplementedException(const std::string message):CSCErrorException(message){}
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorObjectNotFoundException
//##Description
//##        The requested object is not found in the collection.  Some API 
//##        functions just returns an interface object.  If the interface object
//##        with the name is not found, then this exception must be thrown so 
//##        the user will not use an invalid object to perform the api task
//##        
//##Example:
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string objType, objName, funcName;
//## 
//##                  CSCErrorObjectNotFoundException e("");
//##                  e.setFormattedMessage(e.getFormat(), objType.c_str(), 
//##                                        objName.c_str(), funcName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##****************************************************************************


class CSCErrorObjectNotFoundException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorObjectNotFoundException";}


    CSCErrorObjectNotFoundException(){}
    

    CSCErrorObjectNotFoundException(const std::string& message):CSCErrorException(message){}
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorObjectAlreadyExistException
//##Description
//##        The requested object already exists in the collection.  When adding  
//##        an object with the same name, there must be exception thrown
//##        
//##Example:
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string objType, objName, funcName;
//## 
//##                  CSCErrorObjectAlreadyExistException e("");
//##                  e.setFormattedMessage(e.getFormat(), objType.c_str(), 
//##                                        objName.c_str(), funcName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##****************************************************************************


class CSCErrorObjectAlreadyExistException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorObjectAlreadyExistException";}


    CSCErrorObjectAlreadyExistException(){}
    

    CSCErrorObjectAlreadyExistException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorObjectAlreadyExistException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCWarningObjectAlreadyExistException
//##Description
//##        The requested object already exist in the collection.  Some API
//##        functions creates object with a name.  If the name of the object
//##        already exist in the collection, this warning will be displayed
//##        
//##Example:
//##        void createTiming(string& name){
//##            if(name already exist in the collection){
//##                CSCWarningObjectAlreadyExistException e("");
//##                e.setFormattedMessage(e.getFormat(), objectType.c_str(), 
//##                                      objectName.c_str(), FuncName.c_str());
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage().c_str());
//##            }
//##        }
//##****************************************************************************


class CSCWarningObjectAlreadyExistException : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningObjectAlreadyExistException";}


    CSCWarningObjectAlreadyExistException(){}
    

    CSCWarningObjectAlreadyExistException(const std::string& message):CSCWarningException(message){}
    
    //virtual ~CSCWarningObjectAlreadyExistException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCWarningObjectDoesNotExistException
//##Description
//##        The requested object does not exist in the collection.  This warning
//##        is usually issued when a removal function is called on objects that
//##        does not exist.
//##        
//##Example:
//##        void removeTiming(string& name){
//##            if(name does not in the collection){
//##                CSCWarningObjectDoesNotExistException e("");
//##                e.setFormattedMessage(e.getFormat(), objectType.c_str(), 
//##                                      objectName.c_str(), FuncName.c_str());
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage().c_str());
//##            }
//##        }
//##****************************************************************************


class CSCWarningObjectDoesNotExistException : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningObjectDoesNotExistException";}


    CSCWarningObjectDoesNotExistException(){}
    

    CSCWarningObjectDoesNotExistException(const std::string& message):CSCWarningException(message){}
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorTimingExhaustedException
//##Description
//##        When hardware timing resources are exhausted, the test program cannot 
//##        fit onto the hardware.  The RTOM will throw this exception during compile
//##        and link time if the timing resources are exhausted
//##        
//##Example:
//##        void resolveTiming(){
//##            if(timing resource exhausted){
//##                string resourceType = "format";
//##                CSCErrorTimingExhaustedException e("");
//##                e.setFormattedMessage(e.getFormat(), resourceType.c_str());
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                resolveTiming();
//##            }
//##            catch (CSCErrorTimingExhaustedException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorTimingExhaustedException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorTimingExhaustedException";}


    CSCErrorTimingExhaustedException(){}
    

    CSCErrorTimingExhaustedException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorTimingExhaustedException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorVectorPositionNotSetException
//##Description
//##        The positionning of the signals within a vector has not been set 
//##        The RTOM does not have the necessary knowledge to compile the timing 
//##        This knowledge is necessary for OMNI timing subsystem
//##        
//##Example:
//##        void getTSetNumber(string& WFTName, int& timeSetNum){
//##            if(vector signal position not set){
//##                CSCErrorVectorPositionNotSetException e;
//##                THROW(CSCErrorVectorPositionNotSetException, "[whatever message]");
//##        }
//##
//##        main(){
//##            try{
//##                getTSetNumber("myWFT", tset);
//##            }
//##            catch (CSCErrorVectorPositionNotSetException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorVectorPositionNotSetException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorVectorPositionNotSetException";}


    CSCErrorVectorPositionNotSetException(){}
    

    CSCErrorVectorPositionNotSetException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorVectorPositionNotSetException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorCurrentTimingNotSetException
//##Description
//##        The current timing name has not been set, that means for some reason 
//##        the compiler didn't call the addTiming() function before adding
//##        the rest of the timing structures
//##        
//##Example:
//##        void addWFT(string& WFTName){
//##            if(current timing name not set){
//##                CSCErrorCurrentTimingNotSetException e;
//##                THROW(CSCErrorCurrentTimingNotSetException, "[whatever message]");
//##        }
//##
//##        main(){
//##            try{
//##                addWFT("myWFT");
//##            }
//##            catch (CSCErrorVectorPositionNotSetException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorCurrentTimingNotSetException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorCurrentTimingNotSetException";}


    CSCErrorCurrentTimingNotSetException(){}
    

    CSCErrorCurrentTimingNotSetException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorCurrentTimingNotSetException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorInvalidUnitsException
//##Description
//##        The units given for a value is not valid.  This exception include
//##        the case where the units are expected but not present as well as 
//##        units outside of a appropriate set
//##        
//##Example:
//##        void CSCExpression(string& period){
//##            if(the period expression did not end in s, ms, us, ns or ps){
//##                CSCErrorInvalidUnitsException e("");
//##                e.setFormattedMessage(e.getFormat(), period.c_str());
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                CSCExpression(100);
//##                CSCExpression(100xs);
//##            }
//##            catch (CSCErrorInvalidUnitsException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorInvalidUnitsException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorInvalidUnitsException";}


    CSCErrorInvalidUnitsException(){}
    

    CSCErrorInvalidUnitsException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorInvalidUnitsException() throw();
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorInvalidWFCException
//##Description
//##        The WFC is not supported by the compiler.  There is a predetermined 
//##        set of valid WFCs that are read and understood by the comipler. Anything
//##        outside of the set is considered invalid
//##        
//##Example:
//##        void addWFC(string& WFTName, string& signalName, char WFC, 
//##                    vector<char>& events, vector<string>& edgePlacement){
//##            if(the WFC is out of the appropriate set){
//##                CSCErrorInvalidWFCException e("");
//##                e.setFormattedMessage(e.getFormat(), WFC);
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                addWFC("myWFT", "mysig", 'G', events, edgePlacements);
//##            }
//##            catch (CSCErrorInvalidWFCException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorInvalidWFCException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorInvalidWFCException";}


    CSCErrorInvalidWFCException(){}
    

    CSCErrorInvalidWFCException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorInvalidWFCException() throw();
};
/*
//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorInvalidEventException
//##Description
//##        The event character is not supported by the compiler.  There is 
//##        a predetermined set of valid events that are read and understood
//##        by the comipler. Anything outside of the set is considered invalid
//##        
//##Example:
//##        void addWFC(string& WFTName, string& signalName, char WFC, 
//##                    vector<char>& events, vector<string>& edgePlacement){
//##            if(any event in events list is out of the appropriate set){
//##                CSCErrorInvalidEventException e("");
//##                e.setFormattedMessage(e.getFormat(), eventCharacter);
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                addWFC("myWFT", "mysig", 'G', events, edgePlacements);
//##            }
//##            catch (CSCErrorInvalidEventException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorInvalidEventException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorInvalidEventException";}


    CSCErrorInvalidEventException(){}
    

    CSCErrorInvalidEventException(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorInvalidEventException() throw();
};
*/
//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorResMapNotLoadedException
//##Description
//##        The resource map is not loaded prior to calling the instrument services 
//##        The resource map is required for the RTOM to call the instrument 
//##        services layer.  Without the map loaded the signal specific apis will
//##        not work
//##        
//##Example:
//##        void loadInstrument(){
//##            if(the resource map not loaded);
//##                string funcName;
//##                CSCErrorResMapNotLoadedException e("");
//##                e.setFormattedMessage(e.getFormat(), funcName.c_str());
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                setPeriod(100e-9);
//##            }
//##            catch (CSCErrorResMapNotLoadedException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorResMapNotLoadedException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorResMapNotLoadedException";}


    CSCErrorResMapNotLoadedException(){}
    

    CSCErrorResMapNotLoadedException(const std::string& message):CSCErrorException(message){}
    
   // virtual ~CSCErrorResMapNotLoadedException() throw();
};
/*
//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorCompileTargetUnknownException
//##Description
//##        The compilation target instrument is not known while doing compilation 
//##        The target instrument is require for compilation as the compilation 
//##        is very hardware specific 
//##        
//##Example:
//##
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                 string targetName;
//## 
//##                  CSCErrorCompileTargetUnknownException e("");
//##                  e.setFormattedMessage(e.getFormat(), targetName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##        }
//##****************************************************************************

class CSCErrorCompileTargetUnknownException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorCompileTargetUnknownException";}


    CSCErrorCompileTargetUnknownException(){}
    

    CSCErrorCompileTargetUnknownException(const std::string& message):CSCErrorException(message){}
    
};
*/
/*
//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorVmemAddressOutOfRangeException
//##Description
//##        The given Vector memory address is out of range 
//##        
//##Example:
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  unsigned long vmemAddress;
//## 
//##                  CSCErrorVmemAddressOutOfRangeException e("");
//##                  e.setFormattedMessage(e.getFormat(), vmemAddress);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##        }
//##****************************************************************************

class CSCErrorVmemAddressOutOfRangeException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorVmemAddressOutOfRangeException";}


    CSCErrorVmemAddressOutOfRangeException(){}
    

    CSCErrorVmemAddressOutOfRangeException(const std::string& message):CSCErrorException(message){}
    
};
*/

// CLASS
//
//      CSCWarningRtomNoFailDataException
// 
// DESCRIPTIONS
//
//      if no fail data for the specified site, the warning message will be
//      displayed.
//      The exception will be used when VFM()->getCycleCount, getVmemAddr, 
//      or getFailSignals is called
//
// EXAMPLES
//       

class CSCWarningRtomNoFailDataException: public CSCWarningException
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

   std::string getClassName() { return "CSCWarningRtomNoFailDataException"; }
   

   CSCWarningRtomNoFailDataException() {};


   CSCWarningRtomNoFailDataException(const std::string message):CSCWarningException(message) {};

};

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

class CSCErrorFailDataNotMatchException: public CSCErrorException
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

   std::string getClassName() { return "CSCErrorFailDataNotMatchException"; }
   

   CSCErrorFailDataNotMatchException() {};


   CSCErrorFailDataNotMatchException(const std::string message):CSCErrorException(message) {};

};



//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnsupportedWFC
//## Description
//##         This is RTOM exception. It is thrown when unsupported waveform character is found.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  char wfc;
//## 
//##                  CSCErrorUnsupportedWFC e("");
//##                  e.setFormattedMessage(e.getFormat(), wfc);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnsupportedWFC : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnsupportedWFC"; }


   CSCErrorUnsupportedWFC():CSCErrorException() {};


   CSCErrorUnsupportedWFC(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnsupportedEvent
//## Description
//##         This is RTOM exception. It is thrown when unsupported waveform event is found.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string event;
//## 
//##                  CSCErrorUnsupportedEvent e("");
//##                  e.setFormattedMessage(e.getFormat(), event);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnsupportedEvent : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnsupportedEvent"; }


   CSCErrorUnsupportedEvent():CSCErrorException() {};


   CSCErrorUnsupportedEvent(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLocationOccupied
//## Description
//##         This is RTOM exception. It is thrown when chassis/slot is occupied.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int chassis, slot;
//## 
//##                  CSCErrorLocationOccupied e("");
//##                  e.setFormattedMessage(e.getFormat(), chassis, slot);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorLocationOccupied : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorLocationOccupied"; }


   CSCErrorLocationOccupied():CSCErrorException() {};


   CSCErrorLocationOccupied(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidSignalUsage
//## Description
//##         This is RTOM exception. It is thrown when signal is used with the same site several times.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string signalName;
//##                  int site;
//## 
//##                  CSCErrorInvalidSignalUsage e("");
//##                  e.setFormattedMessage(e.getFormat(), signalName, site);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidSignalUsage : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidSignalUsage"; }


   CSCErrorInvalidSignalUsage():CSCErrorException() {};


   CSCErrorInvalidSignalUsage(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidInstrumentTypeRef
//## Description
//##         This is RTOM exception. It is thrown when signal is connected to different instrument types.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string signalName;
//## 
//##                  CSCErrorInvalidInstrumentTypeRef e("");
//##                  e.setFormattedMessage(e.getFormat(), signalName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidInstrumentTypeRef : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidInstrumentTypeRef"; }


   CSCErrorInvalidInstrumentTypeRef():CSCErrorException() {};


   CSCErrorInvalidInstrumentTypeRef(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorChannelDisallowed
//## Description
//##         This is RTOM exception. It is thrown when channel is disallowed by system definition.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int channel;
//## 
//##                  CSCErrorChannelDisallowed e("");
//##                  e.setFormattedMessage(e.getFormat(), channel);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorChannelDisallowed : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorChannelDisallowed"; }


   CSCErrorChannelDisallowed():CSCErrorException() {};


   CSCErrorChannelDisallowed(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorChannelUsed
//## Description
//##         This is RTOM exception. It is thrown when channel is used twise and channel sharing is not allowed.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int channel;
//## 
//##                  CSCErrorChannelUsed e("");
//##                  e.setFormattedMessage(e.getFormat(), channel);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorChannelUsed : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorChannelUsed"; }


   CSCErrorChannelUsed():CSCErrorException() {};


   CSCErrorChannelUsed(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidSiteCount
//## Description
//##         This is RTOM exception. It is thrown when number of sites in signal map definition differs from site count.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorInvalidSiteCount, "Invalid site count");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidSiteCount : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidSiteCount"; }


   CSCErrorInvalidSiteCount():CSCErrorException() {};


   CSCErrorInvalidSiteCount(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLocationDisallowed
//## Description
//##         This is RTOM exception. It is thrown when disallowed location is used.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int chassis, slot;
//## 
//##                  CSCErrorLocationDisallowed e("");
//##                  e.setFormattedMessage(e.getFormat(), chassis, slot);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorLocationDisallowed : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorLocationDisallowed"; }


   CSCErrorLocationDisallowed():CSCErrorException() {};


   CSCErrorLocationDisallowed(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidLocation
//## Description
//##         This is RTOM exception. It is thrown when location is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int chassis, slot;
//## 
//##                  CSCErrorInvalidLocation e("");
//##                  e.setFormattedMessage(e.getFormat(), chassis, slot);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidLocation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidLocation"; }


   CSCErrorInvalidLocation():CSCErrorException() {};


   CSCErrorInvalidLocation(const std::string message):CSCErrorException(message) {};
};

#ifdef CODEMAN
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidChassis
//## Description
//##         This is RTOM exception. It is thrown when location is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int chassis;
//## 
//##                  CSCErrorInvalidChassis e("");
//##                  e.setFormattedMessage(e.getFormat(), chassis);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidChassis : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidChassis"; }


   CSCErrorInvalidChassis():CSCErrorException() {};


   CSCErrorInvalidChassis(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidSlot
//## Description
//##         This is RTOM exception. It is thrown when location is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int slot;
//## 
//##                  CSCErrorInvalidSlot e("");
//##                  e.setFormattedMessage(e.getFormat(), slot);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidSlot : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidSlot"; }


   CSCErrorInvalidSlot():CSCErrorException() {};


   CSCErrorInvalidSlot(const std::string message):CSCErrorException(message) {};
};
#endif
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLocationEmpty
//## Description
//##         This is RTOM exception. It is thrown when 'MUST' location is not occupied.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int chassis, slot;
//## 
//##                  CSCErrorLocationEmpty e("");
//##                  e.setFormattedMessage(e.getFormat(), chassis, slot);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorLocationEmpty : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorLocationEmpty"; }


   CSCErrorLocationEmpty():CSCErrorException() {};


   CSCErrorLocationEmpty(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInstrumentTypeMissing
//## Description
//##         This is RTOM exception. It is thrown when 'REQUIRED' instrument type is missing.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string instrumentTypeName;
//## 
//##                  CSCErrorInstrumentTypeMissing e("");
//##                  e.setFormattedMessage(e.getFormat(), instrumentTypeName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInstrumentTypeMissing : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInstrumentTypeMissing"; }


   CSCErrorInstrumentTypeMissing():CSCErrorException() {};


   CSCErrorInstrumentTypeMissing(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorMinDistanceViolation
//## Description
//##         This is RTOM exception. It is thrown when distance restriction between two instruments is too small.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string resName1, resName2, description;
//## 
//##                  CSCErrorMinDistanceViolation e("");
//##                  e.setFormattedMessage(e.getFormat(), resName1, resName2);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorMinDistanceViolation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorMinDistanceViolation"; }


   CSCErrorMinDistanceViolation():CSCErrorException() {};


   CSCErrorMinDistanceViolation(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorMaxDistanceViolation
//## Description
//##         This is RTOM exception. It is thrown when distance restriction between two instruments is too big.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string resName1, resName2, description;
//## 
//##                  CSCErrorMaxDistanceViolation e("");
//##                  e.setFormattedMessage(e.getFormat(), resName1, resName2);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorMaxDistanceViolation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorMaxDistanceViolation"; }


   CSCErrorMaxDistanceViolation():CSCErrorException() {};


   CSCErrorMaxDistanceViolation(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnresolvedSignals
//## Description
//##         This is RTOM exception. It is thrown when there are unresolved signal IDs.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorUnresolvedSignals, "Unresolved signals");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnresolvedSignals : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnresolvedSignals"; }


   CSCErrorUnresolvedSignals():CSCErrorException() {};


   CSCErrorUnresolvedSignals(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorRecursiveGroup
//## Description
//##         This is RTOM exception. It is thrown when a recursion is found in signal group definition.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string groupName;
//## 
//##                  CSCErrorRecursiveGroup e("");
//##                  e.setFormattedMessage(e.getFormat(), groupName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorRecursiveGroup : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorRecursiveGroup"; }


   CSCErrorRecursiveGroup():CSCErrorException() {};


   CSCErrorRecursiveGroup(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorMultiInstrumentGroup
//## Description
//##         This is RTOM exception. It is thrown when a signal group contains signals connected to different instrument types.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string groupName;
//## 
//##                  CSCErrorMultiInstrumentGroup e("");
//##                  e.setFormattedMessage(e.getFormat(), groupName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorMultiInstrumentGroup : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorMultiInstrumentGroup"; }


   CSCErrorMultiInstrumentGroup():CSCErrorException() {};


   CSCErrorMultiInstrumentGroup(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorPatFileOutOfSynException
//## Description
//##        This is RTOM exception. It is thrown when a pattern file specified
//##        in a job file does not match the job link time signiture  
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patFileName;
//## 
//##                  CSCErrorPatFileOutOfSynException e("");
//##                  e.setFormattedMessage(e.getFormat(), patFileName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorPatFileOutOfSynException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorPatFileOutOfSynException"; }


   CSCErrorPatFileOutOfSynException():CSCErrorException() {};


   CSCErrorPatFileOutOfSynException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorCompileInfoOutOfSynException
//## Description
//##        This is RTOM exception. It is thrown when compilatio info of the 
//##        pattern file specified in a job file does not match the other ones 
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patFileName;
//## 
//##                  CSCErrorCompileInfoOutOfSynException e("");
//##                  e.setFormattedMessage(e.getFormat(), patFileName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorCompileInfoOutOfSynException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorCompileInfoOutOfSynException"; }


   CSCErrorCompileInfoOutOfSynException():CSCErrorException() {};


   CSCErrorCompileInfoOutOfSynException(const std::string message):CSCErrorException(message) {};
};


/*
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDataNotInDatabaseException
//## Description
//##        This is RTOM exception. It is thrown when a data with a key name
//##        is not found in the database
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string key;
//## 
//##                  CSCErrorDataNotInDatabaseException e("");
//##                  e.setFormattedMessage(e.getFormat(), key.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDataNotInDatabaseException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDataNotInDatabaseException"; }


   CSCErrorDataNotInDatabaseException():CSCErrorException() {};


   CSCErrorDataNotInDatabaseException(const std::string message):CSCErrorException(message) {};
};
*/

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorPatternAlreadyLoaded
//## Description
//##        This is RTOM exception. It is thrown when user loads the same
//##        pattern twice
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string pattern;
//## 
//##                  CSCErrorPatternAlreadyLoaded e("");
//##                  e.setFormattedMessage(e.getFormat(), pattern.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorPatternAlreadyLoaded : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorPatternAlreadyLoaded"; }


   CSCErrorPatternAlreadyLoaded():CSCErrorException() {};


   CSCErrorPatternAlreadyLoaded(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorPatternNotLoaded
//## Description
//##        This is RTOM exception. It is thrown when user references a pattern which
//##        has not been loaded yet
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string pattern;
//## 
//##                  CSCErrorPatternNotLoaded e("");
//##                  e.setFormattedMessage(e.getFormat(), pattern.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorPatternNotLoaded : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorPatternNotLoaded"; }


   CSCErrorPatternNotLoaded():CSCErrorException() {};


   CSCErrorPatternNotLoaded(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInsufficientVectorMemory
//## Description
//##        This is RTOM exception. It is thrown when pattern files specified
//##        in a job file are too big to fit into the vector memory  
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorInsufficientVectorMemory, "Insufficient vector memory");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInsufficientVectorMemory : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInsufficientVectorMemory"; }


   CSCErrorInsufficientVectorMemory():CSCErrorException() {};


   CSCErrorInsufficientVectorMemory(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorTimingEdgeOutOfRangeException
//##Description
//##        The timing edge requested is out of the valid range.  There is a limited
//##        timing edges that the diamond platform provides.  This valid range is
//##        exceeded in a API, this exception will be thrown
//##        
//##Example:
//##
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                 int edgeNum;
//## 
//##                  CSCErrorTimingEdgeOutOfRangeException e("");
//##                  e.setFormattedMessage(e.getFormat(), edgeNum, MAXEDGE);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##        }
//##****************************************************************************

class CSCErrorTimingEdgeOutOfRangeException : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorTimingEdgeOutOfRangeException";}


    CSCErrorTimingEdgeOutOfRangeException(){}
    

    CSCErrorTimingEdgeOutOfRangeException(const std::string& message):CSCErrorException(message){}
   
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNotElementalSignal
//## Description
//##         This is RTOM exception. It is thrown when signal group is used as an elemental signal.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string signalName;
//## 
//##                  CSCErrorNotElementalSignal e("");
//##                  e.setFormattedMessage(e.getFormat(), signalName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorNotElementalSignal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNotElementalSignal"; }


   CSCErrorNotElementalSignal():CSCErrorException() {};


   CSCErrorNotElementalSignal(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalNotInSigMap
//## Description
//##         This is RTOM exception. It is thrown when signal map and STIL files are not in sync.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string signalName;
//## 
//##                  CSCErrorSignalNotInSigMap e("");
//##                  e.setFormattedMessage(e.getFormat(), signalName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSignalNotInSigMap : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSignalNotInSigMap"; }


   CSCErrorSignalNotInSigMap():CSCErrorException() {};


   CSCErrorSignalNotInSigMap(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalNotInSTIL
//## Description
//##         This is RTOM exception. It is thrown when signal map and STIL files are not in sync.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string signalName;
//## 
//##                  CSCErrorSignalNotInSTIL e("");
//##                  e.setFormattedMessage(e.getFormat(), signalName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSignalNotInSTIL : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSignalNotInSTIL"; }


   CSCErrorSignalNotInSTIL():CSCErrorException() {};


   CSCErrorSignalNotInSTIL(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSiteOutOfRangeException
//## Description
//##         This is RTOM exception. It is thrown when site number is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 uiSite;
//## 
//##                  CSCErrorSiteOutOfRangeException e("");
//##                  e.setFormattedMessage(e.getFormat(), uiSite, 0, MAXSITE);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSiteOutOfRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSiteOutOfRangeException"; }


   CSCErrorSiteOutOfRangeException():CSCErrorException() {};


   CSCErrorSiteOutOfRangeException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorChannelOutOfRangeException
//## Description
//##         This is RTOM exception. It is thrown when site number is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 uiSite;
//## 
//##                  CSCErrorChannelOutOfRangeException e("");
//##                  e.setFormattedMessage(e.getFormat(), uiSite, 0, MAXSITE);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorChannelOutOfRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorChannelOutOfRangeException"; }


   CSCErrorChannelOutOfRangeException():CSCErrorException() {};


   CSCErrorChannelOutOfRangeException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoLabelAtAddr
//## Description
//##         This is RTOM exception. It is thrown when specified address is 
//##         not associated with any label.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::VecMemAddr addr;
//## 
//##                  CSCErrorNoLabelAtAddr e("");
//##                  e.setFormattedMessage(e.getFormat(), addr);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorNoLabelAtAddr : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoLabelAtAddr"; }


   CSCErrorNoLabelAtAddr():CSCErrorException() {};


   CSCErrorNoLabelAtAddr(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoXrefAtAddr
//## Description
//##         This is RTOM exception. It is thrown when specified address is 
//##         not associated with any crossreference.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::VecMemAddr addr;
//## 
//##                  CSCErrorNoXrefAtAddr e("");
//##                  e.setFormattedMessage(e.getFormat(), addr);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorNoXrefAtAddr : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoXrefAtAddr"; }


   CSCErrorNoXrefAtAddr():CSCErrorException() {};


   CSCErrorNoXrefAtAddr(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoPatternAtAddr
//## Description
//##         This is RTOM exception. It is thrown when there is no patterns at the 
//##         specified address.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::VecMemAddr addr;
//## 
//##                  CSCErrorNoPatternAtAddr e("");
//##                  e.setFormattedMessage(e.getFormat(), addr);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorNoPatternAtAddr : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoPatternAtAddr"; }

   CSCErrorNoPatternAtAddr():CSCErrorException() {};

   CSCErrorNoPatternAtAddr(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoStopAfterAddr
//## Description
//##         This is RTOM exception. It is thrown when there is no stop after specifed address.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::VecMemAddr addr;
//## 
//##                  CSCErrorNoStopAfterAddr e("");
//##                  e.setFormattedMessage(e.getFormat(), addr);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorNoStopAfterAddr : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoStopAfterAddr"; }

   CSCErrorNoStopAfterAddr():CSCErrorException() {};

   CSCErrorNoStopAfterAddr(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidCycleCount
//## Description
//##         This is RTOM exception. It is thrown when the specified cycle count doesn't exist
//##         specified address.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::CycleCount cycle;
//## 
//##                  CSCErrorInvalidCycleCount e("");
//##                  e.setFormattedMessage(e.getFormat(), cycle);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidCycleCount : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidCycleCount"; }


   CSCErrorInvalidCycleCount():CSCErrorException() {};


   CSCErrorInvalidCycleCount(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidScanCellCount
//## Description
//##         This is RTOM exception. It is thrown when number of scan cells exceeds scan length
//##         specified address.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 uiScanLength;
//## 
//##                  CSCErrorInvalidScanCellCount e("");
//##                  e.setFormattedMessage(e.getFormat(), uiScanLength);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidScanCellCount : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidScanCellCount"; }


   CSCErrorInvalidScanCellCount():CSCErrorException() {};


   CSCErrorInvalidScanCellCount(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLoopCreation
//## Description
//##         This is RTOM exception. It is thrown when user attempts to create a loop.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 address;
//## 
//##                  CSCErrorLoopCreation e("");
//##                  e.setFormattedMessage(e.getFormat(), address);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorLoopCreation : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorLoopCreation"; }

   CSCErrorLoopCreation():CSCErrorException() {};

   CSCErrorLoopCreation(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSiteCountOutOfRangeException
//## Description
//##         This is RTOM exception. It is thrown when site count is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 uiSiteCount;
//## 
//##                  CSCErrorSiteCountOutOfRangeException e("");
//##                  e.setFormattedMessage(e.getFormat(), uiSiteCount, 0, MAXSITE);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSiteCountOutOfRangeException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSiteCountOutOfRangeException"; }


   CSCErrorSiteCountOutOfRangeException():CSCErrorException() {};


   CSCErrorSiteCountOutOfRangeException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownResourceID
//## Description
//##         This is RTOM exception. It is thrown when specified resource ID doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 resID;
//## 
//##                  CSCErrorUnknownResourceID e("");
//##                  e.setFormattedMessage(e.getFormat(), resID);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownResourceID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownResourceID"; }


   CSCErrorUnknownResourceID():CSCErrorException() {};


   CSCErrorUnknownResourceID(const std::string message):CSCErrorException(message) {};
};

#ifdef CODEMAN
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownResourceInSigMap
//## Description
//##         This is RTOM exception. It is thrown when specified resource doesn't exist.
//## ********************************************************************

class CSCErrorUnknownResourceInSigMap : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownResourceInSigMap"; }


   CSCErrorUnknownResourceInSigMap():CSCErrorException() {};


   CSCErrorUnknownResourceInSigMap(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidResource
//## Description
//##         This is RTOM exception. It is thrown when specified resource is an empty string.
//## ********************************************************************

class CSCErrorInvalidResource : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidResource"; }


   CSCErrorInvalidResource():CSCErrorException() {};


   CSCErrorInvalidResource(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidSignal
//## Description
//##         This is RTOM exception. It is thrown when specified signal is an empty string.
//## ********************************************************************

class CSCErrorInvalidSignal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidSignal"; }


   CSCErrorInvalidSignal():CSCErrorException() {};


   CSCErrorInvalidSignal(const std::string message):CSCErrorException(message) {};
};
#endif

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownResource
//## Description
//##         This is RTOM exception. It is thrown when specified resource doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string resName;
//## 
//##                  CSCErrorUnknownResource e("");
//##                  e.setFormattedMessage(e.getFormat(), resName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownResource : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownResource"; }


   CSCErrorUnknownResource():CSCErrorException() {};


   CSCErrorUnknownResource(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownSignalID
//## Description
//##         This is RTOM exception. It is thrown when specified signal ID doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 sigID;
//## 
//##                  CSCErrorUnknownSignalID e("");
//##                  e.setFormattedMessage(e.getFormat(), sigID);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownSignalID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownSignalID"; }


   CSCErrorUnknownSignalID():CSCErrorException() {};


   CSCErrorUnknownSignalID(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownLabel
//## Description
//##         This is RTOM exception. It is thrown when specified label doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string labelName;
//## 
//##                  CSCErrorUnknownLabel e("");
//##                  e.setFormattedMessage(e.getFormat(), labelName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownLabel : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownLabel"; }


   CSCErrorUnknownLabel():CSCErrorException() {};


   CSCErrorUnknownLabel(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownXref
//## Description
//##         This is RTOM exception. It is thrown when specified crossreference doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string xrefName;
//## 
//##                  CSCErrorUnknownXref e("");
//##                  e.setFormattedMessage(e.getFormat(), xrefName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownXref : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownXref"; }


   CSCErrorUnknownXref():CSCErrorException() {};


   CSCErrorUnknownXref(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownScanSignal
//## Description
//##         This is RTOM exception. It is thrown when specified scan signal name doesn't exist.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string scanSignalName;
//## 
//##                  CSCErrorUnknownScanSignal e("");
//##                  e.setFormattedMessage(e.getFormat(), scanSignalName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownScanSignal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownScanSignal"; }


   CSCErrorUnknownScanSignal():CSCErrorException() {};


   CSCErrorUnknownScanSignal(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoScanAtAddress
//## Description
//##         This is RTOM exception. It is thrown when scan pattern memory
//##         APIs are called on addresses with no associated scan.
//## ********************************************************************
class CSCErrorNoScanAtAddress : public CSCErrorException
{
public:
	std::string getClassName() { return "CSCErrorNoScanAtAddress"; }
	CSCErrorNoScanAtAddress():CSCErrorException() {}
	CSCErrorNoScanAtAddress(const std::string message)
	  : CSCErrorException(message) {}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoDSMAtAddress
//## Description
//##         This is RTOM exception. It is thrown when scan pattern memory
//##         APIs are called on addresses with no associated scan.
//## ********************************************************************
class CSCErrorNoDSMAtAddress : public CSCErrorException
{
public:
	std::string getClassName() { return "CSCErrorNoDSMAtAddress"; }
	CSCErrorNoDSMAtAddress():CSCErrorException() {}
	CSCErrorNoDSMAtAddress(const std::string message)
	  : CSCErrorException(message) {}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidScanLength
//## Description
//##         This is RTOM exception. It is thrown when scan pattern memory
//##         set API when the data does not match the length of the scan
//##         chain.
//## ********************************************************************
class CSCErrorInvalidScanLength : public CSCErrorException
{
public:
	std::string getClassName() { return "CSCErrorInvalidScanLength"; }
	CSCErrorInvalidScanLength():CSCErrorException() {}
	CSCErrorInvalidScanLength(const std::string message)
	  : CSCErrorException(message) {}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownPatternName
//## Description
//##         This is RTOM exception. It is thrown when specified pattern name 
//##         is not found in the job file.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patName;
//## 
//##                  CSCErrorUnknownPatternName e("");
//##                  e.setFormattedMessage(e.getFormat(), patName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorUnknownPatternName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorUnknownPatternName"; }


   CSCErrorUnknownPatternName():CSCErrorException() {};


   CSCErrorUnknownPatternName(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateResource
//## Description
//##         This is RTOM exception. It is thrown when specified resource is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string resName;
//## 
//##                  CSCErrorDuplicateResource e("");
//##                  e.setFormattedMessage(e.getFormat(), resName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateResource : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateResource"; }


   CSCErrorDuplicateResource():CSCErrorException() {};


   CSCErrorDuplicateResource(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateResourceID
//## Description
//##         This is RTOM exception. It is thrown when specified resource ID is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 resID;
//## 
//##                  CSCErrorDuplicateResourceID e("");
//##                  e.setFormattedMessage(e.getFormat(), resID);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateResourceID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateResourceID"; }


   CSCErrorDuplicateResourceID():CSCErrorException() {};


   CSCErrorDuplicateResourceID(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateSignalID
//## Description
//##         This is RTOM exception. It is thrown when specified signal ID is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 sigID;
//## 
//##                  CSCErrorDuplicateSignalID e("");
//##                  e.setFormattedMessage(e.getFormat(), sigID);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateSignalID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateSignalID"; }


   CSCErrorDuplicateSignalID():CSCErrorException() {};


   CSCErrorDuplicateSignalID(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicatePattern
//## Description
//##         This is RTOM exception. It is thrown when specified pattern name is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string patName;
//## 
//##                  CSCErrorDuplicatePattern e("");
//##                  e.setFormattedMessage(e.getFormat(), patName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicatePattern : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicatePattern"; }


   CSCErrorDuplicatePattern():CSCErrorException() {};


   CSCErrorDuplicatePattern(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateInstrument
//## Description
//##         This is RTOM exception. It is thrown when specified instrument type name is already used.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string typeName;
//## 
//##                  CSCErrorDuplicateInstrument e("");
//##                  e.setFormattedMessage(e.getFormat(), typeName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateInstrument : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateInstrument"; }


   CSCErrorDuplicateInstrument():CSCErrorException() {};


   CSCErrorDuplicateInstrument(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateInstrumentID
//## Description
//##         This is RTOM exception. It is thrown when specified instrument type ID is already used.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 id;
//## 
//##                  CSCErrorDuplicateInstrumentID e("");
//##                  e.setFormattedMessage(e.getFormat(), id);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateInstrumentID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateInstrumentID"; }


   CSCErrorDuplicateInstrumentID():CSCErrorException() {};


   CSCErrorDuplicateInstrumentID(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateSite
//## Description
//##         This is RTOM exception. It is thrown when specified site is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 site;
//## 
//##                  CSCErrorDuplicateSite e("");
//##                  e.setFormattedMessage(e.getFormat(), site);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorDuplicateSite : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateSite"; }


   CSCErrorDuplicateSite():CSCErrorException() {};


   CSCErrorDuplicateSite(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateVersion
//## Description
//##         This is RTOM exception. It is thrown when specified version is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 version;
//##                  string sInstrType;
//## 
//##                  CSCErrorDuplicateVersion e("");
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

class CSCErrorDuplicateVersion : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDuplicateVersion"; }


   CSCErrorDuplicateVersion():CSCErrorException() {};


   CSCErrorDuplicateVersion(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalMismatch
//## Description
//##         This is RTOM exception. It is thrown when signals specified in a 
//##         pattern differs from signals specified in another pattern.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string sPat, sSignal;
//## 
//##                  CSCErrorSignalMismatch e("");
//##                  e.setFormattedMessage(e.getFormat(), sPat.c_str(), sSignal.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSignalMismatch : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSignalMismatch"; }


   CSCErrorSignalMismatch():CSCErrorException() {};


   CSCErrorSignalMismatch(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalCountMismatch
//## Description
//##         This is RTOM exception. It is thrown when number of signals specified in a 
//##         pattern differs from number of signals specified in another pattern.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string sPat;
//## 
//##                  CSCErrorSignalCountMismatch e("");
//##                  e.setFormattedMessage(e.getFormat(), sPat.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSignalCountMismatch : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSignalCountMismatch"; }


   CSCErrorSignalCountMismatch():CSCErrorException() {};


   CSCErrorSignalCountMismatch(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorGroupIsEmpty
//## Description
//##         This is RTOM exception. It is thrown when a signal group is empty.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string sSigGroup;
//## 
//##                  CSCErrorGroupIsEmpty e("");
//##                  e.setFormattedMessage(e.getFormat(), sSigGroup.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorGroupIsEmpty : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorGroupIsEmpty"; }


   CSCErrorGroupIsEmpty():CSCErrorException() {};


   CSCErrorGroupIsEmpty(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalNameNotFoundInVector
//## Description
//##         This is RTOM exception. It is thrown when a signal name is not 
//##         found in the vector position list.  Which means the signal name
//##         is not used in defining the vector
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string sSignalName;
//## 
//##                  CSCErrorSignalNameNotFoundInVector e("");
//##                  e.setFormattedMessage(e.getFormat(), sSignalName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorSignalNameNotFoundInVector : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorSignalNameNotFoundInVector"; }


   CSCErrorSignalNameNotFoundInVector():CSCErrorException() {};


   CSCErrorSignalNameNotFoundInVector(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorVectorPositionOutOfRange
//## Description
//##         This is RTOM exception. It is thrown when a vector position is 
//##         outside of the valid vector position, for example, if a position
//##         of 100 is given for a vector width of 64 signals
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  unsigned long position;
//##                  unsigned long begin = 0;
//##                  unsigned long end;
//## 
//##                  CSCErrorVectorPositionOutOfRange e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        position, begin, end);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorVectorPositionOutOfRange : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorVectorPositionOutOfRange"; }


   CSCErrorVectorPositionOutOfRange():CSCErrorException() {};


   CSCErrorVectorPositionOutOfRange(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorWFTNameOutOfSynch
//## Description
//##         This is RTOM exception. It is thrown during run time when user 
//##         request an update of timing values for a wft that is not in
//##         the compiled image
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string timingName;
//##                  std::string WFTName;
//## 
//##                  CSCErrorWFTNameOutOfSynch e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        WFTName, timingName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorWFTNameOutOfSynch : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorWFTNameOutOfSynch"; }


   CSCErrorWFTNameOutOfSynch():CSCErrorException() {};


   CSCErrorWFTNameOutOfSynch(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class   CSCErrorFormatNotRecognized
//##         
//## Description
//##         This is RTOM exception. It is thrown when a format offset 
//##         that is encountered that is not used in the compilation
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  unsigned char format
//## 
//##                  CSCErrorFormatNotRecognized e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        format);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorFormatNotRecognized : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorFormatNotRecognized"; }


   CSCErrorFormatNotRecognized():CSCErrorException() {};


   CSCErrorFormatNotRecognized(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class   CSCErrorFormatNameNotRecognized
//##         
//## Description
//##         This is RTOM exception. It is thrown when a format name 
//##         that is encountered that is not used in the compilation
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string format
//## 
//##                  CSCErrorFormatNameNotRecognized e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        format.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorFormatNameNotRecognized : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorFormatNameNotRecognized"; }


   CSCErrorFormatNameNotRecognized():CSCErrorException() {};


   CSCErrorFormatNameNotRecognized(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class   CSCErrorWFTNameNotUnique
//##         
//## Description
//##         This is RTOM exception. It is thrown when the same wft name 
//##         appears in different stil files in the same job
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string wftName;
//##                  string thisSTILFile;
//##                  string anotherSTILFile;
//## 
//##                  CSCErrorWFTNameNotUnique e("");
//##                  e.setFormattedMessage(e.getFormat(), wftName.c_str(),
//##                                        thisSTILFile.c_str(), anotherSTILFile.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorWFTNameNotUnique : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorWFTNameNotUnique"; }


   CSCErrorWFTNameNotUnique():CSCErrorException() {};


   CSCErrorWFTNameNotUnique(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class   CSCErrorOrphanedWFTContradicting
//##         
//## Description
//##   This is RTOM exception. It is thrown when a WFT not used in 
//##   the vector file.  During the link timing, it cannot be merged with 
//##   other WFTs as its content is different from another WFT with the 
//##   same name
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string wftName;
//## 
//##                  CSCErrorOrphanedWFTContradicting e("");
//##                  e.setFormattedMessage(e.getFormat(), wftName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorOrphanedWFTContradicting : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorOrphanedWFTContradicting"; }


  CSCErrorOrphanedWFTContradicting():CSCErrorException() {};


  CSCErrorOrphanedWFTContradicting(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class   CSCErrorEdgePlacementExceed4Period
//##         
//## Description
//##         This is RTOM exception. It is thrown when the edge placement  
//##         value exceeds 4 X period value, which is illegal for DPIN96
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  csc::UINT32 EdgePlacement;
//##                  csc::UINT32 period;
//## 
//##                  CSCErrorEdgePlacementExceed4Period e("");
//##                  e.setFormattedMessage(e.getFormat(), EdgePlacement,
//##                                        period);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorEdgePlacementExceed4Period : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorEdgePlacementExceed4Period"; }


   CSCErrorEdgePlacementExceed4Period():CSCErrorException() {};


   CSCErrorEdgePlacementExceed4Period(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorOmniEdgePlacementOutOfSynch
//## Description
//##         This is an instrument exception. It is thrown when the 
//##         input list of edge placement value is not a multiple of 
//##         4, one for each of the omni edges
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string functionName;
//## 
//##                  CSCErrorOmniEdgePlacementOutOfSynch e("");
//##                  e.setFormattedMessage(e.getFormat(), functionName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorOmniEdgePlacementOutOfSynch : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorOmniEdgePlacementOutOfSynch"; }


   CSCErrorOmniEdgePlacementOutOfSynch():CSCErrorException() {};


   CSCErrorOmniEdgePlacementOutOfSynch(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidEdgePlacementValue
//## Description
//##         This exception is thrown when the input timing edge placement 
//##         value is way out of limit
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int MIN;
//##                  int MAX;
//##                  double valueInSeconds;
//## 
//##                  CSCErrorInvalidEdgePlacementValue e("");
//##                  e.setFormattedMessage(e.getFormat(), MIN, MAX, valueInSeconds);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************

class CSCErrorInvalidEdgePlacementValue : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorInvalidEdgePlacementValue"; }


   CSCErrorInvalidEdgePlacementValue():CSCErrorException() {};


   CSCErrorInvalidEdgePlacementValue(const std::string message):CSCErrorException(message) {};
}; 

//Patter editor exceptions
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoMatchingWFC
//## Description
//##         This exception is thrown when there is no wfc that matches the
//##         format and vector bit image read from the hardware         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  THROW(CSCErrorNoMatchingWFC, "");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorNoMatchingWFC : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorNoMatchingWFC"; }

   CSCErrorNoMatchingWFC():CSCErrorException() {};

   CSCErrorNoMatchingWFC(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorWFCNotDefined
//## Description
//##         This exception is thrown when user trying to set a wfc
//##         at a vector memory address for a signal. and the format for
//##         the wfc is not defined for the signal under the spefified 
//##         timing and WFT blocks 
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                char wfc;
//##                string signalName, timingName, WFTName;
//##                  CSCErrorWFCNotDefined e("");
//##                  e.setFormattedMessage(e.getFormat(), wfc, signalName, 
//##                                        timingName, WFTName);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorWFCNotDefined : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorWFCNotDefined"; }

   CSCErrorWFCNotDefined():CSCErrorException() {};

   CSCErrorWFCNotDefined(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorWFCChangeNotAllowed
//## Description
//##         This exception is thrown when user trying to set a wfc
//##         at a vector memory address for a signal. and the format for
//##         the wfc is not compatible with the hardware image 
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                unsigned long vmemAddress;
//##                string signalName, allowableWFCs;
//##                  CSCErrorWFCChangeNotAllowed e("");
//##                  e.setFormattedMessage(e.getFormat(), vmemAddress, 
//##                                        signalName, allowableWFCs);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorWFCChangeNotAllowed : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorWFCChangeNotAllowed"; }

   CSCErrorWFCChangeNotAllowed():CSCErrorException() {};

   CSCErrorWFCChangeNotAllowed(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidEdgePlacementValue
//## Description
//##         This exception is thrown when the input timing edge placement 
//##         value is way out of limit
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int MIN;
//##                  int MAX;
//##                  double valueInSeconds;
//## 
//##                  CSCErrorInvalidEdgePlacementValue e("");
//##                  e.setFormattedMessage(e.getFormat(), MIN, MAX, valueInSeconds);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorInvalidLabelFormat : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorInvalidLabelFormat"; }

     CSCErrorInvalidLabelFormat():CSCErrorException() {};
     
     CSCErrorInvalidLabelFormat(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDCMSegmentOrder
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM()->add() API 
//##    with wrong label address sequence.
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                char wfc;
//##                string startLabel, endLabel;
//##                int segmentID
//##                CSCErrorDCMSegmentOrder e("");
//##                e.setFormattedMessage(e.getFormat(), segmentID, startLabel, endLabel );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMSegmentOrder : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMSegmentOrder"; }

   CSCErrorDCMSegmentOrder():CSCErrorException() {};

   CSCErrorDCMSegmentOrder(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class  CSCErrorDCMOverlapSegFound
//##         
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM()->add() API 
//##    with overlap segment.
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                char wfc;
//##                string startLabel0, endLabel0, startLabel1, endLabel1;
//##                int segmentID0, segmentID1;
//##                CSCErrorDCMOverlapSegFound e("");
//##                e.setFormattedMessage(e.getFormat(), segmentID0, startLabel0.c_str(), endLabel0.c_tr(),
//##                                                     segmentID1, startLabel1.c_str(), endLabel1.c_str() ); );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMOverlapSegFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMOverlapSegFound"; }

   CSCErrorDCMOverlapSegFound():CSCErrorException() {};

   CSCErrorDCMOverlapSegFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class  CSCErrorDCMNestedSegmentFound
//##         
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM()->add() API 
//##    with nested segment
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                char wfc;
//##                string startLabel0, endLabel0, startLabel1, endLabel1;
//##                int segmentID0, segmentID1;
//##                CSCErrorDCMNestedSegmentFound e("");
//##                e.setFormattedMessage(e.getFormat(), segmentID0, startLabel0.c_str(), endLabel0.c_tr(),
//##                                                     segmentID1, startLabel1.c_str(), endLabel1.c_str() ); );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMNestedSegmentFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMNestedSegmentFound"; }

   CSCErrorDCMNestedSegmentFound():CSCErrorException() {};

   CSCErrorDCMNestedSegmentFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class CSCErrorDCMDuplicatedStartLabelFound
//##         
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM()->add() API 
//##    with duplicated start label
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string startLabel;
//##                int segmentID0, segmentID1;
//##                CSCErrorDCMDuplicatedStartLabelFound e("");
//##                e.setFormattedMessage(e.getFormat(), startLabel.c_str(), segmentID0, segmentID1);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMDuplicatedStartLabelFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMDuplicatedStartLabelFound"; }

   CSCErrorDCMDuplicatedStartLabelFound():CSCErrorException() {};

   CSCErrorDCMDuplicatedStartLabelFound(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class CSCErrorDCMDuplicatedEnbLabelFound
//##         
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM()->add() API 
//##    with duplicated end label
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string endLabel;
//##                int segmentID0, segmentID1;
//##                CSCErrorDCMDuplicatedEndLabelFound e("");
//##                e.setFormattedMessage(e.getFormat(), endLabel.c_str(), segmentID0, segmentID1);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMDuplicatedEndLabelFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMDuplicatedEndLabelFound"; }

   CSCErrorDCMDuplicatedEndLabelFound():CSCErrorException() {};

   CSCErrorDCMDuplicatedEndLabelFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class CSCErrorDCMCaptureSignalInvalid
//##
//## Description
//##         This exception is thrown when user trying to use hardware DCM
//## with a signal name cross two memory controllers
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string sigName
//##                CSCErrorDCMCaptureSignalInvliad e("");
//##                e.setFormattedMessage(e.getFormat(), sigName.c_str() );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//##
//## ********************************************************************
class CSCErrorDCMCaptureSignalInvalid : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMCaptureSignalInvalid"; }

   CSCErrorDCMCaptureSignalInvalid():CSCErrorException() {};

   CSCErrorDCMCaptureSignalInvalid(const std::string message):CSCErrorException(message) {};
};


//##Documentation
//## *********************************************************************
//## class CSCErrorDCMCframeSignalInvalid
//##
//## Description
//##         This exception is thrown when user trying to use hardware DCM
//## and a signal and a frame signal are in different memory controllers
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string sigName
//##                CSCErrorDCMCframeSignalInvalid e("");
//##                e.setFormattedMessage(e.getFormat(), sigName.c_str() );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//##
//## ********************************************************************
class CSCErrorDCMCframeSignalInvalid : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMCframeSignalInvalid"; }

   CSCErrorDCMCframeSignalInvalid():CSCErrorException() {};

   CSCErrorDCMCframeSignalInvalid(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class CSCErrorDCMCaptureSignalExceed
//##
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM->getCaptureData()
//## with a signal name excees 32 channels
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string sigName
//##                CSCErrorDCMCaptureSignalExceed e("");
//##                e.setFormattedMessage(e.getFormat(), sigName.c_str() );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMCaptureSignalExceed : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMCaptureSignalExceed"; }

   CSCErrorDCMCaptureSignalExceed():CSCErrorException() {};

   CSCErrorDCMCaptureSignalExceed(const std::string message):CSCErrorException(message) {};
};



//##Documentation
//## *********************************************************************
//## class CSCErrorCaptureSetNotFound
//##         
//## Description
//##         This exception is thrown when user trying to call cscTester->DCM->getCaptureData()
//## with not capture set name no found
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                string captureSetName
//##                CSCErrorCaptureSetNotFound e("");
//##                e.setFormattedMessage(e.getFormat(), captureSetName.c_str() );
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                    CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                    msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorCaptureSetNotFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorCaptureSetNotFound"; }

   CSCErrorCaptureSetNotFound():CSCErrorException() {};

   CSCErrorCaptureSetNotFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorUnknownDiamondFormat
//## Description
//##         This exception is thrown when a format is generated which is
//##         not part of the omni formats used by the diamond software
//##         might want to check the format value again the valid ones
//##         recorded in the CSCOmniFormatIndexMap class as well as the
//##         ones initialized in init_fmt_logic_ram function in the 
//##         services layer
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int format;
//##                                     
//##                  CSCErrorUnknownDiamondFormat e("");
//##                  e.setFormattedMessage(e.getFormat(), format);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorUnknownDiamondFormat : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorUnknownDiamondFormat"; }

     CSCErrorUnknownDiamondFormat():CSCErrorException() {};
     
     CSCErrorUnknownDiamondFormat(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLinkTimeIncompatibleFormatLogic
//## Description
//##         This exception is thrown when the a format definition
//##         of a compiled stil file differs from another compiled
//##         stil file during linking.  The 2 stil files might have
//##         been compiled under different software versions but
//##         are linked together in one job file
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int format;
//##                  string incomingSTIL;
//##                  string thisSTIL;
//##                                     
//##                  CSCErrorLinkTimeIncompatibleFormatLogic e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        format, 
//##                                        incomingSTIL.c_str(),
//##                                        thisSTIL.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorLinkTimeIncompatibleFormatLogic : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorLinkTimeIncompatibleFormatLogic"; }

     CSCErrorLinkTimeIncompatibleFormatLogic():CSCErrorException() {};
     
     CSCErrorLinkTimeIncompatibleFormatLogic(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorLoadTimeIncompatibleFormatLogic
//## Description
//##         This exception is thrown when the a format definition
//##         of a linked job file image is differt from the format
//##         definition in the runtime environment.  THe linked image
//##         may have been produced by different software versions
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  int format;
//##                                     
//##                  CSCErrorLoadTimeIncompatibleFormatLogic e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        format);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorLoadTimeIncompatibleFormatLogic : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorLoadTimeIncompatibleFormatLogic"; }

     CSCErrorLoadTimeIncompatibleFormatLogic():CSCErrorException() {};
     
     CSCErrorLoadTimeIncompatibleFormatLogic(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorConflictingTimingBlock
//## Description
//##         This exception is thrown when the 2 STIL files have Timing
//##         blocks that have the same name but different content
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  
//##                  string file1;
//##                  string file2
//##                  string timingName;
//##                  CSCErrorConflictingTimingBlock e("");
//##                  e.setFormattedMessage(e.getFormat(), 
//##                                        file1.c_str(), file2.c_str(), 
//##                                        timingName.c_str());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//##        
//## 
//## ********************************************************************
class CSCErrorConflictingTimingBlock : public CSCErrorException
{
 public:
    
  std::string getClassName() { return "CSCErrorConflictingTimingBlock"; }
  
  CSCErrorConflictingTimingBlock():CSCErrorException() {};
  
  CSCErrorConflictingTimingBlock(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateLabel
//## Description
//##         This is the STIL compiler exception. It is thrown when label name is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string labelName;
//## 
//##                  CSCErrorDuplicateLabel e("");
//##                  e.setFormattedMessage(e.getFormat(), labelName.c_set());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3FCBE2D5018B
class CSCErrorDuplicateLabel : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   //##ModelId=3FCBE2D90138
   std::string getClassName() { return "CSCErrorDuplicateLabel"; }

   //##ModelId=3FCBE2D90141
   CSCErrorDuplicateLabel():CSCErrorException() {};

   //##ModelId=3FCBE2D90142
   CSCErrorDuplicateLabel(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDuplicateXRef
//## Description
//##         This is the STIL compiler exception. It is thrown when cross-reference name is already defined.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string xrefName;
//## 
//##                  CSCErrorDuplicateXRef e("");
//##                  e.setFormattedMessage(e.getFormat(), xrefName.c_set());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDuplicateXRef : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDuplicateXRef"; }

   CSCErrorDuplicateXRef():CSCErrorException() {};

   CSCErrorDuplicateXRef(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##***************************************************************************
//## class  CSCWarningEventNotEffective
//##        
//##Description
//##        This warning is outputed when user issues an API command to 
//##        move the timing edge placement on a WFC event that is not
//##        translated to an actual timing edge in the hardware
//##        
//##Example:
//##        void setTime(){
//##            unsigned long eventNum;
//##            std::string event;
//##            if(event not translated to an edge){
//##                CSCWarningEventNotEffective e("");
//##                e.setFormattedMessage(e.getFormat(), eventNum, 
//##                                      event.c_str());
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage().c_str());
//##            }
//##        }
//##****************************************************************************


class CSCWarningEventNotEffective : public CSCWarningException{
public:
  

    std::string getClassName(){return "CSCWarningEventNotEffective";}


    CSCWarningEventNotEffective(){}
    

    CSCWarningEventNotEffective(const std::string& message):CSCWarningException(message){}
    
    //virtual ~CSCWarningObjectAlreadyExistException() throw();
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorXRefInvalid
//## Description
//##         This is the STIL compiler exception. It is thrown when cross-reference number is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  UINT32 xrefNo;
//## 
//##                  CSCErrorXRefInvalid e("");
//##                  e.setFormattedMessage(e.getFormat(), xrefNo);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorXRefInvalid : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorXRefInvalid"; }

   CSCErrorXRefInvalid():CSCErrorException() {};

   CSCErrorXRefInvalid(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##***************************************************************************
//## class  CSCWarningWFTNameNotUnique
//##        
//##Description
//##        This warning is outputed during link time when a WFT in 2 different
//##        stil file has the same name but also the same content.  They will be
//##        merged into 1 hardware time set.  This means that during run time,
//##        they will be treated as one WFT entity
//##        
//##Example:
//##        void setTime(){
//##            string wftName;
//##            string stilFile1;
//##            string stilFile2;
//##           
//##            CSCWarningWFTNameNotUnique e("");
//##            e.setFormattedMessage(e.getFormat(), wftName.c_str(), 
//##                                  stilFile1.c_str(), stilFile2.c_str());
//##            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##            msg->output(csc::Error_T, e.getMessage().c_str());
//##           
//##        }
//##****************************************************************************


class CSCWarningWFTNameNotUnique : public CSCWarningException{
public:
  

    std::string getClassName(){return "CSCWarningWFTNameNotUnique";}


    CSCWarningWFTNameNotUnique(){}
    

    CSCWarningWFTNameNotUnique(const std::string& message):CSCWarningException(message){}
    
    //virtual ~CSCWarningObjectAlreadyExistException() throw();
};

//##Documentation
//##***************************************************************************
//## class  CSCWarningLinkingHighVoltageSignals
//##        
//##Description
//##        This warning is outputed during link time when a signal in at least 2
//##        stil files has differnt definition for High Voltage flag
//##        
//##Example:
//##        void setTime(){
//##            string signalName;
//##           
//##            CSCWarningLinkingHighVoltageSignals e("");
//##            e.setFormattedMessage(e.getFormat(), signalName.c_str());
//##            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##            msg->output(csc::Error_T, e.getMessage().c_str());
//##           
//##        }
//##****************************************************************************


class CSCWarningLinkingHighVoltageSignals : public CSCWarningException{
public:
  

    std::string getClassName(){return "CSCWarningLinkingHighVoltageSignals";}


    CSCWarningLinkingHighVoltageSignals(){}
    

    CSCWarningLinkingHighVoltageSignals(const std::string& message):CSCWarningException(message){}
    
};

//
// **************************************************************************
// class  CSCWarningSeqTimeOut
//
// Description
//      This warning is for sequencer time out. System has the default timeout.
//      This tells the user the sequencer stop abnormal.
//
// Example:
//        void user_main(){
//            CSCWarningSeqTimeOut e;
//            e.setFormattedMessage(e.getFormat(), 30);
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//
//        }
// *************************************************************************

class CSCWarningSeqTimeOut : public CSCWarningException{
public:

	std::string getClassName(){return "CSCWarningSeqTimeOut"; }

	CSCWarningSeqTimeOut() {}

	CSCWarningSeqTimeOut(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
// class  CSCWarningSearchInvalidiFirstPassFail
//
// Description
//      This warning is for search pre-condition checking. It can be 
//      either the first cell does not match the firstPassFail condtion,
//
// Example:
//        void user_main(){
//            CSCWarningSearchInvalidiFirstPassFail e;
//            e.setFormattedMessage(e.getFormat(), "PASS", "FAIL");
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//
//        }
// *************************************************************************

class CSCWarningSearchInvalidFirstPassFail : public CSCWarningException{
public:

	std::string getClassName(){return "CSCWarningSearchInvalidFirstPassFail"; }

	CSCWarningSearchInvalidFirstPassFail() {}

	CSCWarningSearchInvalidFirstPassFail(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
// class  CSCWarningSearchFirstLastSameResult
// 
// Description
//      This warning is for search pre-condition checking. It can be
//      either the first cell does not match the firstPassFail condtion,
// 
// Example:
//      void user_main(){
//           CSCWarningSearchFirstLastSameResult e;
//           e.setFormattedMessage(e.getFormat(), PASS);
//           CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//           msg->output(csc::Error_T, e.getMessage().c_str());
//
//       }
// // *************************************************************************

class CSCWarningSearchFirstLastSameResult : public CSCWarningException{
public:

	std::string getClassName(){return "CSCWarningSearchFirstLastSameResult"; }

	CSCWarningSearchFirstLastSameResult() {}

	CSCWarningSearchFirstLastSameResult(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class  CSCWarningSearchNotFound
// 
//  Description
//       This warning is for search can not found. Even the two boundary
// conditions are meet, but the run status is changing, can not find the result.
//  Example:
//       void user_main(){
//            CSCWarningSearchNotFound e;
//            e.setFormattedMessage(e.getFormat(), "PASS" );
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningSearchNotFound : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningSearchNotFound"; }

    CSCWarningSearchNotFound() {}

    CSCWarningSearchNotFound(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class CSCWarningOrphanedWFTDuringCompilation 
// 
//  Description
//  This warning is issued when a WFT is defined in the timing block of 
//  a STIL file but is not used in the vector portion of the file.  This 
//  detection happens in compilation time
//
//  Example:
//       void foo(){
//            string WFTName;
//            string fileName;
//            CSCWarningOrphanedWFTDuringCompilation e;
//            e.setFormattedMessage(e.getFormat(), 
//                                  WFTName.c_str(), 
//                                  fileName.c_str());
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningOrphanedWFTDuringCompilation : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningOrphanedWFTDuringCompilation"; }
   

    CSCWarningOrphanedWFTDuringCompilation() {}
   

    CSCWarningOrphanedWFTDuringCompilation(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class  CSCWarningAccessOrphanedWFTDuringRuntime
// 
//  Description
//  This warning is issued when a WFT is defined in the timing block of 
//  a STIL file but is not used in the vector portion of the file.  This 
//  detection happens when the user try to access this WFT during runtime
//
//  Example:
//       void foo(){
//            string TimingName;
//            string WFTName;
//            string funcName;
//            CSCWarningAccessOrphanedWFTDuringRuntime e;
//            e.setFormattedMessage(e.getFormat(), 
//                                  TimingName.c_str(), 
//                                  funcName.c_str(),
//                                  WFTName.c_str());
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningAccessOrphanedWFTDuringRuntime : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningAccessOrphanedWFTDuringRuntime"; }
   

    CSCWarningAccessOrphanedWFTDuringRuntime() {}
   

    CSCWarningAccessOrphanedWFTDuringRuntime(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class  CSCWarningOrphanedWFTDuringLinkage
// 
//  Description
//  This warning is issued when a WFT is defined in a timing block of 
//  a STIL file listed in a job but is not used in the any of the vectors in
//  the job file.  
//  This detection happens in link time.
//
//  Example:
//       void foo(){
//            string WFTName;
//            string jobFileName;
//            CSCWarningOrphanedWFTDuringLinkage e;
//            e.setFormattedMessage(e.getFormat(), 
//                                  WFTName.c_str(), 
//                                  jobFileName.c_str());
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningOrphanedWFTDuringLinkage : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningOrphanedWFTDuringLinkage"; }
   

    CSCWarningOrphanedWFTDuringLinkage() {}
   

    CSCWarningOrphanedWFTDuringLinkage(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class  CSCWarningCompatibleTimingNotMerged
// 
//  Description
//  This warning is issued when 2 timing blocks are used in different  
//  pattern exec blocks but on the same pattern.  The usage for this is that
//  the timing can be switched during run time.  But they have different
//  tset value which means they cannot be used on the same pattern
//
//  Example:
//       void foo(){
//            string timing1;
//            string timing2;
//            CSCWarningCompatibleTimingNotMerged e;
//            e.setFormattedMessage(e.getFormat(), 
//                                  timing1.c_str(), 
//                                  timing2.c_str());
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningCompatibleTimingNotMerged : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningCompatibleTimingNotMerged"; }
   

    CSCWarningCompatibleTimingNotMerged() {}
   

    CSCWarningCompatibleTimingNotMerged(const std::string& message):CSCWarningException(message){}
};

// **************************************************************************
//  class  CSCWarningRemoveLabel
// 
//  Description
//
//  Example:
//       void foo(){
//            string labelName;
//            CSCWarningRemoveLabel e;
//            e.setFormattedMessage(e.getFormat(),   
//                                  labelName.c_str()
//            CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//            msg->output(csc::Error_T, e.getMessage().c_str());
//        }
//  *************************************************************************

class CSCWarningRemoveLabel : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningRemoveLabel"; }
   

    CSCWarningRemoveLabel() {}
   

    CSCWarningRemoveLabel(const std::string& message):CSCWarningException(message){}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalGroupingInvalid
//## Description
//##         This exception is thrown when the a signal group
//##         contains signal that can not be combined
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sSig1, Sig2, sSigGroup
//##                  int chan1, chan2;
//##                                     
//##                  CSCErrorSignalGroupingInvalid e("");
//##                  e.setFormattedMessage(e.getFormat(), sSigGroup.c_str(), 
//##                    sSig1.c_str(), chan1, sSig1.c_str(), chan2);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorSignalGroupingInvalid : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorSignalGroupingInvalid"; }

     CSCErrorSignalGroupingInvalid():CSCErrorException() {};
     
     CSCErrorSignalGroupingInvalid(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorStartAddressIsNotSet
//## Description
//##        This is RTOM exception. It is thrown when Seq()->start() or Seq()->getStartAddr()
//##        is called without setting up start address  
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorStartAddressIsNotSet, "Start address is not set");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorStartAddressIsNotSet : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorStartAddressIsNotSet"; }


   CSCErrorStartAddressIsNotSet():CSCErrorException() {};


   CSCErrorStartAddressIsNotSet(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorSignalResourceAssoc
//## Description
//##         This exception is thrown when a digital/non-digital signal is assigned
//##         to a non-digital/digital resource
//##         
//##         
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string sigName
//##                                     
//##                  CSCErrorSignalResourceAssoc e("");
//##                  e.setFormattedMessage(sigName.c_str(), "InOut", "non-digital");
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorSignalResourceAssoc : public CSCErrorException
{
 public:
    
     std::string getClassName() { return "CSCErrorSignalResourceAssoc"; }

     CSCErrorSignalResourceAssoc():CSCErrorException() {};
     
     CSCErrorSignalResourceAssoc(const std::string message):CSCErrorException(message) {};
}; 

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDCMSuperSetNotFound
//## Description
//##        This is RTOM exception. It is thrown when cscTester->DCM()->getCapturedDataBySite() 
//## is called. Its passing signal name is not subset of enable signal name
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDCMEnableIsNotSet, "DCM capture enable is not been set");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class  CSCErrorDCMSuperSetNotFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDCMSuperSetNotFound"; }
   
   
   CSCErrorDCMSuperSetNotFound():CSCErrorException() {};
   
   
   CSCErrorDCMSuperSetNotFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDCMEnableCaptureSetNotFound
//## Description
//##        This is RTOM exception. It is thrown when cscTester->DCM()->getCapturedDataBySite() 
//## is called without calling cscTester->DCM()->enable()
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorDCMEnableCaptureSetNotFound, "DCM capture enable is not been set");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMEnableCaptureSetNotFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorDCMEnableCaptureSetNotFound"; }


   CSCErrorDCMEnableCaptureSetNotFound():CSCErrorException() {};


   CSCErrorDCMEnableCaptureSetNotFound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorDCMUnsupportInstrumentType
//## Description
//##        This is RTOM exception. It is thrown when user passing unsupport instrumentType for 
//## DCM API.
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW( CSCErrorDCMUnsupportInstrumentType, "Unsupport InstrumentType");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDCMUnsupportInstrumentType: public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return ""; }

   CSCErrorDCMUnsupportInstrumentType():CSCErrorException() {};

   CSCErrorDCMUnsupportInstrumentType(const std::string message):CSCErrorException(message) {};
};
//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorTMSNotOnSameResource
//## Description
//##        This is RTOM exception. It is thrown when cscTester->TMS()->Signal("signal name")->setStartSignal("start signal name") 
//##         CSCErrorInvalidApgResource
//## Description
//##         This is the STIL compiler exception. It is thrown when APG resource name is invalid.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  string apgResName;
//## 
//##                  CSCErrorInvalidApgResource e("");
//##                  e.setFormattedMessage(e.getFormat(), apgResName.c_set());
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorInvalidApgResource : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidApgResource"; }

   CSCErrorInvalidApgResource():CSCErrorException() {};

   CSCErrorInvalidApgResource(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//## is called and the given "start signal name" is not on the same resouce as "signal name"
//## 
//## ********************************************************************
class CSCErrorTMSNotOnSameResource : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorTMSNotOnSameResource"; }


   CSCErrorTMSNotOnSameResource():CSCErrorException() {};


   CSCErrorTMSNotOnSameResource(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorFirmwareNotSupportTMS
//## Description
//##        This is RTOM exception. It is thrown when the IC firmware version is not 3.3.4 or beyond and the users
//##        try to use TMS APIs 
//## 
//## ********************************************************************
class CSCErrorFirmwareNotSupportTMS : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorFirmwareNotSupportTMS"; }


   CSCErrorFirmwareNotSupportTMS():CSCErrorException() {};


   CSCErrorFirmwareNotSupportTMS(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorInvalidPatternFile
//## Description
//##      This is RTOM exception. It is thrown when open an invalid pattern
//## file
//## 
//## ********************************************************************
class CSCErrorInvalidPatternFile: public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidPatternFile"; }

   CSCErrorInvalidPatternFile():CSCErrorException() {};
   CSCErrorInvalidPatternFile(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGUnexpectedEOF
//## Description
//##        This is an APG RTOM exception. It is thrown when the APG
//##        pattern file reader encounters an unexpectedly early end-of-file.
//## 
//## ********************************************************************
class CSCErrorAPGUnexpectedEOF : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGUnexpectedEOF"; }

   CSCErrorAPGUnexpectedEOF() : CSCErrorException() {};

   CSCErrorAPGUnexpectedEOF(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGInvalidRecordID
//## Description
//##        This is an APG RTOM exception. It is thrown when the APG
//##        pattern file reader encounters an invalid record ID.
//## 
//## ********************************************************************
class CSCErrorAPGInvalidRecordID : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGInvalidRecordID"; }

   CSCErrorAPGInvalidRecordID() : CSCErrorException() {};

   CSCErrorAPGInvalidRecordID(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGDuplicatePGPatternName
//## Description
//##        This is an APG RTOM exception. It is thrown when a duplicate
//##        APG PG_PATTERN name, from the APG source files, is detected.
//## 
//## ********************************************************************
class CSCErrorAPGDuplicatePGPatternName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGDuplicatePGPatternName"; }

   CSCErrorAPGDuplicatePGPatternName() : CSCErrorException() {};

   CSCErrorAPGDuplicatePGPatternName(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGMissingPGPatternName
//## Description
//##        This is an APG RTOM exception. It is thrown when a PG_PATTERN
//##        block in an APG pattern file is found that has no name.
//## 
//## ********************************************************************
class CSCErrorAPGMissingPGPatternName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGMissingPGPatternName"; }

   CSCErrorAPGMissingPGPatternName() : CSCErrorException() {};

   CSCErrorAPGMissingPGPatternName(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGPGPatternNamesDifferentFiles
//## Description
//##        This is an APG RTOM exception. It is thrown when a pattern burst
//##        contains APGLaunch names from different AGP pattern files.
//## 
//## ********************************************************************
class CSCErrorAPGPGPatternNamesDifferentFiles : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGPGPatternNamesDifferentFiles"; }

   CSCErrorAPGPGPatternNamesDifferentFiles() : CSCErrorException() {};

   CSCErrorAPGPGPatternNamesDifferentFiles(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorAPGLaunchNameNotFound
//## Description
//##        This is an APG RTOM exception. It is thrown when preburst
//##        setup is given an APGLaunch name that it not in its maps.
//## 
//## ********************************************************************
class CSCErrorAPGLaunchNameNotFound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGLaunchNameNotFound"; }

   CSCErrorAPGLaunchNameNotFound() : CSCErrorException() {};

   CSCErrorAPGLaunchNameNotFound(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorAPGNoLaunchName
//## Description
//##        This is an APG RTOM exception. It is thrown when preburst
//##        setup is given an APGLaunch name that it not in its maps.
//## 
//## ********************************************************************
class CSCErrorAPGNoLaunchName : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGNoLaunchName"; }

   CSCErrorAPGNoLaunchName() : CSCErrorException() {};

   CSCErrorAPGNoLaunchName(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorAPGInternal
//## Description
//##        This is an APG RTOM exception. It is thrown when an internal
//##        APG error condition is encountered.
//## 
//## ********************************************************************
class CSCErrorAPGInternal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorAPGInternal"; }

   CSCErrorAPGInternal() : CSCErrorException() {};

   CSCErrorAPGInternal(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoVmemAddrFoundForApgPattern
//## 
//## Description
//##        This is an APG RTOM exception. It is thrown when no vector address found
//##        for APG pattern. It is thrown from CSCVFMImpl::getVmemAddress()
//## 
//## ********************************************************************
class CSCErrorNoVmemAddrFoundForApgPattern : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoVmemAddrFoundForApgPattern"; }

   CSCErrorNoVmemAddrFoundForApgPattern() : CSCErrorException() {};

   CSCErrorNoVmemAddrFoundForApgPattern(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorMultipleFsetsToWFT
//##Description
//##        A APG WFT is mapped to multiple fsets.  Translating the APG pattern
//##        with the waveformtable name is going to be confusing, need to error
//##        at link time
//##        
//##Example:
//##        void func(){
//##            string WFTName, timingName;
//##            CSCErrorMultipleFsetsToWFT e("");
//##            e.setFormattedMessage(e.getFormat(), 
//##                                  WFTName.c_str(), 
//##                                  timingName.c_str());
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                func()
//##            }
//##            catch (CSCErrorMultipleFsetsToWFT& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************

class CSCErrorMultipleFsetsToWFT : public CSCErrorException{
public:
   // Return the class name.

   std::string getClassName(){return "CSCErrorMultipleFsetsToWFT";}


    CSCErrorMultipleFsetsToWFT(){}


    CSCErrorMultipleFsetsToWFT(const std::string message):CSCErrorException(message){}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorEventLogicTablesExhausted
//## Description
//##        This is RTOM exception. It is thrown when all event logic tables are used
//##
//## Example
//##         main ()
//##         {
//##              try {
//##                  // do something
//##                  THROW(CSCErrorEventLogicTablesExhausted, "Event logic tables are exhausted");
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorEventLogicTablesExhausted : public CSCErrorException
{
 public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorEventLogicTablesExhausted"; }

    CSCErrorEventLogicTablesExhausted() : CSCErrorException() {}

    CSCErrorEventLogicTablesExhausted(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInvalidModule
//##Description
//##        This exception is thrown when module number is invalid.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                Chassis module;
//##                CSCErrorInvalidModule e("");
//##                e.setFormattedMessage(e.getFormat(), module);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidModule& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInvalidModule : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorInvalidModule"; }

    CSCErrorInvalidModule() {}

    CSCErrorInvalidModule(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorRouteSourceNotSpecified
//##Description
//##        This exception is thrown when route source is not specified.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string routeName;
//##                CSCErrorRouteSourceNotSpecified e("");
//##                e.setFormattedMessage(e.getFormat(), routeName);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorRouteSourceNotSpecified& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorRouteSourceNotSpecified : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorRouteSourceNotSpecified"; }

    CSCErrorRouteSourceNotSpecified() {}

    CSCErrorRouteSourceNotSpecified(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorRouteAlreadyExist
//##Description
//##        This exception is thrown when the route already exist.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string routeName;
//##                CSCErrorRouteAlreadyExist e("");
//##                e.setFormattedMessage(e.getFormat(), routeName);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorRouteAlreadyExist& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorRouteAlreadyExist : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorRouteAlreadyExist"; }

    CSCErrorRouteAlreadyExist() {}

    CSCErrorRouteAlreadyExist(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorUnknownRoute
//##Description
//##        This exception is thrown when the route name is invalid.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string routeName;
//##                CSCErrorUnknownRoute e("");
//##                e.setFormattedMessage(e.getFormat(), routeName);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorUnknownRoute& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorUnknownRoute : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorUnknownRoute"; }

    CSCErrorUnknownRoute() {}

    CSCErrorUnknownRoute(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorMultipleDestinations
//##Description
//##        This exception is thrown when multiple events are routed into same destination.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                Channel channel;
//##                Chassis module;
//##                Slot slot;
//##                CSCErrorMultipleDestinations e("");
//##                e.setFormattedMessage(e.getFormat(), channel, module, slot);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorMultipleDestinations& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorMultipleDestinations : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorMultipleDestinations"; }

    CSCErrorMultipleDestinations() {}

    CSCErrorMultipleDestinations(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorRouteSourceIsGroup
//##Description
//##        This exception is thrown when the source of a route is a group.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string signalName;
//##                CSCErrorRouteSourceIsGroup e("");
//##                e.setFormattedMessage(e.getFormat(), signalName);
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorRouteSourceIsGroup& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorRouteSourceIsGroup : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorRouteSourceIsGroup"; }

    CSCErrorRouteSourceIsGroup() {}

    CSCErrorRouteSourceIsGroup(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInvalidEventTypeUsage
//##Description
//##        This exception is thrown when a source event type is used to describe a destination or visa versa.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string eventType;
//##                CSCErrorInvalidEventTypeUsage e("");
//##                e.setFormattedMessage(e.getFormat(), eventType, "source");
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorInvalidEventTypeUsage& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInvalidEventTypeUsage : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorInvalidEventTypeUsage"; }

    CSCErrorInvalidEventTypeUsage() {}

    CSCErrorInvalidEventTypeUsage(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorEventLogOperationNotSupported
//##Description
//##        This exception is thrown when there is an attempt to use unsupported event routing feature.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                  THROW(CSCErrorEventLogOperationNotSupported, "Logical operations not supported");
//##            }
//##            catch (CSCErrorEventLogOperationNotSupported& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorEventLogOperationNotSupported : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorEventLogOperationNotSupported"; }

    CSCErrorEventLogOperationNotSupported() {}

    CSCErrorEventLogOperationNotSupported(const std::string message) : CSCErrorException(message) {}
};

//## *********************************************************************
//## class
//##         CSCErrorNoMatchLoopAtAddress
//## Description
//##         This is RTOM exception. It is thrown when MatchLoop pattern
//##         memory APIs are called on addresses with no associated match
//##         loop.
//## ********************************************************************
class CSCErrorNoMatchLoopAtAddress : public CSCErrorException
{
public:
        std::string getClassName() { return "CSCErrorNoMatchLoopAtAddress"; }
        CSCErrorNoMatchLoopAtAddress():CSCErrorException() {}
        CSCErrorNoMatchLoopAtAddress(const std::string message)
          : CSCErrorException(message) {}
};

//## *********************************************************************
//## class
//##         CSCErrorNoAPGLaunchAtAddress
//## Description
//##         This is RTOM exception. It is thrown when APG launch pattern
//##         memory APIs are called on addresses with no associated APG
//##         launch.
//## ********************************************************************
class CSCErrorNoAPGLaunchAtAddress : public CSCErrorException
{
public:
        std::string getClassName() { return "CSCErrorNoAPGLaunchAtAddress"; }
        CSCErrorNoAPGLaunchAtAddress():CSCErrorException() {}
        CSCErrorNoAPGLaunchAtAddress(const std::string message)
          : CSCErrorException(message) {}
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorUnloadableTiming
//##Description
//##        The number of timing and format entries to be loaded exceeds the  
//##        space in the timing and format RAM
//##        
//##Example:
//##        main(){
//##            try{
//##                  string name = "timing";
//##                  unsigned long numEntries;
//##                  CSCErrorUnloadableTiming e("");
//##                  e.setFormattedMessage(e.getFormat(), name, numEntries);
//##                  THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorUnloadableTiming& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorUnloadableTiming : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorUnloadableTiming";}


    CSCErrorUnloadableTiming(){}
    

    CSCErrorUnloadableTiming(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorUnloadableTiming() throw();
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCWarningObsoleteParameterIgnored
//##Description
//##        This exception is thrown when there is an attempt to use unsupported event routing feature.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                  THROW(CSCWarningObsoleteParameterIgnored, "bool inverted");
//##            }
//##            catch (CSCErrorEventLogOperationNotSupported& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCWarningObsoleteParameterIgnored : public CSCWarningException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCWarningObsoleteParameterIgnored"; }

    CSCWarningObsoleteParameterIgnored() {}

    CSCWarningObsoleteParameterIgnored(const std::string message) : CSCWarningException(message) {}
};

//##Documentation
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

class CSCErrorHDVI_IllegalSignalMode: public CSCErrorException{
public:
    // Return the class name.
    std::string getClassName(){return "CSCErrorHDVI_IllegalSignalMode";}

    CSCErrorHDVI_IllegalSignalMode(){}
 
    CSCErrorHDVI_IllegalSignalMode(const std::string message):CSCErrorException(message){}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorFormatLogicRAMExhausted
//##Description
//##        Format Logic RAM has only 64 locations, compilation will enter a
//##        new format logic RAM definition for each unique event combination
//##        So depending on the test program, it is very possible to exhaust this
//##        resource
//##        
//##Example:
//##        void func(){
//##            unsigned long ramSpace;
//##            CSCErrorFormatLogicRAMExhausted e("");
//##            e.setFormattedMessage(e.getFormat(), 
//##                                  ramSpace);
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                func()
//##            }
//##            catch (CSCErrorFormatLogicRAMExhausted& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************

class CSCErrorFormatLogicRAMExhausted : public CSCErrorException{
public:
   // Return the class name.

   std::string getClassName(){return "CSCErrorFormatLogicRAMExhausted";}


    CSCErrorFormatLogicRAMExhausted(){}


    CSCErrorFormatLogicRAMExhausted(const std::string message):CSCErrorException(message){}
};


//##Documentation
//##***************************************************************************
//## class
//##        CSCWarningCaptureSetAlreadyExistException
//##Description
//##        The requested object does not exist in the collection.  This warning
//##        is usually issued when the same capture set is added 
//##        
//##Example:
//##        void addCaptureSet{
//##            if(name exist in the map){
//##                CSCWarningCaptureSetAlreadyExistException e("");
//##                e.setFormattedMessage(e.getFormat(), objectType.c_str(), 
//##                                      objectName.c_str(), FuncName.c_str());
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage().c_str());
//##            }
//##        }
//##****************************************************************************


class CSCWarningCaptureSetAlreadyExistException : public CSCWarningException{
public:

    std::string getClassName(){return "CSCWarningCaptureSetAlreadyExistException";}


    CSCWarningCaptureSetAlreadyExistException(){}
    

    CSCWarningCaptureSetAlreadyExistException(const std::string& message):CSCWarningException(message){}
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorNoCycleCountInDCM
//## 
//## Description
//##        This is an VFM RTOM exception. It is thrown when the API
//##        cscTester->VFM()->getCycleCount() is called, but the cpature 
//##        source is from DCM and the data context is not captured with
//##        cycle count information. 
//## 
//## ********************************************************************
class CSCErrorNoCycleCountInDCM : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNoCycleCountInDCM"; }

   CSCErrorNoCycleCountInDCM() : CSCErrorException() {};

   CSCErrorNoCycleCountInDCM(const std::string message) : CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorCompileSwitchMismatch
//##Description
//##        This exception is thrown when pattern files compiled using different switch values are linked together.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string sSwitch;
//##                CSCErrorCompileSwitchMismatch e("");
//##                e.setFormattedMessage(e.getFormat(), sSwitch.c_str());
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorCompileSwitchMismatch& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorCompileSwitchMismatch : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorCompileSwitchMismatch"; }

    CSCErrorCompileSwitchMismatch() {}

    CSCErrorCompileSwitchMismatch(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDifferentScanChains
//##Description
//##        This exception is thrown when a scan chain is not defined the same way among patterns in the job.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                std::string chainName;
//##                CSCErrorDifferentScanChains e("");
//##                e.setFormattedMessage(e.getFormat(), chainName.c_str());
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorDifferentScanChains& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorDifferentScanChains : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorDifferentScanChains"; }

    CSCErrorDifferentScanChains() {}

    CSCErrorDifferentScanChains(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDifferentScanChainNumber
//##Description
//##        This exception is thrown when number of scan chains in pattern files is different.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                THROW(CSCErrorDifferentScanChainNumber, "Number of scan chains in pattern files is different");
//##            }
//##            catch (CSCErrorDifferentScanChainNumber& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorDifferentScanChainNumber : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorDifferentScanChainNumber"; }

    CSCErrorDifferentScanChainNumber() {}

    CSCErrorDifferentScanChainNumber(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##***************************************************************************
//## class
//##        CSCErrorDMALoadFailed
//##Description
//##        This exception is thrown when DMA loading mechanism failes
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                THROW(CSCErrorDMALoadFailed, "DMA load failed)";
//##            }
//##            catch (CSCErrorDMALoadFailed& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************

class CSCErrorDMALoadFailed : public CSCErrorException{
public:

    std::string getClassName(){return "CSCErrorDMALoadFailed";}


    CSCErrorDMALoadFailed(){}
    

    CSCErrorDMALoadFailed(const std::string& message):CSCErrorException(message){}
    
    //virtual ~CSCErrorDMALoadFailed() throw();
};


//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorLoopCountNumber
//##Description
//##        This exception is thrown when the number of loop repeat count is not greater than one.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                  CSCErrorLoopCountNumber e("Invalid cycle count");
//##                  e.setFormattedMessage( e.getFormat(), count );
//##                  THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorLoopCountNumber& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorLoopCountNumber : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorLoopCountNumber"; }

    CSCErrorLoopCountNumber() {}

    CSCErrorLoopCountNumber(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorStartEndLoopAddress
//##Description
//##        This exception is thrown when the loop end address is not greater then the start by two.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                CSCErrorStartEndLoopAddress e("Invalide loop start-end addresses");
//##                e.setFormattedMessage( e.getFormat(), endAddr, startAddr );
//##                THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorStartEndLoopAddress& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorStartEndLoopAddress : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorStartEndLoopAddress"; }

    CSCErrorStartEndLoopAddress() {}

    CSCErrorStartEndLoopAddress(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorNestedLoopCount
//##Description
//##        This exception is thrown when there are two nested loops at the new loop's creation destionation address.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorNestedLoopCount e("Maximum two nested loops are supported");
//##                 e.setFormattedMessage( e.getFormat(),  loopLevel );
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNestedLoopCount& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorNestedLoopCount : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorNestedLoopCount"; }

    CSCErrorNestedLoopCount() {}

    CSCErrorNestedLoopCount(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorLoopIntersection
//##Description
//##        This exception is thrown when the new loop(to be created) intersects with already existed one.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorLoopIntersection e( "Loops intersection" );
//##                 e.setFormattedMessage(e.getFormat(), startAddr, endAddr, loopStartAddr, loopEndAddr );
//##            }
//##            catch (CSCErrorLoopIntersection& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorLoopIntersection : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorLoopIntersection"; }

    CSCErrorLoopIntersection() {}

    CSCErrorLoopIntersection(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorNoLoop
//##Description
//##        This exception is thrown when trying to delete non-existed loop.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorNoLoop e( "No loop" );
//##                 e.setFormattedMessage( e.getFormat(), startAddr );
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNoLoop& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorNoLoop : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorNoLoop"; }

    CSCErrorNoLoop() {}

    CSCErrorNoLoop(const std::string message) : CSCErrorException(message) {}
};
//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorNoLoop
//##Description
//##        This exception is thrown when trying to replace non-deterministic vector with loop.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorNonDeterministic e( "Non-deterministic  address" );
//##                 e.setFormattedMessage( e.getFormat(), absStartAddr );
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNoLoop& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorNonDeterministic : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.

   std::string getClassName() { return "CSCErrorNonDeterministic"; }


   CSCErrorNonDeterministic():CSCErrorException() {};


   CSCErrorNonDeterministic(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorScanWithinLoop
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         a loop around scan vectors
//## ********************************************************************
class CSCErrorScanWithinLoop : public CSCErrorException
{
public:
	CSCErrorScanWithinLoop()
	  : CSCErrorException() {}
	CSCErrorScanWithinLoop(const std::string message)
	  : CSCErrorException(message) {}
	std::string getClassName() { return "CSCErrorScanWithinLoop"; }
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorAPGLaunchWithinLoop
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         a loop around an APGLaunch
//## ********************************************************************
class CSCErrorAPGLaunchWithinLoop : public CSCErrorException
{
public:
	CSCErrorAPGLaunchWithinLoop()
	  : CSCErrorException() {}
	CSCErrorAPGLaunchWithinLoop(const std::string message)
	  : CSCErrorException(message) {}
	std::string getClassName() { return "CSCErrorAPGLaunchWithinLoop"; }
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorMatchLoopWithinLoop
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         a loop around a MatchLoop
//## ********************************************************************
class CSCErrorMatchLoopWithinLoop : public CSCErrorException
{
public:
	CSCErrorMatchLoopWithinLoop()
	  : CSCErrorException() {}
	CSCErrorMatchLoopWithinLoop(const std::string message)
	  : CSCErrorException(message) {}
	std::string getClassName() { return "CSCErrorMatchLoopWithinLoop"; }
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorStopAtLoopStartEnd
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         the begining of a loop on a stop vector
//## ********************************************************************
class CSCErrorStopAtLoopStartEnd : public CSCErrorException
{
public:
	CSCErrorStopAtLoopStartEnd()
	  : CSCErrorException() {}
	CSCErrorStopAtLoopStartEnd(const std::string message)
	  : CSCErrorException(message) {}
	std::string getClassName() { return "CSCErrorStopAtLoopStartEnd"; }
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorIdleAtLoopStartEnd
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         the begining or end of a loop on an idle vector
//## ********************************************************************
class CSCErrorIdleAtLoopStartEnd : public CSCErrorException
{
public:
	CSCErrorIdleAtLoopStartEnd()
	  : CSCErrorException() {}
	CSCErrorIdleAtLoopStartEnd(const std::string message)
	  : CSCErrorException(message) {}
	std::string getClassName() { return "CSCErrorIdleAtLoopStartEnd"; }
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInvalidSignalForCaptureSet
//##Description
//##        This exception is thrown when trying to use different signals for the same capture set.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorInvalidSignalForCaptureSet e("Invalid signal in the capture set");
//##                 e.setFormattedMessage(e.getFormat(), captureSetName, signalName1, signalName2);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNoLoop& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInvalidSignalForCaptureSet : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidSignalForCaptureSet"; }

   CSCErrorInvalidSignalForCaptureSet():CSCErrorException() {};

   CSCErrorInvalidSignalForCaptureSet(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class
//##         CSCErrorLoopBeginEndOccupied
//## Description
//##         This is RTOM exception. It is thrown when attempting to insert
//##         set loop's start/end address at already occupied(non Inc) memory area
//## ********************************************************************
class CSCErrorLoopBeginEndOccupied : public CSCErrorException
{
public:
        CSCErrorLoopBeginEndOccupied()
          : CSCErrorException() {}
        CSCErrorLoopBeginEndOccupied(const std::string message)
          : CSCErrorException(message) {}
        std::string getClassName() { return "CSCErrorLoopBeginEndOccupied"; }
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorAPGPatternNameDuplication
//##Description
//##        This exception is thrown when APG pattern name duplication is identified.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorAPGPatternNameDuplication e( "APG pattern name duplication" );
//##                 e.setFormattedMessage( e.getFormat(), apgPatName.c_str(), patName.c_str());
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorAPGPatternNameDuplication& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorAPGPatternNameDuplication : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorAPGPatternNameDuplication"; }

    CSCErrorAPGPatternNameDuplication() {}

    CSCErrorAPGPatternNameDuplication(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDSMPatternWordSizeMismatch
//##Description
//##        This exception is thrown when DSM file compiler with one wordSize is loaded into a pattern 
//##        with different word size.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorDSMPatternWordSizeMismatch e( "DSM file can not be loaded into DSM pattern" );
//##                 e.setFormattedMessage( e.getFormat(), fileName.c_str(), patName.c_str());
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorDSMPatternWordSizeMismatch& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorDSMPatternWordSizeMismatch : public CSCErrorException
{
public:
    //##Documentation
    //## Return the class name.
    std::string getClassName() { return "CSCErrorDSMPatternWordSizeMismatch"; }

    CSCErrorDSMPatternWordSizeMismatch() {}

    CSCErrorDSMPatternWordSizeMismatch(const std::string message) : CSCErrorException(message) {}
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDCMAttrMismatchForCaptureSet
//##Description
//##        This exception is thrown when trying to use different cature attributes for the same capture set.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorDCMAttrMismatchForCaptureSet e("Invalid capture attribute in the capture set");
//##                 e.setFormattedMessage(e.getFormat(), captureSetName, captureAttr1, captureAttr2);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNoLoop& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorDCMAttrMismatchForCaptureSet : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMAttrMismatchForCaptureSet"; }

   CSCErrorDCMAttrMismatchForCaptureSet():CSCErrorException() {};

   CSCErrorDCMAttrMismatchForCaptureSet(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDSMFileIsIncomplete
//##Description
//##        This exception is thrown when DSM file does not have enough data for the DSM signal.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 CSCErrorDSMFileIsIncomplete e("DSM file has not enough data");
//##                 e.setFormattedMessage(e.getFormat(), signalName.c_str());
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorNoLoop& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorDSMFileIsIncomplete : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDSMFileIsIncomplete"; }

   CSCErrorDSMFileIsIncomplete():CSCErrorException() {};

   CSCErrorDSMFileIsIncomplete(const std::string message):CSCErrorException(message) {};
};

class CSCWarningDSMSignalDataLengthMismatch : public CSCWarningException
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
   std::string getClassName() { return "CSCWarningDSMSignalDataLengthMismatch"; }

   CSCWarningDSMSignalDataLengthMismatch() {};

   CSCWarningDSMSignalDataLengthMismatch(const std::string message):CSCWarningException(message) {};
};

class CSCWarningDSMSignalIdPadded : public CSCWarningException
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
   std::string getClassName() { return "CSCWarningDSMSignalIdPadded"; }

   CSCWarningDSMSignalIdPadded() {};

   CSCWarningDSMSignalIdPadded(const std::string message):CSCWarningException(message) {};
};

class CSCWarningDCMSignalCountMismatch : public CSCWarningException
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
   std::string getClassName() { return "CSCWarningDCMSignalCountMismatch"; }

   CSCWarningDCMSignalCountMismatch() {};

   CSCWarningDCMSignalCountMismatch(const std::string message):CSCWarningException(message) {};
};


//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorNoActiveDSMConfig
//## Description
//##        This exception is thrown when pattern burst uses DSM and DSM config is not applied.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorNoActiveDSMConfig, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorNoActiveDSMConfig : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorNoActiveDSMConfig"; }

   CSCErrorNoActiveDSMConfig():CSCErrorException() {};

   CSCErrorNoActiveDSMConfig(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorDSMAndScanInOneBurst
//## Description
//##        This exception is thrown when pattern burst uses DSM and Scan features in the same burst.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  THROW(CSCErrorDSMAndScanInOneBurst, command);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDSMAndScanInOneBurst : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDSMAndScanInOneBurst"; }

   CSCErrorDSMAndScanInOneBurst():CSCErrorException() {};

   CSCErrorDSMAndScanInOneBurst(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorInterlacedPatternLoading
//## Description
//##        This exception is thrown when trying to load data into an interlaced DSM pattern, which is prohibited.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string patternName;
//## 
//##                  THROW(CSCErrorInterlacedPatternLoading, patternName.c_str());
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorInterlacedPatternLoading : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInterlacedPatternLoading"; }

   CSCErrorInterlacedPatternLoading():CSCErrorException() {};

   CSCErrorInterlacedPatternLoading(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##        CSCErrorDSMDataIsIncomplete
//## Description
//##        This exception is thrown when DSM configuration that is applied has undefined patterns.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string configName, patternName;
//## 
//##                  THROW(CSCErrorDSMDataIsIncomplete, configName.c_str(), patternName.c_str());
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorDSMDataIsIncomplete : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDSMDataIsIncomplete"; }

   CSCErrorDSMDataIsIncomplete():CSCErrorException() {};

   CSCErrorDSMDataIsIncomplete(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInvalidDSMPatternOffset
//##Description
//##        This exception is thrown when specified offset for the pattern is invalid.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 string patternName;
//##                 UINT32 offset, size;
//##                 CSCErrorInvalidDSMPatternOffset e("DSM file has not enough data");
//##                 e.setFormattedMessage(e.getFormat(), patternName.c_str(), size, offset);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInvalidDSMPatternOffset : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidDSMPatternOffset"; }

   CSCErrorInvalidDSMPatternOffset():CSCErrorException() {};

   CSCErrorInvalidDSMPatternOffset(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorInvalidDSMRowColumn
//## Description
//##         This is a generic error. It is thrown when an unexpected system error occures.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                 CSCErrorInvalidDSMRowColumn e("Invalid DSM row and column");
//##                 e.setFormattedMessage(e.getFormat(), deviceRow, deviceColumn);
//##                 THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                         msg->output(e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
class CSCErrorInvalidDSMRowColumn : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidDSMRowColumn"; }

   CSCErrorInvalidDSMRowColumn():CSCErrorException() {};

   CSCErrorInvalidDSMRowColumn(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInvalidDSMPatternReadArea
//##Description
//##        This exception is thrown when reading an area outside of the pattern.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 string patternName;
//##                 UINT32 offset, size, readSize;
//##                 CSCErrorInvalidDSMPatternReadArea e("DSM pattern read area is invalid");
//##                 e.setFormattedMessage(e.getFormat(), patternName.c_str(), size, readSize, offset);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInvalidDSMPatternReadArea : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInvalidDSMPatternReadArea"; }

   CSCErrorInvalidDSMPatternReadArea():CSCErrorException() {};

   CSCErrorInvalidDSMPatternReadArea(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorInterlacedPatternSave
//##Description
//##        This exception is thrown when user requests a DSM interlaced pattern to be saved.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 THROW(CSCErrorInterlacedPatternSave, "DSM interlaced pattern save is not supported");
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorInterlacedPatternSave : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorInterlacedPatternSave"; }

   CSCErrorInterlacedPatternSave():CSCErrorException() {};

   CSCErrorInterlacedPatternSave(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorNoActiveSitesException
//##Description
//##        This exception is thrown when user requests a to save current active site and there are no one activated
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 THROW(CSCErrorNoActiveSitesException, "There are no active site");
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorNoActiveSitesException : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorNoActiveSitesException"; }

   CSCErrorNoActiveSitesException():CSCErrorException() {};

   CSCErrorNoActiveSitesException(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorConcurrentCountersDisagree
//##Description
//##        This exception is thrown when concurrent counters disagree.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 UINT32 omniCtr, vmcCtr, concurrentCtr;
//##                 CSCErrorConcurrentCountersDisagree e("Concurrent counters disagree");
//##                 e.setFormattedMessage(e.getFormat(), omniCtr, vmcCtr, concurrentCtr);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorConcurrentCountersDisagree : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorConcurrentCountersDisagree"; }

   CSCErrorConcurrentCountersDisagree():CSCErrorException() {};

   CSCErrorConcurrentCountersDisagree(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorSpecIsNotGlobal
//##Description
//##        This exception is thrown when specified spec is not the global spec name 
//##        where it's supposed to be global.
//##        
//##Example:
//##
//##        main(){
//##            try{
//##                 string specName;
//##                 CSCErrorSpecIsNotGlobal e("Not global spec");
//##                 e.setFormattedMessage(e.getFormat(), specName);
//##                 THROW_FORMAT(e);
//##            }
//##            catch (CSCErrorException& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
class CSCErrorSpecIsNotGlobal : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorSpecIsNotGlobal"; }

   CSCErrorSpecIsNotGlobal():CSCErrorException() {};

   CSCErrorSpecIsNotGlobal(const std::string message):CSCErrorException(message) {};
};

class CSCErrorDcmNoFailCaptureRangeSet : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDcmNoFailCaptureRangeSet"; }

   CSCErrorDcmNoFailCaptureRangeSet():CSCErrorException() {};

   CSCErrorDcmNoFailCaptureRangeSet(const std::string message):CSCErrorException(message) {};
};


//##****************************************************************************
//## class
//##        CSCErrorDCMInvalidDESWordSize
//##Description
//##        This exception is thrown when adding a capture set with option deserialize 
//##		and the deserialize word size is invalid (valid range from 8-32)
//##        
//##Example:
//##
//##        main(){
//##            try {
//##                 
//##                  unsigned long DESWordSize = 5;
//##				  .....
//##				  // call function to add a capture set
//## 
//##                  CSCErrorDCMInvalidDESWordSize e("");
//##                  e.setFormattedMessage(e.getFormat(), DESWordSize);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//##        }
//##
//##****************************************************************************
class CSCErrorDCMInvalidDESWordSize : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMInvalidDESWordSize"; }

   CSCErrorDCMInvalidDESWordSize():CSCErrorException() {};

   CSCErrorDCMInvalidDESWordSize(const std::string message):CSCErrorException(message) {};
};

 //##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDCMDESUnitExhausted
//##Description
//##        If the number of signalName combined from all elemental signal and all sites exceed 
//##        the number of DES units, which is 4 DES for each VMC,
//##        
//##		Example:
//##        void addDESResource(){
//##            if(DES unit resource exhausted){
//##                CSCErrorDCMDESUnitExhausted e("");
//##                e.setFormattedMessage(e.getFormat());
//##                THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                addDESResource();
//##            }
//##            catch (CSCErrorDCMDESUnitExhausted& e){
//##                CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##                msg->output(csc::Error_T, e.getMessage());
//##            }
//##        }
//##****************************************************************************
class CSCErrorDCMDESUnitExhausted : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMDESUnitExhausted"; }

   CSCErrorDCMDESUnitExhausted():CSCErrorException() {};

   CSCErrorDCMDESUnitExhausted(const std::string message):CSCErrorException(message) {};
};

	  
//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDCMDESUnitNotfound
//##Description
//##        This exception is thrown when specified DES unit is not found
//##        
//##Example:
//##
//##         try{
//##              if(DES unit not found){    
//##					CSCErrorDCMDESUnitNotfound e("");
//##					e.setFormattedMessage(e.getFormat());
//##					THROW_FORMAT(e);
//##			  }
//##         }
//##         catch (CSCErrorException& e){
//##             CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##             msg->output(csc::Error_T, e.getMessage());
//##         }
//##
//##****************************************************************************

class CSCErrorDCMDESUnitNotfound : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMDESUnitNotfound"; }

   CSCErrorDCMDESUnitNotfound():CSCErrorException() {};

   CSCErrorDCMDESUnitNotfound(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDCMModeNotSupport
//##Description
//##        This exception is thrown when serialization specified and using DCM_SW mode
//##        
//##Example:
//##
//##         try{
//##              if(dcmMode == DCM_HW){    
//##		      CSCErrorDCMModeNotSupport e("");
//##		      e.setFormattedMessage(e.getFormat());
//##		      THROW_FORMAT(e);
//##		  }
//##         }
//##         catch (CSCErrorException& e){
//##             CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##             msg->output(csc::Error_T, e.getMessage());
//##         }
//##
//##****************************************************************************

class CSCErrorDCMModeNotSupport : public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMModeNotSupport"; }

   CSCErrorDCMModeNotSupport():CSCErrorException() {};

   CSCErrorDCMModeNotSupport(const std::string message):CSCErrorException(message) {};
};

//##Documentation
//##****************************************************************************
//## class
//##        CSCErrorDCMDesSignalNoFoundInCapture
//##Description
//##        This exception is thrown when serialization operation is performing,
//## User API specifies a signal name which is not part of the enabled capture set.
//##        
//##Example:
//##
//##         try{
//##              if(sigName != capSigName){    
//##		      CSCErrorDCMModeNotSupport e("");
//##		      e.setFormattedMessage(e.getFormat());
//##		      THROW_FORMAT(e);
//##		  }
//##         }
//##         catch (CSCErrorException& e){
//##             CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//##             msg->output(csc::Error_T, e.getMessage());
//##         }
//##
//##****************************************************************************

class CSCErrorDCMDesSignalNoFoundInCapture: public CSCErrorException
{
 public:
   //##Documentation
   //## Return the class name.
   std::string getClassName() { return "CSCErrorDCMDesSignalNoFoundInCapture"; }

   CSCErrorDCMDesSignalNoFoundInCapture():CSCErrorException() {};

   CSCErrorDCMDesSignalNoFoundInCapture(const std::string message):CSCErrorException(message) {};

};

#endif  //__OBSOLETE...

