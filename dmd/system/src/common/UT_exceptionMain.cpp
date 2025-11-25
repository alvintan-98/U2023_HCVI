#include<iostream>
#include<stdexcept>

#if !defined(_MSC_VER)
#include <unistd.h>
#endif
#include <stdlib.h>

#include "UT_WarningException.h"
#include "UT_ErrorException.h"
#include "UT_FatalException.h"
#include "CSCTstExecException.h"
#include "OutputImpl.h"
#include "CSCExecEotException.h"
#include "CSCStreamHandler.h"
#include "UT_CSCPauseOnAPIImpl.h"


using namespace std;

//<unitTestName>UT_exceptionTest</unitTestName>
//<unitTestFiles>
//CException.cpp
//CErrorExceptio.cpp
//CFatalException.cpp
//</unitTestFiles>

void fatalExceptionFuncTest();
void errorExceptionFuncTest();
void warningFunction();
void stdExceptionFuncTest();


int main(int argc, char** argv)
{
    UT_CSCPauseOnAPIImpl * pauseOnTest = new UT_CSCPauseOnAPIImpl;
    CSCPauseOnAPIInterface::setInstance(pauseOnTest);
    int i;
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    int exceptions = 0;
    CSCException exp;

    exp.setComponentName("UTComponent");
#if !defined(_MSC_VER)
    CSCOutputHandler *handler = new CSCStreamHandler;

    msg->addHandler(handler);

#endif
	warningFunction();
    for ( i = 0; i < 4; i++) {
      // throw each exception.
    try { // test for re_throw exception.
        try {
           
           switch( i )
           {
           case 0:
               errorExceptionFuncTest();
               break;
           case 1:
               fatalExceptionFuncTest();
               break;
           case 2:
               stdExceptionFuncTest();
               break;
           case 3:
               THROW(CSCExecEotException, "Eot");
               break;
           default:
               break;
           }
       }
  
       catch (CSCExecEotException &e){
            msg->output(csc::Error_T, "eot exception catch\n");
            msg->output(csc::Error_T,"%s\n", e.getMessage().c_str());
            exceptions++;
       }
 
       catch( CSCFatalException &e ){
           msg->output(csc::Error_T,e.getMessage().c_str());
           msg->output(csc::Error_T,e.getInternalMessage().c_str()) ;
          //shutdown();
          //exit(-1);
          exceptions++;
       }
       catch (CSCErrorException &e) {
           msg->output(csc::Error_T,e.getMessage().c_str());
           msg->output(csc::Error_T,e.getInternalMessage().c_str()) ;
           e.removeAPIName();
      
           //shutdown();
           exceptions++;
           THROW_FORMAT(e);
       }
    }
    catch (CSCErrorException &e) {
        msg->output(csc::Error_T,"API name attached.\n");
        msg->output(csc::Error_T,e.getMessage().c_str());
    } // try 
    } // for
    //delete handler;
    //delete pauseOnTest;
    if ( exceptions > 3) {
        msg->output(csc::Error_T, "unit test passed.\n");
        delete pauseOnTest;
        delete msg;
        return 0;
    }
    else {
      msg->output(csc::Error_T, "unit test failed.\n");
      delete pauseOnTest;
      delete msg;
      return 1;
    }
}


void errorExceptionFuncTest()
{
    
    std::string errString   = "UT_error exception. ";
    std::string api = "API name";
    CSCErrorExecInvalidCommandException e(errString);
    e.setFormattedMessage(e.getFormat(), "Not_Command");
    e.addAPIName(api);
    e.addAPIName("API2Name");
    THROW_FORMAT (e);
  
}
void fatalExceptionFuncTest()
{
  
    std::string errString = "Fatal exception OUT of Range";

    THROW (UT_FatalException, errString );       
    
}

void warningFunction()
{
   
    std::string errString = "warning NAME_ALREADY_EXISTS";

	UT_WarningException e(errString);

    CSCOutputImpl *msg = CSCOutputImpl::getInstance();

	msg->output(csc::Warning_T, e.getMessage().c_str()); 
}

void
cprint(std::exception *std)
{
    std::exception *stdexp = std;
    cout<<stdexp->what();
}

void stdExceptionFuncTest() 
{


    try {
    
  //  char * mem = new char[999999999*12000];
    
   // cout<<"out of memoryp = "<<long(mem)<<endl;
    throw range_error( "invalid range");    
    }
    catch( std::exception &stdExcep ){
        CSCErrorStdException e("UT_test std exception");
        std::string msg("Message appended.");
        e.appendInternalMessage(msg);
        e.setStdExceptionMessage(stdExcep.what());
      THROW_FORMAT(e);
  }

}

void print_usage(FILE* stream, int exit_code, char *program_name )
{
    fprintf( stream, "Usage: %s options \n", program_name );
    fprintf( stream, 
             " -e  --errorexception      \n"
             " -f  --fatalexception      \n"
             " -w  --warningexception    \n"
             " -s  --stdexception        \n");
    exit(exit_code);
}

 

