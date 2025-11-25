// test for HVVI dut connections

#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"
//HVVIx SmartMatrix support
#include "XDB/Phoenix/derived/registers/HVVI.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_hvvi/HVVI_MatrixDefines.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;

#include "UilbDutSiteChecker.h" // DutSiteCommon includes


#define IO_BIT_LED        IO_BIT_0  /* Turns on the Chicklet LED   */
#define IO_BIT_ENABLE     OFF       /* Signals are inverted */
#define IO_BIT_DISABLE    ON

const char *sm_port_names[] = { "_A_",
		                        "_B_",
		                        "_C_",
		                        "_D_",
		                        "_AltA_",
		                        "_AltB_" };

static int AmplifierShortTestForSanity(UINT slot);
static int HvviTestForceVMeasVHvviTestForSanity( UINT slot);
bool HVVIX_SmartMatrix_Test(UINT SLOT, UINT CHAN);

trumped_result UilbHvviTest (int InstSlot)
{
	int passFlag = 1;
  char	comment[256];
  char	dlogName[512];
  double measured1;
  int m_time = 3;
  int channels = 8;
  bool isSim(Core::TesterBusIf().isSimMode());
	
    tester->DLogTestTitle("HvVi DUT IO Test");
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!isSim){ // just let it run in Sim
		if (!lbOK) {
			tester->DLogTestMessage(1, "  Skipping HvVi DUT IO Test - Wrong or Missing Loadboard");
			return Skipped_result;
		}
		bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
		if (!chickletOK) {
			tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
			return Fail_result;
		}
	}//if (!isSim)

	hvvi->BoardInit(InstSlot);
	hvvi->WaitWithSlotWrite(1000 * 10, InstSlot);

	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	Chicklet *Chick = NULL;
	if (useChicklet) {
		int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
		Chick = new Chicklet(ILBTMSlot);
		Chick->WritePort(IO_BIT_LED, IO_BIT_ENABLE); // enable light
	}
    
	// check gross instrument function before conducting interconnects
	passFlag &= HvviTestForceVMeasVHvviTestForSanity (InstSlot);
	passFlag &= AmplifierShortTestForSanity(InstSlot); 

	if (passFlag || isSim) // just let it run in Sim
	{
			for (int i = 1 ; i <= channels ; i++)
				{
					//HVVI Disconnected from DUT Site
					sprintf(comment,"Channel %d Clamps set to 10V", i);
					hvvi->SetIClamps (InstSlot, i, 100.0, -100.0, HVVI_RANGE_5MA);
					hvvi->SetVClamps (InstSlot, i, 10.0, -10.0, HVVI_RANGE_100V);
					hvvi->SetCurrent (InstSlot, i, 0.001, HVVI_RANGE_5MA);
					hvvi->GateOn (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * 7, InstSlot);
		    
					sprintf(dlogName, "Disconnected from DUT Site CH %d", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
					passFlag &= tester->DLog(abs(AUTONUM)*4, dlogName, measured1, 9.0, 11.0, U_V, comment, InstSlot, i);
		    
					hvvi->GateOff (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
			
					//Force Current +1mA
					sprintf(comment,"Channel %d Forcing +1mA", i);
					hvvi->SetIClamps (InstSlot, i, 100.0, -100.0, HVVI_RANGE_5MA);
					hvvi->SetVClamps (InstSlot, i, 10.0, -10.0, HVVI_RANGE_100V);
					hvvi->SetCurrent (InstSlot, i, 0.001, HVVI_RANGE_5MA);
					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);
					hvvi->GateOn (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
		    
					sprintf(dlogName, "Force Relay CH %d Closed", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 1.9, 2.7, U_V, comment, InstSlot, i);
		    
				    
					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
				    
					sprintf(dlogName, "Force & Sense Relays CH %d Closed", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
                    // SPR98229
					// passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 1.4, 2.0, U_V, comment);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 1.0, 2.0, U_V, comment, InstSlot, i);
		    
					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_OPEN, HVVI_RELAY_OUTPUT);
				    
					hvvi->GateOff (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
		        
					//Force Current -1mA
					sprintf(comment,"Channel %d Forcing -1mA", i);
					hvvi->SetIClamps (InstSlot, i, 100.0, -100.0, HVVI_RANGE_5MA);
					hvvi->SetVClamps (InstSlot, i, 10.0, -10.0, HVVI_RANGE_100V);
					hvvi->SetCurrent (InstSlot, i, -0.001, HVVI_RANGE_5MA);
					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);
					hvvi->GateOn (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
				    
					sprintf(dlogName, "Force Relay CH %d Closed", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -3.0, -2.0, U_V, comment, InstSlot, i);
		    		    
					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
				    
					sprintf(dlogName, "Force & Sense Relays CH %d Closed", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
                    // SPR98229
					// passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -2.0, -1.4, U_V, comment);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -2.0, -1.0, U_V, comment, InstSlot, i);

					hvvi->SetRelays(InstSlot, i, HVVI_RELAY_OPEN, HVVI_RELAY_OUTPUT);
				    
					hvvi->GateOff (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
		 		  
          // CalBus Relay Test
          /*
            SSBA K8 and K10 relays connects both the ForceLow and FiorceHigh accordingly to AnalogBus1
            HVVI_RELAY_FORCE connect the KFC1A ... KFC8A relays (depend on selected channel) - ForceH_CAL
            ConnectLocalGroundSense connect the KDAB relay - ForceL_CAL
          */
          sprintf(comment," Forcing +1mA, Clamps 5V");
          hvvi->SetIClamps (InstSlot, i, 100.0, -100.0, HVVI_RANGE_5MA);
          hvvi->SetVClamps (InstSlot, i, 5.0, -5.0, HVVI_RANGE_100V);
          
          // connect short calbus CAL_FORCE_LO and CAL_FORCE_HI
          sba->ConnectAnalogToCal (InstSlot, ABUS_LINE_1, CAL_FORCE_HIGH);            // close K4, K10
          sba->ConnectAnalogToCal (InstSlot, ABUS_LINE_1, CAL_FORCE_LOW);             // close K3, K8
          
          // connect local ground to calbus
          hvvi->ConnectLocalGroundSense (InstSlot, HVVI_RELAY_CLOSE);                 // KDAB1
          hvvi->WaitWithSlotWrite(1000 * 5, InstSlot);
          
          // KFC1A ... KFC8A ForceH_CAL Relay Test
          hvvi->SetRelays(InstSlot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);      // KFCx relay open
          hvvi->SetCurrent (InstSlot, i, 0.001, HVVI_RANGE_5MA);
          hvvi->GateOn (InstSlot, i);
          hvvi->WaitWithSlotWrite(1000 * 7, InstSlot);
        
          sprintf(dlogName, "CalBus Relay Test - Open Relay KFC%dA", i);
          hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
          passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 4.0, 6.0, U_V, comment, InstSlot, i);
        
          hvvi->SetCurrent (InstSlot, i, 0.0, HVVI_RANGE_5MA);
          hvvi->GateOff (InstSlot, i);
          hvvi->WaitWithSlotWrite(1000 * 3, InstSlot);
          
          hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);     // KFCx relay close
          
          hvvi->SetCurrent (InstSlot, i, 0.001, HVVI_RANGE_5MA);
          hvvi->GateOn (InstSlot, i);
          hvvi->WaitWithSlotWrite(1000 * 7, InstSlot);
        
          sprintf(dlogName, "CalBus Relay Test - Close Relay KFC%dA", i);
          hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
          passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -1.0, 1.0, U_V, comment, InstSlot, i);
        
          hvvi->SetCurrent (InstSlot, i, 0.0, HVVI_RANGE_5MA);
          hvvi->GateOff (InstSlot, i);
          hvvi->SetRelays(InstSlot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
          hvvi->WaitWithSlotWrite(1000 * 3, InstSlot);
          
          // KDAB Local Ground to CalBus Relay Test
          hvvi->SetRelays(InstSlot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);     // KFCx relay close
          hvvi->ConnectLocalGroundSense (InstSlot, HVVI_RELAY_OPEN);                  // KDAB1
          hvvi->SetCurrent (InstSlot, i, 0.001, HVVI_RANGE_5MA);
          hvvi->GateOn (InstSlot, i);
          hvvi->WaitWithSlotWrite(1000 * 7, InstSlot);
          
          sprintf(dlogName, "Local Ground to CalBus Relay Test - KDAB Relay Open");
          hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
          passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 4.0, 6.0, U_V, comment, InstSlot, i);
        
          hvvi->SetCurrent (InstSlot, i, 0.0, HVVI_RANGE_5MA);
          hvvi->GateOff (InstSlot, i);
          hvvi->SetRelays(InstSlot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);      // KFCx relay open
          hvvi->WaitWithSlotWrite(1000 * 3, InstSlot);
          
          // disconnect calbus CAL_FORCE_LO and CAL_FORCE_HI from AnalogBus1
          sba->DisconnectAnalogToCal (InstSlot, ABUS_LINE_1, CAL_FORCE_HIGH);         //open K4, K10
          sba->DisconnectAnalogToCal (InstSlot, ABUS_LINE_1, CAL_FORCE_LOW);          //open K3, K8
          
          hvvi->WaitWithSlotWrite(1000 * 5, InstSlot);

					//DUT Modulation Test
					hvvi->BoardInit(InstSlot);
					hvvi->WaitWithSlotWrite(1000 * 10, InstSlot);
		    
					sprintf(comment,"Channel %d Modulation Test", i);
					hvvi->ConnectModulation(InstSlot, i, HVVI_MODULATION_DUT, HVVI_MOD_10V_NORMAL);
					hvvi->GateOn (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
				    
					sprintf(dlogName, "DUT Modulation Normal CH %d", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 0.7, 1.1, U_V, comment, InstSlot, i);
		    
					hvvi->GateOff (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
		    
					hvvi->ConnectModulation(InstSlot, i, HVVI_MODULATION_DUT, HVVI_MOD_10V_INVERTED);
					hvvi->GateOn (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
				    
					sprintf(dlogName, "DUT Modulation Inverted CH %d", i);
					hvvi->MeasureVoltage (InstSlot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
					passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -1.1, -0.7, U_V, comment, InstSlot, i);
		    
					hvvi->GateOff (InstSlot, i);  
					hvvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
    				hvvi->DisconnectModulation(InstSlot, i);
				}
	}
	hvvi->BoardInit(InstSlot);

	if(Chick) 
    {
	    Chick->WritePort(IO_BIT_0, IO_BIT_DISABLE);
        delete Chick;
    }

	return passFlag ? Pass_result: Fail_result;
}




int HvviTestForceVMeasVHvviTestForSanity( UINT slot)
{
	// check gross instrument function before conducting interconnects
	char comment[512];
    const char* dlogName = "Basic instrument function";
    double measured1;
    int m_time = 3;
	int channels = 8;
	int passFlag = 1;

	hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

       	for (int i = 1 ; i <= channels ; i++)
        {
            sprintf(comment,"Channel %d 10V Range", i);
			hvvi->GateOn( slot, i);  
			hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_500UA);
			hvvi->SetVClamps  (slot, i, 10.0, -10.0, HVVI_RANGE_100V);
			hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);

			hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
	    	passFlag &= tester->DLog(abs(AUTONUM)*20, dlogName, measured1, -0.2, 0.2, U_V, comment, slot, i);

			hvvi->SetVoltage( slot, i, 10.0, HVVI_RANGE_10V, 80000);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);
			hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
	    	passFlag &= tester->DLog(AUTONUM, dlogName, measured1, 8.5, 11.5, U_V, comment, slot, i);

			hvvi->SetVoltage( slot, i, -10.0, HVVI_RANGE_10V, 80000);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);
            hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
    		passFlag &= tester->DLog(AUTONUM, dlogName, measured1, -11.5, -8.5, U_V, comment, slot, i);
			
			hvvi->GateOff( slot, i);
		}

	hvvi->BoardInit( slot);
	return passFlag;
}



int AmplifierShortTestForSanity(UINT slot) 
{
	// check gross instrument function before conducting interconnects
	int passFlag = 1;
	char message [128];
    for (UINT i = 1 ; i <= HVVI_PINS ; i++)
    {
        double volts = hvvi->MeasureVoltage(slot, i, HVVI_RANGE_10V);
        sprintf(message, "Channel %d", i);
        passFlag &= tester->DLog (abs(AUTONUM)*30, "Amplifier Short Detection", volts, -8.0, 8.0, U_V, message, slot, i);
    }
    return  passFlag;
}

// Connect SmartMatrix force relays
void HVVIX_SM_Connect(const Core::Resource& sm_rsrcs)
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
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		// Program relay data directly from the given adapterboard ChannelID reference.
		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::HVVI_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix force relays
void HVVIX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::HVVI_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		//reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

// Connect SmartMatrix sense relays
void HVVIX_SM_Connect_Sense(const Core::Resource& sm_rsrcs, bool isHigh)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		int senseOffs = (isHigh) ? Phoenix::HVVI_MatrixDefines::HSRsrcOffs : Phoenix::HVVI_MatrixDefines::LSRsrcOffs;
		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + senseOffs));
		int rlyData (Phoenix::HVVI_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(snsRItem);
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix sense relays
void HVVIX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs, bool isHigh)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		int senseOffs = (isHigh) ? Phoenix::HVVI_MatrixDefines::HSRsrcOffs : Phoenix::HVVI_MatrixDefines::LSRsrcOffs;
		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + senseOffs));
		int rlyData (Phoenix::HVVI_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(snsRItem);
		//reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

//removable
void HVVIX_SM_Connect_Sense_t(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		int senseOffs = Phoenix::HVVI_MatrixDefines::LSRsrcOffs;
		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + senseOffs));
		int rlyData (0x4040);
		reg.setResource(snsRItem);
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix sense relays
void HVVIX_SM_Disconnect_Sense_t(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		int senseOffs = Phoenix::HVVI_MatrixDefines::LSRsrcOffs;
		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + senseOffs));
		int rlyData (0x4040);
		reg.setResource(snsRItem);
		//reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}
//removable - end

void getVClampsLimits(double value, double& lowLimit, double& hiLimit)
{
	// The HVVIx SVM declares the voltage clamp accuracy as:
	// +1.6% of value +0.7% of range
	// +/-2% of value +/-2% of range
	// the range = 100V for voltage clamps
	double expClamp = value + value * 0.016 + 0.7;
	double tolerance = value * 0.02 + 2.0;
	lowLimit = expClamp - tolerance;
	hiLimit  = expClamp + tolerance;
}

bool HVVIX_SmartMatrix_Test(UINT SLOT, UINT CHAN)
{
	bool rtnBool = true;
	char comment[256];
	char dlogName[512];
	double measured;
	int text_size, text_size1;

	std::ostringstream sName;
	sName << "Slot" << SLOT << "." ;
	string slotName = sName.str();

	////Test-1 Disconnection from DUT Site Tests////
	hvvi->WaitWithSlotWrite(1000 * 10, SLOT);
	sprintf(comment," Forcing +5mA, Clamps 10V");
	hvvi->SetIClamps (SLOT, CHAN, 100.0, -100.0, HVVI_RANGE_5MA);
	hvvi->SetVClamps (SLOT, CHAN, 10.0, -10.0, HVVI_RANGE_100V);
	hvvi->SetCurrent (SLOT, CHAN, 0.005, HVVI_RANGE_5MA);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 7, SLOT);

	sprintf(dlogName, "SmartMatrix Test - Disconnected from DUT Site CH %d", CHAN);
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(abs(AUTONUM)*4, dlogName, measured, 8.5, 11.5, U_V, comment, SLOT, CHAN);

	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-2 High Force Relay Closed Tests////
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);

	text_size = sprintf(dlogName, "SmartMatrix Test - Force Relay CH %d Closed", CHAN);

	Core::Resource hf_rsrcs; //will be used later in Open tests
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_hf;
		sm_hf << slotName << "VI_" << CHAN << sm_port_names[test_num] << "HF" ;
		const Core::Resource sm_hf_rsrc(sm_hf.str());
		hf_rsrcs += sm_hf_rsrc;

		//close SmartMatrix High force relay
		HVVIX_SM_Connect(sm_hf_rsrc);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
		hvvi->GateOn (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

		hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
		text_size1 = sprintf(dlogName + text_size," (%s", sm_port_names[test_num] + 1);
		dlogName[text_size + text_size1 - 1] = ')';
		rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 6.0, 7.95, U_V, comment, SLOT, CHAN);

		//open SmartMatrix High force relay
		hvvi->GateOff (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
		HVVIX_SM_Disconnect(sm_hf_rsrc);
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-3 High Force Relay Open Tests////
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	sprintf(dlogName, "SmartMatrix Test - Force Relay CH %d Open", CHAN);
	//first test
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 8.5, 11.5, U_V, comment, SLOT, CHAN);

	//second test
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_FORCE);

	//close SmartMatrix all High force relays
	HVVIX_SM_Connect(hf_rsrcs);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 8.5, 11.5, U_V, comment, SLOT, CHAN);

	//open SmartMatrix all High force relays
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	HVVIX_SM_Disconnect(hf_rsrcs);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-4 High Force and High Sense Relay Closed Tests////
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);

	std::ostringstream sm_hf_a;
	sm_hf_a << slotName << "VI_" << CHAN << "_A_HF" ;
	const Core::Resource sm_hf_a_rsrc(sm_hf_a.str());

	//close SmartMatrix High force relay A
	HVVIX_SM_Connect(sm_hf_a_rsrc);

	text_size = sprintf(dlogName, "SmartMatrix Test - High Force and High Sense Relays CH %d Closed", CHAN);

	Core::Resource hs_rsrcs; //will be used later in Open tests
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		//sense resources will be calculated via force
		std::ostringstream sm_hs;
		sm_hs << slotName << "VI_" << CHAN << sm_port_names[test_num] << "HF" ;
		const Core::Resource sm_hs_rsrc(sm_hs.str());
		hs_rsrcs += sm_hs_rsrc;

		//close SmartMatrix High sense relay
		HVVIX_SM_Connect_Sense(sm_hs_rsrc, true);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
		hvvi->GateOn (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

		hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
		text_size1 = sprintf(dlogName + text_size," (%s", sm_port_names[test_num] + 1);
		dlogName[text_size + text_size1 - 1] = ')';
		rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 4.0, 5.3, U_V, comment, SLOT, CHAN);

		//open SmartMatrix High sense relay
		hvvi->GateOff (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
		HVVIX_SM_Disconnect_Sense(sm_hs_rsrc, true);
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-5 High Sense Relay Open Tests////
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	sprintf(dlogName, "SmartMatrix Test - High Sense Relay CH %d Open", CHAN);
	//first test
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 6.0, 7.95, U_V, comment, SLOT, CHAN);

	//second test
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_SENSE);

	//close SmartMatrix all High sense relays
	HVVIX_SM_Connect_Sense(hs_rsrcs, true);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 6.0, 7.95, U_V, comment, SLOT, CHAN);

	//open SmartMatrix all High sense relays
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	HVVIX_SM_Disconnect_Sense(hs_rsrcs, true);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-6 High Force, High Sense and Low Sense Relay Closed Tests////
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);

	//close SmartMatrix High sense relay A
	HVVIX_SM_Connect_Sense(sm_hf_a_rsrc, true);

	//removable - close SmartMatrix Low sense relay MiscX
	HVVIX_SM_Connect_Sense_t(sm_hf_a_rsrc);

	text_size = sprintf(dlogName, "SmartMatrix Test - High Force, High and Low Sense Relays CH %d Closed", CHAN);

	Core::Resource ls_rsrcs; //will be used later in Open tests
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_ls;
		sm_ls << slotName << "VI_" << CHAN << sm_port_names[test_num] << "HF" ;
		const Core::Resource sm_ls_rsrc(sm_ls.str());
		ls_rsrcs += sm_ls_rsrc;

		//close SmartMatrix Low sense relay
		HVVIX_SM_Connect_Sense(sm_ls_rsrc, false);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
		hvvi->GateOn (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

		hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
		text_size1 = sprintf(dlogName + text_size," (%s", sm_port_names[test_num] + 1);
		dlogName[text_size + text_size1 - 1] = ')';
		rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 2.0, 2.64, U_V, comment, SLOT, CHAN);

		//open SmartMatrix Low sense relay
		hvvi->GateOff (SLOT, CHAN);
		hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
		HVVIX_SM_Disconnect_Sense(sm_ls_rsrc, false);
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-7 Low Sense Relay Open Tests////
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	sprintf(dlogName, "SmartMatrix Test - Low Sense Relay CH %d Open", CHAN);
	//first test
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 4.0, 5.3, U_V, comment, SLOT, CHAN);

	//second test
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_SENSE);

	//removable - open SmartMatrix Low sense relay MiscX
	HVVIX_SM_Disconnect_Sense_t(sm_hf_a_rsrc);

	//close SmartMatrix all Low sense relays
	HVVIX_SM_Connect_Sense(ls_rsrcs, false);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 6.0, 7.95, U_V, comment, SLOT, CHAN);

	//open SmartMatrix all Low sense relays
	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	HVVIX_SM_Disconnect_Sense(ls_rsrcs, false);

	//open SmartMatrix High force relay A
	HVVIX_SM_Disconnect(sm_hf_a_rsrc);

	//open SmartMatrix High sense relay A
	HVVIX_SM_Disconnect_Sense(sm_hf_a_rsrc, true);

	hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_FORCE);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

  UINT g_pmuChan1 = VI_CHAN1;

  ////Test-8 CalBus Relay Test////
  g_pmu->init(SLOT);
  hvvi->BoardInit(SLOT);
  hvvi->WaitWithSlotWrite(1000 * 10, SLOT);
  
  sprintf(comment," Forcing +1mA, Clamps 5V");
  hvvi->SetIClamps (SLOT, CHAN, 100.0, -100.0, HVVI_RANGE_5MA);
  double vClamp = 5.0;
  hvvi->SetVClamps (SLOT, CHAN, vClamp, -vClamp, HVVI_RANGE_100V);
  
  g_pmu->close_relay_analog_bus_hi(SLOT, g_pmuChan1, 0x6000 ); // connect short calbus BHF and BLF (THCTL: K23)
  PhxXAdapterUtils::controlXAdapterCalRelays(SLOT, true, false, true, false, false); // CalBus to Backplane relays KB3 and KB4 close
  hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
  
  // KFC1A ... KFC8A ForceH_CAL Relay Test
  hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
  hvvi->SetCurrent (SLOT, CHAN, 0.001, HVVI_RANGE_5MA);
  hvvi->GateOn (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 7, SLOT);

  sprintf(dlogName, "CalBus Relay Test - Open Relay KFC%dA", CHAN);
  hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
  double lowLimit = 0;
  double hiLimit = 0;
  getVClampsLimits(vClamp, lowLimit, hiLimit);
  rtnBool &= tester->DLog(AUTONUM, dlogName, measured, lowLimit, hiLimit, U_V, comment, SLOT, CHAN);

  hvvi->SetCurrent (SLOT, CHAN, 0.0, HVVI_RANGE_5MA);
  hvvi->GateOff (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
  
  hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
  
  hvvi->SetCurrent (SLOT, CHAN, 0.001, HVVI_RANGE_5MA);
  hvvi->GateOn (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 7, SLOT);

  sprintf(dlogName, "CalBus Relay Test - Close Relay KFC%dA", CHAN);
  hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
  rtnBool &= tester->DLog(AUTONUM, dlogName, measured, -1.0, 1.0, U_V, comment, SLOT, CHAN);

  hvvi->SetCurrent (SLOT, CHAN, 0.0, HVVI_RANGE_5MA);
  hvvi->GateOff (SLOT, CHAN);
  hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
  hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
  
  // KB3 and KB4 CalBus to Backplane Force Hi/Lo Relay Test
  hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
  PhxXAdapterUtils::controlXAdapterCalRelays(SLOT, false, false, true, false, false); // CalBus to Backplane relays KB3 open and KB4 close
  
  hvvi->SetCurrent (SLOT, CHAN, 0.001, HVVI_RANGE_5MA);
  hvvi->GateOn (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 7, SLOT);
  
  sprintf(dlogName, "CalBus to Backplane Relay Test - KB3 Relay Open, KB4 Relay Close");
  hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
  rtnBool &= tester->DLog(AUTONUM, dlogName, measured, lowLimit, hiLimit, U_V, comment, SLOT, CHAN);

  hvvi->SetCurrent (SLOT, CHAN, 0.0, HVVI_RANGE_5MA);
  hvvi->GateOff (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
  
  PhxXAdapterUtils::controlXAdapterCalRelays(SLOT, true, false, false, false, false); // CalBus to Backplane relays KB3 close and KB4 open
  
  hvvi->SetCurrent (SLOT, CHAN, 0.001, HVVI_RANGE_5MA);
  hvvi->GateOn (SLOT, CHAN);
  hvvi->WaitWithSlotWrite(1000 * 7, SLOT);
  
  sprintf(dlogName, "CalBus to Backplane Relay Test - KB3 Relay Close, KB4 Relay Open");
  hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
  rtnBool &= tester->DLog(AUTONUM, dlogName, measured, lowLimit, hiLimit, U_V, comment, SLOT, CHAN);

  hvvi->SetCurrent (SLOT, CHAN, 0.0, HVVI_RANGE_5MA);
  hvvi->GateOff (SLOT, CHAN);
  hvvi->SetRelays(SLOT, CHAN, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
  hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
  
  g_pmu->open_relay_analog_bus_hi(SLOT, g_pmuChan1, 0x6000 ); // disconnect short calbus BHF and BLF (THCTL: K23)
  PhxXAdapterUtils::controlXAdapterCalRelays(SLOT, false); // disconnect CalBus (CPIxp FPGA)
  hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
  
  ////////////////////////////////////////////////////////////////////////////////////////////////////////
  
	////Test-9 Modulation Relay Open Tests////
	hvvi->BoardInit(SLOT);
	hvvi->WaitWithSlotWrite(1000 * 10, SLOT);

	sprintf(comment," Modulation Test");
	hvvi->SetIClamps (SLOT, CHAN, 2.0, -2.0, HVVI_RANGE_5MA);
	hvvi->SetVClamps (SLOT, CHAN, 10.0, -10.0, HVVI_RANGE_100V);
	hvvi->SetVoltage (SLOT, CHAN, 2.0, HVVI_RANGE_10V);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);

	sprintf(dlogName, "SmartMatrix Test - DUT Modulation Open CH %d", CHAN);
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 1.7, 2.3, U_V, comment, SLOT, CHAN);

	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-10 Modulation Relay Closed Tests////
	hvvi->ConnectModulation(SLOT, CHAN, HVVI_MODULATION_DUT, HVVI_MOD_10V_NORMAL);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	hvvi->GateOn (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 10, SLOT);

	sprintf(dlogName, "SmartMatrix Test - DUT Modulation Closed CH %d", CHAN);
	hvvi->MeasureVoltage (SLOT, CHAN, &measured, HVVI_RANGE_10V, 1, 10e-6);
	rtnBool &= tester->DLog(AUTONUM, dlogName, measured, 4.25, 5.75, U_V, comment, SLOT, CHAN);

	hvvi->GateOff (SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 3, SLOT);
	hvvi->DisconnectModulation(SLOT, CHAN);
	hvvi->WaitWithSlotWrite(1000 * 5, SLOT);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	hvvi->SetVoltage (SLOT, CHAN, 0.0, HVVI_RANGE_10V);
	return rtnBool;
}

bool CheckGPIOState(int InsSlot, const char* comment, int limit)
{
	bool rtnBool = true;
	unsigned int data;
	using namespace PHX_HVVI::SEG1::CPIX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &cpiReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
	cpiReg.setRegisterBus(cpiRegBus);

	data = cpiReg.read(GPIO);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "GPIO register state", data, limit, limit, U_HEX16, comment, InsSlot, 0);

	return rtnBool;
}

bool DelayValidation(int InsSlot)
{
	tester->DLogTestSubtitle("HVVIx: Verification of Delay trace from SMUX to CPIx");

	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_HVVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_DELAY;
	mtxReg.write(WAIT, 0x1fff);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Delay", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Delay", 0x800); //GPIO3

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool BusyValidation(int InsSlot)
{
	tester->DLogTestSubtitle("HVVIx: Verification of Busy trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_HVVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_BUSY;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.write(RLY, 0x00aa);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Busy", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Busy", 0x80); //GPIO2

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool ErrorValidation(int InsSlot)
{
	tester->DLogTestSubtitle("HVVIx: Verification of Error trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_HVVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_ERROR;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.read(RLY);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Error", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Error", 0x8); //GPIO1

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}


trumped_result HvvixDutIoTest(int InstSlot)
{
	bool passFlag = true;
	int channels = 8;
	
	tester->DLogTestTitle("HvVi DUT IO Test");
	  if (!isFingerBoardOK(InstSlot, "LTXC_PHX_FINGER_HVVIX"))
	  {
//		  tester->DLogTestMessage(1,  "  Skipping HVVIx DUT IO Test");
		  tester->DLogFailMessage(InstSlot,0,0, "Fingerboard Compatibility", " Failed");
		  return Skipped_result;
	  }

	passFlag &= DelayValidation(InstSlot);
	passFlag &= BusyValidation(InstSlot);
	passFlag &= ErrorValidation(InstSlot);

	hvvi->BoardInit(InstSlot);
	hvvi->WaitWithSlotWrite(1000 * 10, InstSlot);
    
	for (int i = 1 ; i <= channels ; i++)
	{
	  passFlag &= HVVIX_SmartMatrix_Test(InstSlot, i);
	}
	
	hvvi->BoardInit(InstSlot);
	return passFlag ? Pass_result : Fail_result;
}
