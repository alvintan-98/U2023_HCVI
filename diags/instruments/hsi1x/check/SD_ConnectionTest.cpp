//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_ConnectionTest.cpp
// Description:
//   Implementation of check that tests instrument Driver/Reciever relay connections.
//
//////////////////////////////////////////////////////////////////////////////////////


#include "SD_ConnectionTest.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "SD1_Check_TestID_Registry.h"
#include "../verify/SD1_Verify_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
///#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"


#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"

#include "dev/DcvApiDiagSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "cosmlib/time/CpuTickTime.h"
#include "../common/SD1_DiagUtil.h"
#include "vi/diag/VIDiag.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;


bool SD_ConnectionTest::testTxDCConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot)
{

	bool status(true);
	int pinIdx(0);
	FloatM voidValue(UTL_VOID);

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::Resource pinRsrc;

	//1.	Some initial settings before moving to the main test.
	SD1DcvUtil::safeDisconnect(iPinsTx);

	//2.	Turn off serdes data and set swing to min (wait ??us before step 3).

	SERDES.SetDriveMode(pinMLTx,SERDES_DRV_MODE_HIGH);//drive p high and n low all the time


	//3.	Setup PMU to measure MI in 4mA range (while disconnected) (wait200us+100us+ADCcycle before step 4).

	VI.Initialize (pinMLTx);//set the deault measure configuration    
	VI.SetMeasureSamples (pinMLTx, 128);
	VI.SetMeasureIRange (pinMLTx, 4.0e-3);

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_SAFE, DISCONNECT);

	//3B.	Do a pseduo cal by forcing serdes module nominal common mode, measuring voltage, and saving the error
	//    This is done while with PMU_Switch is open
	const double SV3D_NOMINAL_CM = .700;
	FloatM1D dcPmuPseuCalFVM1D(pinMLTx.GetNumPins(), SV3D_NOMINAL_CM);

	VI.ForceV (pinMLTx, SV3D_NOMINAL_CM);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D dcPmuPseuCalMeasFVM1D(pinMLTx.GetNumPins(), SV3D_NOMINAL_CM);
	VI.ReadMeasureAverage (pinMLTx, dcPmuPseuCalMeasFVM1D, voidValue);

	dcPmuPseuCalFVM1D = dcPmuPseuCalMeasFVM1D - SV3D_NOMINAL_CM;

	VIDIAG.DisconnectDCV (pinMLTx);

	//4.	Read ADC for MI value Iopen4mA.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txDCIopen4mAM1D( pinMLTx.GetNumPins(), 0.0e-3);
	VI.ReadMeasureAverage (pinMLTx, txDCIopen4mAM1D, voidValue);

	//5.	Repeat steps 3 & 4 for other channels in MTP chip.

	if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txDCIopen4mA(txDCIopen4mAM1D[SITE_1][pinIdx]);  
			if(isSim)
				txDCIopen4mA = txDCIopen4mAExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txDCIopen4mADlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCIopen4mA,
					/* expected */ txDCIopen4mAExpect,
					/* loLim    */ txDCIopen4mALoLimit,
					/* hiLim    */ txDCIopen4mAHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txDCIopen4mADlogMsg.str().c_str());
		}

	}

	//6.	Close PMU and DC-coupled MEM switches (wait 75us before step 3).

	SD1DcvUtil::connectMechaRly(iPinsTx, DC_CTRL | PMU_CTRL, CONNECT);

	//7.	Setup PMU to measure Vopen, unloaded serdes voltage (wait 5us+100us+ADCcycle before step 8).

	//8.	Read ADC for Vopen.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txDCVopenM1D( pinMLTx.GetNumPins(), 0.7);
	VI.ReadMeasureAverage (pinMLTx, txDCVopenM1D, voidValue);

	//9.	Repeat steps 4 & 5 for other channels in the MTP chip. (Use this step to move measured data from Unison Float1D to diag Dlog printable float)

	FloatM1D txDCVopenAdjM1D(txDCVopenM1D);

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txDCVopen(txDCVopenM1D[SITE_1][pinIdx]);
		double dcFVCal(dcPmuPseuCalFVM1D[SITE_1][pinIdx]);
		if(isSim)
			txDCVopen = txDCVopenExpect;


		double txDCVopenAdj(txDCVopen - dcFVCal);

		if(chan < 64)
			txDCVopenAdj += .100; //if Pos pin
		else
			txDCVopenAdj -= .100; //if Neg pin

		if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

			status &= GenericDlog::DLog(
					/* testID   */ txDCVopenDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCVopen,
					/* expected */ txDCVopenExpect,
					/* loLim    */ txDCVopenLoLimit,
					/* hiLim    */ txDCVopenHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ txDCVopenDlogMsg.str().c_str());
		}

		//Do not FV with PMU to the SV3D module outside of this voltage range [0.0V, 1.2V] or the module could be damaged 
		if (txDCVopenAdj > 1.2){
			txDCVopenAdj = 1.2;
		} else if (txDCVopenAdj < 0.0){
			txDCVopenAdj = 0.0;
		}

		txDCVopenAdjM1D[SITE_1][pinIdx] = txDCVopenAdj;
	}


	//10.	Set PMU FV=(Vopen+100mV) on 4mA range, and connect (wait 10us before step 8).  (SV module can tolerate voltage range of 0V to 1.2V.  We should not set FV to a voltage outside of this range.)

	VI.SetMeasureIRange (pinMLTx, 4.0e-3);
	VI.ForceV (pinMLTx, txDCVopenAdjM1D);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	//11.	Setup PMU to measure MI (wait 200us+100us+ADCcycle before step 9)

	//12.	Read ADC for MI value Iload.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txDCIloadM1D( pinMLTx.GetNumPins(), 2.0e-3);
	VI.ReadMeasureAverage (pinMLTx, txDCIloadM1D, voidValue);


	//13.	Repeat steps 11 & 12 for other channels in MTP chip.

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double dirIload = 1.0;
			double txDCIload(txDCIloadM1D[SITE_1][pinIdx]);

			double dcIloadExpect;
			double dcIloadLoLimit;
			double dcIloadHiLimit;
			int dcIloadDlogID;
			std::string dcIloadDlogMsg;

			if(chan < 64) {
				dcIloadExpect = txDCIloadExpect;
				dcIloadLoLimit = txDCIloadLoLimit;
				dcIloadHiLimit = txDCIloadHiLimit;
				dcIloadDlogID = txDCIloadDlogId;
				dcIloadDlogMsg = txDCIloadDlogMsg.str() + " P side";
			} else {
				dirIload = -1.0;
				dcIloadExpect = txDCIloadExpect * dirIload;
				dcIloadLoLimit = txDCIloadHiLimit * dirIload;
				dcIloadHiLimit = txDCIloadLoLimit * dirIload;
				dcIloadDlogID = txDCIloadDlogId + 1000;
				dcIloadDlogMsg = txDCIloadDlogMsg.str() + " N side";
			}

			if(isSim)
				txDCIload = dcIloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ dcIloadDlogID,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCIload,
					/* expected */ dcIloadExpect,
					/* loLim    */ dcIloadLoLimit,
					/* hiLim    */ dcIloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ dcIloadDlogMsg.c_str());

		}
	}


	//14.	Setup PMU for MV measurement (wait 5us+100us+ADCcycle before step 12).

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);


	//15.	Read ADC for MV value Vload and calculate serdes Rout=(Vload-Vopen)/MI.

	FloatM1D txDCVloadM1D( pinMLTx.GetNumPins(), 0.8);
	VI.ReadMeasureAverage (pinMLTx, txDCVloadM1D, voidValue);

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double dirVload = .100;
			double txDCVload(txDCVloadM1D[SITE_1][pinIdx]);


			double dcVloadExpect;
			double dcVloadLoLimit;
			double dcVloadHiLimit;
			int dcVloadDlogID;
			std::string dcVloadDlogMsg;

			if(chan < 64) {
				dcVloadExpect = txDCVloadExpect;
				dcVloadLoLimit = txDCVloadLoLimit;
				dcVloadHiLimit = txDCVloadHiLimit;
				dcVloadDlogID = txDCVloadDlogId;
				dcVloadDlogMsg = txDCVloadDlogMsg.str() + " P side";
			} else {
				dcVloadExpect = txDCVloadExpect - 2*dirVload;
				dcVloadLoLimit = txDCVloadLoLimit - 2*dirVload;
				dcVloadHiLimit = txDCVloadHiLimit - 2*dirVload;
				dcVloadDlogID = txDCVloadDlogId + 1000;
				dcVloadDlogMsg = txDCVloadDlogMsg.str() + " N side";
			}

			if(isSim)
				txDCVload = dcVloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ dcVloadDlogID,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCVload,
					/* expected */ dcVloadExpect,
					/* loLim    */ dcVloadLoLimit,
					/* hiLim    */ dcVloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ dcVloadDlogMsg.c_str());

		}
	}

	//16.	Repeat steps 14 & 15 for other channels in MTP chip.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();

		double txDCRdcpath = (txDCVloadM1D[SITE_1][pinIdx] - txDCVopenM1D[SITE_1][pinIdx])/(txDCIloadM1D[SITE_1][pinIdx] - txDCIopen4mAM1D[SITE_1][pinIdx]);


		int RdcpathDlogId;
		std::string RdcpathDlogMsg;

		if(chan%64 < 32) {
			RdcpathDlogId = txDCRdcpathDlogId;
			RdcpathDlogMsg = txDCRdcpathDlogMsg.str() + " at Tx";
		} else {
			RdcpathDlogId = txDCRdcpathDlogId + 1000;
			RdcpathDlogMsg = txDCRdcpathDlogMsg.str() + " at Rx";
		}

		if(isSim)
			txDCRdcpath = txDCRdcpathExpect;


		status &= GenericDlog::DLog(
				/* testID   */ RdcpathDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txDCRdcpath,
				/* expected */ txDCRdcpathExpect,
				/* loLim    */ txDCRdcpathLoLimit,
				/* hiLim    */ txDCRdcpathHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_OHM,
				/* comment  */ RdcpathDlogMsg.c_str());

	}


	//17.	Disconnect PMU (wait 1us before step 18).

	VIDIAG.DisconnectDCV (pinMLTx);

	//18.	Open PMU and DC-coupled MEM relays (wait 30us before step 19).

	SD1DcvUtil::connectMechaRly(iPinsTx, DC_CTRL | PMU_CTRL, DISCONNECT);


	//19.	Set FV=3.5V in 40uA range and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 20).

	VI.SetMeasureIRange (pinMLTx, 40.0e-6);
	VI.ForceV (pinMLTx, 3.5);


	//20.	Read ADC for MI value Iopen40uA.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txDCIopen40uAM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txDCIopen40uAM1D, voidValue);


	//21.	Repeat steps 19 & 20 for other channels in MTP chip.  Do not need to wait the FV settle time after the 1st time.

	if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();

			double txDCIopen40uA(txDCIopen40uAM1D[SITE_1][pinIdx]);  
			if(isSim)
				txDCIopen40uA = txDCIopen40uAExpect;


			status &= GenericDlog::DLog(
					/* testID   */ txDCIopen40uADlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCIopen40uA,
					/* expected */ txDCIopen40uAExpect,
					/* loLim    */ txDCIopen40uALoLimit,
					/* hiLim    */ txDCIopen40uAHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txDCIopen40uADlogMsg.str().c_str());

		}

	}

	//22.	Close DC-coupled MEM relays (wait 75us before step 23).

	SD1DcvUtil::connectMechaRly(iPinsTx, DC_CTRL, CONNECT);


	//23.	Connect PMU and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 24).

	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);


	//24.	Read ADC for MI value Ipmuopen_raw, and calculate Ipmuopen=Ipmuopen_raw- Iopen40uA.

	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txDCIpmuopenRawM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txDCIpmuopenRawM1D, voidValue);

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();

			double txDCIpmuopenRaw(txDCIpmuopenRawM1D[SITE_1][pinIdx]);
			if(isSim)
				txDCIpmuopenRaw = txDCIpmuopenRawExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txDCIpmuopenRawDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCIpmuopenRaw,
					/* expected */ txDCIpmuopenRawExpect,
					/* loLim    */ txDCIpmuopenRawLoLimit,
					/* hiLim    */ txDCIpmuopenRawHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txDCIpmuopenRawDlogMsg.str().c_str());
		}
	}

	//25.	Repeat steps 23 & 24 for other channels in MTP chip.  Do not need to wait the FV settle time after the 1st time.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txDCIpmuopen = (txDCIpmuopenRawM1D[SITE_1][pinIdx] - txDCIopen40uAM1D[SITE_1][pinIdx]);  
		if(isSim)
			txDCIpmuopen = txDCIpmuopenExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txDCIpmuopenDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txDCIpmuopen,
				/* expected */ txDCIpmuopenExpect,
				/* loLim    */ txDCIpmuopenLoLimit,
				/* hiLim    */ txDCIpmuopenHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_AMP,
				/* comment  */ txDCIpmuopenDlogMsg.str().c_str());
	}


	//26.	Open DC-coupled MEM relays and close PMU MEM relay (wait 75us before step 27).

	SD1DcvUtil::connectMechaRly(iPinsTx, DC_CTRL, DISCONNECT);
	SD1DcvUtil::connectMechaRly(iPinsTx, PMU_CTRL, CONNECT);

	//27.	Setup PMU to measure MI (wait 500us+100us+ADCcycle before step 28).

	hwc.usDelay().wait(reg.getTag(500).get());

	//28.	Read ADC for MI value Idcopen_raw, and calculate Idcopen=Idcopen_raw- Iopen40uA.

	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txDCIdcopenRawM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txDCIdcopenRawM1D, voidValue);


	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();

			double txDCIdcopenRaw(txDCIdcopenRawM1D[SITE_1][pinIdx]);
			if(isSim)
				txDCIdcopenRaw = txDCIdcopenRawExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txDCIdcopenRawDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txDCIdcopenRaw,
					/* expected */ txDCIdcopenRawExpect,
					/* loLim    */ txDCIdcopenRawLoLimit,
					/* hiLim    */ txDCIdcopenRawHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txDCIdcopenRawDlogMsg.str().c_str());
		}
	}


	//29.	Repeat steps 27 & 28 for other channels in MTP chip.  Do not need to wait the FV settle time after the 1st time.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();

		double txDCIdcopen = txDCIdcopenRawM1D[SITE_1][pinIdx] - txDCIopen40uAM1D[SITE_1][pinIdx];  
		if(isSim)
			txDCIdcopen = txDCIdcopenExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txDCIdcopenDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txDCIdcopen,
				/* expected */ txDCIdcopenExpect,
				/* loLim    */ txDCIdcopenLoLimit,
				/* hiLim    */ txDCIdcopenHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_AMP,
				/* comment  */ txDCIdcopenDlogMsg.str().c_str());

	}


	//30.	Disconnect all PMUs (wait 1us before step 31).

	VIDIAG.DisconnectDCV (pinMLTx);

	//31.	Open all MEM relays (wait 30us).

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_ALL, DISCONNECT);


	return status;

}





bool SD_ConnectionTest::testTxACConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot)
{

	bool status(true);
	int pinIdx(0);
	FloatM voidValue(UTL_VOID);

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::Resource pinRsrc;


	//2.  Turn off serdes data and set swing to min (wait ??us before step 3).

	SD1DcvUtil::safeDisconnect(iPinsTx);

	SERDES.SetDriveMode(pinMLTx,SERDES_DRV_MODE_HIGH);//drive p high and n low all the time


	//3.  Close PMU and AC-coupled MEM relays (wait 75us before step 3).

	SD1DcvUtil::connectMechaRly(iPinsTx, AC_CTRL | PMU_CTRL, CONNECT);

	//4.  Set PMU FV=0.0V on 4uA range and connect (wait 1s).

	VI.Initialize (pinMLTx);//set the deault measure configuration 
	VI.SetMeasureIRange (pinMLTx, 4.0e-6);
	VI.SetMeasureSamples (pinMLTx, 1000);
	VI.ForceV(pinMLTx, 0.0);

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_SAFE, DISCONNECT);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	hwc.usDelay().wait(reg.getTag(1000000).get());

	//5.  Read ADC for MV and MI value Vcap.

	// start measure
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txACVcapInitM1D( pinMLTx.GetNumPins(), 0.0);
	VI.ReadMeasureAverage (pinMLTx, txACVcapInitM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 


	// start measure
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txACIcapInitM1D( pinMLTx.GetNumPins(), 0.0);
	VI.ReadMeasureAverage (pinMLTx, txACIcapInitM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo


	//6.  Repeat Step 4 and 5 with PMU FV=2.0V (wait 1s).

	VI.ForceV(pinMLTx, 2.0);

	hwc.usDelay().wait(reg.getTag(1000000).get());

	// start measure
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txACVcapFinalM1D( pinMLTx.GetNumPins(), 2.0);
	VI.ReadMeasureAverage (pinMLTx, txACVcapFinalM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 


	// start measure
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txACIcapFinalM1D( pinMLTx.GetNumPins(), 0.2e-6);
	VI.ReadMeasureAverage (pinMLTx, txACIcapFinalM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo

	//7.  Repeat steps 5 & 6 for other channels in MTP chip.  Do not need to wait the FV settle time after the 1st time.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txACVcap( (txACVcapFinalM1D[SITE_1][pinIdx] - txACVcapInitM1D[SITE_1][pinIdx]) / (txACIcapFinalM1D[SITE_1][pinIdx] - txACIcapInitM1D[SITE_1][pinIdx]));  
		if(isSim)
			txACVcap = txACVcapExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txACVcapDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txACVcap,
				/* expected */ txACVcapExpect,
				/* loLim    */ txACVcapLoLimit,
				/* hiLim    */ txACVcapHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_OHM,
				/* comment  */ txACVcapDlogMsg.str().c_str());

	}

	//8.  Disconnect PMU (wait 1us before step 9).

	VIDIAG.DisconnectDCV (pinMLTx);

	//9.  Open PMU and AC-coupled MEM relays (wait 30us before step 10).

	SD1DcvUtil::connectMechaRly(iPinsTx, AC_CTRL | PMU_CTRL, DISCONNECT);


	//10. Set FV=3.5V in 40uA range and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 11).

	VI.SetMeasureIRange (pinMLTx, 40.0e-6);
	VI.ForceV (pinMLTx, 3.5);
	VI.SetMeasureSamples (pinMLTx, 128);
	//11. Read ADC for MI value Iopen40uA (can skip if use previously measured value).

	// start measure
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txACIopen40uAM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txACIopen40uAM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 

	//12. Repeat steps 10 & 11 for other channels in MTP chip (can skip if use previously measured value).  Do not need to wait the FV settle time after the 1st time.

	if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txACIopen40uA(txACIopen40uAM1D[SITE_1][pinIdx]);  
			if(isSim)
				txACIopen40uA = txACIopen40uAExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txACIopen40uADlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txACIopen40uA,
					/* expected */ txACIopen40uAExpect,
					/* loLim    */ txACIopen40uALoLimit,
					/* hiLim    */ txACIopen40uAHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txACIopen40uADlogMsg.str().c_str());
		}

	}

	//13. Close PMU MEM relay (wait 75us before step 14).

	SD1DcvUtil::connectMechaRly(iPinsTx, PMU_CTRL, CONNECT);

	//14. Connect PMU and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 15).

	hwc.usDelay().wait(reg.getTag(500).get());

	// start measure

	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txACIacopenRawM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txACIacopenRawM1D, voidValue);
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 

	//15. Read ADC for MI value Iacopen_raw, and calculate Iacopen=Iacopen_raw- Iopen40uA.  This only checks that AC-coupled relay can open because the PMU relay was already checked for open in the DC-coupled procedure.

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txACIacopenRaw(txACIacopenRawM1D[SITE_1][pinIdx]);  
			if(isSim)
				txACIacopenRaw = txACIacopenRawExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txACIacopenRawDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txACIacopenRaw,
					/* expected */ txACIacopenRawExpect,
					/* loLim    */ txACIacopenRawLoLimit,
					/* hiLim    */ txACIacopenRawHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txACIacopenRawDlogMsg.str().c_str());
		}
	}

	//16. Repeat steps 14 & 15 for other channels in MTP chip.  Do not need to wait the FV settle time after the 1st time.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txACIacopen = (txACIacopenRawM1D[SITE_1][pinIdx] - txACIopen40uAM1D[SITE_1][pinIdx]);  
		if(isSim)
			txACIacopen = txACIacopenExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txACIacopenDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txACIacopen,
				/* expected */ txACIacopenExpect,
				/* loLim    */ txACIacopenLoLimit,
				/* hiLim    */ txACIacopenHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_AMP,
				/* comment  */ txACIacopenDlogMsg.str().c_str());
	}


	//17. Disconnect all PMUs (wait 1us before step 18).

	VIDIAG.DisconnectDCV (pinMLTx);

	//18. Open all MEM relays (wait 30us).

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_ALL, DISCONNECT);


	return status;

}






bool SD_ConnectionTest::testTxCMConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot)
{

	bool status(true);
	int pinIdx(0);
	FloatM voidValue(UTL_VOID);

	Core::Resource pinRsrc;

	//2.  Turn off serdes data and set swing to min (wait ??us before step 6).

	SD1DcvUtil::safeDisconnect(iPinsTx);

	SERDES.SetDriveMode(pinMLTx,SERDES_DRV_MODE_HIGH);//drive p high and n low all the time


	//3.  Setup PMU to measure MI in 4mA range (while disconnected) (wait200us+100us+ADCcycle before step 4) (can skip if use previously measured value).

	VI.Initialize (pinMLTx);//set the deault measure configuration
	VI.SetMeasureSamples (pinMLTx, 128);
	VI.SetMeasureIRange (pinMLTx, 4.0e-3);

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_SAFE, DISCONNECT);

	VIDIAG.DisconnectDCV (pinMLTx);   


	//3B.	Do a pseduo cal by forcing voltage, measuring it, and saving the error
	//    This is done while with PMU_Switch is open
	const double SV3D_NOMINAL_CM = .700;
	FloatM1D dcPmuPseuCalFVM1D(pinMLTx.GetNumPins(), SV3D_NOMINAL_CM);

	VI.ForceV (pinMLTx, SV3D_NOMINAL_CM);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D dcPmuPseuCalMeasFVM1D(pinMLTx.GetNumPins(), SV3D_NOMINAL_CM);
	VI.ReadMeasureAverage (pinMLTx, dcPmuPseuCalMeasFVM1D, voidValue);

	dcPmuPseuCalFVM1D = dcPmuPseuCalMeasFVM1D - SV3D_NOMINAL_CM;

	VIDIAG.DisconnectDCV (pinMLTx);


	//4.  Read ADC for MI value Iopen (can skip if use previously measured value).

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txCMIopenM1D( pinMLTx.GetNumPins(), 0.0e-3);
	VI.ReadMeasureAverage (pinMLTx, txCMIopenM1D, voidValue);

	//5.  Repeat steps 3 & 4 for other channels in the MTP chip (can skip if use previously measured value).

	if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMIopen(txCMIopenM1D[SITE_1][pinIdx]);  
			if(isSim)
				txCMIopen = txCMIopenExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMIopenDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMIopen,
					/* expected */ txCMIopenExpect,
					/* loLim    */ txCMIopenLoLimit,
					/* hiLim    */ txCMIopenHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txCMIopenDlogMsg.str().c_str());
		}

	}

	//6.  Close PMU and CM-Shift MEM relays (wait 75us before step 8).

	SD1DcvUtil::connectMechaRly(iPinsTx, CM_DUT | PMU_CTRL, CONNECT);


	//7.  Set CM DAC to 0.7V (wait 15us before step 8).

	SERDES.SetVcom(pinMLTx, 0.700);

	//8.  Setup PMU for MV (wait 5us+100us+ADCcycle before step 9).


	//9.  Read ADC for Vcmdac.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txCMVcmdacM1D( pinMLTx.GetNumPins(), 0.7);
	VI.ReadMeasureAverage (pinMLTx, txCMVcmdacM1D, voidValue);

	//10. Repeat steps 8 & 9 for other channels in the MTP chip.

	FloatM1D txCMVcmdacAdjM1D(txCMVcmdacM1D);
	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txCMVcmdac(txCMVcmdacM1D[SITE_1][pinIdx]);
		double dcFVCal(dcPmuPseuCalFVM1D[SITE_1][pinIdx]);
		if(isSim)
			txCMVcmdac = txCMVcmdacExpect;

		if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

			status &= GenericDlog::DLog(
					/* testID   */ txCMVcmdacDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMVcmdac,
					/* expected */ txCMVcmdacExpect,
					/* loLim    */ txCMVcmdacLoLimit,
					/* hiLim    */ txCMVcmdacHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ txCMVcmdacDlogMsg.str().c_str());

		}

		double txCMVcmdacAdj(txCMVcmdac + .100 - dcFVCal);

		//Do not FV out of the PPMU allowed range
		if (txCMVcmdacAdj > 3.5){
			txCMVcmdacAdj = 3.5;
		} else if (txCMVcmdacAdj < -1.0){
			txCMVcmdacAdj = -1.0;
		}

		txCMVcmdacAdjM1D[SITE_1][pinIdx] = txCMVcmdacAdj;
	}

	//11. Set PMU FV=(Vcmdac+100mV) on 4mA range, and connect (wait 10us before step 12).

	VI.SetMeasureIRange (pinMLTx, 4.0e-3);
	VI.ForceV (pinMLTx, txCMVcmdacAdjM1D);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	//12. Setup PMU to measure MI in 4mA range (wait200us+100us+ADCcycle before step 13)


	//13. Read ADC for MI value Idacload.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txCMIdacloadM1D( pinMLTx.GetNumPins(), 2.0e-3);
	VI.ReadMeasureAverage (pinMLTx, txCMIdacloadM1D, voidValue);

	//14. Repeat steps 12 & 13 for other channels in MTP chip.

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMIdacload(txCMIdacloadM1D[SITE_1][pinIdx]);  
			if(isSim)
				txCMIdacload = txCMIdacloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMIdacloadDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMIdacload,
					/* expected */ txCMIdacloadExpect,
					/* loLim    */ txCMIdacloadLoLimit,
					/* hiLim    */ txCMIdacloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txCMIdacloadDlogMsg.str().c_str());
		}
	}   

	//15. Setup PMU for MV measurement (wait 5us+100us+ADCcycle before step 15).


	//16. Read ADC for MV value Vdacload and calculate Rcmdac=(Vdacload-Vcmdac)/(Idacload-Iopen).

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txCMVdacloadM1D( pinMLTx.GetNumPins(), 0.8);
	VI.ReadMeasureAverage (pinMLTx, txCMVdacloadM1D, voidValue);

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMVdacload(txCMVdacloadM1D[SITE_1][pinIdx]);	
			if(isSim)
				txCMVdacload = txCMVdacloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMVdacloadDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMVdacload,
					/* expected */ txCMVdacloadExpect,
					/* loLim    */ txCMVdacloadLoLimit,
					/* hiLim    */ txCMVdacloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ txCMVdacloadDlogMsg.str().c_str());					
		}
	}

	//17. Repeat steps 15 & 16 for other channels in MTP chip.

	FloatM1D txCMRcmdacM1D = (txCMVdacloadM1D - txCMVcmdacM1D)/(txCMIdacloadM1D - txCMIopenM1D);

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();

		double txCMRcmdac = txCMRcmdacM1D[SITE_1][pinIdx];		

		if(isSim)
			txCMRcmdac = txCMRcmdacExpect;


		status &= GenericDlog::DLog(
				/* testID   */ txCMRcmdacDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txCMRcmdac,
				/* expected */ txCMRcmdacExpect,
				/* loLim    */ txCMRcmdacLoLimit,
				/* hiLim    */ txCMRcmdacHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_OHM,
				/* comment  */ txCMRcmdacDlogMsg.str().c_str());				
	}

	//18. Close CM-Shift-DRV MEM relay (wait 75us before step 19).

	SD1DcvUtil::connectMechaRly(iPinsTx, CM_DRV, CONNECT);


	//19. Disconnect PMU and setup PMU to measure Vcm (wait 5us+100us+ADCcycle before step 20).


	VIDIAG.DisconnectDCV (pinMLTx);

	//20. Read ADC for Vcm.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txCMVcmM1D( pinMLTx.GetNumPins(), 0.7);
	VI.ReadMeasureAverage (pinMLTx, txCMVcmM1D, voidValue);

	//21. Repeat steps 19 & 20 for other channels in the MTP chip.

	FloatM1D txCMVcmAdjM1D(txCMVcmM1D);
	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txCMVcm(txCMVcmM1D[SITE_1][pinIdx]);
		double dcFVCal(dcPmuPseuCalFVM1D[SITE_1][pinIdx]);
		if(isSim)
			txCMVcm = txCMVcmExpect;

		if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

			status &= GenericDlog::DLog(
					/* testID   */ txCMVcmDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMVcm,
					/* expected */ txCMVcmExpect,
					/* loLim    */ txCMVcmLoLimit,
					/* hiLim    */ txCMVcmHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ txCMVcmDlogMsg.str().c_str());

		}

		double txCMVcmAdj(txCMVcm + .100 - dcFVCal);

		//Do not FV out of the PPMU allowed range
		if (txCMVcmAdj > 3.5){
			txCMVcmAdj = 3.5;
		} else if (txCMVcmAdj < -1.0){
			txCMVcmAdj = -1.0;
		}

		txCMVcmAdjM1D[SITE_1][pinIdx] = txCMVcmAdj;
	}

	//22. Set PMU FV=(Vcm+100mV) on 4mA range, and connect (wait 10us before step 23).

	VI.SetMeasureIRange (pinMLTx, 4.0e-3);
	VI.ForceV (pinMLTx, txCMVcmAdjM1D);
	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);

	//23. Setup PMU to measure MI in 4mA range (wait200us+100us+ADCcycle before step 24)


	//24. Read ADC for MI value Icmload.

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txCMIcmloadM1D( pinMLTx.GetNumPins(), 2.0e-3);
	VI.ReadMeasureAverage (pinMLTx, txCMIcmloadM1D, voidValue);


	//25. Repeat steps 23 & 24 for other channels in MTP chip.

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMIcmload(txCMIcmloadM1D[SITE_1][pinIdx]);  
			if(isSim)
				txCMIcmload = txCMIcmloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMIcmloadDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMIcmload,
					/* expected */ txCMIcmloadExpect,
					/* loLim    */ txCMIcmloadLoLimit,
					/* hiLim    */ txCMIcmloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txCMIcmloadDlogMsg.str().c_str());
		}
	}
	//26. Setup PMU for MV measurement (wait 5us+100us+ADCcycle before step 27).


	//27. Read ADC for MV value Vcmload and calculate Rcmpath=(Vcmload-Vcm)/(Icmload-Iopen).

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D txCMVcmloadM1D( pinMLTx.GetNumPins(), 0.8);
	VI.ReadMeasureAverage (pinMLTx, txCMVcmloadM1D, voidValue);

	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMVcmload(txCMVcmloadM1D[SITE_1][pinIdx]);
			if(isSim)
				txCMVcmload = txCMVcmloadExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMVcmloadDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMVcmload,
					/* expected */ txCMVcmloadExpect,
					/* loLim    */ txCMVcmloadLoLimit,
					/* hiLim    */ txCMVcmloadHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ txCMVcmloadDlogMsg.str().c_str());					
		}
	}

	//28. Repeat steps 26 & 27 for other channels in MTP chip.

	std::string txCMRcmpathDlogStr = txCMRcmpathDlogMsg.str();
	FloatM1D txCMRcmpathM1D = (txCMVcmloadM1D - txCMVcmM1D)/(txCMIcmloadM1D - txCMIopenM1D);

	FloatM1D txCMRcmpathRatioM1D;
	DCV::DLOG_UNIT_ENUM txCMRcmpath_DLOG_UNIT = DCV::DLOG_UNIT_OHM;

	if (dcvModeInt == CHECKER) {
		txCMRcmpathDlogStr = txCMRcmpathDeltaDlogMsg.str();
		txCMRcmpathRatioM1D = (txCMRcmpathM1D / txCMRcmdacM1D);
		txCMRcmpath_DLOG_UNIT = DCV::DLOG_UNIT_NONE;
	}

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();

		double txCMRcmpath = ((dcvModeInt == CHECKER) ? txCMRcmpathRatioM1D[SITE_1][pinIdx] : txCMRcmpathM1D[SITE_1][pinIdx]);		

		if(isSim)
			txCMRcmpath = txCMRcmpathExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txCMRcmpathDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txCMRcmpath,
				/* expected */ txCMRcmpathExpect,
				/* loLim    */ txCMRcmpathLoLimit,
				/* hiLim    */ txCMRcmpathHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ txCMRcmpath_DLOG_UNIT,
				/* comment  */ txCMRcmpathDlogStr.c_str());				
	}

	//29. Disconnect PMU (wait 1us before step 30).

	VIDIAG.DisconnectDCV (pinMLTx);

	//30. Open PMU, CM-Shift, and CM-Shift-DRV MEM relays (wait 30us before step 31).

	SD1DcvUtil::connectMechaRly(iPinsTx, CM_DUT | CM_DRV | PMU_CTRL, DISCONNECT);

	//31. Set FV=3.5V in 40uA range and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 32).

	VI.SetMeasureIRange (pinMLTx, 40.0e-6);
	VI.ForceV (pinMLTx, 3.5);


	//32. Read ADC for MI value Iopen40uA (can skip if use previously measured value).

	// start measure
	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txCMIopen40uAM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txCMIopen40uAM1D, voidValue);

	//33. Repeat steps 31 & 32 for other channels in MTP chip (can skip if use previously measured value).  Do not need to wait the FV settle time after the 1st time.

	if ((dcvModeInt == CHECKER) || (verbose & SUPPORT_INFO)) {

		///Display individual current measurements
		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();
			double txCMIopen40uA(txCMIopen40uAM1D[SITE_1][pinIdx]);  
			if(isSim)
				txCMIopen40uA = txCMIopen40uAExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMIopen40uADlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMIopen40uA,
					/* expected */ txCMIopen40uAExpect,
					/* loLim    */ txCMIopen40uALoLimit,
					/* hiLim    */ txCMIopen40uAHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txCMIopen40uADlogMsg.str().c_str());
		}

	}

	//34. Close PMU and CM-Shift-DRV MEM relays (wait 75us before step 35).

	SD1DcvUtil::connectMechaRly(iPinsTx, CM_DRV | PMU_CTRL, CONNECT);

	//35. Connect PMU and setup PMU to measure MI (wait 500us+100us+ADCcycle before step 36).


	VIDIAG.ConnectDCV (pinMLTx, VI_TO_DUT, VI_MODE_LOCAL);


	//36. Read ADC for MI value Icmopen_raw, and calculate Icmopen=Iacopen_raw- Iopen40uA.  This only checks that the CM-Shift MEM relay can open because CM-Shift relay was checked for closing independent of CM-Shift-DRV relay, which checked that CM-Shift-DRV can open while CM-Shift is closed.


	VI.ClearMeasurements(pinMLTx);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinMLTx, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D txCMIcmopenRawM1D( pinMLTx.GetNumPins(), 0.0e-6);
	VI.ReadMeasureAverage (pinMLTx, txCMIcmopenRawM1D, voidValue);


	if (verbose & SUPPORT_INFO) {

		pinIdx=0;
		for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			pinRsrc = pinIter->GetTesterBusResourceItem();
			int chan = pinRsrc.getInstrRelativeId();

			double txCMIcmopenRaw(txCMIcmopenRawM1D[SITE_1][pinIdx]);	
			if(isSim)
				txCMIcmopenRaw = txCMIcmopenRawExpect;

			status &= GenericDlog::DLog(
					/* testID   */ txCMIcmopenRawDlogId,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ txCMIcmopenRaw,
					/* expected */ txCMIcmopenRawExpect,
					/* loLim    */ txCMIcmopenRawLoLimit,
					/* hiLim    */ txCMIcmopenRawHiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_AMP,
					/* comment  */ txCMIcmopenRawDlogMsg.str().c_str());					
		}
	}


	//37. Repeat steps 35 & 36 for other channels in MTP chip.

	pinIdx=0;
	for (utl_IPinMLIter pinIter(iPinsTx.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

		pinRsrc = pinIter->GetTesterBusResourceItem();
		int chan = pinRsrc.getInstrRelativeId();
		double txCMIcmopen = (txCMIcmopenRawM1D[SITE_1][pinIdx] - txCMIopen40uAM1D[SITE_1][pinIdx]);		
		if(isSim)
			txCMIcmopen = txCMIcmopenExpect;

		status &= GenericDlog::DLog(
				/* testID   */ txCMIcmopenDlogId,
				/* slot     */ slot,
				/* chan     */ chan+1,
				/* value    */ txCMIcmopen,
				/* expected */ txCMIcmopenExpect,
				/* loLim    */ txCMIcmopenLoLimit,
				/* hiLim    */ txCMIcmopenHiLimit,
				/* scaling  */ DCV::DLOG_SCALE_AUTO,
				/* units    */ DCV::DLOG_UNIT_AMP,
				/* comment  */ txCMIcmopenDlogMsg.str().c_str());
	}


	//38. Disconnect all PMUs (wait 1us before step 39).

	VIDIAG.DisconnectDCV (pinMLTx);

	//39. Open all MEM relays (wait 30us).

	SD1DcvUtil::connectMechaRly(iPinsTx, DUT_ALL , DISCONNECT);


	return status;
}


bool SD_ConnectionTest::testDutSafeConnectionPath(const utl_IPinML& iPins, PinML& pinML, int slot)
{

	bool status(true);
	int pinIdx(0);
	FloatM voidValue(UTL_VOID);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());
	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	//0.    Some initial settings before moving to the main test.

	SD1DcvUtil::safeDisconnect(iPins);

	//1.    Set all PMUs (both TX and RX) to FV=1V on 40uA range.  (wait 500us before step 3)

	VI.Initialize (pinML);//set the deault measure configuration 
	VI.SetMeasureSamples (pinML, 128);
	VI.SetMeasureIRange (pinML, 40.0e-6);
	VI.ForceV (pinML, 0.8); //this will result in ~1.0V considering the uncall FV offset of 0.2V (1.0 - 0.2)

	SD1DcvUtil::connectMechaRly(iPins, DUT_SAFE, DISCONNECT);

	//2.    MI on all PMU channels (while disconnected) and save as Idiscon.  (wait 200us+100us for each channel)

	// start measure
	VI.ClearMeasurements(pinML);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinML, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D dutIdisconM1D( pinML.GetNumPins(), dutIdisconExpect);
	VI.ReadMeasureAverage (pinML, dutIdisconM1D, voidValue);

	//5.    Repeat steps 3 & 4 for other channels in MTP chip.


	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutIdisconDlogId, dutIdisconM1D, dutIdisconExpect, dutIdisconLoLimit, dutIdisconHiLimit, DCV::DLOG_UNIT_AMP, dutIdisconDlogMsg, isSim);
	}


	//3.    Connect all PMUs.  (wait 500us before step 4)

	VIDIAG.ConnectDCV (pinML, VI_TO_DUT, VI_MODE_LOCAL);


	//4.    MI on all PMU channels and save as Iopenraw and calculate Iopen=Iopenraw-Idiscon.  (wait 200us+100us for each channel)  This checks that the switch can open.

	// start measure
	VI.ClearMeasurements(pinML);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinML, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D dutIopenRawM1D( pinML.GetNumPins(), dutIopenRawExpect);
	VI.ReadMeasureAverage (pinML, dutIopenRawM1D, voidValue);


	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutIopenRawDlogId, dutIopenRawM1D, dutIopenRawExpect, dutIopenRawLoLimit, dutIopenRawHiLimit, DCV::DLOG_UNIT_AMP, dutIopenRawDlogMsg, isSim);
	}

	FloatM1D dutIopenM1D = dutIopenRawM1D - dutIdisconM1D;

	status &= SD1DcvUtil::datalogMeasurements(iPins, dutIopenDlogId, dutIopenM1D, dutIopenExpect, dutIopenLoLimit, dutIopenHiLimit, DCV::DLOG_UNIT_AMP, dutIopenDlogMsg, isSim);


	//5.    Close all DUT safe switches.  (wait 1us before step 6)

	SD1DcvUtil::connectMechaRly(iPins, DUT_SAFE, CONNECT);

	//6.    MI on all PMU channels and save as Icloseraw and calculate Iclose=Icloseraw-Idiscon.  (wait 200us+100us for each channel)  This offset cal still does not calibrate the MI resistor, which can have a 20% error in its resistance.

	// start measure
	VI.ClearMeasurements(pinML);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinML, VI_MEASURE_I, VI_MEASURE_AVERAGE);
	FloatM1D dutIcloseRawM1D( pinML.GetNumPins(), dutIcloseRawExpect);
	VI.ReadMeasureAverage (pinML, dutIcloseRawM1D, voidValue);

	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutIcloseRawDlogId, dutIcloseRawM1D, dutIcloseRawExpect, dutIcloseRawLoLimit, dutIcloseRawHiLimit, DCV::DLOG_UNIT_AMP, dutIcloseRawDlogMsg, isSim);
	}

	FloatM1D dutIcloseM1D = dutIcloseRawM1D - dutIdisconM1D;

	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutIcloseDlogId, dutIcloseM1D, dutIcloseExpect, dutIcloseLoLimit, dutIcloseHiLimit, DCV::DLOG_UNIT_AMP, dutIcloseDlogMsg, isSim);
	}

	//7.    MV on all PMU channels and save as Vcloseraw.  (wait 5us+100us for each channel)

	// start measure
	VI.ClearMeasurements(pinML);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D dutVcloseRawM1D( pinML.GetNumPins(), dutVcloseRawExpect);
	VI.ReadMeasureAverage (pinML, dutVcloseRawM1D, voidValue);

	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutVcloseRawDlogId, dutVcloseRawM1D, dutVcloseRawExpect, dutVcloseRawLoLimit, dutVcloseRawHiLimit, DCV::DLOG_UNIT_VOLT, dutVcloseRawDlogMsg, isSim);
	}

	//8.    Disconnect all PMUs.  (wait 1us before step 8)

	VIDIAG.DisconnectDCV (pinML);


	//9.    MV on all PMU channels and save as Vdiscon and calculate Vclose=Vcloseraw-Vdiscon and Rdutsafe=Iclose/Vclose.  (wait 5us+100us for each channel)  This checks DUT safe resistance and that the switch can close.

	// start measure
	VI.ClearMeasurements(pinML);//Clear measurement buffer/fifo 
	VI.StartMeasure(pinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	FloatM1D dutVdisconnM1D( pinML.GetNumPins(), dutVdisconnExpect);
	VI.ReadMeasureAverage (pinML, dutVdisconnM1D, voidValue);


	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutVdisconnDlogId, dutVdisconnM1D, dutVdisconnExpect, dutVdisconnLoLimit, dutVdisconnHiLimit, DCV::DLOG_UNIT_VOLT, dutVdisconnDlogMsg, isSim);
	}


	FloatM1D dutVcloseM1D = dutVcloseRawM1D - dutVdisconnM1D;


	if (verbose & SUPPORT_INFO){
		status &= SD1DcvUtil::datalogMeasurements(iPins, dutVcloseDlogId, dutVcloseM1D, dutVcloseExpect, dutVcloseLoLimit, dutVcloseHiLimit, DCV::DLOG_UNIT_VOLT, dutVcloseDlogMsg, isSim);
	}


	FloatM1D rdutSafeM1D = dutVcloseM1D / dutIcloseM1D;


	status &= SD1DcvUtil::datalogMeasurements(iPins, rdutSafeDlogId, rdutSafeM1D, rdutSafeExpect, rdutSafeLoLimit, rdutSafeHiLimit, DCV::DLOG_UNIT_OHM, rdutSafeDlogMsg, isSim);


	if ((dcvModeInt == CHECKER)) {

		//Get Tx pins
		PinGroupFilter filtGrpPinsP(iPins, 128, 0.50, 0);//get all P pins
		utl_IPinML iPinsP = filtGrpPinsP.PinMLGroup();

		PinGroupFilter filtGrpTxN(iPins, 128, 0.50, 1);//get all N pins
		utl_IPinML iPinsN = filtGrpTxN.PinMLGroup();

		const unsigned seg1(1);
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
		reg.setRegisterBus( regBus  );

		for (int polarity = 0; polarity < 2; ++polarity){

			std::stringstream dutStatePatternDlogMsg;
			dutStatePatternDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
				<< ", DUT safe pattern match P pins "
				<< ((polarity == 0) ? "closed " : "open ") << "- N pins "
				<< ((polarity == 0) ? "open " : "closed ");

			if(polarity == 0){
				//10.   Set P DUT safe switches to close and N DUT safe switches to open.
				SD1DcvUtil::connectMechaRly(iPinsP, DUT_SAFE, CONNECT);
				SD1DcvUtil::connectMechaRly(iPinsN, DUT_SAFE, DISCONNECT);         
				//11.   Set P DUT safe switches to open and N DUT safe switches to close. (first half of instruction)
				SD1DcvUtil::connectMechaRly(iPinsP, DUT_SAFE, DISCONNECT);
			}

			if(polarity == 1){
				//11.   Set P DUT safe switches to open and N DUT safe switches to close.(second half of instruction)
				SD1DcvUtil::connectMechaRly(iPinsN, DUT_SAFE, CONNECT);

				//12.   Set all DUT safe switches to open
				SD1DcvUtil::connectMechaRly(iPins, DUT_SAFE, DISCONNECT);
			}

			//11/12.   check that previous shifted out bits matches that in step 10/11.
			vector<int>dutSafeMatch;
			for( int pinGrpIdx=0; pinGrpIdx < 4; ++pinGrpIdx){

				int addrPrevDutSafe = 32 + pinGrpIdx;

				reg.write(LTXC::PHX_HSI2x::SEG1::HS2::PREV_DUT_CONNECT_P, LTXC::PHX_HSI2x::SEG1::HS2::PREV_DUT_CONNECT_P_ADR_WE | addrPrevDutSafe);//32:TxP 33:TxN 34:RxP 35:RxN
				unsigned int dutAddress=reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PREV_DUT_CONNECT_P);
				unsigned int saveDutState=reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PREV_DUT_CONNECT);
				unsigned int dbgSaveDutState = saveDutState;
				unsigned int xorMaskDutState = 0x0;
				//if the returned state is the what we expect
				//then XOR with the expected opposite state should return 1 for each bit

				xorMaskDutState = (polarity == 0) ? 0xaaaaaaaa : 0x55555555;

				saveDutState ^= xorMaskDutState;

				if (verbose & SUPPORT_INFO){

					std::cout << "VERBOSE: Group " << pinGrpIdx 
						<< ", Address Offset " << addrPrevDutSafe 
						<< ", Dut pointer address " << dutAddress 
						<< ", raw Dut state " << std::hex << dbgSaveDutState 
						<< ", XOR data mask " << xorMaskDutState 
						<< ", processed Dut state " << saveDutState << std::dec << std::endl;

				}

				dutSafeMatch.push_back(saveDutState);
			}

			int dutStatePatternExpect = 1;
			for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
				for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++pinIdx) {

					int chan = (*rItr).getInstrRelativeId();
					int pinPolarity = chan/64;//P:0 or N:1
					int pinType = (chan%64 < 32) ? 0 : 1;//TX:0 or Rx:1
					int subSection = (chan%32 < 16) ? 0 : 1;//lower section:0 or upper section:1
					int section = pinType*2 + subSection;
					int modChan = 0;
					int shift = 0;

					if(section < 2){ //tx channels with 32 pins
						modChan = chan%16 * 2;
						shift = pinPolarity;
					} else{//rx channels with 24 pins
						int modRxChan = chan%32;
						modChan = chan%16 * 2;
						shift = pinPolarity;

						if(modRxChan >= 5 && modRxChan < 13){shift -= 4;}
						else if(modRxChan >= 13 && modRxChan < 16){shift -= 6;}
						//else if(modRxChan >= 16 && modRxChan < 19){shift += 0;}
						else if(modRxChan >= 19 && modRxChan < 22){shift -= 2;}
						else if(modRxChan >= 22 && modRxChan < 30){shift -= 4;}
						else if(modRxChan >= 30 && modRxChan < 32){shift -= 6;}
						else {shift -= 0;}

					}

					int dutStateMatch = (dutSafeMatch[section] >> (modChan + shift)) & 0x1;

					if(isSim)
						dutStateMatch = dutStatePatternExpect;

					status &= GenericDlog::DLog(
							/* testID   */ dutStatePatternDlogId,
							/* slot     */ slot,
							/* chan     */ chan+1,
							/* value    */ dutStateMatch,
							/* expected */ dutStatePatternExpect,
							/* loLim    */ dutStatePatternExpect,
							/* hiLim    */ dutStatePatternExpect,
							/* scaling  */ DCV::DLOG_SCALE_NONE,
							/* units    */ DCV::DLOG_UNIT_INT,
							/* comment  */ dutStatePatternDlogMsg.str().c_str());

				} // for rItr
			} //for segItr
		}

	}

	SD1DcvUtil::connectMechaRly(iPins, DUT_SAFE, DISCONNECT);

	return status;

}

//Generic initialize standard datalog parameters
SD_ConnectionTest::SD_ConnectionTest()
{
	txDCIopen4mADlogId = 0;
	txDCVopenDlogId = 10000;
	txDCIloadDlogId = 20000;
	txDCVloadDlogId = 30000;
	txDCRdcpathDlogId = 40000;
	txDCIopen40uADlogId = 50000;
	txDCIpmuopenRawDlogId = 60000;
	txDCIpmuopenDlogId = 70000;
	txDCIdcopenRawDlogId = 80000;
	txDCIdcopenDlogId = 90000;
	txACVcapDlogId = 100000;
	txACIopen40uADlogId = 110000;
	txACIacopenRawDlogId = 120000;
	txACIacopenDlogId = 130000;
	txCMIopenDlogId = 140000;
	txCMVcmdacDlogId = 150000;
	txCMIdacloadDlogId = 160000;
	txCMVdacloadDlogId = 170000;
	txCMRcmdacDlogId = 180000;
	txCMVcmDlogId = 190000;
	txCMIcmloadDlogId = 200000;
	txCMVcmloadDlogId = 210000;
	txCMRcmpathDlogId = 220000;
	txCMIopen40uADlogId = 230000;
	txCMIcmopenRawDlogId = 240000;
	txCMIcmopenDlogId = 250000;

	dutIdisconDlogId = 400000;
	dutIopenRawDlogId = 410000;
	dutIopenDlogId = 420000;
	dutIcloseRawDlogId = 430000;
	dutIcloseDlogId = 440000;
	dutVcloseRawDlogId = 450000;
	dutVdisconnDlogId = 460000;
	dutVcloseDlogId = 470000;
	rdutSafeDlogId = 480000;
	dutStatePatternDlogId = 490000;

}


bool SD_ConnectionTest::runtest(const utl_IPinML& iPins, int dcvMode)
{
	bool status(true);
	isSim = LTXC::Core::TesterBusIf().isSimMode();


	// generic parameters
	DiagSupportLib::GetCharParameter("Verbose", verbose);


	// cal and seg_cal switch section
	DiagSupportLib::GetTaskLimits("TxDCIopen4mA", txDCIopen4mAExpect, txDCIopen4mALoLimit, txDCIopen4mAHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCVopen", txDCVopenExpect, txDCVopenLoLimit, txDCVopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIload", txDCIloadExpect, txDCIloadLoLimit, txDCIloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCVload", txDCVloadExpect, txDCVloadLoLimit, txDCVloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCRdcpath", txDCRdcpathExpect, txDCRdcpathLoLimit, txDCRdcpathHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIopen40uA", txDCIopen40uAExpect, txDCIopen40uALoLimit, txDCIopen40uAHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIpmuopenRaw", txDCIpmuopenRawExpect, txDCIpmuopenRawLoLimit, txDCIpmuopenRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIpmuopen", txDCIpmuopenExpect, txDCIpmuopenLoLimit, txDCIpmuopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIdcopenRaw", txDCIdcopenRawExpect, txDCIdcopenRawLoLimit, txDCIdcopenRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxDCIdcopen", txDCIdcopenExpect, txDCIdcopenLoLimit, txDCIdcopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxACVcap", txACVcapExpect, txACVcapLoLimit, txACVcapHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxACIopen40uA", txACIopen40uAExpect, txACIopen40uALoLimit, txACIopen40uAHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxACIacopenRaw", txACIacopenRawExpect, txACIacopenRawLoLimit, txACIacopenRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxACIacopen", txACIacopenExpect, txACIacopenLoLimit, txACIacopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIopen", txCMIopenExpect, txCMIopenLoLimit, txCMIopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMVcmdac", txCMVcmdacExpect, txCMVcmdacLoLimit, txCMVcmdacHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIdacload", txCMIdacloadExpect, txCMIdacloadLoLimit, txCMIdacloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMVdacload", txCMVdacloadExpect, txCMVdacloadLoLimit, txCMVdacloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMRcmdac", txCMRcmdacExpect, txCMRcmdacLoLimit, txCMRcmdacHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMVcm", txCMVcmExpect, txCMVcmLoLimit, txCMVcmHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIcmload", txCMIcmloadExpect, txCMIcmloadLoLimit, txCMIcmloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMVcmload", txCMVcmloadExpect, txCMVcmloadLoLimit, txCMVcmloadHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMRcmpath", txCMRcmpathExpect, txCMRcmpathLoLimit, txCMRcmpathHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIopen40uA", txCMIopen40uAExpect, txCMIopen40uALoLimit, txCMIopen40uAHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIcmopenRaw", txCMIcmopenRawExpect, txCMIcmopenRawLoLimit, txCMIcmopenRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("TxCMIcmopen", txCMIcmopenExpect, txCMIcmopenLoLimit, txCMIcmopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutIdiscon", dutIdisconExpect, dutIdisconLoLimit, dutIdisconHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutIopenRaw", dutIopenRawExpect, dutIopenRawLoLimit, dutIopenRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutIopen", dutIopenExpect, dutIopenLoLimit, dutIopenHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutIcloseRaw", dutIcloseRawExpect, dutIcloseRawLoLimit, dutIcloseRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutIclose", dutIcloseExpect, dutIcloseLoLimit, dutIcloseHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutVcloseRaw", dutVcloseRawExpect, dutVcloseRawLoLimit, dutVcloseRawHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutVdisconn", dutVdisconnExpect, dutVdisconnLoLimit, dutVdisconnHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("DutVclose", dutVcloseExpect, dutVcloseLoLimit, dutVcloseHiLimit, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("RdutSafe", rdutSafeExpect, rdutSafeLoLimit, rdutSafeHiLimit, 0.0, 0.0, 0.0);


	txDCIopen4mADlogMsg.str("");
	txDCVopenDlogMsg.str("");
	txDCIloadDlogMsg.str("");
	txDCVloadDlogMsg.str("");
	txDCRdcpathDlogMsg.str("");
	txDCIopen40uADlogMsg.str("");
	txDCIpmuopenRawDlogMsg.str("");
	txDCIpmuopenDlogMsg.str("");
	txDCIdcopenRawDlogMsg.str("");
	txDCIdcopenDlogMsg.str("");

	txACVcapDlogMsg.str("");
	txACIopen40uADlogMsg.str("");
	txACIacopenRawDlogMsg.str("");
	txACIacopenDlogMsg.str("");

	txCMIopenDlogMsg.str("");
	txCMVcmdacDlogMsg.str("");
	txCMIdacloadDlogMsg.str("");
	txCMVdacloadDlogMsg.str("");
	txCMRcmdacDlogMsg.str("");
	txCMVcmDlogMsg.str("");
	txCMIcmloadDlogMsg.str("");
	txCMVcmloadDlogMsg.str("");
	txCMRcmpathDlogMsg.str("");
	txCMRcmpathDeltaDlogMsg.str("");
	txCMIopen40uADlogMsg.str("");
	txCMIcmopenRawDlogMsg.str("");
	txCMIcmopenDlogMsg.str("");

	dutIdisconDlogMsg.str("");
	dutIopenRawDlogMsg.str("");
	dutIopenDlogMsg.str("");
	dutIcloseRawDlogMsg.str("");
	dutIcloseDlogMsg.str("");
	dutVcloseRawDlogMsg.str("");
	dutVdisconnDlogMsg.str("");
	dutVcloseDlogMsg.str("");
	rdutSafeDlogMsg.str("");

	txDCIopen4mADlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC switch: initial current 4mA range";
	txDCVopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC switch: initial voltage";
	txDCIloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DC switch: PMU load current";
	txDCVloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DC switch: PMU load voltage";
	txDCRdcpathDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC switch: closed DC path impedance";
	txDCIopen40uADlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << " DC switch:, initial current 40uA range";
	txDCIpmuopenRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DC switch: open PMU path raw current";
	txDCIpmuopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC switch: open PMU path current";
	txDCIdcopenRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DC switch: open DC path raw current";
	txDCIdcopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC switch: open DC path current";

	txACVcapDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", AC switch: closed AC path impedance";
	txACIopen40uADlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", AC switch: initial current 40uA range";
	txACIacopenRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE AC switch: open AC path raw current";
	txACIacopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", AC switch: open AC path current";

	txCMIopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: initial current 4mA range";
	txCMVcmdacDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: closed CM_DUT path initial voltage";
	txCMIdacloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE CM switch: closed CM_DUT path PMU load current";
	txCMVdacloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE CM switch: closed CM_DUT path PMU load voltage";
	txCMRcmdacDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: closed CM_DUT path impedance";
	txCMVcmDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: closed CM_DRV path initial voltage";
	txCMIcmloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE CM switch: closed CM_DRV path PMU load current";
	txCMVcmloadDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE CM switch: closed CM_DRV path PMU load voltage";
	txCMRcmpathDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: closed CM_DRV path impedance";
	txCMRcmpathDeltaDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: DRV to DUT path impedance ratio";
	txCMIopen40uADlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: initial current 40uA range";
	txCMIcmopenRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE CM switch: open CM path raw current";
	txCMIcmopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM switch: open CM path current";

	dutIdisconDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: PMU disconnected current";
	dutIopenRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: open raw current";
	dutIopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Safe: open current";
	dutIcloseRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: closed raw current";
	dutIcloseDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: closed current";
	dutVcloseRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: closed raw voltage";
	dutVdisconnDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: PMU disconnected voltage";
	dutVcloseDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VERBOSE DUT Safe: closed voltage";
	rdutSafeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Safe: impedance";

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().enableLog();


	PinGroupFilter filtGrpBy1(iPins, 1 );
	CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
	for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
		const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
		// get per slot PinML 
		PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

		SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

		// Iterate over slots
		for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
			utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
			PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
			int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

			//Get Tx pins
			PinGroupFilter filtGrpTxP(iPinsPerSlot, 128, 0.25, 0);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotTxP = filtGrpTxP.PinMLGroup();
			PinML pinMLTxP(UTL_GetPinMLFromPgid(iPinsPerSlotTxP.GetPgid()));

			PinGroupFilter filtGrpTxN(iPinsPerSlot, 128, 0.25, 2);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotTxN = filtGrpTxN.PinMLGroup();
			PinML pinMLTxN(UTL_GetPinMLFromPgid(iPinsPerSlotTxN.GetPgid()));

			PinML pinMLTx = pinMLTxP + pinMLTxN;
			utl_IPinML pinAllTx = UTL_GetInternalPinML(pinMLTx);


			status &= testTxDCConnectionPath( iPinsPerSlot, pinsPerSlot, slot);
			status &= testTxACConnectionPath( iPinsPerSlot, pinsPerSlot, slot);
			status &= testTxCMConnectionPath( pinAllTx, pinMLTx, slot);
			status &= testDutSafeConnectionPath( iPinsPerSlot, pinsPerSlot, slot);

		} //for slotItr 
	} //for cageItr

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().disableLog();

	return status;
}





LTXC::DCVAPI::DiagStatus SD_ConnectionTest::Execute(const utl_IPinML& iPins)
{
	dcvModeInt=0;
	DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
	DcvMode dcvMode((DcvMode)dcvModeInt);
	switch (dcvMode) {
		case CHECKER:
			DCV::GenericDlog::useRegistry(SD1_ck_Registry);
			break;
		case VERIFY:
			DCV::GenericDlog::useRegistry(SD1_vrf_Registry);
			break;
	default:
	  break;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, dcvMode);   // pass the full pin list

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}



void SD_ConnectionTest::TaskCleanup(const utl_IPinML& iPins){

	SD1DcvUtil::safeDisconnect(iPins);

}
