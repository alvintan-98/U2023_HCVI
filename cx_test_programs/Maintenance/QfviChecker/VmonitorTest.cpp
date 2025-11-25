//******************************************************************************
//
//  Module : VmonitorTest.cxx
//  Purpose: Source file for VmonitorTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110428 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

#define TESTID(isUp, range, isNegative, isBit) \
  (200000*(range) + 50000*(isUp) + 20000*(isNegative) + 2000 *(isBit))

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
static UINT g_pmuChan1 = VI_CHAN1;

//File global variables initialization
void loadVmonitorTestParams()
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
//------------------------------------------------------------------------------
CCV_STATE VmonitorTest( UINT slot )
{
  loadVmonitorTestParams();
  int channel;
  int vrange;
  double vmax;
  double forceV;
  double vrail_pos;
  double vrail_neg;
  double vrail_array[10];

  double vrailmeas;
  double vrail;
  double vrailP,vrailN;
  double vrail_err;
  double vrail_mod;

  double vmonitorHighLim;
  double vmonitorLowLim;

  double rail_overhead;
  double rail_overhead_bipolar = 15.0; //set a default
  double rail_overhead_unipolar = 17.0; //set a default

  int vrailMode;
  int rail_adj_attempts = 0;
  int maxAttemps = 0;

  //double GuardBand;
  //double GuardBandChecker = 0.5; //50%
  //double GuardBandCal = 0.04166667;

  int setup_time = 15;

  char msg[256];
  char vmonitor_bit[] = "V0_MONITOR";
  STEPREG wdata;
  STEPREG rdata, addr;


  bool overall_result = true;
  int testID;

  /*********************************************************************************/
  /* This test will force a current of 202mA on the 500mA range and set all the    */
  /* comparator bit in the Vmonitor hardware. The Vmomitor bits are read from the  */
  /* channel's CPLD register 0x01D QFVI_Monitor.                                   */
  /*                                                                               */
  /*  Vmonitor is bits 0 thru 3, where:                          0x01D reg set to  */
  /*                               I_MONITOR_500MA is bit 4                        */
  /*                               I1_MONITOR is bit 5                             */
  /*                               I2_MONITOR is bit 6                             */
  /*                               I3_MONITOR is bit 7                             */
  /*                               I4_MONITOR is bit 8                             */
  /*                               V1_MONITOR is bit 0                 0x00e1      */
  /*                               V2_MONITOR is bit 1                 0x00e3      */
  /*                               V3_MONITOR is bit 2                 0x00e7      */
  /*                               V4_MONITOR is bit 3                 0x00ef      */
  /*  This test ramps the rails  which causes the Vmonitor bits to be set in the   */
  /*  CPLD register 0x01D QFVI_Monitor register, where Vmonitor bits are bits 0-3  */
  /*  of the register. The Imonitor bits are set to 0x00e0 due to the current set  */
  /*  at 202mA on the 500mA range.                                                 */
  /*********************************************************************************/

  /* Get the OP variables */
  Get_OptoolModVars(); 

  tester->DLogTestTitle("qfvi_ck: Vmonitor_Test");

  UINT sbaSlot = SbaSlotForCageSlot(slot);
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  //GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  StiSba *sba = NULL;
  if (!g_sysPhx)
  {
	  sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
	  // Initialize SBA board
	  sba->BoardInit(sbaSlot);
  }

  // Initialize board
  qfvi-> BoardInit(slot);
  qfvi-> UseCalibrationBus(slot);  
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  //***************************************************
  //*  Determine Rail Overhead in Bi-polar mode
  //***************************************************
  vrail_pos = 10.0;
  vrail_neg = -10.0;

  qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
  qfvi -> WaitForRailsReady(slot, 1);

  /* Read the RAIL Voltage */
  vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_POS);
  vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_NEG);
  vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, 1);
  rail_overhead_bipolar = vrailP - vrail_pos;
  //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
  //printf(" Bi-Polar Rail overhead = %f  \n", rail_overhead_bipolar);

  //***************************************************
  //*  Determine Rail Overhead in Uni-polar mode
  //***************************************************
  vrail_pos = 30.0;
  vrail_neg = 0.0;

  qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
  qfvi -> WaitForRailsReady(slot, 1);

  /* Read the RAIL Voltage */
  vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_POS);
  vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_NEG);
  vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, 1);
  rail_overhead_unipolar = (vrailP + vrailN) - vrail_pos;
  //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
  //printf(" Uni-Polar Rail overhead = %f  \n", rail_overhead_unipolar);

  // Set rails to bipolar mode
  vrail_pos = 10.0;
  vrail_neg = -10.0;
  qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
  qfvi -> WaitForRailsReady(slot, 1);

  //*****************************************************************************************
  //*  Setup Start and stop point for each of the Vmonitor comparitor Bits
  //*****************************************************************************************
  vrail_array[0]= (15.0 - rail_overhead_bipolar);   // V1_Monitor Start, set to bipolar mode
  vrail_array[1]= (14.0 - rail_overhead_bipolar);   // V1_Monitor Stop, set to bipolar mode
  vrail_array[2]= (13.7 - rail_overhead_bipolar);   // V2_Monitor Start, set to bipolar mode
  vrail_array[3]= (20.0 - rail_overhead_bipolar);   // V2_Monitor Stop, set to bipolar mode
  vrail_array[4]= (19.3 - rail_overhead_unipolar);  // V3_Monitor Start, set to unipolar mode
  vrail_array[5]= (26.0 - rail_overhead_unipolar);  // V3_Monitor Stop, set to unipolar mode
  vrail_array[6]= (30.0 - rail_overhead_unipolar);  // V4_Monitor Start, set to unipolar mode
  vrail_array[7]= (37.5 - rail_overhead_unipolar);  // V4_Monitor Stop, set to unipolar mode

  /* Connect Qfvi channel to Ground and HF to LF via the SBA CalBus*/
  if (g_sysPhx)
  {
	  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot,
			  true,  // force_hi,
			  false, // sense_hi,
			  true,  // force_low,
			  false, // sense_low,
			  false  // guard_hi
	  );
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
	  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	  /* Connect the QFVI to the CAL bus and LF to GND*/
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  /* In order to test the VMonitor hardware, must set Bit 10 of the CPLD QFVI_CSR2 Register */
  qfvi->WriteRegister (slot, QFVI_CSR2_1, 0x0c00);
  qfvi->WriteRegister (slot, QFVI_CSR2_2, 0x0c00);
  qfvi->WriteRegister (slot, QFVI_CSR2_3, 0x0c00);
  qfvi->WriteRegister (slot, QFVI_CSR2_4, 0x0c00);
  if (g_sysPhx)
  {
	  qfvi->WriteRegister (slot, QFVI_CSR2_5, 0x0c00);
	  qfvi->WriteRegister (slot, QFVI_CSR2_6, 0x0c00);
	  qfvi->WriteRegister (slot, QFVI_CSR2_7, 0x0c00);
	  qfvi->WriteRegister (slot, QFVI_CSR2_8, 0x0c00);
  }

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {
        if (RESET_PUSHED())
          break;

        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        // Set Band Width (BW) and Cap Compensation (CC) gain
        qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 100.0e-3, -100.0e-3, (IrngeMax[QFVI_IRNGE_500MA]));
        qfvi-> SetVClamps(slot, channel, 2.0, -2.0, (VrngeMax[QFVI_VRNGE_25V]));


        //------Test Positive Voltages -------
        for (vrange = 2 ; vrange <=  6; vrange = vrange + 2)
          {
            // Due to the Positve rail not being able to go below 15V in Bi-polar mode
            // we are not able to trip this bit's comparator hysteresis (V1_MONITOR_CHX).
            // This bit is tested in the negative rail. Thus the vrange starts at 2 instead of 0
                double vmonitorRailMode = ((vrange > 3) ? rail_overhead_unipolar : rail_overhead_bipolar);
                vmonitorHighLim = vrail_array[vrange+1] + vmonitorRailMode;
                vmonitorLowLim = vrail_array[vrange] + vmonitorRailMode;
                maxAttemps = (vmonitorHighLim - vmonitorLowLim)*15;

                vmax = VrngeMax[QFVI_VRNGE_60V]; 

                forceV = vrail_array[vrange];

                if (forceV < 0.0)
                    forceV = 0.0;
                

                if (vrange > 3) //Put Power supply in Unipolar mode
                    {
                        vrail_pos = 30.0;
                        vrail_neg = 0.0;
                        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
						qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                        qfvi -> WaitForRailsReady(slot, channel);
                }
                else //Put Power supply in Bipolar mode
                    {
                        vrail_pos = 0.0;
                        vrail_neg = 0.0;
                        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
						qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                        qfvi -> WaitForRailsReady(slot, channel);
                    }

                //Set The Rail Supples
                vrail_pos = forceV;
                vrail_neg = 0.0;

                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                qfvi -> WaitForRailsReady(slot, channel);

                /* Read the RAIL Voltage */
                vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                if (vrailMode == 0) // Bipolar Mode +/- 35V
                    {
                        vrail = vrailP;
                        rail_overhead = rail_overhead_bipolar;
                    }
                else if (vrailMode == 2) // Unipolar Mode +70V/-10V
                    {
                        vrail = vrailP + vrailN;
                        rail_overhead = rail_overhead_unipolar;
                    }
                else 
                    {
                        snprintf(msg, sizeof(msg), "Rail set to in correct mode Rail Mode %d \n", vrailMode);

                        overall_result &= tester->DLog(0, msg, float(vrailMode),
                                                       0.0, 0.0, U_NULL, "", slot, channel);
                        //TODO, ask to use DLogFailMessage
                    }


                //printf("**********ForceV  %f  VRAIL %f   POS rail %f  NEG rail %f -----------------\n",forceV, vrail, vrailP, vrailN);

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, vmax);
                qfvi-> SetCurrent(slot, channel, 202.2e-3, (IrngeMax[QFVI_IRNGE_500MA]), QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                     {
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                     }
                else
                         vrailmeas = vrail;


                /* Adjust the Rail to be closer to the Rail programmed value*/
                vrail_err = vrail - vrailmeas;
                rail_adj_attempts = 0;

                vrail_mod = vrail_pos;
                while ((vrail_mod > 0.0) && (rail_adj_attempts < 30) && ((vrail_err > 0.1) || (vrail_err < -0.1))) 
                        {
                            if (vrail_err > 0.1) 
                                vrail_mod = vrail_mod + 0.1;

                            if (vrail_err < -0.1) 
                                vrail_mod = vrail_mod -0.1;

                            qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_mod);
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            vrail_err = vrail - vrailmeas;
                            rail_adj_attempts++;
                            //printf(" Adjust Rail: Verr %f Vmeas %f Vrail_Mod %f attemps %d vrange %d\n", vrail_err, vrailmeas, vrail_mod, rail_adj_attempts, vrange);
                        }

                /* Test Rising Edge Hysteresis */
                if (vrange == 6)
                    {
                        wdata = 0x00ef;
                        vmonitor_bit[1] = '4';
                    }
                else if (vrange == 4)
                    {
                        wdata = 0x00e7;
                        vmonitor_bit[1] = '3';
                    }
                else if (vrange == 2)
                    {
                        wdata = 0x00e3;
                        vmonitor_bit[1] = '2';
                    }
                else if (vrange == 0)
                    {
                    // Due to the Positve rail not being able to go below 15V in Bi-polar mode
                    // we are not able to trip this bit's comparator hysteresis (V1_MONITOR_CHX)                  
                        wdata = 0x00e1;
                        vmonitor_bit[1] = '1';
                    }
 
                switch (channel) 
                        {
                            case 1:
                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
                                    addr = QFVI_MONITOR_1;

                                    break;
                            case 2:
                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
                                    addr = QFVI_MONITOR_2;

                                    break;
                            case 3:
                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
                                    addr = QFVI_MONITOR_3;

                                    break;
                            case 4:
                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
                                    addr = QFVI_MONITOR_4;

                                    break;
                            case 5:
                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
                                    addr = QFVI_MONITOR_5;

                                    break;
                            case 6:
                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
                                    addr = QFVI_MONITOR_6;

                                    break;
                            case 7:
                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
                                    addr = QFVI_MONITOR_7;

                                    break;
                            case 8:
                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
                                    addr = QFVI_MONITOR_8;

                                    break;
                        }

                rdata =0x0000;
                rail_adj_attempts = 0;
                while ((vrailmeas <=  (vrail_array[vrange + 1] + rail_overhead)) && (rdata != wdata) && (rail_adj_attempts < maxAttemps)) 
                        {
                            if (RESET_PUSHED())
                                break;

                            /* Need to do 2 reads to CPLD Registers */
                            qfvi->ReadRegister (slot, addr, &rdata);
                            qfvi->ReadRegister (slot, addr, &rdata);

                            qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_mod); 
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            //printf("Up Hys: Vmeas %f Vrail_mod %f Vrail_Pos %f Start TP %f Stop TP %f rdata 0x%04x  wdata 0x%04x\n", vrailmeas, vrail_mod, vrail_pos, vrail_array[vrange] + 9.0, vrail_array[vrange + 1] + 9.0, rdata, wdata);

                            /* Read the RAIL Voltage */
                            vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                            vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                            vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                            //printf("Up Hys: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                            vrail_mod = vrail_mod + 0.1; // increment rail by 100mV
                            rail_adj_attempts++;

                        }


                snprintf(msg, sizeof(msg), "%s Positive polarity Up Hysteresis", vmonitor_bit);
                testID = TESTID(1, vrange, 0, 1);

                overall_result &= tester->DLog(testID, msg, rdata, wdata | 0x00e0, wdata | 0x00e0, U_HEX32, "", slot, channel);
/* SPR160898 */
//                switch (channel) 
//                        {
//                            case 1:
//                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_1, wdata | 0x00e0, testID);
//                                    break;
//                            case 2:
//                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_2, wdata | 0x00e0, testID);
//                                    break;
//                            case 3:
//                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_3, wdata | 0x00e0, testID);
//                                    break;
//                            case 4:
//                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_4, wdata | 0x00e0, testID);
//                                    break;
//                            case 5:
//                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_5, wdata | 0x00e0, testID);
//                                    break;
//                            case 6:
//                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_6, wdata | 0x00e0, testID);
//                                    break;
//                            case 7:
//                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_7, wdata | 0x00e0, testID);
//                                    break;
//                            case 8:
//                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_8, wdata | 0x00e0, testID);
//                                    break;
//                        }

                snprintf(msg, sizeof(msg), "%s Positive polarity Up Hysteresis", vmonitor_bit);
                testID = TESTID(1/*Up*/, vrange+1, 0 /*isNegative*/, 0);
                //Logger2.setTarget(vmonitor_hys_rise);
                //tolerance = Get_FvmvTolerance(vmonitor_hys_rise, vmax, GuardBand);
                //Logger2.setLower(vmonitor_hys_rise - tolerance);
                //Logger2.setUpper(vmonitor_hys_rise + tolerance);
                overall_result &= tester->DLog(testID, msg, vrailmeas,
                                               vmonitorLowLim,
                                               vmonitorHighLim,
                                               U_V, "", slot, channel);

                /* Test Falling Edge Hysteresis */
                if (vrange == 6)
                    {
                        wdata = 0x00e7;
                        vmonitor_bit[1] = '4';
                    }
                else if (vrange == 4)
                    {
                        wdata = 0x00e3;
                        vmonitor_bit[1] = '3';
                    }
                else if (vrange == 2)
                    {
                        wdata = 0x00e1;
                        vmonitor_bit[1] = '2';
                    }
                else if (vrange == 0)
                    {
                        // Due to the Positve rail not being able to go below 15V in Bi-polar mode
                        // we are not able to trip this bit's comparator hysteresis (V1_MONITOR_CHX)                  
                        wdata = 0x00e0;  // wdata = 0x00e0;   
                        vmonitor_bit[1] = '1';
                    }

                vrail_mod = vrail_mod + 0.1; // increment rail by 100mV

                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_mod); 
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                qfvi -> WaitForRailsReady(slot, channel);
                vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);

                rdata =0x0000;
                rail_adj_attempts = 0;
                while ((vrailmeas >=  (vrail_array[vrange] + rail_overhead)) && (rdata != wdata) && (rail_adj_attempts < maxAttemps)) 
                        {
                            if (RESET_PUSHED())
                                break;

                            /* Need to do 2 reads to CPLD Registers */
                            qfvi->ReadRegister (slot, addr, &rdata);
                            qfvi->ReadRegister (slot, addr, &rdata);

                            qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_mod); 
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            //printf("Down Hys: Vmeas %f Vrail_mod %f Start TP %f Stop TP %f rdata 0x%04x  wdata 0x%04x\n", vrailmeas, vrail_mod, vrail_array[vrange] + 9.0, vrail_array[vrange + 1] + 9.0, rdata, wdata);

                            /* Read the RAIL Voltage */
                            vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                            vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                            vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                            //printf("Down Hys: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                            vrail_mod = vrail_mod - 0.1; // increment rail by 100mV
                            rail_adj_attempts++;

                        }


                snprintf(msg, sizeof(msg), "%s Positive polarity Down Hysteresis", vmonitor_bit);
                testID = TESTID(0, vrange, 0, 1);

                overall_result &= tester->DLog(testID, msg, rdata, wdata | 0x00e0, wdata | 0x00e0, U_HEX32, "", slot, channel);
/* SPR160898 */
//                switch (channel) 
//                        {
//                            case 1:
//                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_1, wdata | 0x00e0, testID);
//                                    break;
//                            case 2:
//                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_2, wdata | 0x00e0, testID);
//                                    break;
//                            case 3:
//                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_3, wdata | 0x00e0, testID);
//                                    break;
//                            case 4:
//                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_4, wdata | 0x00e0, testID);
//                                    break;
//                            case 5:
//                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_5, wdata | 0x00e0, testID);
//                                    break;
//                            case 6:
//                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_6, wdata | 0x00e0, testID);
//                                    break;
//                            case 7:
//                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_7, wdata | 0x00e0, testID);
//                                    break;
//                            case 8:
//                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_8, wdata | 0x00e0, testID);
//                                    break;
//                        }

                snprintf(msg, sizeof(msg), "%s Positive polarity Down Hysteresis", vmonitor_bit);
                testID = TESTID(0/*Down*/, vrange+1, 0 /*isNegative*/, 0);
                //Logger2.setTarget(vmonitor_hys_fall);
                //tolerance = Get_FvmvTolerance(vmonitor_hys_fall, vmax, GuardBand);
                //Logger2.setLower(vmonitor_hys_fall - tolerance);
                //Logger2.setUpper(vmonitor_hys_fall + tolerance);
                overall_result &= tester->DLog(testID, msg, vrailmeas,
                                               vmonitorLowLim,
                                               vmonitorHighLim,
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);


          }//vranges


        /* Force QFVI RAIL Supply into Balance Mode */
        qfvi-> SetPowerRails(slot, channel, -12.0, 12.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        //------Test Negative Voltages -------
        for (vrange = 2 ; vrange <=  6; vrange = vrange + 2)
          {
                double vmonitorRailMode = ((vrange > 3) ? rail_overhead_unipolar : rail_overhead_bipolar);
                vmonitorHighLim = -(vrail_array[vrange] + vmonitorRailMode);
                vmonitorLowLim = -(vrail_array[vrange+1] + vmonitorRailMode);
                maxAttemps = (vmonitorHighLim - vmonitorLowLim)*15;

                vmax = VrngeMax[QFVI_VRNGE_60V]; 

                forceV = -1.0 * vrail_array[vrange];

                if (forceV > 0.0)
                    forceV = 0.0;

                if (vrange >3) //Put Power supply in Unipolar mode
                    {
                        vrail_pos = 0.0;
                        vrail_neg = -30.0;
                        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
						qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                        qfvi -> WaitForRailsReady(slot, channel);
                }
                else //Put Power supply in Bipolar mode
                    {
                        vrail_pos = 0.0;
                        vrail_neg = -0.0;
                        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
						qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                        qfvi -> WaitForRailsReady(slot, channel);
                }

                //Set The Rail Supples
                vrail_pos = 0.0;
                vrail_neg = forceV;

                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                qfvi -> WaitForRailsReady(slot, channel);

                /* Read the RAIL Voltage */
                vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                if (vrailMode == 0) // Bipolar Mode +/- 35V
                    {
                        vrail = (-1.0)*(vrailN);
                        rail_overhead = rail_overhead_bipolar;
                    }
                else if (vrailMode == 1) // Unipolar Mode +10V/-70V 
                    {
                        vrail = (-1.0)* (vrailP + vrailN);
                        rail_overhead = rail_overhead_unipolar;
                    }
                else 
                    {
                        snprintf(msg, sizeof(msg), "Rail set to in correct mode Rail Mode %d \n", vrailMode);

                        overall_result &= tester->DLog(AUTONUM, msg, float(vrailMode),
                                                       0.0, 0.0, U_NULL, "", slot, channel);
                        //TODO, ask to use DLogFailMessage
                    }


                //printf("**********ForceV  %f  VRAIL %f   POS rail %f  NEG rail %f -----------------\n",forceV, vrail, vrailP, vrailN);

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, vmax);
                qfvi-> SetCurrent(slot, channel, -202.2e-3, (IrngeMax[QFVI_IRNGE_500MA]), QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                     {
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                     }
                else
                         vrailmeas = vrail;


                /* Adjust the Rail to be closer to the Rail programmed value*/
                vrail_err = vrail - vrailmeas;
                rail_adj_attempts = 0;

                vrail_mod = vrail_neg;
                while ((vrail_mod < 0.0) && (rail_adj_attempts < 30) && ((vrail_err > 0.1) || (vrail_err < -0.1))) 
                        {
                            if (vrail_err > 0.1) 
                                vrail_mod = vrail_mod + 0.1;

                            if (vrail_err < -0.1) 
                                vrail_mod = vrail_mod -0.1;

                            qfvi-> SetPowerRails(slot, channel, vrail_mod, vrail_pos);
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            vrail_err = vrail - vrailmeas;
                            rail_adj_attempts++;
                            //printf(" Adjust Rail: Verr %f Vmeas %f Vrail_Mod %f attemps %d vrange %d\n", vrail_err, vrailmeas, vrail_mod, rail_adj_attempts, vrange);
                        }

                /* Test Rising Edge Hysteresis */
                if (vrange == 6)
                    {
                        wdata = 0x00ef;
                        vmonitor_bit[1] = '4';
                    }
                else if (vrange == 4)
                    {
                        wdata = 0x00e7;
                        vmonitor_bit[1] = '3';
                    }
                else if (vrange == 2)
                    {
                        wdata = 0x00e3;
                        vmonitor_bit[1] = '2';
                    }
                else if (vrange == 0)
                    {
                        wdata = 0x00e1;
                        vmonitor_bit[1] = '1';
                    }
 
                switch (channel) 
                        {
                            case 1:
                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
                                    addr = QFVI_MONITOR_1;

                                    break;
                            case 2:
                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
                                    addr = QFVI_MONITOR_2;

                                    break;
                            case 3:
                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
                                    addr = QFVI_MONITOR_3;

                                    break;
                            case 4:
                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
                                    addr = QFVI_MONITOR_4;

                                    break;
                            case 5:
                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
                                    addr = QFVI_MONITOR_5;

                                    break;
                            case 6:
                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
                                    addr = QFVI_MONITOR_6;

                                    break;
                            case 7:
                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
                                    addr = QFVI_MONITOR_7;

                                    break;
                            case 8:
                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
                                    addr = QFVI_MONITOR_8;

                                    break;
                        }

                rdata =0x0000;
                rail_adj_attempts = 0;
                while ((vrailmeas >=  (-vrail_array[vrange + 1] - rail_overhead)) && (rdata != wdata) && (rail_adj_attempts < maxAttemps)) 
                        {
                            if (RESET_PUSHED())
                                break;

                            /* Need to do 2 reads to CPLD Registers */
                            qfvi->ReadRegister (slot, addr, &rdata);
                            qfvi->ReadRegister (slot, addr, &rdata);

                            qfvi-> SetPowerRails(slot, channel, vrail_mod, vrail_pos); 
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            //printf("Up Hys: Vmeas %f Vrail_mod %f Vrail_Pos %f Start TP %f Stop TP %f rdata 0x%04x  wdata 0x%04x\n", vrailmeas, vrail_mod, vrail_pos, vrail_array[vrange] + 9.0, vrail_array[vrange + 1] + 9.0, rdata, wdata);

                            /* Read the RAIL Voltage */
                            vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                            vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                            vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                            //printf("Up Hys: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                            vrail_mod = vrail_mod - 0.1; // increment rail by 100mV
                            rail_adj_attempts++;

                        }


                snprintf(msg, sizeof(msg), "%s Negative polarity Up Hysteresis", vmonitor_bit);
                testID = TESTID(1, vrange, 1, 1);

                overall_result &= tester->DLog(testID, msg, rdata, wdata | 0x00e0, wdata | 0x00e0, U_HEX32, "", slot, channel);
/* SPR160898 */
//                switch (channel) 
//                        {
//                            case 1:
//                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_1, wdata | 0x00e0, testID);
//                                    break;
//                            case 2:
//                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_2, wdata | 0x00e0, testID);
//                                    break;
//                            case 3:
//                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_3, wdata | 0x00e0, testID);
//                                    break;
//                            case 4:
//                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_4, wdata | 0x00e0, testID);
//                                    break;
//                            case 5:
//                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_5, wdata | 0x00e0, testID);
//                                    break;
//                            case 6:
//                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_6, wdata | 0x00e0, testID);
//                                    break;
//                            case 7:
//                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_7, wdata | 0x00e0, testID);
//                                    break;
//                            case 8:
//                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
//                                    CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_8, wdata | 0x00e0, testID);
//                                    break;
//                        }

                snprintf(msg, sizeof(msg), "%s Negative polarity Up Hysteresis", vmonitor_bit);
                testID = TESTID(1/*Up*/, vrange+1, 1 /*isNegative*/, 0);
                //Logger2.setTarget(vmonitor_hys_rise);
                //tolerance = Get_FvmvTolerance(vmonitor_hys_rise, vmax, GuardBand);
                //Logger2.setLower(vmonitor_hys_rise - tolerance);
                //Logger2.setUpper(vmonitor_hys_rise + tolerance);
                overall_result &= tester->DLog(testID, msg, vrailmeas,
                                               vmonitorLowLim,
                                               vmonitorHighLim,
                                               U_V, "", slot, channel);

                /* Test Falling Edge Hysteresis */
                if (vrange == 6)
                    {
                        wdata = 0x00e7;
                        vmonitor_bit[1] = '4';
                    }
                else if (vrange == 4)
                    {
                        wdata = 0x00e3;
                        vmonitor_bit[1] = '3';
                    }
                else if (vrange == 2)
                    {
                        wdata = 0x00e1;
                        vmonitor_bit[1] = '2';
                    }
                else if (vrange == 0)
                    {
                        wdata = 0x00e0;
                        vmonitor_bit[1] = '1';
                    }

                vrail_mod = vrail_mod - 0.1; // increment rail by 100mV

                qfvi-> SetPowerRails(slot, channel, vrail_mod, vrail_pos); 
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                qfvi -> WaitForRailsReady(slot, channel);
                vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);

                rdata =0x0000;
                rail_adj_attempts = 0;
                while ((vrailmeas <=  (-vrail_array[vrange] - rail_overhead)) && (rdata != wdata) && (rail_adj_attempts < maxAttemps)) 
                        {
                            if (RESET_PUSHED())
                                break;

                            /* Need to do 2 reads to CPLD Registers */
                            qfvi->ReadRegister (slot, addr, &rdata);
                            qfvi->ReadRegister (slot, addr, &rdata);

                            qfvi-> SetPowerRails(slot, channel, vrail_mod, vrail_pos); 
                            qfvi -> WaitForRailsReady(slot, channel);
                            vrailmeas = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                            //printf("Down Hys: Vmeas %f Vrail_mod %f Start TP %f Stop TP %f rdata 0x%04x  wdata 0x%04x\n", vrailmeas, vrail_mod, vrail_array[vrange] + 9.0, vrail_array[vrange + 1] + 9.0, rdata, wdata);

                            /* Read the RAIL Voltage */
                            vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                            vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                            vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
                            //printf("Down Hys: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);

                            vrail_mod = vrail_mod + 0.1; // increment rail by 100mV
                            rail_adj_attempts++;

                        }


                snprintf(msg, sizeof(msg), "%s Negative polarity Down Hysteresis", vmonitor_bit);
                testID = TESTID(0, vrange, 1, 1);

                overall_result &= tester->DLog(testID, msg, rdata, wdata | 0x00e0, wdata | 0x00e0, U_HEX32, "", slot, channel);
/* SPR160898 */
//                switch (channel) 
//                        {
//                            case 1:
//                                    /* QFVI_MONITOR_1 Register, Address 0x001D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_1, wdata | 0x00e0, testID);
//                                    break;
//                            case 2:
//                                    /* QFVI_MONITOR_2 Register, Address 0x002D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_2, wdata | 0x00e0, testID);
//                                    break;
//                            case 3:
//                                    /* QFVI_MONITOR_3 Register, Address 0x003D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_3, wdata | 0x00e0, testID);
//                                    break;
//                            case 4:
//                                    /* QFVI_MONITOR_4 Register, Address 0x004D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_4, wdata | 0x00e0, testID);
//                                    break;
//                            case 5:
//                                    /* QFVI_MONITOR_5 Register, Address 0x011D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_5, wdata | 0x00e0, testID);
//                                    break;
//                            case 6:
//                                    /* QFVI_MONITOR_6 Register, Address 0x012D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_6, wdata | 0x00e0, testID);
//                                    break;
//                            case 7:
//                                    /* QFVI_MONITOR_7 Register, Address 0x013D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_7, wdata | 0x00e0, testID);
//                                    break;
//                            case 8:
//                                    /* QFVI_MONITOR_8 Register, Address 0x014D */
//                                        CpldReadRegTest (slot, channel, msg, QFVI_MONITOR_8, wdata | 0x00e0, testID);
//                                    break;
//                        }

                snprintf(msg, sizeof(msg), "%s Negative polarity Down Hysteresis", vmonitor_bit);
                testID = TESTID(0/*Down*/, vrange+1, 1 /*isNegative*/, 0);
                //Logger2.setTarget(vmonitor_hys_fall);
                //tolerance = Get_FvmvTolerance(vmonitor_hys_fall, vmax, GuardBand);
                //Logger2.setLower(vmonitor_hys_fall - tolerance);
                //Logger2.setUpper(vmonitor_hys_fall + tolerance);
                overall_result &= tester->DLog(testID, msg, vrailmeas,
                                               vmonitorLowLim,
                                               vmonitorHighLim,
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);

          }//vranges


		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
          qfvi -> WaitForRailsReady(slot, channel);

    }//channel

  /* In order to test the VMonitor hardware, must set Bit 10 of the CPLD QFVI_CSR2 Register */
  qfvi->WriteRegister (slot, QFVI_CSR2_1, 0x0800);
  qfvi->WriteRegister (slot, QFVI_CSR2_2, 0x0800);
  qfvi->WriteRegister (slot, QFVI_CSR2_3, 0x0800);
  qfvi->WriteRegister (slot, QFVI_CSR2_4, 0x0800);


  /* disconnect the Calbus. */
  if (g_sysPhx)
  {
	  qfvi->WriteRegister (slot, QFVI_CSR2_5, 0x0800);
	  qfvi->WriteRegister (slot, QFVI_CSR2_6, 0x0800);
	  qfvi->WriteRegister (slot, QFVI_CSR2_7, 0x0800);
	  qfvi->WriteRegister (slot, QFVI_CSR2_8, 0x0800);

	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23 
  }
  else
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
  }
  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
    qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

    // Initialize SBA board
    if (!g_sysPhx)
  	  sba->BoardInit(sbaSlot);

    return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // VmonitorTest(Slot)*/

