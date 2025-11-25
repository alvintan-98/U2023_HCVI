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
// Module: HSIO_LVDSBUSTest.cxx
//
// Purpose: Contains HSIO LVDSBUS Test definition.
//
// History:
//          2009/10/28 Adel Sawaya.  Rev. 1.0  Created
//
/////////////////////////////////////////////////////////////////////////////////////

#include "HSIO_LVDSBUSTest.hxx"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioLapisFpga.hxx"
#include "HsioDcvLibrary.hxx"

#undef max
#undef min
#include <limits> // for max()
#include <set>
#include <sstream>

#include "HsioLapisFreq.hxx"
#include "DcvDlogControl.h"             // for DCV::DcvDlogControl::GetDlogLevel()

#define LVDSBUSCK_AUTONUM        -10

extern boolean isExtendedMode;


void HSIO_LVDSBUSTest::setup()
{
}

void HSIO_LVDSBUSTest::cleanup()
{
}

HSIO_LVDSBUSTest::HSIO_LVDSBUSTest(from_dcv_controller* dcvData, EV_Pgid  pinId,
								   boolean dataLogRaw, LvdsSetups LvdsDbgParam, HsioLvdsDcvSelection dcvMode) : DcvTask(dcvData) {
	_isDrive=false;
	_is4Ghz=false;
	_pinId = pinId;
	//	ui = 156.25e-12;
	ui = 312.5e-12;
	//TimingGCD = 156.25e-12;
	TimingGCD = ui;
	uiStep = 0;
	_debug=false;
	_dataLogRaw=dataLogRaw;
	_diagFail=false;
	_isChkMode=false;
	_isCalMode=false;
	_isVrfMode=false;
	_runDriveSide=LvdsDbgParam.isDrive;
	_runReceiveSide=LvdsDbgParam.isStrobe;

	_num_x_steps=NUM_X_STEPS;
	_num_x_Inc=NUM_X_INC;

	switch (dcvMode)
		{
		case _CHK_:
			_isChkMode=true;
			_num_x_steps=NUM_X_STEPS;
			break;
		case _CAL_:
			_isCalMode=true;
			_num_x_steps=NUM_X_STEPS_CAL;
			break;
		case _VRF_:
			_isVrfMode=true;
			_num_x_steps=NUM_X_STEPS_VRF;
			if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
				_num_x_steps=220;
			break;
		}

	if (LvdsDbgParam.isDebug){
		_debug=true;
		_startFreq=LvdsDbgParam.startFreq;
		_stopFreq=LvdsDbgParam.stopFreq;
		_stepFreq=LvdsDbgParam.stepFreq;
	}


};

void HSIO_LVDSBUSTest::printRuler(int tab){
	std::stringstream msgRuler;
	std::string msgTab(std::min(tab, 64), ' ');

	if (_isCalMode){
		msgRuler << msgTab << "0000000000111111111122222222223333333333444444444455555555556666666666777777777788888888889999999999000000000011111111112222222222333333333344444444445555555555666666666677777777778888888888999999999900000000001111111111222222222233333333334444444444555555"
		         << "\n" 
		         << msgTab << "0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345";
	}
	else{
		msgRuler << msgTab << "00000000001111111111222222222233333333334444444444555555555566666666667777777777888888888899999999990000000000111111111122222222223333333333"
		         << "\n"
		         << msgTab << "01234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789";
	}
	tester->DLogTestMessage(0, msgRuler.str().c_str());
}

// This is implimented in the verify codes.
boolean HSIO_LVDSBUSTest::checkPerLapisEye_perFreq  ( LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis,
													  int slot, int testID, int yStep){
	return true;
}

boolean HSIO_LVDSBUSTest::checkPerLapisEye ( LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis,
										  int slot, int testID){
	boolean testStatus = true;
	int lapisAggEye[_num_x_steps];
	unsigned const buflen=1024;
	char  rStr[buflen];
	int lap,chan,yStep,xStep;
	boolean isRulerPrinted=false;
	int eyeCenterArr[NUM_LAPIS_CHAN];

	sprintf (rStr,"%s", "\0");
	//tester->DLogTestMessage(0, "  Start per Lapis Eye Shmoo Plots...\n");
	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.

		for (int i = 0; i <_num_x_steps ; i++)
			lapisAggEye[i] = 0;

		char rStr2[buflen];
		snprintf (rStr2, buflen, "%sSlot %3d Lapis %d aggEye ",rStr, slot, lap);
		strncpy(rStr, rStr2, buflen);

		for ( chan = 0; chan < NUM_LAPIS_CHAN; chan++){
			for( yStep = 0; yStep < (_num_y_steps * NUM_Y_REPEATS); yStep++){
				for( xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
					lapisAggEye[xStep] |= (dataTbl[lap].lvdsArray[yStep][xStep][chan] << chan);
			}
		}

		int firstEdge=0; // Start with a none zero number
		int width = 0;
		int minWidth = 4;

		for(int xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			if (( _num_x_steps/ 2) == xStep){
				char rStr2[buflen];
				snprintf (rStr2, buflen, "%s|",rStr);
				strncpy(rStr, rStr2, buflen);
				if (lapisAggEye[xStep] == 0) width++;
			}
			else{
				if (lapisAggEye[xStep] == 0){
					char rStr2[buflen];
					snprintf (rStr2, buflen, "%s_",rStr);
					strncpy(rStr, rStr2, buflen);
					width++;
					if ((width > minWidth) && (firstEdge == 0))
						firstEdge = xStep - minWidth;
				}
				else {
					char rStr2[buflen];
					snprintf (rStr2, buflen, "%sX",rStr);
					strncpy(rStr, rStr2, buflen);
				}
			}
		}
		int eyeCenter = firstEdge + (int) ((width / 2)+0.5);

		eyeCenter *=_num_x_Inc;
		width *=_num_x_Inc;
	    firstEdge *=_num_x_Inc;

		eyeCenter%=256;
		width%=256;
		firstEdge%=256;

		eyeCenterArr[lap]=eyeCenter;
		if ((DCV::DcvDlogControl::GetDlogLevel() == DCV::DLOG_ON) || (testStatus==false)) { // if datalog "all" or failure
			if (width > 0) {
				char rStr2[buflen];
				snprintf (rStr2, buflen, "%s Meas Center = %d : Width = %d, FirstEdge=%d, Expected center=%d",rStr,eyeCenter, width, firstEdge, dataTbl[lap].eyeCenter );
				strncpy(rStr, rStr2, buflen);
			}
			else {
				char rStr2[buflen];
				snprintf (rStr2, buflen, "%s <no eye>",rStr);
				strncpy(rStr, rStr2, buflen);
			}

			if(!isRulerPrinted){
				isRulerPrinted= true;
				printRuler( 24 );
			}
			tester->DLogTestMessage(0, rStr);
		}
		sprintf (rStr,"%s", "\0");

		//	if (_isVrfMode){
		//		testStatus &= tester->DLog(testID, "Eye Center solid pass L margin Verify", solidPass_L, MIN_MARGIN_VRF, NUM_X_STEPS_MAX, U_INT, "", slot, lap*16/*0 or 16*/);
		//		testStatus &= tester->DLog(testID, "Eye Center solid pass R margin Verify", solidPass_R, MIN_MARGIN_VRF, NUM_X_STEPS_MAX, U_INT, "", slot, lap*16/*0 or 16*/);
		//	}//	if (_isVrfMode)
	}


	//tester->DLogTestMessage(0, "\n  Done per Lapis Eye Shmoo Plots...\n");
	return testStatus;
}

//find the min in the collection.
double HSIO_LVDSBUSTest::collectionMin(std::vector<double> passingSteps){
	double minvalue=std::numeric_limits<double>::max();

	for (int i = 0; i < passingSteps.size(); i++){
		if ( passingSteps[i]<minvalue){
			minvalue=passingSteps[i];
		}
	}
	return minvalue;
}

//find the max in the collection.
double HSIO_LVDSBUSTest::collectionMax(std::vector<double> passingSteps){
	double maxvalue=std::numeric_limits<double>::min();

	for (int i = 0; i < passingSteps.size(); i++){
		if ( passingSteps[i]>maxvalue){
			maxvalue=passingSteps[i];
		}
	}
	return maxvalue;
}

double HSIO_LVDSBUSTest::mean_val(std::vector<double> passingSteps){
	double value;
	double sum = 0;
	for (int i = 0; i < passingSteps.size(); i++){
		sum += passingSteps[i];
	}
	return sum / passingSteps.size();
}

boolean HSIO_LVDSBUSTest::processData(LapisLvdsData dataTbl[],int testID, int slot, evPinIterator pinInfoByLapis){
	boolean testStatus=true, testStat1 = true;
	int optimalMargin = 15;
	int minWidth = 20; // there should be a minimum of 20 solid pass before starting the eye position
	int firstEdge = 0;
	int lastEdge = 0;
	int width = 0;
	int xStep, yStep;
	int startPos, endPos, eyeCenter, margin;
	int optimalFirstEdge, optimalLastEdge;
	boolean firstEdgeFail = false;
	boolean lastEdgeFail = false;
	char  rStr[1040];
	int lap, chan;
	int lapisAggEye[_num_x_steps];

	int eyeMinLimit = 10;
	int eyeMaxLimit = 256;

	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.
		for (int i = 0; i <_num_x_steps ; i++)
			lapisAggEye[i] = 0;

		firstEdgeFail = false;
		lastEdgeFail = false;

		for (chan = 0; chan < NUM_LAPIS_CHAN; chan++){
			for(yStep = 0; yStep < (_num_y_steps * NUM_Y_REPEATS); yStep++){
				for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
					lapisAggEye[xStep] |= (dataTbl[lap].lvdsArray[yStep][xStep][chan] << chan);
			}
		}

		firstEdge = 0;
		lastEdge = 0;
		width = 0;

		for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			if (lapisAggEye[xStep] != 0){
				if (firstEdge == 0)
					width = 0; // Clear out first edge if not the first 20 solid pass
				else if (lastEdge == 0)
					lastEdge = xStep;
			}
			else{
				width += 1;
				if ((width >= minWidth) && (firstEdge == 0))
				  firstEdge = xStep - minWidth;
			}
		}

		startPos = dataTbl[lap].eyeCenter - ( _num_x_steps/ 2);
		endPos = dataTbl[lap].eyeCenter + ( _num_x_steps/ 2);
		firstEdge = firstEdge + startPos;
		lastEdge  = lastEdge + startPos;
		eyeCenter = (firstEdge + lastEdge) / 2;
		//eyeCenter = firstEdge + (int) ((width / 2)+0.5);
		margin = eyeCenter - firstEdge;

		if ((lastEdge == 0) && (width > 0))
			lastEdge = _num_x_steps;
		if ((lastEdge - eyeCenter) < margin)
			margin = lastEdge - eyeCenter;

		//optimalFirstEdge = eyeCenter - optimalMargin;
		//optimalLastEdge = eyeCenter + optimalMargin;

		// This is the calibration file value - if good (0-255)
		eyeCenter %= 256;
		//	eyeCenter =((LvdsCenterByUi(dataTbl[lap].eyeCenter) - CENTER_DCM))+(eyeCenter-(NUM_X_STEPS_DRV / 2));

		sprintf (rStr,"Cal Eye Center. DCM Prg Phase = %d;  Measured Aggr Eye Width = %d;  firstEdge= %d; lastEdge= %d;", dataTbl[lap].eyeCenter, width, firstEdge, lastEdge);
		testStat1 = tester->DLog(testID, rStr, eyeCenter, eyeMinLimit, eyeMaxLimit, U_INT, "", slot, (lap*16)+1/*1 or 17*/);
		//testStat2 = tester->DLog(testID, "Cal Margin Last Edge",lastEdge, optimalFirstEdge, optimalLastEdge, U_INT, "", slot, lap*16/*0 or 16*/);
		/*	if ((!testStat1) ||_dataLogRaw) {
			sprintf (rStr,"\n***********************************\n");
			sprintf (rStr,"%s Test information for Lapis %d:\n", rStr, lap);
			sprintf (rStr,"%s DCM Programmed Phase          = %d \n", rStr, dataTbl[lap].eyeCenter );
			//sprintf (rStr,"%s Desired +/- Margin            = %d \n", rStr, optimalMargin);
			//sprintf (rStr,"%s Desired Latest First Edge     = %d \n", rStr, optimalFirstEdge);
			//sprintf (rStr,"%s Actual Latest First Edge      = %d \n", rStr, firstEdge);
			//sprintf (rStr,"%s Desired Earliest Last Edge    = %d \n", rStr, optimalLastEdge);
			//sprintf (rStr,"%s Actual Earliest Last Edge     = %d \n", rStr, lastEdge);
			//sprintf (rStr,"%s Measured Agg Eye Center % 256 = %d \n", rStr, eyeCenter);
			sprintf (rStr,"%s Measured Agg Eye Center = %d \n", rStr, eyeCenter);
			sprintf (rStr,"%s Measured Aggregate Eye Width  = %d \n", rStr, width);
			//sprintf (rStr,"%s Measured Aggregate Eye Margin = %d \n", rStr, margin);
			sprintf (rStr,"%s \n***********************************\n", rStr);
			tester->DLogTestMessage(0, rStr);
		}
		*/
		if(testStat1){
			dataTbl[lap].eyeCenter = eyeCenter;
			dataTbl[lap].good = true;
		}

		sprintf (rStr,"%s", "\0");
		testStatus &= testStat1;

	}
	return testStatus;
}

void HSIO_LVDSBUSTest::updateCalData(LapisLvdsData dataTbl[], int slot, evPinIterator pinInfoByLapis){

	// This V function is implemented in the Calibration file (HSIO_LVDSBUSCal)
	return ;
}


void HSIO_LVDSBUSTest::plotPerChanEye(LapisLvdsData dataTbl[], evPinIterator pinInfoByChan){
	//double maxPassStep=std::numeric_limits<double>::min(), sumVal=0.0;
	double maxPassStep=0.0 ;
	double minPassStep= 0.0, meanPassStep=0.0;
	signed int chanEye[_num_x_steps];
	unsigned const buflen=1024;
	char  rStr[buflen];
	sprintf (rStr,"%s", "\0");
	int chan,yStep,xStep;
	std::vector<double> passSteps;

	//tester->DLogTestMessage(1, " Start per Channel Eye Shmoo Plots...");

	//for ( chan = 0; chan < NUM_CHAN; chan++){
	pinInfoByChan.Start();
	for (EV_Pgid currPin = pinInfoByChan.Next(); !pinInfoByChan.Done(); currPin = pinInfoByChan.Next()) { // loop on 8 channels
		int32 hsioChan = currPin.GetTCResource(1);
		chan = getPinNumberOnCard( hsioChan)/4; //The channel is actually a lane. There are 8 lanes per slot

		tester->DLogTestMessage(1, " \nShmoo Plot for Lane %d Lapis %d ", chan, (chan / NUM_LAPIS_CHAN));
		for ( yStep = 0; yStep < (_num_y_steps * NUM_Y_REPEATS); yStep++){
			for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
				chanEye[xStep] = 0;
				chanEye[xStep] |= (dataTbl[chan / NUM_LAPIS_CHAN].lvdsArray[yStep][xStep][chan % NUM_LAPIS_CHAN] << chan);
				if (chanEye[xStep] == 0){ // we have a pass
					//passSteps.push_back ( dataTbl[chan / NUM_LAPIS_CHAN].eyeCenter - (_num_x_steps / 2) + xStep );
					passSteps.push_back ( xStep);
				}
			}

			if (passSteps.size() != 0){
				minPassStep = collectionMin(passSteps)+0.5; // Adding 0.5 for rounding to int
				maxPassStep = collectionMax(passSteps)+0.5; // Adding 0.5 for rounding to int
				meanPassStep = mean_val(passSteps)+0.5;     // Adding 0.5 for rounding to int
			}

			//	if (yStep < STR_FORMAT)
			//	sprintf (rStr,"%sUI: %s ",rStr, uiStepStrs[yStep]);
			//	else
			//	sprintf (rStr,"%sUI: %s    ",rStr, uiStepStrs[yStep]);
			{
				char rStr2[buflen];
				snprintf (rStr2, buflen, "%sUI: %s  ",rStr, uiStepStrs[yStep]);
				strncpy(rStr, rStr2, buflen);
			}

			for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
				//if (dataTbl[chan / NUM_LAPIS_CHAN].eyeCenter==  xStep)
				if ((_num_x_steps / 2) == xStep) {
					char rStr2[buflen];
					snprintf (rStr2, buflen, "%s|",rStr);
					strncpy(rStr, rStr2, buflen);
				}
				else{
					char rStr2[buflen];
					if (chanEye[xStep] == 0)
						snprintf (rStr2, buflen, "%s_",rStr);
					else
						snprintf (rStr2, buflen, "%sX",rStr);
					strncpy(rStr, rStr2, buflen);
				}
			}

			{
				char rStr2[buflen];
				if (passSteps.size() > 0)
					snprintf (rStr2, buflen, "%s Center = %d : Width = %d, min=%d, max=%d",rStr,(int)meanPassStep, (int)(maxPassStep-minPassStep+1), (int)minPassStep, (int)maxPassStep );
				else
					snprintf (rStr2, buflen, "%s <no eye>",rStr);
				strncpy(rStr, rStr2, buflen);
			}

			tester->DLogTestMessage(1,rStr);
			passSteps.clear();

			sprintf (rStr,"%s", "\0");
		}
	}
	//tester->DLogTestMessage(1, "\nDone per Channel Eye Shmoo Plots...\n");
}

/*
void HSIO_LVDSBUSTest::adjustCalCenters(LapisLvdsData dataTbl[],int slot, evPinIterator pinInfoByLapis){
	double maxPassStep=0.0 ;
	double minPassStep= 0.0, meanPassStep=0.0;
	long chanEye[NUM_X_STEPS];
	char  rStr[1024];
	sprintf (rStr,"");
	int chan,yStep=0,xStep, lap;
	std::vector<double> passSteps;
	//int num_x_steps=NUM_X_STEPS;
	boolean isRulerPrinted=false;


	//for ( chan = 0; chan < NUM_CHAN; chan++){
	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 Lapis
		int32 hsioChan = currPin.GetTCResource(1);
		chan = getPinNumberOnCard( hsioChan)/4; //The channel is actually a lane. There are 8 lanes per slot
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.

		//tester->DLogTestMessage(1, " \nShmoo Plot for slot %d Lapis %d ", slot, lap);
		for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			chanEye[xStep] = 0;
			for ( chan = 0; chan < NUM_LAPIS_CHAN; chan++){
				//chanEye[xStep] = 0;
				chanEye[xStep] |= (dataTbl[lap].lvdsArray[yStep][xStep][chan] << chan);
			}
			if (chanEye[xStep] == 0){ // we have a pass
				double tmpD=dataTbl[lap].eyeCenter - (_num_x_steps / 2) + xStep;
				passSteps.push_back ( tmpD );
			}

		}
		if (passSteps.size() != 0){
			minPassStep = collectionMin(passSteps) + 0.5; // Adding 0.5 for rounding to int
			maxPassStep = collectionMax(passSteps)+ 0.5;  // Adding 0.5 for rounding to int
			meanPassStep = mean_val(passSteps)+ 0.5;      // Adding 0.5 for rounding to int
		}

		dataTbl[lap].eyeCenter = (int)meanPassStep;

		sprintf (rStr,"Slot %d Lapis %d UI: %s ", slot, lap, uiStepStrs[yStep]);


		for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			if (dataTbl[lap].eyeCenter == xStep)
				sprintf (rStr,"%s|",rStr);
			else{
				if (chanEye[xStep] == 0)
					sprintf (rStr,"%s_",rStr);
				else
					sprintf (rStr,"%sX",rStr);
			}
		}

		if (passSteps.size() > 0)
			sprintf (rStr,"%s Center = %d : Width = %d, min=%d, max=%d",rStr,(int)meanPassStep, (int)(maxPassStep-minPassStep), (int)minPassStep, (int)maxPassStep );
		else{
			sprintf (rStr,"%s <no eye>",rStr);
			_diagFail=0;
		}

		if (DCV::DcvDlogControl::GetDlogLevel() == DCV::DLOG_ON) { // if datalog "all"
			if(!isRulerPrinted){
				isRulerPrinted= true;
				printRuler(32);
			}
			tester->DLogTestMessage(1,rStr);
			passSteps.clear();

			sprintf (rStr,"");
		}
	}
}
*/

boolean HSIO_LVDSBUSTest::checkPerLapisEdges(LapisLvdsData dataTbl[], int testID, int slot, evPinIterator pinInfoByLapis){

	boolean testStatus = true;
	int marginInTics = 10; // About 4%
	int expectMarginInTics = 30;
	//double resolution = 1.0 / 256.0;
	int minWidth = 16;
	int maxWidth = 118;
	int firstEdge = 0;
	int lastEdge = 0;
	int width = 0;
	int xStep, yStep;
	int startPos, eyeCenter;
	signed int lapisAggEye [_num_x_steps];
	char  rStr[1024];
	int lap, chan;

	pinInfoByLapis.Start();
	for (EV_Pgid currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) { // loop on 2 lapis
		int32 hsioChan = currPin.GetTCResource(1);
		lap = getPinNumberOnCard( hsioChan)/16; //There are 2 lapis's per board.

		for (int i = 0; i < _num_x_steps; i++)
			lapisAggEye[i] = 0;

		firstEdge = 0;
		lastEdge = 0;
		width = 0;

		for ( chan = 0; chan < NUM_LAPIS_CHAN; chan++){
			for( yStep = 0; yStep < (_num_y_steps  * NUM_Y_REPEATS); yStep++){
				for( xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
					lapisAggEye[xStep] |= (dataTbl[lap].lvdsArray[yStep][xStep][chan] << chan);
			}
		}
		for(xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){
			if (lapisAggEye[xStep] != 0){
				if (firstEdge == 0)
					width = 0; // Clear out first edge if not 8 in a row
				else if (lastEdge == 0)
					lastEdge = xStep;
			}
			else
				{
					width += 1;
					if ((width >= minWidth) && (firstEdge == 0))
						firstEdge = xStep - minWidth;
				}
		}

		eyeCenter = dataTbl[lap].eyeCenter;

		startPos = eyeCenter - (int)((_num_x_steps / 2)+0.5); // adding 0.5 to round the results.

		if (firstEdge == -1)
			firstEdge = startPos;
		else if (width == 0)
			firstEdge = eyeCenter;
		else
			firstEdge = firstEdge + startPos;

		lastEdge  = lastEdge + startPos;

		if ((lastEdge == 0) && (width == 0))
			lastEdge = eyeCenter;

		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			width = (maxWidth -minWidth) +minWidth; // half way

		width*=_num_x_Inc;

		sprintf(rStr, " Eye Center=%d; FirstEdge=%d; LastEdge=%d  ", eyeCenter,firstEdge,lastEdge );
		testStatus &= tester->DLog(testID, "Edge width",width, minWidth, maxWidth, U_INT, rStr, slot, (lap*16)+1/*1 or 17*/);
	}
	//tester->DLogTestMessage(0, "\n Done per Lapis Phase Margin Checks...\n");
	return testStatus;
}

void HSIO_LVDSBUSTest::defaultdataTblSim(LapisLvdsData dataTbl[], int yStep, int slot ){
	boolean testStatus = true;
	int SampleXYStepsLap1[4][NUM_X_STEPS_MAX]={{1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,0,0, 0,0,0,0,1,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1},//01
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1}, //02
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1},//03
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1}};//04

	int SampleXYStepsLap2[4][NUM_X_STEPS_MAX]={{1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1},//01
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 0,0,0,0,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1}, //02
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,0,0,1,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1},//03
											   {1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0,0,0,
												0,0,0,0,0,0,0,0,0,0, 0,0,0,0,0,0,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,
												1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1}};//04

	//initialize dataTbl
	int lap = 0;

	for (int  chan = 0; chan < NUM_LAPIS_CHAN; chan++){
		for(int  xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
			dataTbl[lap].lvdsArray[yStep][xStep][chan]=SampleXYStepsLap1[chan%4][xStep];
	}
	lap = 1;
	for (int  chan = 0; chan < NUM_LAPIS_CHAN; chan++){
		for(int  xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc)
			dataTbl[lap].lvdsArray[yStep][xStep][chan]=SampleXYStepsLap2[chan%4][xStep];
	}
}

int HSIO_LVDSBUSTest::LvdsCenterByUi(int centerAtMaxUi)
{
	double calPeriod = _is4Ghz ? 0.3125 : 0.15625;	// 4GHz(for cal only) 6.4GHz cal period in ns.
	double hsUi, center;
	int centerByUi;

	if (ui > 5.0e-9)
		hsUi = ui / 32.0;
	else if (ui > 2.5e-9)
		hsUi = ui / 16.0;
	else if (ui > 1.25e-9)
		hsUi = ui / 8.0;
	else if (ui > 625.0e-12)
		hsUi = ui / 4.0;
	else if (ui > 312.5e-12)
		hsUi = ui / 2.0;

	else
		hsUi = ui;

	  center = centerAtMaxUi;
	  	center = CENTER_DCM + ((centerAtMaxUi - CENTER_DCM) * calPeriod / (hsUi * 1.0e9)) +0.5; // Adding 0.5 for rounding to int
	  centerByUi=(int)((512 + (int)center) % 256);
	return centerByUi;
}

void HSIO_LVDSBUSTest::calcLvdsPhase(LapisLvdsData dataTbl[], int offset, int phases[] ){
    int temp, temp2;
	//	 temp2 =  (_num_x_steps / 2) + offset;

	for (int i = 0; i < NUM_LAPIS; i++){
		if (_isVrfMode)
			temp2 =  dataTbl[i].eyeCenter + offset; //  we start with a calibrated setting
		else
			temp2 =  (LvdsCenterByUi(dataTbl[i].eyeCenter) + offset); //  we start with a default setting

		//phase can not <0
		temp2 = (temp2<0) ? 0:temp2;
		temp = (512 + temp2) % 256;
		phases[i] = temp;
	}
}

boolean HSIO_LVDSBUSTest::setLVDSPhase(HsioSDFpga sd, int phases[], int slot, evPinIterator pinInfoBySD){

	boolean error = false, isFailed =false;
	EV_Pgid currPin;
	char  rStr[256];

	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  //Loop on SD for current slot.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		if (EVt_CONNECTED_TO_TESTER != FALSE){
			if (_isDrive)
				error = sd.lvds90PhaseSetByRsrc_i(currPin, phases[int (getPinNumberOnCard( hsioChan)/16)]);
			else
				error = sd.lvds90PhaseSetByRsrc_o(currPin, phases[int (getPinNumberOnCard( hsioChan)/16)]);
		}
		if ((EVt_CONNECTED_TO_TESTER != FALSE) && error){

			sprintf(rStr, "**Error adjusting LVDS phase=%d; for channel:%d, Slot:%d\n", phases[int (getPinNumberOnCard( hsioChan)/16)], getPinNumberOnCard( hsioChan), slot);
			tester->DLogTestMessage(1, rStr);
		    isFailed = true; //failed
		}
	}
	return isFailed;
}
void LocalStopDfLvdsBist_i( evPinIterator pinInfo){

	int DF_BIST_STRT_WE= 0x4000;


	EV_Pgid currPin;
	int firstHsioRes = UTL_GetFirstHsioResource();
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsBist_i HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int (STXBSTCTL, currPin, DF_BIST_STRT_WE, 0);//fmt4
	}
}


// arm the moon ant
void LocalStartAndArmMoonBist_o( evPinIterator pinInfo){

	int 	lap_phase = 0;
	int SD_LAPIS_RSRC_BYPASS = 0x3;
	int SD_LAPIS_RSRC_BYPASS_OFF = 0x2;
	int RX_LANE_SELECT= 0xF0;
	int SD_LAPIS_MOON_AWARE_EN=0x30;
	int SD_LAPIS_MOON_AWARE_EN_OFF=0x20;
	int RXMOON0_VALID = 0x3;
	EV_Pgid currPin;
	int firstHsioRes = UTL_GetFirstHsioResource();
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		int slot= getDigitalSlotNum( hsioChan);
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsBist_i HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int (SLAPPHASE, currPin, lap_phase, 0); // HSIO_SD_LAP_PHASE

		waitForBpestBusy(currPin, BPEST_ANY_BUSY); // polling

		tr_write_int (SCPUCSR, currPin,  SD_LAPIS_RSRC_BYPASS, 0); // HSIO_SD_CPU_CSR
		// set LAPIS to write to RX channels 4-7
		tr_write_int (LNSEL, currPin, RX_LANE_SELECT, 0);
		 // Put SD in moon aware write mode
		tr_write_int (SCPUCSR, currPin, SD_LAPIS_MOON_AWARE_EN, 0);
		// sets up receive direction fifos
		//sending write for ARM RX in train_fifos
		tr_write_int (LNCTRL1, currPin, RXMOON0_VALID, 0);
		waitForBpestBusy(currPin, BPEST_ANY_BUSY); // polling
		// back to  auto-unrolling in train_fifos
		tr_write_int (SCPUCSR, currPin,SD_LAPIS_RSRC_BYPASS_OFF , 0);
		// take away moon aware writes to Lapis
		tr_write_int (SCPUCSR, currPin, SD_LAPIS_MOON_AWARE_EN_OFF, 0);

		waitForBpestBusy(currPin, BPEST_ANY_BUSY); // polling
	}
}



// Take away the bist check enable in SD
void LocalTurnOffBistChk_o( evPinIterator pinInfo){

	int  SD_RX_BIST_CHK_WE = 0x1000;

	EV_Pgid currPin;
	int firstHsioRes = UTL_GetFirstHsioResource();
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		int slot= getDigitalSlotNum( hsioChan);
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsBist_i HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int ( SRXBSTCTL, currPin,SD_RX_BIST_CHK_WE, 0); // FMT4 Take away bist check in SD

		waitForBpestBusy(currPin, BPEST_ANY_BUSY); // polling
	}
}

boolean HSIO_LVDSBUSTest::postPatternCompletionDrv(LapisLvdsData dataTbl[], int yStep, int slot, EV_Pgid currSlotPgId,
												   evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane, boolean isRulerPrinted){
	boolean testStatus = true;
	int xStep, chan, lapisNum;
	int pogo = 0;
	int linkStat=0;
	int bistError = 0;
	int errorData[NUM_CHAN];
	int phases[NUM_LAPIS];
	signed int aggEyeAll[_num_x_steps];
	HsioLapisFpga lapis(currSlotPgId);
	HsioSDFpga sd(currSlotPgId);
	int CDM_BIST_ERROR=0x8000; //bit 15
	unsigned const buflen=1040;
	char  rStr[buflen];
	boolean diagFail = false;
	//evPinIterator pinInfo(currSlotPgId);
	EV_Pgid currPin;
	int failCount=0;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		defaultdataTblSim( dataTbl, yStep, slot );

	sprintf (rStr,"S %3d; UI: %s  ",slot, uiStepStrs[yStep]);

	for (xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){

	   // Clear the aggregate eye for this step
	   aggEyeAll[xStep] = 0;

	   // Calculate the next phases with given offset
	   calcLvdsPhase(dataTbl, -(_num_x_steps / 2) + xStep, phases );

   // wait until the system is ready.
	   pinInfoByLapis.Start();
	   for ( currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) {
		   int32 hsioChan = currPin.GetTCResource(1);
		   slot= getDigitalSlotNum( hsioChan);
		   waitForBpestBusy(currPin, BPEST_ANY_BUSY);


	   }

	   // Turn off Bist Start and enable
		   sd.clearBist_i();

	   // Turn off Valid In DF
		if (EVt_CONNECTED_TO_TESTER != FALSE)// if not in simulation
			 sd.softReset_i();

		// Write new phase values to SD
		diagFail = setLVDSPhase(sd, phases, slot, pinInfoByLapis);

		if (diagFail){
			failCount++;
			if (failCount>10){
				testStatus=false; //Fail the diag
				break;
			}
		}

	   pinInfoByLapis.Start();
	   for ( currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) {
		   int32 hsioChan = currPin.GetTCResource(1);
		   slot= getDigitalSlotNum( hsioChan);
		   waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	   }

	   // Setup Lapis LVDS Bist
	   lapis.lvdsBist_i();


	   // Setup DF LVDS Bist
	   sd.dfLvdsBist_i();

	   lapis.stopLvdsBist_i();
	   LocalStopDfLvdsBist_i( currSlotPgId);

	   if (EVt_CONNECTED_TO_TESTER != FALSE)
		   lapis.lvdsBistChk_i(errorData);

	   pinInfoByLane.Start();
	   for (currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()) {
		   int32 hsioChan = currPin.GetTCResource(1);
		   chan = getPinNumberOnCard( hsioChan)/4; //There are 8 lanes
		   slot= getDigitalSlotNum( hsioChan);
		   waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		   bistError = ((errorData[chan] & CDM_BIST_ERROR) == 0) ? 0:1;
		   if (EVt_CONNECTED_TO_TESTER != FALSE){// if not in simulation
			   dataTbl[chan / NUM_LAPIS_CHAN].lvdsArray[uiStep][xStep][chan % NUM_LAPIS_CHAN] = bistError;
			   aggEyeAll[xStep] |= (bistError << chan);
		   }
		   else  //it is in sim
			   aggEyeAll[xStep] |= ((dataTbl[chan / NUM_LAPIS_CHAN].lvdsArray[uiStep][xStep][chan % NUM_LAPIS_CHAN])<< chan);
	   }


	   {
			char rStr2[buflen];
			//if (dataTbl[chan / NUM_LAPIS_CHAN].eyeCenter == xStep)
			if ((_num_x_steps / 2) == xStep)
				snprintf(rStr2, buflen, "%s|", rStr);
			else{
				if (aggEyeAll[xStep] == 0)
					snprintf(rStr2, buflen, "%s_", rStr);
				else
					snprintf(rStr2, buflen, "%sX", rStr);
			}
			strncpy(rStr, rStr2, buflen);
	   }

   }

   // Print out UI setting and aggregate eye display if rawFlag set
   if(!isRulerPrinted){
	   printRuler(24);
   }
   tester->DLogTestMessage(0,rStr);


   return testStatus;
}


boolean HSIO_LVDSBUSTest::postPatternCompletion(LapisLvdsData dataTbl[], int yStep, int slot, EV_Pgid currSlotPgId,
												evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane, boolean isRulerPrinted){
	boolean testStatus = true;
	int xStep, chan, lapisNum;
	int pogo = 0;
	int linkStat=0;
	int bistError = 0;
	int errorData[NUM_CHAN];
	int phases[NUM_LAPIS];
	signed int aggEyeAll[_num_x_steps];
	HsioLapisFpga lapis(currSlotPgId);
	HsioSDFpga sd(currSlotPgId);
	int SD_RX_BIST_ERROR=0x2000;
	unsigned const buflen=1040;
	char  rStr[buflen], FailMsg[buflen];
	boolean diagFail = false;
	//evPinIterator pinInfo(currSlotPgId);
	EV_Pgid currPin;
	int failCount=0;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
		defaultdataTblSim( dataTbl, yStep, slot );

	sprintf (rStr,"S %3d; UI: %s  ",slot, uiStepStrs[yStep]);

	for (xStep = 0; xStep < _num_x_steps; xStep+=_num_x_Inc){

	   // Clear the aggregate eye for this step
	   aggEyeAll[xStep] = 0;

	   // Calculate the next phases with given offset
	    calcLvdsPhase(dataTbl, -( _num_x_steps/ 2) + xStep, phases );

			LocalTurnOffBistChk_o(pinInfoByLane);

	   // Turn off Bist Start and enable
	   	   lapis.softReset_o();

	   // Clear old bist errors in BF
	       sd.lvdsBistClr_o();

	// wait For the clear to happen.
			pinInfoByLapis.Start();
			for (EV_Pgid  currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) {
				int32 hsioChan = currPin.GetTCResource(1);
				slot= getDigitalSlotNum( hsioChan);
				int32 dPin=getPinNumberOnCard( hsioChan);
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			}


	   // Check that we don't start with an error
	   sd.lvdsBistCheck_o( errorData);


	   int errorDatalen= sizeof(errorData)/sizeof(errorData[0]);

	   pinInfoByLane.Start();
	   for (EV_Pgid  currPin = pinInfoByLane.Next(); !pinInfoByLane.Done();currPin = pinInfoByLane.Next()) {
		   int32 hsioChan = currPin.GetTCResource(1);
		   chan = getPinNumberOnCard( hsioChan);

		   slot= getDigitalSlotNum( hsioChan);
		    waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		   if ((errorData[chan/4] & SD_RX_BIST_ERROR) != 0){
			   linkStat = sd.linkStatus_o(currPin);
			   snprintf(FailMsg, buflen, "Bist check error after clear:Slot=%d, Lane=%d, Link Status = 0x%x, xStep=%d\n", slot, chan, linkStat, xStep);
			   tester->DLogTestMessage(1, FailMsg);

			   diagFail = true;
			   /// break;
		   }
	   }

		if (diagFail){
			failCount++;
			if (failCount>10){
				testStatus=false;
				break;
			}
		}


	// Write new phase values to SD
		diagFail = setLVDSPhase(sd, phases, slot, pinInfoByLapis);

		if (diagFail){
			failCount++;
			if (failCount>10){
				testStatus=false;
				break;
			}
		}


	   // Setup BF LVDS Bist
	  	   sd.lvdsBist_o();

	   // Setup Lapis LVDS Bist
	   lapis.lvdsRXBist_o();
	   LocalStartAndArmMoonBist_o(pinInfoByLapis); // start the Bist (from Lapis to SD/

	   WaitWithSlotWrite(3000, slot); //wait 3ms after starting the bist (for discharge)	

	   sd.lvdsBistCheck_o(errorData);

	   pinInfoByLane.Start();
	   for (EV_Pgid  currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()) {
		   int32 hsioChan = currPin.GetTCResource(1);
		   chan = getPinNumberOnCard( hsioChan)/4; //There are total of 8 lanes, 4 for Drive and 4 for receive
		   int Lane=(chan % NUM_LAPIS_CHAN), Lap=(chan / NUM_LAPIS_CHAN); // 4 lanes and

		   bistError = ((errorData[chan] & SD_RX_BIST_ERROR) == 0) ? 0:1;
		   if (EVt_CONNECTED_TO_TESTER != FALSE){ // if not in simulation
			   dataTbl[Lap].lvdsArray[uiStep][xStep][Lane] = bistError;
			   aggEyeAll[xStep] |= (bistError << chan);
		   }
		   else  //it is in sim
			   aggEyeAll[xStep] |= ((dataTbl[Lap].lvdsArray[uiStep][xStep][Lane])<< chan);
	   }


	   // if (dataTbl[chan / NUM_LAPIS_CHAN].eyeCenter==  xStep)
	   {
			char rStr2[buflen];
			if ((_num_x_steps / 2) == xStep)
				snprintf(rStr2, buflen, "%s|", rStr);
			else{
				if (aggEyeAll[xStep] == 0)
					snprintf(rStr2, buflen, "%s_", rStr);
				else
					snprintf(rStr2, buflen, "%sX", rStr);
			}
			strncpy(rStr, rStr2, buflen);
	   }
   }

   // Print out UI setting and aggregate eye display if rawFlag set
   if(!isRulerPrinted){
	   isRulerPrinted= true;
	   printRuler(24);
   }
   tester->DLogTestMessage(0,rStr);

   //if ((_getCenters)&&(_isCalMode))
   //   adjustCalCenters(dataTbl, slot, pinInfoByLapis);

   // Stops RX FIFO over/underflow errors!
   lapis.softReset_o();

   return testStatus;
}
boolean HSIO_LVDSBUSTest::getEyeCenters(LapisLvdsData dataTbl[], evPinIterator pinInfoByLapis){

	//it is implemented in the verify
	return true;
}

boolean setupSDAndMeasureFreq_( int slot, int32 dPin, double freq, EV_Pgid currPin){

	boolean testStatus = true;
	int32 errval, *errptr = &errval;
	char dlogStr[128];
	//double expectCount=freq;
	double deltaFreq=100e6;

	int32 SD_SYSCLK_WINDOW_WE=0x4000; //SysClck window write enable (bit 14)
	int32 SD_SYSCLK_WINDOW_CNT1000=0xFA0;  //count =4000
	int32 SD_SYSCLK_CNT_EN = 0x1;

	//---------------------------------------------
	// Count the number of sysclks with CPU cntr
	//---------------------------------------------

	// Open the cpu (33MHz) counter for 100 cycles to count the
	//number of sysclks from Lapis
	int32	WrMask= SD_SYSCLK_WINDOW_WE | (SD_SYSCLK_WINDOW_CNT1000<<1);
	tr_write_int(SSCCNTCSR, currPin, WrMask, 0);
	// Start the cpu cntr to count sysclks from Lapis
	tr_write_int(SSCCNTCSR, currPin, SD_SYSCLK_CNT_EN, 0);

	waitForBpestBusy(currPin, BPEST_ANY_BUSY);
	WaitWithSlotWrite(10000, slot);// some delay to allow counter to finish

	int32 rdData = tr_read_int(TPA_0,SSCCNTCSR, currPin, errptr); // read the instruction
	int32 sysClckCount = (rdData & 0x3FFF8000)>>15;//SCRB SD_SYSCLK_CNT_RB

	double window_duration =  SD_SYSCLK_WINDOW_CNT1000 *  (1.0/(33.0e6));
	double sysclk = sysClckCount / window_duration ;
	double dut_freq = 40 * sysclk ;

	if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			dut_freq = freq;
	int32 rdSynthFreq = tr_read_int(TPA_0,SYNTHFREQ, currPin, errptr); // read the instruction
	int32 rdSdVCal = tr_read_int(TPA_0,SDVCAL, currPin, errptr); // read the instruction

	sprintf(dlogStr, "dut_freq; SYNTHFREQ=0x%4x, SDVCAL=0x%4x, ClkCount =%d, sysclk=%2.2fMhz", rdSynthFreq, rdSdVCal, sysClckCount, sysclk/1.0e6);
	testStatus &= tester->DLog(-10 , NULL, dut_freq ,
							   freq - deltaFreq, freq+deltaFreq, U_GHz, dlogStr, slot, dPin);

	return testStatus;
}













DcvStatus HSIO_LVDSBUSTest::testLVDSBUS( EV_Pgid inPins, int testID, int slot, EV_Pgid currSlotPgId, evPinIterator pinInfoByLapis, evPinIterator pinInfoByLane ){
	boolean testStatus = true;
	char dlogStr[128];
	// This will cover all six octaves
	//	double uiFactor[] = {1.0, 1.25, 1.5, 1.75, 2.0, 2.5, 3.0, 3.5,
	//			 4.0, 5.0, 6.0, 7.5, 8.0, 10.5, 12.5, 15.5,
	//			 16.0, 21.0, 26.0, 31.5, 32.0, 42.5, 53.0, 63.5};
		//double uiFactor[] = { }; // Freq supported from the HSIO spec
	//double freqSettings[] =   {6.4e9, 4.0e9,    3.4e9,                2.912e9,     1.65e9,       1.456e9,   1.0e9, 0.1e9}; // Freq supported from the HSIO spec
  double uiSettingsArr_64Ghz[] = {156.25e-12, 250.0e-12, 294.117e-12, 312.5e-12, 343.406e-12, 606.060e-12, 686.813e-12, 1.0e-9, 10e-9}; // Freq supported from the HSIO spec
  double uiSettingsArr_4Ghz[] = {250.0e-12, 294.117e-12, 312.5e-12, 343.406e-12, 606.060e-12, 686.813e-12, 1.0e-9, 10e-9}; // Freq supported from the HSIO spec

	int lap,chan,yStep,xStep,yRpts;
    LapisLvdsData dataTbl[NUM_LAPIS];
	boolean isRulerPr=false;
	HsioLapisFreq Freq;
	char msgTmp[128];
	double freqSelected=0.0;

  if (_is4Ghz)
    _num_y_steps= sizeof (uiSettingsArr_4Ghz) / sizeof (uiSettingsArr_4Ghz[0]);
  else
    _num_y_steps= sizeof (uiSettingsArr_64Ghz) / sizeof (uiSettingsArr_64Ghz[0]);

  double uiSettingsArr[_num_y_steps];
  if (_is4Ghz){
    for (int i=0; i<_num_y_steps; i++)
      uiSettingsArr[i]=  uiSettingsArr_4Ghz[i];
  }
  else{
    for (int i=0; i<_num_y_steps; i++)
      uiSettingsArr[i]=  uiSettingsArr_64Ghz[i];
  }

	if (_debug){
		_num_y_steps	=	(int)((_stopFreq-_startFreq)/_stepFreq) ;
		if (_num_y_steps > NUM_Y_STEPS_MAX)
			_num_y_steps=NUM_Y_STEPS_MAX;
	}

	//initialize dataTbl
	for (lap = 0; lap < NUM_LAPIS; lap++){
		for ( chan = 0; chan < NUM_LAPIS_CHAN; chan++){
			for( yStep = 0; yStep < ( _num_y_steps * NUM_Y_REPEATS); yStep++){
				for( xStep = 0; xStep < _num_x_steps; xStep++)
					dataTbl[lap].lvdsArray[yStep][xStep][chan]=0;
			}
		}
    if (_isDrive){
      if (_is4Ghz)
        dataTbl[lap].eyeCenter = CENTER_TX_EYE_4Ghz ;
      else
        dataTbl[lap].eyeCenter = CENTER_TX_EYE;
    }
    else{
      if (_is4Ghz)
        dataTbl[lap].eyeCenter = CENTER_RX_EYE_4Ghz ; // RX default for 4.0GHz
      else
       dataTbl[lap].eyeCenter =  CENTER_RX_EYE; // RX default for  6.4GHz

    }

		dataTbl[lap].good = false;
	}

	for ( yRpts = 0; yRpts < NUM_Y_REPEATS; yRpts++){
		for ( yStep = 0; yStep < _num_y_steps; yStep++){
			if (testStatus){ // if passed
				if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
					printf(".");
				}
			}
			if (tr_sp->reset_flag != EVs_RUN_MODE)
				return( DcvHalted );
			//	ui = TimingGCD * uiFactor[yStep];

		   	if (_debug){ // user defined frequency

				freqSelected = _startFreq +(yStep*_stepFreq) ;
				ui =1/freqSelected;
			}
			else {
				ui =  uiSettingsArr[yStep];
				freqSelected=1/ui;
			}

			//ui = 1/freqSelected;

			uiStep = yStep + (yRpts * _num_y_steps);

			uiStepTbl[uiStep] = ui;

			if (ui<1.0e-09)
				sprintf (uiStepStrs[uiStep],"%1.3fE-12", ui*1.0e12);
			else if (ui<10.0e-09)
				sprintf (uiStepStrs[uiStep],"%1.2fE-09   ", ui*1.0e9);
			else
				sprintf (uiStepStrs[uiStep],"%1.2fE-09  ", ui*1.0e9);

			//	double freqSelected=(1/ui);
			//	double freqSelected=6.0e9;

			sprintf (msgTmp,"%fGHz ", freqSelected*1.0e-9);
			tester->DLogTestMessage(0,msgTmp);

			//let setFreq handle the pins
			bool isPass = Freq.setFreq(slot, inPins, freqSelected, true /*Bist Mode*/ ); //set frequency of all lapii/lanes to 4.3GHz

			// wait until the system is ready.
			boolean checkFreq=false;
			pinInfoByLapis.Start();
			for (EV_Pgid  currPin = pinInfoByLapis.Next(); !pinInfoByLapis.Done(); currPin = pinInfoByLapis.Next()) {
				int32 hsioChan = currPin.GetTCResource(1);
				slot= getDigitalSlotNum( hsioChan);
				int32 dPin=getPinNumberOnCard( hsioChan);
				waitForBpestBusy(currPin, BPEST_ANY_BUSY);

				// ^^^^^^^^^^^^^^^^^^^the following is temporary and should be removed before releasing
				/*		int LvdsInvArr[]={0x0,0x1,0x0,0x0,0x0,0x0,0x1,0x0,0x0,0x1, //TX Ln0
								  0x1,0x1,0x0,0x1,0x0,0x0,0x0,0x0,0x1,0x0, //TX Ln1
								  0x1,0x0,0x0,0x0,0x1,0x0,0x0,0x0,0x1,0x0, //TX Ln2
								  0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0, //TX Ln3
								  0x1,0x1,0x0,0x0,0x1,0x1,0x1,0x0,0x0,0x0, //RX Ln0
								  0x1,0x1,0x0,0x0,0x1,0x1,0x1,0x0,0x1,0x0, //RX Ln1
								  0x1,0x0,0x0,0x0,0x0,0x0,0x1,0x0,0x0,0x0, //RX Ln2
								  0x1,0x0,0x1,0x1,0x0,0x1,0x0,0x1,0x0,0x0};//RX Ln3
				int LvdsInvArrLen= sizeof(LvdsInvArr)/sizeof(LvdsInvArr[0]);

				tr_write_int(SLVDSIAD, currPin, 0x0, 0); // set the index
				for (int phIdx=0; phIdx< LvdsInvArrLen; phIdx++)
					tr_write_int(SLVDSIDA, currPin, LvdsInvArr[phIdx] , 0); // set the data_Inv
				*/
				// ^^^^^^^^^^^^^^^^end of temporary codes.


				tr_write_int(SLNCHCTL,currPin, 0x7fff8, 0);// enable All channels to launch
				if (checkFreq)
					setupSDAndMeasureFreq_(  slot,  dPin,  freqSelected,  currPin);

				waitForBpestBusy(currPin, BPEST_ANY_BUSY); // polling


			}

			if ( !isPass ) {
				testStatus &=tester->DLog(-10 , NULL, 0.0 ,freqSelected , freqSelected, U_GHz, "Error: set frequency failed", slot, 0); // force a fail
				continue;
			}

			// Retrieve calibration values from HW
			if (_isVrfMode)
				getEyeCenters(dataTbl, pinInfoByLapis);


			if (_isDrive){
				if (!postPatternCompletionDrv(dataTbl, yStep, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane, isRulerPr))
					testStatus = false;
			}
			else{
				if (!postPatternCompletion(dataTbl, yStep, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane, isRulerPr ))
					testStatus = false;
			}
			if (!checkPerLapisEye_perFreq (dataTbl, pinInfoByLapis, slot, testID, yStep ))
				testStatus = false;

			isRulerPr=true;
		}
	}

	if (!_isVrfMode){
		if (!checkPerLapisEye (dataTbl, pinInfoByLapis, slot, testID  ))
			testStatus = false;
	}

	if (_isChkMode){
		if (!checkPerLapisEdges(dataTbl, testID, slot, pinInfoByLapis))
			testStatus = false;
	}

	//	if (DCV::DcvDlogControl::GetDlogLevel() == DCV::DLOG_ON) { // if datalog "all"
		if ((HSIO_LVDSBUSTest::_dataLogRaw)|| (testStatus==false)){
		//plotPerLapisEye (dataTbl, pinInfoByLapis);
		plotPerChanEye(dataTbl, pinInfoByLane);
	}



		if (_isCalMode){
			if (!processData(dataTbl, testID, slot, pinInfoByLapis))
				testStatus = false;
			updateCalData(dataTbl, slot, pinInfoByLapis);
	}

	printf("\n");
	if ( testStatus == true )
		return DcvPass ;
	else
		return DcvFail ;
}

// return one of these: DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone
DcvStatus HSIO_LVDSBUSTest::Test()
{
	DcvStatus statusCmp = DcvPass ;  //pass
	DcvStatus statusDrv = DcvPass ;  //pass
	DcvStatus statusCmp4Ghz = DcvPass ;  //pass
	DcvStatus statusDrv4Ghz = DcvPass ;  //pass
	int totalTests = 0;
	int totalFails = 0;
	int slot =0;
	EV_Pgid currPin, currPinPair;
	int testID;
	HsioPinGroupFilter filtBySlot(_pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());
	HsioPinGroupFilter filtByPair(_pinId, 1);
	evPinIterator pinInfoByPair(filtByPair.DlogGroup());

	tr_write_int(EXECMODE,~0, 0x30000, 0);// enable a delay of 2us in HSIO for every tr_write

	_num_y_steps=NUM_Y_STEPS;

	if (_runReceiveSide){
	tester->DLogTestSubtitle("LVDS Bus Compare");

	_isDrive=false;
	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
		EV_Pgid currSlotPgId = ev_PG_Allocate(BASE_SHMINFO);
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		int prevSlot = slot;
		slot= getDigitalSlotNum( hsioChan);
		// Clear any lingering fails against channel 0 for this task. SPR 163206
		// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
		if (prevSlot != slot) {
			DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Initialize Test Status", "");
		}
	
		// Create the current slot resources pgid.
		pinInfoByPair.Start();
		for (currPinPair = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPinPair = pinInfoByPair.Next()) {
			int hsioChan1 = currPinPair.GetTCResource(1);
			int slot1= getDigitalSlotNum( hsioChan1);
			if ((slot1==slot)&&(!isDriverChannel(hsioChan1))) //for compare resources
				currSlotPgId +=currPinPair; // Chn2,6,10,14,18,22,26,30
		}
		evPinIterator pinInfoByLane(currSlotPgId);//0,4,8..28

		HsioPinGroupFilter filtByLapis(currSlotPgId, 4);//0,16
		evPinIterator pinInfoByLapis(filtByLapis.DlogGroup());

		testID=abs(LVDSBUSCK_AUTONUM); // reset the testID
		// Only for calibration, run the test as 4.0Ghz then run it using 6.4Ghz setup.
		if (_isCalMode){
		  _is4Ghz=true;
		  statusCmp4Ghz = testLVDSBUS(_pinId, testID, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane);
		  _is4Ghz=false;
		}
		statusCmp = testLVDSBUS(_pinId, testID, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane);
		ev_PG_Deallocate((int)currSlotPgId);
		//	testID=LVDSBUSCK_AUTONUM; //make the test ID AutoIncrement
	}
	}//	if (_runReceiveSide)

	if (_runDriveSide){
	testID=abs(LVDSBUSCK_AUTONUM)+1; //	reset the testID +1
	if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) { // if datalog is not "all"
		printf("\n");
	}
	tester->DLogTestSubtitle("LVDS Bus Drive");
	_isDrive=true;

	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next()) {  //Check group.
		EV_Pgid currSlotPgId = ev_PG_Allocate(BASE_SHMINFO);
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );
		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);

			// Create the current slot resources pgid.
		pinInfoByPair.Start();
		for (currPinPair = pinInfoByPair.Next(); !pinInfoByPair.Done(); currPinPair = pinInfoByPair.Next()) {
			int hsioChan1 = currPinPair.GetTCResource(1);
			int slot1= getDigitalSlotNum( hsioChan1);
			if ((slot1==slot)&&(isDriverChannel(hsioChan1))) //for drive resources
				currSlotPgId +=currPinPair; // 	Chn0,4,8,12,16,20,24,28
		}

		evPinIterator pinInfoByLane(currSlotPgId);//0,4,8..28

		HsioPinGroupFilter filtByLapis(currSlotPgId, 4);//0,16
		evPinIterator pinInfoByLapis(filtByLapis.DlogGroup());

		// Only for calibration, run the test as 4.0Ghz then run it using 6.4Ghz setup.
		if (_isCalMode){
		  _is4Ghz=true;
		  statusDrv4Ghz = testLVDSBUS(_pinId, testID, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane);
		  _is4Ghz=false;
		}
		statusDrv = testLVDSBUS(_pinId, testID, slot, currSlotPgId, pinInfoByLapis, pinInfoByLane);
		ev_PG_Deallocate((int)currSlotPgId);
	}
	}//if (_runDriveSide){

	tr_write_int(STXBSTCTL,_pinId, 0x5000, 0);// Disable Bist mode. Normal operation
	tr_write_int(CMNCTL0,_pinId, 0x2A, 0);// Holds qclk dividers in reset.and Holds logic running on refclk in reset.

	if (statusCmp!=	DcvPass)
		return (statusCmp);
	if (statusDrv!=	DcvPass)
		return (statusDrv);
	if (statusCmp4Ghz!=	DcvPass)
		return (statusCmp4Ghz);
	if (statusDrv4Ghz!=	DcvPass)
		return (statusDrv4Ghz);

	return (statusCmp);

}
