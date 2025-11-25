//******************************************************************************
//
//  Module : RailTest.cxx
//  Purpose: Source file for RailTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110420 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

#define TESTID(config) \
	(10000*(config))

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

//File global variables initialization
void loadRailTestParams()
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
CCV_STATE RailTest( UINT slot )
{
	loadRailTestParams();
  char msg[512];
  char rngmsg[20];
  int channel;
  int vrange;
  int points;
  double vmax;
  double forceV;
  double vrail_pos = 0.0;
  double vrail_neg = 0.0;
  double Prail;
  double Nrail;
  int rail_config;
  int vrailMode;
	bool overall_result = true;
	int testID;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 15;
  
  double measureVrail_pos = 0.0;
  double measureVrail_neg = 0.0;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Rail_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  /* Set Current range on all channels to 500mA range, Rails can't be programmed below 20V if Current is less than 50mA*/
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {
      qfvi-> SetCurrent(slot, channel, 0.0, 0.5, QFVI_AMP_METER_COMP_OFF);
    }


  /* Check Rails after A board Init*/
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {
        if (RESET_PUSHED()) break;

        forceV = 0.0;
        Prail = forceV + 10.0;
        Nrail = forceV - 10.0;
        Prail = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
        Nrail = (-1.0) * qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
        vmax = 35.0;
        //------Check Positive Voltage Rail -------
        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, (VrngeMax[QFVI_VRNGE_25V]));
		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
            qfvi->Measure(slot, channel, &measureVrail_pos, 1, 10e-6);
        }
        else
        {
            measureVrail_pos = Prail;
        }

        snprintf(msg, sizeof(msg), "QFVI Initialize Positive Rail");

		testID = TESTID(0); // Restart TestID's for each channel
		tolerance = Get_RailTolerance(Prail, vmax, GuardBand);
		overall_result &= tester->DLog(testID, msg, measureVrail_pos,
				Prail - tolerance,
				Prail + 1.0 + tolerance, // added 1.0V to upper limit, SPR162064
				U_V, "", slot, channel);

        //------Check Negative Voltage Rail -------
        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, (VrngeMax[QFVI_VRNGE_25V]));
		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
        {
            qfvi->Measure(slot, channel, &measureVrail_neg, 1, 10e-6);
        }
        else
        {
            measureVrail_neg = Nrail;
        }

        snprintf(msg, sizeof(msg), "QFVI Initialize Negative Rail");
        tolerance = Get_RailTolerance(Nrail, vmax, GuardBand);
		overall_result &= tester->DLog(AUTONUM, msg, measureVrail_neg,
				Nrail - tolerance,
				Nrail + 1.0 + tolerance, // added 1.0V to upper limit, SPR162064
				U_V, "", slot, channel);


    }

  /* Check the 3 Rail configurations: 1. Prail = +35V and NRail -35V */
  /*                                  2. Prail = +70V and NRail -10V */
  /*                                  3. Prail = +10V and NRail -70V */

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      for (rail_config = 1 ; rail_config <= 3 ; rail_config++)
        {
            if (RESET_PUSHED()) break;

            switch (rail_config) 
                {
                    case 1:
                            vmax = 35.0;
                            vrail_pos = 25.0;
                            vrail_neg = -25.0;
                            Prail = vrail_pos + 9.0;
                            Nrail = vrail_neg - 9.0;
                            snprintf(rngmsg, sizeof(rngmsg), "+35V,-35V");
                            break;
                    case 2:
                            vmax = 35.0;
                            vrail_pos = 60.0;
                            vrail_neg = 0.0;
                            Prail = vrail_pos + 13.0;
                            Nrail = vrail_neg - 10.0;
                            snprintf(rngmsg, sizeof(rngmsg), "+70V,-10V");
                            break;
                    case 3:
                            vmax = 35.0;
                            vrail_pos = 0.0;
                            vrail_neg = -60.0;
                            Prail = vrail_pos + 10.0;
                            Nrail = vrail_neg - 13.0;
                            snprintf(rngmsg, sizeof(rngmsg), "+10V,-70V");
                            break;
                }

            qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            qfvi -> WaitForRailsReady(slot, channel);

            vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);

            if (vrailMode == 0) // Balance Mode +/- 35V
                {
                    Prail = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                    Nrail = (-1.0) * qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                }
            else if (vrailMode == 1) // +10V/-70V Mode
                {
                    Prail = +10.0;
                    Nrail = (-1.0) * (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                }
            else if (vrailMode == 2) // +70V/-10V Mode
                {
                    Prail = (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                    Nrail = -10.0;
                }
            else 
                {
                    // SPR 126072:  Print a message, and datalog a fail for
                    // this channel, if rail mode is incorrect.  Datalogging a
                    // failing value using DiagCriteriaFlt::between() would be
                    // considered conditional datalogging, and would cause a
                    // conditional data record to be written to the STDF.
                    snprintf(msg, sizeof(msg), "Rail set to incorrect mode Rail Mode %d\n", vrailMode);
					tester->DLogFailMessage(slot, channel, 1, "", msg);
					overall_result = false;
                }

            //------Check Positive Voltage Rail -------
            //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
            qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, (VrngeMax[QFVI_VRNGE_25V]));
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

            if (EVt_CONNECTED_TO_TESTER)
            {
                qfvi->Measure(slot, channel, &measureVrail_pos, 1, 10e-6);
            }
            else
            {
                measureVrail_pos = Prail;
            }

            snprintf(msg, sizeof(msg), "QFVI %s Config Positive Rail", rngmsg);

			testID = TESTID(rail_config);
			tolerance = Get_RailTolerance(Prail, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureVrail_pos,
					Prail - tolerance,
					Prail + tolerance,
					U_V, "", slot, channel);

            //------Check Negative Voltage Rail -------
            //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
            qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, (VrngeMax[QFVI_VRNGE_25V]));
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

            if (EVt_CONNECTED_TO_TESTER)
            {
                qfvi->Measure(slot, channel, &measureVrail_neg, 1, 10e-6);
            }
            else
            {
                measureVrail_neg = Nrail;
            }

            snprintf(msg, sizeof(msg), "QFVI %s Config Negative Rail", rngmsg);

            tolerance = Get_RailTolerance(Nrail, vmax, GuardBand);
			overall_result &= tester->DLog(AUTONUM, msg, measureVrail_neg,
					Nrail - tolerance,
					Nrail + tolerance,
					U_V, "", slot, channel);

            qfvi-> SetPowerRails(slot, channel, -1.0, 1.0);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            qfvi -> WaitForRailsReady(slot, channel);


        } //rail_config

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);


    }


  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      for (vrange = QFVI_VRNGE_60V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           vmax = VrngeMax[vrange];

                 //------Test Positive and Negative Voltages -------
                 for (points = 1 ; points <= NumberPoints ; points++)
                   {
                        if (RESET_PUSHED()) break;

                        forceV = (vmax / double(NumberPoints)) * double(points);
                        testID = TESTID(points+3);

                        //Set The Rail Supplies
                        if (forceV > 25.0) 
                            {
                                //------Test Positive Voltages -------
                                vrail_pos = forceV;
                                vrail_neg = 0.0;
                                Prail = vrail_pos + 10.0;
                                Nrail = vrail_neg - 10.0;

                                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
								qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                                qfvi -> WaitForRailsReady(slot, channel);

                                vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);

                                if (vrailMode == 0) // Balance Mode +/- 35V
                                    {
                                        Prail = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                                        Nrail = (-1.0) * qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                                    }
                                else if (vrailMode == 1) // +10V/-70V Mode
                                    {
                                        Prail = +10.0;
                                        Nrail = (-1.0) * (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                    }
                                else if (vrailMode == 2) // +70V/-10V Mode
                                    {
                                        Prail = (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                        Nrail = -10.0;
                                    }
                                else 
                                    {
                                        // SPR 126072:  Print a message, and datalog a
                                        // fail for this channel, if rail mode is
                                        // incorrect.  Datalogging a failing value using
                                        // DiagCriteriaFlt::between() would be
                                        // considered conditional datalogging, and would
                                        // cause a conditional data record to be written
                                        // to the STDF.
                                        snprintf(msg, sizeof(msg), "Rail set to incorrect mode Rail Mode %d\n", vrailMode);
										tester->DLogFailMessage(slot, channel, 2, "", msg);
										overall_result = false;

                                    }
                                //printf("PRail set to %f NRail set to %f\n", vrail_pos, vrail_neg);

                                //------Check Positive Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_pos, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_pos = Prail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +70V,-10V Config Program Positive Rail");
								tolerance = Get_RailTolerance(Prail, vmax, GuardBand);
								overall_result &= tester->DLog(testID, msg, measureVrail_pos,
										Prail - tolerance,
										Prail + tolerance,
										U_V, "", slot, channel);

                                //------Check Negative Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_neg, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_neg = Nrail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +70V,-10V Config Program Negative Rail");

								tolerance = Get_RailTolerance(Nrail, vmax, GuardBand);
								overall_result &= tester->DLog(AUTONUM, msg, measureVrail_neg,
										Nrail - tolerance,
										Nrail + tolerance,
										U_V, "", slot, channel);

                                //------Test Negative Voltages -------
                                vrail_pos = 0.0;
                                vrail_neg = -forceV;
                                Prail = vrail_pos + 10.0;
                                Nrail = vrail_neg - 10.0;

                                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
								qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                                qfvi -> WaitForRailsReady(slot, channel);

                                vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);

                                if (vrailMode == 0) // Balance Mode +/- 35V
                                    {
                                        Prail = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                                        Nrail = (-1.0) * qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                                    }
                                else if (vrailMode == 1) // +10V/-70V Mode
                                    {
                                        Prail = +10.0;
                                        Nrail = (-1.0) * (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                    }
                                else if (vrailMode == 2) // +70V/-10V Mode
                                    {
                                        Prail = (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                        Nrail = -10.0;
                                    }
                                else 
                                    {
                                        // SPR 126072:  Print a message, and datalog a
                                        // fail for this channel, if rail mode is
                                        // incorrect.  Datalogging a failing value using
                                        // DiagCriteriaFlt::between() would be
                                        // considered conditional datalogging, and would
                                        // cause a conditional data record to be written
                                        // to the STDF.
                                        snprintf(msg, sizeof(msg), "Rail set to incorrect mode Rail Mode %d\n", vrailMode);
										tester->DLogFailMessage(slot, channel, 3, "", msg);
										overall_result = false;

                                    }
                                //printf("PRail set to %f NRail set to %f\n", vrail_pos, vrail_neg);

                                //------Check Positive Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_pos, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_pos = Prail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +10V,-70V Config Program Positive Rail");

								tolerance = Get_RailTolerance(Prail, vmax, GuardBand);
								overall_result &= tester->DLog(AUTONUM, msg, measureVrail_pos,
										Prail - tolerance,
										Prail + tolerance,
										U_V, "", slot, channel);

                                //------Check Negative Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_neg, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_neg = Nrail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +10V,-70V Config Program Negative Rail");

								tolerance = Get_RailTolerance(Nrail, vmax, GuardBand);
								overall_result &= tester->DLog(AUTONUM, msg, measureVrail_neg,
										Nrail - tolerance,
										Nrail + tolerance,
										U_V, "", slot, channel);

                            }
                        else
                            {
                                vrail_pos = forceV;
                                vrail_neg = -forceV;
                                Prail = vrail_pos + 10.0;
                                Nrail = vrail_neg - 10.0;

                                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
								qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                                qfvi -> WaitForRailsReady(slot, channel);

                                vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, channel);

                                if (vrailMode == 0) // Balance Mode +/- 35V
                                    {
                                        Prail = qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS);
                                        Nrail = (-1.0) * qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG);
                                    }
                                else if (vrailMode == 1) // +10V/-70V Mode
                                    {
                                        Prail = +10.0;
                                        Nrail = (-1.0) * (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                    }
                                else if (vrailMode == 2) // +70V/-10V Mode
                                    {
                                        Prail = (qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_NEG) + qfvi->GetPowerSupplyProgrammedVoltage (slot, channel, QFVI_RAIL_POS));
                                        Nrail = -10.0;
                                    }
                                else 
                                    {
                                        // SPR 126072:  Print a message, and datalog a
                                        // fail for this channel, if rail mode is
                                        // incorrect.  Datalogging a failing value using
                                        // DiagCriteriaFlt::between() would be
                                        // considered conditional datalogging, and would
                                        // cause a conditional data record to be written
                                        // to the STDF.
                                        snprintf(msg, sizeof(msg), "Rail set to incorrect mode Rail Mode %d\n", vrailMode);
										tester->DLogFailMessage(slot, channel, 4, "", msg);
										overall_result = false;

                                    }
                                //printf("PRail set to %f NRail set to %f\n", vrail_pos, vrail_neg);

                                //------Check Positive Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_pos, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_pos = Prail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +35V,-35V Config Program Positive Rail");

								tolerance = Get_RailTolerance(Prail, vmax, GuardBand);
								overall_result &= tester->DLog(testID, msg, measureVrail_pos,
										Prail - tolerance,
										Prail + tolerance,
										U_V, "", slot, channel);

                                //------Check Negative Voltage Rail -------
                                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                                qfvi-> SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL, vmax);
								qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                                if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi->Measure(slot, channel, &measureVrail_neg, 1, 10e-6);
                                }
                                else
                                {
                                    measureVrail_neg = Nrail;
                                }

                                snprintf(msg, sizeof(msg), "QFVI +35V,-35V Config Program Negative Rail");

								tolerance = Get_RailTolerance(Nrail, vmax, GuardBand);
								overall_result &= tester->DLog(AUTONUM, msg, measureVrail_neg,
										Nrail - tolerance,
										Nrail + tolerance,
										U_V, "", slot, channel);


                            }

                   }//points

        }//vranges

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

  }//channel

  // Initialize board
  qfvi-> BoardInit(slot);

  //SPR 122914 Display meassage indicating program terminated early
  //SPR 126072 Display as a message, not a test title.
	if (!overall_result)
		tester->DLogTestMessage(0, "qfvi_ck: Terminated early due to rail power failures");

  // SPR 121212 fix for continue testing on another slot
  //return Logger.getTestResult();
	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // RailTest(Slot)*/

