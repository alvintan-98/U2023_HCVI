//
//*******************************************************************
//
//	CSCDpin96FpgaMemTestBaseClass.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#include "iostream"
#include <sstream>


#include "CSCAbortTestException.h"


#include "CSCDpin96FpgaMemTestBaseClass.h"

//-----------------------------------------------------------------------------
using namespace std;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDpin96FpgaMemTestBaseClass::CSCDpin96FpgaMemTestBaseClass (
  int           slot,
  CTaskBase*    dcInterface 
)
    : m_slot ( slot ),
      m_dpin96CardImp ( 0 ),
      m_diagDisplayUtil ( 0 )
{
    m_DCInterface   = dcInterface;
    m_dpin96CardImp = createDpin96Instrument(slot);

    m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( m_DCInterface );

    m_numberOfTimeTestIsToBeRun = 1;
    m_numberOfTimesTestIsRun    = 0;
    m_lastPercentage            = -3;

    initCounter(); // By default max fail = 20
}

CSCDpin96FpgaMemTestBaseClass::~CSCDpin96FpgaMemTestBaseClass ( )
{
    delete m_dpin96CardImp;

    delete m_diagDisplayUtil;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDPIN96CardImp *CSCDpin96FpgaMemTestBaseClass::createDpin96Instrument(int slot)
{
    CSCDPIN96CardImp*  dpin96CardImp        = 0;

    CSCTHConfigMap      *thConfigMap     = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigMap& entry = 
	thConfigMap->getConfigMapBySlot(slot);

    if ( csc::keInstrumentType_DPin96 == entry.get_m_instrumentType( ) ) {
        Core::InstrumentInfo const * instInfo(entry.get_m_instInfoPtr( ));
	if ( instInfo ) {
	    dpin96CardImp = new CSCDPIN96CardImp(instInfo, slot, "");
	}
    }
    
    return dpin96CardImp;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
bool
CSCDpin96FpgaMemTestBaseClass::fpgaSupportsInsertDelet ( )
{
    if ( 0 == m_dpin96CardImp ) return false;

    if ( CSCTesterMode::getInstance()->isTesterOffLine ( ) )  return true;

    csc::UINT32 rev;
    csc::UINT32 ver;
    csc::UINT32 build;

    m_dpin96CardImp->getMCVersion ( 0, rev, ver, build );

    string vmc ( "Vmc" );

    CSCSFWVersion startOfVmcVersionWithMemCmds ( vmc, 5, 2, 0);

    CSCSFWVersion currentVmcVersion ( vmc, rev, ver, build );

    return currentVmcVersion >= startOfVmcVersionWithMemCmds;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
static CSC::Diag::TestParmNameDisc testParameters [ ] = {
    { "exhaustive", ""},
    { "data","" },
    { "startAddress","" },
    { "numberOfVectors","" },
    { "maxVectorSize","" },
    { "numberOfVectorsToSweep","" },
    { "numberOfStartAddress",""},
    {0, ""}
};

void
CSCDpin96FpgaMemTestBaseClass::readArgs ( )
{
    const CSC::Diag::CSCDpin96DiagTestParams testParams ( m_DCInterface,
			"DPIN96_VMC_FPGA_MEMORY_DIAGS", testParameters, 0, 0 );

    for ( unsigned int i = 0 ;
          i < (sizeof (testParameters ) / sizeof( CSC::Diag::TestParmNameDisc ))-1;
          ++ i ) {
	unsigned int value;
	if ( testParams.getTestParam ( testParameters[i].name, value, 0 ) ) {
	    m_userArgs[ testParameters[i].name ] = value;
	}
    }
}

void 
CSCDpin96FpgaMemTestBaseClass::getArg ( 
  const std::string&    argName,
  unsigned int&         argValue 
)
{
    if ( m_userArgs.find ( argName ) != m_userArgs.end ( ) ) {
	argValue = m_userArgs[ argName ];
    }
}

void 
CSCDpin96FpgaMemTestBaseClass::setArg ( 
  const std::string&    argName,
  unsigned int          argValue 
)
{
    m_userArgs[ argName ] = argValue;
}


void
CSCDpin96FpgaMemTestBaseClass::setupParams ( 
  unsigned int&         startAddress, 
  unsigned int&         numberOfVectors 
)
{
    getArg ("startAddress", startAddress );
    getArg ("numberOfVectors", numberOfVectors );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::operateOnData ( 
  vector<unsigned int>& data,
  UnaryOperator&        unaryOperator,
  unsigned int          numOfTimes 
)
{
    UnaryOperatorWrapper  unaryOperatorWrapper ( &unaryOperator );
    for ( unsigned int i = 0 ; i < numOfTimes; ++i ) {
	for_each ( data.begin ( ), data.end( ), unaryOperatorWrapper );
    }
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void 
CSCDpin96FpgaMemTestBaseClass::initVmc ( ) 
{
    m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_MC_RST, 1);

    m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_VMC_RST, 1);

    m_dpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_MC_DM_INIT, 1);

    // reset vmc cmm
    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_All, 
				     VMC_VMM_CSR_ADRS , VMC_VMM_RESET);

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_All, 
				     VMC_VMM_CSR_ADRS , VMC_VMM_RESET_CLEAR);

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_All, 
				     VMC_DCM_CSR_ADRS , VMC_VMM_RESET);

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_MemCtrl_All, 
				     VMC_DCM_CSR_ADRS , VMC_VMM_RESET_CLEAR);

    MicroSecDelay::wait ( 50 );
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::waitForBusyDone ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister
)
{
    const int           c_MaxTimeOut = 100000;
    int                 timeout      = c_MaxTimeOut;
    csc::UINT32   vmcVmmCsr0 	 = 0;
    csc::UINT32   vmcVmmCsr1	 = 0;

    std::stringstream   sout;

    while (1) {
		if (icPage == dpin96::Page_MemCtrl_All)
		{
			m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0, cmdStatusRegister, vmcVmmCsr0);
			m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_1, cmdStatusRegister, vmcVmmCsr1);
        	if ((( (vmcVmmCsr0 & VMC_VMM_BUSY) == 0) && ((vmcVmmCsr1 & VMC_VMM_BUSY) ==0)) || ( --timeout == 0)) break;
		}
		else
		{
			m_dpin96CardImp->readPageDPIN96Reg( icPage, cmdStatusRegister, vmcVmmCsr0);
        	if (( (vmcVmmCsr0 & VMC_VMM_BUSY) == 0) || ( --timeout == 0)) break;
		}
    	MicroSecDelay::wait ( 10000 );
        // CSCUtilImpl::DMD_wait(10 * 1.0e-3);
    }

    m_timeout   = c_MaxTimeOut - timeout;
    if ((vmcVmmCsr0 & VMC_VMM_BUSY) == 0)
	{
    	if ((vmcVmmCsr1 & VMC_VMM_BUSY) != 0)
		{
    		m_vmcVmmCsr = vmcVmmCsr1;
		}
		else
		{
    		m_vmcVmmCsr = vmcVmmCsr0;
		}

	}
	else
	{
    	m_vmcVmmCsr = vmcVmmCsr0;
	}

    if ( timeout <= 0 ) {
	initVmc ( );
	sout << "Timed out on waiting for job done." << endl;
        m_DCInterface->LogMessage(sout, keDCLOG_ALL);

	CSC::Diag::HwFailedAbortTestException 
	    abortExcep ( "CSCDpin96FpgaMemTestBaseClass::waitForBusyDone" ); 
	throw abortExcep;
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::vmcVmmStart ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister
)
{
    // enable the vmc vmm controller  to take control
    // of the ddram interface
    m_dpin96CardImp->writePageDPIN96Reg( icPage, cmdStatusRegister, VMC_VMM_START );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::vmcVmmDone ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister
)
{
    // clear the enable which allows the vmc vmm to take control
    // of the ddram interface
    m_dpin96CardImp->writePageDPIN96Reg( icPage, cmdStatusRegister, VMC_VMM_DONE );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::vmcVmmClearCmds ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister
)
{
    // clear the commands 
    m_dpin96CardImp->writePageDPIN96Reg( icPage, cmdStatusRegister, 0 );
}


/*-----------------------------------------------------------------------------
 *
 *
 */
vecMemDepth
CSCDpin96FpgaMemTestBaseClass::checkVectorDepth ( )
{

   	csc::UINT32  regData;

	// Check memory controller 0 is sufficient
    m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_MemCtrl_0, VMC_VLC_CSR_ADRS, regData );

	// All three bits must be set to 1 for 64M
	if ((regData & VMC_VLC_CSR_RAM_TYPE)&&(regData & VMC_VLC_CSR_64M_VEC)&&(regData &  VMC_VLC_CSR_VEC_DEPTH))
	{
    	return VEC_DEPTH_64M;
	}
	else
	{
    	return VEC_DEPTH_32M;
	}
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::setVmcVmmStartEndAddress ( 
  unsigned int          icPage,
  unsigned int          startAdrsRegister,
  unsigned int          endAdrsRegister,
  unsigned int          startAddress,
  unsigned int          endAddress 
)
{
    assert ( startAddress < c_VMM_MemSize && endAddress < c_VMM_MemSize );

    m_dpin96CardImp->writePageDPIN96Reg ( icPage, startAdrsRegister, startAddress );
    m_dpin96CardImp->writePageDPIN96Reg ( icPage, endAdrsRegister, endAddress );
}


void
CSCDpin96FpgaMemTestBaseClass::vmcVmmDoneAndClear ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister
)
{
    vmcVmmDone ( icPage, cmdStatusRegister );
    vmcVmmClearCmds ( icPage, cmdStatusRegister );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::vmcVmmExecuteCmd ( 
  unsigned int  icPage,
  unsigned int  cmdStatusRegister,
  unsigned int  startAdrsRegister,
  unsigned int  endAdrsRegister,
  unsigned int  cmd,
  unsigned int  startAddress,
  unsigned int  endAddress,
  bool          clear
)
{
    // clear the error count register
    m_dpin96CardImp->writePageDPIN96Reg ( icPage, VMC_VMM_ERROR_COUNT_ADRS, 0 );
    m_dpin96CardImp->writePageDPIN96Reg ( icPage, VMC_DCM_ERROR_COUNT_ADRS, 0 );

    m_dpin96CardImp->writePageDPIN96Reg ( icPage, cmdStatusRegister, cmd );

    setVmcVmmStartEndAddress ( icPage, startAdrsRegister, endAdrsRegister, 
			       startAddress, endAddress );

    vmcVmmStart ( icPage, cmdStatusRegister );

    waitForBusyDone ( icPage, cmdStatusRegister );

    if ( clear ) vmcVmmDoneAndClear ( icPage, cmdStatusRegister );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::injectError (
  unsigned int  icPage,
  unsigned int  failAddress,
  unsigned int  memFlags
)
{
    vector<unsigned int> readData;
    readAVmmVector ( icPage, failAddress , readData );

    for ( size_t i = 0 ; i < readData.size ( ); ++i ) {
	if ( (memFlags & ( 1 << i )) != 0 ) readData[ i ] = ~readData[ i ];
    }

    writeAVmmVector ( icPage, failAddress , readData );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void 
CSCDpin96FpgaMemTestBaseClass::reportAtestResult ( bool testPassed )
{
    teDcState cmd = 
	m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( testPassed );

    if ( keCMD_STOP == cmd ) {
	CSC::Diag::AbortTestException abortExcep ( "User requested to stop" ); 
	throw abortExcep;
    } else if ( keCMD_MAX_FAIL == cmd ) {
	CSC::Diag::MaxFailAbortTestException 
	    abortExcep("Maximum allowed error count reached");
	throw abortExcep;
    }
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::checkRegisterValue ( 
  bool&              overAllTestPassed,
  unsigned int       address,
  unsigned int       expectedValue,
  unsigned int       actualValue,
  unsigned int       mask,
  int				 testID,
  const std::string& dataName
)
{
    bool passed = true;

    if ( dataName.size ( ) != 0 ) {
	m_diagDisplayUtil->setDisplayDataName( true );
	m_diagDisplayUtil->setDataName ( dataName );
    }
	
	char buff[60] = "";
	sprintf(buff, "0x%x", address);
	
	if ( CSC::Diag::keCalDiagPass !=
		m_diagDisplayUtil->compareAndDisplayExpectDataDlog(expectedValue, 
						       actualValue, mask, testID, dataName.c_str(), buff)) {
		passed = false;
		overAllTestPassed = false;
    }

    m_diagDisplayUtil->setDisplayDataName( false );

    reportAtestResult ( passed );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
class DataPrinter {
public:
    DataPrinter ( ostream& stream ) : m_stream ( stream ) { ; }
    void operator() (unsigned int data ) {
	m_stream << hex << setw(8) << data << dec << " ";
    }

    ostream& stream ( ) { return m_stream; }

private:
    ostream& m_stream;
};

/*-----------------------------------------------------------------------------
 *
 *
 */

bool
CSCDpin96FpgaMemTestBaseClass::compareAndDisplay (
  unsigned int          address,
  vector<unsigned int>& expectedData,
  vector<unsigned int>& actualData
)
{
	assert ( expectedData.size ( ) == actualData.size ( ) );

	// Checking is vectors elements are equal
	bool passed = ( expectedData == actualData );

	if(!passed){
        if(m_failCount < m_maxFailCount){
            stringstream     stringStream;
            DataPrinter      data_printer( stringStream );

            data_printer.stream() << " 0x" << setfill ( '0' )
                << hex  << setw( 8 ) << address
				<< dec << setfill(' ') <<  "(" << setw( 10 ) << address << ")"
				<< ": 0x" << setfill ( '0' );
            for_each ( expectedData.rbegin ( ), expectedData.rend ( ), data_printer );

            data_printer.stream() << endl << setfill( ' ' )
				<< setw( 27 ) << "-F-           Read Data: 0x" << setfill('0');
            for_each ( actualData.rbegin ( ), actualData.rend ( ), data_printer );

            data_printer.stream() << setfill( ' ' ) << endl;

            m_DCInterface->m_dlog->DLogTestMessage(1,stringStream.str().c_str());
        }
        m_failCount++;
	}else{
        m_passCount++;
    }
    
	return passed;
}

void CSCDpin96FpgaMemTestBaseClass::initCounter(int maxFailCount){

    m_maxFailCount = maxFailCount;

    m_totalCount    = 0;
    m_failCount     = 0;
    m_passCount     = 0;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void 
CSCDpin96FpgaMemTestBaseClass::verifyDramData ( 
  bool&                 overAllTestPassed,
  unsigned int          icPage,
  vector<unsigned int>& dataArg,
  UnaryOperator&        unaryOperator,
  unsigned int          startAddress,
  unsigned int          numberOfVectorsToVerify,
  const char*           comment,
  bool                  updateDataArg  
)
{

	//This functions is no longer avaliable
    /*if ( 0 == m_numberOfTimesTestIsRun ) {
	m_DCInterface->SetProgressText("Checking Dram Data :");
	m_DCInterface->SetProgressState(0.0);
    }*/
    initCounter();

    UnaryOperatorWrapper unaryOperatorWrapper ( &unaryOperator );

    setVmmVectorStartAddress ( icPage, startAddress );

    vector<unsigned int> localData ( dataArg );

    vector<unsigned int>& expectData = updateDataArg ? dataArg : localData;
    
    m_totalCount += numberOfVectorsToVerify;

    for ( unsigned int i = 0 ; i < numberOfVectorsToVerify ; ++i ) {

	vector<unsigned int> readData;

 	readAVmmVector ( icPage, readData );

	bool equal = compareAndDisplay ( i + startAddress,
                                        expectData, readData );

    /*if ( numberOfVectorsToVerify < 1000000 || false == equal )
        m_diagDisplayUtil->logOutPut ( stringStream,
                                        equal ? keDCLOG_PASS : keDCLOG_FAIL );*/

 	if ( false == equal ) overAllTestPassed = false;

	if ( numberOfVectorsToVerify < 1000000 || false == equal )
	    reportAtestResult ( equal );

	incrementVmcVectorAddress ( icPage );

	if ( numberOfVectorsToVerify < 1000000 || (i % 1000) == 0 ) {
	    double totalNumberOfVectors = numberOfVectorsToVerify *
                        m_numberOfTimeTestIsToBeRun ;
	    double currentVectorNumber  =  i +
                        ( numberOfVectorsToVerify * m_numberOfTimesTestIsRun );
	    double percentage           = 100.0 *
                        ( currentVectorNumber / totalNumberOfVectors);
	    /*m_DCInterface->SetProgressState( percentage );*/
	    m_lastPercentage = percentage;
	}

	for_each ( expectData.begin ( ), expectData.end ( ),
                                                unaryOperatorWrapper );
    }
    m_DCInterface->m_dlog->DLog(
        m_DCInterface->m_dlog->getTestID(),
        comment,
        m_passCount,
        m_totalCount,
        m_totalCount,
        U_INT,
        " Passed Address Count",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::runAtest (
  bool&                 overAllTestPassed,
  unsigned int          icPage,
  TestFuncPtr           testFunc
)
{
    static bool displayTestNumber = false;

    m_lastPercentage = -1;


    unsigned int numberOfStartAddress = 64;
    unsigned int numberOfVectorsToSweep = 64;

    getArg ("numberOfStartAddress", numberOfStartAddress );
    getArg ("numberOfVectorsToSweep", numberOfVectorsToSweep );

    m_numberOfTimeTestIsToBeRun = numberOfStartAddress * numberOfVectorsToSweep;
    m_numberOfTimesTestIsRun    = 0;

    for ( unsigned int i = 0 ; i < numberOfStartAddress; ++i ) {

	unsigned int numOfVec = 2;
	unsigned int vecSweepNumber = 0;

	for ( ; 
              vecSweepNumber < numberOfVectorsToSweep; 
              ++numOfVec, ++vecSweepNumber ) {

	    unsigned int startAddress =
                                (numOfVec & 1 ) ? i : c_VMM_MemSize - numOfVec;
	    setArg ("startAddress", startAddress );
	    setArg ("numberOfVectors", numOfVec  );

	    if ( displayTestNumber ) {
			std::stringstream sout;
			sout << " i = " << i 
				<< " start address = 0x" << hex << startAddress << dec
				<< " numOfVec = " << numOfVec << endl;
			m_DCInterface->LogMessage(1,sout);
	    }
	    (this->*testFunc) ( overAllTestPassed, icPage );
	    m_numberOfTimesTestIsRun++ ;

	}
    }

    m_numberOfTimeTestIsToBeRun = 1;
    m_numberOfTimesTestIsRun    = 0;

    m_lastPercentage = -2;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDpin96FpgaMemTestBaseClass::displaySubTitle ( 
  const std::string& subtitle,
  unsigned int       startAddress,
  unsigned int       numberOfVectors 
)
{
    stringstream strStream;

    strStream << subtitle 
	      << " Start Address 0x" << hex << startAddress << dec
	      << " Number Of Vectors " << numberOfVectors ;

    //m_diagDisplayUtil->displaySubTitle ( strStream.str ( ) );

}
