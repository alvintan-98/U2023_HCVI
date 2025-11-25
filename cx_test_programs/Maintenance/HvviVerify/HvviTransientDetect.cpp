/***************************************************
 * All Rights Reserved
 *
 * HvviTransientDetect.cpp
 * HVVI Transient Detect Verify Program
 *
 ***************************************************/

//HVVIx SmartMatrix support
#include "XDB/Phoenix/derived/registers/HVVI.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_hvvi/HVVI_MatrixDefines.h"
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;

#include "TestExecApi.h"
#include "HvviVerify.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/SDU.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include
#include "LbSupport.h"                  // For DcvLoadboardInterface

#undef  EVt_CONNECTED_TO_TESTER
#define EVt_CONNECTED_TO_TESTER (!tester->IsEmulating())

// Constants
static const int stime1 = 7;	// ms
static const int stime2 = 3;	// ms
static const int stime3 = 1;	// ms
static const int stime4 = 20;	// ms
static const int stime5 = 50;	// ms

static const double ValueGainV [] = {1.0, 0.8, 0.5, 0.2, 0.1, 0.05, 0.0};
static const int	numValueV = sizeof(ValueGainV) / sizeof(ValueGainV[0]);
static const double ValueGainI [] = {1.0, 0.5, 0.05};
static const int	numValueI = sizeof(ValueGainI) / sizeof(ValueGainI[0]);
static const double band_width    = 20.9 KHz;

static signed int wrData = 0x3d004e30; // PCA9501 out data
static double vPosPulseDiff = 0.0;
static double vNegPulseDiff = 0.0;

// Calculate calibration gain
//===================================
static double CalculateGain (double range, double averageDiff)
{
    double gain = 1.0;
    if (averageDiff != 0)
	gain = range / averageDiff;
    return gain;
}

// Force high current via sequencer
//===================================
static void ForceHighCurrent(UINT slot, UINT pin, double iforce)
{
	hvvi->SetCurrent(slot, pin, 0.0e-3, HVVI_RANGE_500MA, band_width);
	hvvi->WaitWithSlotWrite(1000 * stime2, slot);
	tester->ClearSequencer();
	tester->StartSequenceRecording("xyz2");

	tester->SequenceWait(100.0e-6);
	hvvi->SetCurrent(slot, pin, iforce, HVVI_RANGE_500MA, band_width);
	tester->SequenceWait(100.0e-6);
	hvvi->ClearTransientDetectAlarms(slot, pin);
	tester->SequenceWait(300.0e-6);
	hvvi->SetCurrent(slot, pin, 0.0e-3, HVVI_RANGE_500MA, band_width);

	tester->EndSequenceRecording();
	tester->StartSequence("xyz2");
	tester->WaitForSequencer(1.0);
	hvvi->WaitForPulseReady(slot, pin);
}

// Find Transient Detect boundary value
//    return boundary value (when error, return 0 value)
//=============================================================================
static double FindTDBoundary(UINT slot,			// slot number of HVVIx board
							 UINT pin, 			// channel number in board (counting from 1)
							 double force,      // force value (voltage or current)
							 HVVI_RANGES range,	// selected range
							 bool voltage_mode,	// "voltage mode" flag, true: voltage mode, false: current mode
							 bool max_boundary,	// "max boundary" flag, true: max boundary, false: min boundary
							 bool max_cur_range)// "max current range" flag, true: 500 mA current range, false: other range
{
								// transient detect mode
	HVVI_CHANNEL_MODE vi_mode = voltage_mode ? HVVI_MODE_VOLTAGE : HVVI_MODE_CURRENT;
								// transient detect alarm flags state
	HVVI_TRANSIENT_STATUS lim_mode = max_boundary ? HVVI_TRANSIENT_TRIP_HIGH : HVVI_TRANSIENT_TRIP_LOW;
								// transient detect alarm searching state
	HVVI_TRANSIENT_ALARM_STATE alarm_state = max_boundary ? HVVI_ALARM_TRANSIENT_HIGHLIMIT : HVVI_ALARM_TRANSIENT_LOWLIMIT;
	double threshold = 0;		// threshold value (return value)
	double step = voltage_mode ? 100.0 : hvvi->RangeMaximum(range);
	UINT pin_0 = pin - 1;

	if (!hvvi->SetTransientDetect(slot, pin, vi_mode, lim_mode, threshold, threshold))
	{
		for (int i = 0; i < 16; i++)
		{
			TransientDetectDac(slot, pin_0, threshold, range, max_boundary);
			WaitWithSlotWrite(200, slot);
			hvvi->ClearTransientDetectAlarms(slot, pin);
			if (max_cur_range)
				ForceHighCurrent(slot, pin, force);
			else
				WaitWithSlotWrite(20, slot);

			step /= 2;
			if (range == HVVI_RANGE_500MA)
			{
				if (alarm_state & hvvi->TransientDetectAlarms(slot, pin))
				{
					if (max_boundary)
						threshold += step;
					else
						threshold -= step;
				}
				else
				{
					if (max_boundary)
						threshold -= step;
					else
						threshold += step;
				}
			}
			else
			{
				int nComp=0;
				const int MeasCount = 25;
				for (int k=0; k<MeasCount; k++)
				{
					hvvi->ClearTransientDetectAlarms(slot, pin);
					HVVI_TRANSIENT_ALARM_STATE state = hvvi->TransientDetectAlarms(slot, pin);
					if (state & alarm_state)
						nComp++;
				}
				if (nComp > MeasCount/2)
				{
					if (max_boundary)
						threshold += step;
					else
						threshold -= step;
				}
				else
				{
					if (max_boundary)
						threshold -= step;
					else
						threshold += step;
				}
			}
		}
	}
	return threshold;
}

//=============================================================================
// Transient Detect Verify
//=============================================================================
bool VerifyTransientDetect (UINT slot)
{
	char comment [150];
	char comment1[150];
	char comment2[150];
	bool passFlag = true;
	int channels = hvvi->ChannelCount(slot);
	int i, j, k, l;
	double forceValue, maxRange, measured_max, measured_min, measured_diff;
	double max_boundary_high, max_boundary_low, min_boundary_high, min_boundary_low, tolerance;
	double offset, gain;
	HVVI_RANGES irange;
	bool max_cur_range, need_cal;

	// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
	// msec here for margin.
	const unsigned int dmmDelay = 12000;

	tester->DLogTestTitle("hvvi_vrf: Transient Detect");

	// Init board
    hvvi->BoardInit(slot);
	HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
	maxRange = hvvi->RangeMaximum(HVVI_RANGE_100V);

	// Voltage Transient Detection
	//=============================
	for (i = 1 ; i <= channels ; i++)
	{
		ConnectVCalRelayToMeter(slot, i); // connect DMM via CalBus for voltage measurement
		ConfigMeterMeasureVoltage(HVVI_RANGE_100V, 0.1);

    	// set power rails: +120V,-120V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);

		for (l = 0; l < numValueV; l++)
		{
			forceValue = maxRange * ValueGainV[l];
			tolerance = forceValue * 0.001 + 0.1; // 0.1 % of voltage value + 0.1 V
			bool isForceZero = forceValue < tolerance;

			// set positive voltage and measure
			MeterSetVoltageRange (HVVI_RANGE_100V);
			hvvi->SetVoltage(slot, i, forceValue, HVVI_RANGE_100V);
			hvvi->WaitWithSlotWrite(1000 * stime4, slot);
			hdwDelay(dmmDelay);
			measured_max = MeterMeasure ();

			// determine the high values of transient detection
			max_boundary_high = FindTDBoundary(slot, i, forceValue, HVVI_RANGE_100V,
												true,  // "voltage mode" flag
												true,  // "max boundary" flag
												false);// "max current range" flag
			min_boundary_high = FindTDBoundary(slot, i, forceValue, HVVI_RANGE_100V,
												true,  // "voltage mode" flag
												false, // "max boundary" flag
												false);// "max current range" flag
			snprintf(comment1, sizeof(comment1), "TD Voltage mode, Voltage %8.3f V, %s",
					forceValue, GetRangeString(HVVI_RANGE_100V));

			if (!isForceZero)
			{
				// set negative voltage and measure
				MeterSetVoltageRange (HVVI_RANGE_100V);
				hvvi->SetVoltage(slot, i, -forceValue, HVVI_RANGE_100V);
				hvvi->WaitWithSlotWrite(1000 * stime5, slot);
				hdwDelay(dmmDelay);
				measured_min = MeterMeasure();

				// determine the high values of transient detection
				max_boundary_low = FindTDBoundary(slot, i, -forceValue, HVVI_RANGE_100V,
						true,  // "voltage mode" flag
						true,  // "max boundary" flag
						false);// "max current range" flag
				min_boundary_low = FindTDBoundary(slot, i, -forceValue, HVVI_RANGE_100V,
						true,  // "voltage mode" flag
						false, // "max boundary" flag
						false);// "max current range" flag

				// check max boundary values
//				measured_diff = measured_max - measured_min;
				snprintf(comment2, sizeof(comment2), "TD Voltage mode, Voltage %8.3f V, %s",
						-forceValue, GetRangeString(HVVI_RANGE_100V));
			}
			if ( 1 ) // max_boundary_high != 0.0 && max_boundary_low != 0.0 && measured_diff != 0.0)
			{
				// check values
				passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * l, "TD High Comparator positive voltage error ",
										  max_boundary_high - measured_max, -tolerance, tolerance, U_V, comment1, slot, i);
				if (!isForceZero)
					passFlag &= tester->DLog (-1, "TD High Comparator negative voltage error ",
							max_boundary_low - measured_min, -tolerance, tolerance, U_V, comment2, slot, i);
			}
			else
			{
				// error message
		    	snprintf(comment, sizeof(comment), "TD High Comparator Verify error, TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
				tester->DLogFailMessage(slot, i, abs(HVVIVRF_AUTONUM) * l + 4, "", comment);
				passFlag = false;
			}

			// check min boundary values
			if ( 1 ) // min_boundary_high != 0.0 && min_boundary_low != 0.0 && measured_diff != 0.0)
			{
				// check values
				passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * l + 10, "TD Low  Comparator positive voltage error ",
										  min_boundary_high - measured_max, -tolerance, tolerance, U_V, comment1, slot, i);
				if (!isForceZero)
					passFlag &= tester->DLog (-1, "TD Low  Comparator negative voltage error ",
							min_boundary_low - measured_min, -tolerance, tolerance, U_V, comment2, slot, i);
			}
			else
			{
				// error message
		    	snprintf(comment, sizeof(comment), "TD Low  Comparator Verify error, TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
				tester->DLogFailMessage(slot, i, abs(HVVIVRF_AUTONUM) * l + 14, "", comment);
				passFlag = false;
			}
		}

		// set 0 voltage, gate off, disconnect DMM and CalBus, disable transient detect
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->DisableTransientDetect(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime3, slot);
	}

    // Current Transient Detection
    //=============================
    for (i = 1 ; i <= channels ; i++)
    {
		ConnectICalRelayToMeter(slot, i); // connect DMM via CalBus for current measurement

    	// set power rails: +120V,-60V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_POSITIVE);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);
		need_cal = true;

		for (j = HVVI_RANGE_5UA, k = 10; j >= HVVI_RANGE_500MA; j--, k += 10)
		{
			irange = (HVVI_RANGES) j;
			ConfigMeterMeasureCurrent (irange, 0.1);
			hvvi->SetMeasure(slot, i, HVVI_MODE_CURRENT, irange);
			maxRange = hvvi->RangeMaximum(irange);
			switch ( j )
			{
				case	HVVI_RANGE_500MA :
				case 	HVVI_RANGE_50MA  :
					tolerance = maxRange * 0.15; // 15 % of current range
					break;
				default : 
					tolerance = maxRange * 0.15; // 15 % of current range
					break;
			}

			for (l = 0; l < numValueI; l++)
			{
				forceValue = maxRange * ValueGainI[l];

				// set maximum current and measure
				if (irange == HVVI_RANGE_500MA && forceValue > 50.1e-3)
				{
					hvvi->SetVClamps(slot, i, 4.0, -4.0, HVVI_RANGE_100V);
					hvvi->SetIClamps(slot, i, 8.0, -8.0, irange);
					hvvi->SetCurrent(slot, i, 0.0, irange, band_width);

					// determine calibration gain and offset for force current
					if (need_cal)
					{
						offset = MeterMeasure();
						hvvi->SetCurrent(slot, i, 35e-3, irange, band_width);
						measured_max = MeterMeasure();
						hvvi->SetCurrent(slot, i, -35e-3, irange, band_width);
						measured_min = MeterMeasure();
						gain = CalculateGain(35e-3 * 2, measured_max - measured_min);
						need_cal = false;
					}

					// estimate the actual force values of current
					measured_max = forceValue / gain;
					measured_min = -forceValue / gain;
					measured_max += offset;
					measured_min += offset;
					max_cur_range = true;
				}
				else
				{
					hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
					hvvi->SetIClamps(slot, i, 100.0, -100.0, irange);
					hvvi->SetCurrent(slot, i, forceValue, irange, band_width);
					hvvi->WaitWithSlotWrite(1000 * stime1, slot);
					measured_max = MeterMeasure();
					max_cur_range = false;
				}

				// determine the high values of transient detection
				max_boundary_high = FindTDBoundary(slot, i, forceValue, irange,
													false, // "voltage mode" flag
													true,  // "max boundary" flag
													max_cur_range);
				if (max_cur_range)
					min_boundary_high = max_boundary_high;
				else
					min_boundary_high = FindTDBoundary(slot, i, forceValue, irange,
														false, // "voltage mode" flag
														false, // "max boundary" flag
														max_cur_range);

				// set minimum current and measure
				if (max_cur_range)
				{
					hvvi->SetIClamps(slot, i, 8.0, -8.0, irange);
					hvvi->SetCurrent(slot, i, 0.0, irange, band_width);
				}
				else
				{
					hvvi->SetCurrent(slot, i, -forceValue, irange, band_width);
					hvvi->WaitWithSlotWrite(1000 * stime1, slot);
					measured_min = MeterMeasure();
				}

				// determine the high values of transient detection
				min_boundary_low = FindTDBoundary(slot, i, -forceValue, irange,
												  false, // "voltage mode" flag
												  false, // "max boundary" flag
												  max_cur_range);
				if (max_cur_range)
					max_boundary_low = min_boundary_low;
				else
					max_boundary_low = FindTDBoundary(slot, i, -forceValue, irange,
													  false, // "voltage mode" flag
													  true,  // "max boundary" flag
													  max_cur_range);

				// check the max boundary values
				measured_diff = measured_max - measured_min;
				snprintf(comment1, sizeof(comment1), "TD Current mode, Current %10.5f mA, %s",
						forceValue*1000.0, GetRangeString(irange));
				snprintf(comment2, sizeof(comment2), "TD Current mode, Current %10.5f mA, %s",
						-forceValue*1000.0, GetRangeString(irange));
				if (max_boundary_high != 0.0 && max_boundary_low != 0.0 && measured_diff != 0.0)
				{
					// check values
					passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * (k + l), "TD High Comparator positive current error ",
											  max_boundary_high - measured_max, -tolerance, tolerance, U_A, comment1, slot, i);
					if (!max_cur_range)
						passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * (k + l) + 1, "TD High Comparator negative current error ",
												  max_boundary_low - measured_min, -tolerance, tolerance, U_A, comment2, slot, i);
				}
				else
				{
					// error message
			    	snprintf(comment, sizeof(comment), "TD High Comparator Verify error, TD Current mode, %s", GetRangeString(irange));
					tester->DLogFailMessage(slot, i, abs(HVVIVRF_AUTONUM) * (k + l) + 4, "", comment);
					passFlag = false;
				}

				//-------------------
				// check the min boundary values
				if (min_boundary_high != 0.0 && min_boundary_low != 0.0 && measured_diff != 0.0)
				{
					// check values
					if (!max_cur_range)
						passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * (k + l) + 10, "TD Low  Comparator positive current error ",
												  min_boundary_high - measured_max, -tolerance, tolerance, U_A, comment1, slot, i);
					passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * (k + l) + 11, "TD Low  Comparator negative current error ",
											  min_boundary_low - measured_min, -tolerance, tolerance, U_A, comment2, slot, i);
				}
				else
				{
					// error message
			    	snprintf(comment, sizeof(comment), "TD Low  Comparator Verify error, TD Current mode, %s", GetRangeString(irange));
					tester->DLogFailMessage(slot, i, abs(HVVIVRF_AUTONUM) * (k + l) + 14, "", comment);
					passFlag = false;
				}
			}

			// set 0 voltage
			hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V);
			hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		}

		// gate off, disconnect DMM and CalBus, disable transient detect
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->DisableTransientDetect(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime3, slot);
	}

	hvvi->WaitWithSlotWrite(1000 * 2, slot);
	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}

using namespace LTXC::SDU::SEG1::SDU;

static const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET); //0x3d000000

//Base address of GPIO is 0x30
// fixed bit A5 A4 A3 A2 A1 A0 R/W
//     0     0  1  1  0  0  0  0
static signed int I2C_WR_Base = I2C_CTL_BITS | 0x30;

static const int32 I2C_CTL_MASK = 0x3fffffff;

enum PCA_OUT
{
	LED       = 0x0100,
	V_TRIG    = 0x0200,
	V_CTRL    = 0x0400,
	SPI_CS    = 0x0800,
	SPI_DIN   = 0x1000,
	SPI_SCLK  = 0x2000,
	SPI_DOUT  = 0x4000,
	SPI_RESET = 0x8000
};

static void TDFingerCardSetup(int slot)
{
	  unsigned int seg1 = 1;

	  int masterSDU= (slot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.

	  //configure I2C operation, selecting bit speed and port:
	  //400KHz default speed, port1(User) selected, 24ns delay
	  static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
	  static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
	  static const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.

	  PhxXAdapterUtils::PhxWriteReg(I2C_CSR, masterSDU, seg1, I2C_INIT_USR);
	  WaitWithSlotWrite(100, slot);

	  //Select finger board I2C bus on MainStreet
      //Reset I2C MUX on MainStreet
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE0); //Clear bank 0
	  WaitWithSlotWrite(100, slot);
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE2); //Clear bank 1
	  WaitWithSlotWrite(100, slot);
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE4); //Clear bank 2
	  WaitWithSlotWrite(100, slot);

      //Create bits for selecting testSlot
      signed int byte0 = 0xE0 | (int((slot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
      signed int byte1 = (1 << (slot & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
      unsigned int selectBits = I2C_CTL_BITS | byte1 | byte0;

      //Set up I2C MUX on MainStreet to talk to instrument slot
      PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, selectBits);
      WaitWithSlotWrite(100, slot);
	  //////////////////////////////////////////////////////////////////////////////////

	  wrData = 0x4e << I2C_WR_BYTE1_OFFSET;

	  //write data where
	  // 0x3d004e30
	  //   3d       = setup for i2c
	  //     00     = byte 2 unused
	  //       4e   = byte 1 WR data - bit0 = 0 LED
	  //                               bit1 = 1 V_TRIG
	  //                               bit2 = 1 V_CTRL
	  //                               bit3 = 1 SPI_CS
	  //                               bit4 = 0 SPI_DIN
	  //                               bit5 = 0 SPI_SCLK
	  //                               bit6 = 1 SPI_DOUT
	  //                               bit7 = 0 SPI_RESET
	  //         30 = byte 0 WR address - A0-A2 and A5 are grounded
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	  WaitWithSlotWrite(5000, slot);
	  wrData = 0xce << I2C_WR_BYTE1_OFFSET; // end of SPI_RESET pulse
	  WaitWithSlotWrite(5000, slot);
}

static void WriteSPI(UINT slot, ULONG data)
{
	unsigned int seg1 = 1;
	int spi_delay = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;

	wrData |= SPI_CS | SPI_DOUT | SPI_RESET;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	// clear SPI_SCLK
	wrData &= SPI_SCLK ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	wrData &= SPI_CS ^ I2C_CTL_MASK; // When CS is low, data at DIN is clocked into the shift register
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	// load data into the shift register
	for (int i=0; i<32; i++)
	{
		// set SPI_DIN
		if (data & 0x80000000) // test MSB
			wrData |= SPI_DIN;
		else
			wrData &= SPI_DIN ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		// set SPI_SCLK
		wrData |= SPI_SCLK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		// clear SPI_SCLK
		wrData &= SPI_SCLK ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		data <<= 1;
	}
	wrData |= SPI_CS; // Driving CS from low to high latches the data in the shift register to the output control register
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

}

// Connect SmartMatrix force relays
static void HVVIX_SM_Connect(const Core::Resource& sm_rsrcs)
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
static void HVVIX_SM_Disconnect(const Core::Resource& sm_rsrcs)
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
static void HVVIX_SM_Connect_Sense(const Core::Resource& sm_rsrcs, bool isHigh)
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
static void HVVIX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs, bool isHigh)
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

static const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

static double 	hsLocal_lsRemote [9][6];
static bool 	isSkipped = true;
static const double	iForce = 0.5;

void ResetSMUX(UINT slot)
{
	const int relay_time = 7000;
	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (UINT channel = 1; channel <= 8; channel++)
	{
		for (int i=0; i<6; i++)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[i] << "_HF" ;

			const Core::Resource rsrc(sm_hf.str());

			//open SmartMatrix High force relay
			HVVIX_SM_Disconnect(rsrc);
			hvvi->WaitWithSlotWrite(relay_time, slot);

			//open SmartMatrix High and Low sense relays
			HVVIX_SM_Disconnect_Sense(rsrc, true);
			hvvi->WaitWithSlotWrite(relay_time, slot);
			HVVIX_SM_Disconnect_Sense(rsrc, false);
			hvvi->WaitWithSlotWrite(relay_time, slot);
		}
	}
}

bool VerifyResistance(UINT slot)
{
	tester->DLogTestTitle("hvvi_vrf: Resistance Test");

	if (isSkipped)
	{
		tester->DLogFailMessage(slot,0,0, "  Skipping Resistance test", " Contact Resistance Test is skipped");
		return false;
	}
	isSkipped = true;

	bool 	rtnBool = true;
	char 	comment[256];
	char 	genComment[256];

	double	relayPathHF = 0.0;

	double 	hi_limit = 0.25;
	double 	low_limit = -0.25;

	sprintf(genComment,"SMUX High/Low Force(forcing %.1f A)", iForce);
	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			relayPathHF = hsLocal_lsRemote[channel][test_num] / iForce;
			sprintf(comment," SmartMatrix closed relay resistance: HF_%s channel %d", sm_port_names[test_num], channel);
			rtnBool &= tester->DLog(0, genComment, relayPathHF, low_limit, hi_limit, U_Ohms, comment, slot, channel);
		}
	}

	return rtnBool;
}

bool VerifyForceRelaysResistance(UINT slot)
{
	tester->DLogTestTitle("hvvi_vrf: Contact Resistance Test");

	bool rtnBool = true;
	char comment[256];
    double measured;

	int relay_time = 7;
    int samples = 100;
    double period = 10e-6;

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

    // Initialize Board
    hvvi->BoardInit(slot);
	TDFingerCardSetup(slot);
	isSkipped = false;

	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		////Test-1 High Force and Low Force Relay Contact Resistance Test 1////
		tester->DLogTestSubtitle("High Force Contact Resistance Test");

		//Set Clamps
		hvvi->SetIClamps(slot, channel, 100.0, -100.0, HVVI_RANGE_500MA);
		hvvi->SetVClamps(slot, channel, 2.5, -2.5, HVVI_RANGE_2P5V);

	    //Set Rail
		hvvi->SetPowerRails(slot, channel, HVVI_RAIL_BALANCED);
		hvvi->WaitWithSlotWrite(10000, slot);
		hvvi->WaitForPulseReady(slot, channel);

		ResetSMUX(slot);
		//setup the connections
		hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);
		hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);
		HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);

		hvvi->SetMeasure(slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_2P5V);

		double hi_limit = 2.0;
		double low_limit = -2.0;

		// Record sequence that forces current 500mA and measures produced voltage,
		StiIDriver::ClearSequencer();
		StiIDriver::StartSequenceRecording("FI_500mA_MV");
		hvvi->SetCurrent(slot, channel, iForce, HVVI_RANGE_500MA, band_width);
		StiIDriver::SequenceWait(1.0e-3);
		hvvi->GateOn(slot, channel);
		StiIDriver::SequenceWait(3.0e-3);
		hvvi->MeasureSetup( slot, channel, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_DISABLED, true);
		hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
		hvvi->SetCurrent(slot, channel, 0.0, HVVI_RANGE_500MA, band_width);
		StiIDriver::SequenceWait(1.0e-3);
		hvvi->GateOff(slot, channel);
		StiIDriver::EndSequenceRecording();

		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;

			const Core::Resource rsrc(sm_hf.str());

			// close SmartMatrix Low sense relays (using high force resource name)
			HVVIX_SM_Connect_Sense(rsrc, false);
			hvvi->WaitWithSlotWrite(relay_time, slot);

			//close SmartMatrix High force relay
			HVVIX_SM_Connect(rsrc);
			hvvi->WaitWithSlotWrite(relay_time, slot);

			sprintf(comment," SmartMatrix closed relays: HF_%s channel %d", sm_port_names[test_num], channel);

			StiIDriver::StartSequence("FI_500mA_MV");
			StiIDriver::WaitForSequencer();
			HvviWaitForPinFifoCount (slot, channel, samples, 1.0);
			measured = hvvi->ReadMeasuredAverage(slot, channel, samples);
	        StiIDriver::AbortSequence();
			hvvi->WaitForPulseReady(slot, channel);
			hvvi->WaitWithSlotWrite(5000, slot);

			hsLocal_lsRemote[channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High Force(forcing %.1f A) Contact Resistance Test", iForce );
			rtnBool &= tester->DLog(0, genComment, measured, low_limit, hi_limit, U_V, comment, slot, channel);

			//open SmartMatrix High force relay
			HVVIX_SM_Disconnect(rsrc);
			hvvi->WaitWithSlotWrite(relay_time, slot);

			//open SmartMatrix Low sense relay
			HVVIX_SM_Disconnect_Sense(rsrc, false);
			hvvi->WaitWithSlotWrite(relay_time, slot);
		}
	}

	hvvi->BoardInit(slot);

	rtnBool &= VerifyResistance(slot);

	return rtnBool;
}

static bool CalibratePulseGenerator(UINT slot)
{
	bool overall_result = true;
	const int  channel 	= 1;

	const int relay_time = 7000;
	const unsigned int seg1 = 1;
	const int spi_delay         = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;
	double vPosPulse = 1.0;
	double vNegPulse = -1.0;

//	tester->DLogTestMessage(1, "Transient Detect Finger Board Calibration");

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	// Initialize board
	hvvi-> BoardInit(slot);

	hvvi->WaitWithSlotWrite(10000, slot);

	TDFingerCardSetup(slot);

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	// Set Clamps
    hvvi->SetIClamps  (slot, channel, 90.0, -90.0, HVVI_RANGE_500UA);
    hvvi->SetVClamps  (slot, channel, 5.0, -5.0, HVVI_RANGE_100V);
    hvvi->SetCurrent( slot, channel, 0.0, HVVI_RANGE_5UA, 5000.0);
	hvvi->SetMeasure( slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_2P5V);

    hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH);

	std::ostringstream sm_hf;
	sm_hf << slotName << "VI_" << channel << "_A_HF" ;

	const Core::Resource sm_hf_rsrc(sm_hf.str());
	Core::Resource rsrc(sm_hf_rsrc);

	// close SmartMatrix High and Low sense relays (using high force resource name)
	HVVIX_SM_Connect_Sense(rsrc, false);
	hvvi->WaitWithSlotWrite(relay_time, slot);
	HVVIX_SM_Connect_Sense(rsrc, true);
	hvvi->WaitWithSlotWrite(relay_time, slot);

	//close SmartMatrix High force relay
	HVVIX_SM_Connect(rsrc);
	hvvi->WaitWithSlotWrite(relay_time, slot);

	// initialize SPI and pulse circuit control inputs for positive pulse generation
	wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	hvvi->WaitWithSlotWrite(spi_delay, slot);

	// Connect the Pulse Generator output to HPVIx first channel HS (CTRL_K17 = 1)
	// Connect the Pulse Generator floating GND to HPVIx LF (CTRL_26 = 1)
	// set pulse time 33mS (P_WIDTH_CONTROL_N = 0)
	UINT data = 0x10000 << (channel - 1);
	data |= 0x2000000;
	WriteSPI(slot, data);

	int samples = 20;   // samples in a pulse
	int measCount = 10; // number of measured pulses

	// Record sequence that triggers pulse circuit,
	// and makes 20 voltage measurements (1ms apart),
	StiIDriver::ClearSequencer();
	StiIDriver::StartSequenceRecording("33mS_PulseAndMeasure");
	hvvi->GateOn(slot, channel);
	StiIDriver::SequenceWait(2.0e-3);
	// clear V_TRIG to generate pulse
	wrData &= V_TRIG ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	StiIDriver::SequenceWait(10.0e-6);
	// set V_TRIG
	wrData |= V_TRIG;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	StiIDriver::SequenceWait(1.0e-3);
	// measure samples
	hvvi->MeasureSetup( slot, channel, HVVI_INTERNAL, samples, 1.0e-3, SYNCBUS_LINE_DISABLED, true);
	hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
	StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
	hvvi->GateOff(slot, channel);
	StiIDriver::SequenceWait(40.0e-3);
	StiIDriver::EndSequenceRecording();

	// measure positive pulse amplitude
	if (EVt_CONNECTED_TO_TESTER)
	{
		vPosPulse = 0;
		for (int i=0; i<measCount; i++)
		{
			StiIDriver::StartSequence("33mS_PulseAndMeasure");
			StiIDriver::WaitForSequencer();
			HvviWaitForPinFifoCount (slot, channel, samples, 1.0);
			vPosPulse += hvvi->ReadMeasuredAverage(slot, channel, samples);
	        StiIDriver::AbortSequence();
	    	hvvi->WaitWithSlotWrite(1000, slot);
		}
		vPosPulse /= measCount;
	}
	vPosPulseDiff = 1 - vPosPulse;

	// set negative polarity for Pulse generator output (V_CTRL = 0)
    hvvi->SetCurrent( slot, channel, 0.0, HVVI_RANGE_5UA, 5000.0);
	wrData &= V_CTRL ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	hvvi->WaitWithSlotWrite(spi_delay, slot);

	// Record sequence that triggers pulse circuit,
	// and makes 20 voltage measurements (1ms apart),
	StiIDriver::ClearSequencer();
	StiIDriver::StartSequenceRecording("33mS_PulseAndMeasure_Neg");
	hvvi->GateOn(slot, channel);
	StiIDriver::SequenceWait(2.0e-3);
	// clear V_TRIG to generate pulse
	wrData &= V_TRIG ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	StiIDriver::SequenceWait(10.0e-6);
	// set V_TRIG
	wrData |= V_TRIG;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	StiIDriver::SequenceWait(1.0e-3);
	// measure samples
	hvvi->MeasureSetup( slot, channel, HVVI_INTERNAL, samples, 1.0e-3, SYNCBUS_LINE_DISABLED, true);
	hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
	StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
	hvvi->GateOff(slot, channel);
	StiIDriver::SequenceWait(40.0e-3);
	StiIDriver::EndSequenceRecording();

	// measure negative pulse amplitude
	if (EVt_CONNECTED_TO_TESTER)
	{
		vNegPulse = 0;
		for (int i=0; i<measCount; i++)
		{
			StiIDriver::StartSequence("33mS_PulseAndMeasure_Neg");
			StiIDriver::WaitForSequencer();
			HvviWaitForPinFifoCount (slot, channel, samples, 1.0);
			vNegPulse += hvvi->ReadMeasuredAverage(slot, channel, samples);
	        StiIDriver::AbortSequence();
	    	hvvi->WaitWithSlotWrite(1000, slot);
		}
		vNegPulse /= measCount;
	}
	vNegPulseDiff = -1 - vNegPulse;

	// Disconnect the Pulse Generator
	data = 0x0; // data = 0
	WriteSPI(slot, data);
	hvvi->WaitWithSlotWrite(spi_delay, slot);

	//open SmartMatrix High force relay
	HVVIX_SM_Disconnect(rsrc);
	hvvi->WaitWithSlotWrite(relay_time, slot);

	//open SmartMatrix High and Low sense relays
	HVVIX_SM_Disconnect_Sense(rsrc, true);
	hvvi->WaitWithSlotWrite(relay_time, slot);
	HVVIX_SM_Disconnect_Sense(rsrc, false);
	hvvi->WaitWithSlotWrite(relay_time, slot);

	overall_result &= tester->DLog(0, "Measure V Pulse Positive", vPosPulse, 0.9, 1.1, U_V, "", slot, 0);
	overall_result &= tester->DLog(HVVIVRF_AUTONUM, "Measure V Pulse Negative", vNegPulse, -1.1, -0.9, U_V, "", slot, 0);

	return overall_result;
}

//=============================================================================
// Transient Detect Verify
//=============================================================================
bool VerifyTransientDetectAC (UINT slot)
{
	bool overall_result  = true;
	int channel 		 = 0;
	const int relay_time = 7000;
	HVVI_TRANSIENT_ALARM_STATE alarmState = HVVI_TRANSIENT_ALARM_NONE;
	const unsigned int seg1 = 1;
	const int spi_delay         = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;

	int StartChannel    = 1;
	int EndChannel 	    = hvvi->ChannelCount(slot);

	tester->DLogTestTitle("hvvi_vrf: Voltage Transient Detect AC");


	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	// Initialize board
	hvvi-> BoardInit(slot);

	TDFingerCardSetup(slot);

	if (!CalibratePulseGenerator(slot))
		return false;

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (channel = StartChannel; channel <= EndChannel; channel++)
	{
		// Set Clamps
	    hvvi->SetIClamps  (slot, channel, 90.0, -90.0, HVVI_RANGE_500UA);
	    hvvi->SetVClamps  (slot, channel, 5.0, -5.0, HVVI_RANGE_100V);

	    hvvi->SetCurrent( slot, channel, 100e-6, HVVI_RANGE_500UA, 160000.0);
		hvvi->SetMeasure( slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_2P5V);

	    hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH);

		std::ostringstream sm_hf;
		sm_hf << slotName << "VI_" << channel << "_A_HF" ;

		const Core::Resource sm_hf_rsrc(sm_hf.str());
		Core::Resource rsrc(sm_hf_rsrc);

		// close SmartMatrix High and Low sense relays (using high force resource name)
		HVVIX_SM_Connect_Sense(rsrc, false);
		hvvi->WaitWithSlotWrite(relay_time, slot);
		HVVIX_SM_Connect_Sense(rsrc, true);
		hvvi->WaitWithSlotWrite(relay_time, slot);

		//close SmartMatrix High force relay
		HVVIX_SM_Connect(rsrc);
		hvvi->WaitWithSlotWrite(relay_time, slot);

		// ***************** test 1. High Sense Upper Comparator **************************
		// Connect the Pulse Generator output to HPVIx channel HS (CTRL_K(10000 << channel-1))
		// Connect the Pulse Generator floating GND to HPVIx channel LF (CTRL_26 = 1)
		// set pulse time 1uS (P_WIDTH_CONTROL_N = 1)
		UINT data = 0x10000 << (channel - 1);
		data |= 0x82000000;
		WriteSPI(slot, data);

		// initialize SPI and pulse circuit control inputs for positive pulse generation
		wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		hvvi->WaitWithSlotWrite(spi_delay, slot);

		// Gate: ON
		hvvi-> GateOn(slot, channel);

		double vLevel = 1.12 - vPosPulseDiff;
		const int measSamples = 50;
		const double step = 0.002; // 2mV

		// Prepare GPIO for positive pulse (V_CTRL = 1)
		//     0xce   = byte 1 WR data - bit0 = 0 LED
		//                               bit1 = 1 V_TRIG
		//                               bit2 = 1 V_CTRL 1 - positive polarity pulse
		//                               bit3 = 1 SPI_CS
		//                               bit4 = 0 SPI_DIN
		//                               bit5 = 0 SPI_SCLK
		//                               bit6 = 1 SPI_DOUT
		//                               bit7 = 1 SPI_RESET
		wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		while (vLevel > 0.88 - vPosPulseDiff)
		{
			hvvi->SetTransientDetect(slot, channel, HVVI_MODE_VOLTAGE, HVVI_TRANSIENT_TRIP_HIGH, vLevel, vLevel);
			hvvi->WaitWithSlotWrite( 100, slot);		//	100 usec
			int count = 0;
			for (int i=0; i<measSamples; i++)
			{
				hvvi->ClearTransientDetectAlarms( slot, channel);
				hvvi->WaitWithSlotWrite( 100, slot);	//	100 usec

				// Generate pulse
				wrData &= V_TRIG ^ I2C_CTL_MASK;
				PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
				hvvi->WaitWithSlotWrite(spi_delay, slot);

				wrData |= V_TRIG;
				PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
				hvvi->WaitWithSlotWrite(spi_delay, slot);

				if (EVt_CONNECTED_TO_TESTER)
				{
					alarmState = hvvi->TransientDetectAlarms( slot, channel);
				}
				else
				{
					alarmState = HVVI_TRANSIENT_ALARM_NONE;
				}

				if (alarmState == HVVI_ALARM_TRANSIENT_HIGHLIMIT)
					count ++;
			}
			if (count > measSamples/2)
				break;
			vLevel -= step;
		}

		vLevel += vPosPulseDiff;
		// TestID's start over on each channel
		overall_result &= tester->DLog(abs(2 * HVVIVRF_AUTONUM), "High Sense Upper Comparator", vLevel, 0.9, 1.1, U_V, "", slot, channel);
		
		// ****************** test 2. HighSense Lower Comparator **********************

		// set negative polarity for Pulse generator output (V_CTRL = 0)
		wrData &= V_CTRL ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		hvvi->WaitWithSlotWrite(spi_delay, slot);

		vLevel = -1.12 - vNegPulseDiff; // ~ -1.2V
		while (vLevel < -0.88 - vNegPulseDiff)
		{
			hvvi->SetTransientDetect(slot, channel, HVVI_MODE_VOLTAGE, HVVI_TRANSIENT_TRIP_LOW, vLevel, vLevel);
			hvvi->WaitWithSlotWrite( 100, slot);		//	100 usec
			int count = 0;
			for (int i=0; i<measSamples; i++)
			{
				hvvi->ClearTransientDetectAlarms( slot, channel);
				hvvi->WaitWithSlotWrite( 100, slot);	//	100 usec

				// Generate pulse
				wrData &= V_TRIG ^ I2C_CTL_MASK;
				PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
				hvvi->WaitWithSlotWrite(spi_delay, slot);

				wrData |= V_TRIG;
				PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
				hvvi->WaitWithSlotWrite(spi_delay, slot);



				if (EVt_CONNECTED_TO_TESTER)
				{
					alarmState = hvvi->TransientDetectAlarms( slot, channel);
				}
				else
				{
					alarmState = HVVI_TRANSIENT_ALARM_NONE;
				}

				if (alarmState == HVVI_ALARM_TRANSIENT_LOWLIMIT)
					count ++;
			}
			if (count > measSamples/2)
				break;
			vLevel += step;
		}

		vLevel += vNegPulseDiff;
		overall_result &= tester->DLog(HVVIVRF_AUTONUM, "High Sense Lower Comparator", vLevel, -1.1, -0.9, U_V, "", slot, channel);

		// Gate: OFF
		hvvi-> GateOff(slot, channel);

		// Disconnect the Pulse Generator
		data = 0x0; // data = 0
		WriteSPI(slot, data);
		hvvi->WaitWithSlotWrite(spi_delay, slot);

		//open SmartMatrix High force relay
		HVVIX_SM_Disconnect(rsrc);
		hvvi->WaitWithSlotWrite(relay_time, slot);

		//open SmartMatrix High and Low sense relays
		HVVIX_SM_Disconnect_Sense(rsrc, true);
		hvvi->WaitWithSlotWrite(relay_time, slot);
		HVVIX_SM_Disconnect_Sense(rsrc, false);
		hvvi->WaitWithSlotWrite(relay_time, slot);

		hvvi->Disconnect( slot, channel );
	}
	return 	overall_result;
}
