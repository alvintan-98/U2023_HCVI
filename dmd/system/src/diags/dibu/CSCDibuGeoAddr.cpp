

/*------------------------------------------------------------------------------
 *   Test Module:  CSCDibuGeoAddr.cpp
 *
 *   Date Created: 12/04/2007
 *
 *   Test Description:
 *
 *        This test reads the under test DIBU instrument BI_REV register to verify
 *        Geographical Address (GA) for the DIBU plugged-in at this slot. The GA 
 *        is equal to physical slot number plus one. A bit group of 5 bits (24- 28) 
 *        in this register are dedicated to hold GA information. The read-back data
 *        from this register is compared to the slot number returns by the config 
 *        object to determine pass/fail test result.
 *
 *    Test Setup Requirement:
 *
 *        A DIBU instrument is installed at the back plane test slot.
 *
 *------------------------------------------------------------------------------
 */

#include <CSCDibuGeoAddr.h>
#include <vector>
#include <utility>

#include <iostream>
#include <string>
#include <sstream>

#include "TestIDRegistryDibu.h"


#include "CSCDibuDiagVerify.h"


#include "testerbus/manager/TesterBusIf.h"

//------------------------------------------------------------------------------
//
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Diag;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;

/*------------------------------------------------------------------------------
 *
 *
 */
CSCDibuDiagGeographicAdrs::CSCDibuDiagGeographicAdrs(int slot, CTaskBase *dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )
{
    init(slot);

	m_dcInterface = dcInterface;
}



/*------------------------------------------------------------------------------
 *
 *
 */
CSCDibuDiagGeographicAdrs::~CSCDibuDiagGeographicAdrs ( )
{

}

/*------------------------------------------------------------------------------
 *
 *
 */
void
CSCDibuDiagGeographicAdrs::setupResultDisplay ( )
{
    // inform the display manager that the title has has
    // not been displayed
    m_hdrDisplayedFlag = 0;

    // inform the display manager 
    // when displaying the result we do not want to 
    // display the address
    m_diagDisplayUtil->setDisplayAddress ( false );

    // inform the display manager 
    // when displaying the result we want to 
    // show the name
    m_diagDisplayUtil->setDisplayDataName ( true );

    // inform the display manager 
    // what the name of the data is
    m_diagDisplayUtil->setDataName ( "Geographic Adddress" );

}

/*------------------------------------------------------------------------------
 *
 *
 */
int
CSCDibuDiagGeographicAdrs::checkGeographicAddress ( )
{
    csc::UINT32  dibuBI_Rev = 0x0;
    csc::UINT32  regData    = 0x0;

    setupResultDisplay ( );

    m_DIBUCardImp->readReg(dibuBI_Rev,regData);

    unsigned int geographicAddress = (regData & 0x0F000000) >> 24;
    
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    unsigned int expectedAdrs = translator.systemSlot2physicalCageSlot(m_currentSlot, module) + 1;

	displayOneCompareResultOSI ( 0, m_currentSlot, 0, "Geographic Address", expectedAdrs, geographicAddress);

    return ( expectedAdrs ==  geographicAddress) ? 
	keTR_PASSED : keTR_FAILED;
}

/*------------------------------------------------------------------------------
 *
 *
 */
int
CSCDibuDiagGeographicAdrs::runTest( )
{
    int taskResult = keTR_NONE;

//    m_strStrm << "\t ---------------------------------------------------------------" << endl;
//    m_strStrm << "\t     Verify the geographicaddress of dibu in " << endl;
//    m_strStrm << "\t     Slot " << m_currentSlot << endl; 
//    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl;


    try {
//	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
	
	taskResult = checkGeographicAddress (  );

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult =  keTR_ABORTED;
    } catch ( ... ) {
	taskResult = keTR_ABORTED;
    }

    return taskResult;
}


/*------------------------------------------------------------------------------
 *
 *
 */
void
CSCDibuDiagGeographicAdrsWrapper::registerTask()
{

#	if (0)
    Register("Geographic Address Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Verify whether DIBU card can report its own location correct.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
#	endif

}

/*------------------------------------------------------------------------------
 *
 *
 */
int 
CSCDibuDiagGeographicAdrsWrapper::runTask()
{
    int taskResult = keTR_ABORTED;

    int iSlot;

    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation(vSlot);
    if((vSlot.size() < 1))
    {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dlog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
    }

    m_dlog->useRegistry(localRegistryDibu);
    m_dlog->DLogTestTitle("Geographic Address Test"); 

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

    	try {
       
			CSCDibuDiagGeographicAdrs myNewDibu(iSlot, this);

			taskResult = myNewDibu.runTest ( );

    	} catch (CSCErrorException  &e)  {
			cerr << e.getMessage().c_str();
			cerr << e.getInternalMessage().c_str();
    	} catch (exception  &e)  {
			cerr << e.what() << endl;
    	}
	}

    return taskResult;

}

