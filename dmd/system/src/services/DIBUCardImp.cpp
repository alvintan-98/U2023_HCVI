//
//*******************************************************************
//
//	DIBUCardImp.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// Version: 1.0
// 
//
//-------------------------------------------------------------------

#include "UtilImpl.h"
#include "DIBUCardImp.h"
#include "CSCEventTypeUtils.h"
#include "idTranslations.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h" 

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace csc;
using namespace std;
using namespace CSC::Services::Dibu;
using namespace CSC::DMD;
using namespace LTXC;

// do not change the order of this array. A number of functions
// depend on the given order.
csc::UINT32 DIBUCardImp::s_cbitsAddress[ NUM_OF_CBIT_REGS ] = { DibuHiHiCbitAdrs,
								   DibuHiLoCbitAdrs,
								   DibuLoHiCbitAdrs,
								   DibuLoLoCbitAdrs };


eBackPlaneTriggerLineType   DIBUCardImp::s_backPlaneTriggerLineType = eUnIntialized;

static bool DebugPrint = false;

/////////////////////////////////////////////////////////////////////////////////

// the private constructor, protected from being called
DIBUCardImp::DIBUCardImp():
    CSCCardImpBase() 
{
    m_spiFreq = 25 * 1.0e+6;    //  25MHz
    m_spiXFerLen = 1;           //  1 bit
    m_spiTimeout = 2 * m_spiXFerLen * 1/m_spiFreq;   //  2 * 1/frequency(25MHz) * transfer length(1bit)
//cout << "Constructor1" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
}

DIBUCardImp::DIBUCardImp ( Core::InstrumentInfo const * instInfo,
			   csc::UINT32       slot,
			   std::string       resName) :
    CSCCardImpBase(instInfo, slot, csc::keInstrumentType_DIBU, resName),
    m_BpmInterface ( 0 ),
    m_thmbinterface(0) 
{
    m_spiFreq = 25 * 1.0e+6;    //  25MHz
    m_spiXFerLen = 1;           //  1 bit
    m_spiTimeout = 2 * m_spiXFerLen * 1/m_spiFreq;   //  2 * 1/frequency(25MHz) * transfer length(1bit)

    m_uiInstrumentType = csc::keInstrumentType_DIBU;

    m_pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface ( );

    DebugPrint = getenv("DIBU_DEBUG") != 0 ;

    m_DibuMaxTriggerNumber = DibuMaxTriggerNumber;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
    isBpmInterfaceSpi() ? createSpiInterface(instInfo, module, slotByModule) : createI2cInterface(instInfo, module, slotByModule);

    m_bpmAccessAble = m_BpmInterface->isBpmAccessable(module);
}


/*
 * This routine
 */
DIBUCardImp::~DIBUCardImp ( )
{
    delete m_BpmInterface;
    m_BpmInterface = 0;
    if (m_thmbinterface) {
        delete m_thmbinterface;
        m_thmbinterface = 0;
    }
}

//-----------------------------------------------------------------------------
//
void
DIBUCardImp::createSpiInterface ( LTXC::Core::InstrumentInfo const * instInfo,
				  unsigned int      mod,
				  unsigned int      slot )
{
    m_DibuMaxTriggerNumber      = DibuVer151maxTriggerNumber;
    m_BpmInterface              = new BPMSpiInterfaceImp ( instInfo, mod, slot );
    m_bkplTrigTristateStateCtrl = TrgBkplTristateOff;
    if (m_BpmInterface->isThmbPresent() && 0 == mod && 9 == slot ) {
	m_thmbinterface = new CSC::Services::THMB::THMBInterfaceImp(instInfo, 0);
    }
}

//-----------------------------------------------------------------------------
//
void
DIBUCardImp::createI2cInterface ( LTXC::Core::InstrumentInfo const * instInfo,
				  unsigned int      mod,
				  unsigned int      slot )
{
    m_BpmInterface = new BPMI2cInterfaceImp ( instInfo, mod, slot );
    m_bkplTrigTristateStateCtrl = TrgBkplTristateOn;
}

//-----------------------------------------------------------------------------
//
CSC::Services::BPMSpiInterfaceImp* 
DIBUCardImp::getSpiInterfaceImp ( )
{
    CSC::Services::BPMSpiInterfaceImp* spiInterfaceImp = 0;

    if ( isBpmInterfaceSpi ( ) ) {
	spiInterfaceImp = static_cast<BPMSpiInterfaceImp*>
	    (m_BpmInterface);
    }

    return spiInterfaceImp;
}


void DIBUCardImp::setBackPlaneTriggerLinesType ( )
{
    s_backPlaneTriggerLineType = eUnknown;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu, module;
    CSCMessageDriverInterface* msgDriver = CSCMessageDriverInterface::getInstance ( );
    for ( module = 0; module < 3; ++module ) {
        slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
        if (msgDriver->getInstInfoObj(slotDibu))
            break;
    }
    if ( 3 == module ) {
        slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
        CSCFatalServicesNoDibuException e;
        e.setFormattedMessage(e.getFormat(), slotDibu); 
        THROW_FORMAT(e);
    } 
	csc::UINT32 spiBpmInterface(msgDriver->readData(slotDibu, BpmInSlot9StatAdrs));
	s_backPlaneTriggerLineType = ( spiBpmInterface == 0 ) ? eBusBackPlane : eStarBackPlane;
}

bool 
DIBUCardImp::bpTriggerLinesAreStar ( )
{
    if ( s_backPlaneTriggerLineType == eUnIntialized ) setBackPlaneTriggerLinesType ( );
        return eStarBackPlane == s_backPlaneTriggerLineType;
}


/*
 * This routine
 */
bool
DIBUCardImp::isBpmInterfaceSpi ( )
{
    // the star backplane only uses spi interface to the bpm
    return  ( bpTriggerLinesAreStar ( ) ||
	( CSCTesterMode::getInstance( )->isTesterOnLine ( ) == false ));
}


/*
 * This routine 
 */
bool 
DIBUCardImp::isThmbPresent ( )
{
    return  BPMSpiInterfaceImp::isThmbPresent ( isBpmInterfaceSpi ( ) );
}

/*
 * This routine initializes the hardware
 * 1) issue a hardware reset
 * 2) turn off all cbits
 * 3) enable cbits
 * 4) enable scope test points
 */
void DIBUCardImp::init ( )
{
    hardwareReset ( );

    initCommon ( );

    initBPM ( );

    if (m_thmbinterface) {
        m_thmbinterface->resetTHMB();
    }
}


/*
 * This routine is called when a test program is loaded
 * see the comment for init
 */
void DIBUCardImp::loadInit ( )
{
    initCommon ( );
}

/*
 * This routine is called when a test program is loaded
 * see the comment for init
 */
void DIBUCardImp::unload ( )
{
    init ( );
}


void DIBUCardImp::initCommon ( )
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    int slotByModule(translator.systemSlot2physicalCageSlot(m_uiSlot, module));
    if (0 == module && 9 == slotByModule) closeBackPlanePwrRly();

    if ( isBpmInterfaceSpi ( ) ) {
	m_bkplTrigTristateStateCtrl = TrgBkplTristateOff;
    } else {
	m_bkplTrigTristateStateCtrl = TrgBkplTristateOn;
    }

    writeReg ( DibuBiTrigBackPlaneAdrs, m_bkplTrigTristateStateCtrl );

    // turn off all the cbits
    unsigned long long cbitValue = ~0LL;
    unsigned long long cbitMask  = ~0LL;
    setCBits ( cbitMask, cbitValue );

    enableCbits ( );
    enableScopeTestPoints ( );

    if ( m_bpmAccessAble ) {
	// turn off the fail diags mask.
	m_BpmInterface->setGlobalFailTestMask(module, 0);
    }
}

void DIBUCardImp::initBPM ( )
{
    if ( isBpmInterfaceSpi ( ) || m_bpmAccessAble ) {
	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	int module;
	int slotByModule(translator.systemSlot2physicalCageSlot(m_uiSlot, module));
	m_BpmInterface->init(module, slotByModule);
    } 
}

void
DIBUCardImp::turnTristateContrlOff ( )
{
    m_bkplTrigTristateStateCtrl = TrgBkplTristateOff;
    writeReg ( DibuBiTrigBackPlaneAdrs, m_bkplTrigTristateStateCtrl );
}


/*
 * This routine is a helper function to sot and eot
 * it is called at start of test and end of test.
 * 1) it turns all cbits off
 * 2) it disconnects the cal relay
 * 3) and turns off all the power supplies except those
 *    the user controlls explicitly
 */
void DIBUCardImp::sotEotCommon ( )
{   
    unsigned long long cbitValue = ~0LL;
    unsigned long long cbitMask  = ~0LL;

    // turn off all the cbits
    setCBits ( cbitMask, cbitValue );

    // open the cal bus relay
    disconnectCalBusRly ( );

    // turn of all power supplies except those the
    // user asked to be left on
    DibuPowerSupplyVector powerSupplies;

    if ( isPowerSupplyAutoOff ( DibuPowerSupplyP5V ) ) powerSupplies.push_back ( DibuPowerSupplyP5V );
    if ( isPowerSupplyAutoOff ( DibuPowerSupplyN5V ) ) powerSupplies.push_back ( DibuPowerSupplyN5V );
    if ( isPowerSupplyAutoOff ( DibuPowerSupplyR5V ) ) powerSupplies.push_back ( DibuPowerSupplyR5V );
    if ( isPowerSupplyAutoOff ( DibuPowerSupplyP12V ) ) powerSupplies.push_back ( DibuPowerSupplyP12V );
    if ( isPowerSupplyAutoOff ( DibuPowerSupplyF24V ) ) powerSupplies.push_back ( DibuPowerSupplyF24V );

    turnOffSupply ( powerSupplies );
}

/*
 * This routine is called at start of test see the comment 
 * for sotEotCommon
 */
void DIBUCardImp::sot ( )
{   
    sotEotCommon();
    // clear local arm registers
    clearRoutes();
}


/*
 * This routine is called at end of test see the comment 
 * for sotEotCommon
 */
void DIBUCardImp::eot ( )
{
    sotEotCommon ( );
}

/*
 * This routine issues a hardware rest.
 */
void DIBUCardImp::hardwareReset ( )
{
    writeReg ( DibuRstdrs, DibuRst );
}


/*
 * This routine gets the version of the BI.
 */
unsigned int DIBUCardImp::getBiVersion ( )
{
    csc::UINT32 data = 0;

    readReg ( DibuBiFpgaVerAdrs, data );

    return data;
}

/*
 * This routine
 */
CSC::Services::eBpmType
DIBUCardImp::getBpmType ( )
{
    return m_BpmInterface->getBpmType ( );
}

/*
 * This routine enables the scope test points
 */
CSC::Services::BPMInterface* 
DIBUCardImp::getBpmInterface ( )
{
    return m_BpmInterface;
}

/*
 * This routine enables the scope test points
 */
void DIBUCardImp::enableScopeTestPoints ( )
{
    writeReg ( DibuScopeTestPointAdrs, DibuStpEnable );
}


/*
 * This routine
 */
void DIBUCardImp::setIDPromStr ( const std::string&  promId )
{

}

/*
 * This routine
 */
void DIBUCardImp::getIDPromStr ( std::string&  promId )
{

}

/*
 * This routine
 */
bool 
DIBUCardImp::isBpmAccessable ( unsigned int module )
{
    return m_BpmInterface->isBpmAccessable ( module );
}


/*
 * This routine
 */
bool
DIBUCardImp::setBpmInstrumentFailMask ( unsigned int module,
					unsigned int slot,
					bool         instrumentMaskState )
{
    return m_BpmInterface->setInstrumentFailMask ( module, slot,
						      instrumentMaskState );
}

/*
 * This routine
 */
bool
DIBUCardImp::setBpmInstrumentFailMask ( unsigned int                     module,
					const std::vector<unsigned int>& vSlot,
					bool                             instrumentMaskState )
{
    return m_BpmInterface->setInstrumentFailMask ( module, vSlot,
						      instrumentMaskState );
}

/*
 * This routine
 */
bool
DIBUCardImp::getBpmInstrumentFailMask ( unsigned int module,
					unsigned int slot,
					bool&        instrumentMaskStateOn )
{
    return m_BpmInterface->getInstrumentFailMask ( module, slot,
						      instrumentMaskStateOn );
}


/*
 * This routine
 */
bool
DIBUCardImp::setInterModuleTriggerMask ( unsigned int module,
					 bool         allowInterModuleTrigger )
{
    return m_BpmInterface->setInterModuleTriggerMask ( module, allowInterModuleTrigger );
}


/*
 * This routine
 */
bool
DIBUCardImp::setBpmInstrumentFailGroup ( unsigned int module,
					 unsigned int slot, 
					 unsigned int failGroupNumber )
{
    return m_BpmInterface->setInstrumentFailGroup ( module, slot, 
			failGroupNumber );
}

/*
 * This routine
 */
bool
DIBUCardImp::setBpmInstrumentFailGroup ( unsigned int                     module,
					 const std::vector<unsigned int>& vSlot,
					 unsigned int                     failGroupNumber )
{
     return m_BpmInterface->setInstrumentFailGroup ( module, vSlot,
							failGroupNumber );
}


/*
 * This routine
 */
bool
DIBUCardImp::getBpmInstrumentFailGroup ( unsigned int module,
					 unsigned int slot, 
					 unsigned int& groupNumber )
{
     return m_BpmInterface->getInstrumentFailGroup ( module, slot, 
							groupNumber );
}


/*
 * This routine
 */
bool 
DIBUCardImp::setBpmGlobalFailTestMask ( unsigned int module,
					bool         failTestMask )
{
     return m_BpmInterface->setGlobalFailTestMask ( module, failTestMask );
}


/*
 * This routine 
 */
bool 
DIBUCardImp::getBpmVersionInfo (  unsigned int  module,
				  unsigned int& versionInfo )
{
     return m_BpmInterface->getVersionInfo (  module, versionInfo );
}

/*
 * This routine checks if there is a dut interface board 
 * on to this dibu
 */
CSCDIBStatus DIBUCardImp::getDIBStatus (  )
{
    csc::UINT32 data = 0;

    readReg ( DibuDibPresentAdrs, data );

    return data & DibuDibPresent ? DIB_PRESENT : DIB_ABSENT;
}

/*
 * This routine gets the event numbers available in the 
 * system that are none serial
 */
void
DIBUCardImp::getTheNonSerialEventNumbers ( vector<unsigned int>& eventsVector )
{
    m_BpmInterface->getTheNonSerialEventNumbers ( eventsVector );
}

int 
DIBUCardImp::maxTriggerNumber ( ) 
{
    return m_DibuMaxTriggerNumber;
}

unsigned int 
DIBUCardImp::armBlockAdrs ( int armBlockNumber ) 
{
    unsigned int armAdrs = DibuBiTrigArmAdrs + ( armBlockNumber *
						 4 );

    return armAdrs;
};
    
/*
 * This routine sets the arm
 */
void DIBUCardImp::armDibu( int blockNumber, int triggerNumber )
{
    unsigned int armAdrs = armBlockAdrs( blockNumber );

    unsigned int armCmd = ( triggerNumber == DibuArmOnAnyTrigger ?
			    DibuBiUnconditionalArm :
			    DibuBiArmOn | triggerNumber );
    writeReg ( armAdrs, armCmd );
}

/*
 * This routine 
 */
int DIBUCardImp::getDibuArmTriggerNumber( int blockNumber )
{
    csc::UINT32 data;
    unsigned int armAdrs = armBlockAdrs ( blockNumber );
    readReg ( armAdrs, data );

    int triggerNumber = DibuNotArmed;

    if ( ( data & DibuBiUnconditionalArm ) 
	     == DibuBiUnconditionalArm ) {
	triggerNumber = DibuArmOnAnyTrigger;
    } else if ( ( data & DibuBiArmedFlagMask ) != 0 ) {
	triggerNumber = data & DibuBiArmMask;
    }

    return triggerNumber;
}

/*
 * This routine 
 */
void DIBUCardImp::disarmDibu( int blockNumber )
{
    unsigned int armAdrs = armBlockAdrs ( blockNumber );
    writeReg ( armAdrs, DibuBiClearArm );
}

/*
 * This routine 
 */
bool DIBUCardImp::getDibuArmState( int blockNumber )
{
    csc::UINT32 data;
    unsigned int armAdrs = armBlockAdrs ( blockNumber );
    readReg ( armAdrs, data );
    return ( data & DibuBiArmedFlagMask ) != 0;
}

/*
 * This routine 
 */
void DIBUCardImp::disConnectDibuTrigger( )
{
    writeReg ( DibuBiTrigBackPlaneAdrs, 
	       DibuBiDisConnectTrigger | m_bkplTrigTristateStateCtrl );
}

/*
 * This routine 
 */
void DIBUCardImp::connectDibuTrigger( int triggerNumber )
{
    if (triggerNumber >= 0  && static_cast<unsigned int>(triggerNumber) <= m_DibuMaxTriggerNumber )
    {
        csc::UINT32 trgCmd = DibuBiConnectTrigger | triggerNumber;
        writeReg ( DibuBiTrigBackPlaneAdrs, trgCmd | TrgBkplTristateOff );
    }
    else
    {
        CSCErrorInvalidTriggerNumber e("Trigger number is invalid");
        e.setFormattedMessage(e.getFormat(), triggerNumber);
        THROW_FORMAT(e);
    }
}

/*
 * This routine 
 */
void DIBUCardImp::sendDibuTrigger( int triggerNumber )
{
    connectDibuTrigger( triggerNumber );
    writeReg ( DibuBiTrigBackPlaneAdrs, 0x40 );
}

/*
 * This routine enables the cbits
 */
void DIBUCardImp::enableCbits()
{
    writeReg ( DibuCbitCtrlAdrs, DibuCbitEnable );
}

/*
 * This routine
 */
void DIBUCardImp::disableCbits()
{
    writeReg ( DibuCbitCtrlAdrs, DibuCbitDisable );
}

/*
 * This routine sets the cbits.
 * The cbits that are affected are the cbits that
 * start at startBit and end at startBit + numberOfBits -1.
 * Those bits are set to value.
 *     For example if value        = 0x53
 *                    startBit     = 16
 *                    numberofbits = 8
 *    The bits satrting at bit position 8 and ending
 *    at bit position 23 are affected and are set to 0x53
 *    Thus the result will be as shown
 *    XXXXXXXXXX53XXXX
 *    where X represent bits that are not changed. Each X
 *    represents 4 bits
 */
void 
DIBUCardImp::setCBits ( unsigned long long value,
			unsigned int       startBit,
			unsigned int       numberOfBits )
{
    double doubleMask = 1ULL << numberOfBits;

    unsigned long long mask     = static_cast<unsigned long long>(doubleMask) - 1;
    mask <<= startBit;

    unsigned long long cbitVaue = ( value << startBit) & mask;

    setCBits ( mask, cbitVaue);
}

/*
 * This routine sets the cbits.
 * The cbits that are affected are those that have a one at 
 * the corresponding mask.
 * ie. a 1 at bit 0 of cBitMask will allow cBit 0 
 *     to be set to the value of bit 0 of cBitValue
 * A 0 at bit 0 will not allow cBit 0 to be written to.
 */
void DIBUCardImp::setCBits ( unsigned long long cBitMask,
			     unsigned long long cBitValue )
{
    if ( DebugPrint ) cout << "Set cbit " 
			   << hex << showbase
			   << " mask " << cBitMask
			   << " value " << cBitValue 
			   << dec << noshowbase << endl;

    for ( int i = NUM_OF_CBIT_REGS - 1 ; i >= 0; --i ) {

	unsigned int data = ((cBitMask & 0xFFFF ) << DibuCbitMaskOffset ) 
	    | (cBitValue & 0xFFFF );

	cBitMask >>= 16; cBitValue >>= 16;

	if ( DebugPrint ) cout << "Set cbit "  << i << " " 
			       << hex << showbase
			       << " adrs " << s_cbitsAddress[ i ]
			       << " data " << data
			       << dec << noshowbase << endl;

	writeReg( s_cbitsAddress[ i ], data );
    }
}

/*
 * This routine gets the value of the cbits. This is what
 * is in the cbit registers.
 */
unsigned long long DIBUCardImp::getCBits ( unsigned int       startBit,
					   unsigned int       numberOfBits )
{
    double doubleMask = 1ULL << numberOfBits;

    unsigned long long mask     = static_cast<unsigned long long>(doubleMask) - 1;

    return (getCBits ( ) >> startBit ) & mask;
}

/*
 * This routine gets the value of the cbits. This is what
 * is in the cbit registers.
 */
unsigned long long DIBUCardImp::getCBits (  )
{
    unsigned long long cBits = 0;

    for ( int i = 0 ; i < NUM_OF_CBIT_REGS; i++ ) {
	csc::UINT32 data;
	readReg ( s_cbitsAddress[ i ], data );
	cBits = (cBits << 16) | ( data & DibuCbitDataMask );
    }

    if ( DebugPrint ) cout << "Get cbit " 
			   << hex << showbase
			   << " value " << cBits 
			   << dec << noshowbase << endl;
    return cBits;
}

/*
 * This routine reads teh cbits. This is what is at the cbit pogo pins.
 */
unsigned long long DIBUCardImp::readCBits (  )
{

    csc::UINT32 loData;
    readReg ( DibuLoCbitReadAdrs, loData );

    csc::UINT32 hiData;
    readReg ( DibuHiCbitReadAdrs, hiData );

    unsigned long long cBits = hiData;
    cBits = (cBits << 32 ) | loData;

    if ( DebugPrint ) cout << "Read cbit " 
			   << hex << showbase
			   << " value " << cBits 
			   << dec << noshowbase << endl;
    return cBits;
}

void DIBUCardImp::setGpioDirection (unsigned mask)
{
    writeReg(DibuGpioAdrs, (mask & 0x55) << 8);
}
unsigned DIBUCardImp::readGpio (void)
{
    csc::UINT32 data;
    readReg(DibuGpioAdrs,data);
    return data & 0xff;
}
/*
 * This routine closes the back plane relay. This also turns
 * the power to the back plane on.
 */
void DIBUCardImp::closeBackPlanePwrRly (  )
{
    writeReg( DibuBiBackPlanePwrRLyCtrlAdrs, BackPlaneRlyClose );
}


/*
 * This routine disconnects the back plane relay. This also turns
 * the power to the back plane off.
 */
void DIBUCardImp::openBackPlanePwrRly (  )
{
    writeReg( DibuBiBackPlanePwrRLyCtrlAdrs, BackPlaneRlyOpen );
}

/*
 * This routine connects the cal bus relay to the pogo.
 */
void DIBUCardImp::connectCalBusRly ( )
    
{
    writeReg( DibuCalBusRlyAdrs, DibCalBusRlyEnable );
}

/*
 * This routine disconnects the cal bus relay from the pogo.
 */
void DIBUCardImp::disconnectCalBusRly ( )
    
{
    writeReg( DibuCalBusRlyAdrs, DibCalBusRlyDisable );
}

/*
 * This routine returns the state of the cla bus relay.
 */
CSCConnectStatus DIBUCardImp::getCalBusRlyConnectStatus ( )
    
{
    csc::UINT32 data = 0;

    readReg ( DibuCalBusRlyAdrs, data );
   
    return data & DibCalBusRlyStat ? CONNECT : DISCONNECT;
}

/*
 */
void DIBUCardImp::turnOnSupply ( eDibuPowerSupply ePowerSupply,
				 CSCSupplyMode    supplyMode )
{
    csc::UINT32 data = 0;

    switch ( ePowerSupply  ) {
    case DibuPowerSupplyP5V :
	data |= DibuEnablePwrSuppP5V; 
	m_powerSupplyMode[ DibuPowerSupplyP5V ] = supplyMode; 
	break;
    case DibuPowerSupplyN5V : 
	data |= DibuEnablePwrSuppN5V;
	m_powerSupplyMode[ DibuPowerSupplyN5V ] = supplyMode;
	break;
    case DibuPowerSupplyR5V : 
	data |= DibuEnablePwrSuppR5V;
	m_powerSupplyMode[ DibuPowerSupplyR5V ] = supplyMode;
	break;
    case DibuPowerSupplyP12V: 
	data |= DibuEnablePwrSupp12V;
	m_powerSupplyMode[ DibuPowerSupplyP12V ] = supplyMode;
	break;
    case DibuPowerSupplyF24V: 
	data |= DibuEnablePwrSupp24V;
	m_powerSupplyMode[ DibuPowerSupplyF24V ] = supplyMode;
	break;
    default:
	break;
    }

    writeReg ( DibuUtilPwrSupplyAdrs, data );
}

/*
 * This routine given a vector of power supplies turns those supplies on.
 * It also remmembers the mode of the power supply. The mode can be 
 * AUTO_OFF or KEEP_ON. If it is AUTO_OFF the power supply will be turned
 * off at sot and eot. If on the other hand it is KEEP_ON it is left alone.
 */
void DIBUCardImp::turnOnSupply ( const DibuPowerSupplyVector& powerSupplies,
				 CSCSupplyMode                supplyMode )
{

    DibuPowerSupplyVector::const_iterator itor = powerSupplies.begin ( );
    for  ( ; itor != powerSupplies.end ( ); ++itor ) {
	turnOnSupply ( *itor, supplyMode );
    }
    
}

/*
 * This routine turns off a power supply
 */
void DIBUCardImp::turnOffSupply ( eDibuPowerSupply ePowerSupply )
{
    csc::UINT32 data = 0;

    switch ( ePowerSupply ) {
    case DibuPowerSupplyP5V : data |= DibuDisablePwrSuppP5V; break;
    case DibuPowerSupplyN5V : data |= DibuDisablePwrSuppN5V; break;
    case DibuPowerSupplyR5V : data |= DibuDisablePwrSuppR5V; break;
    case DibuPowerSupplyP12V: data |= DibuDisablePwrSupp12V; break;
    case DibuPowerSupplyF24V: data |= DibuDisablePwrSupp24V; break;
    default:
	;
    }

    writeReg ( DibuUtilPwrSupplyAdrs, data );
}

/*
 * This routine turns off the power supplies that are passed in as a vector.
 */
void DIBUCardImp::turnOffSupply ( const DibuPowerSupplyVector& powerSupplies )
    
{
    DibuPowerSupplyVector::const_iterator itor = powerSupplies.begin ( );
    for  ( ; itor != powerSupplies.end ( ); ++itor ) {
	turnOffSupply ( *itor );
    }
    
}

/*
 * This routine returns the state of the power supplies.
 */
CSCSupplyStatus DIBUCardImp::getSupplyStatus ( const DibuPowerSupplyVector& powerSupplies)
    
{
    CSCSupplyStatus pwsStatus = SUPPLY_OFF;
    
    csc::UINT32 powerOnOff = 0;
    readReg ( DibuUtilPwrSupplyAdrs, powerOnOff );

    bool onePwsOn = false;
    if (powerSupplies.empty()) return pwsStatus;
    DibuPowerSupplyVector::const_iterator itor = powerSupplies.begin ( );
    switch ( *itor ) {
	case DibuPowerSupplyP5V : onePwsOn = powerOnOff & 0x01000; break;
	case DibuPowerSupplyN5V : onePwsOn = powerOnOff & 0x02000; break;
	case DibuPowerSupplyR5V : onePwsOn = powerOnOff & 0x04000; break;
	case DibuPowerSupplyP12V: onePwsOn = powerOnOff & 0x08000; break;
	case DibuPowerSupplyF24V: onePwsOn = powerOnOff & 0x10000; break;
	default:
             break;
    }
    unsigned int faultMask = 0xFFFFFFFF;
    csc::UINT32 powerFaultStatus = 0;
    string powerName;
    if (onePwsOn) { //if power is on,  polling the power fault status to see if power on is ready
        switch ( *itor ) {
            case DibuPowerSupplyP5V : faultMask = DibuBiAlarmP5v; powerName = "P5V"; break;
	    case DibuPowerSupplyN5V : faultMask = DibuBiAlarmN5v; powerName = "N5V"; break;
	    case DibuPowerSupplyR5V : faultMask = DibuBiAlarmR5v; powerName = "R5V"; break;
	    case DibuPowerSupplyP12V: faultMask = DibuBiAlarmP12v; powerName = "P12V"; break;
	    case DibuPowerSupplyF24V: faultMask = 0; powerName = "F24V"; break;
        }
        for (int i=0; i<100; i++) { // maximun settling time is 100ms
            readReg ( DibuBiAlarmAdrs, powerFaultStatus );
            if ((powerFaultStatus & faultMask) == 0) {
                break;
            }
            CSCUtilImpl::DMD_wait( 1.0e-3 );  // wait for 1ms
        }
        if (powerFaultStatus & faultMask) {  // after delay and still power fault, throw exception
#           if (0) // CR 240946 : Throw execption causes no status of the power test.
            CSCErrorDibuPowerFaultException e;
            e.setFormattedMessage(e.getFormat(), powerName.c_str()); 
            THROW_FORMAT(e);
#           else // CR 240946
            pwsStatus = SUPPLY_OFF;
#           endif // CR 240946
        } else {
            pwsStatus = SUPPLY_ON;
        }
    } 

#if 0 // RT:we only need to return the first power supply status
    // BZ's codes
    DibuPowerSupplyVector::const_iterator itor = powerSupplies.begin ( );
    for  ( ; itor != powerSupplies.end ( ); ++itor ) {
	bool onePwsOn = false;
	switch ( *itor ) {
	case DibuPowerSupplyP5V : onePwsOn = powerOnOff & 0x01000; break;
	case DibuPowerSupplyN5V : onePwsOn = powerOnOff & 0x02000; break;
	case DibuPowerSupplyR5V : onePwsOn = powerOnOff & 0x04000; break;
	case DibuPowerSupplyP12V: onePwsOn = powerOnOff & 0x08000; break;
	case DibuPowerSupplyF24V: onePwsOn = powerOnOff & 0x10000; break;
	default:
	    ;
	}

	unsigned int faultMask = 0xFFFFFFFF;
	switch ( *itor ) {
	case DibuPowerSupplyP5V : faultMask = DibuBiAlarmP5v; break;
	case DibuPowerSupplyN5V : faultMask = DibuBiAlarmN5v; break;
	case DibuPowerSupplyR5V : faultMask = DibuBiAlarmR5v; break;
	case DibuPowerSupplyP12V: faultMask = DibuBiAlarmP12v; break;
	case DibuPowerSupplyF24V: faultMask = 0; break;
	}

	CSCSupplyStatus onePwsStat = SUPPLY_OFF;

	// if the power supply is on check if it has a fault
	if ( onePwsOn ) onePwsStat =  (powerFaultStatus & faultMask ) 
			    ? SUPPLY_FAULT : SUPPLY_ON ;

	if ( powerSupplies.begin ( ) == itor ) pwsStatus = onePwsStat;
	else if ( onePwsStat != pwsStatus ) {
	    // WHAT DO WE RETRUN IF TWO POWER SUPPLIES ARE NOT THE SAME
	}
    }
#endif

    return pwsStatus;
}

/*
 * this routine is a helper to sotEotCommon. It checks if the mode of
 * the given power supply is AUTO_OFF. see the comment for turnOnSupply.
 */
bool DIBUCardImp::isPowerSupplyAutoOff ( eDibuPowerSupply powerSupply )
{
    if ( m_powerSupplyMode.find ( powerSupply ) == m_powerSupplyMode.end ( ) ) {
	return true;
    } else if ( m_powerSupplyMode[ powerSupply ] == KEEP_ON ) {
	return false;
    }

    return true;
}

/*
 * This routine sets the force util power supply enable bit.
 * The utility power supplies will normally turn on only if the 
 * load board is present. Setting ForceUtilPowerSupplyEnable will
 * allow the power supplies to be turned on even if the load board
 * is not present.
 */
void DIBUCardImp::setForceUtilPowerSupplyEnable ( )
{
    writeReg ( DibuUtilPwrSupplyAdrs, DibuSetForceUtilPowerSupplyEnable );
}


/*
 * This routine disable the force util power supply enable bit
 * 
 */
void DIBUCardImp::clearForceUtilPowerSupplyEnable ( )
{
    writeReg ( DibuUtilPwrSupplyAdrs, DibuClearForceUtilPowerSupplyEnable );
}

/*
 * This routine reads a register and returns the value 
 * in the argument data.
 */
void DIBUCardImp::readReg (  csc::UINT32  address,
			     csc::UINT32& data,
			     double              time)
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
void DIBUCardImp::writeReg( csc::UINT32 address,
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

void DIBUCardImp::routeEvents(const map<const CSCEvent, RouteID, CSCEvent>& mapEvents,
    const set<UINT32>& setEventLines, multimap<UINT32, const CSCEvent*>& mapConnections)
{
    // check if the event line is enough 
    if (setEventLines.size() < mapEvents.size()) {
        CSCErrorNotEnoughEventLines e;
        e.setFormattedMessage(e.getFormat(), csc::getInstrumentName(keInstrumentType_DPin96), m_uiSlot); 
        THROW_FORMAT(e);
    }

    map<const CSCEvent, RouteID, CSCEvent>::const_iterator iter;
    for (iter = mapEvents.begin(); iter != mapEvents.end(); ++iter)
    {
        if (iter->first.getEventType() >= EVTTYPE_SYS_TRIG_SRC0 &&
            iter->first.getEventType() <= EVTTYPE_SYS_TRIG_SRC9)
        {
            UINT32 eventLine = (UINT32)(iter->first.getEventType() - EVTTYPE_SYS_TRIG_SRC0);
            // if event line is available
            if (setEventLines.find(eventLine) != setEventLines.end())
            {
                mapConnections.insert(pair<UINT32, const CSCEvent*>(eventLine, &(iter->first)));
            }
            else
            {
                // throw exception
                THROW(CSCErrorEventLinesExhausted, "Event lines are exhausted on DIBU");
            }
        }
        else
        if (iter->first.getEventType() >= EVTTYPE_SYS_TRIG_MON0 &&
            iter->first.getEventType() <= EVTTYPE_SYS_TRIG_MON9)
        {
            UINT32 eventLine = (UINT32)(iter->first.getEventType() - EVTTYPE_SYS_TRIG_MON0);
            // if event line is available
            if (setEventLines.find(eventLine) != setEventLines.end())
            {
                mapConnections.insert(pair<UINT32, const CSCEvent*>(eventLine, &(iter->first)));
                // arm routed trigger destinations by default
                armDibu(eventLine, eventLine);
            }
            else
            {
                // throw exception
                THROW(CSCErrorEventLinesExhausted, "Event lines are exhausted on DIBU");
            }
        }
        else
        {
            CSCErrorInvalidEventTypeInstrument e("Invalid event type instrument");
            e.setFormattedMessage(e.getFormat(), CSCEventTypeUtils::getEventTypeName(iter->first.getEventType()), 
                ::getInstrumentTypeName(keInstrumentType_DIBU));
            THROW_FORMAT(e);
        }
    }
}

void DIBUCardImp::clearRoutes()
{
    // disarm all armed trigger destinations
    for (unsigned int blockNumber = DibuMinTriggerNumber; blockNumber <= m_DibuMaxTriggerNumber; ++blockNumber)
    {
        disarmDibu(blockNumber);
    }
}

void DIBUCardImp::setSPITransferLength(Channel channel, const unsigned int length)
{
    m_spiXFerLen = (length & 0xFFFF);
    writeReg(DibuSpiChainLength, m_spiXFerLen);
    m_spiTimeout = 2 * m_spiXFerLen * 1/m_spiFreq;
//cout << "setSPITransferLength" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
}

unsigned int DIBUCardImp::getSPITransferLength(Channel channel)
{
    csc::UINT32 value;
    readReg(DibuSpiChainLength, value);
//cout << "getSPITransferLength" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
    return (value & 0xFFFF);
}

void DIBUCardImp::setSPIClockRate(Channel channel, const double frequency, const unsigned int divider)
{
    m_spiFreq = frequency;
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
    value &= 0xFFFFFFE0;
    value |= (divider & 0x1F);
    writeReg(DibuSpiCtrl, value);
    m_spiTimeout = 2 * m_spiXFerLen * 1/m_spiFreq;
//cout << "setSPIClockRate" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
}

unsigned int DIBUCardImp::getSPIClockRate(Channel channel)
{
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
//cout << "getSPIClockRate" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
    return (value & 0x1F);
}

void DIBUCardImp::setSPITransferOrder(Channel channel, const CSCSPITransferOrder transferOrder)
{
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
    value &= 0xFFFFFFDF;
    if (transferOrder == XFERORDER_LSB_FIRST)
    {
        value |= 0x20;
    }
    writeReg(DibuSpiCtrl, value);
}

CSCSPITransferOrder DIBUCardImp::getSPITransferOrder(Channel channel)
{
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
    if (value & 0x20)
    {
        return XFERORDER_LSB_FIRST;
    }
    return XFERORDER_MSB_FIRST;
}

void DIBUCardImp::writeSPI(Channel channel, const unsigned int data)
{
    writeReg(DibuSpiData, data);
    //  wait until data is transfered
    clock_t start = clock();
    csc::UINT32 value;
    do
    {
        readReg(DibuSpiCtrl, value);
        if ((value & 0x100) == 0)
        {
            CSCUtilImpl::DMD_wait((m_spiTimeout / 10) * 1.0e-6);
        }
    }
    while ((value & 0x100) == 0 && ((clock() - start) / CLOCKS_PER_SEC < m_spiTimeout));
    if ((value & 0x100) == 0)
    {
        THROW( CSCErrorXferTimeOut, "Transfer time out");
    }
}

unsigned int DIBUCardImp::readSPI(Channel channel)
{
    clock_t start = clock();
    csc::UINT32 value;
    //  wait until interface becomes available
    do
    {
        readReg(DibuSpiCtrl, value);
        if ((value & 0x80) != 0)
        {
            CSCUtilImpl::DMD_wait((m_spiTimeout / 10) * 1.0e-6);
        }
    }
    while ((value & 0x80) != 0 && (clock() - start) / CLOCKS_PER_SEC < m_spiTimeout);
    if ((value & 0x80) != 0)
    {
        THROW( CSCErrorXferTimeOut, "Read time out");
    }
    csc::UINT32 data;
    readReg(DibuSpiData, data);
    return data;
}

void DIBUCardImp::enableSPI(Channel channel, bool enable)
{
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
    value &= 0xFFFFFFBF;
    if (enable)
    {
        value |= 0x40;
    }
    writeReg(DibuSpiCtrl, value);
}

bool DIBUCardImp::isSPIEnabled(Channel channel)
{
    csc::UINT32 value;
    readReg(DibuSpiCtrl, value);
    return ((value & 0x40) != 0);
}

void DIBUCardImp::setSPITimeout(Channel channel, const double timeout)
{
    m_spiTimeout = timeout;
//cout << "setSPITimeout" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
}

double DIBUCardImp::getSPITimeout(Channel channel)
{
//cout << "getSPITimeout" << endl;
//cout << "SPI frequency = " << m_spiFreq << endl;
//cout << "SPI xfer length = " << m_spiXFerLen << endl;
//cout << "SPI timeout = " << m_spiTimeout << endl;
    return m_spiTimeout;
}

