/*****************************************************************************************

  Module : VX6MemDiags.cxx
  Purpose: TestMethod file VX6MemDiags

  Notes:    This implementation depends on the header file containing the following friend
            declaration anywhere in the VX6MemDiags class declaration:
            
                friend struct memDiagContext;

 *****************************************************************************************/

#include "diagOpVar.hxx"
#include "memDiag.hxx"
#include "memSelfTest.hxx"
#include "diagLoaders.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
//#define DAMP_PARAMETERS

boolean getTestEnabled(const char* parName)
{
	bool tmpBool = false;
	if(DiagSupportLib::GetCharParameter(parName, tmpBool))
		return tmpBool;
	else
		return false;
}

namespace //VX6MEMDIAG;
{
enum TestsEnum {
		IncrPatTest = 0,
		IncrPat =0,
		DecrPatTest = 1,
		DecrPat = 1,
		Prime13Test = 2,
		Prime13Pat =2,
		Prime13NotTest = 3,
		Prime13NotPat= 3,
		AlternatingA5Test = 4,
		PatA5 = 4,
		Alternating5ATest = 5,
		Pat5A =5,
		subTestDefined = 6
     };
enum TestsType {
		SMALL_MEMORY = 0,
		TIMING_EVENT_MEMORY = 1,
		PERIOD_MEMORY = 2,
		TIMING_CT_MEMORY = 3,
		LARGE_MEMORY = 4,
		TG_TIMING_MEM = 5
     };
    const int maxColumn(subTestDefined );

    const char* testNames[maxColumn] = {
    		"IncrPatTest", "DecrPatTest",
			 "Prime13Test", "Prime13NotTest",
			 "AlternatingA5Test", "Alternating5ATest"
    };
    const char* shTestNames[maxColumn] = {
    		"IncrPat", "DecrPat",
    		"Prime13Pat", "Prime13NotPat",
    		"PatA5", "Pat5A"
      };

    //typeOfMemTest = 4
    const int largeMemoryTestCount= 10;
    const std::string largeTaskNames[largeMemoryTestCount] = {
        	 "Dpm_Record_Memory_MC_Diag_1",
        	 "Dpm_Vector_Self_Test",
             "Dpm_Pattern_Memory_MC_Diag_1",
             "Dpm_Vector_Self_Test_HD",
    		 "Dpm_Pattern_Memory_MC_Diag_1_HD",
    		 "Dpm_Repeat_Count_Memory_MC_Diag_0",
    		 "Dpm_Repeat_Count_Memory_MC_Diag_1",
    		 "Dpm_PTSA_Data_Memory_MC_Diag_1",
    		 "Dpm_Control_Memory_MC_Diag",
    		 "Reg_Capt_Data_Memory_Diag_16"
        };
    //typeOfMemTest = 0
    const int smallMemoryTestCount= 21;
    const std::string smallTaskNames[smallMemoryTestCount] = {
        	 "Cpm_Data_Memory_Diag",
        	 "Cpm_Data_Memory_Diag_HD",
             "Cpm_APGX_Rec_Memory_Diag",
             "APG_Instr_Memory_Diag",
    		 "Cpm_Instr_Data_Memory_Diag_4",
    		 "Cpm_Instr_Data_Memory_Diag_16",
    		 "Cpm_PTSA_Data_Memory_Diag_16",
    		 "Cpm_Instr_Memory_Diag_4",
    		 "Cpm_Instr_Memory_Diag_16",
    		 "Cpm_Instr_Memory_Diag_4_T",
    		 "Cpm_Instr_Memory_Diag_16_T",
    		 "Cpm_Instr_Memory_Diag_4_V",
    		 "Cpm_Instr_Memory_Diag_16_V",
    		 "Dpm_Control_Memory_Diag",
    		 "Return_Address_Stack_Memory_Diag_4",
    		 "Return_Address_Stack_Memory_Diag_16",
    		 "Sync_Clock_Period_Memory_Diag",
    		 "Data_Log_Memory_Diag_0",
    		 "Data_Log_Memory_Diag_1",
    		 "Data_Log_Memory_Diag_2",
    		 "Data_Log_Memory_Diag_3"
        };
    //typeOfMemTest = 1
     const int timingEventMemoryTestCount= 32;
     const std::string timingEventMemoryTaskNames[timingEventMemoryTestCount] = {
         	 "Timing_Gen_Event_Code_Memory_Diag_12",
         	 "Timing_Gen_Event_Code_Memory_Diag_12_D",
             "Timing_Gen_Event_Code_Memory_Diag_12_DCT_A",
             "Timing_Gen_Event_Code_Memory_Diag_12_DCT_B",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_DCT_C",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_DCT_D",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_R",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_RCT_A",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_RCT_B",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_RCT_C",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_RCT_D",
     		 "Timing_Gen_Event_Code_Memory_Diag_34",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_D",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_DCT_A",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_DCT_B",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_DCT_C",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_DCT_D",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_R",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_RCT_A",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_RCT_B",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_RCT_C",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_RCT_D",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_D_HD",
     		 "Timing_Gen_Event_Code_Memory_Diag_12_R_HD",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_D_HD",
     		 "Timing_Gen_Event_Code_Memory_Diag_34_HD",
     		 "Timing_Generator_Memory_Diag_1_D_HD",
     		 "Timing_Generator_Memory_Diag_1_R_HD",
     		 "Timing_Generator_Memory_Diag_2_D_HD",
     		 "Timing_Generator_Memory_Diag_3_HD",
     		 "Timing_Generator_Memory_Diag_2_R_HD",
     		 "Timing_Generator_Memory_Diag_4_D_HD"
         };
     //typeOfMemTest = 2
     const int periodMemoryTestCount = 2;
     const std::string periodMemoryTaskNames[periodMemoryTestCount] = {
         	 "Timing_Gen_Period_Memory_Diag_16",
         	 "Timing_Gen_Period_Memory_Diag_4"
          };
     //typeOfMemTest = 3
      const int timingCTMemoryTestCount= 32;
      const std::string timingCTMemoryTaskNames[timingCTMemoryTestCount] = {
    		   "Timing_Generator_Memory_Diag_1_DCT_A",
    		   "Timing_Generator_Memory_Diag_1_DCT_B",
    		   "Timing_Generator_Memory_Diag_1_DCT_C",
    		   "Timing_Generator_Memory_Diag_1_DCT_D",
    		   "Timing_Generator_Memory_Diag_1_RCT_A",
    		   "Timing_Generator_Memory_Diag_1_RCT_B",
    		   "Timing_Generator_Memory_Diag_1_RCT_C",
    		   "Timing_Generator_Memory_Diag_1_RCT_D",
    		   "Timing_Generator_Memory_Diag_2_DCT_A",
    		   "Timing_Generator_Memory_Diag_2_DCT_B",
    		   "Timing_Generator_Memory_Diag_2_DCT_C",
    		   "Timing_Generator_Memory_Diag_2_DCT_D",
    		   "Timing_Generator_Memory_Diag_2_RCT_A",
    		   "Timing_Generator_Memory_Diag_2_RCT_B",
    		   "Timing_Generator_Memory_Diag_2_RCT_C",
    		   "Timing_Generator_Memory_Diag_2_RCT_D",
    		   "Timing_Generator_Memory_Diag_3_DCT_A",
    		   "Timing_Generator_Memory_Diag_3_DCT_B",
    		   "Timing_Generator_Memory_Diag_3_DCT_C",
    		   "Timing_Generator_Memory_Diag_3_DCT_D",
    		   "Timing_Generator_Memory_Diag_3_RCT_A",
    		   "Timing_Generator_Memory_Diag_3_RCT_B",
    		   "Timing_Generator_Memory_Diag_3_RCT_C",
    		   "Timing_Generator_Memory_Diag_3_RCT_D",
    		   "Timing_Generator_Memory_Diag_4_DCT_A",
    		   "Timing_Generator_Memory_Diag_4_DCT_B",
    		   "Timing_Generator_Memory_Diag_4_DCT_C",
    		   "Timing_Generator_Memory_Diag_4_DCT_D",
    		   "Timing_Generator_Memory_Diag_4_RCT_A",
    		   "Timing_Generator_Memory_Diag_4_RCT_B",
    		   "Timing_Generator_Memory_Diag_4_RCT_C",
    		   "Timing_Generator_Memory_Diag_4_RCT_D"
           };
      //typeOfMemTest = 5
      const int tgTimingMemoryTestCount= 12;
      const std::string tgTimingTaskNames[tgTimingMemoryTestCount] = {
          	 "Timing_Generator_Memory_Diag_1",
          	 "Timing_Generator_Memory_Diag_1_D",
             "Timing_Generator_Memory_Diag_1_R",
             "Timing_Generator_Memory_Diag_2",
      		 "Timing_Generator_Memory_Diag_2_D",
      		 "Timing_Generator_Memory_Diag_2_R",
      		 "Timing_Generator_Memory_Diag_3",
      		 "Timing_Generator_Memory_Diag_3_D",
      		 "Timing_Generator_Memory_Diag_3_R",
      		 "Timing_Generator_Memory_Diag_4",
      		 "Timing_Generator_Memory_Diag_4_D",
      		 "Timing_Generator_Memory_Diag_4_R"
          };
    int tUseSelfTest[largeMemoryTestCount][maxColumn] = {
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Record_Memory_MC_Diag_1
    		{TRUE,TRUE,TRUE,TRUE,TRUE,TRUE},//Dpm_Vector_Self_Test
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Pattern_Memory_MC_Diag_1
    		{TRUE,TRUE,TRUE,TRUE,TRUE,TRUE},//Dpm_Vector_Self_Test_HD
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Pattern_Memory_MC_Diag_1_HD
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Repeat_Count_Memory_MC_Diag_0
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Repeat_Count_Memory_MC_Diag_1
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_PTSA_Data_Memory_MC_Diag_1
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE},//Dpm_Control_Memory_MC_Diag
    		{FALSE,FALSE,FALSE,FALSE,FALSE,FALSE}//Reg_Capt_Data_Memory_Diag_16

	};

    //int tUseAllPinWrite[maxColumn] = {TRUE,TRUE,TRUE,TRUE,TRUE,TRUE};

    int tUniquePinMemWrite[maxColumn]= {FALSE,FALSE,FALSE,FALSE,FALSE,FALSE};
    int tPatternSelection[maxColumn]={33,34,13,13,2,2};
    int tNoDataElements[maxColumn]={0,0,13,13,2,2};
// Begin LARGE Memory DATA
    int tLMData_00[largeMemoryTestCount][maxColumn]= {
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,-1,0x2aaaaaaa,0x55555555},//Dpm_Vector_Self_Test
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,-1,0x2aaaaaaa,0x55555555},//Dpm_Vector_Self_Test_HD
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Control_Memory_MC_Diag
			{0,0,0,-1,-1431677611,0x5555aaaa}//Reg_Capt_Data_Memory_Diag_16
    };
    int  tLMData_01[largeMemoryTestCount][maxColumn]= {
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x11111111,-286331154,0x55555555,0x2aaaaaaa},//Dpm_Vector_Self_Test
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x11111111,-286331154,0x55555555,0x2aaaaaaa},//Dpm_Vector_Self_Test_HD
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Control_Memory_MC_Diag
			{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611}//Reg_Capt_Data_Memory_Diag_16
    };

    int tLMData_02[largeMemoryTestCount][maxColumn]= {
    		{0,0,0x22222222,-572662307,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x22222222,-572662307,0,0},//Dpm_Vector_Self_Test
			{0,0,0x22222222,-572662307,0,0},//Dpm_Pattern_Memory_MC_Diag_1FullReadCompare
			{0,0,0x22222222,-572662307,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x22222222,-572662307,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x22222222,-572662307,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x22222222,-572662307,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x22222222,-572662307,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x22222222,-572662307,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x22222222,-572662307,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_03[largeMemoryTestCount][maxColumn]= {
			{0,0,0x33333333,-858993460,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x33333333,-858993460,0,0},//Dpm_Vector_Self_Test
			{0,0,0x33333333,-858993460,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x33333333,-858993460,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x33333333,-858993460,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x33333333,-858993460,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x33333333,-858993460,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x33333333,-858993460,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x33333333,-858993460,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x33333333,-858993460,0,0}//Reg_Capt_Data_Memory_Diag_16

    };
    int tLMData_04[largeMemoryTestCount][maxColumn]= {
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Vector_Self_Test
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x44444444,-1145324613,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x44444444,-1145324613,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x44444444,-1145324613,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_05[largeMemoryTestCount][maxColumn]= {
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Vector_Self_Test
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x55555555,-1431655766,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x55555555,-1431655766,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x55555555,-1431655766,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_06[largeMemoryTestCount][maxColumn]= {
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Vector_Self_Test
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x66666666,-1717986919,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x66666666,-1717986919,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x66666666,-1717986919,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_07[largeMemoryTestCount][maxColumn]= {
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Vector_Self_Test
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0x77777777,-2004318072,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0x77777777,-2004318072,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0x77777777,-2004318072,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_08[largeMemoryTestCount][maxColumn]= {
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Vector_Self_Test
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-2004318072,0x77777777,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-2004318072,0x77777777,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-2004318072,0x77777777,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_09[largeMemoryTestCount][maxColumn]= {
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Vector_Self_Test
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-1717986919,0x66666666,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-1717986919,0x66666666,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-1717986919,0x66666666,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_10[largeMemoryTestCount][maxColumn]= {
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Vector_Self_Test
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-1431655766,0x55555555,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-1431655766,0x55555555,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-1431655766,0x55555555,0,0}//Reg_Capt_Data_Memory_Diag_16

    };
    int tLMData_11[largeMemoryTestCount][maxColumn]= {
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Vector_Self_Test
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-1145324613,0x44444444,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-1145324613,0x44444444,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-1145324613,0x44444444,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_12[largeMemoryTestCount][maxColumn]= {
			{0,0,-858993460,0x33333333,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-858993460,0x33333333,0,0},//Dpm_Vector_Self_Test
			{0,0,-858993460,0x33333333,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-858993460,0x33333333,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-858993460,0x33333333,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-858993460,0x33333333,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-858993460,0x33333333,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-858993460,0x33333333,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-858993460,0x33333333,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-858993460,0x33333333,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_13[largeMemoryTestCount][maxColumn]= {
			{0,0,-572662307,0x22222222,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-572662307,0x22222222,0,0},//Dpm_Vector_Self_Test
			{0,0,-572662307,0x22222222,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-572662307,0x22222222,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-572662307,0x22222222,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-572662307,0x22222222,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-572662307,0x22222222,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-572662307,0x22222222,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-572662307,0x22222222,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-572662307,0x22222222,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_14[largeMemoryTestCount][maxColumn]= {
			{0,0,-286331154,0x11111111,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-286331154,0x11111111,0,0},//Dpm_Vector_Self_Test
			{0,0,-286331154,0x11111111,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-286331154,0x11111111,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-286331154,0x11111111,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-286331154,0x11111111,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-286331154,0x11111111,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-286331154,0x11111111,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-286331154,0x11111111,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-286331154,0x11111111,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_15[largeMemoryTestCount][maxColumn]= {
			{0,0,-1,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,-1,0,0,0},//Dpm_Vector_Self_Test
			{0,0,-1,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,-1,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,-1,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,-1,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,-1,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,-1,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,-1,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,-1,0,0,0}//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_16[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
    };
    int tLMData_17[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_18[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_19[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_20[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_21[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_PatteGET_CHAR_PAR_TEST_ENrn_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_22[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_23[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSAGET_CHAR_PAR_TEST_EN_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_24[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_25[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_26[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_27[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_28[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_29[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_30[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
    int tLMData_31[largeMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Dpm_Record_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Vector_Self_Test_HD
			{0,0,0,0,0,0},//Dpm_Pattern_Memory_MC_Diag_1_HD
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_0
			{0,0,0,0,0,0},//Dpm_Repeat_Count_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_PTSA_Data_Memory_MC_Diag_1
			{0,0,0,0,0,0},//Dpm_Control_Memory_MC_Diag
			{0,0,0,0,0,0},//Reg_Capt_Data_Memory_Diag_16
};
//end of LARGE Memory DATA

// Begin SMALL Memory DATA
    int tSMData_00[smallMemoryTestCount][maxColumn]= {
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Data_Memory_Diag
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Data_Memory_Diag_HD
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_APGX_Rec_Memory_Diag
    		{0,0,0,-1,-1431677611,0x5555aaaa},//APG_Instr_Memory_Diag
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Data_Memory_Diag_4
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Data_Memory_Diag_16
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_PTSA_Data_Memory_Diag_16
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_4
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_16
    		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_4_T
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_16_T
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_4_V
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Cpm_Instr_Memory_Diag_16_V
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Dpm_Control_Memory_Diag
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Return_Address_Stack_Memory_Diag_4
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Return_Address_Stack_Memory_Diag_16
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Sync_Clock_Period_Memory_Diag
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Data_Log_Memory_Diag_0
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Data_Log_Memory_Diag_1
       		{0,0,0,-1,-1431677611,0x5555aaaa},//Data_Log_Memory_Diag_2
       		{0,0,0,-1,-1431677611,0x5555aaaa}//Data_Log_Memory_Diag_3
    };
    int  tSMData_01[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Data_Memory_Diag
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Data_Memory_Diag_HD
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//APG_Instr_Memory_Diag
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_16_T
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_4_V
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Cpm_Instr_Memory_Diag_16_V
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Dpm_Control_Memory_Diag
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Return_Address_Stack_Memory_Diag_4
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Return_Address_Stack_Memory_Diag_16
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Sync_Clock_Period_Memory_Diag
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Data_Log_Memory_Diag_0
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Data_Log_Memory_Diag_1
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Data_Log_Memory_Diag_2
       		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611}//Data_Log_Memory_Diag_3
    };

    int tSMData_02[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x22222222,-572662307,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x22222222,-572662307,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x22222222,-572662307,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x22222222,-572662307,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Data_Memory_Diag_4
			{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x22222222,-572662307,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x22222222,-572662307,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x22222222,-572662307,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x22222222,-572662307,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x22222222,-572662307,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x22222222,-572662307,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x22222222,-572662307,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0x22222222,-572662307,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x22222222,-572662307,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x22222222,-572662307,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_03[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x33333333,-858993460,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x33333333,-858993460,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x33333333,-858993460,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x33333333,-858993460,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x33333333,-858993460,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x33333333,-858993460,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x33333333,-858993460,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x33333333,-858993460,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x33333333,-858993460,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x33333333,-858993460,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x33333333,-858993460,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0x33333333,-858993460,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x33333333,-858993460,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x33333333,-858993460,0,0}//Data_Log_Memory_Diag_3

    };
    int tSMData_04[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x44444444,-1145324613,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x44444444,-1145324613,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x44444444,-1145324613,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x44444444,-1145324613,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x44444444,-1145324613,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x44444444,-1145324613,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x44444444,-1145324613,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x44444444,-1145324613,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x44444444,-1145324613,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x44444444,-1145324613,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0x44444444,-1145324613,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x44444444,-1145324613,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x44444444,-1145324613,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_05[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x55555555,-1431655766,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x55555555,-1431655766,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x55555555,-1431655766,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x55555555,-1431655766,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x55555555,-1431655766,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x55555555,-1431655766,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x55555555,-1431655766,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x55555555,-1431655766,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x55555555,-1431655766,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x55555555,-1431655766,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0x55555555,-1431655766,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x55555555,-1431655766,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x55555555,-1431655766,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_06[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x66666666,-1717986919,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x66666666,-1717986919,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x66666666,-1717986919,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x66666666,-1717986919,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Data_Memory_Diag_4
			{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x66666666,-1717986919,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x66666666,-1717986919,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x66666666,-1717986919,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x66666666,-1717986919,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x66666666,-1717986919,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x66666666,-1717986919,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x66666666,-1717986919,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0x66666666,-1717986919,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x66666666,-1717986919,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x66666666,-1717986919,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_07[smallMemoryTestCount][maxColumn]= {
    		{0,0,0x77777777,-2004318072,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0x77777777,-2004318072,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,0x77777777,-2004318072,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0x77777777,-2004318072,0,0},//APG_Instr_Memory_Diag
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0x77777777,-2004318072,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0x77777777,-2004318072,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0x77777777,-2004318072,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0x77777777,-2004318072,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0x77777777,-2004318072,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0x77777777,-2004318072,0,0},//Data_Log_Memory_Diag_0
          	{0,0,0x77777777,-2004318072,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0x77777777,-2004318072,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0x77777777,-2004318072,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_08[smallMemoryTestCount][maxColumn]= {
    		{0,0,-2004318072,0x77777777,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-2004318072,0x77777777,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-2004318072,0x77777777,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-2004318072,0x77777777,0,0},//APG_Instr_Memory_Diag
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-2004318072,0x77777777,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-2004318072,0x77777777,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-2004318072,0x77777777,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-2004318072,0x77777777,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-2004318072,0x77777777,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-2004318072,0x77777777,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-2004318072,0x77777777,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-2004318072,0x77777777,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-2004318072,0x77777777,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_09[smallMemoryTestCount][maxColumn]= {
    		{0,0,-1717986919,0x66666666,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-1717986919,0x66666666,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-1717986919,0x66666666,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-1717986919,0x66666666,0,0},//APG_Instr_Memory_Diag
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-1717986919,0x66666666,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-1717986919,0x66666666,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-1717986919,0x66666666,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-1717986919,0x66666666,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-1717986919,0x66666666,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-1717986919,0x66666666,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-1717986919,0x66666666,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-1717986919,0x66666666,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-1717986919,0x66666666,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_10[smallMemoryTestCount][maxColumn]= {
    		{0,0,-1431655766,0x55555555,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-1431655766,0x55555555,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-1431655766,0x55555555,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-1431655766,0x55555555,0,0},//APG_Instr_Memory_Diag
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-1431655766,0x55555555,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-1431655766,0x55555555,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-1431655766,0x55555555,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-1431655766,0x55555555,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-1431655766,0x55555555,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-1431655766,0x55555555,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-1431655766,0x55555555,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-1431655766,0x55555555,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-1431655766,0x55555555,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_11[smallMemoryTestCount][maxColumn]= {
    		{0,0,-1145324613,0x44444444,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-1145324613,0x44444444,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-1145324613,0x44444444,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-1145324613,0x44444444,0,0},//APG_Instr_Memory_Diag
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-1145324613,0x44444444,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-1145324613,0x44444444,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-1145324613,0x44444444,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-1145324613,0x44444444,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-1145324613,0x44444444,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-1145324613,0x44444444,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-1145324613,0x44444444,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-1145324613,0x44444444,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-1145324613,0x44444444,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_12[smallMemoryTestCount][maxColumn]= {
    		{0,0,-858993460,0x33333333,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-858993460,0x33333333,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-858993460,0x33333333,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-858993460,0x33333333,0,0},//APG_Instr_Memory_Diag
        	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-858993460,0x33333333,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-858993460,0x33333333,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-858993460,0x33333333,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-858993460,0x33333333,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-858993460,0x33333333,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-858993460,0x33333333,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-858993460,0x33333333,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-858993460,0x33333333,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-858993460,0x33333333,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-858993460,0x33333333,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_13[smallMemoryTestCount][maxColumn]= {
    		{0,0,-572662307,0x22222222,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-572662307,0x22222222,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-572662307,0x22222222,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-572662307,0x22222222,0,0},//APG_Instr_Memory_Diag
        	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-572662307,0x22222222,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-572662307,0x22222222,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-572662307,0x22222222,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-572662307,0x22222222,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-572662307,0x22222222,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-572662307,0x22222222,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-572662307,0x22222222,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-572662307,0x22222222,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-572662307,0x22222222,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-572662307,0x22222222,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_14[smallMemoryTestCount][maxColumn]= {
    		{0,0,-286331154,0x11111111,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-286331154,0x11111111,0,0},//Cpm_Data_Memory_Diag_HD
       		{0,0,-286331154,0x11111111,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-286331154,0x11111111,0,0},//APG_Instr_Memory_Diag
        	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-286331154,0x11111111,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-286331154,0x11111111,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-286331154,0x11111111,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-286331154,0x11111111,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-286331154,0x11111111,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-286331154,0x11111111,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-286331154,0x11111111,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-286331154,0x11111111,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-286331154,0x11111111,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-286331154,0x11111111,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_15[smallMemoryTestCount][maxColumn]= {
    		{0,0,-1,0,0,0},//Cpm_Data_Memory_Diag
       		{0,0,-1,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,-1,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,-1,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,-1,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,-1,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,-1,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,-1,0,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,-1,0,0,0},//Dpm_Control_Memory_Diag
           	{0,0,-1,0,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,-1,0,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,-1,0,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,-1,0,0,0},//Data_Log_Memory_Diag_0
           	{0,0,-1,0,0,0},//Data_Log_Memory_Diag_1
           	{0,0,-1,0,0,0},//Data_Log_Memory_Diag_2
           	{0,0,-1,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_16[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
           	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
           	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
           	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
           	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
           	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
           	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
           	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
           	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
           	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
           	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
           	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_17[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_18[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_19[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_20[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_21[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_22[smallMemoryTestCount][maxColumn]= {
      		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_23[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_24[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
       		{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
       		{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
       		{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_25[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_26[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_27[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_28[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_29[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_30[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    int tSMData_31[smallMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Cpm_Data_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Data_Memory_Diag_HD
        	{0,0,0,0,0,0},//Cpm_APGX_Rec_Memory_Diag
        	{0,0,0,0,0,0},//APG_Instr_Memory_Diag
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_PTSA_Data_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_T
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_4_V
        	{0,0,0,0,0,0},//Cpm_Instr_Memory_Diag_16_V
        	{0,0,0,0,0,0},//Dpm_Control_Memory_Diag
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_4
        	{0,0,0,0,0,0},//Return_Address_Stack_Memory_Diag_16
        	{0,0,0,0,0,0},//Sync_Clock_Period_Memory_Diag
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_0
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_1
        	{0,0,0,0,0,0},//Data_Log_Memory_Diag_2
        	{0,0,0,0,0,0}//Data_Log_Memory_Diag_3
    };
    //end of SMALL Memory DATA
    // Begin Timing Event Memory DATA
    int tTEMData_00[timingEventMemoryTestCount][maxColumn]= {
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_D
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_R
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_R
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Event_Code_Memory_Diag_34_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_D_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_R_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_D_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_R_HD
          	{0,0,0,-1,-1431677611,0x5555aaaa}//Timing_Generator_Memory_Diag_4_D_HD

    };
    int  tTEMData_01[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611}//Timing_Generator_Memory_Diag_4_D_HD
    };

    int tTEMData_02[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x22222222,-572662307,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_03[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x33333333,-858993460,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_04[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x44444444,-1145324613,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_05[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x55555555,-1431655766,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_06[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x66666666,-1717986919,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_07[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0x77777777,-2004318072,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_08[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-2004318072,0x77777777,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_09[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-1717986919,0x66666666,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_10[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-1431655766,0x55555555,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_11[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-1145324613,0x44444444,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_12[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-858993460,0x33333333,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_13[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-572662307,0x22222222,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_14[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-286331154,0x11111111,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_15[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,-1,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,-1,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_16[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_17[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_18[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_19[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_20[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_21[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_22[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_23[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_24[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_25[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_26[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_27[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_28[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_29[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_30[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
    int tTEMData_31[timingEventMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_DCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_R
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_A
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_B
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_C
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_RCT_D
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_12_R_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_D_HD
    		{0,0,0,0,0,0},//Timing_Gen_Event_Code_Memory_Diag_34_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_HD
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R_HD
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_D_HD
    };
        //end of Timing Event Memory DATA
    // Begin period Memory DATA
    int tPMData_00[periodMemoryTestCount][maxColumn]= {
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Period_Memory_Diag_16
        	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Gen_Period_Memory_Diag_4
     };
    int  tPMData_01[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_02[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x22222222,-572662307,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_03[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x33333333,-858993460,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_04[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_05[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_06[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_07[periodMemoryTestCount][maxColumn]= {
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_08[periodMemoryTestCount][maxColumn]= {
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_09[periodMemoryTestCount][maxColumn]= {
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_10[periodMemoryTestCount][maxColumn]= {
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_11[periodMemoryTestCount][maxColumn]= {
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_12[periodMemoryTestCount][maxColumn]= {
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-858993460,0x33333333,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_13[periodMemoryTestCount][maxColumn]= {
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-572662307,0x22222222,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_14[periodMemoryTestCount][maxColumn]= {
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-286331154,0x11111111,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_15[periodMemoryTestCount][maxColumn]= {
    		{0,0,-1,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,-1,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_16[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_17[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_18[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_19[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_20[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_21[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_22[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_23[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_24[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_25[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_26[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_27[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_28[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_29[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_30[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
    };
    int tPMData_31[periodMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_16
    		{0,0,0,0,0,0},//Timing_Gen_Period_Memory_Diag_4
     };
        //end of period Memory DATA
    // Begin Timing CT Memory DATA
     int tCTMData_00[timingCTMemoryTestCount][maxColumn]= {
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_DCT_A
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0,-1,-1431677611,0x5555aaaa}//Timing_Generator_Memory_Diag_4_RCT_D

     };
     int  tCTMData_01[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611}//Timing_Generator_Memory_Diag_4_RCT_D
     };

     int tCTMData_02[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x22222222,-572662307,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_03[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x33333333,-858993460,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_04[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x44444444,-1145324613,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_05[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x55555555,-1431655766,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_06[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x66666666,-1717986919,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_07[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0x77777777,-2004318072,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_08[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-2004318072,0x77777777,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_09[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-1717986919,0x66666666,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_10[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-1431655766,0x55555555,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_11[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-1145324613,0x44444444,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_12[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-858993460,0x33333333,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_13[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-572662307,0x22222222,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_14[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-286331154,0x11111111,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_15[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,-1,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_16[timingCTMemoryTestCount][maxColumn]= {
     		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
        	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
         	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
           	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
           	{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_17[timingCTMemoryTestCount][maxColumn]= {
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
			{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
			{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_18[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_19[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_20[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_21[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_22[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_23[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_24[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_25[timingCTMemoryTestCount][maxColumn]= {
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	 	{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	 	{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_26[timingCTMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_27[timingCTMemoryTestCount][maxColumn]= {
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	   {0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_28[timingCTMemoryTestCount][maxColumn]= {
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	   {0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_29[timingCTMemoryTestCount][maxColumn]= {
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	   {0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_30[timingCTMemoryTestCount][maxColumn]= {
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	   {0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     int tCTMData_31[timingCTMemoryTestCount][maxColumn]= {
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_RCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_C
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_DCT_D
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_A
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_B
    	   {0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_RCT_C
    	   {0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_RCT_D
     };
     //end of Timing CT Memory DATA
     // Begin TG TIMING Memory DATA
     int tTGMData_00[tgTimingMemoryTestCount][maxColumn]= {
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_D
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_1_R
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_D
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_2_R
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_D
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_3_R
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4
    	   {0,0,0,-1,-1431677611,0x5555aaaa},//Timing_Generator_Memory_Diag_4_D
    	   {0,0,0,-1,-1431677611,0x5555aaaa}//Timing_Generator_Memory_Diag_4_R
          };
    int tTGMData_01[tgTimingMemoryTestCount][maxColumn]= {
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_1_R
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_2_R
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_3_R
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611},//Timing_Generator_Memory_Diag_4_D
         	{0,0,0x11111111,-286331154,0x5555aaaa,-1431677611}//Timing_Generator_Memory_Diag_4_R
         };

    int tTGMData_02[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x22222222,-572662307,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x22222222,-572662307,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_03[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x33333333,-858993460,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x33333333,-858993460,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_04[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x44444444,-1145324613,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x44444444,-1145324613,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_05[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x55555555,-1431655766,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x55555555,-1431655766,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_06[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x66666666,-1717986919,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x66666666,-1717986919,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_07[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0x77777777,-2004318072,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0x77777777,-2004318072,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_08[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-2004318072,0x77777777,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-2004318072,0x77777777,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_09[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-1717986919,0x66666666,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-1717986919,0x66666666,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_10[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-1431655766,0x55555555,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-1431655766,0x55555555,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_11[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-1145324613,0x44444444,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-1145324613,0x44444444,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_12[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-858993460,0x33333333,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-858993460,0x33333333,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_13[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-572662307,0x22222222,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-572662307,0x22222222,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_14[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-286331154,0x11111111,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-286331154,0x11111111,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_15[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,-1,0,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,-1,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_16[tgTimingMemoryTestCount][maxColumn]= {
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
    		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
    		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_17[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_18[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_19[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_20[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_21[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_22[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_23[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_24[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_25[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
    int tTGMData_26[tgTimingMemoryTestCount][maxColumn]= {
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
       		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
       		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
   int tTGMData_27[tgTimingMemoryTestCount][maxColumn]= {
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
	   		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
   int tTGMData_28[tgTimingMemoryTestCount][maxColumn]= {
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
	   		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
   int tTGMData_29[tgTimingMemoryTestCount][maxColumn]= {
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
	   		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
   int tTGMData_30[tgTimingMemoryTestCount][maxColumn]= {
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
	   		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
   int tTGMData_31[tgTimingMemoryTestCount][maxColumn]= {
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_1_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_2_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_D
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_3_R
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4
	   		{0,0,0,0,0,0},//Timing_Generator_Memory_Diag_4_D
	   		{0,0,0,0,0,0}//Timing_Generator_Memory_Diag_4_R
         };
         //end of TG TIMING Memory DATA
    std::string taskName ;
    int taskSel =0;
    int testType =0;
    int hdModeRequest = FALSE;

};
void VX6MemDiags::setupTask(evc_Pgid testPins, int testSel)  //, int testSel, boolean debugEnable)
{
	 XS_VerifyPinGroup (testPins);
	//XS_VerifyPinGroup((const int&)test_pins);
	Pins = testPins;
	const char *tmpPatFile, *tmpTmgFile;
	taskSel = testSel;
	//Set up default  non-array data
	MemBoardIDReg = NULL;
	BoardName = "'PEC'";
	TestMode = FullReadCompare;
    FirstWordAddress = 0;
    EndWordAddress = 0;
    NoVectPerWord = 1;
    AutoIncrement  = TRUE;
    LoopOnWrites   = FALSE;
    LoopOnReads    = FALSE;
    UseInstalledForConfig = FALSE;
    AddressRegProtectBits = 0;
    MajorCarrySpan = 32;
    WriteProtectBits =0;
    DataMask = -1;;
    PinIncrement = 1;
    AddressRegister = NULL;
    WriteDataRegister = NULL;
    ReadDataRegister = NULL;
    ExactInt = NULL;
    hdModeRequest = FALSE;

    DiagSupportAPI::GetTaskParameter("TypeOfMemTest", testType, -1);
	  //Size arrays
	TestResult.Alloc(maxColumn);
	TestEnabled.Alloc(maxColumn);
	NumberOfMemoriesTested.Alloc(maxColumn);
	NumberOfFailedMemories.Alloc(maxColumn);
    PeriodStepEnable.Alloc(maxColumn);
    PeriodStart.Alloc(maxColumn);
    PeriodStop.Alloc(maxColumn);
    PeriodStep.Alloc(maxColumn);
    PatternFile.Alloc(maxColumn);
    TimingFile.Alloc(maxColumn);
    UseSelfTest.Alloc(maxColumn);
    UseAllPinWrite.Alloc(maxColumn);
    UniquePinMemWrite.Alloc(maxColumn);
    PatternSelection.Alloc(maxColumn);
    NoDataElements.Alloc(maxColumn);
    PreExecMicroFlow.Alloc(maxColumn);
    PostExecMicroFlow.Alloc(maxColumn);
    // data array
    Data_00.Alloc(maxColumn);
   	Data_01.Alloc(maxColumn);
   	Data_02.Alloc(maxColumn);
   	Data_03.Alloc(maxColumn);
    Data_04.Alloc(maxColumn);
    Data_05.Alloc(maxColumn);
    Data_06.Alloc(maxColumn);
    Data_07.Alloc(maxColumn);
    Data_08.Alloc(maxColumn);
    Data_09.Alloc(maxColumn);
    Data_10.Alloc(maxColumn);
    Data_11.Alloc(maxColumn);
    Data_12.Alloc(maxColumn);
    Data_13.Alloc(maxColumn);
    Data_14.Alloc(maxColumn);
    Data_15.Alloc(maxColumn);
    Data_16.Alloc(maxColumn);
    Data_17.Alloc(maxColumn);
    Data_18.Alloc(maxColumn);
    Data_19.Alloc(maxColumn);
    Data_20.Alloc(maxColumn);
    Data_21.Alloc(maxColumn);
    Data_22.Alloc(maxColumn);
    Data_23.Alloc(maxColumn);
    Data_24.Alloc(maxColumn);
    Data_25.Alloc(maxColumn);
    Data_26.Alloc(maxColumn);
    Data_27.Alloc(maxColumn);
    Data_28.Alloc(maxColumn);
    Data_29.Alloc(maxColumn);
    Data_30.Alloc(maxColumn);
    Data_31.Alloc(maxColumn);
 //  DiagSupportAPI::GetTaskParameter("BoardType", boardTypeBeingTested, 0);

    //Fill up arrays with task-specific data

    for (int colNum(0); colNum < maxColumn; colNum++)
    {
      	(TestEnabled.GetArray())[colNum] = FALSE;
    	(PeriodStepEnable.GetArray())[colNum] = FALSE;
    	(PeriodStart.GetArray())[colNum] = 0;
    	(PeriodStop.GetArray())[colNum] = 0;
    	(PeriodStep.GetArray())[colNum] = 0;
    	(NumberOfMemoriesTested.GetArray())[colNum] = 0;
    	(NumberOfFailedMemories.GetArray())[colNum] = 0;
     	(PreExecMicroFlow.GetArray())[colNum]=0;
    	(PostExecMicroFlow.GetArray())[colNum]=0;
    	switch (testType)
    	{
    	case SMALL_MEMORY:
    		taskName = smallTaskNames[testSel];
			(UseSelfTest.GetArray())[colNum]= FALSE;
    		(Data_00.GetArray())[colNum]= tSMData_00[testSel][colNum];
    		(Data_01.GetArray())[colNum]= tSMData_01[testSel][colNum];
    		(Data_02.GetArray())[colNum]= tSMData_02[testSel][colNum];
    		(Data_03.GetArray())[colNum]= tSMData_03[testSel][colNum];
    		(Data_04.GetArray())[colNum]= tSMData_04[testSel][colNum];
    		(Data_05.GetArray())[colNum]= tSMData_05[testSel][colNum];
    		(Data_06.GetArray())[colNum]= tSMData_06[testSel][colNum];
    		(Data_07.GetArray())[colNum]= tSMData_07[testSel][colNum];
    		(Data_08.GetArray())[colNum]= tSMData_08[testSel][colNum];
    		(Data_09.GetArray())[colNum]= tSMData_09[testSel][colNum];
    		(Data_10.GetArray())[colNum]= tSMData_10[testSel][colNum];
    		(Data_11.GetArray())[colNum]= tSMData_11[testSel][colNum];
    		(Data_12.GetArray())[colNum]= tSMData_12[testSel][colNum];
    		(Data_13.GetArray())[colNum]= tSMData_13[testSel][colNum];
    		(Data_14.GetArray())[colNum]= tSMData_14[testSel][colNum];
    		(Data_15.GetArray())[colNum]= tSMData_15[testSel][colNum];
    		(Data_16.GetArray())[colNum]= tSMData_16[testSel][colNum];
    		(Data_17.GetArray())[colNum]= tSMData_17[testSel][colNum];
    		(Data_18.GetArray())[colNum]= tSMData_18[testSel][colNum];
    		(Data_19.GetArray())[colNum]= tSMData_19[testSel][colNum];
    		(Data_20.GetArray())[colNum]= tSMData_20[testSel][colNum];
    		(Data_21.GetArray())[colNum]= tSMData_21[testSel][colNum];
    		(Data_22.GetArray())[colNum]= tSMData_22[testSel][colNum];
    		(Data_23.GetArray())[colNum]= tSMData_23[testSel][colNum];
    		(Data_24.GetArray())[colNum]= tSMData_24[testSel][colNum];
    		(Data_25.GetArray())[colNum]= tSMData_25[testSel][colNum];
    		(Data_26.GetArray())[colNum]= tSMData_26[testSel][colNum];
    		(Data_27.GetArray())[colNum]= tSMData_27[testSel][colNum];
    		(Data_28.GetArray())[colNum]= tSMData_28[testSel][colNum];
    		(Data_29.GetArray())[colNum]= tSMData_29[testSel][colNum];
    		(Data_30.GetArray())[colNum]= tSMData_30[testSel][colNum];
    		(Data_31.GetArray())[colNum]= tSMData_31[testSel][colNum];
    		break;
    	case TIMING_EVENT_MEMORY:
    	    taskName = timingEventMemoryTaskNames[testSel];
    	    (UseSelfTest.GetArray())[colNum]= FALSE;
    	    (Data_00.GetArray())[colNum]= tTEMData_00[testSel][colNum];
    	    (Data_01.GetArray())[colNum]= tTEMData_01[testSel][colNum];
    	    (Data_02.GetArray())[colNum]= tTEMData_02[testSel][colNum];
    	    (Data_03.GetArray())[colNum]= tTEMData_03[testSel][colNum];
    	    (Data_04.GetArray())[colNum]= tTEMData_04[testSel][colNum];
    	    (Data_05.GetArray())[colNum]= tTEMData_05[testSel][colNum];
    	    (Data_06.GetArray())[colNum]= tTEMData_06[testSel][colNum];
    	    (Data_07.GetArray())[colNum]= tTEMData_07[testSel][colNum];
    	    (Data_08.GetArray())[colNum]= tTEMData_08[testSel][colNum];
    	    (Data_09.GetArray())[colNum]= tTEMData_09[testSel][colNum];
    	    (Data_10.GetArray())[colNum]= tTEMData_10[testSel][colNum];
    	    (Data_11.GetArray())[colNum]= tTEMData_11[testSel][colNum];
    	    (Data_12.GetArray())[colNum]= tTEMData_12[testSel][colNum];
    	    (Data_13.GetArray())[colNum]= tTEMData_13[testSel][colNum];
    	    (Data_14.GetArray())[colNum]= tTEMData_14[testSel][colNum];
    	    (Data_15.GetArray())[colNum]= tTEMData_15[testSel][colNum];
    	    (Data_16.GetArray())[colNum]= tTEMData_16[testSel][colNum];
    	    (Data_17.GetArray())[colNum]= tTEMData_17[testSel][colNum];
    	    (Data_18.GetArray())[colNum]= tTEMData_18[testSel][colNum];
    	    (Data_19.GetArray())[colNum]= tTEMData_19[testSel][colNum];
    	    (Data_20.GetArray())[colNum]= tTEMData_20[testSel][colNum];
    	    (Data_21.GetArray())[colNum]= tTEMData_21[testSel][colNum];
    	    (Data_22.GetArray())[colNum]= tTEMData_22[testSel][colNum];
    	    (Data_23.GetArray())[colNum]= tTEMData_23[testSel][colNum];
    	    (Data_24.GetArray())[colNum]= tTEMData_24[testSel][colNum];
    	    (Data_25.GetArray())[colNum]= tTEMData_25[testSel][colNum];
    	    (Data_26.GetArray())[colNum]= tTEMData_26[testSel][colNum];
    	    (Data_27.GetArray())[colNum]= tTEMData_27[testSel][colNum];
    	    (Data_28.GetArray())[colNum]= tTEMData_28[testSel][colNum];
    	    (Data_29.GetArray())[colNum]= tTEMData_29[testSel][colNum];
    	    (Data_30.GetArray())[colNum]= tTEMData_30[testSel][colNum];
    	    (Data_31.GetArray())[colNum]= tTEMData_31[testSel][colNum];
    	    break;
    	case LARGE_MEMORY:
    		taskName = largeTaskNames[testSel];
    		(UseSelfTest.GetArray())[colNum]= tUseSelfTest[testSel][colNum];
    		(Data_00.GetArray())[colNum]= tLMData_00[testSel][colNum];
    		(Data_01.GetArray())[colNum]= tLMData_01[testSel][colNum];
    		(Data_02.GetArray())[colNum]= tLMData_02[testSel][colNum];
    		(Data_03.GetArray())[colNum]= tLMData_03[testSel][colNum];
    		(Data_04.GetArray())[colNum]= tLMData_04[testSel][colNum];
    		(Data_05.GetArray())[colNum]= tLMData_05[testSel][colNum];
    		(Data_06.GetArray())[colNum]= tLMData_06[testSel][colNum];
    		(Data_07.GetArray())[colNum]= tLMData_07[testSel][colNum];
    		(Data_08.GetArray())[colNum]= tLMData_08[testSel][colNum];
    		(Data_09.GetArray())[colNum]= tLMData_09[testSel][colNum];
    		(Data_10.GetArray())[colNum]= tLMData_10[testSel][colNum];
    		(Data_11.GetArray())[colNum]= tLMData_11[testSel][colNum];
    		(Data_12.GetArray())[colNum]= tLMData_12[testSel][colNum];
    		(Data_13.GetArray())[colNum]= tLMData_13[testSel][colNum];
    		(Data_14.GetArray())[colNum]= tLMData_14[testSel][colNum];
    		(Data_15.GetArray())[colNum]= tLMData_15[testSel][colNum];
    		(Data_16.GetArray())[colNum]= tLMData_16[testSel][colNum];
    		(Data_17.GetArray())[colNum]= tLMData_17[testSel][colNum];
    		(Data_18.GetArray())[colNum]= tLMData_18[testSel][colNum];
    		(Data_19.GetArray())[colNum]= tLMData_19[testSel][colNum];
    		(Data_20.GetArray())[colNum]= tLMData_20[testSel][colNum];
    		(Data_21.GetArray())[colNum]= tLMData_21[testSel][colNum];
    		(Data_22.GetArray())[colNum]= tLMData_22[testSel][colNum];
    		(Data_23.GetArray())[colNum]= tLMData_23[testSel][colNum];
    		(Data_24.GetArray())[colNum]= tLMData_24[testSel][colNum];
    		(Data_25.GetArray())[colNum]= tLMData_25[testSel][colNum];
    		(Data_26.GetArray())[colNum]= tLMData_26[testSel][colNum];
    		(Data_27.GetArray())[colNum]= tLMData_27[testSel][colNum];
    		(Data_28.GetArray())[colNum]= tLMData_28[testSel][colNum];
    		(Data_29.GetArray())[colNum]= tLMData_29[testSel][colNum];
    		(Data_30.GetArray())[colNum]= tLMData_30[testSel][colNum];
    		(Data_31.GetArray())[colNum]= tLMData_31[testSel][colNum];
    		break;
       	case PERIOD_MEMORY:
       		taskName = periodMemoryTaskNames[testSel];
       		(UseSelfTest.GetArray())[colNum]= FALSE;
        	(Data_00.GetArray())[colNum]= tPMData_00[testSel][colNum];
        	(Data_01.GetArray())[colNum]= tPMData_01[testSel][colNum];
        	(Data_02.GetArray())[colNum]= tPMData_02[testSel][colNum];
        	(Data_03.GetArray())[colNum]= tPMData_03[testSel][colNum];
        	(Data_04.GetArray())[colNum]= tPMData_04[testSel][colNum];
        	(Data_05.GetArray())[colNum]= tPMData_05[testSel][colNum];
        	(Data_06.GetArray())[colNum]= tPMData_06[testSel][colNum];
        	(Data_07.GetArray())[colNum]= tPMData_07[testSel][colNum];
        	(Data_08.GetArray())[colNum]= tPMData_08[testSel][colNum];
        	(Data_09.GetArray())[colNum]= tPMData_09[testSel][colNum];
        	(Data_10.GetArray())[colNum]= tPMData_10[testSel][colNum];
        	(Data_11.GetArray())[colNum]= tPMData_11[testSel][colNum];
        	(Data_12.GetArray())[colNum]= tPMData_12[testSel][colNum];
        	(Data_13.GetArray())[colNum]= tPMData_13[testSel][colNum];
        	(Data_14.GetArray())[colNum]= tPMData_14[testSel][colNum];
        	(Data_15.GetArray())[colNum]= tPMData_15[testSel][colNum];
        	(Data_16.GetArray())[colNum]= tPMData_16[testSel][colNum];
        	(Data_17.GetArray())[colNum]= tPMData_17[testSel][colNum];
        	(Data_18.GetArray())[colNum]= tPMData_18[testSel][colNum];
        	(Data_19.GetArray())[colNum]= tPMData_19[testSel][colNum];
        	(Data_20.GetArray())[colNum]= tPMData_20[testSel][colNum];
        	(Data_21.GetArray())[colNum]= tPMData_21[testSel][colNum];
        	(Data_22.GetArray())[colNum]= tPMData_22[testSel][colNum];
        	(Data_23.GetArray())[colNum]= tPMData_23[testSel][colNum];
        	(Data_24.GetArray())[colNum]= tPMData_24[testSel][colNum];
        	(Data_25.GetArray())[colNum]= tPMData_25[testSel][colNum];
        	(Data_26.GetArray())[colNum]= tPMData_26[testSel][colNum];
        	(Data_27.GetArray())[colNum]= tPMData_27[testSel][colNum];
        	(Data_28.GetArray())[colNum]= tPMData_28[testSel][colNum];
        	(Data_29.GetArray())[colNum]= tPMData_29[testSel][colNum];
        	(Data_30.GetArray())[colNum]= tPMData_30[testSel][colNum];
        	(Data_31.GetArray())[colNum]= tPMData_31[testSel][colNum];
        	break;
    	case TIMING_CT_MEMORY:
    	    taskName = timingCTMemoryTaskNames[testSel];
    	    (UseSelfTest.GetArray())[colNum]= FALSE;
    	    (Data_00.GetArray())[colNum]= tCTMData_00[testSel][colNum];
    	    (Data_01.GetArray())[colNum]= tCTMData_01[testSel][colNum];
    	    (Data_02.GetArray())[colNum]= tCTMData_02[testSel][colNum];
    	    (Data_03.GetArray())[colNum]= tCTMData_03[testSel][colNum];
    	    (Data_04.GetArray())[colNum]= tCTMData_04[testSel][colNum];
    	    (Data_05.GetArray())[colNum]= tCTMData_05[testSel][colNum];
    	    (Data_06.GetArray())[colNum]= tCTMData_06[testSel][colNum];
    	    (Data_07.GetArray())[colNum]= tCTMData_07[testSel][colNum];
    	    (Data_08.GetArray())[colNum]= tCTMData_08[testSel][colNum];
    	    (Data_09.GetArray())[colNum]= tCTMData_09[testSel][colNum];
    	    (Data_10.GetArray())[colNum]= tCTMData_10[testSel][colNum];
    	    (Data_11.GetArray())[colNum]= tCTMData_11[testSel][colNum];
    	    (Data_12.GetArray())[colNum]= tCTMData_12[testSel][colNum];
    	    (Data_13.GetArray())[colNum]= tCTMData_13[testSel][colNum];
    	    (Data_14.GetArray())[colNum]= tCTMData_14[testSel][colNum];
    	    (Data_15.GetArray())[colNum]= tCTMData_15[testSel][colNum];
    	    (Data_16.GetArray())[colNum]= tCTMData_16[testSel][colNum];
    	    (Data_17.GetArray())[colNum]= tCTMData_17[testSel][colNum];
    	    (Data_18.GetArray())[colNum]= tCTMData_18[testSel][colNum];
    	    (Data_19.GetArray())[colNum]= tCTMData_19[testSel][colNum];
    	    (Data_20.GetArray())[colNum]= tCTMData_20[testSel][colNum];
    	    (Data_21.GetArray())[colNum]= tCTMData_21[testSel][colNum];
    	    (Data_22.GetArray())[colNum]= tCTMData_22[testSel][colNum];
    	    (Data_23.GetArray())[colNum]= tCTMData_23[testSel][colNum];
    	    (Data_24.GetArray())[colNum]= tCTMData_24[testSel][colNum];
    	    (Data_25.GetArray())[colNum]= tCTMData_25[testSel][colNum];
    	    (Data_26.GetArray())[colNum]= tCTMData_26[testSel][colNum];
    	    (Data_27.GetArray())[colNum]= tCTMData_27[testSel][colNum];
    	    (Data_28.GetArray())[colNum]= tCTMData_28[testSel][colNum];
    	    (Data_29.GetArray())[colNum]= tCTMData_29[testSel][colNum];
    	    (Data_30.GetArray())[colNum]= tCTMData_30[testSel][colNum];
    	    (Data_31.GetArray())[colNum]= tCTMData_31[testSel][colNum];
    	    break;
       	case TG_TIMING_MEM:
       		taskName = tgTimingTaskNames[testSel];
       		(UseSelfTest.GetArray())[colNum]= FALSE;
       		(Data_00.GetArray())[colNum]= tTGMData_00[testSel][colNum];
       		(Data_01.GetArray())[colNum]= tTGMData_01[testSel][colNum];
       		(Data_02.GetArray())[colNum]= tTGMData_02[testSel][colNum];
       		(Data_03.GetArray())[colNum]= tTGMData_03[testSel][colNum];
       		(Data_04.GetArray())[colNum]= tTGMData_04[testSel][colNum];
       		(Data_05.GetArray())[colNum]= tTGMData_05[testSel][colNum];
       		(Data_06.GetArray())[colNum]= tTGMData_06[testSel][colNum];
       		(Data_07.GetArray())[colNum]= tTGMData_07[testSel][colNum];
       		(Data_08.GetArray())[colNum]= tTGMData_08[testSel][colNum];
       		(Data_09.GetArray())[colNum]= tTGMData_09[testSel][colNum];
       		(Data_10.GetArray())[colNum]= tTGMData_10[testSel][colNum];
       		(Data_11.GetArray())[colNum]= tTGMData_11[testSel][colNum];
       		(Data_12.GetArray())[colNum]= tTGMData_12[testSel][colNum];
       		(Data_13.GetArray())[colNum]= tTGMData_13[testSel][colNum];
       		(Data_14.GetArray())[colNum]= tTGMData_14[testSel][colNum];
       		(Data_15.GetArray())[colNum]= tTGMData_15[testSel][colNum];
       		(Data_16.GetArray())[colNum]= tTGMData_16[testSel][colNum];
       		(Data_17.GetArray())[colNum]= tTGMData_17[testSel][colNum];
       		(Data_18.GetArray())[colNum]= tTGMData_18[testSel][colNum];
       		(Data_19.GetArray())[colNum]= tTGMData_19[testSel][colNum];
       		(Data_20.GetArray())[colNum]= tTGMData_20[testSel][colNum];
       		(Data_21.GetArray())[colNum]= tTGMData_21[testSel][colNum];
       		(Data_22.GetArray())[colNum]= tTGMData_22[testSel][colNum];
       		(Data_23.GetArray())[colNum]= tTGMData_23[testSel][colNum];
       		(Data_24.GetArray())[colNum]= tTGMData_24[testSel][colNum];
       		(Data_25.GetArray())[colNum]= tTGMData_25[testSel][colNum];
       		(Data_26.GetArray())[colNum]= tTGMData_26[testSel][colNum];
       		(Data_27.GetArray())[colNum]= tTGMData_27[testSel][colNum];
       		(Data_28.GetArray())[colNum]= tTGMData_28[testSel][colNum];
       		(Data_29.GetArray())[colNum]= tTGMData_29[testSel][colNum];
       		(Data_30.GetArray())[colNum]= tTGMData_30[testSel][colNum];
       		(Data_31.GetArray())[colNum]= tTGMData_31[testSel][colNum];
       		break;
    	}

		//reset pattern and timings files
		(PatternFile.GetArray())[colNum] = NULL;
		DiagSupportAPI::GetTaskParameter("TimingFile", tmpTmgFile,NULL);
		(TimingFile.GetArray())[colNum] = tmpTmgFile ;
		switch(testType)
		{
		case SMALL_MEMORY:
			if(taskSel == 1 )( UseAllPinWrite.GetArray())[colNum] = FALSE;
			else
				( UseAllPinWrite.GetArray())[colNum] = TRUE;
			break;
		case LARGE_MEMORY:
		case PERIOD_MEMORY:
		case TIMING_CT_MEMORY:
		case TG_TIMING_MEM:
			( UseAllPinWrite.GetArray())[colNum] = TRUE;
			break;
		case TIMING_EVENT_MEMORY:
			switch (taskSel)
			{
			case 22:
			case 23:
			case 24:
			case 26:
			case 27:
			case 28:
			case 30:
			case 31:
				( UseAllPinWrite.GetArray())[colNum] = FALSE;
				break;
			default:
				( UseAllPinWrite.GetArray())[colNum] = TRUE;
			break;
			}
		break;
		default:
			( UseAllPinWrite.GetArray())[colNum] = TRUE;
		break;
		}

		( UniquePinMemWrite.GetArray())[colNum] = tUniquePinMemWrite[colNum];
		( PatternSelection.GetArray())[colNum] = tPatternSelection[colNum];
		( NoDataElements.GetArray())[colNum] = tNoDataElements[colNum];

    }

    //test enabled
    if(getTestEnabled("IncrPatTest")){(TestEnabled.GetArray())[(int)IncrPatTest] = TRUE;}
    if(getTestEnabled("DecrPatTest")){(TestEnabled.GetArray())[(int)DecrPatTest] = TRUE;}
    if(getTestEnabled("Prime13Test")){(TestEnabled.GetArray())[(int)Prime13Test] = TRUE;}
    if(getTestEnabled("Prime13NotTest")){(TestEnabled.GetArray())[(int)Prime13NotTest] = TRUE;}
    if(getTestEnabled("AlternatingA5Test")){(TestEnabled.GetArray())[(int)AlternatingA5Test] = TRUE;}
    if(getTestEnabled("Alternating5ATest")){(TestEnabled.GetArray())[(int)Alternating5ATest] = TRUE;}

    if(getTestEnabled("IncrPat")){(TestEnabled.GetArray())[(int)IncrPat] = TRUE;}
    if(getTestEnabled("DecrPat")){(TestEnabled.GetArray())[(int)DecrPat] = TRUE;}
    if(getTestEnabled("Prime13Pat")){(TestEnabled.GetArray())[(int)Prime13Pat] = TRUE;}
    if(getTestEnabled("Prime13NotPat")){(TestEnabled.GetArray())[(int)Prime13NotPat] = TRUE;}
    if(getTestEnabled("PatA5")){(TestEnabled.GetArray())[(int)PatA5] = TRUE;}
    if(getTestEnabled("Pat5A")){(TestEnabled.GetArray())[(int)Pat5A] = TRUE;}


    //fill pattern files
    EV_String* pPatArr = PatternFile.GetArray();

    DiagSupportAPI::GetTaskParameter("IncrPatFile", tmpPatFile, NULL);
    pPatArr[(int)IncrPat] = tmpPatFile ;

    DiagSupportAPI::GetTaskParameter("DecrPatFile", tmpPatFile, NULL);
    pPatArr[(int)DecrPat] = tmpPatFile ;

    DiagSupportAPI::GetTaskParameter("Prime13PatFile", tmpPatFile, NULL);
    pPatArr[(int)Prime13Pat] = tmpPatFile ;

    DiagSupportAPI::GetTaskParameter("Prime13NotPatFile", tmpPatFile,NULL);
    pPatArr[(int)Prime13NotPat] = tmpPatFile ;

    DiagSupportAPI::GetTaskParameter("PatA5File", tmpPatFile, NULL);
    pPatArr[(int)PatA5] = tmpPatFile ;

    DiagSupportAPI::GetTaskParameter("Pat5AFile", tmpPatFile, NULL);
    pPatArr [(int)Pat5A] = tmpPatFile ;

 //Setup several different parameters common for all columns
    const char *taskParName;
    //bool tmpBool = false;
    DiagSupportAPI::GetTaskParameter("FirstWordAddress", FirstWordAddress, 0);
    DiagSupportAPI::GetTaskParameter("EndWordAddress", EndWordAddress, 0);
    DiagSupportAPI::GetCharParameter("TestMode", (int&)TestMode);
    DiagSupportAPI::GetTaskParameter("NoVectPerWord", NoVectPerWord,1);
    DiagSupportAPI::GetTaskParameter("AutoIncrement", AutoIncrement,TRUE);
    DiagSupportAPI::GetTaskParameter("UseInstalledForConfig",UseInstalledForConfig,FALSE);
    DiagSupportAPI::GetTaskParameter("AddressRegister", taskParName,NULL);
    AddressRegister.copy(taskParName,strlen(taskParName),0);
    DiagSupportAPI::GetTaskParameter("AddressRegProtectBits", AddressRegProtectBits, 0);
    DiagSupportAPI::GetTaskParameter("MajorCarrySpan", MajorCarrySpan, 32);
    DiagSupportAPI::GetTaskParameter("WriteDataRegister",taskParName ,NULL);
    WriteDataRegister.copy(taskParName,strlen(taskParName),0);
    DiagSupportAPI::GetTaskParameter("WriteProtectBits", WriteProtectBits, 0);
    DiagSupportAPI::GetTaskParameter("ReadDataRegister",  taskParName,NULL);
    ReadDataRegister.copy(taskParName,strlen(taskParName),0);
    DiagSupportAPI::GetTaskParameter("DataMask", DataMask, -1);
    DiagSupportAPI::GetTaskParameter("PinIncrement", PinIncrement,1);
    DiagSupportAPI::GetTaskParameter("MemBoardIDReg", taskParName,NULL);
    MemBoardIDReg.copy(taskParName,strlen(taskParName),0);
    DiagSupportAPI::GetTaskParameter("BoardName", taskParName,NULL);
    BoardName.copy(taskParName,strlen(taskParName),0);
    DiagSupportAPI::GetTaskParameter("HDModeRequest", hdModeRequest,FALSE);

}

// Execute the Memory Diagnostic Test Method
// This function will compute the cumulative sum.  It will determine if the column is 
// enabled and abort the column if it is not.  It will determine if there were any failures
// in any column and set the colors appropriately.

tm_rslt VX6MemDiags::Execute(void) {

memDiagContext     ctx("VX6MemDiags", *this);
//int&               head =ctx.head;  // Aliases to simplify

int&               column    = ctx.column;
DiagCriteriaInt&   criteria  = ctx.criteria;
memDiagArgsTpa&    args      = ctx.args;
int&               loopStart = ctx.loopStart;
int&               endLoop   = ctx.endLoop;

auto* const     enabled   = ctx.md.TestEnabled.GetArray();
auto* const     selfTest  = ctx.md.UseSelfTest.GetArray();
char               testTitle[256];
int                totalTests, totalFails;
DiagOpVar          simErrors(SimulateErrorsName, EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);

  ctx.testObjectName = taskName.c_str();
  sprintf(testTitle, "digital_ck:%s", taskName.c_str()); ///(char*)ctx.testObjectName);
  //
//#ifdef DAMP_PARAMETERS
//  FILE* the_file;
//  the_file= fopen("/u/pyakovle/Dump/ParametersDump.txt","w");
//  DebugDump( the_file,0 );
 // fclose(the_file	);
//#endif
   ///
  // The following are used by all version of the memory diagnostic.
 //ctx.fullTest = true;
  args.bits.fullTest         = ctx.fullTest;

  args.addressRegister       = ctx.addressRegInfo ? ctx.addressRegInfo->regId : FIRST_REG;
  args.mask                  = DataMask;
  args.writeProtectBits      = WriteProtectBits;
  args.addressRegProtectBits = AddressRegProtectBits;

  if (LoopOnWrites)
         {loopStart = WriteOperation; endLoop = ReadOperation; args.LoopCount = 0x7FFFFFFF;}
  else if (LoopOnReads)
         {loopStart = ReadOperation;  endLoop = EndOperation;  args.LoopCount = 0x7FFFFFFF;}
  else   {loopStart = WriteOperation; endLoop = EndOperation;  args.LoopCount =          1;}
  
  totalTests = totalFails = 0; 
  
  criteria.set(HexFormat);
  criteria.setErrorPresent();

  criteria.displayTestTitle(testTitle);
  
  ctx.findPinsPresent();

  ctx.simulateErrors = simErrors.Boolean();

  
  for (column = 0; column < ctx.number_of_columns; column++) {
    
    ctx.noOfMemoriesTested[column] = ctx.noOfFailedMemories[column] = 0;

    ctx.testResult[column] = NO_TEST;

    if (!enabled[column] || tr_sp->reset_flag != EVs_RUN_MODE) continue;

    if (!ctx.addressRegInfo || !ctx.writeDataRegInfo || !ctx.readDataRegInfo) continue;
    if(testType == LARGE_MEMORY)
    {
    	switch(taskSel)
    	{
    	case 1:
    	case 3:
    		ctx.columnName = shTestNames[column];
    	break;
    	default:
    		ctx.columnName = testNames[column];
    	}
    }
    else
    	ctx.columnName = testNames[column];

    /*ctx.setColumnName();*/ ctx.patternToArgs(); ctx.determineTargetMemoryRange();
    if(hdModeRequest == TRUE){ write_int(SETUP, Pins, 0x18000000); } //Set HD mode

    if (selfTest[column]) domemSelfTest(ctx);
    else                      domemDiag(ctx);

    if(hdModeRequest == TRUE){ write_int(SETUP, Pins, 0x10000000);}  //Reset HD mode

    if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

    totalTests += ctx.noOfMemoriesTested[column];
    totalFails += ctx.noOfFailedMemories[column];
    
    ctx.testResult[column] = ctx.noOfMemoriesTested[column] <= 0 ? NO_TEST : 
                             ctx.noOfFailedMemories[column] <= 0 ? PASS : FAIL;
    criteria.displayFailPinList();
    }
    
  criteria.displayTestSummary();

 // EVt_global_result = totalFails ? FAIL : totalTests ? PASS : NO_TEST;
  tm_rslt testResult = totalFails ? FAIL : totalTests ? PASS : NO_TEST;
  tr_system_reset(RESET_DCV);
  
  clearPatternTimingfileNames();
  
  //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
  return(testResult);
  }


inline boolean VX6MemDiags::ParamCheck(void) {return TRUE;}


const char* VX6MemDiags::CompileDate () {return __DATE__ " " __TIME__;}


#include "VX6MemDiags.mid"




#ifdef TestFindRegInfo

int                 count    = 0;
int                 notFound = 0;
DiagRegInfoIterator iter;
const DiagRegInfo*  p;
const DiagRegInfo*  q;

  for (p = iter.startLoop(); p; p = iter.nextNode()) {
    printf("Find %-17s ", p->name);

    if (findRegInfo(p->name, q)) 
         {printf("... found %-17s, id = %i\n", q->name, q->regId); count++;}
    else {printf("... not found\n");                            notFound++;}
    }

  printf("No Registers = %i\n", NoRegisters);
  printf("Found        = %i\n", count);
  printf("Not found    = %i\n", notFound);

#endif

