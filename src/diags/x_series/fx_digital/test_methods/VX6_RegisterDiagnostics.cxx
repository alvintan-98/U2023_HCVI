//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: VX6_RegisterDiagnostics.cxx
// Created: Mar 13, 2003
// Description:
//


#include "vx6Register.hxx"
#include "vx6GlobalRegister.hxx"
//#include "vx4CalRegDiag.hxx"
#include "verilogSim.hxx"

#include "diags/reporting/diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

namespace
{
    const int maxColumn(VX6_RegisterDiagnostics::UserDefined + 1);

    const std::string testNames[maxColumn] = {"", "AllOnes", "AllZeros",
					      "Alternating_0F", "Alternating_F0", 
					      "Alternating_5A", "Alternating_A5",
					      "Alternating_96", "Alternating_69",
					      "WalkingOne",     "WalkingZero",
					      "ByteBus",        "UserDefined"};
    enum boardTypes {
	Tmbd_Reg = 0,
	Fac_Reg,
	PecFX_Reg,
	PecHS_Reg,
	PecHV_Reg,
	PecFX2_Reg,
	MAX_REG_BD_TYPE
    };

    int GenericEnum[maxColumn] = {
	0, //NilGenericEnum,
	1, //AllOnes,
	2, //AllZeros,
	3, //Alternating_0F,
	4, //Alternating_F0,
	5, //Alternating_A5,
	6, //Alternating_5A,
	7, //Alternating_69,
	8, //Alternating_96,
	9, //WalkingOne,
	10, //WalkingZero,
	11};

    std::string taskName;
};
/*****************************************************************************************/
/************************* Local function ************************************************/
/*****************************************************************************************/

 static void RegistersReset();

/*****************************************************************************************/
/*****************************************************************************************/

void VX6_RegisterDiagnostics::setupTask(evc_Pgid testPins)  //, int testSel, boolean debugEnable)
{
    BoardId = TMBBID;
    CrossTalkBoardId = TMBBID;
    TestRegister = APFDAT;
    NotUseSkipList = FALSE;
    DebugMode = FALSE;
    Loop = FALSE;
    WriteOrRead = FALSE;

    PinsUT = testPins;

    TestResult.Alloc(maxColumn);
    TestEnable.Alloc(maxColumn);
    NumberOfTests.Alloc(maxColumn);
    NumberOfFails.Alloc(maxColumn);
    TestFunction.Alloc(maxColumn);
    TestFunction.Alloc(maxColumn);
    genericEnum.Alloc(maxColumn);
    genericInt.Alloc(maxColumn);
    BoardRev.Alloc(maxColumn);
    BoardName.Alloc(maxColumn);
    CrossTalkBoardName.Alloc(maxColumn);

    int boardTypeBeingTested;
    DiagSupportAPI::GetTaskParameter("BoardType", boardTypeBeingTested, 0);

    //Fill up arrays with task-specific data
    for (int colNum(0); colNum < maxColumn; colNum++)
    {
	(TestEnable.GetArray())[colNum] = false;
	(NumberOfTests.GetArray())[colNum] = 0;
	(NumberOfFails.GetArray())[colNum] = 0;
	(TestFunction.GetArray())[colNum] = dcv_AllRegisters;
	(genericInt.GetArray())[colNum] = 0;
	(genericEnum.GetArray())[colNum] = GenericEnum[colNum];
	(BoardRev.GetArray())[colNum] = 0;

	switch (boardTypeBeingTested)
	{
	case Tmbd_Reg:
	    (BoardRev.GetArray())[colNum] = 54;  //This is the only card that has a non-zero value in this field
	    (BoardName.GetArray())[colNum] = "'TMBDFX'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'TMBDFX'";
	    taskName = "TMBDFX_Registers";
	    break;
	case Fac_Reg:
	    (BoardName.GetArray())[colNum] = "'FACFX'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'FACFX'";
	    taskName = "FACFX_Registers";
	    break;
	case PecFX_Reg:
	    (BoardName.GetArray())[colNum] = "'PECFX'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'PECFX'";
	    taskName = "PECFX_Registers";
	    break;
	case PecHS_Reg:
	    (BoardName.GetArray())[colNum] = "'PECHS'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'PECHS'";
	    taskName = "PECHS_Registers";
	    break;
	case PecHV_Reg:
	    (BoardName.GetArray())[colNum] = "'PECFXHV'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'PECFXHV'";
	    taskName = "PECFXHV_Registers";
	    break;
	case PecFX2_Reg:
	    (BoardName.GetArray())[colNum] = "'PECHD'";
	    (CrossTalkBoardName.GetArray())[colNum] = "'PECHD'";
	    taskName = "PECHD_Registers";
	    break;
	}
    }

    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("AllOnes", tmpBool))
    { ((boolean*) TestEnable.GetArray())[AllOnes] = tmpBool; }  //testEnabled[(int)AllOnes] = tmpBool; }
    else
    { ((boolean*) TestEnable.GetArray())[AllOnes] = false; }  //testEnabled[(int)AllOnes] = false; }

    if (DiagSupportLib::GetCharParameter("AllZeros", tmpBool))
    { ((boolean*) TestEnable.GetArray())[AllZeros] = tmpBool; }  //testEnabled[(int)AllZeros] = tmpBool; }
    else
    { ((boolean*) TestEnable.GetArray())[AllOnes] = false; }  //testEnabled[(int)AllZeros] = false; }

}

tm_rslt VX6_RegisterDiagnostics::Execute(void) 
{
   vx6RegisterContext  regctx(*this);
   regctx.simulateMode   = !diagUseHW();            
   TotalTests = 0;
   TotalFails = 0;  
   regctx.SubTestTitle   = new char[50];  //FIX ME!!!!!
   memset (regctx.SubTestTitle, (char)0, sizeof(char)*50);
   char    title[256];

/*****************************************************************************************/
/************************ Print header ***************************************************/
/*****************************************************************************************/
  
  sprintf(title,"digital_ck:%s", taskName.c_str());  //(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
  regctx.MemLogger.set(HexFormat);
  regctx.MemLogger.setAttributeColumnWidth(50);
  regctx.MemLogger.displayTestTitle(title);
   
/*******************************************************************/
/******************* Main Test Method ******************************/
/*******************************************************************/
     
  for (regctx.col = 0; regctx.col < regctx.number_of_columns; regctx.col++)
  {
     regctx.TestResult[regctx.col] = NO_TEST;
     regctx.NumberOfTests[regctx.col] = 0;
     regctx.NumberOfFails[regctx.col] = 0;

     if (tr_sp->reset_flag != EVs_RUN_MODE) break;

     if (!regctx.TestEnabled[regctx.col]) continue;

     switch (regctx.TestFunction[regctx.col])
     {
        case dcv_AllRegisters:
	    sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runRegisterTest(regctx);
              break; 
        
        case dcv_OneRegister:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestSingleReg(regctx);
              break; 
        
        case dcv_CrossTalkOnBoard:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestCrossTalkOnBoard(regctx);
              break; 
         
        case dcv_OneRegisterCrossTalkOnBoard:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestSingleRegCrossTalkOnBoard(regctx);
              break; 
        
        case dcv_CrossTalkOneBoardType:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestCrossTalkOneBoardType(regctx);
              break; 
        
        case dcv_OneRegisterCrossTalkOneBoardType:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestSingleRegCrossTalkOneBoardType(regctx);
              break; 
        
        case dcv_CrossTalkTMBD:                            //Check crosstalk between TMBD and another specific board
        case dcv_CrossTalkFACB:                            //Check crosstalk between FACB and another specific board
        case dcv_CrossTalkVXBUF:                           //Check crosstalk between VXBUFF and another specific board
        case dcv_CrossTalkPECVX:                           //Check crosstalk between PECVX and another specific board
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestCrossTalkWithThisBoard(regctx);
              break; 
 
        case dcv_CrossTalkAllBoards:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runTestCrossTalkWithAllBoards(regctx);
              break;
        
        case dcv_AllGlobalRegisters: 
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runGlobalRegisterTest(regctx);
              break;

        case dcv_OneGlobalRegister:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
              runGlobalSingleRegisterTest(regctx);
              break; 

        case dcv_CalibrationRegisters:
              sprintf(regctx.SubTestTitle, " %s\n", testNames[regctx.col].c_str());  //EV_NS(evc_RunTime::GetTestColTitle(regctx.col)));
              regctx.MemLogger.displaySubTitle(regctx.SubTestTitle);
  //            runvx4CalRegDiag(regctx);                       
              break;

        default:
                                                             break;
     }

     TotalFails		       += regctx.NumberOfFails[regctx.col];
     TotalTests		       += regctx.NumberOfTests[regctx.col]; 
     regctx.TestResult[regctx.col]     = regctx.NumberOfFails[regctx.col] ? FAIL : regctx.NumberOfTests[regctx.col] ? PASS : NO_TEST;
     regctx.MemLogger.displayFailPinList();
     DiagMaxLineFilter::create()->reset();        
  }

  regctx.MemLogger.displayTestSummary();
  
  delete [] regctx.SubTestTitle;

 RegistersReset();   // Cause the test to crash.  Take it out for now.
  
//  EVt_global_result = TotalFails ? FAIL : TotalTests ? PASS : NO_TEST;
 
//  EVt_TM_RETURN(EVt_global_result,EVt_result_colors);
   return((tm_rslt)FALSE);
}
 
static void RegistersReset()
{
    tr_system_reset(RESET_DCV);

    evK_diskload_std_cal(EVk_TIMING_KEY, 0 , "diag_STD");         
}

/*******************************************************************/
/******************** Initiallized References data******************/
/*******************************************************************/

vx6RegisterContext::vx6RegisterContext(VX6_RegisterDiagnostics& vx6reg) : 
      TestResult (                               ((tm_rslt*) vx6reg.TestResult.GetArray())),
      TestEnabled (                              ((boolean*) vx6reg.TestEnable.GetArray())),
      NumberOfTests (                                ((int*) vx6reg.NumberOfTests.GetArray())),
      NumberOfFails (                                ((int*) vx6reg.NumberOfFails.GetArray())),
      TestFunction (                    ((dcv_RegisterTest*) vx6reg.TestFunction.GetArray())),
      WriteData (                                            (0)),
      TestHead(                                              ev_ts->TesterHWConfig.GetTestHead()),
      pinInfo(                                               TestHead, vx6reg.PinsUT),
      genericEnum((VX6_RegisterDiagnostics::RegGenericEnum*) vx6reg.genericEnum.GetArray()),
      genericInt (                                   ((int*) vx6reg.genericInt.GetArray())),
      BoardId (                                              vx6reg.BoardId),
      BoardRev (                                     ((int*) vx6reg.BoardRev.GetArray())),
      CrossTalkBoardId (                                     vx6reg.CrossTalkBoardId),
      BoardName (                                            vx6reg.BoardName.GetArray()),
      CrossTalkBoardName (                                   vx6reg.CrossTalkBoardName.GetArray()),
      TestRegister (                                         vx6reg.TestRegister),
      NotUseSkipList (                                       vx6reg.NotUseSkipList),
//      ExactInteger (                         ((BaseSymbol**) vx6reg.ExactInteger)),
      DebugMode (                                            vx6reg.DebugMode),
      Loop (                                                 vx6reg.Loop),
      WriteOrRead (                                          vx6reg.WriteOrRead),
      DebugRegister (                                        vx6reg.DebugRegister),
      DebugData (                                            vx6reg.DebugData),
      number_of_columns (                                    vx6reg.TestEnable.GetNumOfElements()),
      simulateMode(                                          (FALSE)),
      col (                                                  (0))
{
   // printf("number_of_columns = %d\n", number_of_columns);
}

vx6RegisterContext::~vx6RegisterContext() {};

void vx6RegisterContext::SetupExecute() {};

inline boolean VX6_RegisterDiagnostics::ParamCheck(void)    {return ((boolean)0);}
const char*    VX6_RegisterDiagnostics::CompileDate()       {return __DATE__ " " __TIME__;}


#include "VX6_RegisterDiagnostics.mid"
//------------------------------------------------------------------------------
void VX6_RegisterDiagnostics::init_local_member_data( void )
{
// This is to be implemented for local member data.
} // VX6_RegisterDiagnostics::init_local_member_data */

//------------------------------------------------------------------------------
void VX6_RegisterDiagnostics::free_local_member_data( void )
{
// This is to be implemented for local member data.
} // VX6_RegisterDiagnostics::free_local_member_data */


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
