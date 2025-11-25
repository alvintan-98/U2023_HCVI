//******************************************************************************
//
//  Module : CalRelayTest.cxx
//  Purpose: Source file for CalRelayTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110601 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Now testID's aren't changed when channel changes.
//   2011-04-19 armkhach  SPR 134812 Converted from DiagCriteria to tester->DLog()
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
static double  Bandwidth = 5000.0;
static UINT  g_pmuChan1= VI_CHAN1;

void loadCalRelayTestParams()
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
	if(tester->GParmExists("Bandwidth")){
		Bandwidth = tester->GetGParmFloat("Bandwidth");
	}
}

//------------------------------------------------------------------------------
CCV_STATE CalRelayTest( UINT slot )
{
	loadCalRelayTestParams();
  int channel;
  int test_channel, load_channel;
	//int irange; - unused
	//int points; - unused
  double imax;
  double vmax;
  double Iclamp;
  double forceV;
  double forceI;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 5;

  double measureI = 0.0;
  double measureV = 0.0;

  double measured_tt_ch = 0.0;
  double measured_ld_ch = 0.0;

  char msg[256];

	bool overall_result = true;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Cal_Relay_Test");

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  UINT sbaSlot = SbaSlotForCageSlot(slot);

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
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  /*  SPR 122826 Changed regular Measure to do Measure Average of 1000 points to eliminate noise issues  VBG */


  /*********************************************/
  /*                                           */
  /* Channel to Channel relay test             */
  /*                                           */
  /*********************************************/
	tester->DLogTestSubtitle("qfvi_ck: Channel to Channel Cal Relay test");


  for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
  {

      if (RESET_PUSHED())
        break;

      /* Setup test_channel FI mode, load_channel FV mode 0V */
      if (test_channel % 4 == 1)
          load_channel = 2;
      else 
          load_channel = 1;
      if (test_channel > 4)
    	  load_channel += 4;

      /*********************************************/
      /* Relays CAL High CLOSED and CAL Low CLOSED */
      /*********************************************/
      if (!g_sysPhx)
      {
    	  switch (test_channel)
    	  {
    	  case 1:
    		  /* Channel 1 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
    		  break;
    	  case 2:
    		  /* Channel 2 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
    		  break;
    	  case 3:
    		  /* Channel 3 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K23, and K25",test_channel, load_channel);
    		  break;
    	  case 4:
    		  /* Channel 4 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K27, and K29",test_channel, load_channel);
    		  break;
    	  }
      }
      else
      {
    	  switch (test_channel)
    	  {
    	  case 1:
    		  /* Channel 1 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
    		  break;
    	  case 2:
    		  /* Channel 2 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
    		  break;
    	  case 3:
    		  /* Channel 3 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K3006, and K3007",test_channel, load_channel);
    		  break;
    	  case 4:
    		  /* Channel 4 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K4006, and K4007",test_channel, load_channel);
    		  break;
    	  case 5:
    		  /* Channel 5 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
    		  break;
    	  case 6:
    		  /* Channel 6 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
    		  break;
    	  case 7:
    		  /* Channel 7 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K7003, and K3007",test_channel, load_channel);
    		  break;
    	  case 8:
    		  /* Channel 8 */
    		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K8003, and K4007",test_channel, load_channel);
    		  break;
    	  }
      }


      /* Connect the Test channel and the load channels together */
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
//      qfvi-> SetBandWidth(slot, test_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
//      qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, test_channel, Bandwidth, 0.0);
      qfvi-> SetBandWidth(slot, load_channel, Bandwidth, 0.0);

        // Set VClamps
        qfvi-> SetVClamps(slot, test_channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));
        qfvi-> SetVClamps(slot, load_channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, test_channel, -25.0, 25.0);
        qfvi-> SetPowerRails(slot, load_channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, test_channel);
        qfvi -> WaitForRailsReady(slot, load_channel);

             imax = IrngeMax[QFVI_IRNGE_5MA];
             vmax = VrngeMax[QFVI_VRNGE_5V];
             forceI = 0.0;
             forceV = 4.0;

             qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
             qfvi-> SetIClamps(slot, load_channel, imax, -imax, imax);


             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_VOLTAGE, vmax);
             qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_VOLTAGE, vmax);

             qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
             qfvi-> SetCurrent(slot, load_channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);

             qfvi->WaitForPulseReady(slot, test_channel);
             qfvi->WaitForPulseReady(slot, load_channel);

             qfvi-> GateOn(slot, test_channel);
             qfvi-> GateOn(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
             {
                 measured_ld_ch = qfvi-> MeasureAverage(slot, load_channel, 1000, 1.26e-6);
                 measured_tt_ch = qfvi-> MeasureAverage(slot, test_channel, 1000, 1.26e-6);
             }
             else
             {
                    measured_ld_ch = forceV;
                    measured_tt_ch = forceV;
             }

			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(0, msg, measured_ld_ch,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, test_channel);

			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(AUTONUM, msg, measured_tt_ch,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, test_channel);

             qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
             qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

             qfvi->WaitForPulseReady(slot, test_channel);
             qfvi->WaitForPulseReady(slot, load_channel);


	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High OPEN and CAL Low CLOSED */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (test_channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K15, CLOSE K17, K19, and K21",test_channel, load_channel);
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K19, CLOSE K15, K17, and K21",test_channel, load_channel);
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K23, CLOSE K15, K17, and K25",test_channel, load_channel);
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K27, CLOSE K15, K17, and K29",test_channel, load_channel);
        		break;

        	}
        }
        else
        {
        	switch (test_channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K1006, CLOSE K1007, K2006, and K2007",test_channel, load_channel);
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K2006, CLOSE K1006, K1007, and K2007",test_channel, load_channel);
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K3006, CLOSE K1006, K1007, and K3007",test_channel, load_channel);
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K4006, CLOSE K1006, K1007, and K4007",test_channel, load_channel);
        		break;
        	case 5:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K5003, CLOSE K1007, K6003, and K2007",test_channel, load_channel);
        		break;
        	case 6:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K6003, CLOSE K5003, K1007, and K2007",test_channel, load_channel);
        		break;
        	case 7:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K7003, CLOSE K5003, K1007, and K3007",test_channel, load_channel);
        		break;
        	case 8:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays OPEN K8003, CLOSE K5003, K1007, and K4007",test_channel, load_channel);
        		break;
        	}
        }


        /* Connect the Test channel and the load channels together */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

               qfvi->WaitForPulseReady(slot, test_channel);
               qfvi->WaitForPulseReady(slot, load_channel);

               qfvi-> GateOn(slot, test_channel);
               qfvi-> GateOn(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

               if (EVt_CONNECTED_TO_TESTER)
               {
                       measured_ld_ch = qfvi-> MeasureAverage(slot, load_channel, 1000, 1.26e-6);
                       measured_tt_ch = qfvi-> MeasureAverage(slot, test_channel, 1000, 1.26e-6);
               }
               else
               {
                      measured_ld_ch = forceV;
                      measured_tt_ch = forceV;
               }

			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(AUTONUM, msg, measured_ld_ch,
					-3.0, +3.0, U_V, "", slot, test_channel);

			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(AUTONUM, msg, measured_tt_ch,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, test_channel);

               qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
               qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

               qfvi->WaitForPulseReady(slot, test_channel);
               qfvi->WaitForPulseReady(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

          /*********************************************/
          /* Relays CAL High CLOSE and CAL Low CLOSED */
          /*********************************************/
          if (!g_sysPhx)
          {
        	  switch (test_channel)
        	  {
        	  case 1:
        		  /* Channel 1 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
        		  break;
        	  case 2:
        		  /* Channel 2 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
        		  break;
        	  case 3:
        		  /* Channel 3 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K23, and K25",test_channel, load_channel);
        		  break;
        	  case 4:
        		  /* Channel 4 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K27, and K29",test_channel, load_channel);
        		  break;
        	  }
          }
          else
          {
        	  switch (test_channel)
        	  {
        	  case 1:
        		  /* Channel 1 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
        		  break;
        	  case 2:
        		  /* Channel 2 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
        		  break;
        	  case 3:
        		  /* Channel 3 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K3006, and K3007",test_channel, load_channel);
        		  break;
        	  case 4:
        		  /* Channel 4 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K4006, and K4007",test_channel, load_channel);
        		  break;
        	  case 5:
        		  /* Channel 5 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
        		  break;
        	  case 6:
        		  /* Channel 6 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
        		  break;
        	  case 7:
        		  /* Channel 7 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K7003, and K3007",test_channel, load_channel);
        		  break;
        	  case 8:
        		  /* Channel 8 */
        		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K8003, and K4007",test_channel, load_channel);
        		  break;
        	  }
          }

          /* Connect the Test channel and the load channels together */
          qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
          qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

                 qfvi->WaitForPulseReady(slot, test_channel);
                 qfvi->WaitForPulseReady(slot, load_channel);

                 qfvi-> GateOn(slot, test_channel);
                 qfvi-> GateOn(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                 if (EVt_CONNECTED_TO_TESTER)
                 {
                     measured_ld_ch = qfvi-> MeasureAverage(slot, load_channel, 1000, 1.26e-6);
                     measured_tt_ch = qfvi-> MeasureAverage(slot, test_channel, 1000, 1.26e-6);
                 }
                 else
                 {
                        measured_ld_ch = forceV;
                        measured_tt_ch = forceV;
                 }

				tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(AUTONUM, msg, measured_ld_ch,
						forceV - tolerance,
						forceV + tolerance,
						U_V, "", slot, test_channel);

				tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(AUTONUM, msg, measured_tt_ch,
						forceV - tolerance,
						forceV + tolerance,
						U_V, "", slot, test_channel);

                 qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
                 qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

                 qfvi->WaitForPulseReady(slot, test_channel);
                 qfvi->WaitForPulseReady(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

            /*********************************************/
            /* Relays CAL High CLOSED and CAL Low OPEN */
            /*********************************************/
            if (!g_sysPhx)
            {
            	switch (test_channel)
            	{
            	case 1:
            		/* Channel 1 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K17, CLOSE K15, K19, and K21",test_channel, load_channel);
            		break;
            	case 2:
            		/* Channel 2 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K21, CLOSE K15, K17, and K19",test_channel, load_channel);
            		break;
            	case 3:
            		/* Channel 3 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K25, CLOSE K15, K17, and K23",test_channel, load_channel);
            		break;
            	case 4:
            		/* Channel 4 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K29, CLOSE K15, K17, and K27",test_channel, load_channel);
            		break;

            	}
            }
            else
            {
            	switch (test_channel)
            	{
            	case 1:
            		/* Channel 1 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K1007, CLOSE K1006, K2006, and K2007",test_channel, load_channel);
            		break;
            	case 2:
            		/* Channel 2 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K2007, CLOSE K1006, K1007, and K2006",test_channel, load_channel);
            		break;
            	case 3:
            		/* Channel 3 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K3007, CLOSE K1006, K1007, and K3006",test_channel, load_channel);
            		break;
            	case 4:
            		/* Channel 4 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K4007, CLOSE K1006, K1007, and K4006",test_channel, load_channel);
            		break;
            	case 5:
            		/* Channel 5 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K1007, CLOSE K5003, K6003, and K2007",test_channel, load_channel);
            		break;
            	case 6:
            		/* Channel 6 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K2007, CLOSE K5003, K1007, and K6003",test_channel, load_channel);
            		break;
            	case 7:
            		/* Channel 7 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K3007, CLOSE K5003, K1007, and K7003",test_channel, load_channel);
            		break;
            	case 8:
            		/* Channel 8 */
            		snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Lo relays OPEN K4007, CLOSE K5003, K1007, and K8003",test_channel, load_channel);
            		break;
            	}
            }


            /* Connect the Test channel and the load channels together */
            qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
            qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
            qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
            qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

                   qfvi->WaitForPulseReady(slot, test_channel);
                   qfvi->WaitForPulseReady(slot, load_channel);

                   qfvi-> GateOn(slot, test_channel);
                   qfvi-> GateOn(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                   if (EVt_CONNECTED_TO_TESTER)
                   {
                       measured_ld_ch = qfvi-> MeasureAverage(slot, load_channel, 1000, 1.26e-6);
                       measured_tt_ch = qfvi-> MeasureAverage(slot, test_channel, 1000, 1.26e-6);
                   }
                   else
                   {
                          measured_ld_ch = forceV;
                          measured_tt_ch = forceV;
                   }


				tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(AUTONUM, msg, measured_ld_ch,
						-3.0, +3.0, U_V, "", slot, test_channel);

				tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(AUTONUM, msg, measured_tt_ch,
						forceV - tolerance,
						forceV + tolerance,
						U_V, "", slot, test_channel);

                   qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
                   qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

                   qfvi->WaitForPulseReady(slot, test_channel);
                   qfvi->WaitForPulseReady(slot, load_channel);
	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

              /*********************************************/
              /* Relays CAL High CLOSE and CAL Low CLOSED */
              /*********************************************/
              if (!g_sysPhx)
              {
            	  switch (test_channel)
            	  {
            	  case 1:
            		  /* Channel 1 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
            		  break;
            	  case 2:
            		  /* Channel 2 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K19, and K21",test_channel, load_channel);
            		  break;
            	  case 3:
            		  /* Channel 3 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K23, and K25",test_channel, load_channel);
            		  break;
            	  case 4:
            		  /* Channel 4 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K15, K17, K27, and K29",test_channel, load_channel);
            		  break;
            	  }
              }
              else
              {
            	  switch (test_channel)
            	  {
            	  case 1:
            		  /* Channel 1 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
            		  break;
            	  case 2:
            		  /* Channel 2 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K2006, and K2007",test_channel, load_channel);
            		  break;
            	  case 3:
            		  /* Channel 3 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K3006, and K3007",test_channel, load_channel);
            		  break;
            	  case 4:
            		  /* Channel 4 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K1006, K1007, K4006, and K4007",test_channel, load_channel);
            		  break;
            	  case 5:
            		  /* Channel 5 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
            		  break;
            	  case 6:
            		  /* Channel 6 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K6003, and K2007",test_channel, load_channel);
            		  break;
            	  case 7:
            		  /* Channel 7 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K7003, and K3007",test_channel, load_channel);
            		  break;
            	  case 8:
            		  /* Channel 8 */
            		  snprintf(msg, sizeof(msg), "Test Chan %d to Load Chan %d Cal Hi relays CLOSE K5003, K1007, K8003, and K4007",test_channel, load_channel);
            		  break;
            	  }
              }

              /* Connect the Test channel and the load channels together */
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

                     qfvi->WaitForPulseReady(slot, test_channel);
                     qfvi->WaitForPulseReady(slot, load_channel);

                     qfvi-> GateOn(slot, test_channel);
                     qfvi-> GateOn(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                     if (EVt_CONNECTED_TO_TESTER)
                     {
                         measured_ld_ch = qfvi-> MeasureAverage(slot, load_channel, 1000, 1.26e-6);
                         measured_tt_ch = qfvi-> MeasureAverage(slot, test_channel, 1000, 1.26e-6);
                     }
                     else
                     {
                            measured_ld_ch = forceV;
                            measured_tt_ch = forceV;
                     }

					tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
					overall_result &= tester->DLog(AUTONUM, msg, measured_ld_ch,
							forceV - tolerance,
							forceV + tolerance,
							U_V, "", slot, test_channel);

					tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
					overall_result &= tester->DLog(AUTONUM, msg, measured_tt_ch,
							forceV - tolerance,
							forceV + tolerance,
							U_V, "", slot, test_channel);

                     qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
                     qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

                     qfvi->WaitForPulseReady(slot, test_channel);
                     qfvi->WaitForPulseReady(slot, load_channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);


        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  }//channel

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
      qfvi-> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
  }

  /*********************************************/
  /*                                           */
  /* Calrelay test                             */
  /*                                           */
  /*********************************************/
	tester->DLogTestSubtitle("qfvi_ck: QFVI Cal Relays to SSBA Cal Bus test");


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
	  //  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	  /* Connect the QFVI to the CAL bus */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

        if (RESET_PUSHED())
            break;

        /* Connect Qfvi channel to Ground and HF to LF via the SBA CalBus*/
        if (g_sysPhx)
        {
        	g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
            /* Connect the QFVI to the CAL bus */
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
          //  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14

          /* Connect the QFVI to the CAL bus */
          qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
        }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        imax = IrngeMax[QFVI_IRNGE_5MA];
        Iclamp = imax;

        vmax = VrngeMax[QFVI_VRNGE_5V];
        forceV = 4.0;
        forceI = 0.0;

        // Set Band Width (BW) and Cap Compensation (CC) gain
//        qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
        qfvi-> SetBandWidth(slot, channel, Bandwidth, 0.0);


        // Set Clamps
        qfvi-> SetIClamps(slot, channel, Iclamp, -Iclamp, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K27, K29, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K1006, K1007, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K2006, K2007, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K3006, K3007, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K4006, K4007, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K5003, K1007, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K6003, K2007, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K7003, K3007, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K8003, K4007, KB3, and KB4");
        		break;
        	}
        }


        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(0, msg, measureI,
				Iclamp,
				Iclamp + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				-0.5, +0.5, U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High OPEN and CAL Low CLOSED   */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K15, CLOSE K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K19, CLOSE K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K23, CLOSE K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K27, CLOSE K29, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K1006, CLOSE K1007, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K2006, CLOSE K2007, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K3006, CLOSE K3007, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K4006, CLOSE K4007, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K5003, CLOSE K1007, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K6003, CLOSE K2007, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K7003, CLOSE K3007, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Chan Cal Hi relays OPEN K8003, CLOSE K4007, KB3, and KB4");
        		break;
        	}
        }


        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = 0.0;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                      measureV = forceV;
            }

        tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K27, K29, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K1006, K1007, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K2006, K2007, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K3006, K3007, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K4006, K4007, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K5003, K1007, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K6003, K2007, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K7003, K3007, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K8003, K4007, KB3, and KB4");
        		break;
        	}
        }


        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				Iclamp,
				Iclamp + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				-0.5, +0.5, U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High CLOSE and CAL Low OPEN    */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K17, CLOSE K15, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K21, CLOSE K19, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K25, CLOSE K23, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K29, CLOSE K27, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K1007, CLOSE K1006, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K2007, CLOSE K2006, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K3007, CLOSE K3006, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K4007, CLOSE K4006, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K1007, CLOSE K5003, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K2007, CLOSE K6003, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K3007, CLOSE K7003, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Chan Cal Lo relays OPEN K4007, CLOSE K8003, KB3, and KB4");
        		break;
        	}
        }


        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = 0.0;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                      measureV = forceV;
            }

        // This test creates an unstable test condition and it needs to account for current 
        // flow through circuit parasitics in its test limits. 
        // SPR185322. Setting limits to 2.5mA. Recommended by Steve Perkins.
        tolerance = 2.50e-3;
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED */
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K27, K29, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K1006, K1007, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K2006, K2007, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K3006, K3007, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K4006, K4007, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K5003, K1007, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K6003, K2007, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K7003, K3007, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Chan Cal relays CLOSE K8003, K4007, KB3, and KB4");
        		break;
        	}
        }


        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				Iclamp,
				Iclamp + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				-0.5, +0.5, U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);


        if (!g_sysPhx)
        {
        	/*********************************************/
        	/* Relays CAL High CLOSED and CAL Low CLOSED  VIA K1*/
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), " Cal LF to GND relays CLOSE K1, K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal LF to GND relays CLOSE K1, K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal LF to GND relays CLOSE K1, K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal LF to GND relays CLOSE K1, K27, K29, K6, and K7");
        		break;
        	}


        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	if (g_sysPhx)
        	{
        		g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        		// TODO: needs find a method to disconnect CAL_LOW from the channel force_LOW for THCTL
        	}
        	else
        	{
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
        	}

        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = Iclamp;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = 0.0;
        	}

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			Iclamp,
        			Iclamp + tolerance,
        			U_A, "", slot, channel);

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			-0.5, +0.5, U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High CLOSED and CAL Low CLOSED  VIA K1, K1 is OPEN*/
        	/*********************************************/
        	// This test was removed per SPR 123887 VGomes 12/12/08

        	/*********************************************/
        	/* Relays CAL High CLOSED and CAL Low CLOSED  VIA K1*/
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays CLOSE K1, K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays CLOSE K1, K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays CLOSE K1, K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays CLOSE K1, K27, K29, K6, and K7");
        		break;
        	}


        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	if (g_sysPhx)
        	{
        		g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        		// TODO: needs find a method to disconnect CAL_LOW from the channel force_LOW for THCTL
        	}
        	else
        	{
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
        	}

        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = Iclamp;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = 0.0;
        	}

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			Iclamp,
        			Iclamp + tolerance,
        			U_A, "", slot, channel);

        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			-0.5, +0.5, U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High Low OPEN K6 & K7 via K1   */
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays OPEN K6, K7, CLOSE K15, K17, K1");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays OPEN K6, K7, CLOSE K19, K21, K1");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays OPEN K6, K7, CLOSE K23, K25, K1");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal Hi relays OPEN K6, K7, CLOSE K27, K29, K1");
        		break;
        	}

        	if (g_sysPhx)
        	{
        		g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
        		// TODO: Relay QFVI_RELAY_LOW_GND doesn't exist in QFVIx board, should we run this subtest for PHX ?
        	}
        	else
        	{
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14

        		qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        		/* Connect the channel to the CAL bus*/
        		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
        	}

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = 0.0;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = forceV;
        	}

        	tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			forceI - tolerance,
        			forceI + tolerance,
        			U_A, "", slot, channel);

        	tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			forceV - tolerance,
        			forceV + tolerance,
        			U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High Low CLOSED K6 & K7 via K1 */
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays CLOSE K6, K7, K15, K17, K1");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays CLOSE K6, K7, K19, K21, K1");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays CLOSE K6, K7, K23, K25, K1");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays CLOSE K6, K7, K27, K29, K1");
        		break;
        	}


        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = Iclamp;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = 0.0;
        	}

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			Iclamp,
        			Iclamp + tolerance,
        			U_A, "", slot, channel);

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			-0.5, +0.5, U_V, "", slot, channel);
        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	if (g_sysPhx)
        	{
        		g_pmu->open_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        	}
        	else
        	{
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
        	}

        	qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High Low OPEN K6 & K7          */
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays OPEN K6 and K7, CLOSE K15, K17");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays OPEN K6 and K7, CLOSE K19, K21");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays OPEN K6 and K7, CLOSE K23, K25");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal Hi & Lo relays OPEN K6 and K7, CLOSE K27, K29");
        		break;
        	}


        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = 0.0;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = forceV;
        	}

        	tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			forceI - tolerance,
        			forceI + tolerance,
        			U_A, "", slot, channel);

        	tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			forceV - tolerance,
        			forceV + tolerance,
        			U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High LOW CLOSED K6 & K7        */
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays CLOSE K6, K7, K15, K17");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays CLOSE K6, K7, K19, K21");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays CLOSE K6, K7, K23, K25");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays CLOSE K6, K7, K27, K29");
        		break;
        	}


        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = Iclamp;
        	}


        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = 0.0;
        	}

        	tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			Iclamp,
        			Iclamp + tolerance,
        			U_A, "", slot, channel);

        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			-0.5, +0.5, U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        	/*********************************************/
        	/* Relays CAL High CLOSED and CAL Low CLOSED  VIA K1 and into 200K ohms*/
        	/*********************************************/
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K27, K29, K6, and K7");
        		break;
        	}

        	forceI = 50.0e-6;
        	imax = IrngeMax[QFVI_IRNGE_500UA];

        	vmax = VrngeMax[QFVI_VRNGE_25V];
        	forceV = 10.0;

        	//**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        	qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        	qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

        	qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        	/* Connect the channel to the CAL bus*/
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        	if (g_sysPhx)
        	{
        		g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        		// TODO: needs find a method to disconnect CAL_LOW from the channel force_LOW for THCTL
        		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23	
        		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
        	}
        	else
        	{
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
        		sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
        		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
        		sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); //SSBA relay K21 (200K ohm resistor)
        	}

        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        	qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	/* Measure current */
        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureI = Iclamp;
        	}

        	/* Measure voltage */
        	qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        	if (EVt_CONNECTED_TO_TESTER)
        	{
        		measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        	}
        	else
        	{
        		measureV = 0.0;
        	}

        	tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureI,
        			forceI - tolerance,
        			forceI + tolerance,
        			U_A, "", slot, channel);

        	tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
        	overall_result &= tester->DLog(AUTONUM, msg, measureV,
        			forceV - tolerance,
        			forceV + tolerance,
        			U_V, "", slot, channel);

        	qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);


	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
        }

        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED  VIA U1021 CLOSED and into 200K ohms*/
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U1021, K15, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U2021, K19, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U3021, K23, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U4021, K27, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K035, K1006, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K036, K2006, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K037, K3006, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K038, K4006, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K035, K5003, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K036, K6003, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K037, K7003, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K038, K8003, KB3, and KB4");
        		break;
        	}
        	g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
        	g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
            qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        	PhxXAdapterUtils::controlXAdapterCalRelays(slot,
        			true,  // force_hi,
        			false, // sense_hi,
        			false,  // force_low,
        			false, // sense_low,
        			false  // guard_hi
        	);
        }

        forceI = 33.3e-6;
        imax = IrngeMax[QFVI_IRNGE_500UA];

        vmax = VrngeMax[QFVI_VRNGE_25V];
        forceV = 10.0;

       //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_GND_COMM); //U1021, U2021, U3021, U4021
        if (!g_sysPhx)
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
       else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);


        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED  VIA U1021 OPEN and into 200K ohms*/
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN U1021, K15, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN U2021, K19, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN U3021, K23, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN U4021, K27, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K035, K1006, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K036, K2006, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K037, K3006, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K038, K4006, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K035, K5003, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K036, K6003, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K037, K7003, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM OPEN K038, K8003, KB3, and KB4");
        		break;
        	}
        }

        forceI = 12.5e-6;        // NOTE: Per Phil Perkins that this is maybe LF to Ground resistance; may need addition investigation VBG
        imax = IrngeMax[QFVI_IRNGE_500UA];

        vmax = VrngeMax[QFVI_VRNGE_25V];
        forceV = 10.0;


        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM); //U1021, U2021, U3021, U4021
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * 10, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
        //Logger.setLower(forceI - tolerance);
        //Logger.setUpper(forceI + tolerance);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				0.0e-6,
				forceI + 10.0e-6,
				U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);


        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED  VIA U1021 CLOSED and into 200K ohms*/
        /*********************************************/
        if (!g_sysPhx)
        {
            switch (channel)
            {
                case 1:
                    /* Channel 1 */
                    snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U1021, K15, K6, and K7");
                    break;
                case 2:
                    /* Channel 2 */
                    snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U2021, K19, K6, and K7");
                    break;
                case 3:
                    /* Channel 3 */
                    snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U3021, K23, K6, and K7");
                    break;
                case 4:
                    /* Channel 4 */
                    snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE U4021, K27, K6, and K7");
                    break;
            }
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K035, K1006, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K036, K2006, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K037, K3006, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K038, K4006, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K035, K5003, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K036, K6003, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K037, K7003, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm GND COMM CLOSE K038, K8003, KB3, and KB4");
        		break;
        	}
        }

        forceI = 33.3e-6;
        imax = IrngeMax[QFVI_IRNGE_500UA];

        vmax = VrngeMax[QFVI_VRNGE_25V];
        forceV = 10.0;


        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_GND_COMM); //U1021, U2021, U3021, U4021
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
            {
                measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                measureI = Iclamp;
            }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
            {
                        measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
            }
        else
            {
                    measureV = 0.0;
            }

        tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureI,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /*********************************************/
        /* Relays CAL High CLOSED and CAL Low CLOSED  VIA K1 and into 200K ohms*/
        /*********************************************/
        if (!g_sysPhx)
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K15, K17, K6, and K7");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K19, K21, K6, and K7");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K23, K25, K6, and K7");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1, K27, K29, K6, and K7");
        		break;
        	}
        }
        else
        {
        	switch (channel)
        	{
        	case 1:
        		/* Channel 1 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K1006, K1007, KB3, and KB4");
        		break;
        	case 2:
        		/* Channel 2 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K2006, K2007, KB3, and KB4");
        		break;
        	case 3:
        		/* Channel 3 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K3006, K3007, KB3, and KB4");
        		break;
        	case 4:
        		/* Channel 4 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K4006, K4007, KB3, and KB4");
        		break;
        	case 5:
        		/* Channel 5 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K5003, K1007, KB3, and KB4");
        		break;
        	case 6:
        		/* Channel 6 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K6003, K2007, KB3, and KB4");
        		break;
        	case 7:
        		/* Channel 7 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K7003, K3007, KB3, and KB4");
        		break;
        	case 8:
        		/* Channel 8 */
        		snprintf(msg, sizeof(msg), "Cal relays 200Kohm CLOSE K8003, K4007, KB3, and KB4");
        		break;
        	}
        }

        forceI = 50.0e-6;
        imax = IrngeMax[QFVI_IRNGE_500UA];

        vmax = VrngeMax[QFVI_VRNGE_25V];
        forceV = 10.0;


        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        /* Connect the channel to the CAL bus*/
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

        if (!g_sysPhx)
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


        qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        /* Measure current */
        if (EVt_CONNECTED_TO_TESTER)
        {
        	measureI = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        }
        else
        {
        	measureI = Iclamp;
        }

        /* Measure voltage */
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
        	measureV = qfvi->MeasureAverage(slot, channel, 1000, 1.26e-6);
        }
        else
        {
        	measureV = 0.0;
        }

        tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
        overall_result &= tester->DLog(AUTONUM, msg, measureI,
        		forceI - tolerance,
        		forceI + tolerance,
        		U_A, "", slot, channel);

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
        overall_result &= tester->DLog(AUTONUM, msg, measureV,
        		forceV - tolerance,
        		forceV + tolerance,
        		U_V, "", slot, channel);

        qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);


        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        if (!g_sysPhx)
        	qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        if (g_sysPhx)
        {
        	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
        	g_pmu->open_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
        	g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
		
        }
        else
        {
            sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); //SSBA relay K21 (200K ohm resistor)
            sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
            sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //K10
            sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
            sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
        }

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  }//channel


  if (g_sysPhx)
  {
	  /* disconnect the Calbus. */
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	  g_pmu->open_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
  if (!g_sysPhx)
	  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot); // Let Power supply rails settle

  //SPR 122914 Display meassage indicating program terminated early
	if (!overall_result)
		tester->DLogTestMessage(0, "qfvi_ck: Terminated early due to FVMV/relay failures");

  // SPR 121212 fix for continue testing on another slot
  //return Logger.getTestResult();
	return overall_result ? CCV_PASSED : CCV_FAILED;
} // CalRelayTest(UINT Slot)*/

