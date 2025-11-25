//*****************************************************************************
//
//  Revision Information
//
//  $Revision: 2 $
//  $Date: 1/4/04 4:35p $
//  $Author: Kladwig $
//
//*****************************************************************************
//
//  $Workfile: UT_diagsTest.cpp $
//
//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Jan, 4, 2004
//
//  Author:         KLadwig
//
//  Description:    This file is the tempory command line entry for running
//          all the diags Unit Test
//
//
//_____________________________________________________________________________
//
//  diagsTest.cpp

#include <iostream>
#include <string>
#include "CBoardDiagnostics.h"
#include "CInstrumentInfo.h"
//#include "CInstrumentCard.h"  // obsolete class
#include "DpsCard.h"
//#include "DpsDriver.h" //obsolete class
#include "CBasicFunctionalDiags.h"
#include "DPIN128CardImp.h"

using namespace std;


//Main command line entry point to diags at this time. This will be replaced
//by the gui controlled DIAG CONTROLLER later.
int main( int argc, char **argv )
{

    //show component version info
//   ComponentVersion sv(argc,argv,COMPONENT,CCASE_ID_STR,CCASE_BUGFIX_LABEL);
  
    //  teDiagResult result = 0;
    CSC::Diag::teDiagResult totalResult = CSC::Diag::keCalDiagPass;
    int result = CSC::Diag::keCalDiagPass;

    /***/

   // Make sure THconfig singleton class exists.  It controls offline mode.
   //  BW, 2003-09-17.
 //bb  CSCTHConfigMap  *myMap = 0;
 //  myMap = CSCTHConfigMap::getInstance();



    //prepare pointers for all cards
    // check the enumeration and the cardlist
    vector<CSCInstrumentInfo> InstrumentList;

    /*** get actual board information from system ***/

    CSCBoardInfo brd;
    vector<CSCBoardInfo> BoardList;
  //  CSCDpsCard *DpsObj = new CSCDpsCard();

 

   int tLoopValue;
   int emptyList=0;
//#endif

    // if no card presented, don't create board list
    if ( InstrumentList.empty() ){
        emptyList=1;
        CSCInstrumentInfo *pInstrumentInfoOffline   = new CSCInstrumentInfo(csc::keInstrumentType_ScanDataCard,
            "DiagsVirtualMode","","","" );
    pInstrumentInfoOffline->setSlotNum( 13 );

    //TC
    //CSCInstrumentInfo *pInstrumentInfoOffline2   = new CSCInstrumentInfo(csc::keInstrumentType_ScanDataCard,
    //  "DiagsVirtualMode", "","","");
    //pInstrumentInfoOffline->setSlotNum( 15 );

    //TC
    CSCInstrumentInfo *pInstrumentInfoDpsCard   = new CSCInstrumentInfo(csc::keInstrumentType_DpsCard,
      "DiagsVirtualMode", "","","");
    pInstrumentInfoDpsCard->setSlotNum( 15 );


    vector<CSCInstrumentInfo> OfflineInstrumentList;
    OfflineInstrumentList.push_back(*pInstrumentInfoOffline);

    //TC
    //OfflineInstrumentList.push_back(*pInstrumentInfoOffline2);

    //OfflineInstrumentList.push_back(*pInstrumentInfoClockCard);

    //TC
    OfflineInstrumentList.push_back(*pInstrumentInfoDpsCard);

    //OfflineInstrumentList.push_back(*pInstrumentInfoDcCard);
    m_dlog->DLogTestMessage(0, " NO HARDWARE DETECTED!!!!!");
    m_dlog->DLogTestMessage(0, " RUNNING OFFLINE MODE!!!!!"<<endl);
    //need to setenv DriverHome REAL

    if ( !OfflineInstrumentList.empty() ){

      //        CSCScanDataCard     *pScanDataCard;
      //        CSCScanClockCard    *pScanClockCard;
      //        CSCDpsCard          *pDpsCard;
      //        CSCDcCard           *pDcCard;

        vector<CSCInstrumentInfo>::iterator i;
        csc::teInstrumentType instrument_type;

        for( i=OfflineInstrumentList.begin(); i != OfflineInstrumentList.end(); i++ ){
          //CSCInstrumentCard OfflineInstrumentCard( * i);  // obsolete class

          if (i -> getType(instrument_type)) {
            switch (instrument_type) {
              case csc::keInstrumentType_ScanDataCard:
              case csc::keInstrumentType_DPin128:
                {
                  brd.m_brdType = CSCBoardInfo::emptyType;
                  brd.m_psrvaddress = 0;
                  brd.m_pdrvaddress = 0; //load driver level object*
                  brd.m_slotNum = 0;
                  BoardList.push_back(brd);
                  break;
                }
              case csc::keInstrumentType_DpsCard:
              {
                  brd.m_brdType = CSCBoardInfo::dpsBoardType; //CSCBoardInfo::emptyType;
                  brd.m_psrvaddress = 0;
                  brd.m_pdrvaddress = 0; //load driver level object*
                  brd.m_slotNum = 0;
                  BoardList.push_back(brd);
                  break;
              }
              default:
                  brd.m_brdType = CSCBoardInfo::emptyType; //CSCBoardInfo::emptyType;
                  brd.m_psrvaddress = 0;
                  brd.m_pdrvaddress = 0; //load driver level object*
                  brd.m_slotNum = 0;
                  BoardList.push_back(brd);
                  break;
            } //end of switch
          } //end of if
        } //end of offlineline for do
      } // end of offline if
        if (emptyList)
    {
      // TC Memory leakage
      if (pInstrumentInfoDpsCard != NULL)
        delete pInstrumentInfoDpsCard;

      // TC Memory leakage
      if (pInstrumentInfoOffline !=NULL)
        delete pInstrumentInfoOffline;

      }

    }//end of empty instrumentlist


    //parse for various command line controls
    //not all posabilities are exersized here, they will be used at full
    //extent with the future "Diag Controller"
    /*** get command line information ***/
    int diagNumber = RUN_ALL_DIAGS;
    DIAGREGLIST reg_list;
    CSCDiagControl Control;


  ////$$$$$$$$$$$$ DIAG TESTING STARTS HERE $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
  ////$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$



                   
    /*************** BASE REGISTER DIAGS **********************/

    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == BASE_REG)
                                      || (diagNumber == RUN_ALL_REG) ){
       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
              // LIST of diags to be run here
            result = CSCBoardDiagnostics::runRegisterDataDiag( BoardList, &Control );
            cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
            numLoops++;
          }
       }else{

          result = CSCBoardDiagnostics::runRegisterDataDiag( BoardList, &Control );
        }

        if(CSC::Diag::keCalDiagFail == result)
            totalResult = CSC::Diag::keCalDiagFail;
    }




    //*************** PIN GROUP REGISTER DIAGS **********************/

    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == PIN_GROUP_REG)
                                      || (diagNumber == RUN_ALL_REG)){

       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
              // LIST of diags to be run here
            result = CSCBoardDiagnostics::runPinGroupRegisterDataDiag( BoardList, &Control );
            cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
            numLoops++;
          }
       }else{
        result = CSCBoardDiagnostics::runPinGroupRegisterDataDiag( BoardList,
                                                               &Control );
       }
        if(CSC::Diag::keCalDiagFail == result)
            totalResult = CSC::Diag::keCalDiagFail;
    }

    #ifdef SKIP     //address testing not to be implemented
    result = CSCBoardDiagnostics::runPinGroupRegisterAddrDiag(reg_list,
                                                           BoardList, &Control );
    if(CSC::Diag::keCalDiagFail == result)
        totalResult = FAIL;
    #endif

/***/

    //******************* PLANET ATE REGISTER DIAGS ************************/
  
    if( (diagNumber == RUN_ALL_DIAGS)  || (diagNumber == PLATE_REG)
                                       || (diagNumber == RUN_ALL_REG)){

       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
              // LIST of diags to be run here
            result = CSCBoardDiagnostics::runPAteRegisterDataDiag( BoardList, &Control );
            cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
            numLoops++;
          }
       }else{

        result = CSCBoardDiagnostics::runPAteRegisterDataDiag( BoardList,
                                                                     &Control );
       }

       if(CSC::Diag::keCalDiagFail == result)
          totalResult = CSC::Diag::keCalDiagFail;
    }

    #ifdef SKIP //address testing not to be implemented
    result = CSCBoardDiagnostics::runPAteRegisterAddrDiag(reg_list, BoardList,
                                                                   &Control );
    if(CSC::Diag::keCalDiagFail == result)
       totalResult = FAIL;
    #endif

    /***/

    //******************* GEMINI REGISTER DIAGS *************************/

    if( (diagNumber == GEMINI_REG) || (diagNumber == RUN_ALL_REG) ){


        result = CSCBoardDiagnostics::runGeminiRegisterDataDiag( BoardList,
                                                                   &Control );
      
        if(CSC::Diag::keCalDiagFail == result)
           totalResult = CSC::Diag::keCalDiagFail;
    }
    #ifdef SKIP //address testing not to be implemented
    /***/
    result = CSCBoardDiagnostics::runGeminiRegisterAddrDiag(reg_list, BoardList,
                                                                      &Control );
    if(CSC::Diag::keCalDiagFail == result)
        totalResult = FAIL;
    #endif


    /***/
    if( ( diagNumber == RUN_ALL_DIAGS) || (diagNumber == SDC_REG )
                                       || (diagNumber == RUN_ALL_REG)){
        result = CSCBoardDiagnostics::runSdcSpclRegDataDiag( BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result)
           totalResult = CSC::Diag::keCalDiagFail;
    }

    //************** VOLTAGE REFERENCE DIAGS *****************************/

    if( ( diagNumber == RUN_ALL_DIAGS ) || ( diagNumber == POWER_CHECK ) ){

       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
              // LIST of diags to be run here
            result = CSCBoardDiagnostics::runAdcConvertDiag( BoardList, &Control );
            cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
            numLoops++;
          }
       }else{
        result = CSCBoardDiagnostics::runAdcConvertDiag( BoardList, &Control );
       }
        if(CSC::Diag::keCalDiagFail == result){
           totalResult = CSC::Diag::keCalDiagFail;
        }
    }

    if( ( diagNumber == RUN_ALL_DIAGS ) || (diagNumber == RUN_VREF_DVR)
                                        || (diagNumber == RUN_ALL_VREF ) ){

       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
              // LIST of diags to be run here
            result = CSCBoardDiagnostics::runVrefDvrDiag( BoardList, &Control );
            cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
            numLoops++;
          }
       }else{
        result = CSCBoardDiagnostics::runVrefDvrDiag(BoardList, &Control );
       }

        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }

    if( ( diagNumber == RUN_ALL_DIAGS ) || (diagNumber == RUN_VREF_CMP)
                                        || (diagNumber == RUN_ALL_VREF )){
       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
             // LIST of diags to be run here
             result = CSCBoardDiagnostics::runVrefCmpDiag( BoardList, &Control );
             cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
             numLoops++;
          }
       }else{

        result = CSCBoardDiagnostics::runVrefCmpDiag( BoardList, &Control );
       }

        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }

    }



    //************* TEMPERATURE CHECK *************/
    if( ( diagNumber == RUN_ALL_DIAGS ) || (diagNumber == RUN_TEMPERATURE_CHECK) ){

       int numLoops = 1;
       if(Control.m_ScopeLoop == CSC::Diag::LOOP_ON_EVERY){
          while(1){
             // LIST of diags to be run here
             result = CSCBoardDiagnostics::runTemperatureCheck( BoardList, &Control );
             cout<<" **** Reg Loop Number = "<<dec<<numLoops<<endl;
             numLoops++;
          }
       }else{
          result = CSCBoardDiagnostics::runTemperatureCheck( BoardList, &Control );
       }

        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }


    //************* NOISE CHECK (just for Harold)*************/
    if( diagNumber == NOISE1_CHECK ){
        result = CSCBasicFunctionalDiags::noiseTest1( BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
           totalResult = CSC::Diag::keCalDiagFail;
        }
    }
    //************** PMU DIAGS ***************************************/
                 //Force Voltage - Measure Voltage
    if( ( diagNumber == RUN_ALL_DIAGS ) || ( diagNumber == RUN_PMU_FUNCTIONAL_CHECK )
                                        || ( diagNumber == RUN_PMU_V_FUNCTIONAL_CHECK ) ){
        result = CSCBoardDiagnostics::runPmuFvMvDiag( BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }

                //Force Current - Measure Current
    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == RUN_PMU_FUNCTIONAL_CHECK )
                                             || ( diagNumber == RUN_PMU_I_FUNCTIONAL_CHECK )){
        result = CSCBoardDiagnostics::runPmuFiMiDiag( BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }

    //*************** FUNCTIONAL DIAGS *********************************/
    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == RUN_BASIC_FUNCTIONAL_CHECK )){
        result =  CSCBoardDiagnostics::runBasicFuncDiag(  BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }

    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == RUN_FUNCTIONAL_CHECK )){
        result =  CSCBoardDiagnostics::runFunctionalDiag(  BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }
      //***************** SEQUENCER REPEAT DIAG *************************/
    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == RUN_REPEAT_CHECK )){
        result =  CSCBoardDiagnostics::runRepeatDiag(  BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }


     //***************** SEQUENCER MATCHMODE DIAG *************************/
    if( (diagNumber == RUN_ALL_DIAGS) || (diagNumber == RUN_MATCHMODE_CHECK )){
        result =  CSCBoardDiagnostics::runMatchModeDiag(  BoardList, &Control );
        if(CSC::Diag::keCalDiagFail == result){
            totalResult = CSC::Diag::keCalDiagFail;
        }
    }

     //************* TEMP WRITE/READ ACCESS TIME MEASURE ********************/
    if(  (diagNumber == RUN_SPEEDW_CHECK )){
      result =  CSCDiagController::registerDataDiagSpeedW(  BoardList, &Control, tLoopValue );
    }

    if(  (diagNumber == RUN_SPEEDR_CHECK )){
        result =  CSCDiagController::registerDataDiagSpeedR(  BoardList, &Control, tLoopValue );
    }

     //END OF  DPIN128 TESTING


    //***************************************************************************/
    //********* summerize all diag results *************/
    if(totalResult){
        m_dlog->DLogTestMessage(0, "  Total Diags Result                                                            *FAIL*");
    }else{
        m_dlog->DLogTestMessage(0, "  Total Diags Result                                                             PASS");
    }

    return 0;   //THE END
}



