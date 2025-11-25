#pragma once
//Linux Style EOL
#if !defined(_CSCHDVITASKBASE_H_)
#define      _CSCHDVITASKBASE_H_

/*******************************************************************************
 *             Copyright(C) 2007 Salland Engineering                           *
 *******************************************************************************/

/*
 *
 * FILE   CSCHDVITaskBase.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all HDVI diags and calls.
 *     It extends CTaskBase with some HDVI specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Apr 03, 2007 NA Colijn -  Created
 *-------------------------------------------------------------------------------
 * Revision: $Rev: 877 $
 *
 * SPR 134557 - Split the test number into 4 different enums.  Removed the upper digit
 *              as this value is handled by the DCV datalogger.
 *
 * INCLUDES
 */

#include <iostream>
#include "dcTaskBase.h"
#include <CSCHDVIType.h>
#include <cmath>
#include <vector>
#include <string>
#include "vector"
#include "string"
#include <stdexcept>
#include <sstream>
#include <bitset>
#include "CSCHDVICSVSupport.h"

#include "CSCDiagSigGroup.h"
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <map>
#include <cstring>
#include "DIBUType.h"
#include "CSCDMMService.h"

/*
 * Temp defines for HP3458A
 */

#define A3458A_hundredMiliVolt hundredMiliVolt
#define A3458A_oneVolt oneVolt
#define A3458A_tenVolt tenVolt
#define A3458A_hundredVolt hundredVolt
#define A3458A_thousandVolt thousandVolt
#define A3458A_defaultVolt defaultVolt

#define A3458A_tenOhm tenOhm
#define A3458A_fiftyOhm fiftyOhm
#define A3458A_hundredOhm hundredOhm
#define A3458A_oneKOhm oneKOhm
#define A3458A_tenKOhm tenKOhm
#define A3458A_hundredKOhm hundredKOhm
#define A3458A_oneMOhm oneMOhm
#define A3458A_tenMOhm tenMOhm
#define A3458A_hundredMOhm hundredMOhm
#define A3458A_defaultOhm defaultOhm

#define A3458A_tenMiliAmp tenMiliAmp
#define A3458A_hundredMiliAmp hundredMiliAmp
#define A3458A_defaultAmp defaultAmp

#define A3458A_port0 port0
#define A3458A_port1 port1

#define A3458A_Volt Volt
#define A3458A_Curr Curr
#define A3458A_Res Res
#define A3458A_FRes FRes

#define A3458A_two_Wire two_Wire
#define A3458A_four_Wire four_Wire

#define A3458A_AUTO_ZERO_OFF AUTO_ZERO_OFF
#define A3458A_AUTO_ZERO_ONCE AUTO_ZERO_ONCE
#define A3458A_AUTO_ZERO_ON AUTO_ZERO_ON

#define IR3_SPEC_CHANGE_VALUE 7e-3

// end of temp defines */

using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

// Testnumber format:
// TTTSSRXXXX or TTTSSXXXXX
//
// TTT      = Main test number
// SS       = Sub Test number
// R        = Range (optional, can also be used as measure point number)
// (X)XXXX  = measure point number

#define TN_SUBTESTNR_OFFSET 100000
#define TN_RANGE_OFFSET     10000

enum HDVI_CalTestNumbers
{
	// Calibration
	// Used in CSCHDVICalibartion.cpp
	// Used in CSCHDVIPASCalibration.cpp
	HDVI_TN_CAL_RESISTORS           =  0, //100,
	HDVI_TN_CAL_DAC                 =  1, //101,
	HDVI_TN_CAL_ADC                 =  2, //102,
	HDVI_TN_CAL_CMRR                =  3, //103,
	HDVI_TN_CAL_IMOS                =  4, //104,  //NOT USED?
	HDVI_TN_CAL_VF                  =  5, //105,
	HDVI_TN_CAL_IF                  =  6, //106,
	HDVI_TN_CAL_VM                  =  7, //107,
	HDVI_TN_CAL_IM                  =  8, //108,
	HDVI_TN_CAL_VCLAMP              =  9, //109,
	HDVI_TN_CAL_ICLAMP              = 10, //110,  //NOT USED?
	HDVI_TN_CAL_PAS                 = 11, //111,
	HDVI_TN_CAL_FVHI                = 12  //112,
};

enum HDVI_FactVrfTestNumbers
{
	// Factory Verification
	HDVI_TN_VERI_CALHDW_CHECK       = 0, //200,
	HDVI_TN_VERI_VFVM               = 1, //201,
	HDVI_TN_VERI_VFIM               = 2, //202,
	HDVI_TN_VERI_IFVM               = 3, //203,
	HDVI_TN_VERI_IFIM               = 4, //204,
	HDVI_TN_VERI_VCLAMP             = 5, //205,
	HDVI_TN_VERI_ICLAMP             = 6, //206,
	HDVI_TN_VERI_PAS                = 7, //207,
	HDVI_TN_VERI_MVDIFF             = 8, //208,
	HDVI_TN_VERI_RESOURCE           = 9  //210,
};

enum HDVI_CkTestNumbers
{
	// Diagnostics
	HDVI_TN_DIAG_PAS_WAVEFORM       =  0, //300,
	HDVI_TN_DIAG_VIS_WAVEFORM       =  1, //301,
	HDVI_TN_DIAG_GANG_RELAY         =  2, //302,
	HDVI_TN_DIAG_ADC_CHECK          =  3, //303,
	HDVI_TN_DIAG_ALARM_CHECK        =  4, //304,
	HDVI_TN_DIAG_USE_CAL_SET        =  5, //305,
	HDVI_TN_DIAG_COMMUNICATION      =  6, //306,
	HDVI_TN_DIAG_EVENT_CHECK        =  7, //307,
	HDVI_TN_DIAG_RELAY_MATRIX       =  8, //308,
	HDVI_TN_DIAG_RESET_CHECK        =  9, //309,
	HDVI_TN_DIAG_GROUP_SITE_CHECK   = 10, //310,
	HDVI_TN_DIAG_MEM_CHECK          = 11, //311,
	HDVI_TN_DIAG_VIS_CAPTURE        = 12, //312,
	HDVI_TN_DIAG_SPAN_CHECK         = 13, //313,
	HDVI_TN_DIAG_GANG_CHECK         = 14, //314,
	HDVI_TN_DIAG_LEAKAGE            = 15, //315,
	HDVI_TN_DIAG_DIFF	            = 16, //316,
	HDVI_TN_DIAG_CHECK_LOCAL_BUS    = 17, //317,
	HDVI_TN_DIAG_CHECK_HS_BUS       = 18, //318,
	HDVI_TN_DIAG_CHECK_JUPITER      = 19, //319,
	HDVI_TN_DIAG_CHECK_PAS          = 20, //320,
	HDVI_TN_DIAG_POWERUP_RESET      = 21, //321,
	HDVI_TN_DIAG_SOFTWARE_RESET     = 22, //322,
	HDVI_TN_DIAG_SRAM               = 23, //323,
	HDVI_TN_DIAG_FLASH              = 24, //324,
	HDVI_TN_DIAG_VIS_CAPTURE_MEM    = 25, //325,
	HDVI_TN_DIAG_FLASH_DIAG         = 26  //326,
};

enum HDVI_CustVrfTestNumbers
{
	// QuickCheck (Customer Verification)
	HDVI_TN_QUICKCHECK_VFIM         = 2, //402,
	HDVI_TN_QUICKCHECK_IFVM         = 3, //403,
	HDVI_TN_QUICKCHECK_VCLAMP       = 5, //405,
	HDVI_TN_QUICKCHECK_ICLAMP       = 6, //406,
	HDVI_TN_QUICKCHECK_PAS          = 7  //407
};

#define SMC_LIMIT 1.0;

#define LOGFILE (std::cout)

#define SMC_HDVI_ALLCHANNELSGROUP (135 + IC_SG_User_StartGrp)
#define SMC_HDVI_EVENCHANNELSGROUP (136 + IC_SG_User_StartGrp)
#define SMC_HDVI_ODDCHANNELSGROUP (137 + IC_SG_User_StartGrp)

class CSCHP34401AMeter;

enum voltMeter
{
	None            = 0,
	HP34401A        = 1,
	Agilent3458A    = 2
};

/**
 Description:
 \n This class supports the HDVI instrument type. It is the child of
 CInstrumentType base class. It provides access to HDVI type boards
 to users. Board specific parameters will be checked at this class. On
 this level it searches for board list to operate from resource map
 associated with the qualified sites and given system signal ID.
 \n
*/
//	static bool m_DIBU_found;
//	static int m_DIBU_slot;

class CSCHDVITaskBase: public CTaskBase
{
public:
	CSCHDVITaskBase();
	~CSCHDVITaskBase();

	//##Documentation
	//## The main procedure called to start the test
	//## this function must be implemented by the inherited tasks
	virtual bool test() = 0;
	//##Documentation
	//## This function is called by the smc to start a test.
	virtual int runTask();

	//static void loadDiagonalResMap(int slot) throw ( std::domain_error );
	void loadDiagonalResMap(vector<int> slotVec, int gangedChannels);

	//##Documentation
	//## Interface to the CSCHDViType
	CSCHDVIType* inst() {return m_inst;};
	//##Documentation
	//## returns the active slot
	int  slot() {return m_slot;};
	//##Documentation
	//## returns the active signal
	csc::SignalID sig() {return m_signal;};
	//##Documentation
	//## Select a signal based on a given channel
	csc::SignalID sig(csc::UINT32 channel) {return channelToSignal(channel);};
	//##Documentation
	//## returns the active channel
	int channel() {return m_channel;};
	//##Documentation
	//## Sets the active channel
	void setChannel(int ch) {m_channel = ch; m_signal = channelToSignal(m_channel);};
	//##Documentation
	//## Selects all channels
	void selectAllChannels() {m_signal = (csc::keInstrumentType_HDVI << 24) | SMC_HDVI_ALLCHANNELSGROUP;};
	//##Documentation
	//## Selects even channels
	void selectEvenChannels() {m_signal = (csc::keInstrumentType_HDVI << 24) | SMC_HDVI_EVENCHANNELSGROUP;};
	//##Documentation
	//## Selects odd channels
	void selectOddChannels() {m_signal = (csc::keInstrumentType_HDVI << 24) | SMC_HDVI_ODDCHANNELSGROUP;};
	//##Documentation
	//## returns the current result of the tast
	teTaskResult result() {return m_result;};
	//##Documentation
	//## Sets the result of the taks
	void setResult(teTaskResult pass) {m_result = pass;};
	void setResult(bool pass) {pass ? (m_result = keTR_PASSED) : (m_result = keTR_FAILED);};
	//##Documentation
	//## Sets the result of the task to passed (true)
	void setPass() {m_result = keTR_PASSED;};
	//##Documentation
	//## Sets the result of the task to failed (false)
	void setFail() {m_result = keTR_FAILED;};
	//##Documentation
	//## Sets the result of the task to failed (false)
	void setAbort() {m_result = keTR_ABORTED;};
	//##Documentation
	//## returns the first channel
	int firstChannel() {return m_firstChannel;};
	//##Documentation
	//## Returns the last channel
	int lastChannel() {return m_lastChannel;};
	//##Documentation
	//## Checks if the selected volt meter is available
	bool isVMAvailable(voltMeter meter);
	//##Documentation
	//## Returns a pointer to the HP 34401A volt meter
	CSCHP34401AMeter* vm_HP34401A();
	//##Documentation
	//## return a pointer to the AGILENT 3458A volt meter
	CSCDMMInterface* vm_AGILENT3458A();
	//##Documentation
	//## return a pointer to the first available DMM
	CSCDMMInterface* getDMM();
	//##Documentation
	//## enable the boards parallel option
	void enableBoardsParallel() {m_boardsParallel = true;};
	//##Documentation
	//## disable the boards parallel option
	void disableBoardsParallel() {m_boardsParallel = false;};
	//##Documentation
	//## retrieve the number of boards to test parallel
	int boardCount() {return m_boardCount;};
	//##Documentation
	//## get the actual board number
	int board() {return m_board;};
	//##Documentation
	//## set specific board active
	void setBoardActive(int board);

	// result reporting
	int ReportMsrmntResult(teTaskResult result);
	void dispResultHeaderDbl();
	int ReportMsrmntResult( csc::UINT32 testnr,
							csc::UINT32 subtestnr,
							double expected,
							double lowlimit,
							double result,
							double highlimit,
							std::string szComment = "",
							std::string szUnit = "",
							ScaleFactors nScaleFactor = sf_None);

	int ReportMsrmntResultOSI(int testINumber,
							const std::string& testName,
							STI_UNITS          unit,
							double             lowlimit,
							double             actualData,
							double             highlimit,
							std::string        szComment);
	int getTestID(int test_n, int subtest_n);
	int getTestID(int subtest_n);

	//##Documentation
	//## Returns the limit spec, 1 = 100%
	inline double getLimitSpec() {return SMC_LIMIT;};

	bool isDIBPresent() { return m_DIBPresent; };

	hardwareID get_HardwareID() { return m_HARDWARE_ID; };

	void loadResourceMap(int nrGangedChannels);

	void setCurrentTaskName(const char* strTaskName){m_strCurrentTaskName = strTaskName;}
	const char* getCurrentTaskName(){return m_strCurrentTaskName;}
	const char* m_strCurrentTaskName;
	int m_iAction;

protected:
	//##Documentation
	//## initializes the card in the selected slot
	virtual bool initSlot(int s);
	//##Documentation
	//## converts the given channel to a signal number
	virtual csc::SignalID channelToSignal(csc::UINT32 channel);
	//##Documentation
	//## Returns a reference to the message stream
	//## Strings writting to this stream are shown in the smc output window
	std::ostringstream& msg() {return m_msgStream;};
	//##Documentation
	//## returns a new message
	void newMsg() {m_msgStream.str("");};
	//##Documentation
	//## returns a new message based on the given string
	std::ostringstream& msg(const char* newStr) {m_msgStream.str(newStr);m_msgStream.clear();m_msgStream.seekp(0,std::ios::end);return m_msgStream;};
	//##Documentation


	//##Documentation
	//## Waits a number of secnds
	static void wait(double waitTime);
	//##Documentation
	//## Gets the calibrated resistor from flash
	double readResitorValueFormFlash(calLoadOptions Resistor);
	//##Documentation
	//## Gets the build date of the task
	virtual std::string getBuildDate();
	//##Documentation
	//## Gets the build time of the task
	virtual std::string getBuildTime();
	//##Documentation
	//## Gets version of the task
	virtual csc::UINT32 getVersion();

	//##Documentation
	//## Wait for the HDVI to become ready
	bool waitForHdviReady(void);

	//##Documentation
	//## Read Jupiter temperature for a given channel. 
	//## Must select a channel before calling this function
        void readTemperature(double & vaVbTemp);

	//##Documentation
	//## Read and datalog Jupiter temperature for all channels 
	bool readTemperature(
		double loLimit,
		double hiLimit,
		int dlogId,
		std::string const & dlogMsg);

private:
	static int getNumberOfHDVIInstruments ( );

	CSCHDVIType* m_inst;
	int m_channel;
	int m_firstChannel;
	int m_lastChannel;
	int m_slot;
	int m_boardCount;
	int m_board;
	vector<int> m_SlotVec;

	csc::SignalID m_signal;
	std::ostringstream m_msgStream;
	bool m_readSampleRam;
	teTaskResult m_result;
	CSCHP34401AMeter* m_vm34401A;
	CSCDMMInterface* m_vm3458A;
	CSCDMMInterface* m_DMM;
	bool m_boardsParallel;

	csc::teOnlineMode m_testerMode;
	bool m_DIBPresent;
	bool m_ResultHeaderShown;

	CSCDMMService* m_DMMService;

	CSC::Services::Dibu::DIBUType* m_DIBUType;

	CSVDataSet* m_CSVDataSet;

	csc::UINT32 ReadFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos);

	hardwareID m_HARDWARE_ID;
	#define HWREV_3_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_3)
	#define HWREV_4_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_4)
	#define HWREV_5_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_5)
	#define HWREV_6_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_6)
	#define HWREV_7_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_7)
	#define HWREV_8_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_8)
	#define HWREV_9_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_9)
	#define HWREV_A_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_A)
	#define HWREV_B_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_B)
	#define HWREV_C_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_C)
	#define HWREV_D_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_D)
	#define HWREV_E_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_E)
	#define HWREV_F_OR_NEWER    (get_HardwareID() >= HDVI_BOARD_REV_F)
};

#define FOR_EACH_SEL_CH(iChannel) \
	for (iChannel = 0 ; iChannel < 72; ++iChannel)
/*
	for(iChannel= \
		GetNumberOfSelectedChannels() ? GetFirstSelectedChannelID() : 0 ; \
		GetNumberOfSelectedChannels() ? (iChannel != -1) : static_cast<unsigned int>(iChannel) < static_cast<unsigned int>(HDVI_NUMBEROFCHANNELS); \
		GetNumberOfSelectedChannels() ? (iChannel = GetNextSelectedChannelID(iChannel)) : iChannel++ )
*/
#endif   //   _CSCHDVITASKBASE_H_
