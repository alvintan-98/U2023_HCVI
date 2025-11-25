//******************************************************************************
//
//  Module : SmartMatrixTest.cxx
//  Purpose: Source file for SmartMatrixTest
//
//******************************************************************************

// Notes:
//
// History
//   22 August 2013 smardiya  file created
//******************************************************************************

#include "StdAfx.h"
//#include "/vobs/idrivers/config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
//#include "testerbus/hwaccess/RegisterBus.h"

//#include "/vobs/idrivers/config/phx_qfvi/QFVIInstrument.h"

static int  StartChannel = 1;
static int  EndChannel = 4;

enum {PORT_A, PORT_B, PORT_C, PORT_D};
enum {ALT_A, ALT_B};

//namespace
//{
//	namespace MTX { // Temp reg Table until real table is available.  Define SpiSegBus IP registers.
//		const XDB::REG_ADDR_TYPE STATUS     = 0x00;
//		const XDB::REG_ADDR_TYPE FPGA_REV   = 0x04;
//		const XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
//		const XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
//
//		const XDB::REG_ADDR_TYPE SBUS_LFSR  = 0x0C;
//		const XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
//
//		const XDB::REG_ADDR_TYPE FPGA_DIAG  = 0x08;
//		const XDB::REG_ADDR_TYPE RSRC_MSK   = 0x10;
//		const XDB::REG_ADDR_TYPE RSRC_MSK_P = 0x14;
//		const XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x100;
//
//		XDB::RegisterTable &installRegTable(LTXC::XDB::RegisterTable &tbl) {
//			XDB::RegisterTable &myRegs = tbl.addLevel("MTX");
//			myRegs.add(new XDB::RegisterInfo("MAIN_STATUS", STATUS,   0, 0x00000000));
//			myRegs.add(new XDB::RegisterInfo("FPGA_REV",    FPGA_REV, 0, 0x00000000));
//			myRegs.add(new XDB::RegisterInfo("SBUS_LFSR",  SBUS_LFSR, 0, 0xffffffffL));
//			myRegs.add(new XDB::RegisterInfo("FPGA_DIAG",  FPGA_DIAG, 0, 0xffffffffL));
//			myRegs.add(new XDB::RegisterInfo("RSRC_MSK",   RSRC_MSK,  0, 0xffffffffL));
//			myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P,0, 0x000000ffL));
//			return tbl;
//		}
//	} // End MTX
//	const XDB::RegisterTable &spiRegs(MTX::installRegTable(*new XDB::RegisterTable("MTX_BUS")));
//}

using namespace LTXC;
//using Phoenix::SpiCpiRegBus;
//using Core::TesterBus::InstrumentTable;
//using Core::Instrument;
//using Core::RegisterBus;
//------------------------------------------------------------------------------
// CCV_STATE SmartMatrixTest(UINT Slot)
//---------------------------------------------------------------------
CCV_STATE SmartMatrixTest(UINT Slot){
	  return CCV_PASSED;
  if (LTXC::Core::TesterBusIf().getSystemConfiguratorName() != "PHX")
	  return CCV_PASSED;

  tester->DLogTestTitle("qfvi_ck: SmartMatrix_Tests");

  double vmax = 5.0;
  double forceV = 3.0;
  double loLimit = forceV * 0.9;
  double hiLimit = forceV * 1.1;
  double measure_array[4100];
  double samplesDelay = 10.0e-6;
  double meas_average = 0.0;
  int nSamples = 100;
  int setup_time = 30;
  bool failed = true;

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(Slot);
    qfvi-> UseCalibrationBus(Slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, Slot);

//  // Connect LF to GND
//  qfvi->SetRelays(Slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
//	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, Slot);

  /*  Preform 4096 single measurements at 1.26us intervals */
  for (int channel = StartChannel; channel <= EndChannel; channel++)
  {
      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi->SetBandWidth(Slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      qfvi->SetIClamps(Slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
      qfvi->SetVClamps(Slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

      qfvi->SetPowerRails(Slot, channel, -25.0, 25.0);
	  qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, Slot);
      qfvi->WaitForRailsReady(Slot, channel);

//      qfvi-> GateOff(Slot, channel);
      qfvi->GateOff (Slot, channel, QFVI_GATEOFF_LOW_Z);

      qfvi->SetMeasure(Slot, channel, QFVI_MODE_VOLTAGE, vmax);
      qfvi->SetVoltage(Slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

      for (int port = PORT_A; port <= PORT_D; port++)
      {
    	  int altChan;
    	  int altPort;
    	  int alt;
    	  if (port > PORT_B)
    	  {
    		  altChan = (channel % 2) ? (channel - 1) : (channel + 1);
    		  altPort = (port == PORT_C) ? PORT_A : PORT_B;
    		  alt     = (port == PORT_C) ? ALT_A  : ALT_B;
    	  }

    	  qfvi->Connect(Slot, channel, QFVI_REMOTE, QFVI_GATE_SWITCH);
    	  qfvi->GateOn(Slot, channel);

		  qfvi->WaitWithSlotWrite(1000 * setup_time, Slot);

    	  if (EVt_CONNECTED_TO_TESTER)
    	  {
    		  meas_average = 0.0;
    		  qfvi->Measure(Slot, channel, measure_array, nSamples, samplesDelay);
    		  for ( int sample = 0 ; sample < nSamples ; sample++)
    			  meas_average += measure_array[sample];
    		  meas_average = meas_average / nSamples;
    	  }
    	  else
    		  meas_average = forceV;

    	  failed = (meas_average < loLimit) || (meas_average > hiLimit);
    	  qfvi->GateOff(Slot, channel);
    	  qfvi->Disconnect(Slot, channel);
      }
  }
//  Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot));
  Core::HwAccess reg;
  reg.setRegisterBus((Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot))->getRegisterBusByName("MatrixBus"));
  Core::RegisterBus &regBus((Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot))->getRegisterBusByName("MatrixBus"));
  std::string rbusName = regBus.getName();
//  std::string rbusName = ((Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot))->getRegisterBusByName("MatrixBus")).getName();
  std::cout << "********** Register bus name is *********** " << rbusName << endl;

//  SpiCpiRegBus *smRegBus = &(instr->getRegisterBusByName("MatrixBus"));

//  RegisterBus smRegBus = instr->getRegisterBusByName("MatrixBus"); // const std::string& name

  if (failed)
	  return CCV_FAILED;

  return CCV_PASSED;
}
