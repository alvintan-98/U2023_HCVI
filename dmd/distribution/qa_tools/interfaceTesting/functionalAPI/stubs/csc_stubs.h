#ifndef H_CSC_STUBS
#define H_CSC_STUBS

#include <iostream>
#include <vector>
#include <string>

enum CSCRunStatus
{
	BUSY,
	READY
};

//
// ppmu
//
enum CSCControlFlags 
{
	PASS,
	FAIL
};

enum CSCPinPMUStatus 
{ 
	PINPMU_ON, 
	PINPMU_OFF 
};

enum CSCConnectStatus 
{ 
	CONNECT, 
	DISCONNECT 
};

enum CSCForceMode 
{ 
	IFVM, 
	VFIM 
};

class CSCVFMInterface
{
public:
	CSCVFMInterface();
	~CSCVFMInterface();

	void	acquireFailData();
	void	getFailSites( std::vector<unsigned long> &siteList );
	unsigned long	getFailCount( unsigned long siteNum );
	unsigned long	getCycleCount( unsigned long siteNum );
	unsigned long	getVmemAddress( unsigned long siteNum );
	void	getFailSignals( unsigned long site, std::vector<std::string> & signalList );
	CSCControlFlags	getSiteStatus( unsigned long siteNum );
	void	setIndex( unsigned long siteNumber, unsigned long index );
	unsigned long	getIndex( unsigned long siteNum );
	void	acquireFailStatus();

private:
};

class CSCSequencerInterface
{
public:

	CSCSequencerInterface();
	~CSCSequencerInterface();

	void	setStartAddress( unsigned long startAddress );
	unsigned long	getStartAddress();
	unsigned long	getCurrentAddress();
	void	setTimeOut( double timeOut );
	double	getTimeOut();
	void	start();
	void	start( long address );
	unsigned long	getCurrentCycleCount();
	unsigned long	getCurrentMemoryFailAddress();
	void	setContinuousTimeOut( unsigned long cycleCount );
	CSCRunStatus	getRunStatus();
	CSCControlFlags	getFailStatus();

private:
};

class CSCPinPMUPerSignalInterface 
{
public:
	CSCPinPMUPerSignalInterface();
	~CSCPinPMUPerSignalInterface();

	void	setForceMode( const CSCForceMode mode );
	CSCForceMode	getForceMode();
	double	getIRange();
	double	getLimitVRange();
	void	setVLimitHi( const double highLimit, const double range );
	void	setVLimitLo( const double lowLimit, const double range );
	double	getVLimitHi();
	double	getVLimitLo();
	void	setILimitHi( const double highLimit, const double range );
	void	setILimitLo( const double lowLimit, const double range );
	double	getILimitHi();
	double	getILimitLo();
	void	connect();
	void	disconnect();
	CSCConnectStatus	getConnectStatus();
	void	turnOn();
	void	turnOff();
	CSCPinPMUStatus	getPinPMUStatus();
	CSCControlFlags	getFailStatus();
	void	getFailSites( std::vector<unsigned long>& siteList );
	void	getFailSignals( std::vector<std::string>& nameList );
	void	setVForce( const double voltage, const double range );
	double	getVForce();
	void	setIForce( const double current, const double range );
	double	getIForce();

private:
};

class CSCPinPMUInterface
{
public:
	CSCPinPMUInterface();
	~CSCPinPMUInterface();

	void	setDelay( const double delayTime );
	double	getDelay();
	CSCPinPMUPerSignalInterface	*Signal( const std::string& name );

private:
	CSCPinPMUPerSignalInterface	m_signal;
};


//
// dps
//
class CSCDPSPerSignalInterface
{
public:
	CSCDPSPerSignalInterface();
	~CSCDPSPerSignalInterface();

	void	connect();
	void	disconnect();
	CSCConnectStatus	getConnectStatus();
	void	setILimitHi( double highLimit );
	void	setILimitLo( double lowLimit );
	double	getILimitHi();
	double	getILimitLo();
	void	setMeasFilter( const double timeConstant );
	double	getMeasFilter();
	void	setMeasParam( const unsigned long paramIndex,
						  const double delay,
						  const double sampleInterval,
						  const unsigned long numOfSamples );
	void	getMeasParam( const unsigned long paramIndex,
						  double& delay,
						  double& sampleInterval,
						  unsigned long& numOfSamples );
	double	measure( const unsigned long paramIndex );
	void	startMeas( const unsigned long paramIndex );
	double	getMeasDataBySite( const unsigned long siteNum );
	double	getMeasData();
	void	setVForce( const double voltage, const double range );
	double	getVForce();
	double	getVRange();
	void	setIClamp( const double current, const double range );
	double	getIClamp();
	double	getIClampRange();
	void	setIRange( const double range );
	double	getIRange();

private:
};

class CSCDPSInterface
{
public:
	CSCDPSInterface();
	~CSCDPSInterface();

	CSCDPSPerSignalInterface *Signal( const std::string& name );
	
private:
	CSCDPSPerSignalInterface	m_signal;
};

//
// dc levels
//
enum CSCDriveMode 
{ 
	DRIVE_VIHH, 
	DRIVE_HIZ 
};

enum CSCVClampStatus 
{ 
	VCLAMP_ENABLE, 
	VCLAMP_DISABLE 
};

enum CSCCmpStatus 
{ 
	CMP_ENABLE, 
	CMP_DISABLE 
};

enum CSCVForceMode 
{ 
	FORCE_HI,  
	FORCE_LO, 
	FORCE_PATTERN 
};

enum CSCDriverStatus 
{ 
	DRIVER_ENABLE, 
	DRIVER_DISABLE 
};

class CSCDCLevelsPerSignalInterface
{
public:
	CSCDCLevelsPerSignalInterface();
	~CSCDCLevelsPerSignalInterface();

	void	setVIH( const double voltage, const double range );
	double	getVIH();
	void	setVIHH( const double voltage, const double range );
	double	getVIHH();
	void	setVIL( const double voltage, const double range );
	double	getVIL();
	void	setVOH( const double voltage, const double range );
	double	getVOH();
	void	setVOL( const double voltage, const double range );
	double	getVOL();
	void	setVClampHi( const double voltage, const double range );
	void	setVClampLo( const double voltage, const double range );
	double	getVClampHi();
	double	getVClampLo();
	void	setForceHi();
	void	setForceLo();
	void	setForcePattern();
	CSCVForceMode	getForce();
	void	disableDriver();
	void	enableDriver();
	void	forceOverrideDriver();
	CSCDriverStatus	getDriverStatus();
	void	disableComparator();
	void	enableComparator();
	CSCCmpStatus	getComparatorStatus();
	void	disableVClamp();
	void	enableVClamp();
	CSCVClampStatus	getVClampStatus();
	void	setDriveModeVIHH();
	void	setDriveModeHiZ();
	CSCDriveMode	getDriveMode();
	double	getDriveVRange();
	double	getCompareVRange();
	double	getForceClampVRange();

private:
};

class CSCDCLevelsInterface
{
public:
	CSCDCLevelsInterface();
	~CSCDCLevelsInterface();

	CSCDCLevelsPerSignalInterface	*addSignal( const std::string& name );
	void	releaseSignal( const std::string& name );
	void	getSignalNames( std::vector<std::string>& nameList );
	void	setDelay( const double delayTime );
	double	getDelay();
	CSCDCLevelsPerSignalInterface	*Signal( const std::string& name );

private:
	CSCDCLevelsPerSignalInterface m_signal;
};

//
// timing classes
//
class CSCWaveformCharacterInterface
{
public:
	CSCWaveformCharacterInterface();
	~CSCWaveformCharacterInterface();

	void	setTime( const unsigned long eventNum, const double time );
	double	getTime( const unsigned long eventNum );
	std::string	getEvent( const unsigned long eventNum );
	unsigned long	getNumberOfEvents();

private:
};

class CSCTimingPerSignalInterface
{
public:
	CSCTimingPerSignalInterface();
	~CSCTimingPerSignalInterface();

	void getWfcNames( std::vector<char>& nameList );
	CSCWaveformCharacterInterface	*Wfc( const char& wfc );

private:
	CSCWaveformCharacterInterface	m_wfc;
};

class CSCWaveformTableInterface
{
public:
	CSCWaveformTableInterface();
	~CSCWaveformTableInterface();

	void	setPeriod( const double period );
	double	getPeriod();
	void	getSignalNames( std::vector<std::string>& nameList );
	CSCTimingPerSignalInterface	*Signal( const std::string& name );

private:
	CSCTimingPerSignalInterface	m_signal;
};

class CSCTimingInterface
{
public:
	CSCTimingInterface();
	~CSCTimingInterface();

	void	getWftNames( std::vector<std::string>& nameList );
	CSCWaveformTableInterface	*Wft( const std::string& name );

private:
	CSCWaveformTableInterface m_wft;
};

class fakeTester
{
public:
	fakeTester();
	~fakeTester();

	void	getTimingNames( std::vector<std::string>& nameList );
	CSCTimingInterface	*Timing( const std::string& name );
	CSCDCLevelsInterface	*createDCLevels( const std::string& name );
	CSCDCLevelsInterface	*DCLevels( const std::string& name );
	void	removeDCLevels( const std::string& name );
	void	getDCLevelsNames( std::vector<std::string>& nameList );
	CSCDPSInterface	*DPS();
	CSCPinPMUInterface	*PinPMU();
	CSCSequencerInterface	*Seq();
	CSCVFMInterface	*VFM();

private:
	CSCTimingInterface		m_timing;
	CSCDCLevelsInterface	m_dclevels;
	CSCDPSInterface			m_dps;
	CSCPinPMUInterface		m_ppmu;
	CSCSequencerInterface	m_seq;
	CSCVFMInterface			m_vfm;
};

#endif
