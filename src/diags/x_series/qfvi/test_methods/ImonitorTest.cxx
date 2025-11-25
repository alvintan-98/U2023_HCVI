//******************************************************************************
//
//  Module : ImonitorTest.cxx
//  Purpose: Source file for ImonitorTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110429 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
static UINT g_pmuChan1 = VI_CHAN1;

void loadImonitorTestParams()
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

#define TESTID(point, range, isNegative) \
  (200000*(range) + 10000*(point) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ImonitorTest( UINT slot )
{
	loadImonitorTestParams();
  int channel;
  int irange;
//int points;
  double imax;
  double forceI;
  double vrail;
  double vrailP;
  //double vrailN;
  double vrail_pos;
  double vrail_neg;
  double Pvrail_prog_value;
  double Nvrail_prog_value;
  double vrailmeas_pos;
  double vrailmeas_neg;
  double vrail_err;
  double vrail_mod;
  int vrailMode;
  int rail_adj_attempts = 0;

  double imonitor;
  double imonitor_lmt1 = 0.90;
  double imonitor_lmt2 = 1.10;
  double hys_lmt1 = 50.0e-6;
  double hys_lmt2 = 150.0e-6;

  double current_array[20];
  double imonitor_array[10];
  double measureI;
  double rail_overhead_bipolar = 15.0; //set a default

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 15;

  char msg[256];
  STEPREG wdata, rdata;
  STEPREG rising_wdata[5] =
    { 0x0027, 0x0067, 0x00e7, 0x00f7, 0x01f7 };
  STEPREG falling_wdata[5] =
    { 0x0007, 0x0027, 0x0067, 0x00e7, 0x00f7 };

  STEPREG addr; // Address of monitor for this channel
  STEPREG channel_monitor[9] = { 0,
    QFVI_MONITOR_1, QFVI_MONITOR_2,
    QFVI_MONITOR_3, QFVI_MONITOR_4,
    QFVI_MONITOR_5, QFVI_MONITOR_6,
    QFVI_MONITOR_7, QFVI_MONITOR_8 };

  bool overall_result = true;
  int testID;

  current_array[0]= 0.080e-3; 
  current_array[1]= 0.450e-3; 
  current_array[2]= 0.500e-3; 
  current_array[3]= 0.975e-3; 
  current_array[4]= 1.100e-3; 
  current_array[5]= 1.800e-3; 
  current_array[6]= 2.100e-3; 
  current_array[7]= 2.800e-3; 
  current_array[8]= 2.600e-3; 
  current_array[9]= 3.400e-3; 

  imonitor_array[0]= 0.2494e-3; 
  imonitor_array[1]= 0.7490e-3; 
  imonitor_array[2]= 1.5005e-3; 
  imonitor_array[3]= 2.4960e-3; 
  imonitor_array[4]= 3.0074e-3; 


  /*********************************************************************************/
  /* This test will force a current and set all the comparator bit in the Imonitor */
  /* hardware. The Imomitor bits are read from the channel's CPLD register 0x01D   */
  /* QFVI_Monitor.                                                                 */
  /*                                                                               */
  /*  Imonitor is bits 4 thru 8, where:                          0x01D reg set to  */
  /*                               I_MONITOR_500MA is bit 4            0x00f7      */
  /*                               I1_MONITOR is bit 5                 0x0027      */
  /*                               I2_MONITOR is bit 6                 0x0067      */
  /*                               I3_MONITOR is bit 7                 0x00e7      */
  /*                               I4_MONITOR is bit 8                 0x01f7      */
  /*                               V1_MONITOR is bit 0                             */
  /*                               V2_MONITOR is bit 1                             */
  /*                               V3_MONITOR is bit 2                             */
  /*                               V4_MONITOR is bit 3                             */
  /*  This test set the rails to +/-28V which causes the Vmonitor bits to be set   */
  /*  to 0x0007, in the CPLD register 0x01D QFVI_Monitor register, where Vmonitor  */
  /*  bits are bits 0 - 3 of the register.                                         */
  /*********************************************************************************/

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Imonitor_Test");

  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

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
  //vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_NEG);
  vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, 1);
  rail_overhead_bipolar = vrailP - vrail_pos;
  //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
  //printf(" Bi-Polar Rail overhead = %f  \n", rail_overhead_bipolar);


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
	  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	  /* Connect the QFVI to the CAL bus and LF to GND*/
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  /* In order to test the IMonitor hardware, must set Bit 10 of the CPLD QFVI_CSR2 Register */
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

        addr = channel_monitor[channel];

        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        // Set the Rail supply voltage to +/-28V
        vrail = 28.0 - rail_overhead_bipolar;
        vrail_pos = vrail;
        vrail_neg = -vrail;
        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        // Set Band Width (BW) and Cap Compensation (CC) gain
        qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 10.0e-3, -10.0e-3, (IrngeMax[QFVI_IRNGE_50MA]));
        qfvi-> SetVClamps(slot, channel, vrail, -vrail, (VrngeMax[QFVI_VRNGE_25V]));


        // Adjust Rail supplies to be within 0.1V of programmed value
        /* Read the RAIL Voltage */
        Pvrail_prog_value = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
        Nvrail_prog_value = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
        vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);
        //printf("Slot %d, Chan %d, VrailP %f VrailN %f Rail Mode %d \n", slot, channel, Pvrail_prog_value, Nvrail_prog_value, vrailMode);

        if (vrailMode != 0)
        {
			overall_result &= tester->DLog(0, "Incorrect Rail Mode", vrailMode,
					0, 0, U_INT, "", slot, channel);
        }

        /* Setup and measure positive rail*/
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, 25.0);
		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
                vrailmeas_pos = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
        }
        else
              vrailmeas_pos = Pvrail_prog_value;

        /* Adjust the  Positive Rail to be closer to the Rail programmed value*/
        vrail_err = Pvrail_prog_value - vrailmeas_pos;
        rail_adj_attempts = 0;
        //printf("Verr %f Pos Rail vmeas %f  Prail set to %f attemps %d\n", vrail_err, vrailmeas_pos, Pvrail_prog_value, rail_adj_attempts);

        vrail_mod = vrail_pos;
        while ((rail_adj_attempts < 30) && ((vrail_err > 0.1) || (vrail_err < -0.1))) 
             {
                  if (vrail_err > 0.1) 
                      vrail_mod = vrail_mod + 0.1;

                  if (vrail_err < -0.1) 
                      vrail_mod = vrail_mod -0.1;

                  qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_mod);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                  qfvi -> WaitForRailsReady(slot, channel);
                  vrailmeas_pos = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                  vrail_err = Pvrail_prog_value - vrailmeas_pos;
                  rail_adj_attempts++;
                  vrail_pos = vrail_mod;
                  //printf("Verr %f Pos Rail vmeas %f attemps %d\n", vrail_err, vrailmeas_pos, rail_adj_attempts);
             }

        /* Setup and measure negative rail*/
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, 25.0);
		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
                vrailmeas_neg = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
        }
        else
              vrailmeas_neg = Nvrail_prog_value;

        /* Adjust the Negative Rail to be closer to the Rail programmed value*/
        vrail_err = -Nvrail_prog_value - vrailmeas_neg;
        rail_adj_attempts = 0;
        //printf("Verr %f Neg Rail vmeas %f  Nrail set to %f attemps %d\n", vrail_err, vrailmeas_neg, Nvrail_prog_value, rail_adj_attempts);

        vrail_mod = vrail_neg;
        while ((rail_adj_attempts < 30) && ((vrail_err > 0.1) || (vrail_err < -0.1))) 
             {
                  if (vrail_err > 0.1) 
                      vrail_mod = vrail_mod + 0.1;

                  if (vrail_err < -0.1) 
                      vrail_mod = vrail_mod -0.1;

                  qfvi-> SetPowerRails(slot, channel, vrail_mod, vrail_pos);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                  qfvi -> WaitForRailsReady(slot, channel);
                  vrailmeas_neg = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                  vrail_err = -Nvrail_prog_value - vrailmeas_neg;
                  rail_adj_attempts++;
                  //printf("Verr %f Neg Rail vmeas %f attemps %d\n", vrail_err, vrailmeas_neg, rail_adj_attempts);
             }
        // Adjust Rail supplies to be within 0.1V of programmed value is DONE



        // Determine the current offset on the range
        imax = IrngeMax[QFVI_IRNGE_5MA];
        forceI = 0.0;

        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
                measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
        else
                measureI = forceI;

        snprintf(msg, sizeof(msg), "Imonitor Current offset");

		testID = TESTID(0 /*points*/, 0 /*range*/, 0 /*isNegative*/);
		tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(testID, msg, measureI,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, channel);

		qfvi-> GateOff(slot, channel);


        //------Test Positive Current -------
        for (irange = 0 ; irange <=  8; irange = irange + 2)
          {
             imax = IrngeMax[QFVI_IRNGE_5MA]; 
             // Take lots of small fast steps
             double stepSize = imax / 10000.0;

                /* Test Positive current Rising Edge Hysteresis */

                wdata = rising_wdata[irange/2];
                imonitor = imonitor_array[irange/2];

                double TargetI = imonitor + (hys_lmt2 - hys_lmt1);
                double LoLimit = imonitor * imonitor_lmt1 + hys_lmt1;
                double HiLimit = imonitor * imonitor_lmt2 + hys_lmt2;

                // Start far below the threshold so we don't miss it.
                double startI = current_array[irange  ];
                double stopI  = current_array[irange+1];

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, startI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = startI;

                // Step the current away from zero until the comparator trips.

                for (forceI = startI, rdata = 0x0000;
                     forceI <= stopI;
                     forceI = forceI + stepSize)
                {
                    if (RESET_PUSHED())
                        break;

                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    StiIDriver::WaitWithSlotWrite(50, slot);

                    /* Need to do 2 reads to CPLD Registers */
                    qfvi->ReadRegister (slot, addr, &rdata);
                    qfvi->ReadRegister (slot, addr, &rdata);
#if 0
                    printf("Up Hys: forceI=%f Start=%f Stop=%f rdata=0x%04x wdata=0x%04x\n",
                        forceI, startI, stopI, rdata, wdata);
#endif /* 0 */

                    if (rdata == wdata)
                        break;

                }

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = TargetI;

#if 0
                if (rdata == wdata)
                    printf("Up Hys: Imonitor %f Up threshold found at %f\n", imonitor, measureI);
                else
                    printf("Up Hys: Imonitor %f Up threshold not found\n", imonitor);
#endif /* 0 */

                snprintf(msg, sizeof(msg), "Imonitor bits (4..1) Positive polarity Up Hysteresis");
				overall_result &= tester->DLog(AUTONUM, msg, rdata,
						wdata | 0x0007, wdata | 0x0007, U_HEX32, "", slot, channel);

                snprintf(msg, sizeof(msg), "Imonitor Positive polarity Up Hysteresis @ %f", imonitor);
				overall_result &= tester->DLog(AUTONUM, msg, measureI,
						LoLimit, HiLimit, U_A, "", slot, channel);


                /* Test Positive current Falling Edge Hysteresis */

                wdata = falling_wdata[irange/2];
                imonitor = imonitor_array[irange/2];

                TargetI = imonitor - (hys_lmt2 - hys_lmt1);
                LoLimit = imonitor * imonitor_lmt1 - hys_lmt2;
                HiLimit = imonitor * imonitor_lmt2 - hys_lmt1;

                // Start far above the threshold so we don't miss it.
                startI = current_array[irange+1];
                stopI  = current_array[irange  ];

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, startI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = startI;

                // Step the current toward zero until the comparator trips.

                for (forceI = startI, rdata = 0x0000;
                     forceI >= stopI;
                     forceI = forceI - stepSize)
                {
                    if (RESET_PUSHED())
                        break;

                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    StiIDriver::WaitWithSlotWrite(50, slot);

                    /* Need to do 2 reads to CPLD Registers */
                    qfvi->ReadRegister (slot, addr, &rdata);
                    qfvi->ReadRegister (slot, addr, &rdata);
#if 0
                    printf("Down Hys: forceI=%f Start=%f Stop=%f rdata=0x%04x wdata=0x%04x\n",
                        forceI, startI, stopI, rdata, wdata);
#endif /* 0 */

                    if (rdata == wdata)
                        break;

                }

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = TargetI;

#if 0
                if (rdata == wdata)
                    printf("Down Hys: Imonitor %f Down threshold found at %f\n", imonitor, measureI);
                else
                    printf("Down Hys: Imonitor %f Down threshold not found\n", imonitor);
#endif /* 0 */

                snprintf(msg, sizeof(msg), "Imonitor bits (4..1) Positive polarity Down Hysteresis");
				overall_result &= tester->DLog(AUTONUM, msg, rdata,
						wdata | 0x0007, wdata | 0x0007, U_HEX32, "", slot, channel);

                snprintf(msg, sizeof(msg), "Imonitor Positive polarity Down Hysteresis @ %f", imonitor);
				overall_result &= tester->DLog(AUTONUM, msg, measureI,
						LoLimit, HiLimit, U_A, "", slot, channel);

                qfvi-> GateOff(slot, channel);

          }//iranges

        //------Test Negative Current -------
        for (irange = 0 ; irange <=  8; irange = irange + 2)
          {
             imax = IrngeMax[QFVI_IRNGE_5MA]; 
             double stepSize = imax / 10000.0;

                /* Test Negative current Rising Edge Hysteresis */

                wdata = rising_wdata[irange/2];
                imonitor = -imonitor_array[irange/2];

                double TargetI = imonitor - (hys_lmt2 - hys_lmt1);
                double LoLimit = imonitor * imonitor_lmt2 - hys_lmt2;
                double HiLimit = imonitor * imonitor_lmt1 - hys_lmt1;

                // Start far below the threshold so we don't miss it.
                double startI = -current_array[irange  ];
                double stopI  = -current_array[irange+1];

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, startI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = startI;

                // Step the current away from zero until the comparator trips.

                for (forceI = startI, rdata = 0x0000;
                     forceI >= stopI;
                     forceI = forceI - stepSize)
                {
                    if (RESET_PUSHED())
                        break;

                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    StiIDriver::WaitWithSlotWrite(50, slot);

                    /* Need to do 2 reads to CPLD Registers */
                    qfvi->ReadRegister (slot, addr, &rdata);
                    qfvi->ReadRegister (slot, addr, &rdata);
#if 0
                    printf("Up Hys: forceI=%f Start=%f Stop=%f rdata=0x%04x wdata=0x%04x\n",
                        forceI, startI, stopI, rdata, wdata);
#endif /* 0 */

                    if (rdata == wdata)
                        break;

                }

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = TargetI;

#if 0
                if (rdata == wdata)
                    printf("Up Hys: Imonitor %f Up threshold found at %f\n", imonitor, measureI);
                else
                    printf("Up Hys: Imonitor %f Up threshold not found\n", imonitor);
#endif /* 0 */

                snprintf(msg, sizeof(msg), "Imonitor bits (4..1) Negative polarity Up Hysteresis");
				overall_result &= tester->DLog(AUTONUM, msg, rdata,
						wdata | 0x0007, wdata | 0x0007, U_HEX32, "", slot, channel);

                snprintf(msg, sizeof(msg), "Imonitor Negative polarity Up Hysteresis @ %f", imonitor);
				overall_result &= tester->DLog(AUTONUM, msg, measureI,
						LoLimit, HiLimit, U_A, "", slot, channel);


                /* Test Negative current Falling Edge Hysteresis */

                wdata = falling_wdata[irange/2];
                imonitor = -imonitor_array[irange/2];

                TargetI = imonitor + (hys_lmt2 - hys_lmt1);
                LoLimit = imonitor * imonitor_lmt2 + hys_lmt1;
                HiLimit = imonitor * imonitor_lmt1 + hys_lmt2;

                // Start far above the threshold so we don't miss it.
                startI = -current_array[irange+1];
                stopI  = -current_array[irange  ];

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, startI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = startI;

                // Step the current toward zero until the comparator trips.

                for (forceI = startI, rdata = 0x0000;
                     forceI <= stopI;
                     forceI = forceI + stepSize)
                {
                    if (RESET_PUSHED())
                        break;

                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    StiIDriver::WaitWithSlotWrite(50, slot);

                    /* Need to do 2 reads to CPLD Registers */
                    qfvi->ReadRegister (slot, addr, &rdata);
                    qfvi->ReadRegister (slot, addr, &rdata);
#if 0
                    printf("Down Hys: forceI=%f Start=%f Stop=%f rdata=0x%04x wdata=0x%04x\n",
                        forceI, startI, stopI, rdata, wdata);
#endif /* 0 */

                    if (rdata == wdata)
                        break;

                }

                if (EVt_CONNECTED_TO_TESTER)
                        measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                else
                        measureI = TargetI;

#if 0
                if (rdata == wdata)
                    printf("Down Hys: Imonitor %f Down threshold found at %f\n", imonitor, measureI);
                else
                    printf("Down Hys: Imonitor %f Down threshold not found\n", imonitor);
#endif /* 0 */

                snprintf(msg, sizeof(msg), "Imonitor bits (4..1) Negative polarity Down Hysteresis");
				overall_result &= tester->DLog(AUTONUM, msg, rdata,
						wdata | 0x0007, wdata | 0x0007, U_HEX32, "", slot, channel);

                snprintf(msg, sizeof(msg), "Imonitor Negative polarity Down Hysteresis @ %f", imonitor);
				overall_result &= tester->DLog(AUTONUM, msg, measureI,
						LoLimit, HiLimit, U_A, "", slot, channel);

                qfvi-> GateOff(slot, channel);

          }//iranges


		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
          qfvi -> WaitForRailsReady(slot, channel);

    }//channel

  /* In order to test the IMonitor hardware, must set Bit 10 of the CPLD QFVI_CSR2 Register */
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

	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

  // Initialize SBA board
  if (!g_sysPhx)
	  sba->BoardInit(sbaSlot);

  return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ImonitorTest(UINT Slot)*/

