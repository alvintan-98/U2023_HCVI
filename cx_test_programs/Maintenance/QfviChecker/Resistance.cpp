//QFVIx SmartMatrix support
#include "XDB/Phoenix/derived/registers/QFVI.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace LTXC;

#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "StdAfx.h"
#include "UDSDiagSupport.h"

#define QFVI_AUTONUM (-1000)
#ifndef     QFVI_AMP_METER_COMP_OFF
#define     QFVI_AMP_METER_COMP_OFF  (false)
#endif /* ! QFVI_AMP_METER_COMP_OFF */

const char *smux_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

typedef std::map<int,std::map<int,std::map<int,double>>> RelayMeasurments;// indexed by slot, channel, test number, and save measurement;
RelayMeasurments hsLocal_lsRemote;
RelayMeasurments hsRemote_lsLocal;
RelayMeasurments hsRemote_lsRemote;
std::map<int,bool> isSkipped;
std::map<int,bool> isSkippedFactory;
double	iForce = 10.0e-3;

// Connect SmartMatrix force relays
void QfviX_SM_Connect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                // Program relay data directly from the given adapterboard ChannelID reference.
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                // Program relay data directly from the given adapterboard ChannelID reference.
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix force relays
void QfviX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

// Connect SmartMatrix sense relays
void QfviX_SM_Connect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix sense relays
void QfviX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());
        
                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

CCV_STATE ContactResistance(UINT InstSlot)
{
	// This test is only applicable to FPVIx on PHX systems (not for Xseries).
	std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
	if (testerType.compare("PHX"))
		return CCV_NOT_RUN;

	tester->DLogTestTitle("Contact Resistance Test");

	bool rtnBool = true;
	char comment[256];
	double measured;
	double vmax;
	double imax;

	int relay_time = 7;
	int setup_time = 15;
	int rail_time = 30;

	int numSamples = 2000;

	std::ostringstream sName;
	sName << "Slot" << InstSlot << "." ;
	string slotName = sName.str();

	if (!isFingerBoardOK(InstSlot, "LTXC_PHX_FINGER_QFVIX"))
	{
		// Return early, without talking to the Qfvi
 //		  tester->DLogTestMessage(1,  "  Skipping QFVIx Contact Resistance Test");
		tester->DLogFailMessage(InstSlot,0,0, "Fingerboard Compatibility", " Failed");
		return CCV_FAILED;
	}
	// Initialize Board
	qfvi->BoardInit(InstSlot);
	qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);
	isSkipped[InstSlot] = false;
	isSkippedFactory[InstSlot] = false;

	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		////Test-1 High Force and Low Force Relay Contact Resistance Test 1////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 1");

		//Set Clamps
		vmax = qfvi->RangeMaximum(QFVI_RANGE_2P5V);
		imax = qfvi->RangeMaximum(QFVI_RANGE_50MA);
		qfvi->SetIClamps(InstSlot, channel, imax, -imax, imax);
		qfvi->SetVClamps(InstSlot, channel, 2.5, -2.5, vmax);

		//Set Rail
		qfvi->SetPowerRails(InstSlot, channel, -10.0, 10.0);
		qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

		//setup the connections
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_HS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_H);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_L);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

		qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(InstSlot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);

		double exp_val;
		double hi_limit;
		double low_limit;

		DiagSupportLib::GetTaskLimits("Limits:High/LowForceContactResistanceTest_1", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix Low sense relay (using low force resource name)
			QfviX_SM_Connect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			qfvi->GateOn(InstSlot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", smux_port_names[test_num], smux_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(InstSlot, channel, numSamples, 10e-6);
			hsLocal_lsRemote[InstSlot][channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.3f A) Contact Resistance Test 1", iForce );
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
			qfvi->GateOff(InstSlot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//open SmartMatrix Low sense relay
			QfviX_SM_Disconnect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
		}

		qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);
		////////////////////////////////////////////////////////////////////////////////////////////////////////

		////Test-2 High Force and Low Force Relay Contact Resistance Test 2////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 2");

		//setup the connections
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_HS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_HS);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

		qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(InstSlot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);

		DiagSupportLib::GetTaskLimits("Limits:High/LowForceContactResistanceTest_2", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix High sense relay (using high force resource name)
			QfviX_SM_Connect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			qfvi->GateOn(InstSlot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", smux_port_names[test_num], smux_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(InstSlot, channel, numSamples, 10e-6);
			hsRemote_lsLocal[InstSlot][channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.3f A) Contact Resistance Test 2", iForce );
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
			qfvi->GateOff(InstSlot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//open SmartMatrix High sense relay
			QfviX_SM_Disconnect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
		}

		qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);
		////////////////////////////////////////////////////////////////////////////////////////////////////////

		////Test-3 High Force and Low Force Relay Contact Resistance Test 3////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 3");

		//setup the connections
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LS);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

		qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(InstSlot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);

		DiagSupportLib::GetTaskLimits("Limits:High/LowForceContactResistanceTest_3", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << smux_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix High and Low sense relays (using high force and low force resource names)
			QfviX_SM_Connect_Sense(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			qfvi->GateOn(InstSlot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", smux_port_names[test_num], smux_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(InstSlot, channel, numSamples, 10e-6);
			hsRemote_lsRemote[InstSlot][channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.3f A) Contact Resistance Test 3", iForce );
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
			qfvi->GateOff(InstSlot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

			//open SmartMatrix High and Low sense relays
			QfviX_SM_Disconnect_Sense(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
		}

		qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(InstSlot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	}

	qfvi->BoardInit(InstSlot);
	return rtnBool ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE Resistance(UINT InstSlot)
{
	// This test is only applicable to FPVIx on PHX systems (not for Xseries).
	bool isFactoryTest = false;
	DiagSupportLib::GetTaskParameter("IsFactoryTest", isFactoryTest, false);

	bool skipTest = true;
	if (isFactoryTest) {
		tester->DLogTestTitle("Resistance Factory Test");
		skipTest = (isSkippedFactory.find(InstSlot) == isSkippedFactory.end()) || isSkippedFactory[InstSlot];
	} else {
		tester->DLogTestTitle("Resistance Test");
		skipTest = (isSkipped.find(InstSlot) == isSkipped.end()) || isSkipped[InstSlot] ;
	}

	if (skipTest)
	{
		tester->DLogFailMessage(InstSlot,0,0, "  Skipping Resistance test", " Contact Resistance Test is skipped");
		return CCV_FAILED;
	}

	if (isFactoryTest)
		isSkippedFactory[InstSlot] = true;
	else
		isSkipped[InstSlot] = true;

	bool 	rtnBool = true;
	char 	comment[256];
	char 	genComment[256];

	double	relayPathHF = 0.0;
	double	relayPathLF = 0.0;
	double	pogoPath	= 0.0;

	double 	exp_val;
	double 	hi_limit;
	double 	low_limit;
	double	pogo_low_limit;
	double	pogo_hi_limit;

	DiagSupportLib::GetTaskLimits("Limits:ResistanceTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
	DiagSupportLib::GetTaskLimits("Limits:PogoResistanceTest", exp_val, pogo_low_limit, pogo_hi_limit, exp_val, pogo_low_limit, pogo_hi_limit);

	sprintf(genComment,"SMUX High/Low Force(forcing %.3f A)", iForce);
	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			relayPathHF = (hsLocal_lsRemote[InstSlot][channel][test_num] - hsRemote_lsRemote[InstSlot][channel][test_num]) * 1.33 / iForce;
			sprintf(comment," SmartMatrix closed relay resistance: HF_%s channel %d", smux_port_names[test_num], channel);
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, relayPathHF, low_limit, hi_limit, U_Ohms, comment, InstSlot, channel);

			relayPathLF = (hsRemote_lsLocal[InstSlot][channel][test_num] - hsRemote_lsRemote[InstSlot][channel][test_num]) * 1.33 / iForce;
			sprintf(comment," SmartMatrix closed relay resistance: LF_%s channel %d", smux_port_names[test_num], channel);
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, relayPathLF, low_limit, hi_limit, U_Ohms, comment, InstSlot, channel);

			pogoPath = (hsRemote_lsRemote[InstSlot][channel][test_num] / iForce) - ( (relayPathHF + relayPathLF) * 33.0/133.0);
			sprintf(comment," SmartMatrix closed relay resistance: Pogo_%s channel %d", smux_port_names[test_num], channel);
			rtnBool &= tester->DLog(QFVI_AUTONUM, genComment, pogoPath, pogo_low_limit, pogo_hi_limit, U_Ohms, comment, InstSlot, channel);
		}
	}

	qfvi->BoardInit(InstSlot);
	return rtnBool ? CCV_PASSED : CCV_FAILED;
}
