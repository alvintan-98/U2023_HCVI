////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K checker interface
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "BoolVars.h"
#include "StringVars.h"
#include "IntVars.h"
#include "LbSupport.h"

////////////////////////////////////////////////////////////////////////////////
// Driver class:
class VS1K_CHECKER
{
  private:
      bool Digital_Checks(UINT, USHORT);
      bool ID_Prom(UINT);
      bool FPGA_Rev(UINT);
      bool Temperature_Check(UINT);
      bool Databus_Uniqueness(UINT);
      bool Reset_Test(UINT);
      bool AddressBus_Uniqueness(UINT, USHORT chan_list);
      bool Bulk_Interlock(UINT);
      bool Cable_Interlocks(UINT);
      bool DUT_Site_On(UINT);
      bool Channel_DAC_Uniqueness(UINT, USHORT chan_list);
      bool Temperature_Sensor(UINT, USHORT chan_list);

      bool Internal_Supply_Checks(UINT, USHORT);
      bool Measure_Ground(UINT, USHORT);
      bool Measure_VREFs(UINT, USHORT);
      bool Measure_Supplies(UINT, USHORT);

      bool Load_and_Cal_Checks(UINT, USHORT);
      bool ISink_Test(UINT);

      bool Bulk_Supply_Checks(UINT, USHORT);
      bool Bulk_Ref(UINT);
      bool VProg_IProg(UINT);
      bool Bulk_HVEN(UINT);
      bool Sweep_VProg(UINT);

      bool Source_Checks(UINT, USHORT);
      bool Source_VRanges(UINT, USHORT);
      bool Meter_Filter(UINT, USHORT);
      bool Source_Bandwidth_Settings(UINT, USHORT);
      bool Integr_Out(UINT, USHORT);
      bool Source_Bandwidth_RiseTime(UINT, USHORT);
      bool Source_Bandwidth_FallTime(UINT, USHORT);
      bool IClamp_Enable(UINT, USHORT);
      bool IClamp_Gain(UINT, USHORT);

      bool Ammeter_Checks(UINT, USHORT);
      bool Current_Measurement(UINT, USHORT);
      bool Current_Ranges(UINT, USHORT);
      bool Ammeter_Supply_Stability(UINT, USHORT);

      bool Loopback_Tests(UINT, USHORT);
      bool Loopback_Source_and_Voltmeter(UINT, USHORT);
      bool Loopback_Bandwidth_Settings(UINT, USHORT);
      bool Small_Voltages(UINT, USHORT);

      bool Energy_Tests(UINT, USHORT);
      bool Energy_Reserve(UINT, USHORT);
      bool Energy_Threshold(UINT, USHORT);

	  bool DUTIO_Tests(UINT, USHORT);


      // Utility functions
      UINT  _Fall_Time(double*, UINT, double, double, UINT);
      UINT  _Rise_Time(double*, UINT, double, double, UINT);
      bool  _Test_One_Voltage(UINT, UINT, double, double, bool, double, bool, int&);
      UTL::PinML _GetPinsForSlot( UINT slot);
      UTL::PinM  _GetPinForSlotChannel( UINT slot, UINT channel);
      std::string oviPinName (int vs1kSlot);


      // Get Optool Opvar variables
      UTL::StringS   OpVarName;    // used multiple times when getting OpVar values
      UTL::IntS      SelectedChan;
      UTL::BoolS     EnableAllTests;                  
      UTL::BoolS     EnableDigitalTests;                  
      UTL::BoolS     EnableInternalSupplyTests;           
      UTL::BoolS     EnableISinkTest;                     
      UTL::BoolS     EnableVProgIProgTest;                
      UTL::BoolS     EnableSweepVProgTest;                
      UTL::BoolS     EnableSourceVRangesTest;             
      UTL::BoolS     EnableSourceBandwidthRisetimeTest;   
      UTL::BoolS     EnableSourceBandwidthFalltimeTest;   
      UTL::BoolS     EnableIClampEnableTest;              
      UTL::BoolS     EnableIClampGainTest;                
      UTL::BoolS     EnableCurrentMeasurementTest;        
      UTL::BoolS     EnableCurrentRangesTest;             
      UTL::BoolS     EnableLoopbackSourceAndVoltmeterTest;
      UTL::BoolS     EnableSmallVoltagesTest;             
      UTL::BoolS     EnableEnergyTests;                   
      UTL::BoolS     EnableDutI0AltVIChk;                 
      UTL::BoolS     EnableDutIOHVInterconnectChk;                    
      UTL::BoolS     EnablePlot;

      // Get Optool Opvar Utility functions - remove when VS1K diags are derived from DCVBase
      void PlotXYArrayOfFloatS1D(
                                  UTL::ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
                                  const UTL::FloatS&  sampleDelay,       // time delay between samples                         // 
                                  const UTL::StringS& plotFileName,      // plotFileName,
                                  const UTL::StringS& title,             // plotTitle,
                                  const UTL::StringS& xLabel,            // XLabel,
                                  const UTL::StringS& yLabel,            // YLabel,
                                  const UTL::StringS& serialNumber,      // Serial Number of board
                                  const UTL::StringS& seriesPrefix,      // SeriesPrefix,
                                  const UTL::StringS1D& seriesStringS1D, // seriesStringArray,
                                  const UTL::BoolS1D& IsDim1Selected,    // Dimension Selection Bool,
                                  const UTL::BoolS& savePngBool = false, // save a plot in png file format
                                  const UTL::BoolS& showGridBool = true, // Show Grid
                                  const UTL::IntS& plotLinesPointsStyle = 0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );


   public:
      VS1K_CHECKER ();
      bool Checker(UINT);
	  static LB_TYPE CurrentLoadBoardType;
	  void SetupChecker();

};

