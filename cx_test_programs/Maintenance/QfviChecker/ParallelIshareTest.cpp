//******************************************************************************
//
//  Module : ParallelIshareTest.cxx
//  Purpose: Source file for ParallelIshareTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110620 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     TestID's conflicts fixed.
//   20110429 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

static UINT g_pmuChan1 = VI_CHAN1;

//------------------------------------------------------------------------------
CCV_STATE ParallelIshareTest( UINT slot )
{
  int channel;
  double vrail_pos;
  double vrail_neg;

  int setup_time = 15;

  double measureV = 0.0;
  char msg[256];

  double measured1;
  double prog_voltage;
  double measured_array[10];
  int parallel_channel;
  int master_channel = 0;
  int number_channels = 0;
  int start_channel = 0, end_channel = 0;
  double Iload, currNom;
  double Rssba = 200000.0; // 200K ohm resistor on the SSBA

	bool overall_result = true;
	int testID;

// ///////
  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Parallel_Ishare_Test");

  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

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

  /* connect the SSBA to a 200K ohm resistor on the SBA via the CAL bus and ground LF. */
  if (g_sysPhx)
  {
	  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
	  sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); //SSBA relay K21 (200K ohm resistor)
  }
  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);     //SSBA relay K14

  /* Connect the QFVI to the CAL bus and GND reference */
  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
 
  prog_voltage = 40.0; //Programmed Voltage; SPR 121680 change FV to 40.0V so the current load will be 200uA

  for ( parallel_channel = 1 ; parallel_channel <= 4 ; parallel_channel++)
  {
      if (RESET_PUSHED())
          break;

      switch (parallel_channel) 
      {
      case 1:
          /* Channel 1 Master, Channels 2 slave */
          {
              master_channel= 1;
              start_channel = 1;
              end_channel = 2;
              number_channels = 1;
          }
          break;
      case 2:
          /* Channel 1 Master, Channels 2&3 slaves */
          {
              master_channel= 1;
              start_channel = 1;
              end_channel = 3;
              number_channels = 2;
          }
          break;
      case 3:
          /* Channel 1 Master, Channels 2-4 slaves */
          {
              master_channel= 1;
              start_channel = 1;
              end_channel = 4;
              number_channels = 3;
          }
          break;
      case 4:
          /* Channel 3 Master, Channel 4 slave */
          {
              master_channel= 3;
              start_channel = 3;
              end_channel = 4;
              number_channels = 1;
          }
          break;
      }


      /* connect the channels to GND via the CAL bus. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      /* connect the channels Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          if (master_channel == 1) 
              {
                    switch (channel) 
                        {
                            case 2:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_2, 0x0003);
                                    break;
                            case 3:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_3, 0x0003);
                                    break;
                            case 4:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0003);
                                    break;
                        }
               }
          else if (master_channel == 3) 
              {
                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x000c);
               }

      }

      /* Setup Clamp and Compensation on channels to be in Parallel Ishare */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          // Set Band Width (BW) and Cap Compensation (CC) gain
          qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

          // Set Clamps; SPR 121680 change FV to 40.0V so the current load will be 200uA
          qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
          qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));
      }


      /* Setup the rails on the channels to be in Parallel Ishare */
      vrail_pos = 40.0; // SPR 121680 change FV to 40.0V so the current load will be 200uA
      vrail_neg = -0.0; // SPR 121680 change FV to 40.0V so the current load will be 200uA

      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
          qfvi-> WaitForRailsReady(slot, channel);
      }

	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);


      /* Setup measure voltage on the channels to be in Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
          qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, (VrngeMax[QFVI_VRNGE_60V])); //SPR 121680 change FV to 40.0V so the current load will be 200uA

      Iload = (prog_voltage / Rssba);
      currNom = Iload / (number_channels + 1); // current / number of channels

      /* Setup force voltage on the channels to be in Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
          qfvi-> SetVoltage(slot, channel, prog_voltage, (VrngeMax[QFVI_VRNGE_60V]), QFVI_AMP_METER_COMP_OFF); //SPR 121680 change FV to 40.0V so the current load will be 200uA

      /* Gate ON on the channels to be in Parallel Ishare*/
      for ( channel = start_channel ; channel <= end_channel ; channel++)
          qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

      /* Measure Voltage on the channels to be in Parallel Ishare. */
      // Use different TestID's for different parallel channel combinations

      for ( channel = start_channel ; channel <= end_channel ; channel++)
        {
          if (EVt_CONNECTED_TO_TESTER)
              {
                  qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
              }
          else
                  measureV = prog_voltage;

          //snprintf(msg, sizeof(msg), "Force V Measure V Parallel Ishare");
          snprintf(msg, sizeof(msg), "Force V Measure V Parallel Ishare into %4.1f K ohms", Rssba/1000.0);

		testID = (200000 * number_channels) + 10000;
		overall_result &= tester->DLog(testID, msg, measureV,
				prog_voltage * 0.95,
				prog_voltage * 1.05,
				U_V, "", slot, channel);
        }

      /* Setup measure current on the channels to be in Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
          qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, (IrngeMax[QFVI_IRNGE_500UA])); //SPR 121680 change FV to 40.0V so the current load will be 200uA

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

      measured1 = 0.0;
      for ( channel = 0; channel <= 5 ; channel++)
          measured_array[channel] = 0.0;

      /* Measure current on the channels to be in Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          if (EVt_CONNECTED_TO_TESTER)
              {
                  qfvi->Measure(slot, channel, &measured_array[channel], 1, 10e-6);
          }
          else
          {
              measured_array[channel] = currNom;
          }
          snprintf(msg, sizeof(msg), "Measured I");
          measured1 =  measured1 + measured_array[channel];

		testID = (200000 * number_channels) + 20000 + (1000 * number_channels);
          switch (number_channels) 
          {
          case 1:
              /* 1 Master, Channel 1 slave */
			overall_result &= tester->DLog(testID, msg, measured_array[channel],
					currNom * 0.80,
					currNom * 1.20,
					U_A, "", slot, channel);
              break;
          case 2:
              /* 1 Master, 2 slaves */
			overall_result &= tester->DLog(testID, msg, measured_array[channel],
					currNom * 0.80,
					currNom * 1.20,
					U_A, "", slot, channel);
              break;
          case 3:
              /* 1 Master, 3 slaves */
			  overall_result &= tester->DLog(testID, msg, measured_array[channel],
					  currNom * 0.80,
					  currNom * 1.20,
					  U_A, "", slot, channel);
              break;
          }

      }

      /* Calculate total current from all the channels. */
      currNom = Iload;

	testID = (200000 * number_channels) + 30000;
      snprintf(msg, sizeof(msg), "Total Measured I Calculated");

      switch (parallel_channel) 
      {
      case 1:
          /* Channel 1 Master, Channels 2 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Chan 2 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 2:
          /* Channel 1 Master, Channels 2&3 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Chan 2&3 Slaves");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 3:
          /* Channel 1 Master, Channels 2-4 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Chan 2-4 Slaves");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 4:
          /* Channel 3 Master, Channel 4 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan3 Master Chan 4 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      }

      /* Gate OFF on the channels to be in Parallel Ishare*/
      for ( channel = start_channel ; channel <= end_channel ; channel++)
          qfvi-> GateOff(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      /* Setup the rails on the channels to be in Parallel Ishare */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
      }

	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

      /* disconnect the channels Parallel Ishare. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
          if (master_channel == 1) 
              {
                    switch (channel) 
                        {
                            case 2:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_2, 0x0002);
                                    break;
                            case 3:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_3, 0x0002);
                                    break;
                            case 4:
                                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0002);
                                    break;
                        }
               }
          else if (master_channel == 3) 
              {
                    qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0008);
               }

      }


      /* disconnect the channels to GND via the CAL bus. */
      for ( channel = start_channel ; channel <= end_channel ; channel++)
      {
	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
          qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  }


  /* Disconnect the QFVI to the CAL bus and GND reference */
	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

  /* Disconnect the SSBA to a 200K ohm resistor on the SBA via the CAL bus and ground LF. */
  if (g_sysPhx)
  {
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); //SSBA relay K21 (200K ohm resistor)
  }
  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);     //SSBA relay K14

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

    // Initialize board
    qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

    // Initialize SBA board
    if (!g_sysPhx)
  	  sba->BoardInit(sbaSlot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ParallelIshareTest(UINT Slot)*/

//------------------------------------------------------------------------------
CCV_STATE ParallelIshareTestQFVIx( UINT slot )
{
  int channel;
  double vrail_pos;
  double vrail_neg;

  int setup_time = 15;

  double measureV = 0.0;
  char msg[256];

  double measured1;
  double prog_voltage;
  double measured_array[10];
  UINT shared_channels[9];
  int parallel_channel;
  int master_channel = 0;
  int number_channels = 0;
  double Iload, currNom;
  double Rssba = 20000.0; // 20K ohm resistor on the SSBA

	bool overall_result = true;
	int testID;

// ///////
  /* Get the OP variables */
  Get_OptoolModVars();

	tester->DLogTestTitle("qfvi_ck: Parallel_Ishare_Test");

  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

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

  /* connect the THCTL to a 200K ohm resistor on the SBA via the CAL busF. */
  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000); // BHF_20K
  g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // connecting ForceLow to GND

  /* Connect the QFVIx to the CAL bus */
  PhxXAdapterUtils::controlXAdapterCalRelays(slot,
		  true,  // force_hi,
		  false, // sense_hi,
		  true,  // force_low,
		  false, // sense_low,
		  false  // guard_hi
  );

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  prog_voltage = 16.0; //Programmed Voltage; SPR 161987 change FV to 16.0V so the current load will be 800uA

  for ( parallel_channel = 1; parallel_channel <= 14; parallel_channel++)
  {
      if (RESET_PUSHED())
          break;

      switch (parallel_channel)
      {
      case 1:
          /* Channel 1 Master, Channels 2 slave */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 2;
              number_channels = 2;
          }
          break;
      case 2:
          /* Channel 3 Master, Channels 4 slave */
          {
              master_channel= 3;
              shared_channels[0] = 3;
              shared_channels[1] = 4;
              number_channels = 2;
          }
          break;
      case 3:
          /* Channel 5 Master, Channels 6 slave */
          {
              master_channel= 5;
              shared_channels[0] = 5;
              shared_channels[1] = 6;
              number_channels = 2;
          }
          break;
      case 4:
          /* Channel 7 Master, Channels 8 slave */
          {
              master_channel= 7;
              shared_channels[0] = 7;
              shared_channels[1] = 8;
              number_channels = 2;
          }
          break;
      case 5:
          /* Channel 1 Master, Channels 2-4 slaves */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 2;
              shared_channels[2] = 3;
              shared_channels[3] = 4;
              number_channels = 4;
          }
          break;
      case 6:
          /* Channel 5 Master, Channels 6-8 slaves */
          {
              master_channel= 5;
              shared_channels[0] = 5;
              shared_channels[1] = 6;
              shared_channels[2] = 7;
              shared_channels[3] = 8;
              number_channels = 4;
          }
          break;
      case 7:
          /* Channel 1 Master, Channel 5 slave */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 5;
              number_channels = 2;
          }
          break;
      case 8:
          /* Channel 2 Master, Channel 6 slave */
          {
              master_channel= 2;
              shared_channels[0] = 2;
              shared_channels[1] = 6;
              number_channels = 2;
          }
          break;
      case 9:
          /* Channel 3 Master, Channel 7 slave */
          {
              master_channel= 3;
              shared_channels[0] = 3;
              shared_channels[1] = 7;
              number_channels = 2;
          }
          break;
      case 10:
          /* Channel 4 Master, Channel 8 slave */
          {
              master_channel= 4;
              shared_channels[0] = 4;
              shared_channels[1] = 8;
              number_channels = 2;
          }
          break;
      case 11:
          /* Channel 1 Master, Channels 2,5,6 slaves */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 2;
              shared_channels[2] = 5;
              shared_channels[3] = 6;
              number_channels = 4;
          }
          break;
      case 12:
          /* Channel 3 Master, Channels 4,7,8 slaves */
          {
              master_channel= 3;
              shared_channels[0] = 3;
              shared_channels[1] = 4;
              shared_channels[2] = 7;
              shared_channels[3] = 8;
              number_channels = 4;
          }
          break;
      case 13:
          /* Channel 1 Master, Channels 2-8 slaves */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 2;
              shared_channels[2] = 3;
              shared_channels[3] = 4;
              shared_channels[4] = 5;
              shared_channels[5] = 6;
              shared_channels[6] = 7;
              shared_channels[7] = 8;
              number_channels = 8;
          }
          break;
      case 14:
          /* Channel 1 Master, Channels 2,3,5,6,7 slaves */
          {
              master_channel= 1;
              shared_channels[0] = 1;
              shared_channels[1] = 2;
              shared_channels[2] = 3;
              shared_channels[4] = 5;
              shared_channels[5] = 6;
              shared_channels[6] = 7;
              number_channels = 6;
          }
          break;
      }


//      /* connect the master channel to GND via the CAL bus. */
//      qfvi->SetRelays(slot, master_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
//      qfvi->SetRelays(slot, master_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      /* connect the channels to GND via the CAL bus. */
      for ( int i = 0 ; i < number_channels; i++)
      {
          qfvi->SetRelays(slot, shared_channels[i], QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, shared_channels[i], QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


      /* connect the channels Parallel Ishare. */
      int iShareL = 0;
      int iShareH = 0;
      for ( int i = 1 ; i < number_channels; i++) // for slave channels
      {
    	  channel = shared_channels[i];
    	  if (master_channel == 1)
    	  {
    		  switch (channel)
    		  {
    		  case 2:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_2, 0x0003);
    			  iShareL |= 0x0900;
    			  break;
    		  case 3:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_3, 0x0003);
    			  iShareL |= 0x0090;
    			  break;
    		  case 4:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0003);
    			  iShareL |= 0x0009;
    			  break;
    		  case 5:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_5, 0x0003);
    			  iShareH |= 0x9000;
    			  break;
    		  case 6:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0003);
    			  iShareH |= 0x0900;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0003);
    			  iShareH |= 0x0090;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0003);
    			  iShareH |= 0x0009;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 2)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0003);
			  iShareH |= 0x0a00;
    	  }
    	  else if (master_channel == 3)
    	  {
    		  switch (channel)
    		  {
    		  case 4:
        		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0003);
    			  iShareL |= 0x000b;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0003);
    			  iShareH |= 0x00b0;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0003);
    			  iShareH |= 0x000b;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 4)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0003);
			  iShareH |= 0x000c;
    	  }
    	  else if (master_channel == 5)
    	  {
    		  switch (channel)
    		  {
    		  case 6:
        		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0003);
    			  iShareH |= 0x0d00;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0003);
    			  iShareH |= 0x00d0;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0003);
    			  iShareH |= 0x000d;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 7)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0003);
			  iShareH |= 0x000f;
    	  }
      }
      if (iShareL != 0)
    	  qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, iShareL);
      if (iShareH != 0)
    	  qfvi->WriteRegister (slot, QFVI_RLY_CAL_I_H, iShareH);

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      /* Setup Clamp and Compensation on channels to be in Parallel Ishare */
      for ( int i = 0 ; i < number_channels; i++)
      {
          // Set Band Width (BW) and Cap Compensation (CC) gain
          qfvi-> SetBandWidth(slot, shared_channels[i], 5000.0, 0.0); // Set BW to 5K, CC to 0

          // Set Clamps; SPR 121680 change FV to 40.0V so the current load will be 200uA
          qfvi-> SetIClamps(slot, shared_channels[i], 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
      }


      /* Setup the rails on the channels to be in Parallel Ishare */
      vrail_pos = 20.0;
      vrail_neg = -20.0;

      for ( int i = 0 ; i < number_channels; i++)
      {
          qfvi-> SetPowerRails(slot, shared_channels[i], vrail_neg, vrail_pos);
          qfvi-> WaitForRailsReady(slot, shared_channels[i]);
      }

	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);


      /* Setup measure voltage on the channels to be in Parallel Ishare. */
      for ( int i = 0 ; i < number_channels; i++)
          qfvi-> SetMeasure(slot, shared_channels[i], QFVI_MODE_VOLTAGE, (VrngeMax[QFVI_VRNGE_60V])); //SPR 121680 change FV to 40.0V so the current load will be 200uA

      Iload = (prog_voltage / Rssba);
      currNom = Iload / (number_channels); // current / number of channels

      /* Setup force voltage on the channels to be in Parallel Ishare. */
      for ( int i = 0 ; i < number_channels; i++)
          qfvi-> SetVoltage(slot, shared_channels[i], prog_voltage, (VrngeMax[QFVI_VRNGE_60V]), QFVI_AMP_METER_COMP_OFF); //SPR 121680 change FV to 40.0V so the current load will be 200uA

      /* Gate ON on the channels to be in Parallel Ishare*/
      for ( int i = 0 ; i < number_channels; i++)
          qfvi-> GateOn(slot, shared_channels[i]);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

      /* Measure Voltage on the channels to be in Parallel Ishare. */
      // Use different TestID's for different parallel channel combinations

      for ( int i = 0 ; i < number_channels; i++)
      {
    	  if (EVt_CONNECTED_TO_TESTER)
    	  {
    		  qfvi->Measure(slot, shared_channels[i], &measureV, 1, 10e-6);
    	  }
    	  else
    		  measureV = prog_voltage;

    	  //snprintf(msg, sizeof(msg), "Force V Measure V Parallel Ishare");
    	  snprintf(msg, sizeof(msg), "Force V Measure V Parallel Ishare into %4.1f K ohms", Rssba/1000.0);

    	  testID = (200000 * number_channels) + 10000;
    	  overall_result &= tester->DLog(testID, msg, measureV,
    			  prog_voltage * 0.95,
    			  prog_voltage * 1.05,
    			  U_V, "", slot, shared_channels[i]);
      }

      /* Setup measure current on the channels to be in Parallel Ishare. */
      for ( int i = 0 ; i < number_channels; i++)
          qfvi-> SetMeasure(slot, shared_channels[i], QFVI_MODE_CURRENT, (IrngeMax[QFVI_IRNGE_500UA]));

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

      measured1 = 0.0;
      for ( channel = 0; channel <= 9 ; channel++)
          measured_array[channel] = 0.0;

      /* Measure current on the channels to be in Parallel Ishare. */
      for ( int i = 0 ; i < number_channels; i++)
      {
          if (EVt_CONNECTED_TO_TESTER)
              {
                  qfvi->Measure(slot, shared_channels[i], &measured_array[shared_channels[i]], 1, 10e-6);
          }
          else
          {
              measured_array[shared_channels[i]] = currNom;
          }
          snprintf(msg, sizeof(msg), "Measured I");
          measured1 =  measured1 + measured_array[shared_channels[i]];

		testID = (200000 * number_channels) + 20000 + (1000 * (number_channels - 1));
          switch (number_channels)
          {
          case 2:
              /* 1 Master, Channel 1 slave */
			overall_result &= tester->DLog(testID, msg, measured_array[shared_channels[i]],
					currNom * 0.80,
					currNom * 1.20,
					U_A, "", slot, shared_channels[i]);
              break;
          case 3:
              /* 1 Master, 2 slaves */
			overall_result &= tester->DLog(testID, msg, measured_array[shared_channels[i]],
					currNom * 0.80,
					currNom * 1.20,
					U_A, "", slot, shared_channels[i]);
              break;
          case 4:
              /* 1 Master, 3 slaves */
			  overall_result &= tester->DLog(testID, msg, measured_array[shared_channels[i]],
					  currNom * 0.80,
					  currNom * 1.20,
					  U_A, "", slot, shared_channels[i]);
              break;
          case 6:
              /* 1 Master, 5 slaves */
			  overall_result &= tester->DLog(testID, msg, measured_array[shared_channels[i]],
					  currNom * 0.80,
					  currNom * 1.20,
					  U_A, "", slot, shared_channels[i]);
              break;
          case 8:
              /* 1 Master, 7 slaves */
			  overall_result &= tester->DLog(testID, msg, measured_array[shared_channels[i]],
					  currNom * 0.80,
					  currNom * 1.20,
					  U_A, "", slot, shared_channels[i]);
              break;
          }
      }

      /* Calculate total current from all the channels. */
      currNom = Iload;

	testID = (200000 * number_channels) + 30000;
      snprintf(msg, sizeof(msg), "Total Measured I Calculated");

      switch (parallel_channel)
      {
      case 1:
          /* Channel 1 Master, Channels 2 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Chan 2 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 2:
          /* Channel 3 Master, Channels 4 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan3 Master Chan 4 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 3:
          /* Channel 5 Master, Channel 6 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan5 Master Chan 6 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 4:
          /* Channel 7 Master, Channel 8 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan7 Master Chan 8 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 5:
          /* Channel 1 Master, Channels 2-4 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Channnels 2,3,4 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 6:
          /* Channel 5 Master, Channels 6-8 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan5 Master Channnels 6,7,8 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 7:
          /* Channel 1 Master, Channel 5 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Chan 5 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 8:
          /* Channel 2 Master, Channel 6 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan2 Master Chan 6 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 9:
          /* Channel 3 Master, Channel 7 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan3 Master Chan 7 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 10:
          /* Channel 4 Master, Channel 8 slave */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan4 Master Chan 8 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 11:
          /* Channel 1 Master, Channels 2,5,6 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Channnels 2,5,6 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 12:
          /* Channel 3 Master, Channels 4,7,8 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan3 Master Channnels 4,7,8 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 13:
          /* Channel 1 Master, Channels 2-8 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Channnels 2-8 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      case 14:
          /* Channel 1 Master, Channels 2,3,5,6,7 slaves */
          snprintf(msg, sizeof(msg), "Total Measured I Calculated Parallel Ishare Chan1 Master Channnels 2,3,5,6,7 Slave");
		overall_result &= tester->DLog(testID, msg, measured1,
				currNom * 0.80,
				currNom * 1.20,
				U_A, "", slot, master_channel);
          break;
      }

      /* Gate OFF on the channels to be in Parallel Ishare*/
      for ( int i = 0 ; i < number_channels; i++)
          qfvi-> GateOff(slot, shared_channels[i]);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      /* Setup the rails on the channels to be in Parallel Ishare */
      for ( int i = 0 ; i < number_channels; i++)
      {
          qfvi-> SetPowerRails(slot, shared_channels[i], -2.5, 2.5);
      }

	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

      iShareL = 0;
      iShareH = 0;
      /* disconnect the channels Parallel Ishare. */
      for ( int i = 1 ; i < number_channels; i++) // for slave channels
      {
    	  channel = shared_channels[i];
    	  if (master_channel == 1)
    	  {
    		  switch (channel)
    		  {
    		  case 2:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_2, 0x0002);
    			  iShareL |= 0x0800;
    			  break;
    		  case 3:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_3, 0x0002);
    			  iShareL |= 0x0080;
    			  break;
    		  case 4:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0002);
    			  iShareL |= 0x0008;
    			  break;
    		  case 5:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_5, 0x0002);
    			  iShareH |= 0x8000;
    			  break;
    		  case 6:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0002);
    			  iShareH |= 0x0800;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0002);
    			  iShareH |= 0x0080;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0002);
    			  iShareH |= 0x0008;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 2)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0002);
			  iShareH |= 0x0800;
    	  }
    	  else if (master_channel == 3)
    	  {
    		  switch (channel)
    		  {
    		  case 4:
        		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_4, 0x0002);
    			  iShareL |= 0x0008;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0002);
    			  iShareH |= 0x0080;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0002);
    			  iShareH |= 0x0008;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 4)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0002);
			  iShareH |= 0x0008;
    	  }
    	  else if (master_channel == 5)
    	  {
    		  switch (channel)
    		  {
    		  case 6:
        		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_6, 0x0002);
    			  iShareH |= 0x0800;
    			  break;
    		  case 7:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_7, 0x0002);
    			  iShareH |= 0x0080;
    			  break;
    		  case 8:
    			  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0002);
    			  iShareH |= 0x0008;
    			  break;
    		  }
    	  }
    	  else if (master_channel == 7)
    	  {
    		  qfvi->WriteRegister (slot, QFVI_GATE_OFF_8, 0x0002);
			  iShareH |= 0x0008;
    	  }
      }
      if (iShareL != 0)
    	  qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, iShareL);
      if (iShareH != 0)
    	  qfvi->WriteRegister (slot, QFVI_RLY_CAL_I_H, iShareH);


      /* connect the channels to GND via the CAL bus. */
      for ( int i = 0 ; i < number_channels; i++)
      {
          qfvi->SetRelays(slot, shared_channels[i], QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
          qfvi->SetRelays(slot, shared_channels[i], QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  }

  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

  /* Disconnect the QFVI to the CAL bus and GND reference */
	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

  /* Disconnect the SSBA to a 20K ohm resistor on the SBA via the CAL bus and ground LF. */
  if (g_sysPhx)
  {
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000); // BHF_20K
	  g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // disconnect ForceLow to GND
  }
  else
  {
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetPmuCalRelay( sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); //SSBA relay K21 (200K ohm resistor)
  }

	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

    // Initialize board
    qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle

    // Initialize SBA board
    if (!g_sysPhx)
  	  sba->BoardInit(sbaSlot);

	return overall_result ? CCV_PASSED : CCV_FAILED;

} // ParallelIshareTestQFVIx(UINT Slot)*/

