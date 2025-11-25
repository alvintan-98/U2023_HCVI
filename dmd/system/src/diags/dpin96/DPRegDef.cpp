
//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 3/19/04 4:34p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: RegDef.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:       1.0
//
// Date:          March, 19, 2004
//
// Author:        KLadwig
//
// Description:   This module contains the "register list" for various board
//                types and component element register such as Planet ATE.
//                This list will grow as the system grows. The
//                register list created will support the register tests.
//
//
//_____________________________________________________________________________
//

#include <iostream>
#include <iomanip>
#include <vector>
#include "dmd_addr_impl.h"
#include "CDiagController.h"

 unsigned int indx;


/*****************************************************************************
 * DPIN96 REGISTER DEFINITIONS
 *****************************************************************************/

 //////// DPIN96 BASE REGISTER LIST //////////////////////////////////////
         //PAGE 4 only at this time

//32_to_64 porting
 intptr_t dp96BaseRegListArry[]={


    //////////////// IC STUFF /////////////////////////////////
    //BI_PAGE = 4
             // These 4 removed on 2005-12-07 by B. White, because testing of
             // the VP RAM corrupted it, and was screwing up subsequent calls
             // to functions such as DPIN96CardImp::init().
             //             (intptr_t)R_IC_VP_MAP_RAM1,
             //             (intptr_t)R_IC_VP_MAP_RAM,
             //             (intptr_t)R_IC_VP_MAP_RAM2,
             //             (intptr_t)R_IC_VP_MAP_RAM3,
                            (intptr_t)R_IC_CH_REG,
                            (intptr_t)R_IC_PE_GRP_SEL,
                            (intptr_t)R_IC_SRDS_BSY,
                            (intptr_t)R_IC_INV,
                            (intptr_t)R_IC_SF_BRD_LOOP_EN,
                            (intptr_t)R_IC_SCOP_TP1,
                            (intptr_t)R_CHAN_REG,
                            (intptr_t)R_IC_SCOP_TP2,
                            (intptr_t)R_ANS_ADC_IN_RLY_CNTL,
             //             (intptr_t)R_ANS_ADC_CAL_RLY_CNTL,
                            (intptr_t)R_IC_CH_REG,     
             //             (intptr_t)R_IC_PMU_SEL,            ///
             //             (intptr_t)R_IC_PE_GRP_SEL,         ///
             //             (intptr_t)R_IC_PG_STRT,            ///
             //             (intptr_t)R_IC_PG_STOP,            ///
             //             (intptr_t)R_IC_PE_CNT,             ///
             //             (intptr_t)R_IC_TIMER1,             ///
             //             (intptr_t)R_IC_TIMER2,             ///
             //             (intptr_t)R_IC_TIMER3,             ///
             //             (intptr_t)R_IC_SF_PIPE_DPTH,       ///
             //             (intptr_t)R_IC_TIMER4,             ///
             //             (intptr_t)R_IC_BUS_CFG,            ///

             //             (intptr_t)R_IC_PMU_SEL,            ///
             //             (intptr_t)R_INVERT_RB,             ///


  
    //////////////////// BI STUFF //////////////////////////////

                            (intptr_t)R_BI_LB_CHK,
                            (intptr_t)R_BI_CAL_BUS_RLY,
             //             (intptr_t)R_BI_PAGE,    
                            (intptr_t)R_BI_MM_HST_D_BSE,     
                            (intptr_t)R_BI_MM_HST_MSG_BSE,     
                            (intptr_t)R_BI_SCOP_MUX_A,
                            (intptr_t)R_BI_SCOP_MUX_B,
                            (intptr_t)R_BI_TRG_ADD,
                            (intptr_t)R_BI_TRG_DAT,
                            (intptr_t)R_BI_TRG_DLY,
                            (intptr_t)R_BI_TRG_RATE,
                            (intptr_t)R_BI_TRG_RD_DLY,
                            (intptr_t)R_BI_TRG_WR_DLY,

             //             (intptr_t)R_BI_DPIN96_FAIL_STAT,   ///mask isn't correct       
             //             (intptr_t)R_BI_MM_HST_D_SZ,        ///
             //             (intptr_t)R_BI_BRST_CNT_CMPLT,     ///
             //             (intptr_t)R_BI_BRST_CNT_RQST,      ///
             //             (intptr_t)R_BI_BRST_RD_MOD,        ///
             //             (intptr_t)R_BI_BRST_STRT,          ///

             //             (intptr_t)R_BI_TRG_ARM,            ///
             //             (intptr_t)R_BI_TRG_BKPL,           ///
             //             (intptr_t)R_BI_MM_MOD_CNTL,        ///

    ///////////////// MC STUFF ////////////////////////////////
    //BI_PAGE = 8   Could set dummy flag to change page reg in program?
                            
#if defined(DPIN96_REV_C)
                         (intptr_t)R_MC_DM_ADD_START_MAIN,     
                         (intptr_t)R_MC_DM_ADD_STOP,     
#else
                         (intptr_t) R_VMC_VLD_PTR,
                         (intptr_t) R_VMC_CLC_PTR,
#endif

             //          (intptr_t)R_MC_FC_MOD,                ///

    };
//32_to_64 porting
                              
//////// PATE REGISTER LIST //////////////////////////////////////
// page 4
  intptr_t pateRegListArry[]={
                        (intptr_t)R_PE_LVL_DVH,      //drive DACs
                        (intptr_t)R_PE_LVL_DVL,
                        (intptr_t)R_PE_LVL_CVA,
                        (intptr_t)R_PE_LVL_CVB,
                        (intptr_t)R_PE_LVL_CVA_PPMU,
                        (intptr_t)R_PE_LVL_CVB_PPMU,
                        (intptr_t)R_PE_LVL_V_FV,
                        (intptr_t)R_PE_LVL_V_FI,
                        (intptr_t)R_PE_LVL_V_CL_HI,
                        (intptr_t)R_PE_LVL_V_CL_LO,
                        (intptr_t)R_PE_LVL_DAC_CFG0,
             // this register has moved for Venus 2.
             //         (intptr_t)R_PE_LVL_DAC_CFG1,
                        (intptr_t)R_PE_OFS_DVH,      //Offset DACs
                        (intptr_t)R_PE_OFS_DVL,
                        (intptr_t)R_PE_OFS_CVA,
                        (intptr_t)R_PE_OFS_CVB,
                        (intptr_t)R_PE_OFS_CVA_PPMU,
                        (intptr_t)R_PE_OFS_CVB_PPMU,
                        (intptr_t)R_PE_OFS_V_FV,
                        (intptr_t)R_PE_OFS_V_FI,
                        (intptr_t)R_PE_OFS_V_CL_HI,
                        (intptr_t)R_PE_OFS_V_CL_LO,
                        (intptr_t)R_PE_OFS_DAC_CFG0,
             //         (intptr_t)R_PE_OFS_DAC_CFG1,
                        (intptr_t)R_PE_OFS_DVH,      //Gain DACs
                        (intptr_t)R_PE_GN_DVL,
                        (intptr_t)R_PE_GN_CVA,
                        (intptr_t)R_PE_GN_CVB,
                        (intptr_t)R_PE_GN_CVA_PPMU,
                        (intptr_t)R_PE_GN_CVB_PPMU,
                        (intptr_t)R_PE_GN_V_FV,
                        (intptr_t)R_PE_GN_V_FI,
                        (intptr_t)R_PE_GN_V_CL_HI,
                        (intptr_t)R_PE_GN_V_CL_LO,
                        (intptr_t)R_PE_GN_DAC_CFG0,
             //         (intptr_t)R_PE_GN_DAC_CFG1
    };






 
DPDIAGREGLIST
CSCDiagController::createDpRegisterList( CSCDPIN96CardImp* p_srv, int regListType )
{

   DPBOARDREGLIST dp96RegList;
   DPDIAGREGLIST regList;

   csc::UINT32 major;
   csc::UINT32 minor;
   csc::UINT32 build;
   p_srv->getIC_FW_Rev( major, minor, build );
   CSCFPGAVersion icVersion ( "IC", major, minor, build );

   //***************************************************/
   //*** build core_list                             ***/
   //*** (list of registers)                         ***/
   //*** this list is used for diags only & is NOT a ***/
   //*** complete register list                      ***/
   //***************************************************/
    switch ( regListType )
    {

       case PATE_REGS:                        //adr_type             adr                    name     care_mask

          /*************************************************************
           * PLANET ATE REGISTER DEFINITIONS
           *************************************************************/
          for ( indx = 0; 
                indx < (sizeof(pateRegListArry)/sizeof(pateRegListArry[0]));
                indx++) {  
             dp96RegList.push_back( RegisterDescriptor ( 
                                         datamap[pateRegListArry[indx]].name,
                                         datamap[pateRegListArry[indx]].address,
                                         datamap[pateRegListArry[indx]].mask,
                                         datamap[pateRegListArry[indx]].size)); 

          }


          regList.push_back(dp96RegList);     //load dpin 96 Regs to regList
          break;


       case DP96_BASE_REGS:                          

          /********************************************************************
           * DPin96 REGISTER DEFINITIONS//adr_type          adr                      name          care_mask
         *                                                                           "            "
           *******************************************************************/
         for ( indx = 0;
               indx <
                 (sizeof(dp96BaseRegListArry)/sizeof(dp96BaseRegListArry[0]));
               indx++) {  
            dp96RegList.push_back( RegisterDescriptor ( 
                                     datamap[dp96BaseRegListArry[indx]].name,
                                     datamap[dp96BaseRegListArry[indx]].address,
                                     datamap[dp96BaseRegListArry[indx]].mask,
                                     datamap[dp96BaseRegListArry[indx]].size)); 
        //32_to_64 porting
	    if ( (intptr_t)R_VMC_CLC_PTR == dp96BaseRegListArry[indx] ) {
		if ( p_srv->getVMemDepth() == CSCCardImpBase::VM_16M ) {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_mask = 0xFFFFFF;
		} else {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_mask = 0x1FFFFFF;
		}
	    }
        //32_to_64 porting
	    if ( (intptr_t)R_BI_TRG_RATE == dp96BaseRegListArry[indx] ) {
		if ( p_srv->getVMemDepth() == CSCCardImpBase::VM_16M ) {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_defaultValue = 0;
		} else {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_defaultValue = 9;
		}
	    }
        //32_to_64 porting
	    if ( (intptr_t)R_IC_SF_BRD_LOOP_EN == dp96BaseRegListArry[indx] ) {
		CSCFPGAVersion minVersion ( "IC", 3, 4, 9);
		if ( icVersion < minVersion ) {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_mask = 0x1;
		} else {
		    dp96RegList[ dp96RegList.size ( ) - 1 ].m_mask = 0x31;
		}
	    }
         }
   

         regList.push_back(dp96RegList);//load dpin 96 Regs to regList
         break;

     default:
          break;

     }//switch

   return regList;

}






