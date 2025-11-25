
//******************************************************************************
//
//  Module : BandwidthTest.cxx
//  Purpose: Source file for BandwidthTest
//
// Revision History:
//   20110727 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110621 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//   20140912 SPR 155033 Andrew Tracy
//      Increase voltage ramp on faster slew rates to improve accuracy of test.
//      Corrected sample interval.
//
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "../testscape/Source/IDrivers/Qfvi/QfviIDriver.h"

extern bool g_sysPhx;

struct bandwidth_rise_time
{
  double bandwidth;
  double sample_interval;
  double voltage;
};

#define FIFO_SIZE 200

double slew_rate(double data[], int data_size, double sample_rate, double voltage);

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
// FPVI and FPVIx use different external trigger function.
static bool isFPVI = false;
using namespace LTXC::PHX_FPVI::SEG1;

namespace BANDWIDTH{
    unsigned int seg1 = 1;
    // For a single resource, add a shift value to include resource information to register's address
    unsigned int RsrcShft = 13;

    void MeasureSetup(UINT slot, UINT pin, int samples, double period, double vRange) {
        StiQfviBoard* testHeadBoard = QfviGetTestHeadBoard (slot);
        // Set FPVI::CH_CSR1::SAMPLE_ST and FPVI::CH_CSR1::Meas_err
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR1;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, 0x5000);
        // Set FPVI::CH_CSR::FIFO_RST
        addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, 0x2);
        
        ULONG timeCount = (ULONG) (0.001 * 33000000.0);    // 33 MHz per tick.
        int timeOut = (timeCount & 0xffffff) | 0x800000;
        // Set FPVI::GATE_TIME
        addr = ((pin-1) << RsrcShft) | FPVI::GATE_TIME;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, timeOut);
        
        // Set FPVI::CH_MMODE
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, 0x600);
        
        // Set FPVI::MEAS_GATE
        int eventData = (FPVI::MEAS_GATE_MEAS_SYNC_TRG_SEL_WE | ((pin-1) << FPVI::MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET)) |
                        (FPVI::MEAS_GATE_GATE_ON_MODE_WE | (0x6 << FPVI::MEAS_GATE_GATE_ON_MODE_OFFSET)) |
                        (FPVI::MEAS_GATE_SYNC_TRG_SEL_WE | ((pin-1) << FPVI::MEAS_GATE_SYNC_TRG_SEL_OFFSET));
        addr = ((pin-1) << RsrcShft) | FPVI::MEAS_GATE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, eventData);
        
        // Set FPVI::CH_MDLY
        int delay = period / QFVI_SAMPLE_PERIOD_RESOLUTION;// QFVI_SAMPLE_PERIOD_RESOLUTION = 30e-9
        if (delay > 110) 
          delay -= 110;
        else 
          delay = 0;
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MDLY;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, delay);
      
        // set FPVI::MSMPL_REQ
        unsigned int segBusRegValue(0);
        unsigned int chMsmplValue(0);
        chMsmplValue = samples;
        
        QFVI_RANGES measureRange(QFVI_RANGE_60V);
        if(vRange == 5.0)
          measureRange = QFVI_RANGE_5V;
        else if(vRange == 10.0)
          measureRange = QFVI_RANGE_10V;
        else if(vRange == 25.0)
          measureRange = QFVI_RANGE_25V;
        else if(vRange == 60.0)
          measureRange = QFVI_RANGE_60V;
        testHeadBoard->AddMeasureTag(pin-1, QFVI_MODE_VOLTAGE, measureRange, chMsmplValue);
      
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MSMPL;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, chMsmplValue);
        
        addr = ((pin-1) << RsrcShft) | FPVI::MSMPL_REQ;
        segBusRegValue |= FPVI::MSMPL_REQ_ARM_WE | FPVI::MSMPL_REQ_ARM;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, segBusRegValue);
        
        unsigned int statusAdcBusy = 0;
        if(EVt_CONNECTED_TO_TESTER){
          while(!statusAdcBusy)
            statusAdcBusy = PhxXAdapterUtils::PhxReadReg(FPVI::STATUS, slot, seg1) & FPVI::STATUS_ADC_BUSY;
        }
    }
};

void loadBandwidthTestParams()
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
	if(tester->GParmExists("IsFPVI")){
		isFPVI = tester->GetGParmInt("IsFPVI");
	}
}

//------------------------------------------------------------------------------

CCV_STATE BandwidthTest( UINT slot)
{
  loadBandwidthTestParams();
  int channel;
  char msg[128];
  int i;
  StiQfvi *qfvi;
  double measured_data[FIFO_SIZE];
  bool overall_result = true;
  double slew, min_lim, max_lim;


  /*  
    SPR 155033 
    Changed sample interval from 1.25us to 3.33us to match hardware specs
    Added voltage level to program
  */
  static struct bandwidth_rise_time brt1[] =
  {
    {5000,   0.00000450, 5.0}, 
    {10000,  0.00000333, 5.0},
    {20000,  0.00000333, 10.0},
    {40000,  0.00000333, 25.0},
    {80000,  0.00000333, 25.0},
    {160000, 0.00000333, 60.0},
    {0,      0.0}
  };

  /* Get the OP variables */
  Get_OptoolModVars(); 

  tester->DLogTestTitle("qfvi_ck: BandwidthTest");

  qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

  g_sync->syncBusInit(slot);

  // Initialize boards
  qfvi -> BoardInit(slot);
  qfvi -> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  if(g_sysPhx)
  {
	  PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x3000000);
	  PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0xaaaaaaaa);
  }

  for (channel = StartChannel; channel <= EndChannel; channel++)
  {
    if (RESET_PUSHED())
      break;

    // Connect the channel to the CAL bus - Left in for debug JTN
    //qfvi -> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); //K15, K19, K23, or K27 - Left in for debug JTN
    // Connect the channel Force Low to Ground to give the VI a ground reference.
    qfvi -> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    //qfvi -> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); //K6 & K7 - Left in for debug JTN
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

    qfvi -> SetPowerRails(slot, channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
    
    qfvi -> WaitForRailsReady(slot, channel);

    qfvi -> SetIClamps(slot, channel, 0.100, -0.100, 0.500);

    // check bandwidths(KHz) = { 5000, 10000, 20000, 40000, 80000 and 160000 } at compensation = 0.0 in voltage mode
    i = 0;
    do
    {
      switch (i)
      {
      /*  
    SPR 155033 
    Corrected test limits
  */

//	  case 0: min_lim = 5.182103e-3, max_lim = 7.773154e-3; break;
//	  case 1: min_lim = 10.30363e-3, max_lim = 15.45544e-3; break;
//	  case 2: min_lim = 20.06656e-3, max_lim = 30.09985e-3; break;
//	  case 3: min_lim = 41.35515e-3, max_lim = 62.03273e-3; break;
//	  case 4: min_lim = 80.37966e-3, max_lim = 120.5695e-3; break;
//	  case 5: min_lim = 112.8937e-3, max_lim = 263.4186e-3; break;

      // SPR161121
      case 0: min_lim = 5.182103e-3, max_lim = 8.789062e-3; break;
      case 1: min_lim = 10.30363e-3, max_lim = 17.57812e-3; break;
      case 2: min_lim = 20.06656e-3, max_lim = 35.15625e-3; break;
      case 3: min_lim = 41.35515e-3, max_lim = 70.31250e-3; break;
      case 4: min_lim = 80.37966e-3, max_lim = 125.0000e-3; break;
      case 5: min_lim = 112.8937e-3, max_lim = 263.4186e-3; break;
      }
    
    /*  
    SPR 155033 
    Voltage rails and measure range needed to be changed to support new programmed voltages
  */
      qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, brt1[i].voltage);  //added to change range
      if(brt1[i].voltage > 25.0){
        qfvi -> SetPowerRails(slot, channel, 0.0, 60.0);
        qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 60.0);  //added to change range
        qfvi -> WaitForRailsReady(slot, channel);
       
	  }

      if(isFPVI) {
        BANDWIDTH::MeasureSetup(slot, channel, FIFO_SIZE, brt1[i].sample_interval, brt1[i].voltage);
      }
      else {
        qfvi -> PulseSetup(slot, channel, 0.001, QFVI_SYNCBUS, QFVI_EDGE, (SYNCBUS_LINE) (channel - 1));
        qfvi -> MeasureSetup(slot, channel, QFVI_ASYNC_TRIGGER, FIFO_SIZE, brt1[i].sample_interval,(SYNCBUS_LINE)(channel-1), TRUE);
      }
      
	  qfvi -> SetVoltage(slot, channel,  brt1[i].voltage,  brt1[i].voltage, FALSE);
	  qfvi -> SetBandWidth(slot, channel, brt1[i].bandwidth, 0.0);

	  // set break point before triggering the test ramp at the test bandwidth
      if (!g_sysPhx)
    	g_sync->syncBusCPUTrigger(slot, (SYNCBUS_LINE) (channel-1));
      else
    	PhxXAdapterUtils::generateEvant(slot,(0x1 << (channel-1)));
      qfvi->WaitWithSlotWrite(1000 * 2, slot);
      qfvi -> SetVoltage(slot, channel, 0.0,  brt1[i].voltage, FALSE);

	  if (EVt_CONNECTED_TO_TESTER)
	  {
		  qfvi -> ReadMeasured(slot, channel, &measured_data[0], FIFO_SIZE);
		  slew = slew_rate(&measured_data[0], FIFO_SIZE, brt1[i].sample_interval, brt1[i].voltage);
	  }
	  else
		slew = (max_lim+min_lim)/2;

      sprintf(msg, "Mod2 Bandwidth Test, BW = %.0fKHz, Slew Rate in V/uS", (brt1[i].bandwidth / 1000));
      overall_result &= tester->DLog( (i == 0) ? 0 : AUTONUM, msg, slew,
                                     min_lim, max_lim, U_V, "", slot, channel);
      i++;
    } while (brt1[i].bandwidth != 0);

    qfvi -> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
    qfvi -> WaitForRailsReady(slot, channel);

    //qfvi -> SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); //K15, K19, K23, or K27 - Left in for debug JTN
    qfvi -> SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    //qfvi -> SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER); //K6 & K7 - Left in for debug JTN
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  } // channel

  if(g_sysPhx)
  {
	  PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x2000000);
	  PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0x88888888);
  }

  // set boards to initial state
  g_sync->syncBusInit(slot);
  qfvi -> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);

  return overall_result ? CCV_PASSED : CCV_FAILED;

} // BandwidthTest(UINT Slot)*/

double slew_rate(double data[], int data_size, double sample_rate, double voltage)
{
	/*  The intent of this routine is to calculate the slew rate for a 
		positive edge from an array of digitized data.

		This routine first finds the minimum and maximum voltages from the 
		set of data and then determines the 10% and 90% voltage values.  It 
		then looks through the set of data to find the sample points closes 
		to the 10% and 90% points.  It then uses the two sample points to 
		determine the change in voltage and the indexes to calculate out 
		the change in time.  It then calculates out the slew rate bassed on 
		the change in voltage over the change in time.  It then returns the 
		value to the calling routine in V/uS.  
	*/

	int i, min_index, max_index;
	double min, max, percent_10, percent_90, slew;

/*	// The first thing that I need to do is to find the 10% and 90% points for the given data
	for (min_index = max_index = 0, i = 1; i < data_size; i++)
	{
		if (data[i] < data[min_index])
			min_index = i;
		if (data[i] > data[max_index])
			max_index = i;
	}
	amplitude = (data[max_index] - data[min_index]);
	percent_10 = (amplitude * 0.1) + data[min_index];
	percent_90 = (amplitude * 0.9) + data[min_index];*/

    /*  
    SPR 155033 
    Removed algorithm to determin 10% and 90% point and now use the 
    10% and 90% points of expected value.  This helps remove error due to 
    negitive voltage droop at the start of the test.
  */
    
    percent_10 = voltage * 0.1;
    percent_90 = voltage * 0.9;
	// Now I need to find the indexes of the data closes to the 10% and 90% points.
	for (min_index = max_index = 0, i = 1; i < data_size; i++)
	{
		if (fabs(percent_10 - data[i]) < fabs(percent_10 - data[min_index]))
			min_index = i;
		if (fabs(percent_90 - data[i]) < fabs(percent_90 - data[max_index]))
			max_index = i;
	}
	min = data[min_index];
	max = data[max_index];

	// calculate out the slew rate in V/uS
	slew = ((max - min) / ((max_index - min_index) * sample_rate)) / 1e6;

	return slew;
}
