//******************************************************************************
//
//  Module : ForceCurrentMeasCurrentOVI.cxx
//  Purpose: Source file for ForceCurrentMeasCurrentOVI
//
//  Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCkGlobal.h"
#include "QfviCk.h"

#include "DcvPmu.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  NumberPoints = 1;
static int  GuardBand = 0;
static bool Enable_ForceI_MeasureI_OVI_Test = true;

void loadForceCurrentMeasCurrentOVIParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
	if(tester->GParmExists("Enable_ForceI_MeasureI_OVI_Test")){
		Enable_ForceI_MeasureI_OVI_Test = tester->GetGParmBool("Enable_ForceI_MeasureI_OVI_Test");
	}
}
bool QfviForceCurrentMeasCurrentOVI(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand);

#define TESTID(point, range, isQfviMeas, isNegative) \
	(200000*(range) + 10000*(point) + 5000*(isQfviMeas) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceCurrentMeasCurrentOVI( UINT Slot )
{
	loadForceCurrentMeasCurrentOVIParams();
	bool overall_result = true;

	tester->DLogTestTitle("qfvi_ck: ForceI_MeasureI_OVI_Test");

	if (Enable_ForceI_MeasureI_OVI_Test)
	{
		overall_result = QfviForceCurrentMeasCurrentOVI(Slot, StartChannel, EndChannel, NumberPoints, GuardBand);
	}

	if (!Enable_ForceI_MeasureI_OVI_Test)
		return CCV_NOT_RUN;

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceCurrentMeasCurrentOVI(UINT Slot)*/

//---------------------------------------------------------------------
// QfviForceCurrentMeasCurrentOVI
//---------------------------------------------------------------------

bool QfviForceCurrentMeasCurrentOVI(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand)
{
//  int channel = slot * QTMU_TOTAL_INPUTS_PER_BOARD + 1;
  int channel;
  int irange;
	int irange_pmu;
  int points;
  double imax;
  double imax_ovi;
  double forceI;
  double GuardBandMax = (100.0 + (double)GuardBand) / 100.0;
  double GuardBandMin = (100.0 - (double)GuardBand) / 100.0;

  int m_time = 15;
  
  double OVImeasureI = 0.0;
  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

	UINT sbaSlot = SbaSlotForCageSlot(slot);
	UINT pmuChan1 = g_pmu->get_pmu_info()->first_channel_num;

	StiSba *sba = NULL;
	if (!g_sysPhx)
	{
		sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
		// Initialize SBA board
		sba->BoardInit(sbaSlot);
	}
	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
	qfvi-> BoardInit(slot);
	qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

	// Initialize PMU board
	g_pmu->init(slot);

	/* connect the SBA HF to LF and LF to GND via the CAL bus. */
	if (g_sysPhx)
	{
		g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
	}
	else
	{
		sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);  //K4
		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
	}

	/* connect the pmu to the CAL bus. */
	g_pmu->close_relay_cal_bus(slot, pmuChan1);


  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
      qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);
      qfvi->ConnectLocalGroundSense(slot, QFVI_RELAY_CLOSE);
		qfvi->WaitWithSlotWrite(1000 * m_time, slot);

      // Set the Rail supply voltage to +/-15V
      qfvi-> SetPowerRails(slot, channel, -15.0, 15.0);

      // Set Compensation  <---- Need to be corrected later
        qfvi-> SetCompensationParams(slot, channel, 0.0,0.0, 0.0);
        qfvi-> SetCompensation(slot, channel, 0.0);

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 100.0e-6, -100.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_60V]));


        snprintf(msg, sizeof(msg), "Force Current DVM Measure Current");
     
		for (irange = QFVI_IRNGE_5UA, irange_pmu = OVI_RANGE_5UA; irange <= QFVI_IRNGE_5A ; irange++, irange_pmu--)
         {
             imax = IrngeMax[irange];

			if (irange_pmu < OVI_RANGE_50MA){
				irange_pmu = OVI_RANGE_1A;
				imax_ovi = 1.0;// TODO: Looks like it should be 0.05, but it's contradicts to OVI_RANGE_1A, so it should be also changed to 50MA
			}else if(irange_pmu == OVI_RANGE_50MA){
				imax_ovi = 0.05;
			}else if(irange_pmu == OVI_RANGE_1A){
				imax_ovi = 1.0;
			}else{
				imax_ovi = 0.0;
			}

             //------Test Irange  at Zero Current -------
             forceI = 0.0;

             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
             qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			g_pmu->force(slot, pmuChan1, 0.0, 1.0, imax_ovi, imax_ovi, DcvPmu::ForceVoltage); 
			g_pmu->set_measure_mode_current(slot, pmuChan1, imax_ovi);
             qfvi-> GateOn(slot, channel);
			g_pmu->gate_on(slot, pmuChan1);

			qfvi->WaitWithSlotWrite(1000 * m_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
                 {
					g_pmu->measure(slot, pmuChan1, &OVImeasureI);
                    qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
             }
             else
             {
                    OVImeasureI = forceI;
                    measureI = forceI;
             }

             snprintf(msg, sizeof(msg), "Force I OVI Measure I %f IRange", imax);
			testID = TESTID(0/*points*/, irange, 0/*isQfviMeas*/, 0/*isNegative*/);
			overall_result &= tester->DLog(testID, msg, OVImeasureI,
					GuardBandMin * ((forceI - (imax * 0.01))),
					GuardBandMax * ((forceI + (imax * 0.01))),
					U_A, "", slot, channel);

             snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
			testID = TESTID(0/*points*/, irange, 1/*isQfviMeas*/, 0/*isNegative*/);
			overall_result &= tester->DLog(testID, msg, measureI,
					GuardBandMin * ((forceI - (imax * 0.01))),
					GuardBandMax * ((forceI + (imax * 0.01))),
					U_A, "", slot, channel);

			g_pmu->gate_off(slot, pmuChan1);
			qfvi-> GateOff(slot, channel);

             //------Test Positive and Negative Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                //------Test Positive Currents -------

                if (imax > 0.5) 
                {
                    forceI = (0.75 / double(NumberPoints)) * double(points);
                }
                else
                {
                    forceI = (imax / double(NumberPoints)) * double(points);
                }



                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
				g_pmu->force(slot, pmuChan1, 0.0, 1.0, imax_ovi, imax_ovi, DcvPmu::ForceVoltage); 
				g_pmu->set_measure_mode_current(slot, pmuChan1, imax_ovi);
                qfvi-> GateOn(slot, channel);
				g_pmu->gate_on(slot, pmuChan1);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);
 
                if (EVt_CONNECTED_TO_TESTER)
                    {
						g_pmu->measure(slot, pmuChan1, &OVImeasureI);
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                    OVImeasureI = forceI;
                    measureI = forceI;
                }

				g_pmu->gate_on(slot, pmuChan1);
                snprintf(msg, sizeof(msg), "Force I OVI Measure I %f IRange", imax);
				testID = TESTID(points, irange, 0/*isQfviMeas*/, 0/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, -OVImeasureI,
						GuardBandMin * (forceI * 0.90),
						GuardBandMax * (forceI * 1.10),
						U_A, "", slot, channel);

                snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
				testID = TESTID(points, irange, 1/*isQfviMeas*/, 0/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, measureI,
						GuardBandMin * (forceI * 0.90),
						GuardBandMax * (forceI * 1.10),
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);

                //------Test Negative Currents -------
                if (imax > 0.5) 
                {
                    forceI = (-0.75 / double(NumberPoints)) * double(points);
                }
                else
                {
                    forceI = (-1)*((imax / double(NumberPoints)) * double(points));
                }


                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
				g_pmu->force(slot, pmuChan1, 0.0, 1.0, imax_ovi, imax_ovi, DcvPmu::ForceVoltage); 
				g_pmu->set_measure_mode_current(slot, pmuChan1, imax_ovi);
                qfvi-> GateOn(slot, channel);
				g_pmu->gate_on(slot, pmuChan1);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
						g_pmu->measure(slot, pmuChan1, &OVImeasureI);
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                        OVImeasureI = forceI;
                        measureI = forceI;
                }

				g_pmu->gate_on(slot, pmuChan1);
                snprintf(msg, sizeof(msg), "Force I OVI Measure I %f IRange", imax);
				testID = TESTID(points, irange, 0/*isQfviMeas*/, 1/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, -OVImeasureI,
						GuardBandMin * (forceI * 1.10),
						GuardBandMax * (forceI * 0.90),
						U_A, "", slot, channel);

                snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
				testID = TESTID(points, irange, 1/*isQfviMeas*/, 1/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, measureI,
						GuardBandMin * (forceI * 1.10),
						GuardBandMax * (forceI * 0.90),
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);

            }//points

        }//iranges

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
        qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);
        qfvi->ConnectLocalGroundSense(slot, QFVI_RELAY_OPEN);
		qfvi->WaitWithSlotWrite(1000 * m_time, slot);


  }//channel
    

  /* Disconnect the ovi to the CAL bus. */
  g_pmu->open_relay_cal_bus(slot, pmuChan1);

  /* Disconnect the SBA HF to LF and LF to GND via the CAL bus. */
  if (g_sysPhx)
  {
	  g_pmu->open_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
  }
  // Initialize board
  qfvi-> BoardInit(slot);
	g_pmu->init(slot);
  sba->BoardInit(sbaSlot); 
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);   // Let Power supply rails settle

	return overall_result;
} // end QfviForceCurrentMeasCurrentOVI()


