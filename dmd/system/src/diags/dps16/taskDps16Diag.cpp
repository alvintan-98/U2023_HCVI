#include <iostream>
#include <string>
#include <sstream>
#include <stdlib.h>
#include <fstream>
#include "taskDps16Diag.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"
#include "CSCDpsDiagReadFPGA.h"
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>
#include "CSCDpsDiagVerifyADC.h"
#include "CSCDpsDiagForceVoltage.h"
#include "CSCDpsDiagCurrentMeasure.h"
#include "CSCDpsDiagCurrentLimit.h"
#include "CSCDpsDiagGangMode_4A.h"
#include "CSCDpsDiagGangMode_8A.h"
#include "CSCDpsDiagGangMode_16A.h"
#include "CSCDpsDiagMemTest.h"
#include "CSCDpsDiagSiteCtrl.h"
#include "CSCDpsCpDiagContinuity.h"
#include "CSCDpsCpDiagIddq.h"
#include "CSCDpsCpDiag_2A.h"
#include "CSCDpsCpDiagGangMode_4A.h"
#include "CSCDpsCpDiagGangMode_8A.h"
#include "CSCDpsCpDiagGangMode_16A.h"
#include "CSCDps_DUT_IO_Test.h"
#include "CSCDpsDiagCleanUpTest.h"


#include "TestIDRegistry_chk.h"

using namespace DCV;

using namespace std;
using namespace CSC::Diag::Dps16;

/******************************************************************************
*    CSCDpsDiagReadFPGAWrapper
*****************************************************************************/

CSCDpsDiagReadFPGAWrapper::CSCDpsDiagReadFPGAWrapper() { }
CSCDpsDiagReadFPGAWrapper::~CSCDpsDiagReadFPGAWrapper() { }

void CSCDpsDiagReadFPGAWrapper::registerTask()
{
}

int CSCDpsDiagReadFPGAWrapper::runTask()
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

    const std::string taskName( "Read FPGA Version" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
        
        CSCDpsDiagReadFPGA *readFirmware = 0;
        
        try  {
            
            std::string config = "DUMMY" ;
            
            readFirmware = new CSCDpsDiagReadFPGA(config, iSlot, this);
            readFirmware->setTestName( taskName );

            readFirmware->runTest();
            
            resultPass++;
            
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
        
        delete readFirmware;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else 
        return keTR_ABORTED;
	
}
/******************************************************************************
*    CSCDpsDiagVerifyADCWrapper
*****************************************************************************/

CSCDpsDiagVerifyADCWrapper::CSCDpsDiagVerifyADCWrapper() { }
CSCDpsDiagVerifyADCWrapper::~CSCDpsDiagVerifyADCWrapper() { }

void CSCDpsDiagVerifyADCWrapper::registerTask()
{
}

int CSCDpsDiagVerifyADCWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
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

    const std::string taskName( "Verify the Dps16 ADC" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagVerifyADC *ADCVerify = 0;
        
        try  {
            
            std::string config = "DUMMY" ;
            
            ADCVerify = new CSC::Diag::Dps16::CSCDpsDiagVerifyADC(config, iSlot, this);
            ADCVerify->setTestName( taskName );
            
            teDiagResult testResult = ADCVerify->runTest();
            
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
        
        delete ADCVerify;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagForceVoltageWrapper
*****************************************************************************/

CSCDpsDiagForceVoltageWrapper::CSCDpsDiagForceVoltageWrapper() { }
CSCDpsDiagForceVoltageWrapper::~CSCDpsDiagForceVoltageWrapper() { }

void CSCDpsDiagForceVoltageWrapper::registerTask()
{
}

int CSCDpsDiagForceVoltageWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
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

    const std::string taskName( "Verify Dps16 Force Voltage" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagForceVoltage *calDiagFV = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            calDiagFV = new CSC::Diag::Dps16::CSCDpsDiagForceVoltage(config, iSlot, this);
            calDiagFV->setTestName( taskName );

            teDiagResult testResult = calDiagFV->runTest();
            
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
        
        delete calDiagFV;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagCurrentMeasureWrapper
*****************************************************************************/

CSCDpsDiagCurrentMeasureWrapper::CSCDpsDiagCurrentMeasureWrapper() { }
CSCDpsDiagCurrentMeasureWrapper::~CSCDpsDiagCurrentMeasureWrapper() { }

void CSCDpsDiagCurrentMeasureWrapper::registerTask()
{
}

int CSCDpsDiagCurrentMeasureWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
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

    const std::string taskName( "Verify Dps16 Measure Current" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsDiagCurrentMeasure *digImeas = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            digImeas = new CSC::Diag::Dps16::CSCDpsDiagCurrentMeasure(config, iSlot, this);
            digImeas->setTestName( taskName );

            teDiagResult testResult = digImeas->runTest();
            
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
        
        delete digImeas;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagCurrentLimitWrapper
*****************************************************************************/

CSCDpsDiagCurrentLimitWrapper::CSCDpsDiagCurrentLimitWrapper() { }
CSCDpsDiagCurrentLimitWrapper::~CSCDpsDiagCurrentLimitWrapper() { }

void CSCDpsDiagCurrentLimitWrapper::registerTask()
{
}

int CSCDpsDiagCurrentLimitWrapper::runTask()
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

    const std::string taskName( "Verify Dps16 Current Limit" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsDiagCurrentLimit *digIlimit = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            digIlimit = new CSC::Diag::Dps16::CSCDpsDiagCurrentLimit(config, iSlot, this );
            digIlimit->setTestName( taskName );

            teDiagResult testResult = digIlimit->runTest();
            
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
        
        delete digIlimit;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagGangMode_4AWrapper
*****************************************************************************/

CSCDpsDiagGangMode_4AWrapper::CSCDpsDiagGangMode_4AWrapper() { }
CSCDpsDiagGangMode_4AWrapper::~CSCDpsDiagGangMode_4AWrapper() { }

void CSCDpsDiagGangMode_4AWrapper::registerTask()
{
}

int CSCDpsDiagGangMode_4AWrapper::runTask()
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

    const std::string taskName( "Verify Dps16 4A Gang Mode" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsDiagGangMode_4A *gangTest = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            gangTest = new CSC::Diag::Dps16::CSCDpsDiagGangMode_4A( config, iSlot, this );
            gangTest->setTestName( taskName );

            teDiagResult testResult = gangTest->runTest();
            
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
        
        delete gangTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagGangMode_8AWrapper
*****************************************************************************/

CSCDpsDiagGangMode_8AWrapper::CSCDpsDiagGangMode_8AWrapper() { }
CSCDpsDiagGangMode_8AWrapper::~CSCDpsDiagGangMode_8AWrapper() { }

void CSCDpsDiagGangMode_8AWrapper::registerTask()
{
}

int CSCDpsDiagGangMode_8AWrapper::runTask()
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

    const std::string taskName( "Verify Dps16 8A Gang Mode" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagGangMode_8A *gangTest = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            gangTest = new CSC::Diag::Dps16::CSCDpsDiagGangMode_8A( config, iSlot, this );
            gangTest->setTestName( taskName );

            teDiagResult testResult = gangTest->runTest();
            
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
        
        delete gangTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
*    CSCDpsDiagGangMode_16AWrapper
*****************************************************************************/

CSCDpsDiagGangMode_16AWrapper::CSCDpsDiagGangMode_16AWrapper() { }
CSCDpsDiagGangMode_16AWrapper::~CSCDpsDiagGangMode_16AWrapper() { }

void CSCDpsDiagGangMode_16AWrapper::registerTask()
{
}

int CSCDpsDiagGangMode_16AWrapper::runTask()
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

    const std::string taskName( "Verify Dps16 16A Gang Mode" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsDiagGangMode_16A *gangTest = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            gangTest = new CSC::Diag::Dps16::CSCDpsDiagGangMode_16A( config,                      iSlot, this );
            gangTest->setTestName( taskName );

            teDiagResult testResult = gangTest->runTest();
            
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
        
        delete gangTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
*    CSCDpsDiagSiteCtrl
*****************************************************************************/

CSCDpsDiagSiteCtrlWrapper::CSCDpsDiagSiteCtrlWrapper() {}

CSCDpsDiagSiteCtrlWrapper::~CSCDpsDiagSiteCtrlWrapper() { }

void CSCDpsDiagSiteCtrlWrapper::registerTask()
{
}

int CSCDpsDiagSiteCtrlWrapper::runTask()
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

    const std::string taskName( "Check Dps16 site control" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagSiteCtrl *siteCtrlTest = 0 ;
        
        try  {
            std::string config = "DUMMY" ;
            
            siteCtrlTest = new CSC::Diag::Dps16::CSCDpsDiagSiteCtrl( config,                      iSlot, this );
            siteCtrlTest->setTestName( taskName );

            teDiagResult testResult = siteCtrlTest->runTest();
            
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
        
        delete siteCtrlTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
*    CSCDpsDiagMemTest
*****************************************************************************/

CSCDpsDiagMemTestWrapper::CSCDpsDiagMemTestWrapper() {}

CSCDpsDiagMemTestWrapper::~CSCDpsDiagMemTestWrapper() { }

void CSCDpsDiagMemTestWrapper::registerTask()
{
}

int CSCDpsDiagMemTestWrapper::runTask()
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

    const std::string taskName( "Check Dps16 Memory" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagMemTest *memoryTest = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            memoryTest = new CSC::Diag::Dps16::CSCDpsDiagMemTest( config, iSlot, this );
            memoryTest->setTestName( taskName );

            teDiagResult testResult = memoryTest->runTest();
            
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
        
        delete memoryTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiagContinuityWrapper::CSCDpsCpDiagContinuityWrapper ( ) {}
CSCDpsCpDiagContinuityWrapper::~CSCDpsCpDiagContinuityWrapper ( ) {}

void CSCDpsCpDiagContinuityWrapper::registerTask()
{
}

int CSCDpsCpDiagContinuityWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp Continuity" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsCpContinuityDiags *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSC::Diag::Dps16::CSCDpsCpContinuityDiags ( config, iSlot, this );
            diag->setTestName( taskName );

            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }
	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiagIddqWrapper::CSCDpsCpDiagIddqWrapper ( ) { }
CSCDpsCpDiagIddqWrapper::~CSCDpsCpDiagIddqWrapper ( ) { }

void CSCDpsCpDiagIddqWrapper::registerTask()
{
}

int CSCDpsCpDiagIddqWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp Iddq" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCpIddqDiags *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCpIddqDiags(config, iSlot, this);
            diag->setTestName( taskName );

            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }
	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiag2AWrapper::CSCDpsCpDiag2AWrapper ( ) {}
CSCDpsCpDiag2AWrapper::~CSCDpsCpDiag2AWrapper ( ) {}

void CSCDpsCpDiag2AWrapper::registerTask()
{
}

int CSCDpsCpDiag2AWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp 2A" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

	CSCDpsCp2ADiags *diag = 0;
	
	try  {
            std::string config = "DUMMY" ;
		
            diag = new CSCDpsCp2ADiags( config, iSlot, this );
            diag->setTestName( taskName );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
* 
*****************************************************************************/
#if 0 // SPR 128327
CSCDpsCpDiag2ALoopWrapper::CSCDpsCpDiag2ALoopWrapper ( ) {}
CSCDpsCpDiag2ALoopWrapper::~CSCDpsCpDiag2ALoopWrapper ( ) {}

void CSCDpsCpDiag2ALoopWrapper::registerTask()
{
	Register("Dps16 Cp 2A Loop",              // task name
	     keTSKTYPE_VERIFICATION,          // task type
		  "SN0000",                        // task serial #
		  "REV001",                        // task revision # 
		 "This test executes a continuous 2 A loop on the lower 8 channels.");
	
	
	DeclareTargetType(csc::keInstrumentType_DPS16);
}

int CSCDpsCpDiag2ALoopWrapper::runTask()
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

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCp2ADiagsLoop *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCp2ADiagsLoop( config, iSlot, this );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        if ( diag != 0 ) delete diag;
    }        
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
#endif
/******************************************************************************
* 
*****************************************************************************/
#if 0 // SPR 128327
CSCDpsCpDiag2ALoopHiWrapper::CSCDpsCpDiag2ALoopHiWrapper ( ) {}
CSCDpsCpDiag2ALoopHiWrapper::~CSCDpsCpDiag2ALoopHiWrapper ( ) {}

void CSCDpsCpDiag2ALoopHiWrapper::registerTask()
{
	Register("Dps16 Cp 2A Loop Hi",              // task name
	     keTSKTYPE_VERIFICATION,          // task type
		  "SN0000",                        // task serial #
		  "REV001",                        // task revision # 
		  "This test executes a continuous 2 A loop on the upper 8 channels." );
	
	
	DeclareTargetType(csc::keInstrumentType_DPS16);
}

int CSCDpsCpDiag2ALoopHiWrapper::runTask()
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

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCp2ADiagsLoopHi *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCp2ADiagsLoopHi( config, iSlot, this );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        if ( diag != 0 ) delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
#endif
/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiagGangMode4AWrapper::CSCDpsCpDiagGangMode4AWrapper ( ) { }
CSCDpsCpDiagGangMode4AWrapper::~CSCDpsCpDiagGangMode4AWrapper ( ) { }

void CSCDpsCpDiagGangMode4AWrapper::registerTask()
{
}

int CSCDpsCpDiagGangMode4AWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp 4A" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCpDiagGangMode_4A *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCpDiagGangMode_4A( config, iSlot, this );
            diag->setTestName( taskName );

            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiagGangMode8AWrapper::CSCDpsCpDiagGangMode8AWrapper ( ) { }
CSCDpsCpDiagGangMode8AWrapper::~CSCDpsCpDiagGangMode8AWrapper ( ) { }

void CSCDpsCpDiagGangMode8AWrapper::registerTask()
{
}

int CSCDpsCpDiagGangMode8AWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp 8A" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCpDiagGangMode_8A *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCpDiagGangMode_8A( config, iSlot, this );
            diag->setTestName( taskName );

            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}


/******************************************************************************
* 
*****************************************************************************/

CSCDpsCpDiagGangMode16AWrapper::CSCDpsCpDiagGangMode16AWrapper ( ) { }
CSCDpsCpDiagGangMode16AWrapper::~CSCDpsCpDiagGangMode16AWrapper ( ) { }

void CSCDpsCpDiagGangMode16AWrapper::registerTask()
{
}

int CSCDpsCpDiagGangMode16AWrapper::runTask()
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

    const std::string taskName( "Dps16 Cp 16A" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCpDiagGangMode_16A *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCpDiagGangMode_16A( config, iSlot, this );
            diag->setTestName( taskName );

            teDiagResult testResult = diag->runTest();
            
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
        
        delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}



/******************************************************************************
* 
*****************************************************************************/
#if 0 // SPR 128327
CSCDpsCpDiag32ALoopWrapper::CSCDpsCpDiag32ALoopWrapper ( ) {}
CSCDpsCpDiag32ALoopWrapper::~CSCDpsCpDiag32ALoopWrapper ( ) {}

void CSCDpsCpDiag32ALoopWrapper::registerTask()
{
	Register("Dps16 Cp 32A Loop",             // task name
	     keTSKTYPE_VERIFICATION,          // task type
		  "SN0000",                        // task serial #
		  "REV001",                        // task revision # 
		  // description:
		  "" );
	
	
	DeclareTargetType(csc::keInstrumentType_DPS16);
}

int CSCDpsCpDiag32ALoopWrapper::runTask()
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

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCp32ADiagsLoop *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCp32ADiagsLoop( config, iSlot, this );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        if ( diag != 0 ) delete diag;
    }	
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
#endif

/******************************************************************************
* 
*****************************************************************************/
#if 0 // SPR 128327
CSCDpsCpDiag32ALoopMaxWrapper::CSCDpsCpDiag32ALoopMaxWrapper ( ) {}
CSCDpsCpDiag32ALoopMaxWrapper::~CSCDpsCpDiag32ALoopMaxWrapper ( ) {}

void CSCDpsCpDiag32ALoopMaxWrapper::registerTask()
{
	Register("Dps16 Cp 32A Loop Max",         // task name
	     keTSKTYPE_VERIFICATION,          // task type
		  "SN0000",                        // task serial #
		  "REV001",                        // task revision # 
		  // description:
		  "" );
	
	
	DeclareTargetType(csc::keInstrumentType_DPS16);
}

int CSCDpsCpDiag32ALoopMaxWrapper::runTask()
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

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        setenv("32a_max", "1", 1);
        
        CSCDpsCp32ADiagsLoop *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCp32ADiagsLoop( config, iSlot, this );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        if ( diag != 0 ) delete diag;
        
        unsetenv("32a_max");
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
#endif

/******************************************************************************
* 
*****************************************************************************/
#if 0 // SPR 128327
CSCDpsCpDiagTrWrapper::CSCDpsCpDiagTrWrapper ( ) { }
CSCDpsCpDiagTrWrapper::~CSCDpsCpDiagTrWrapper ( ) { }

void CSCDpsCpDiagTrWrapper::registerTask()
{
	Register("Dps16 Cp Tr",                   // task name
	     keTSKTYPE_VERIFICATION,          // task type
		  "SN0000",                        // task serial #
		  "REV001",                        // task revision # 
		 "This test forces 5.4V  & switchs IDDQ at 50% duty cycle at 100mS.\n"
		 "between 90% load (3 ohm) and 10% load (2.94K ohm)." );
	
	
	DeclareTargetType(csc::keInstrumentType_DPS16);
}

int CSCDpsCpDiagTrWrapper::runTask()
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

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);

        CSCDpsCpDiagTr *diag = 0;
        
        try  {
            std::string config = "DUMMY" ;
            
            diag = new CSCDpsCpDiagTr( config, iSlot, this );
            
            teDiagResult testResult = diag->runTest();
            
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
        
        if ( diag != 0 ) delete diag;
    }        
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}
#endif

/******************************************************************************
* 
*****************************************************************************/

CSCDpsDutIoTestWrapper::CSCDpsDutIoTestWrapper ( ) { }
CSCDpsDutIoTestWrapper::~CSCDpsDutIoTestWrapper ( ) { }

void CSCDpsDutIoTestWrapper::registerTask()
{
}

int CSCDpsDutIoTestWrapper::runTask()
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

    const std::string taskName( "Dps16 DUT IO Test" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
       iSlot   = vSlot[i];
       DiagSupportLib::SetSlotNumber(iSlot);

       CSCDpsDutIoTest *diag = 0;

       try  {
          std::string config = "DUMMY" ;
            
          diag = new CSCDpsDutIoTest( config, iSlot, this );
          diag->setTestName( taskName );

          teDiagResult testResult = diag->runTest();

          if (  keCalDiagPass == testResult )
          {
             resultPass++;
          }
          else if (  keCalDiagFail == testResult )
          {
             resultFail++;
          }
        }  // try

        catch (CSCErrorException  &e)
        {
           cerr << e.getMessage().c_str();
           cerr << e.getInternalMessage().c_str();
           throw;
        }
        catch (exception  &e)
        {
           cerr << e.what() << endl;
           throw;
        }

        delete diag;
    }

    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

/****************************SPR#142798 added June 10,2012*******************************
 The following methods store DPS16 cal data from EEPROM to a file and restore it from the file.
 It is a Save and Restore cal data utility
 Use char parameter user interface to make the slot selection for DPS16 
******************************************************************************************/

CSCCalEEPRomStoreWrapper::CSCCalEEPRomStoreWrapper() { }

CSCCalEEPRomStoreWrapper::~CSCCalEEPRomStoreWrapper() { }

void CSCCalEEPRomStoreWrapper::registerTask()
{
}
/*******************************SPR#142798 added June 10,2012***************************
Method: 		int CSCCalEEPRomStoreWrapper::runTask()
Description :	This method saves the cal data from EEPROM into a file
Input :       None
Output :      None
******************************************************************************************/	
int CSCCalEEPRomStoreWrapper::runTask()
{
	const char* 	taskName 	= "Store DPS16 EEPROM CAL Data";
	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(taskName);
	int result = keTR_PASSED ;
	char			 calfile[512];
	std::string		 serial_number;  // Serial number for the cardrmirakhu_UOP_142798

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
	m_dlog->DLogTestTitle( taskName );

	using namespace LTXC;
	using namespace LTXC::Core;
	for(unsigned int i=0; i<vSlot.size(); i++)
	{
	int cage_relative_slot = vSlot[i];
	int global_slot = cage_relative_slot;
	DiagSupportLib::SetSlotNumber(global_slot);

	try
	{
		LTXC::Core::TesterBusIf  tbus;
		LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
		if (instr)
		serial_number = instr->getId().serialNum();
		int testerMode = CSCTesterMode::getInstance()->getTesterMode();
		if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;
		tester_name = getenv("LTX_TESTER");
		snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/DPS16_Cal_Slot_%d_SN_%s", tester_name, cage_relative_slot, serial_number.c_str());
    }
	  else
	  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/DPS16_Cal_Slot_%d_SN_%s", cage_relative_slot, serial_number.c_str());
   	}
		// get data from EEPROM using the EpromValueList which is a vector
      CSCDps16Eeprom *m_dpsEeprom = new CSCDps16Eeprom(cage_relative_slot);
      EpromValueList calData;
      m_dpsEeprom->readFromEeprom ( calData, 0, Dps16Cal::dpsCalDataSize );
      int Index = 0;
		  // save the vector received from EEPROM into a file at the above defined location 
			ofstream ofs(calfile,ios::binary);
			int size_in = calData.size();
      ofs.write((const char*)&size_in,sizeof(unsigned int));
      ofs.write((const char*)&calData[0],size_in*sizeof(unsigned int));
      ofs.close();
			m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "Store data from EEPROM Done" );
		}
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Store data from EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Store data from EEPROM method"<<e.getInternalMessage().c_str() << endl;
		 throw;
	}
	catch (exception  &e)
	{
     
		 cout << "Error in Store method " << e.what()<< endl;
		 throw;
	}
	}  // for i
	
	return true;	
}


/************************SPR#142798 Added June 10,2012**********************
The following methods are related to restoring data from a file into EEPROM
****************************************************************************/

CSCCalEEPRomRestoreWrapper::CSCCalEEPRomRestoreWrapper() { }

CSCCalEEPRomRestoreWrapper::~CSCCalEEPRomRestoreWrapper() { }

void CSCCalEEPRomRestoreWrapper::registerTask()
{	

}
/*******************************SPR#142798 added June 10, 2012****************
Method: 		int CSCCalEEPRomRestoreWrapper::runTask()
Description :	This method restores the cal data from a file to EEPROM
Input :       None
Output :      None
*******************************************************************************/	
int CSCCalEEPRomRestoreWrapper::runTask()
{
	const char* 	taskName 	= "Restore DPS16 EEPROM CAL Data";
	int result = keTR_PASSED ;
	char	calfile[512];
	std::string		 serial_number;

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
	m_dlog->DLogTestTitle( taskName );

	using namespace LTXC;
	using namespace LTXC::Core;
	for(unsigned int i=0; i<vSlot.size(); i++)
	{
	int cage_relative_slot = vSlot[i];
	int global_slot = cage_relative_slot;
	DiagSupportLib::SetSlotNumber(global_slot);

  LTXC::Core::TesterBusIf  tbus;
	LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
	if (instr)
		serial_number = instr->getId().serialNum();
  int testerMode = CSCTesterMode::getInstance()->getTesterMode();
  if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;
		tester_name = getenv("LTX_TESTER");
		snprintf(calfile, 512, "/opt/ltx/testers/%s/calfiles/DPS16_Cal_Slot_%d_SN_%s", tester_name, cage_relative_slot, serial_number.c_str());
  }
  else
  {
		   sprintf(calfile, "/opt/ltx_nic/calfiles/DPS16_Cal_Slot_%d_SN_%s", cage_relative_slot, serial_number.c_str());
 	}
	try
	{
     CSCDps16Eeprom *m_dpsEeprom = new CSCDps16Eeprom(cage_relative_slot);
     typedef vector<unsigned int> CalData;
	  	CalData outData;
      ifstream ifs(calfile, ios::binary);
			int size_out;
			ifs.read((char*)&size_out,sizeof(unsigned int));
      outData.resize(size_out);
			ifs.read((char*)&outData[0],size_out*sizeof(unsigned int));
			m_dpsEeprom->writeToEeprom (outData,0,1);
			m_dlog->DLogPassMessage(global_slot, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "Restore data to EEPROM Done." );

	}	
	catch (CSCErrorException  &e)
	{
     cout << "  Error in Restore data to EEPROM method"<<e.getMessage().c_str() << endl;
		 cout << "  Error in Restore data to EEPROM method"<<e.getInternalMessage().c_str() << endl;
		 throw;
	}
	catch (exception  &e)
	{
     
		 cout << "Error in restore method " << e.what()<< endl;
		 throw;
	}
	}  // for i

	return true;	
}
//************************************************************************

/******************************************************************************
*    CSCDpsDiagCleanUpTest - Mandatory task to clean up DPS16 to initial states
*****************************************************************************/

CSCDpsDiagCleanUpWrapper::CSCDpsDiagCleanUpWrapper()	{}

CSCDpsDiagCleanUpWrapper::~CSCDpsDiagCleanUpWrapper()	{}

void CSCDpsDiagCleanUpWrapper::registerTask()			{}

int CSCDpsDiagCleanUpWrapper::runTask()
{
	unsigned int resultPass = 0;
	unsigned int resultFail = 0;
	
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

    const std::string taskName( "Dps16 Clean Up Test" );
    m_dlog->DLogTestTitle( taskName.c_str() );

    for(unsigned int i=0; i<vSlot.size(); i++)
    {
        iSlot   = vSlot[i];
        DiagSupportLib::SetSlotNumber(iSlot);
    
        CSCDpsDiagCleanUpTest *cleanUpTest = 0;

        try  {
            std::string config = "DUMMY" ;
            
            cleanUpTest = new CSC::Diag::Dps16::CSCDpsDiagCleanUpTest(config, iSlot, this );
            cleanUpTest->setTestName( taskName );

            teDiagResult testResult = cleanUpTest->runTest();

			m_dlog->DLogPassMessage(iSlot, 0, 0, "Clean up is done.", "");
            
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
        
        delete cleanUpTest;
    }
	
    if( resultPass == vSlot.size() )
        return keTR_PASSED;
    else if( resultFail )
        return keTR_FAILED;
    else 
        return keTR_ABORTED;
}

