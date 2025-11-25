//
//*******************************************************************
//
//	$Workfile: BPMI2cInterfaceImp.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
//
//-------------------------------------------------------------------
#include <vector>
#include <iostream>

#include "OutputImpl.h"
#include "UtilImpl.h"

#include "BPMI2cInterfaceImp.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include <cassert>


using namespace csc;
using namespace std;
using namespace CSC::Services::Dibu;
using namespace LTXC;

static unsigned int bpmVersion121 = 0x10201;
//static unsigned int bpmVersion131 = 0x10301;

BPMI2cInterfaceImp::BPMI2cInterfaceImp ( Core::InstrumentInfo const * instInfo,
					 csc::UINT32       module,
					 csc::UINT32       slot ) :
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
    m_pInstInfo  = instInfo;
    m_module     = module;
    m_slot       = slot;

    m_bpmAccessAble = getVersionInfo ( m_module, m_versionInfo );

    if ( m_bpmAccessAble ) setModuleNumber ( module, module );
}


/*
 * This routine
 */
BPMI2cInterfaceImp::~BPMI2cInterfaceImp ( )
{

}

/*
 * This routine
 */
void
BPMI2cInterfaceImp::init ( unsigned int module,
			   unsigned int )
{
    std::vector<unsigned int> vSlot;

    unsigned int slot;
    for ( slot = 0 ; slot <= 2 ; ++slot ) vSlot.push_back ( slot );
    setInstrumentFailGroup ( module, vSlot, 1 );

    for (  ; slot <= 9 ; ++slot ) {
	setInstrumentFailGroup ( module, slot, slot - 1);
    }

    vSlot.clear ( );
    for ( slot = 0 ; slot <= 9 ; ++slot ) vSlot.push_back ( slot );

    setInstrumentFailMask ( module, vSlot, true );

    bool allowInterModuleTrigger = false;
    setInterModuleTriggerMask ( module, allowInterModuleTrigger );
}

/*
 * This routine
 */
bool 
BPMI2cInterfaceImp::isBpmAccessable ( unsigned int module )
{
    return m_bpmAccessAble;
}


/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setInstrumentFailMask ( unsigned int module,
					unsigned int slot,
					bool         instrumentMaskState )
{
    std::vector<unsigned int> vSlot;
    vSlot.push_back ( slot );
    
    return setInstrumentFailMask ( module, vSlot, instrumentMaskState );
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setInstrumentFailMask ( unsigned int              module,
					const std::vector<unsigned int>& vSlot,
					bool                             instrumentMaskState )
{

    const bool OK = true;

    // read the current state of the fail masks
    unsigned int failMask_1 = 0;
    bool status = readBpmReg ( module, BpmFailMask1Adrs, failMask_1 );

    unsigned int failMask_2 = 0;
    if ( OK == status ) status = readBpmReg ( module, BpmFailMask2Adrs, failMask_2 );

    unsigned int failMask = ( failMask_2 << 8 ) | failMask_1;

    // modify the fail masks accoring to what the user wants
    if ( OK == status ) {

	std::vector<unsigned int>::const_iterator itor;
	for (  itor = vSlot.begin ( ) ; itor != vSlot.end ( ); ++itor ) {
	    unsigned int slot = *itor;
	    assert ( slot >= 0 && slot <= 9 );
	    failMask = ( failMask & ~( 1 << slot ) ) | 
		( (instrumentMaskState ? 1 : 0 ) << slot ) ;
	}

    }

    // if the fail mask for slots 0 - 7 has changed send it to the bpm
    if ( OK == status && ( ( failMask & 0xFF ) != failMask_1 ) ) {
	status = writeBpmReg ( module, BpmFailMask1Adrs, failMask & 0xFF );
    }

    // if the fail mask for slots 8 and 9 has changed send it to the bpm
    if ( OK == status && ( (( failMask >> 8 ) & 0xFF ) != failMask_2 ) ) {
	status = writeBpmReg ( module, BpmFailMask2Adrs, failMask >> 8 );
    }

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentFailMask ( unsigned int module,
					unsigned int slot,
					bool&        instrumentMaskStateOn )
{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    // the mask for slot 0 - 7 is in BpmFailMask1Adrs
    // and the mask for slot 8 and 9 in BpmFailMask2Adrs

    unsigned int adrs = slot <= 7 ?  BpmFailMask1Adrs : BpmFailMask2Adrs;

    unsigned int failMask;

    bool status = readBpmReg ( module, adrs, failMask );

    if ( OK == status ) {

	int shift = (slot <= 7 ? slot : slot - 8 );

	instrumentMaskStateOn = ( failMask & ( 1 << shift ) ) != 0;
    }

    return status;
}


/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setModuleNumber ( unsigned int module,
				      unsigned int moduleNumber )
{
    assert (  module >= 0 && module <= 3 );

    if ( m_versionInfo  <= bpmVersion121 ) return true;

    return writeBpmReg ( module, BpmModuleIdAdrs, 
			 moduleNumber == 0 ? 1 : 0 );
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getModuleNumber ( unsigned int  module,
				      unsigned int& moduleNumber )
{
    assert (  module >= 0 && module <= 3 );

    moduleNumber = 0;
    if ( m_versionInfo  <= bpmVersion121 ) return true;

    bool status;
    status = readBpmReg ( module, BpmModuleIdAdrs, moduleNumber );

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setInterModuleTriggerMask ( unsigned int module,
						bool         allowInterModuleTrigger )
{
    assert (  module >= 0 && module <= 3 );

    if ( m_versionInfo  <= bpmVersion121 ) return true;

    return writeBpmReg ( module, BpmTriggerMaskAdrs , 
			 allowInterModuleTrigger ? 1 : 0 );
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInterModuleTriggerMask ( unsigned int module,
						bool&       allowInterModuleTrigger )
{
    assert (  module >= 0 && module <= 3 );

    allowInterModuleTrigger = false;

    if ( m_versionInfo  <= bpmVersion121 ) return true;

    bool status;
    unsigned int data;
    status = readBpmReg ( module, BpmTriggerMaskAdrs, data );
    allowInterModuleTrigger = ( data == 0 ? false : true );

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setInstrumentFailGroup ( unsigned int module,
					     unsigned int slot, 
					     unsigned int failGroupNumber )
{

    assert ( slot >= 0 && slot <= 9 );

    writeBpmReg ( module, BpmFailGroup0Adrs + slot , failGroupNumber );

    return true;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setInstrumentFailGroup ( unsigned int                     module,
					 const std::vector<unsigned int>& vSlot,
					     unsigned int                     failGroupNumber )
{
    bool didSetInstrumentFailGroup = true;

    assert ( failGroupNumber >= 0 && failGroupNumber <= 15 );

    std::vector<unsigned int>::const_iterator itor = vSlot.begin ( );
    for (  ; didSetInstrumentFailGroup && itor != vSlot.end ( ); ++itor ) {
	unsigned int slot = *itor;
	assert ( slot >= 0 && slot <= 9 );
	didSetInstrumentFailGroup = writeBpmReg ( module, BpmFailGroup0Adrs + slot , 
			failGroupNumber );
    }

    return didSetInstrumentFailGroup;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentFailGroup ( unsigned int module,
					 unsigned int slot, 
					     unsigned int& groupNumber )
{
    assert ( slot >= 0 && slot <= 9 );
    return readBpmReg ( module, BpmFailGroup0Adrs + slot, groupNumber );
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setSfailTestDiag ( unsigned int module,
					  unsigned int slot, 
					  bool         sFail )
{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiSfail = 0;
    bool status = getSfailTestDiag ( module, uiSfail );

    if ( OK == status ) {
	uiSfail = ( uiSfail & ~(1 << slot ) ) | ( sFail ? 1 : 0 );
	status = setSfailTestDiag ( module, uiSfail );
    }    


    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setSfailTestDiag ( unsigned int module,
					  unsigned int sFail )
{
    const bool OK = true;

    bool status = writeBpmReg ( module, BpmSFail1TestDiagAdrs, sFail & 0xFF );

    if ( OK == status ) {
	status = writeBpmReg ( module, BpmSFail2TestDiagAdrs, 
			       ( sFail >> 8 ) & 0xFF );
    }

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getSfailTestDiag ( unsigned int  module,
					  unsigned int slot, 
					  bool&        sFail )
{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiSfail;
    bool status = getSfailTestDiag ( module, uiSfail );

    if ( OK == status ) sFail = ((uiSfail & ( 1 << slot ) ) == 1);

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getSfailTestDiag ( unsigned int  module,
					  unsigned int& sFail ) 
{
    const bool OK = true;
    bool status;

    unsigned int lowSfail;
    status = readBpmReg ( module, BpmSFail1TestDiagAdrs, lowSfail );

    unsigned int highSfail;
    if (  OK == status ) {
	status = readBpmReg ( module, BpmSFail2TestDiagAdrs, highSfail );
    }

    sFail = ( (highSfail << 8 ) | lowSfail );

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentSfail ( unsigned int module,
					    unsigned int slot, 
					    bool&        sFail )
{
    const bool OK = true;

    bool status;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiSfail = 0;
    status = getInstrumentSfail ( module, uiSfail );

    if ( OK == status ) {
	sFail = ( uiSfail >> slot) & 1;
    }    

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentSfail ( unsigned int  module,
					    unsigned int& sFail )
{
    const bool OK = true;

    unsigned int lowSfail = 0;
    bool status = readBpmReg ( module, BpmPFail1ReadBackAdrs, lowSfail );

    unsigned int highSfail = 0;
    if (  OK == status ) {
	status = readBpmReg ( module, BpmPFail2ReadBackAdrs, highSfail );
    }

    sFail = ( (highSfail << 8 ) | lowSfail );

    return status;
}


/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setPfailTestDiag ( unsigned int module,
					  unsigned int slot, 
					  bool         pFail )
{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiPfail = 0;
    bool status = getPfailTestDiag ( module, uiPfail );

    if ( OK == status ) {
	uiPfail = ( uiPfail & ~(1 << slot ) ) | ( pFail ? 1 : 0 );
	status = setPfailTestDiag ( module, uiPfail );
    }    


    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::setPfailTestDiag ( unsigned int module,
					  unsigned int pFail )
{
    const bool OK = true;

    bool status = writeBpmReg ( module, BpmPFail1TestDiagAdrs, pFail & 0xFF );

    if ( OK == status ) {
	status = writeBpmReg ( module, BpmPFail2TestDiagAdrs, 
			       ( pFail >> 8 ) & 0xFF );
    }

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getPfailTestDiag ( unsigned int  module,
					  unsigned int slot, 
					  bool&        pFail )

{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiPfail;
    bool status = getPfailTestDiag ( module, uiPfail );

    if ( OK == status ) pFail = ((uiPfail & ( 1 << slot ) ) == 1);

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getPfailTestDiag ( unsigned int  module,
					  unsigned int& pFail ) 
{
    const bool OK = true;
    bool status;

    unsigned int lowPfail;
    status = readBpmReg ( module, BpmPFail1TestDiagAdrs, lowPfail );

    unsigned int highPfail;
    if (  OK == status ) {
	status = readBpmReg ( module, BpmPFail2TestDiagAdrs, highPfail );
    }

    pFail = ( (highPfail << 8 ) | lowPfail );

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentPfail ( unsigned int module,
					    unsigned int slot, 
					    bool&        pFail )
{
    const bool OK = true;

    assert ( slot >= 0 && slot <= 9 );

    unsigned int uiPfail = 0;
    bool status = getInstrumentPfail ( module, uiPfail );

    if ( OK == status ) { 
	pFail = ( uiPfail >> slot) & 1;
    }    

    return status;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::getInstrumentPfail ( unsigned int module,
					    unsigned int pFail )
{
    const bool OK = true;
    bool status;

    unsigned int lowPfail;
    status = readBpmReg ( module, BpmPFail1ReadBackAdrs, lowPfail );

    unsigned int highPfail;
    if (  OK == status ) {
	status = readBpmReg ( module, BpmPFail2ReadBackAdrs, highPfail );
    }

    pFail = ( (highPfail << 8 ) | lowPfail );

    return status;
}


/*
 * This routine
 */
bool 
BPMI2cInterfaceImp::setGlobalFailTestMask ( unsigned int module,
					       bool         failTestMask )
{
    return writeBpmReg ( module, BpmFailTestDiagAdrs, failTestMask );
}

/*
 * The global sfail and pfail can be routed to two test points.
 * This routine sets the fail group that is routed to the test 
 * points.If fail group is set to 0 or 15 the test points will be
 * forced to low.
 */
bool
BPMI2cInterfaceImp::setTestPointFailGroup ( unsigned int module,
					       int         failGroupNumber )
{
    assert ( failGroupNumber >= 0 && failGroupNumber <= 15 );
    return writeBpmReg ( module, BpmFailTestPointAdrs, failGroupNumber );
}

/*
 * This routine 
 */
bool 
BPMI2cInterfaceImp::getVersionInfo (  unsigned int  module,
					 unsigned int& versionInfo )
{
    bool gotVersionInfo = true;
    
    unsigned int BpmVersionInFoRegAdrs[ 3 ] = { BpmVersionInFoReg1Adrs,
						BpmVersionInFoReg2Adrs,
						BpmVersionInFoReg3Adrs };

    versionInfo = 0;

    for ( int i = 0 ; i < 3 && gotVersionInfo ; i++ ) {

	unsigned int data;

	gotVersionInfo = readBpmReg ( module, BpmVersionInFoRegAdrs[ i ], data );

	versionInfo |= ( data & 0xFF ) << ( i * 8 );
    }

    return gotVersionInfo;
}
/*
 * This routine gets the event numbers available in
 * the system. Events 0 - 5 are general events
 *             Event  6 is the sfail event
 *             Event  7 is the pfail event
 */
void
BPMI2cInterfaceImp::getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector )
{
    for ( int event = 0 ; event < 8; ++event ) {
	eventsVector.push_back ( event );
    }
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::writeBpmReg ( unsigned int  module, 
				  unsigned int  adrs,
				  unsigned int  data )
{
    const  bool OK   = true;

    // enable the i2c bibu core
    enableI2cCore ( DibuBiI2cCtrlAdrs );

    // because of the change to a dibu per module the module address 
    // that we ship to the hardware is channed to 0 always.
    module = 0;

    // Send the module we are talking to
    writeReg ( DibuBiI2cTxRxAdrs, module );
    writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_START_TRANSACTION | I2C_CMD_WRITE_TO_SLAVE );

    csc::UINT32 csr = 0;

    bool writeStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );

    if ( OK == writeStatus ) {
	// Send to the slave the register address and Write command
	writeReg ( DibuBiI2cTxRxAdrs, ( adrs << 1 ) | I2C_WRITE_ADRS );
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_WRITE_TO_SLAVE );

	writeStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    // send the read command
    if ( OK == writeStatus ) {
	writeReg( DibuBiI2cTxRxAdrs, data );
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_WRITE_TO_SLAVE );

	writeStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    if ( OK == writeStatus ) {
	// inform the slave we are done
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_STOP_TRANSACTION );
	waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    // disable the bi i2c core
    disableI2cCore ( DibuBiI2cCtrlAdrs );

    return writeStatus;
}

/*
 * This routine
 */
bool
BPMI2cInterfaceImp::readBpmReg ( unsigned int  module, 
				 unsigned int  adrs,
				 unsigned int& data )
{
    const bool OK    = true;


    // enable the i2c bibu core
    enableI2cCore ( DibuBiI2cCtrlAdrs );

    // because of the change to a dibu per module the module address 
    // that we ship to the hardware is channed to 0 always.
    module = 0;

    // Send the module we are talking to
    writeReg ( DibuBiI2cTxRxAdrs, module );
    writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_START_TRANSACTION | I2C_CMD_WRITE_TO_SLAVE );

    csc::UINT32 csr = 0;

    bool readStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );

    if ( OK == readStatus ) {
	// Send to the slave the register address and Write command
	writeReg ( DibuBiI2cTxRxAdrs, ( adrs << 1 ) | I2C_READ_ADRS );
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_WRITE_TO_SLAVE );

	readStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    // send the read command
    if ( OK == readStatus ) {
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_READ_FROM_SLAVE );

	readStatus = waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    if ( OK == readStatus ) {

   	csc::UINT32 tempData = data;
	readReg( DibuBiI2cTxRxAdrs, tempData, 0.0 );
	data = tempData & 0xFF;


	// inform the slave we are done
	writeReg ( DibuBiI2cCSRAdrs, I2C_CMD_STOP_TRANSACTION );
	waitForI2cEndOfDataTransfer ( DibuBiI2cCSRAdrs, csr );
    }

    // disable the bi i2c core
    disableI2cCore ( DibuBiI2cCtrlAdrs );

    return readStatus;
}

bool
BPMI2cInterfaceImp::enableI2cCore ( unsigned int I2cCtrlAdrs )
{
    csc::UINT32 data = 0;

    // enable the bi i2c core
    writeReg ( I2cCtrlAdrs, DibuI2cEnable ); 

    // make sure the core is enabled
    readReg ( I2cCtrlAdrs, data );

    assert ( (data & 0xFF ) == DibuI2cEnable);

    return ( data & DibuI2cEnable) ;    
}

bool
BPMI2cInterfaceImp::disableI2cCore ( unsigned int I2cCtrlAdrs )
{
    csc::UINT32 data = 0;

    // enable the bi i2c core
    writeReg ( I2cCtrlAdrs, DibuI2cDisable );

    // make sure the core is enabled
    readReg ( I2cCtrlAdrs, data );

    assert ( (data & 0xFF ) == DibuI2cDisable);

    return ( data & DibuI2cEnable) ;    
}

bool
BPMI2cInterfaceImp::waitForI2cEndOfDataTransfer ( unsigned int I2cCSRAdrs, 
						  csc::UINT32& csr )
{
    int i;

    for ( i = 0; i <= 100 && I2cTransferInProgress ( I2cCSRAdrs, csr ); i++ ) {
	;
    }

    // return the status of the wait. The status is ok if 
    // 1) the transfer was done within the given time and
    // 2) we got back an ack
    return ( i <= 100 && csr & I2C_STAT_ACK_MASK ) == I2C_STAT_ACK ;
}


bool 
BPMI2cInterfaceImp::I2cTransferInProgress ( unsigned int I2cCSRAdrs,
					    csc::UINT32& csr )
{
    readReg ( I2cCSRAdrs, csr );
    
    return ( csr & I2C_STAT_TIP_MASK ) == I2C_STAT_TRANSFER_IN_PROGRESS_SET;
}

/*
 * This routine reads a register and returns the value 
 * in the argument data.
 */
void BPMI2cInterfaceImp::readReg (  csc::UINT32  address,
			     csc::UINT32& data,
			     double       time )
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    data = reg.read(address);

    // if time is 0, no wait
    if (time > 0) {
        CSCUtilImpl::DMD_wait( time * 1.0e-6 );
    } else if (time < 0){
        CSCUtilImpl::DMD_wait( defaultDelay * 1.0e-6);
    }
}


/*
 * This routine writes the given data to the given register.
 */
void BPMI2cInterfaceImp::writeReg( csc::UINT32 address,
			    csc::UINT32 data,
			    double      time )
{

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(address & 0x1FFFFF, data);

    // if time is 0, no wait
    if (time > 0) {
        CSCUtilImpl::DMD_wait( time * 1.0e-6);   
    } else if (time < 0){
        CSCUtilImpl::DMD_wait(defaultDelay * 1.0e-6);   
    }
}
