//******************************************************************************
//
//  Module : LevelsTM.hxx
//  Purpose: Header file for LevelsTM
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_LEVELSTM_HXX_)
#define _LEVELSTM_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
// #include <IDrivers/LTXdiags.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class LevelsTM : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      LevelsTM( void );
      ~LevelsTM( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      void setupTask(evc_Pgid testPins, int testSel);

#if 0
    enum {
	EnableDriver = 0,
	EnableVTRM,                //1
	EnableHVTRM,               //2
	EnableComparator,          //3
	EnableDiffComparator,      //4
	EnablePGL,                 //5
	EnableSignalGuard,         //6

	EnablePPMU_VoltageMeasure, //7
	EnablePPMU_VoltageForce,   //8
	EnablePPMU_CurrentMeasure, //9
	EnablePPMU_CurrentForce,   //10
	EnablePPMU_Comparator,     //11
	EnablePPMU_VoltageClamp,   //12
	EnableResistorCal,         //13
	EnableDAC_Cal              //14
    } dcTestSelect;
#endif

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid PinsUT;

      EV_IntArray                         Test_enable;
      EV_PinArray                         Test_pins;
      EV_IntArray                         Board_type;
      EV_IntArray                         Enable_Driver;
      EV_IntArray                         Enable_VTRM;
      EV_IntArray                         Enable_HVTRM;
      EV_IntArray                         Enable_Comparator;
      EV_IntArray                         Enable_Diff_Comparator;
      EV_IntArray                         Enable_PGL;
      EV_IntArray                         Enable_SignalGuard;
      EV_IntArray                         Enable_PPMU_Voltage_Measure;
      EV_IntArray                         Enable_PPMU_Voltage_Force;
      EV_IntArray                         Enable_PPMU_Current_Measure;
      EV_IntArray                         Enable_PPMU_Current_Force;
      EV_IntArray                         Enable_PPMU_Comparator;
      EV_IntArray                         Enable_PPMU_Voltage_Clamp;
      EV_IntArray                         Enable_Resistor_Cal;
      arg_switch                          Characterization_enable;
      EV_IntArray                         Guardband;
      EV_IntArray                         PPMU_Guardband;
      arg_switch                          Analysis_enable;
      EV_FloatArray                       DVH_high_pt;
      EV_FloatArray                       DVH_low_pt;
      EV_IntArray                         DVH_num_points;
      EV_FloatArray                       DVL_high_pt;
      EV_FloatArray                       DVL_low_pt;
      EV_IntArray                         DVL_num_points;
      EV_FloatArray                       VTRM_high_pt;
      EV_FloatArray                       VTRM_low_pt;
      EV_IntArray                         VTRM_num_points;
      EV_FloatArray                       HVTRM_high_pt;
      EV_FloatArray                       HVTRM_low_pt;
      EV_IntArray                         HVTRM_num_points;
      EV_FloatArray                       COMP_high_pt;
      EV_FloatArray                       COMP_low_pt;
      EV_IntArray                         COMP_num_points;
      EV_FloatArray                       PGL_high_pt;
      EV_FloatArray                       PGL_low_pt;
      EV_IntArray                         PGL_num_points;
      EV_FloatArray                       VREF_high_pt;
      EV_FloatArray                       VREF_low_pt;
      EV_IntArray                         VREF_num_points;
      EV_FloatArray                       TCH_high_pt;
      EV_FloatArray                       TCH_low_pt;
      EV_IntArray                         TCH_num_points;
      EV_FloatArray                       TCL_high_pt;
      EV_FloatArray                       TCL_low_pt;
      EV_IntArray                         TCL_num_points;
      EV_FloatArray                       Ppmu_MV_high_pt;
      EV_FloatArray                       Ppmu_MV_low_pt;
      EV_IntArray                         Ppmu_MV_num_points;
      EV_FloatArray                       Ppmu_FV_high_pt;
      EV_FloatArray                       Ppmu_FV_low_pt;
      EV_IntArray                         Ppmu_FV_num_points;
      EV_FloatArray                       Ppmu_IF_IM_high_pt;
      EV_FloatArray                       Ppmu_IF_IM_low_pt;
      EV_IntArray                         Ppmu_IF_IM_num_points;
      EV_FloatArray                       PPCH_high_pt;
      EV_FloatArray                       PPCH_low_pt;
      EV_IntArray                         PPCH_num_points;
      EV_FloatArray                       PPCL_high_pt;
      EV_FloatArray                       PPCL_low_pt;
      EV_IntArray                         PPCL_num_points;
      EV_IntArray                         SaveCalFile;
      EV_IntArray                         ShowErrorAsPercent;
      EV_IntArray                         Enable_PPMU_CMRR_Cal;
      EV_IntArray                         Execution_Mode;
      EV_IntArray                         Generate_Plot_Data;
      EV_IntArray                         UseSerialMeasure;
      EV_IntArray                         SerialMeasDevice;
      EV_IntArray                         Enable_DAC_Cal;
}; // class LevelsTM */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#endif // _LEVELSTM_HXX_
