//******************************************************************************
//
//  Module : ForceCurrentMeasCurrentCalR.cxx
//  Purpose: Source file for ForceCurrentMeasCurrentCalR
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110628 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//   20110622 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Removed slot and channel information from the comments.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCkGlobal.h"
#include "QfviCk.h"

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  NumberPoints = 1;
static int  GuardBand = 0;
static bool Enable_ForceI_MeasureI_CalR_Test = true;

void loadForceCurrentMeasCurrentCalRParams()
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
	if(tester->GParmExists("GuardBand")){
		GuardBand = tester->GetGParmInt("GuardBand");
	}
	if(tester->GParmExists("Enable_ForceI_MeasureI_CalR_Test")){
		Enable_ForceI_MeasureI_CalR_Test = tester->GetGParmBool("Enable_ForceI_MeasureI_CalR_Test");
	}
}

bool QfviForceCurrentMeasCurrentCalR(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand);

#define TESTID(point, range, isNegative) \
	(200000*(range) + 10000*(point) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceCurrentMeasCurrentCalR( UINT Slot )
{
	loadForceCurrentMeasCurrentCalRParams();
	bool overall_result = true;

	tester->DLogTestTitle("qfvi_ck: ForceI_MeasureI_CalR_Test");

	if (Enable_ForceI_MeasureI_CalR_Test)
		overall_result = QfviForceCurrentMeasCurrentCalR(Slot, StartChannel, EndChannel, NumberPoints, GuardBand);


return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceCurrentMeasCurrentCalR(UINT Slot)*/

//---------------------------------------------------------------------
// QfviForceCurrentMeasCurrentCalR
//---------------------------------------------------------------------

bool QfviForceCurrentMeasCurrentCalR(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand)
{
  int channel;
  int irange;
  int points;
  double imax;
  double forceI;
  double GuardBandMax = (100.0 + (double)GuardBand) / 100.0;
  double GuardBandMin = (100.0 - (double)GuardBand) / 100.0;

  int m_time = 5;
  int rail_time = 30;
  
  double measureI = 0.0;
  char msg[256];

	int testID;
	bool overall_result = true;

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);


  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      /* Connect the channel to the CAL bus*/
      //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_CURRENT);//K8
      qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0030);
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
		qfvi->WaitWithSlotWrite(1000 * m_time, slot);

      // Set the Rail supply voltage to +/-15V
      qfvi-> SetPowerRails(slot, channel, -15.0, 15.0);
		qfvi->WaitWithSlotWrite(1000 * rail_time, slot);

      // Set Compensation  <---- Need to be corrected later
        qfvi-> SetCompensationParams(slot, channel, 0.0,0.0, 0.0);
        qfvi-> SetCompensation(slot, channel, 0.0);

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 100.0e-6, -100.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 15.0, -15.0, (VrngeMax[QFVI_VRNGE_25V]));

        snprintf(msg, sizeof(msg), "Slot %d Force Current DVM Measure Current",slot);
     
        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
          {
             imax = IrngeMax[irange];

             //------Test Irange  at Zero Current -------
             forceI = 0.0;

             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
             qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
             qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * m_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
                 {
                     qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
             }
             else
             {
                    measureI = forceI;
             }

             snprintf(msg, sizeof(msg), "Force I Measure I %f IRange with CAL R", imax);
			 testID = TESTID(0/*points*/, irange, 0/*isNegative*/);
			 overall_result &= tester->DLog(testID, msg, measureI,
					 GuardBandMin * ((forceI - (imax * 0.01))),
					 GuardBandMax * ((forceI + (imax * 0.01))),
					 U_A, "", slot, channel);

			 qfvi-> GateOff(slot, channel);


             //------Test Positive and Negative Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                //------Test Positive Currents -------
                forceI = (imax / double(NumberPoints)) * double(points);

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                    measureI = forceI;
                }

                snprintf(msg, sizeof(msg), "Force I Measure I %f IRange with CAL R", imax);
				testID = TESTID(points, irange, 0/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, measureI,
						GuardBandMin * (forceI * 0.90),
						GuardBandMax * (forceI * 1.10),
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);

                if (forceI > 1.49)
                    {
                        qfvi-> ClearClampAlarms (slot, channel);
						qfvi->WaitWithSlotWrite(1000 * 50, slot);
                    }

                //------Test Negative Currents -------
                forceI = (-1)*((imax / double(NumberPoints)) * double(points));

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                        measureI = forceI;
                }

                snprintf(msg, sizeof(msg), "Force I Measure I %f IRange with CAL R", imax);
				testID = TESTID(points, irange, 1/*isNegative*/);
				overall_result &= tester->DLog(testID, msg, measureI,
						GuardBandMin * (forceI * 1.10),
						GuardBandMax * (forceI * 0.90),
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);


                if (forceI < -1.49)
                    {
                        qfvi-> ClearClampAlarms (slot, channel);
						qfvi->WaitWithSlotWrite(1000 * 50, slot);
                    }

            }//points

        }//iranges

        /* disconnect the channel from the CAL bus and let it float. */
        //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_CURRENT);//K8
        qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0020);
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
		qfvi->WaitWithSlotWrite(1000 * m_time, slot);


  }//channel
    

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, slot);  // Let Power supply rails settle

	return overall_result;
} // end QfviForceCurrentMeasCurrentCalR()

