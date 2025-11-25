#include <iostream>
#include <string>
#include <sstream>
#include <stdlib.h>

#include "taskDps16Cal.h"

#include <vector>
#include <map>
#include <sys/time.h>
#include "CSCDpsCalADC.h"
#include "CSCDpsCalDac.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include "CSCDpsCalILimit.h"
#include "CSCDpsCalIMeasure.h"
#include "CSCDpsCalNIST.h"
#include "CSCDpsDiagPrintCal.h"


#include "TestIDRegistry_cal.h"

using namespace DCV;


using namespace std;
using namespace CSC::Diag::Dps16;

/******************************************************************************
*    CSCDpsInitCalWrapper
*****************************************************************************/

CSCDpsInitCalWrapper::CSCDpsInitCalWrapper() { }
CSCDpsInitCalWrapper::~CSCDpsInitCalWrapper() { }

void CSCDpsInitCalWrapper::registerTask()
{
}

int CSCDpsInitCalWrapper::runTask()
{
	unsigned int resultPass = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation(vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Set Dps16 Calibration Values to Default" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDps16CalContainer *calContainer = 0;
        
        try  {
            
            std::string config = "DUMMY" ;
            
            //int commit = AskCommit("Set Cal Values to Default?");
            
            bool commit = false;
            DiagSupportLib::GetCharParameter( "SET_DEFAULT_CAL_VAL", commit );

            if( commit )
            {
                calContainer = new CSCDps16CalContainer(iSlot);
                
                calContainer->initCal( );
                
                cout << " Clearing the cal values " << endl;

                m_dlog->DLog( 0, "Test status", 1, 1, 1, U_INT, "", iSlot, 0);
                
                resultPass++;
            }
        }  // try
        catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        }
        catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        if ( calContainer != 0 ) delete calContainer;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsCalNistWrapper
*****************************************************************************/

CSCDpsCalNistWrapper::CSCDpsCalNistWrapper() { }
CSCDpsCalNistWrapper::~CSCDpsCalNistWrapper() { }

void CSCDpsCalNistWrapper::registerTask()
{
}

int CSCDpsCalNistWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;

	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Measure Dps16 Ref Voltages and Resistors" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCalNIST *calNist = 0;
        
        try  {
            
            std::string config = "DUMMY" ;
            
            calNist = new CSC::Diag::Dps16::CSCDpsCalNIST(config, iSlot, this);
            calNist->setTestName( taskName );

            teDiagResult  calResult = calNist->runTest();
            
            switch ( calResult ) {
            case keCalDiagPass : 
                resultPass++;
                calNist->loadCalValToEEPROM(iSlot);
                break;
            case keCalDiagFail:
                resultFail++;
                calNist->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagAborted : break;
            default: assert ( 0 );
            } // switch
            
        } catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        } catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        delete calNist;
    }
        
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsCalADCWrapper
*****************************************************************************/

CSCDpsCalADCWrapper::CSCDpsCalADCWrapper() { }
CSCDpsCalADCWrapper::~CSCDpsCalADCWrapper() { }

void CSCDpsCalADCWrapper::registerTask()
{
}


int CSCDpsCalADCWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Calibrate Dps16 ADC" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCalADC *calADC = 0;
        
        try  {
            
            std::string config = "DUMMY" ;
            
            calADC = new CSC::Diag::Dps16::CSCDpsCalADC( config,
                iSlot, this );
            calADC->setTestName( taskName );

            teDiagResult calResult = calADC->runTest();
            
            switch ( calResult ) {
            case keCalDiagPass : 
                resultPass++;
                calADC->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagFail:
                resultFail++;
                calADC->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagAborted : break;
            default: assert ( 0 );
            } // switch
            
        } catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        } catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        delete calADC;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
	
}



/******************************************************************************
*    CSCDpsCalDacWrapper
*****************************************************************************/

CSCDpsCalDacWrapper::CSCDpsCalDacWrapper() { }
CSCDpsCalDacWrapper::~CSCDpsCalDacWrapper() { }

void CSCDpsCalDacWrapper::registerTask()
{
}

int CSCDpsCalDacWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Calibrate Dps16 Force Voltage" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCalDac *calDac = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            calDac = new CSC::Diag::Dps16::CSCDpsCalDac( config,
                iSlot, this );
            calDac->setTestName( taskName );

            teDiagResult calResult = calDac->runTest();
            
            switch ( calResult ) {
            case keCalDiagPass : 
                resultPass++;
                calDac->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagFail:
                resultFail++;
                calDac->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagAborted : break;
            default: assert ( 0 );
            } // switch
            
        } catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        } catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        delete calDac;
    }
        
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
*    CSCDpsCalIMeasureWrapper
*****************************************************************************/

CSCDpsCalIMeasureWrapper::CSCDpsCalIMeasureWrapper() { }
CSCDpsCalIMeasureWrapper::~CSCDpsCalIMeasureWrapper() { }

void CSCDpsCalIMeasureWrapper::registerTask()
{
}

int CSCDpsCalIMeasureWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Calibrate Dps16 Current Measure" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCalIMeasure *calImeas = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            calImeas = new CSC::Diag::Dps16::CSCDpsCalIMeasure( config,iSlot, this );
            calImeas->setTestName( taskName );

            teDiagResult calResult = calImeas->runTest();
            
            switch ( calResult ) {
            case keCalDiagPass : 
                resultPass++;
                calImeas->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagFail:
                resultFail++;
                calImeas->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagAborted : break;
            default: assert ( 0 );
            } // switch
            
        } catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        } catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        delete calImeas;
    }
        
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
*    CSCDpsCalILimitWrapper
*****************************************************************************/

CSCDpsCalILimitWrapper::CSCDpsCalILimitWrapper() { }
CSCDpsCalILimitWrapper::~CSCDpsCalILimitWrapper() { }

void CSCDpsCalILimitWrapper::registerTask()
{
}

int CSCDpsCalILimitWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Calibrate Dps16 Current Limit" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCalILimit *calIlimit = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            calIlimit = new CSC::Diag::Dps16::CSCDpsCalILimit( config,
                iSlot, this );
            calIlimit->setTestName( taskName );

            teDiagResult calResult = calIlimit->runTest();
            
            switch ( calResult ) {
            case keCalDiagPass : 
                resultPass++;
                calIlimit->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagFail:
                resultFail++;
                calIlimit->loadCalValToEEPROM(iSlot );
                break;
            case keCalDiagAborted : break;
            default: assert ( 0 );
            } // switch
            
        }  catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        } catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        delete calIlimit;
    }
        
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagPrintCal
*****************************************************************************/

CSCDpsDiagPrintCalWrapper::CSCDpsDiagPrintCalWrapper() {}

CSCDpsDiagPrintCalWrapper::~CSCDpsDiagPrintCalWrapper() { }

void CSCDpsDiagPrintCalWrapper::registerTask()
{
}

int CSCDpsDiagPrintCalWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
	// Get Slot of the board being tested
	int iSlot;
	
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation (vSlot);
    if ((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided." );
		return keTR_ABORTED;
	}

    m_dlog->useRegistry(localRegistry);

    const std::string taskName( "Print Dps16 Calibration" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsDiagPrintCal *printCal = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            printCal = new CSC::Diag::Dps16::CSCDpsDiagPrintCal(config, iSlot, this);

            teDiagResult testResult = printCal->runTest();
            
            if (  keCalDiagPass == testResult )  {
                resultPass++;
            } else if (  keCalDiagFail == testResult )  {
                resultFail++;
            }
            
        }  // try
        catch (CSCErrorException  &e)  {
            cerr << e.getMessage().c_str();
            cerr << e.getInternalMessage().c_str();
            throw;
        }
        catch (exception  &e)  {
            cerr << e.what() << endl;
            throw;
        }
        
        if ( printCal != 0 ) delete printCal;
    }        
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
