//******************************************************************************
//
//  Module : SyncBusTest.cxx
//  Purpose: Source file for SyncBusTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110621 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

void loadSyncBusTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if (!g_sysPhx)
	{
		if(tester->GParmExists("EndChannel"))
			EndChannel = tester->GetGParmInt("EndChannel");
	}
	else
	{
		if(tester->GParmExists("EndChannel_QFVIx"))
			EndChannel = tester->GetGParmInt("EndChannel_QFVIx");
		else
			EndChannel = EndChannel_QFVIx;
	}
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
}

#define TESTID(point, syncMode) \
	(100000*(syncMode) + 2000*(point))

//------------------------------------------------------------------------------
CCV_STATE SyncBusTest( UINT slot )
{
  loadSyncBusTestParams();
    int channel;
    int i, j;
    int samples;
    double vmax;
    double forceV;
    double results[64];

    double GuardBand;
    double GuardBandChecker = 0.5; //50%
    double GuardBandCal = 0.04166667;
    double tolerance;

    int m_time = 10;

    double measureV = 0.0;
    char msg[256];

	int testID;
	bool overall_result = true;

    /* Get the OP variables */
    Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Sync_Bus_Test");

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  g_sync->syncBusInit(slot);

  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	if(g_sysPhx)
	{
		PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x3000000);
		PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0xaaaaaaaa);
	}
  if(!g_sysPhx)
  {
	  // Connect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

        if (RESET_PUSHED())
            break;

        if(!g_sysPhx)
        {
        	// Connect Channel LF to GND
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
        }

        // Set Band Width (BW) and Cap Compensation (CC) gain
        qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        /* Set Rails to +/-25V */
        qfvi-> SetPowerRails(slot, channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi-> WaitForRailsReady(slot, channel);

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

        //------Test Vrange  at Zero Voltage -------
        vmax = VrngeMax[QFVI_VRNGE_25V]; // 25V range
        forceV = 0.0;

        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
            qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
        }
        else
            measureV = forceV;

        snprintf(msg, sizeof(msg), "Force V Measure V %3.1f VRange", vmax);
		testID = TESTID(0/*point*/, 0/*syncmode*/);
		tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(testID, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);

        for (i = 1, forceV = 2.0 ; i <= 8 ; i++, forceV = forceV + 2.0)
        {
            if (RESET_PUSHED())
              break;

            //qfvi-> SetPowerRails(slot, channel, (forceV + (10.0)), (-forceV + (-10.0)));

            qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * 3, slot);

            qfvi-> MeasureSetup(slot, channel, QFVI_ASYNC_TRIGGER, 1, 5.04e-6,( SYNCBUS_LINE)(i-1), TRUE);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

            // Pulse appropriate CPU Trigger Register Bit
            //tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));
            if (!g_sysPhx)
            	g_sync->syncBusCPUTrigger(slot, (SYNCBUS_LINE) (i-1));
            else
            	PhxXAdapterUtils::generateEvant(slot,(0x1 << (i-1)));

            StiIDriver::WaitWithSlotWrite(100, slot);

            if (EVt_CONNECTED_TO_TESTER)
            {
                qfvi->ReadMeasured( slot, channel, &measureV, 1);
            }
            else
                measureV = forceV;

            snprintf(msg, sizeof(msg), "SyncBus Mode2 Async trigger SyncBus Line %d", i);
			testID = TESTID(i/*point*/, 2/*syncmode*/);
			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureV,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, channel);

			qfvi-> GateOff(slot, channel);

        } // end for (i = 1; i <= 8)

        for (i = 1, forceV = 1.0 ; i <= 8 ; i++, forceV = forceV + 2.0)
        {
            if (RESET_PUSHED())
              break;

            //qfvi-> SetPowerRails(slot, channel, (-forceV + (-10.0)), (forceV + (10.0)));

            qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * 3, slot);

            samples = 5;
            qfvi->MeasureSetup(slot, channel, QFVI_SYNC, samples, 5.04e-6,(SYNCBUS_LINE)(i-1),TRUE);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

            // Pulse appropriate CPU Trigger Register Bit
            for (j = 1 ; j <= samples ; j++) 
            {
                //tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));
                if (!g_sysPhx)
                	g_sync->syncBusCPUTrigger(slot, (SYNCBUS_LINE) (i-1));
                else
                	PhxXAdapterUtils::generateEvant(slot,(0x1 << (i-1)));

                StiIDriver::WaitWithSlotWrite(100, slot);
            }

            qfvi->ReadMeasured( slot, channel, results, samples);

            if (EVt_CONNECTED_TO_TESTER)
            {
                qfvi->ReadMeasured( slot, channel, results, 1);
            }
            else
                results[0] = forceV;

            snprintf(msg, sizeof(msg), "SyncBus Mode3 Sync trigger SyncBus Line %d", i);
			testID = TESTID(i/*point*/, 3/*syncmode*/);
			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, results[0],
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, channel);

			qfvi-> GateOff(slot, channel);

        } // end for (i = 1; i <= 8)

        qfvi-> SetVoltage(slot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        if(!g_sysPhx)
        {
        	// Disconnect Channel LF to GND
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
        }


        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);


  }//channel

  if(!g_sysPhx)
  {
	  // Disconnect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

	if(g_sysPhx)
	{
		PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x2000000);
		PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0x88888888);
	}

	// Initialize board
  qfvi-> BoardInit(slot);
  g_sync->syncBusInit(slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // SyncBusTest(UINT Slot)*/

