
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_brd_DUT_io_chk.cpp
/// \brief    vis72_brd_DUT_io_chk is used to verify the connection between 
///           the DUT and the board. also a certain board-integrity test is performed
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include "vis72_brd_DUT_io_chk.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "include/dev/DcvApiPmu.h"
#include "SYSTEMDiag.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace VIS72::VI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;


//SPR190211. Per guidance from management and HW, I Added a workaround in PMVIx DutIO to force a -2.5v and trigger a measurement.
// Without this workaround, some Modules will oscillate after powercycle and cause the AUX test to fail on the PVM measuremets.
void vis72_brd_DUT_io_chk::TempWorkaround (){
  
  UTL::PinML mypins = UTL_VOID;
 
  ///////////////first determine number of slots/////////////////////////////
  DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
  int number_of_slots = 0;
  
  while( DCVSelectNextPins( mypins ))
    {
      number_of_slots++;
    }
  
  ////////now fill the perBoardArray with the PinMLs/////////////////////////
  DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
  DCVSelectFirstPins( mypins );
  UTL::ArrayOfPinML perBoardPins( number_of_slots );
  std::vector<unsigned> perBoardPinsNums(number_of_slots, 0);
  for( int i = 0; i < number_of_slots; i++ )
    {
      perBoardPins[ i ] = mypins;
      perBoardPinsNums[ i ] = mypins.GetNumPins();
      DCVSelectNextPins( mypins );
    }
  ////////now fill the perSegbusPerBoard Array with the PinMLs//////////////
  DCVSelectMode( SELECT_PER_PVM_PER_BOARD );
  DCVSelectFirstPins( mypins );
  UTL::ArrayOfPinML perPvmPerBoardPins( number_of_slots );
  for( int i = 0; i < number_of_slots; ++i )
    {
      perPvmPerBoardPins[ i ] = mypins;
      DCVSelectNextPins( mypins );
    }
  
  //now run trough all the boardpins sequential
  unsigned perBoardPinBase = 0;
  for( int i = 0; i < number_of_slots; ++i )
    {
      
      UTL::PinML myParallelPerBoardPins = perBoardPins[i];
      UTL::PinML myPerPvmPerBoardPins = perPvmPerBoardPins[i];
      unsigned perBoardPinsNum = perBoardPinsNums[i];
      
      // Force 5V, with current limit = 0.1A
      double vForce      = 0.0;
      
      const double vForceRange = 16.0;
      const double iLimit      = 0.2;
      const double iRange      = 0.1;
      // intern to extern
      const int calRelays =
	VIS72::VI::REL_CON_BHF_SHF |
	VIS72::VI::REL_CON_BHS_SHS |
	VIS72::VI::REL_CON_BLF_SLF |
	VIS72::VI::REL_CON_BLS_SLS |
	VIS72::VI::REL_CON_BHG_SHG |
	VIS72::VI::REL_CON_CAL_FRC |
	VIS72::VI::REL_CON_CAL_SNS |
	VIS72::VI::REL_CON_GRP1_SNS |
	VIS72::VI::REL_CON_GRP2_SNS |
	VIS72::VI::REL_CON_GRP3_SNS |
	VIS72::VI::REL_CON_RES_HIZ;
      
      DcvPmu *gpmu = new DcvPmu();
      
      int SlotNo = GetSlotNumber(myParallelPerBoardPins[0]);
      ///std::cout<<" in  workAround SlotNo = "<<SlotNo<<std::endl;
      int gpmu_slot = getTHCtlForSlot(SlotNo);
      
      
      // Init the PMU used for this instrument slot.
      gpmu->init(gpmu_slot);
      
      gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit,
                  iRange,  DcvPmu::ForceVoltage);
      
      gpmu->close_relay_cal_bus(gpmu_slot, 1);
      
      // Open K47, K5 that are closed under close_relay_cal_bus()
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5
      
      
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", true); // K48
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", true); //K9
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", true); //K11
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHF", false); // K3
      //No Connection to the external DVM
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K44
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K41
      
      
      SetCalibrationRelay(
			  myParallelPerBoardPins,
			  (VIS72::VI::VIS72_CALIBRATION_RELAYS)
			  (
			   VIS72::VI::REL_CON_BHF_SHF |
			   VIS72::VI::REL_CON_BHS_SHS |
			   VIS72::VI::REL_CON_BLS_SLS |
			   VIS72::VI::REL_CON_BHG_SHG
			   ),
			  true );
      
      TIME.Wait(0.001); //stable wait, but could be optimized
      
      SetCalibrationRelay(
			  myParallelPerBoardPins,
			  (VIS72::VI::VIS72_CALIBRATION_RELAYS)
			  (
			   VIS72::VI::REL_CON_CAL_FRC |
			   VIS72::VI::REL_CON_CAL_SNS |
			   VIS72::VI::REL_CON_GRP1_SNS |
			   VIS72::VI::REL_CON_GRP2_SNS |
			   VIS72::VI::REL_CON_GRP3_SNS |
			   VIS72::VI::REL_CON_RES_HIZ
			   ),
			  true );
      
      //Connect the internal 10k sense connection, Disconnect DGS AD5560 to GND
      VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
			  AD5560_DPS_REG2_INT10K_WE |
			  AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
			  AD5560_DPS_REG2_GPO_WE);
      //
      VI_DIAGS().RegWrite(myParallelPerBoardPins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
			  SWITCH_CONTROL_CAL_MOS_WE |
			  SWITCH_CONTROL_CBIT_WE |
			  SWITCH_CONTROL_BYPASS_WE);
      //Write Configuration
      //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
      VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x0002 |
			  PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0xC00 |
			  PVM_MEASURE_CONFIG_AUTO_NULL_WE |
			  PVM_MEASURE_CONFIG_NULL_WE |
			  PVM_MEASURE_CONFIG_LOOPBACK_WE |
			  PVM_MEASURE_CONFIG_STORE_ALL_WE);
      
      //Because the Sense is connected the settling time of the PVM is bigger 32*0x16=512 samples
      //Do not automatic connecting of the HiF/HiS and DGS to the PVM because the voltage comes from the THCtl PMU
      VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_VAL_WE | 0x20 |
			  PVM_SETTLING_DELAY_MANU_WE | PVM_SETTLING_DELAY_MANU); // | 0x04000400);        //Use External switches
      
      // Activate DAC value for the force
      gpmu->gate_on(gpmu_slot, 1);
      TIME.Wait(0.1); //stable wait, but could be optimized
      
      int Range=0;
      
      VI_DIAGS().RegWrite(myPerPvmPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET));
      
      bool retrieveXmlParams( true );
      double  XMLPARAM_vForce=-2.5;
      retrieveXmlParams &= DiagSupportAPI::GetCharParameter("FV_WorkAround",XMLPARAM_vForce );
      vForce = XMLPARAM_vForce;

      gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit, iRange,  DcvPmu::ForceVoltage);
      TIME.Wait(0.001); //stable wait, but could be optimized

      // the following line will stop the oscillation
      //Start the ADC Measurement
      VI_DIAGS().RegWrite(myPerPvmPerBoardPins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM); 
      //Wait until Measurement Ready
      VI.Wait(myParallelPerBoardPins);
      int Sim_Result(0);
      VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEASURED_VALUE, Sim_Result);
      
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", false); // K48
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); //K9
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", false); //K11
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K41
      UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K44
      
      // Open K11
      gpmu->open_relay_cal_bus(gpmu_slot, 1);
      
      TIME.Wait(0.001); //stable wait, but could be optimized
      
      // disconnect the calibration relays
      SetCalibrationRelay( myPerPvmPerBoardPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
      
      // update myParallelPerBoardPins base
      perBoardPinBase += perBoardPinsNums[i];
      
      // reinit the gpmu to get it in a default save state
      gpmu->init(gpmu_slot);
      TIME.Wait(0.01); //stable wait, but could be optimized  
      FullInitialize();  
      TIME.Wait(0.01); //stable wait, but could be optimized  
      delete gpmu;
    }// loop per slot
}//Temp Workaround

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_DUT_io_chk::RunTask()
{
    unsigned const int CONNECT_P5V_AUX    = 0x01;
    unsigned const int CONNECT_P15V_DGS   = 0x02;
    unsigned const int CONNECT_N15V_DGS   = 0x04;
    unsigned const int CONNECT_IO4        = 0x08;
    
    const char* char_FingerboardName = "LTXC_PHX_FINGER_PMVIx";
    const char* alt_FingerboardName  = "LTXC_FB_PMVIx";

    //Variable, which is return value for RunTask, default true, false when test failed
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    int XMLPARAM_tnStart = 0;
    int XMLPARAM_tnEnd = 0;
    UTL::PinML mypins = UTL_VOID;
    bool XMLPARAM_DoWorkaround(false);
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );     
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("Do_Workaround",XMLPARAM_DoWorkaround);     
            
    DLOG::DLogTestTitle("DUT IO Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    // force -2.5v from the thctl through the backlane to the Pvm and have it trigger to make a measurement to clear the noise.
    if (XMLPARAM_DoWorkaround)
      TempWorkaround();

    //retreive the current and voltage ranges
    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );
    std::vector<VIS72_RANGES> FVRange;
    getDPSRangesandAveraging( FVRange );

    std::vector<VIS72_RANGES> PVMRange;
    getPVMRangesandAveraging( PVMRange );

    std::vector<VIS72_RANGES> ADC_DPSRange;
    getDPSMVRangesandAveraging( ADC_DPSRange );

    //necessary for variable STD_Log comment
    std::ostringstream cmd;
    
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    
    // Goal of this test is to check each individual pin. on 2 possible failures
    // a open or a short. 
    // to check a pin sometimes a few other pins need to be working correctly.
    // Therefore this test can't see multiple fails correctly, one fail at a time is seen correctly

    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );

    while(DCVSelectNextPins(mypins))
    {  
        /*
         _____ _                       ____                      _
        |  ___(_)_ __   __ _  ___ _ __| __ )  ___   __ _ _ __ __| |
        | |_  | | '_ \ / _` |/ _ \ '__|  _ \ / _ \ / _` | '__/ _` |
        |  _| | | | | | (_| |  __/ |  | |_) | (_) | (_| | | | (_| |
        |_|   |_|_| |_|\__, |\___|_|  |____/ \___/ \__,_|_|  \__,_|
                      |___/
         */
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        
        int module;
        int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();
        int phCageSlot = translator.systemSlot2physicalCageSlot(slot, module);
        
        Core::Instrument *lbInstr;
        if (!using_sim)
        {
            lbInstr = DiagSupportAPI::getMainStreet(module);
        }
        if (!lbInstr && !using_sim)
        {
            DLOG::DLogFailMessage(slot, 0, 0, "MainStreet loadBoard resource not found. Is the Mainstreet loadboard installed?", ""); 
            continue;
        }

        std::vector<std::string> fbNameList = {char_FingerboardName, alt_FingerboardName};
        bool finger_ok = DiagSupportAPI::rightFingerBoard(lbInstr, slot, fbNameList);

        if(!finger_ok && !using_sim)
        {
            std::ostringstream buff;
            buff << "Finger board does not match what the PMVI DUT IO test expects: ";
            buff << char_FingerboardName << " or " << alt_FingerboardName << " PN 974-1540";
            DLOG::DLogFailMessage(slot, 0, 0, buff.str().c_str(), "");
            continue;
        }
        
        //clear the cmd and fill it whit the right data
        cmd.str("");
        cmd << "slot" << phCageSlot;

        const int fingerGpioAddr = 0x30 ;

        Core::I2C_Gpio *fngrGpio;
        if (!using_sim)
        {
            const Core::InstrumentBusSM &busSM = lbInstr->getBus();
            Core::I2C_Bus &i2cBus = busSM.getI2cBus(cmd.str());
            fngrGpio = new Core::I2C_Gpio(i2cBus, fingerGpioAddr);
            fngrGpio->setGpio(hwc, 0x0);
        } 
        Cosmos::MicroSecDelay::wait(100000);//stable wait, but could be optimized

        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, 0x0);
        } 
        //************************************************************************************************
        //Testing HIF by doing a FV while HIS is connected to GND by the cbit/bypass
        //clamp is set to 100mA, because HIS is not functional, the current will clamp when HIF/LOF is 
        //connected.
        //************************************************************************************************
        
        //connect the cbit and the bypass. so that the HIS is grounded with a 100 Ohm to ground
        //because we want the current to clip, so that it is proved that the HIF/LOF path works
        connectCbit( mypins, true );
        connectBypass( mypins, true );
        VI.Force(mypins, VI_FORCE_V, 2.5, 2.5 , 0.2 , -0.1 );
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        //connect the LOS to gnd, because we are only testing HIF/LOF
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        VI.Gate(mypins, VI_GATE_ON);
        FloatM1D MI_DURING_HIF_TEST( mypins.GetNumPins() );
        DPSMI( mypins, MI_DURING_HIF_TEST, 1.0, 0.1 );
        
        double HIFExpectedCurrent;
        double HIFCurrentError;
        double specLo, specHi;
        DiagSupportAPI::GetTaskLimits("HIF_TEST_MI" ,  HIFExpectedCurrent, specLo, specHi, 0.087, 0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("HIF_TEST_ERROR_MI" ,  HIFCurrentError, specLo, specHi, 0.03, 0.0, 0.0 );
        /* Datalog here with the function which also gives information of the possible reason */
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                10,
                MI_DURING_HIF_TEST,
                HIFExpectedCurrent,
                HIFCurrentError, //30mA error
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_AMP,
                "HIF to ForceHigh Test",
                HIF_TO_FORCEHIGH );
        
        //disconnect the bypass and cbit
        connectCbit( mypins, false );
        connectBypass( mypins, false );
 
        //************************************************************************************************
        //Testing HIS by doing a FV with REMOTE sense and LOCAL sense and do a MI measurement.
        //and compare both results
        //************************************************************************************************
        FloatM1D MIlogResult( mypins.GetNumPins(), 0.0 );
        FloatM1D MVlogResult( mypins.GetNumPins(), 0.0 );
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        //connect LOS to gnd of the board, because its not subject of the test.
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        VI.Gate(mypins, VI_GATE_ON);
        //forcing -0.119 Volt with remote sense should give about 175mA.
        VI.Force(mypins, VI_FORCE_V, 0.119, 2.5 , 0.2 , -0.1 );
        TIME.Wait( 0.01 );
        
        FloatM1D MI_DURING_HIS_TEST_P1( mypins.GetNumPins() );
        FloatM1D MI_DURING_HIS_TEST_P2( mypins.GetNumPins() );
        FloatM1D MV_DURING_HIS_TEST_P1( mypins.GetNumPins() );
        FloatM1D MV_DURING_HIS_TEST_P2( mypins.GetNumPins() );
        
        DPSMI( mypins, MI_DURING_HIS_TEST_P1, 1.0, 0.175 );
        DPSMV( mypins, MV_DURING_HIS_TEST_P1, 2.5, 0.119 );
        
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
        //keeps the LOS connected to the ground of the board, because it is not subject of the test.
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        VI.Gate(mypins, VI_GATE_ON);
        
        //forcing 0.119 Volt with remote sense should give about 175mA.
        VI.Force(mypins, VI_FORCE_V, 0.119, 2.5 , 0.2 , -0.1 );

        DPSMI( mypins, MI_DURING_HIS_TEST_P2, 1.0, 0.175 );
        DPSMV( mypins, MV_DURING_HIS_TEST_P2, 2.5, 0.119 );

        //difference should be in the range of 0V.
        MIlogResult = MI_DURING_HIS_TEST_P1 - MI_DURING_HIS_TEST_P2; 
        MVlogResult = MV_DURING_HIS_TEST_P1 - MV_DURING_HIS_TEST_P2;

        double HISExpectedVoltage;
        double HISVoltageError;
        double HISExpectedCurrent;
        double HISCurrentError;
        
        DiagSupportAPI::GetTaskLimits("HIS_TEST_MV" ,       HISExpectedVoltage, specLo, specHi, 0.0,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("HIS_TEST_ERROR_MV" , HISVoltageError,    specLo, specHi, 0.025,   0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("HIS_TEST_MI" ,       HISExpectedCurrent, specLo, specHi, 0.03,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("HIS_TEST_ERROR_MI" , HISCurrentError,    specLo, specHi, 0.03,   0.0, 0.0 );
        
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                20, 
                MVlogResult,
                HISExpectedVoltage,
                HISVoltageError,
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_VOLT,
                "MV during HIS test",    
                30, 
                MIlogResult,
                HISExpectedCurrent, 
                HISCurrentError, 
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_AMP,
                "MI during HIS test",
                HIS_SENSE ); 

        //************************************************************************************************
        //Testing LOS by manipulating the voltage on the LOS pin
        //************************************************************************************************
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
        VI.Gate(mypins, VI_GATE_ON);
        //forcing 0.119 Volt with remote sense should give about 175mA.
        VI.Force(mypins, VI_FORCE_V, 0.119, 2.5 , 0.2 , -0.1 );
        
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        
        //connect the cbit and the bypass. so that the HIS is grounded with a 100 Ohm to ground
        connectCbit( mypins, true );
        connectBypass( mypins, true );
        
        FloatM1D MV_DURING_LOS_TEST_1( mypins.GetNumPins() );
        FloatM1D MV_DURING_LOS_TEST_2( mypins.GetNumPins() );
        
        //The diode connections are verified during this test
        //connect the +15Volt, so that the dutgndsense is pulled high
        //this pulls the low-sense higher then the high-sense and the
        //voltage measurement with the DPS should then be negative.
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, CONNECT_P15V_DGS);
        }
        TIME.Wait( 0.2 ); //stable wait, but could be optimized
        DPSMV( mypins, MV_DURING_LOS_TEST_1, 2.5, -0.8); 
        
        //double MVexp1 = -0.8;
        //when the positive diode is working correctly, then the voltage should be in 
        //the range -0.6   -1.2
        //double accuracyLimitMV = 0.2;        

        //connect the -15Volt, so that the dutgndsense is pulled Low
        //this pulls the low-sense lower then the high-sense and the
        //voltage measurement with the DPS should then be positive
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, CONNECT_N15V_DGS);
        }
        TIME.Wait( 0.2 ); //stable wait, but could be optimized
        DPSMV( mypins, MV_DURING_LOS_TEST_2, 2.5, 0.8); 
        
        // the accuracyLimits are set to the inaccurcy of the FV
        //when the positive diode is working correctly, then the voltage should be in 
        //the range -0.6   -1.2
        //accuracyLimitMV = 0.2;
        
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, 0x0);
        }
        
        double LOSExpectedVoltage1;
        double LOSVoltageError1;
        double LOSExpectedVoltage2;
        double LOSVoltageError2;
        
        DiagSupportAPI::GetTaskLimits("LOS_TEST_MV1" ,       LOSExpectedVoltage1, specLo, specHi, -0.8,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("LOS_TEST_ERROR_MV1" , LOSVoltageError1,    specLo, specHi, 0.2,   0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("LOS_TEST_MV2" ,       LOSExpectedVoltage2, specLo, specHi, 0.8,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("LOS_TEST_ERROR_MV2" , LOSVoltageError2,    specLo, specHi, 0.2,   0.0, 0.0 );
        
       
        //Datalog here with the function which also gives information of the possible reason
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                40, 
                MV_DURING_LOS_TEST_1,
                LOSExpectedVoltage1,
                LOSVoltageError1,
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_VOLT,
                "POS-LOS diodes test",    
                50, 
                MV_DURING_LOS_TEST_2,
                LOSExpectedVoltage2,
                LOSVoltageError2,
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_VOLT,
                "NEG-LOS diodes test",
                LOW_SENSE_AND_DIODES );   
        
        //clean up
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, 0x0);
        }
        connectCbit( mypins, false );
        connectBypass( mypins, false );

        //************************************************************************************************
        //Testing LOF and measuring the current
        //************************************************************************************************

        //use the limits from the HIF_TEST_MI. 
        DiagSupportAPI::GetTaskLimits("HIF_TEST_MI" ,  HIFExpectedCurrent, specLo, specHi, 0.087, 0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("HIF_TEST_ERROR_MI" ,  HIFCurrentError, specLo, specHi, 0.03, 0.0, 0.0 );

        
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                60,
                MI_DURING_HIF_TEST,
                HIFExpectedCurrent,
                HIFCurrentError, //30mA error
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_AMP,
                "LOF test",
                LOF_TO_FORCELOW );
        
        //************************************************************************************************
        //Testing AUX by manipulating the voltage and measuring this back with the AUX pin
        //************************************************************************************************
        //now disconnect the VI again
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
 
        //connect the bypass. so that the HIS is connected to the AUX pin
        connectBypass( mypins, true );

        FloatM1D MV_DURING_AUX_TEST( mypins.GetNumPins() );
        
        //connect the +5V aux
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, CONNECT_P5V_AUX);
        }

        TIME.Wait( 0.2 ); //stable wait, but could be optimized
        //when all connections are present ,then this test should give a voltage of about 0.550V

        PVMMV( mypins, MV_DURING_AUX_TEST, 10.0, 0.825);  

        //MVexp1 = 0.825;

        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, 0x0);
        }
        
        double LOFAUXExpectedVoltage;
        double LOFAUXVoltageError;
      
        DiagSupportAPI::GetTaskLimits("LOF_AUX_TEST_MV" ,       LOFAUXExpectedVoltage, specLo, specHi, 0.825,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("LOF_AUX_TEST_ERROR_MV" , LOFAUXVoltageError,    specLo, specHi, 0.1,   0.0, 0.0 );
       //the results from the HIS test are also used. to pinpoint any error 
        //Datalog here with the function which also gives information of the possible reason
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                70,
                MV_DURING_AUX_TEST,
                LOFAUXExpectedVoltage,
                LOFAUXVoltageError, 
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_VOLT,
                "AUX test",
                AUX_TO_LP );
       
        //************************************************************************************************
        //Testing LOF_2 for pins which have an extra ground
        //************************************************************************************************
        //first do an MI-measurement 
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
        VI.Gate(mypins, VI_GATE_ON);
        //forcing 0.119 Volt with remote sense should give about 175mA.
        VI.Force(mypins, VI_FORCE_V, 0.119, 2.5 , 0.2 , -0.1 );
        FloatM1D LOF_MI_TST( mypins.GetNumPins(), 0.0 );
        
        DPSMI( mypins, LOF_MI_TST, 1.0, 0.175 );
        
        //now disconnect the VI again
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
        
        double LOFAUXExpectedCurrent;
        double LOFAUXCurrentError;
      
        DiagSupportAPI::GetTaskLimits("LOS_AUX_TEST_MI" ,       LOFAUXExpectedCurrent, specLo, specHi, 0.175,  0.0, 0.0 );
        DiagSupportAPI::GetTaskLimits("LOF_AUX_TEST_ERROR_MI" , LOFAUXCurrentError,    specLo, specHi, 0.06,   0.0, 0.0 );
       //the results from the HIS test are also used. to pinpoint any error 
        //Datalog here with the function which also gives information of the possible reason
        dlogPassed &= logMultiPinsResultWithFailinformation(
                mypins,
                80, 
                MV_DURING_AUX_TEST,
                LOFAUXExpectedVoltage,
                LOFAUXVoltageError, 
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_VOLT,
                "MV during LOF_2 test",    
                90, 
                LOF_MI_TST,
                LOFAUXExpectedCurrent, 
                LOFAUXCurrentError, 
                DLOG::DLOG_SCALE_MILLI,
                DLOG::DLOG_UNIT_AMP,
                "MI during LOF_2 test",
                LOF_2 ); 
        //************************************************************************************************
        //Clean up
        //************************************************************************************************
        if (!using_sim)
        {
            fngrGpio->setGpio(hwc, 0x0);
            delete fngrGpio;
        }
        connectCbit( mypins, false );
        connectBypass( mypins, false );
        
        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );

   }
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_brd_DUT_io_chk::DPSMI( const UTL::PinML mypins, FloatM1D &Result, const FloatM currentRange, const double simulatedCurrent )
{
    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
    int slot = (*pinIter).GetBoardSlot();
    int chan = (*pinIter).GetBoardChannel();
    VI.ClearMeasurements(mypins);
    //do MI measurement
    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
    VI.SetMeasureIRange( mypins, currentRange );
    TIME.Wait( 0.2 ); //stable wait, but could be optimized
    VI.SetSamplesAverageCount(mypins, 128 );
    
    VI.SetTimeout(2);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.2 ); //stable wait, but could be optimized
    
    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.2 ); //stable wait, but could be optimized

    VI.ReadMeasureAverage ( mypins , Result, simulatedCurrent );
    VI.ClearMeasurements(mypins);
}

void vis72_brd_DUT_io_chk::PVMMV( const UTL::PinML mypins, FloatM1D &Result, const FloatM voltageRange, const double simulatedVoltage )
{
    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
    int slot = (*pinIter).GetBoardSlot();
    int chan = (*pinIter).GetBoardChannel();
    VI.ClearMeasurements(mypins);
    //do a PVM measurement
    VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
    VI.SetMeasureVRange( mypins, voltageRange );
    VI.SetMeasureVRange(mypins, voltageRange );
    VI.SetSamplesAverageCount(mypins, 128 );
    VI.SetTimeout(2);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.1 ); //stable wait, but could be optimized
    
    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    
    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.1 ); //stable wait, but could be optimized
    VI.ReadMeasureAverage(mypins, Result, simulatedVoltage );
    VI.ClearMeasurements(mypins);
}

void vis72_brd_DUT_io_chk::DPSMV( const UTL::PinML mypins, FloatM1D &Result, const FloatM voltageRange, double simulatedVoltage )
{
    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
    int slot = (*pinIter).GetBoardSlot();
    int chan = (*pinIter).GetBoardChannel();
    VI.ClearMeasurements(mypins);
    //do a PVM measurement
    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
    VI.SetMeasureVRange( mypins, voltageRange );
    VI.SetSamplesAverageCount(mypins, 1024 );
    TIME.Wait( 0.1 ); //stable wait, but could be optimized

    VI.SetTimeout(2);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.1 ); //stable wait, but could be optimized
    
    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
    }

    TIME.Wait( 0.1 ); //stable wait, but could be optimized
    VI.ReadMeasureAverage(mypins, Result, simulatedVoltage );
    VI.ClearMeasurements(mypins);
}

bool vis72_brd_DUT_io_chk::logMultiPinsResultWithFailinformation(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber1,
                                const UTL::FloatM1D&                        measuredResult1,
                                double                                      expected1,
                                double                                      accuracyLimit1,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling1,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit1,
                                const char*                                 comment1,
                                int                                         testIdNumber2,
                                const UTL::FloatM1D&                        measuredResult2,
                                double                                      expected2,
                                double                                      accuracyLimit2,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling2,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit2,
                                const char*                                 comment2,
                                DUT_IO_CHECK_TEST                           mode
                                ) const
{
    const int pinsWithExtraGround[] = {0,1,2,3,4,5,6,7,8,12,13,14,15,16,17,18,19,20,21,22,23,33,36,37,40,41,43,46,47,50,51,53,69 };
    const int NUMBER_OF_EXTRA_GROUNDS = 33;
     //const values which are use during the logging, but never changed
    const int                                         numDigits = -1;
    const LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio = LTXC::DCVAPI::DLOG::STDF_RATIO_LINEAR;
    
    bool dlogPassed = true;

    int i = 0;

    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i)
    {
        //we don't use the PVM, so all measurements need to be made sequential
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();
        
        bool failCheck1 = true;
        bool failCheck2 = true;
        bool failCheck = true;
        bool log = true;
        
        /* check if this code needs to be runned */
        if( LOF_2 == mode )
        {
            log = false;
            //now we are checking LOF_2. Check if we have a pin with 2 LOF connections.
            for( int i = 0; i < NUMBER_OF_EXTRA_GROUNDS; ++i )
            {
                if( pinsWithExtraGround[ i ] == chan )
                {
                    log = true;
                }
            }
        }
        else if( LOF_TO_FORCELOW == mode )
        {
            //now we are checking LOF_2. Check if we have a pin with 2 LOF connections.
            for( int i = 0; i < NUMBER_OF_EXTRA_GROUNDS; ++i )
            {
                if( pinsWithExtraGround[ i ] == chan )
                {
                    log = false;
                }
            }
        }

        if( log )
        {
            failCheck1 &= DLOG::DLog(
                testIdNumber1,
                slot,
                chan,
                measuredResult1[ SITE_1 ][ i ],  //measured result always single site
                expected1,                         // expected value
                expected1 - accuracyLimit1, expected1 + accuracyLimit1,   // lower & upper limits calculation
                displayScaling1,
                baseUnit1,
                comment1,
                numDigits,
                stdfRatio );

            failCheck2 &= DLOG::DLog(
                testIdNumber2,
                slot,
                chan,
                measuredResult2[ SITE_1 ][ i ],  //measured result always single site
                expected2,                         // expected value
                expected2 - accuracyLimit2, expected2 + accuracyLimit2,   // lower & upper limits calculation
                displayScaling2,
                baseUnit2,
                comment2,
                numDigits,
                stdfRatio );    
        }

        failCheck = failCheck1 & failCheck2; //check if one or more tests failed
        
        
        //when a fail is seen, log a failmessage with the information
        //also log is needed.
        if( ( false == failCheck )  && log  )
        {
            dlogPassed = false;
            
            //now check the reason 
            switch( mode )
            {
                case HIS_SENSE:
                {
                    DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "HIS problem", "" );
                    break;
                }
                case LOW_SENSE_AND_DIODES:
                {
                    if(
                        (( measuredResult1[ SITE_1 ][ i ] - measuredResult2[ SITE_1 ][ i ]) > -0.5 ) &&
                        (( measuredResult1[ SITE_1 ][ i ] - measuredResult2[ SITE_1 ][ i ]) < 0.5 )
                       )
                    {
                        //when the difference between measurement 1 and 2 is not more then 0.5Volt, then the modulation of the 15V on the LOS-connection
                        //didn't had enough effect. Therefore the los-is not connected properly
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "LOS connection has a problem", "" );
                    }
                    if( measuredResult1[ SITE_1 ][ i ] < -2.0 ) 
                    {
                        //when the difference between measurement 1 and 2 is not more then 0.5Volt, then the modulation of the 15V on the LOS-connection
                        //didn't had enough effect. Therefore the los-is not connected properly
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "POS LOS diode is opened", "" );
                    }
                    if( measuredResult1[ SITE_1 ][ i ] > 2.0)
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "NEG LOS diode is opened", "" );
                    }
                    
                    break;
                }
                case LOF_2:
                {
                    if(( measuredResult1[ SITE_1 ][ i ]  > 500e-3 ) &&  ( measuredResult1[ SITE_1 ][ i ] < 725e-3 ) && ( measuredResult2[ SITE_1][i] < 10e-3 ) )
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "LOF_1 disconnected", "" );
                    }
                    else
                    if(( measuredResult1[ SITE_1 ][ i ]  > 0.9 ) &&  ( measuredResult1[ SITE_1 ][ i ] < 1.5 ) && ( measuredResult2[ SITE_1 ][ i ] < 0.2 ) && ( measuredResult2[ SITE_1 ][ i ] > 0.0 ) )
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "LOF_2 disconnected", "" );
                    }
                    else
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber2 + 1000, "Unknown Problem", "" );
                    }
                    break;
                }
                default:
                {
                    
                    std::cout << "not a valid option is chosen" << std::endl;
                    break;
                }
            }
        }
    }

    return dlogPassed;
}

bool vis72_brd_DUT_io_chk::logMultiPinsResultWithFailinformation(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measuredResult,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                const char*                                 comment,
                                DUT_IO_CHECK_TEST                           mode
                                ) const
{
    const int pinsWithExtraGround[] = {0,1,2,3,4,5,6,7,8,12,13,14,15,16,17,18,19,20,21,22,23,33,36,37,40,41,43,46,47,50,51,53,69 };
    const int NUMBER_OF_EXTRA_GROUNDS = 33;
    //const values which are use during the logging, but never changed
    const int                                         numDigits = -1;
    const LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio = LTXC::DCVAPI::DLOG::STDF_RATIO_LINEAR;
    
    bool dlogPassed = true;

    int i = 0;

    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i)
    {
        //we don't use the PVM, so all measurements need to be made sequential
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();

        bool failCheck = true;
        bool log = true;
        
        /* check if this code needs to be runned */
        if( LOF_2 == mode )
        {
            log = false;
            //now we are checking LOF_2. Check if we have a pin with 2 LOF connections.
            for( int i = 0; i < NUMBER_OF_EXTRA_GROUNDS; ++i )
            {
                if( pinsWithExtraGround[ i ] == chan )
                {
                    log = true;
                }
            }
        }
        else if( LOF_TO_FORCELOW == mode )
        {
            //now we are checking LOF_2. Check if we have a pin with 2 LOF connections.
            for( int i = 0; i < NUMBER_OF_EXTRA_GROUNDS; ++i )
            {
                if( pinsWithExtraGround[ i ] == chan )
                {
                    log = false;
                }
            }
        }
        
        if( log )
        {
            failCheck &= DLOG::DLog(
                testIdNumber,
                slot,
                chan,
                measuredResult[ SITE_1 ][ i ],  //measured result always single site
                expected,                         // expected value
                expected - accuracyLimit, expected + accuracyLimit,   // lower & upper limits calculation
                displayScaling,
                baseUnit,
                comment,
                numDigits,
                stdfRatio );
        }
        
        //when a fail is seen, log a failmessage with the information
        if(( false == failCheck ) && log )
        {
            dlogPassed = false;
            
            //now check the reason 
            switch( mode )
            {
                case HIF_TO_FORCEHIGH:
                {
                    DLOG::DLogFailMessage( slot, chan, testIdNumber + 1000, "HIF or LOF problem", "" );  
                    break;
                }      
                case LOF_TO_FORCELOW:                 
                {
                    if((  measuredResult[ SITE_1 ][ i ] <  0.6e-3   && measuredResult[ SITE_1 ][ i ] > 0.15e-3  )  )
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber + 1000, "LOF is open", "" ); 
                    }
                    else
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber + 1000, "HIF or LOF problem", "" );  
                    }
                    break;
                }
                case AUX_TO_LP:
                {
                    if(  measuredResult[ SITE_1 ][ i ] <  0.01 )
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber + 1000, "AUX is open", "" ); 
                    }
                    else
                    {
                        DLOG::DLogFailMessage( slot, chan, testIdNumber + 1000, "Unknown problem", "" );  
                    }
                     break;
                }
                default:
                {
                    std::cout << "not a valid option is chosen" << std::endl;
                    break;
                }
            }
        }
    }

    return dlogPassed;
}
