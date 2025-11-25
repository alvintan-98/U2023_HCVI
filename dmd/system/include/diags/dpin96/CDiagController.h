
//*****************************************************************************
//
// Revision Information
//
// $Revision: 4 $
// $Date: 3/03/03 11:06a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDiagController.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class
//                CSCDiagController.
//
//
//_____________________________________________________________________________
//



#ifndef H_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDIAGCONTROLLER_H_HEADER_INCLUDED_C250F08F
#define H_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDIAGCONTROLLER_H_HEADER_INCLUDED_C250F08F





#include "DPIN96CardImp.h"

#include "CDiagControl.h"
#include "CBoardInfo.h"
//#include "CPlanetATE.h"
#include "SdcBoardDiag.h"
#include "CDPin96BoardDiag.h"

#include "DiagDisplayUtil.h"
#include "system/include/diags/common/RegisterDescriptor.h"


/*******Strings used to create register names *************/
#define  SDC_register_str  "SDC"
#define  DPS_register_str  "DPS"
#define  DP96_str          "DP96"

const  int LONGWORD               = 0;
const  int DOUBLELONGWORD         = 1;
const  int MAXFAIL_LIMIT          = 100;   //restrict excess fails displayed
const  int UNDER_FAIL_LIMIT       = 0;
const  int FAIL_LIMIT_REACHED     = 1;
const  int MAX_GEMINI_NUMBER      = 4;
const  int LNX_WAIT               = 20;    //us
const  int WIN_WAIT               = 1;     //ms

//command line control to select which diags to run
const  int  RUN_ALL_DIAGS           = 0;

//const  int   ALL_GROUPS        1  //use only group 0 (ALL_PINS) if defined

//******** register diags **************************
const  int RUN_ALL_REG                 = 1;
const  int BASE_REG                    = 2;
const  int PIN_GROUP_REG               = 3;
const  int PLATE_REG                   = 4;
const  int GEMINI_REG                  = 5;
const  int SDC_REG                     = 6;
const  int RUN_DPS_REG_NORM            = 101;
const  int RUN_DPS_REG_LB              = 102;
const  int RUN_DPS_MEM                 = 103;
const  int RUN_DPS_FORCEVOLTAGE        = 104;
const  int RUN_DPS_READ_ADC_BUFFER     = 105;
const  int RUN_DPS_BUSMASTERING        = 106;
const  int RUN_DPS_SEQUENCER_Voltage   = 107;
const  int RUN_DPS_ADC_DIAG            = 108;
const  int RUN_DPS_CurrentMeasure_DIAG = 109;
const  int RUN_DPS_CurrentLimit_DIAG   = 110;
const  int RUN_DPS_GangMode_DIAG       = 111;
const  int  RUN_DPS_ADC_CAL            = 120;
const  int  RUN_DPS_DAC_CAL            = 121;
const  int  RUN_DPS_CURRENT_CAL        = 122;
const  int  RUN_DPS_CAL_ALL            = 123;



//*********** register list type *******************
const  int SDC_BASE_REGS              = 0;
const  int DPS_NORM_REGS              = 1;
const  int DPS_LB_REGS                = 2;
const  int SCC_BASE_REGS              = 3;
const  int DC_BASE_REGS               = 4;
const  int PATE_REGS                  = 5;
const  int GEMINI_REGS                = 6;
const  int DP96_BASE_REGS             = 50;

//*********** memory list type *******************
const  int DPS_STATIC_MEM               = 0;

//********* vreference diags ***********************
const  int RUN_ALL_VREF               = 7;
const  int DVH                        = 8;  //SDC Reference DAC
const  int DVL                        = 9;  //SDC Reference DAC
const  int VTT                        = 10; //SDC Reference DAC
const  int CVA                        = 11; //SDC Reference DAC
const  int CVB                        = 12; //SDC Reference DAC
const  int CVA_PMU                    = 13; //SDC Reference DAC
const  int CVB_PMU                    = 14; //SDC Reference DAC
const  int V_VF                       = 15; //SDC Reference DAC
const  int V_FI                       = 16; //SDC Reference DAC
const  int V_CL_HI                    = 17; //SDC Reference DAC
const  int V_CL_LO                    = 18; //SDC Reference DAC
const  int RUN_VREF_DVR               = 19;
const  int RUN_VREF_CMP               = 20;
const  int RUN_TEMPERATURE_CHECK      = 21;
const  int RUN_PMU_FUNCTIONAL_CHECK   = 22;
const  int RUN_BASIC_FUNCTIONAL_CHECK = 23;
const  int RUN_FUNCTIONAL_CHECK       = 24;
const  int RUN_REPEAT_CHECK           = 25;
const  int RUN_SPEEDW_CHECK           = 26; //4 bus access tests
const  int RUN_SPEEDR_CHECK           = 27; //4 bus access tests
const  int RUN_MATCHMODE_CHECK        = 28;
const  int NOISE1_CHECK               = 29; //4 noise floor tests
const  int POWER_CHECK                = 30; //ADC meas power supplies
const  int DUMP_VERSIONS              = 31;
const  int RUN_PMU_V_FUNCTIONAL_CHECK = 32;
const  int RUN_PMU_I_FUNCTIONAL_CHECK = 33;

//********* misc *************************
const  int RELAY_OPEN                 = 0;
const  int RELAY_CLOSE                = 1;
const  int TEST_CAL_SELECT            = 1;
const  int MEASURE_SELECT_VOLTAGE     = 0;
const  int MEASURE_SELECT_CURRECT     = 0;


int myServiceStatusFunc(int, CSCMessageDriverInterface &, void*);

//##ModelId=576734535544
class CSCDiagController
{
  public:

    //##ModelId=3DBF3F0202B0
    CSCDiagController();

    //##ModelId=3DBF3F0202CE
    virtual ~CSCDiagController();

  //  static int registerDataDiag( std::vector<CSCBoardInfo>& BoardList,
  //                                              CSCDiagControl* pControl );




   //##ModelId=3ED797E3037F
    static CSC::Diag::teDiagResult registerDataDiagSpeedW( std::vector<CSCBoardInfo>& BoardList,
                                          CSCDiagControl* pControl, int tLoopValue );

   //##ModelId=3ED797E400E1
    static CSC::Diag::teDiagResult registerDataDiagSpeedR( std::vector<CSCBoardInfo>& BoardList,
                                          CSCDiagControl* pControl, int tLoopValue );


   //##ModelId=3ED67D8601A0
    static CSC::Diag::teDiagResult runDPSVoltage( std::vector<CSCBoardInfo>& BoardList,
                                        CSCDiagControl* pControl, double scale );

   //##ModelId=3FBD6C1301DB
    static CSC::Diag::teDiagResult verifySequencerVoltage( std::vector<CSCBoardInfo>& BoardList,
                                        CSCDiagControl* pControl, double scale );

   //##ModelId=3FD912590215
    static CSC::Diag::teDiagResult runADCTest( std::vector<CSCBoardInfo>& BoardList,
                                        CSCDiagControl* pControl, double scale );

   //##ModelId=3F3A656800DB
    static CSC::Diag::teDiagResult runDPSIddMeasurement( std::vector<CSCBoardInfo>& BoardList,
                                                          CSCDiagControl* pControl );


   //##ModelId=3F8B1D52019F
    static CSC::Diag::teDiagResult runDPSRead( std::vector<CSCBoardInfo>& BoardList,CSCDiagControl* pControl) ;



   //##ModelId=4011D16D00F3
   static CSC::Diag::teDiagResult runDpsIMeasure( std::vector<CSCBoardInfo>& BoardList,CSCDiagControl* pControl) ;

   //##ModelId=4011D16D01CF
   static CSC::Diag::teDiagResult runDpsILimit( std::vector<CSCBoardInfo>& BoardList,CSCDiagControl* pControl) ;

   //##ModelId=4011D16D02AC
   static CSC::Diag::teDiagResult runDpsGangMode( std::vector<CSCBoardInfo>& BoardList,CSCDiagControl* pControl) ;


   //##ModelId=3F4D193000F6
    static CSC::Diag::teDiagResult dpsMemoryDataDiag(  std::vector<CSCBoardInfo>& BoardList,
                                             CSCDiagControl* pControl );//need to add test level options


   //##ModelId=4096C6670182
    static DPDIAGREGLIST createDpRegisterList( CSCDPIN96CardImp*, int regListType );

   //##ModelId=3ED797E4022C
    static DIAGREGLIST create_register_list4Speed( int regListType );


    //##ModelId=3DBF3F020256
    int RegisterAddrDiag();


    //##ModelId=3E1CD315024E
   static int check_fail_limit(int numOfFails);


 public:
   static CSC::Diag::DiagDisplayUtil    m_diagDisplayUtil;
};



#endif /* H_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDIAGCONTROLLER_H_HEADER_INCLUDED_C250F08F */
