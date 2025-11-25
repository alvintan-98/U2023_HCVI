//Linux Style EOL
#ifndef __CSHDVICalibration__H__
#define __CSHDVICalibration__H__
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSHDVICalibration.h
 **	DESCRIPTION:	Declaration of HDVI Calibration
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * May 1st 2007, DJS: Created
 *
 * Revision: $Rev: 877 $
 * End revision history */

#include "CSCHDVICalibrationTaskBase.h"

#define HDVI_AUTO_FLASH_SAVE // when enabled the save of calibration data in flash is done during channel calibration.

class CHDVICalRecordTemperature:
	public CSCHDVITaskBase
{
public:
// Construction/destruction
	CHDVICalRecordTemperature() {}
	~CHDVICalRecordTemperature() {}
// Overrided:
	virtual void registerTask() {}

	virtual bool test();
	virtual void UpdateCharParams();
	virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};

/**
  * 	\brief	Class for General Calibration isues (boardwise).
  *
  *	Into this class the general HDVI calibration is performed.
  *	The class does calibration tasks who are not for one particular channel.
  */
class CSHDVIGeneralCalibration:
	public CSCHDVICalibrationTaskBase
{
 public:
// Construction/destruction
	CSHDVIGeneralCalibration() {}
	~CSHDVIGeneralCalibration() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); //SMC+ support
private:
	CSCDMMInterface* m_meter;

	// local functionality within the calibration task
	int DoAdcCalibration(int iChannel,int iBoardNumber);         // calibration of the ADC
	int DoResistorCalibration(int iBoardNumber);    // calibration of the Resistors

	// additional functions for calculation and so on
	double dblDoADCMeasurement(JupiterVRanges eVrange);	// do a measurement with the ADC

	std::string getBuildDate();
	std::string getBuildTime();
	csc::UINT32 getVersion();
};

/**
  * 	\brief	Class for Channel Calibration.
  *
  *	Into this class the HDVI channel calibration is performed.
  *	The class does calibration tasks for each particular channel.
  */
class CSHDVIChannelCalibration:
	public CSCHDVICalibrationTaskBase
{
public:
// Construction/destruction
	CSHDVIChannelCalibration();
	~CSHDVIChannelCalibration() {}
// Overrided:
	virtual void registerTask();
	virtual bool test();
	virtual void UpdateCharParams(); //SMC+ support
private:
	CSCDMMInterface* m_meter;
	bool m_UseAgilent;

	double m_floatParam; //HDVI/SAVE_CAL_ALWAYS
	std::vector<bool> m_calPF;
	
	// set fail for a spoecific board (initialized to true in channel cal
	bool setCalFail(int boardnr);
	// returns true if the cal passed
	bool getCalPassed(int boardnr);

	// local functionality within the calibration task
	int DoDacCalibration();			// calibration of the Dac
	int DoFvMvCalibration();		// calibration of the Voltage ranges
    int DoMvPasCalibration();       // calibrate the MV for PAS ADC measurements
	int DoMvDiffCalibration();		// calibrate MV differential on even and odd channel
	int DoCmrrCalibration();		// calibrate the CMRR values
	int DoMiCalibration();			// calibrate MI IRange IR2, IR1 and IR0
	int DoFiMiCalibration();		// calibrate FIMI IRange IR3, IR4 and IR5
	int DoVClampsCalibration();		// calibrate VClamps
	
	// PAS calibration functions
	// calibrate the PAS (main function)
	int DoPASCalibration();
	// PAS calibration per channel
	int DoPASChannelCalibration(csc::UINT32 uiChannel);
	
	// calibrate the PAS module itself
	int DoPASOnlyCalibration(int iPasChannel, int iRangeCounter);
	// calibrate the PAS through the Jupiter
	int DoPASthroughJupiterCalibration(csc::UINT32 uiChannel); 
	int DoDirectPASOnlyCalibration(int iPasChannel, int iRangeCounter);
	// find the optimal channel to base the PAS calibration on
	int FindOptimalPasCalChannel(int iPasChannel, int iRangeCounter);

	int DoRtDacBitsCalibration(int iChannelNumber, JupiterVRanges eVrange);
	int DoRtDacGainSegmentCalibration(int iChannelNumber);
	int DoRtDacOffsetSegmentCalibration(int iChannelNumber);

	std::string getBuildDate();
	std::string getBuildTime();
	csc::UINT32 getVersion();
};

#endif //      __CSHDVICalibration__H__
