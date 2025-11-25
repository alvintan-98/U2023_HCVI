#include "csc_stubs.h"

using namespace std;

// 
// class fakeTester
//
fakeTester::fakeTester()
{
}

fakeTester::~fakeTester()
{
}

void
fakeTester::getTimingNames( vector<string>& namelist )
{
	return;
}

CSCTimingInterface* 
fakeTester::Timing( const string& name )
{
	return( &m_timing );
}

CSCDCLevelsInterface *
fakeTester::createDCLevels( const string& name )
{
	return( &m_dclevels );
}

CSCDCLevelsInterface *
fakeTester::DCLevels( const string& name )
{
	return( &m_dclevels );
}

CSCSequencerInterface *
fakeTester::Seq()
{
	return( &m_seq );
}

CSCVFMInterface *
fakeTester::VFM()
{
	return( &m_vfm );
}

void
fakeTester::getDCLevelsNames( vector<string>& nameList )
{
	return;
}

void
fakeTester::removeDCLevels( const string& name )
{
	return;
}

CSCDPSInterface *
fakeTester::DPS()
{
	return( &m_dps );
}

CSCPinPMUInterface *
fakeTester::PinPMU()
{
	return( &m_ppmu);
}

//
// class CSCTimingInterface
//
CSCTimingInterface::CSCTimingInterface()
{
}

CSCTimingInterface::~CSCTimingInterface()
{
}

void
CSCTimingInterface::getWftNames( vector<string>& nameList )
{
	return;
}

CSCWaveformTableInterface *
CSCTimingInterface::Wft( const string &name )
{
	return( &m_wft );
}

//
// class CSCWaveformTableInterface
//
CSCWaveformTableInterface::CSCWaveformTableInterface()
{
}

CSCWaveformTableInterface::~CSCWaveformTableInterface()
{
}

double
CSCWaveformTableInterface::getPeriod()
{
	return( 0 );
}

void
CSCWaveformTableInterface::getSignalNames( vector<string>& nameList )
{
	return;
}

void
CSCWaveformTableInterface::setPeriod( const double period )
{
	return;
}

CSCTimingPerSignalInterface *
CSCWaveformTableInterface::Signal( const string& name )
{
	return( &m_signal );
}

//
// class CSCTimingPerSignalInterface
//
CSCTimingPerSignalInterface::CSCTimingPerSignalInterface()
{
}

CSCTimingPerSignalInterface::~CSCTimingPerSignalInterface()
{
}

void
CSCTimingPerSignalInterface::getWfcNames( vector<char>& nameList )
{
	return;
}

CSCWaveformCharacterInterface *
CSCTimingPerSignalInterface::Wfc( const char& wfc )
{
	return( &m_wfc );
}

//
// class CSCWaveformCharacterInterface
//
CSCWaveformCharacterInterface::CSCWaveformCharacterInterface()
{
}

CSCWaveformCharacterInterface::~CSCWaveformCharacterInterface()
{
}

string
CSCWaveformCharacterInterface::getEvent( const unsigned long eventNum )
{
	return( NULL );
}

unsigned long
CSCWaveformCharacterInterface::getNumberOfEvents()
{
	return( 0 );
}

double
CSCWaveformCharacterInterface::getTime( const unsigned long eventNum )
{
	return( 0 );
}

void
CSCWaveformCharacterInterface::setTime( const unsigned long eventNum, const double time )
{
	return;
}

//
// class CSCDCLevelsInterface
//
CSCDCLevelsInterface::CSCDCLevelsInterface()
{
}

CSCDCLevelsInterface::~CSCDCLevelsInterface()
{
}

CSCDCLevelsPerSignalInterface *
CSCDCLevelsInterface::addSignal( const std::string& name )
{
	return( &m_signal );
}

void	
CSCDCLevelsInterface::releaseSignal( const std::string& name )
{
	return;
}

void	
CSCDCLevelsInterface::getSignalNames( std::vector<std::string>& nameList )
{
	return;
}

void	
CSCDCLevelsInterface::setDelay( const double delayTime )
{
	return;
}

double	
CSCDCLevelsInterface::getDelay()
{
	return( 0 );
}

CSCDCLevelsPerSignalInterface *
CSCDCLevelsInterface::Signal( const std::string& name )
{
	return( &m_signal );
}

//
// class CSCDCLevelsPerSignalInterface
//
CSCDCLevelsPerSignalInterface::CSCDCLevelsPerSignalInterface()
{
}

CSCDCLevelsPerSignalInterface::~CSCDCLevelsPerSignalInterface()
{
}

void
CSCDCLevelsPerSignalInterface::disableComparator()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::disableDriver()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::disableVClamp()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::enableComparator()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::enableDriver()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::enableVClamp()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::forceOverrideDriver()
{
	return;
}

CSCCmpStatus
CSCDCLevelsPerSignalInterface::getComparatorStatus()
{
	return( CMP_ENABLE );
}

double
CSCDCLevelsPerSignalInterface::getCompareVRange()
{
	return( 0 );
}

CSCDriveMode
CSCDCLevelsPerSignalInterface::getDriveMode()
{
	return( DRIVE_VIHH );
}

CSCDriverStatus
CSCDCLevelsPerSignalInterface::getDriverStatus()
{
	return( DRIVER_ENABLE );
}

double
CSCDCLevelsPerSignalInterface::getDriveVRange()
{
	return( 0 );
}

CSCVForceMode
CSCDCLevelsPerSignalInterface::getForce()
{
	return( FORCE_HI );
}

double
CSCDCLevelsPerSignalInterface::getForceClampVRange()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVClampHi()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVClampLo()
{
	return( 0 );
}

CSCVClampStatus
CSCDCLevelsPerSignalInterface::getVClampStatus()
{
	return( VCLAMP_ENABLE );
}

double
CSCDCLevelsPerSignalInterface::getVIH()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVIHH()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVIL()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVOH()
{
	return( 0 );
}

double
CSCDCLevelsPerSignalInterface::getVOL()
{
	return( 0 );
}

void
CSCDCLevelsPerSignalInterface::setDriveModeHiZ()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setDriveModeVIHH()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setForceHi()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setForceLo()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setForcePattern()
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVClampHi( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVClampLo( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVIH( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVIHH( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVIL( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVOH( const double voltage, const double range )
{
	return;
}

void
CSCDCLevelsPerSignalInterface::setVOL( const double voltage, const double range )
{
	return;
}

//
// class CSCDPSInterface
//
CSCDPSInterface::CSCDPSInterface()
{
}

CSCDPSInterface::~CSCDPSInterface()
{
}

CSCDPSPerSignalInterface *
CSCDPSInterface::Signal( const string& name )
{
	return( &m_signal );
}

//
// class CSCDPSPerSignalInterface
//
CSCDPSPerSignalInterface::CSCDPSPerSignalInterface()
{
}

CSCDPSPerSignalInterface::~CSCDPSPerSignalInterface()
{
}

void
CSCDPSPerSignalInterface::connect()
{
	return;
}

void
CSCDPSPerSignalInterface::disconnect()
{
	return;
}

CSCConnectStatus
CSCDPSPerSignalInterface::getConnectStatus()
{
	return( CONNECT );
}

double
CSCDPSPerSignalInterface::getIClamp()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getIClampRange()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getILimitHi()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getILimitLo()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getIRange()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getMeasData()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getMeasDataBySite( const unsigned long siteNum )
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getMeasFilter()
{
	return( 0 );
}

void
CSCDPSPerSignalInterface::getMeasParam( const unsigned long paramIndex,
									    double& delay,
										double& samplInterval,
										unsigned long& numOfSamples )
{
	return;
}

double
CSCDPSPerSignalInterface::getVForce()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::getVRange()
{
	return( 0 );
}

double
CSCDPSPerSignalInterface::measure( const unsigned long paramIndex )
{
	return( 0 );
}

void
CSCDPSPerSignalInterface::setIClamp( const double current, const double range )
{
	return;
}

void
CSCDPSPerSignalInterface::setILimitHi( double highLimit )
{
	return;
}

void
CSCDPSPerSignalInterface::setILimitLo( double lowLimit )
{
	return;
}

void
CSCDPSPerSignalInterface::setIRange( const double range )
{
	return;
}

void
CSCDPSPerSignalInterface::setMeasFilter( const double timeConstant )
{
	return;
}

void
CSCDPSPerSignalInterface::setMeasParam( const unsigned long paramIndex,
									    const double delay,
										const double samplInterval,
										const unsigned long numOfSamples )
{
	return;
}

void
CSCDPSPerSignalInterface::setVForce( const double voltage, const double range )
{
	return;
}

void
CSCDPSPerSignalInterface::startMeas( const unsigned long paramIndex )
{
	return;
}

//
// class CSCPinPMUInterface
//
CSCPinPMUInterface::CSCPinPMUInterface()
{
}

CSCPinPMUInterface::~CSCPinPMUInterface()
{
}

double
CSCPinPMUInterface::getDelay()
{
	return( 0 );
}

void
CSCPinPMUInterface::setDelay( const double delayTime )
{
	return;
}

CSCPinPMUPerSignalInterface *
CSCPinPMUInterface::Signal( const string& name )
{
	return( &m_signal );
}

//
// class CSCPinPMUPerSignalInterface
//
CSCPinPMUPerSignalInterface::CSCPinPMUPerSignalInterface()
{
}

CSCPinPMUPerSignalInterface::~CSCPinPMUPerSignalInterface()
{
}

void
CSCPinPMUPerSignalInterface::connect()
{
	return;
}

void
CSCPinPMUPerSignalInterface::disconnect()
{
	return;
}

CSCConnectStatus
CSCPinPMUPerSignalInterface::getConnectStatus()
{
	return( CONNECT );
}

void
CSCPinPMUPerSignalInterface::getFailSignals( vector<string>& nameList )
{
	return;
}

CSCControlFlags
CSCPinPMUPerSignalInterface::getFailStatus()
{
	return( PASS );
}

void
CSCPinPMUPerSignalInterface::getFailSites( vector<unsigned long>& siteList )
{
	return;
}

CSCForceMode
CSCPinPMUPerSignalInterface::getForceMode()
{
	return( IFVM );
}

double
CSCPinPMUPerSignalInterface::getIForce()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getILimitHi()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getILimitLo()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getIRange()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getLimitVRange()
{
	return( 0 );
}

CSCPinPMUStatus
CSCPinPMUPerSignalInterface::getPinPMUStatus()
{ 
	return( PINPMU_ON );
}

double
CSCPinPMUPerSignalInterface::getVForce()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getVLimitHi()
{
	return( 0 );
}

double
CSCPinPMUPerSignalInterface::getVLimitLo()
{
	return( 0 );
}

void
CSCPinPMUPerSignalInterface::setForceMode( CSCForceMode mode )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setIForce( const double voltage, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setILimitHi( const double highLimit, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setILimitLo( const double lowLimit, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setVForce( const double voltage, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setVLimitHi( const double highLimit, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::setVLimitLo( const double lowLimit, const double range )
{
	return;
}

void
CSCPinPMUPerSignalInterface::turnOff()
{
	return;
}

void
CSCPinPMUPerSignalInterface::turnOn()
{
	return;
}

CSCSequencerInterface::CSCSequencerInterface()
{
}

CSCSequencerInterface::~CSCSequencerInterface()
{
}

unsigned long
CSCSequencerInterface::getCurrentAddress()
{
	return( 0 );
}

unsigned long
CSCSequencerInterface::getCurrentCycleCount()
{
	return( 0 );
}

unsigned long
CSCSequencerInterface::getCurrentMemoryFailAddress()
{
	return( 0 );
}

CSCControlFlags
CSCSequencerInterface::getFailStatus()
{ 
	return( PASS );
}

CSCRunStatus
CSCSequencerInterface::getRunStatus()
{
	return( READY );
}

unsigned long
CSCSequencerInterface::getStartAddress()
{
	return( 0 );
}

double
CSCSequencerInterface::getTimeOut()
{
	return( 0 );
}

void
CSCSequencerInterface::setContinuousTimeOut( unsigned long cycleCount )
{
	return;
}

void
CSCSequencerInterface::setStartAddress( unsigned long startAddress )
{
	return;
}

void
CSCSequencerInterface::setTimeOut( double timeOut )
{
	return;
}

void
CSCSequencerInterface::start( long address )
{
	return;
}

void
CSCSequencerInterface::start()
{
	return;
}

CSCVFMInterface::CSCVFMInterface()
{
}

CSCVFMInterface::~CSCVFMInterface()
{
}

void
CSCVFMInterface::acquireFailData()
{
	return;
}

void
CSCVFMInterface::acquireFailStatus()
{
	return;
}

unsigned long
CSCVFMInterface::getCycleCount( unsigned long siteNum )
{
	return( 0 );
}

unsigned long
CSCVFMInterface::getFailCount( unsigned long siteNum )
{
	return( 0 );
}

void
CSCVFMInterface::getFailSignals( unsigned long site, std::vector<std::string> &signalList )
{
	return;
}

void
CSCVFMInterface::getFailSites( std::vector<unsigned long> &siteList )
{
	return;
}

unsigned long
CSCVFMInterface::getIndex( unsigned long siteNum )
{
	return( 0 );
}

CSCControlFlags
CSCVFMInterface::getSiteStatus( unsigned long siteNum )
{
	return( PASS );
}

unsigned long
CSCVFMInterface::getVmemAddress( unsigned long siteNum )
{
	return( 0 );
}

void
CSCVFMInterface::setIndex( unsigned long siteNumber, unsigned long index )
{
	return;
}
