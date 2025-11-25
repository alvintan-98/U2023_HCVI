////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HSIO_LVDSBUSTest.hxx
//
// Purpose: Contains HSIO LVDSBUS Test definition.
//
// History:
//          2009/10/28 Adel Sawaya.  Rev. 1.0  Created
//
/////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOLVDSBUSTest_HXX
#define HSIOLVDSBUSTest_HXX
#include "dcvTask.hxx"
#include "HsioSDFpga.hxx"

class LapisLvdsData;
class LvdsSetups;

class HSIO_LVDSBUSTest : public DcvTask {

protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();

	UTL_RESOURCE_MANAGER* UtlResourceManager;
	EV_Pgid _pinId;
	DcvStatus testLVDSBUS( EV_Pgid inPins, int testID, int slot, EV_Pgid currSlotPgId, evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane);
	boolean checkPerLapisEye (LapisLvdsData dataTbl[], evPinIterator pinInfoByLapi, int slots, int testID);
	void plotPerChanEye (LapisLvdsData dataTbl[], evPinIterator pinInfoByChan);
	boolean processData (LapisLvdsData dataTbl[],int testID, int slot, evPinIterator pinInfoByLapis);
	void printRuler(int tab );
	boolean checkPerLapisEdges(LapisLvdsData dataTbl[], int testID, int slot, evPinIterator pinInfoByLapis);
	void defaultdataTblSim(LapisLvdsData dataTbl[], int yStep, int slot );
	void calcLvdsPhase(LapisLvdsData dataTbl[], int offset, int phases[] );
	void calcLvdsPhase_o(LapisLvdsData dataTbl[], int offset, int phases[] );
	int LvdsCenterByUi(int centerAtMaxUi);
	boolean setLVDSPhase(HsioSDFpga sd, int phases[], int slot, evPinIterator pinInfoBySD);
	double collectionMin(std::vector<double> passingSteps);
	double collectionMax(std::vector<double> passingSteps);
	double mean_val(std::vector<double> passingSteps);
	void adjustCalCenters(LapisLvdsData dataTbl[],int slot, evPinIterator pinInfoByLapis);
	boolean postPatternCompletion(LapisLvdsData dataTbl[], int yStep, int slot, EV_Pgid currSlotPgId, evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane, boolean isRulerPr);
	boolean postPatternCompletionDrv(LapisLvdsData dataTbl[], int yStep, int slot, EV_Pgid currSlotPgId, evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane, boolean isRulerPr);

	virtual boolean checkPerLapisEye_perFreq (LapisLvdsData dataTbl[], evPinIterator pinInfoByLapi, int slots, int testID, int yStep);
	virtual boolean getEyeCenters(LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis);
	virtual	void updateCalData(LapisLvdsData dataTbl[], int slot, evPinIterator pinInfoByLapis);

	//	DcvStatus postUiSetup( UTL_RESOURCE_MANAGER* UtlResourceManager );
public:
 	const static int NUM_Y_STEPS_MAX = 60;  // Number of different frequencies that are allowed to be used by user (in debug mode)
 	const static int NUM_X_STEPS_MAX = 256;  // Number of different frequencies that are allowed to be used by user (in debug mode)
	const static int NUM_X_INC = 1;
	const static int NUM_Y_REPEATS = 1;
 	const static int NUM_Y_STEPS = 9;  // Number of frequency steps
    const  static int NUM_X_STEPS_VRF    = 140; // Number of phase steps for Verify
    const  static int MIN_MARGIN_VRF    = 8; // Number of solid phase passes around the center of the eye. For Verify
    const  static int NUM_X_STEPS_CAL = 256; // Number of phase steps for Cal
  const  static int NUM_X_STEPS = 140; // Number of phase steps for Checker
	const  static int NUM_LAPIS_CHAN = 4; // There are 4 channels for drive and 4 for Receive per Lapis
    const  static int NUM_LAPIS = 2;
	const  static int CENTER_DCM = 60; // Sapphire has 50 for the Compare channels.
	const  static int CENTER_DCM_DRV =60; // Sapphire has 50 for the Compare channels.
	const  static int CENTER_RX_EYE = 200; // default RX eye at max frequency (6.4Ghz)
	const  static int CENTER_TX_EYE = 170; // default TX eye at max frequency (6.4Ghz)
	const  static int CENTER_RX_EYE_4Ghz = 132; // default RX eye at max frequency (4.0Ghz)
	const  static int CENTER_TX_EYE_4Ghz = 124; // default TX eye at max frequency (4.0Ghz)
	enum HsioLvdsDcvSelection {_CHK_, _CAL_, _VRF_};

	boolean _isDrive;
	boolean _is4Ghz;


protected:
	int _num_x_Inc;
	int _num_x_steps;
	int _num_y_steps;
	boolean _runDriveSide;
	boolean _runReceiveSide;
	boolean _isCalMode;
	boolean _isVrfMode;
	boolean _isChkMode;
	boolean _diagFail;
	boolean _dataLogRaw;
	double _startFreq;
	double _stopFreq;
	double _stepFreq;
	bool _debug;
	double ui;
	double TimingGCD;
	int uiStep;
    double uiStepTbl[NUM_Y_STEPS_MAX * NUM_Y_REPEATS];
	const  static int NUM_CHAN=8; // There are 8 compare channels per board.
	const  static int STR_FORMAT=11;
	char uiStepStrs[NUM_Y_STEPS_MAX * NUM_Y_REPEATS][64];


public:
	HSIO_LVDSBUSTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw, LvdsSetups LvdsDbgParam, HsioLvdsDcvSelection dcvMode=_CHK_);
	virtual ~HSIO_LVDSBUSTest(){};
};

class LapisLvdsData {
public:
	int lvdsArray[HSIO_LVDSBUSTest::NUM_Y_STEPS_MAX * HSIO_LVDSBUSTest::NUM_Y_REPEATS][HSIO_LVDSBUSTest::NUM_X_STEPS_MAX][HSIO_LVDSBUSTest::NUM_LAPIS_CHAN];
	int eyeCenter;
	boolean good;
	LapisLvdsData(){
		int i = 0, j=0, k=0;
		for ( i = 0; i <(HSIO_LVDSBUSTest::NUM_Y_STEPS_MAX * HSIO_LVDSBUSTest::NUM_Y_REPEATS) ; i++){
			for ( j = 0; j < HSIO_LVDSBUSTest::NUM_X_STEPS_MAX; j++){
				for ( k = 0; k < HSIO_LVDSBUSTest::NUM_LAPIS_CHAN; k++){
					lvdsArray[i][j][k] = 0;
				}
			}
		}
			eyeCenter = HSIO_LVDSBUSTest::CENTER_DCM;
		good = false;
	}

};

class LvdsSetups {
public:

	boolean isDrive;  // to execute Drive only
	boolean isStrobe; // to execute Srobe only
	boolean isDebug;  // if we want to run in debug mode. Note that none of the below envs will take effects if this flag is false
	double startFreq; // Overide to the default freq. Start Frequency
	double stopFreq; // Overide to the default freq. Stop Frequency
	double stepFreq; // Overide to the default freq. Frequency Step

	LvdsSetups(boolean drv, boolean stb, double freqStart, double freqStop, double freqStep, boolean debug){
		isDebug=debug;
		isDrive=drv;
		isStrobe=stb;
		startFreq=freqStart;
		stopFreq=freqStop;
		stepFreq=freqStep;
	}

};
#endif

