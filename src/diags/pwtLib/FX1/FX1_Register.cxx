// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: vx6Register.cxx
// Created: Jan 07, 2004
// Description: This vx6Register.cxx contains all member functions for defined class
//              in $ms/include/VX6/vx6Register.hxx
// History:
//
//
//#########################################################################################//

#include "vx6Register.hxx"
#include "diagFindFile.hxx"
#include "evIterator.hxx"			// pg iterator

using namespace DCV;
extern int UTL_GetFirstHsioResource();
extern int UTL_GetLastHsioResource();

inline int32 pinNoToChan (int32 pin) { return (pin<512 ? pin % 16 : pin %16 + 16); };
inline int32 HSIOpinNoToChan (int32 inst) {// Given an HSIO instance#, returns a channel number from 1~32
	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(inst, slot, dPin);
  return(dPin+1); // one based
};

inline int32 HSIOpinNoToSlot (int32 inst) {
	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(inst, slot, dPin);
   return(slot);
};
//========================================================================================//
//            Local declaration to avoid duplicate
//========================================================================================//

   int32 BoardIds[] = {FIRST_REG, FIRST_REG};// There will be no more board ID

const char* Boards[] = {"TMBDFX", "FACFX","PECFX","PECFXHV","PECHS","PECHD","TMUFX","HSIO"};// There will be no more board ID

   int32 DoubleReg[] = {FIRST_REG, FIRST_REG};
   int32 IgnoreWriteProtect[] = {_IGDAT4, _IGDAT16};

int32 SkipTestReg[] = {SETUP, SETUPCTA, SETUPCTB, SETUPCTC, SETUPCTD, _FCSEGID,
                       PEPPMUFIOE, PEPPMUFIOD, PEPPMUFIOC,                // Not available yet
                       PEPPMUFIOB, PEPPMUFIGE, PEPPMUFIGD,                // Not available yet
                       PMUMAXGA, PMUMAXGC, PMUMAXGB, PMUMAXGD, PMUMAXGE,  // Not available yet
                       PMUMINGA, PMUMINGB, PMUMINGC, PMUMINGD, PMUMINGE,  // Not available yet
                       PMUMAXOA, PMUMAXOB, PMUMAXOC, PMUMAXOD, PMUMAXOE,  // Not available yet
                       PMUMINOA, PMUMINOB, PMUMINOC, PMUMINOD, PMUMINOE,  // Not available yet
                       PEPPMUFIGC, PEPPMUFIGB, LVLCTL, ADCBCR,                        // Not available yet
                       TTMODE, TSSMODE, _TSSMODE4, _TSSMODE16,GTGMODE,GFAFMTMD,GMSFMM,GPMDP, _FCTSSMOD1, PEBIBBMD,GSETUP,
                       PCHTMPCMD, PCHTMPCON, PCTTMPCON,                      // The last two are temp and patgen config.
                       _TMSEGEN, _FCSEGEN, _PESEGN16,_REGSEGN16,_REGSEGID,_DCMPSTS4, _DCMPSTS16, APFDAT,
                       DPCMP, PPBUG, _FCDEBUG_1, TGMODE, TGMODECTA, TGMODECTB, TGMODECTC, TGMODECTD,_WFCPSYNC16,
                       _TMRESET, _TMCLKSEL, TMMUXSEL, _RESET16, _RCRESET, PEPWRCNTL, XSEGF, PELVDIAGD, PELVDIAGC,_FCDEBUG_2, DCLCALRF,PEDIAGD, PEDIAGA, PEDIAG2A,PEDIAG2D,
                       TESTBRST, TESTCNT, TESTLED,                           // Huge address burst bus testing registers
                       _IGTSMD4,  _IGTSMD16, _FCIGTSMD,                      // Need to run doit to be able to get the flag bit set
                       FMSCAN,                                               // Data field cannot read back correctly.
                       _PSTT4,                                               // Interfere with FAPFM
                       _PSTT16,                                              // Interfere with FAPFM
                       _PSTREV4,                                             // PIPELINE OFFSET and 32 pins mode for HS and HD
                       _PSTREV16,                                            // PIPELINE OFFSET
                       CPUBLKSIZ,                                            // Block transfer length
                       REGVIRTADD,                                           // Virtual slot mapping
                       ADCCCR,ADCDAT,TMUSEL,DCLTMPEN,                        // Option FPGA.
                       GPEDVH,GPEDVL,GPEVTRM,GPECVH,                         // Option FPGA. These registers are defined based on the normal reg.
                       GPECVL,GPETCH,GPETCL,GPEISRC,GPEISNK,                 // Option FPGA. Even though it is read only register.
                       GPEVREF,GPEPPMUFV,GPEPPMUFI,GPEPPCH,                  // Option FPGA.
                       GPEPPCL,GPMUMAX,GPMUMIN,GPERLY,GDCLCR,                // Option FPGA.
                       GPEVREFH,GPEVREFL,GPEHVTRM,GDCLCR2,                   // Option FPGA.
                       GPPMUCR,GPEPMEM,PCTTMPCMD, DSB_REG,                   // Option FPGA.
                       REGCNTEND,                                            // For diagnostics only.
                       _TMSEGID,                                             // A read from this register will made the hugh bus and big bus not in sync.
                       TMBUSENB,                                             // FACBFX bus access
                       FCLTDATA, FCLTADDR,                                   // FACBFX pec slot map for fail collect
                       VXAMSU, _VXAMSU16,
                       DCSCNMTCH, DCSCNEN,
                       _DIALGA16, _DIALGA4, _DIALGB16, _DIALGB4, _DIALGC16, _DIALGC4,
                       _DIALGD16, _DIALGD4, _DIALGE4, _DIALGF4, _DIALMA16, _DIALMA4,
                       _DIALMB16, _DIALMB4, _DIALMC16, _DIALMC4, _DIALMD16, _DIALMD4,
                       _DIALME4, _DIALMF4, _DIALRA16, _DIALRA4, _DIALRB16, _DIALRB4,
                       _DIALRC16, _DIALRC4, _DIALRD16, _DIALRD4, _DIALRE4, _DIALRF4, PEDIAG2A, PEDIAG2D,
                       DCLCALRF,                                              // written to zero will cause havoc to HV card
                       CDIVCNTL,                                              // Referent clock selection
                       TMRCHADIAG, TMRCHBDIAG,                                 // Read back data is DCL status not previous data written to the reg
					   CAPRSYNC, CAPRSYNCM, CAPRCNL, CAPRCHMSK,
					   SCGWDDAT, SCSTAT, SCGWDPTR, SCWSPTR, SCWSDAT, SCNUMPTR, SCNUMDAT,
					   JTAG_CTL, JTAG_DAT};


   int32 Baseline6Reg[] = {FIRST_REG, FIRST_REG};

   struct reg_and_name RevReg[] = {{"REGREV", REGREV},
                                   {"PEREV", PEREV},
                                  };
   int32 NotHspecReg[] = {_IGINS4, _IGINS16};
   int32 NotHvpecReg[] = {_IGINST4, _IGINST16};
   int32 NotHdpecReg[] = {_IGINS4, _IGINS16, TGR3, TGR4, TGR34EV};
   int32 NotFxpecReg[] = {_IGINST4, _IGINST16};

   int32 NotHsioReg[] = {
      /*BIB Registers to skip*/
	   BCALRLYCTL,BDUTRLYCTL,BCHCTL,BCHSEL,CBALL,
      BPMUMON,BPMURESET,BPMUID, BPMUDRVCFG,BPMUIRANGE,BPMUCFG,BPMUCHDIAG,BPMUVRANGE,
	   BPMUFSCOMP,BPMUPWRDN,BPMUMD,BPMUADC,BPMUVCHCR,BPEST,BPMUICLCR,BPMUVCHCR,
	   BADCMDATA,BPMUVFCR,BFAULT,BPEINH,BCALMD,BPESWINGIX,BDDSDAT0,BDDSDAT1,
	   BDDSINST,BPMUICLCR,BPMUVCLCR,BPMUIFCR,BPMUICHCR,BLVLINHH,BLVLINHL,
	   BDRHCAL,BDCRHCAL,BVSFTPCAL,BVSFTNCAL,BVCTRMCAL,BDRSCAL,BPMUDRVEN,
	   BSWMODE,/*this register only exists on BIBB firmware 4.06 and later. X series cards don't have this firmware.*/

      /*SD Registers to skip*/
	   SFPGAREV,SLNCHCTL,STXLNCHST,SRXLNCHST,SDONEST,SLVDSIDLY,SDCMST,SDCMCSR,STXSOIX,STXSODA,SRXSOIX,
      SRXSODA,STXSLDA,SRXSLDA,STXSPDA,SRXSPDA,STXSADA,
	   STXDSRCDA,SRXSADA,STXBRD,SRXBRD,SPLOGDA0,SPLOGDA1,SPLOGDA2,
      SDLOGDA0,SDLOGDA1,SDLOGDA2,SDLOGDA3,SDLOGDA4,SERRORST,SFLCOUNT,SFIRSTFL0,SFIRSTFL1,SJITTERDA,
      SEMFLST,SEMFLCDA,SSDRDA,S10PN10PDA,S10P10PNDA,SSBCNT,SLVDSIDA,
	   CDRLOCKMSK,SRESET,SLVLCTRL,LORXCSR,SSDRAMIDLY,SSDRCSR,STRACKCTL,STRIGCTRL,
	   STXDPCTL,SRXDPCTL,STRANSCNT,/*these registers have bit fields that can only be tested with sd firmware 4.18 and later. X series cards don't have this firmware.*/
	   SEMCTL,/*this register has bit fields that can only be tested with sd firmware 5.00 and later. X series cards don't have this firmware.*/

      /*LODI Registers to skip*/
      LOID,LOOVCSR,LORST,

      /*Lapis Registers to skip*/
	   IDLO,IDHI,PROTOCLLO,PROTOCLHI,MDLO,MDHI,CMNPICTL,SDVCAL,SDRCAL,LVDS1RCAL,LVDS2RCAL,LNSEL,
	   LNCTRL1,LNPWRMGMT,LNSDBIST,LNCDMBIST,LNPICTRL0,LNPICTRL1,LNPICTRL2,LNPICTRL3,POWERMGMT
   };

   int32 VXBUFregister[4][20];

   int32 NoBUFArray[4];

   int32 FormatTwoReg[] = { FADPST, FALOGP, TGMODE };

   struct boardInfo BIdandBds[] = { // There will be no more board ID
                                   {FIRST_REG, FIRST_REG}
                                  };

   int BIdandBdsSize = { sizeof(BIdandBds) / sizeof(BIdandBds[0]) };

   struct dcv_PointerStruct PointerArray[] = {
                                   { LGPTR,       _DLOGU0     , 0x0, TRUE },
                                   { LGPTR,       _DLOGU0_16  , 0x0, TRUE },
                                   { LGPTR,       _DLOGU1     , 0x0, TRUE },
                                   { LGPTR,       _DLOGU1_16  , 0x0, TRUE },
                                   { LGPTR,       _DLOGU2     , 0x0, TRUE },
                                   { LGPTR,       _DLOGU2_16  , 0x0, TRUE },
                                   { LGPTR,       _DLOGU3     , 0x0, TRUE },
                                   { LGPTR,       _DLOGU3_16  , 0x0, TRUE },
                                   { _CPMPTR16,   _DPACM16    , 0x0, TRUE },
                                   { _DPASTR16,   _DPAIM016   , 0x0, TRUE },
                                   { _DPASTR16,   _DPAIM116   , 0x0, TRUE },
                                   { _DPASTR16,   _SQCN16     , 0x0, TRUE },
                                   { _DPASTR4,    _SQCN4      , 0x0, TRUE },
                                   { _DPASTR16,   _SQSA16     , 0x0, TRUE },
                                   { _DPASTR4,    _SQSA4      , 0x0, TRUE },
                                   { _DPASTR16,   _SQSO16     , 0x0, TRUE },
                                   { _DPASTR4,    _SQSO4      , 0x0, TRUE },
                                   { _DPASTR16,   _TSDLTSA16  , 0x0, TRUE },
                                   { _DPASTR16,   DPREC       , 0x0, TRUE },
                                   { _IGSTKP16,   _IGSTK16    , 0x0, TRUE },
                                   { _IGSTKP4,    _IGSTK4     , 0x0, TRUE },
                                   { _IGSTART16,  _IGDAT16    , 0x0, TRUE },
                                   { _IGSTART4,   _IGDAT4     , 0x0, TRUE },
                                   { _IGSTART16,  _IGINS16    , 0x0, TRUE },
                                   { _IGSTART4,   _IGINS4     , 0x0, TRUE },
                                   { _DPASTR4,    FADPM       , 0x0, TRUE },
                                   { FACPMA,      FACPM       , 0x0, TRUE },    //FACPMA is CPMPTR_D2
                                   { _CPMPTR16,   _TSCLTSA16  , 0x0, TRUE },
                                   { _TSPLTSA16,  _TSPER16    , 0x0, TRUE },
                                   { _TSPLTSA4,   _TSPER4     , 0x0, TRUE },
                                   { _TSPLTSA4,   FASCPER     , 0x0, TRUE },
                                   { FATSPTR,     FATG1       , 0x80, TRUE },
                                   { FATSPTR,     FATG2       , 0x80, TRUE },
                                   { FATSPTR,     FATG12EV    , 0x80, TRUE },
                                   { FATSPTR,     FATG3       , 0x80, TRUE },
                                   { FATSPTR,     FATG4       , 0x80, TRUE },
                                   { FATSPTR,     FATG34EV    , 0x80, TRUE },
                                   { FATSPTR,     TGD1        , 0x80, TRUE },
                                   { FATSPTR,     TGD12EV     , 0x80, TRUE },
                                   { TSPTRCTA,    TGD12EVCTA  , 0x80, TRUE },
                                   { TSPTRCTB,    TGD12EVCTB  , 0x80, TRUE },
                                   { TSPTRCTC,    TGD12EVCTC  , 0x80, TRUE },
                                   { TSPTRCTD,    TGD12EVCTD  , 0x80, TRUE },
                                   { TSPTRCTA,    TGD1CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGD1CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGD1CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGD1CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGD2        , 0x80, TRUE },
                                   { TSPTRCTA,    TGD2CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGD2CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGD2CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGD2CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGD3        , 0x80, TRUE },
                                   { FATSPTR,     TGD34EV     , 0x80, TRUE },
                                   { TSPTRCTA,    TGD34EVCTA  , 0x80, TRUE },
                                   { TSPTRCTB,    TGD34EVCTB  , 0x80, TRUE },
                                   { TSPTRCTC,    TGD34EVCTC  , 0x80, TRUE },
                                   { TSPTRCTD,    TGD34EVCTD  , 0x80, TRUE },
                                   { TSPTRCTA,    TGD3CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGD3CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGD3CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGD3CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGD4        , 0x80, TRUE },
                                   { TSPTRCTA,    TGD4CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGD4CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGD4CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGD4CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGR1        , 0x80, TRUE },
                                   { FATSPTR,     TGR12EV     , 0x80, TRUE },
                                   { TSPTRCTA,    TGR12EVCTA  , 0x80, TRUE },
                                   { TSPTRCTB,    TGR12EVCTB  , 0x80, TRUE },
                                   { TSPTRCTC,    TGR12EVCTC  , 0x80, TRUE },
                                   { TSPTRCTD,    TGR12EVCTD  , 0x80, TRUE },
                                   { TSPTRCTA,    TGR1CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGR1CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGR1CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGR1CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGR2        , 0x80, TRUE },
                                   { TSPTRCTA,    TGR2CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGR2CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGR2CTC     , 0x0,  TRUE },
                                   { TSPTRCTD,    TGR2CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGR3        , 0x80, TRUE },
                                   { FATSPTR,     TGR34EV     , 0x80, TRUE },
                                   { TSPTRCTA,    TGR34EVCTA  , 0x80, TRUE },
                                   { TSPTRCTB,    TGR34EVCTB  , 0x80, TRUE },
                                   { TSPTRCTC,    TGR34EVCTC  , 0x80, TRUE },
                                   { TSPTRCTD,    TGR34EVCTD  , 0x80, TRUE },
                                   { TSPTRCTA,    TGR3CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGR3CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGR3CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGR3CTD     , 0x80, TRUE },
                                   { FATSPTR,     TGR4        , 0x80, TRUE },
                                   { TSPTRCTA,    TGR4CTA     , 0x80, TRUE },
                                   { TSPTRCTB,    TGR4CTB     , 0x80, TRUE },
                                   { TSPTRCTC,    TGR4CTC     , 0x80, TRUE },
                                   { TSPTRCTD,    TGR4CTD     , 0x80, TRUE },
                                   { REGADDR,     REGDATA     , 0x0,  FALSE },
                                   { REGADDR,     REGDATA32   , 0x0,  FALSE },
                                   { CAPADDR,     CAPDATA     , 0x0,  FALSE },
                                   { CAPHCNL,     CAPHPDS     , 0x8000000, TRUE }
                                  };

  int PointerArraySize = { sizeof(PointerArray) / sizeof(PointerArray[0]) };

  int32 DACRWRegisters[] = { PEVREF, PEDVH, PEDVL, PECVH, PECVL, PETCH,
                             PETCL, PEISRC, PEISNK, PEPPCH, PEPPCL, /*PEPPMU,*/
                             TGD1, TGD2, TGD3, TGD4, TGR1, TGR2, TGR3, TGR4, TGD12EV, TGD34EV, TGR12EV, TGR34EV, FACPM, MKMASK,   // To handle HD upper 32 pins none allpinwrite hw bug
                             VXTSMAP                                                                                            // To handle HD upper 32 pins none allpinwrite hw bug
                           };
  int Max_hs_pins = 512;// hardcoded for now to prevent testing above 512

  int RWRegArraySize = { sizeof(DACRWRegisters) / sizeof(DACRWRegisters[0]) };

const int  Pins_Per_Hsio = 32;	/* Number of max pins per board for HSIO */
const int Local_Evr_Digital_Hsio = 0x401;	/*TODO: use the enum from /vobs/src/include/tr_reg_bit_values.h */

//================================================================================================
//          Local functions
//================================================================================================

static const char* getString( const char* name)
{
   int i;
   for ( i = 0; i < sizeof(Boards) / sizeof(Boards[0]); i++ )
   {
      switch (i){
         case 0:
         case 1:
         case 2:
         case 6:
         if (!strcmp(Boards[i],name))
            break;
         case 3:
         case 4:
         case 5:
         if (!strcmp(Boards[i],name))
            return Boards[2];
         default:
            break;
      }
   }
   return name;

}

static int GetTmbdFxSlot(int32 boardnum)
{
   switch(boardnum)
   {
      case 0: return(17);
      case 1: return(49);
      case 2: return(81);
      case 3: return(113);
   }
   return -1;
}

//================================================================================================
//          Main function to setup dcv_VX6RegisterTest
//
// This object will test all the registers from the base class register array dcv_AllRegInfo.
//================================================================================================

void runRegisterTest(vx6RegisterContext& VX6reg){

    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    assert(regTest.dcv_ConfigInfo[0].InstalledBoards < MAX_DIGITAL_BOARD);

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestReg();
    }

    regTest.RegistersReset();
}

void runTestSingleReg(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();
    assert(regTest.dcv_ConfigInfo[0].InstalledBoards < MAX_DIGITAL_BOARD);
    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestSingleReg();
    }

    regTest.RegistersReset();
}

void runTestCrossTalkOnBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestCrossTalkOnBoard();
    }

    regTest.RegistersReset();

}

void runTestSingleRegCrossTalkOnBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestSingleRegCrossTalkOnBoard();
    }

    regTest.RegistersReset();
}

void runTestCrossTalkOneBoardType(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestCrossTalkOneBoardType();
    }

    regTest.RegistersReset();
}

void runTestSingleRegCrossTalkOneBoardType(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestSingleRegCrossTalkOneBoardType();
    }

    regTest.RegistersReset();
}

void runTestCrossTalkWithThisBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestCrossTalkWithThisBoard();
    }

    regTest.RegistersReset();
}

void runTestCrossTalkWithAllBoards(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg);

    regTest.SetupExecute();

    for (regTest.bd = 0; regTest.bd < regTest.dcv_ConfigInfo[0].InstalledBoards; regTest.bd++)
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) { regTest.RegistersReset();return;}

       regTest.GetTestedReg();

       regTest.TestCrossTalkWithAllBoards();
    }

    regTest.RegistersReset();
}

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------

dcv_VX6RegisterTest::dcv_VX6RegisterTest(vx6RegisterContext& VX6reg):
   ctx(VX6reg),
   col(ctx.col),
   simulateMode(ctx.simulateMode),
   NumberOfFails(ctx.NumberOfFails[col]),
   NumberOfTests(ctx.NumberOfTests[col]),
   pinInfo(ctx.pinInfo),
   genericEnum( ctx.genericEnum[col]),
   genericInt( ctx.genericInt[col]),
   WriteData(0),
   BitShift(0),
   BitOr(0),
   TestRegister(ctx.TestRegister),
   DebugMode(ctx.DebugMode),
   Loop(ctx.Loop),
   BoardId(ctx.BoardId),
   BoardRev(ctx.BoardRev[col]),
   WriteOrRead(ctx.WriteOrRead),
   NotUseSkipList(ctx.NotUseSkipList),
   CrossTalkBoardId(ctx.CrossTalkBoardId),
   MemLogger(ctx.MemLogger)
   {
   removeQuotes(ctx.BoardName[col], Board);
   removeQuotes(ctx.CrossTalkBoardName[col], CrossTalkBoard);
   dcv_AllRegInfo = new RegStruct[VX6_MAX_NUMBER_REGISTER];
   dcv_ConfigInfo = new RegConfigStruct[MAX_DIGITAL_BOARD];
 }

void dcv_VX6RegisterTest::SetupExecute()
{
   breakOnFail = BreakOnFail::create();
   breakInTest = BreakInTest::create();

   MemLogger.set(HexFormat);
   tr_write_int(CBALL, ~0, 0x0000000A, 0); //turn off auto-increment
   // Initialize dcv_ConfigInfo array
   for (int j = 0; j < MAX_DIGITAL_BOARD; j++)
   {
      strcpy(dcv_ConfigInfo[j].Board , "TLBD");
      dcv_ConfigInfo[j].BoardMaxItem = 0;
      dcv_ConfigInfo[j].InstalledBoards = 0;
      dcv_ConfigInfo[j].TestedRegs = 0;
      dcv_ConfigInfo[j].Inst = 0;
      dcv_ConfigInfo[j].Fxpec = 0;
      dcv_ConfigInfo[j].BdRev = 0;
      dcv_ConfigInfo[j].Tpa = (ev_tpa_num)(0x1);
   }

   if (!strcmp(Board,"HSIO"))
     GetInstalledBoardsHSIO();
   else
     GetInstalledBoards();
   FillVXBUFregisterArray();

}

//-------------------------------------------------------
// Check for existing HSIO board from the Pgid
//-------------------------------------------------------
void dcv_VX6RegisterTest::GetInstalledBoardsHSIO()
{
   int Index = 0;
   int format = 0;
   int prevSlot=-1;
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

   EV_Pgid currPin;
   evPinIterator pinInfo_Iter((EV_Pgid)pinInfo.pinGroup);
  pinInfo_Iter.Start();
  // loop on all boards selected.
   for (currPin = pinInfo_Iter.Next(); !pinInfo_Iter.Done(); currPin = pinInfo_Iter.Next())   {
     int32 instance = currPin.GetTCResource(1);
     int slot, dPin;
     utl->GetSlotAndChannel(instance, slot, dPin);

     int32 slotInst= slot;
     // we need to loop once per slot.
     if (prevSlot == slotInst)
       continue; // continue to the next instance
     else
       prevSlot = slotInst; // save the current slot.

     format = Pins_Per_Hsio;
     strcpy(dcv_ConfigInfo[Index].Board, "HSIO");
     dcv_ConfigInfo[Index].Fxpec = Local_Evr_Digital_Hsio;
     dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
     dcv_ConfigInfo[Index].Inst = instance; // Save the instance for this slot
     dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, BREVHS,~(instance) ,0) & 0xFF;  //BdRev
     dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, SFPGAREV,~(instance) ,0) & 0xFF;  //BdRev
     dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(TPA_0);
   }
   int tempIndex = 0;
   assert(Index < MAX_DIGITAL_BOARD);
   for (tempIndex = 0; tempIndex < Index; tempIndex++)
     dcv_ConfigInfo[tempIndex].InstalledBoards = Index;
}

//-------------------------------------------------------
// Check for existing board type
//-------------------------------------------------------

void dcv_VX6RegisterTest::GetInstalledBoards()
{
   int Index = 0;
   int format = 0;
   //int Count = 0;
   int digitaltype = 974;
   bool pecFound = false;

   for (int index = 0 ; index < MAX_BOARDS_PER_SYS; index++)
   {
      switch(ev_ts->UserConfigBds[index].bd_type){
         case EVb_TMBDFX:
         case EVb_TMBDFX_TMBD2_REFCLK:
         case EVb_TMBDFX_TMBD3_TMP_REFCLK:
         case EVb_TMBDFX_TMBD3:
         case EVb_TMBDFX_TMBD3_REFCLK:
         case EVb_TMBDFX_TMBD3_TMP:
         case EVb_TMBDFX_RIDR1:
         case EVb_TMBDFX_RIDR3:
            if ( (ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"TMBDFX")))
            {
               format = 128;
               strcpy(dcv_ConfigInfo[Index].Board, "TMBDFX");
               dcv_ConfigInfo[Index].Fxpec = ((ev_ts->UserConfigBds[index].prefix == digitaltype) &&
                                              ((ev_ts->UserConfigBds[index].base == 1108) ||
                                               (ev_ts->UserConfigBds[index].base == 1110))) ?
                                                EVr_DIGITAL_TMBDSYN : EVr_DIGITAL_ALL;  //All board types
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, TMREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, TMREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_TMBDFX_TMBD2_TMU:
         case EVb_TMBDFX_TMBD2_TMU_REFCLK:
         case EVb_TMBDFX_RIDR2:
	 case EVb_TMBDFX_RIDR5:
            if ( (ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"TMBDFX")))
            {
               format = 128;
               strcpy(dcv_ConfigInfo[Index].Board, "TMBDFX");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_ALL;  //All board types
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, TMREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, TMREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            else if ( (ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"TMUFX")))
            {
               format = 128;
               strcpy(dcv_ConfigInfo[Index].Board, "TMUFX");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_ALL;  //All board types
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, TUREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, TUREV,~(dcv_ConfigInfo[Index].Inst*128) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_FACFX:
	     if (!strcmp(Board,"FACFX") && pecFound)
//	     if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"FACFX")))
            {
               format = MAX_TESTER_PINS;
               strcpy(dcv_ConfigInfo[Index].Board, "FACFX");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_ALL;  //All board types
               dcv_ConfigInfo[Index].BdRev = ev_ts->UserConfigBds[index].rev;  //BdRev
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, _FCREV,~(dcv_ConfigInfo[Index].Inst*0) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, _FCREV,~(dcv_ConfigInfo[Index].Inst*0) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_PECFX:
            if (ev_ts->UserConfigBds[index].status  == INSTALLED)
                pecFound = true;
            if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"PECFX")))
            {
               format = PINS_PER_PE;
               strcpy(dcv_ConfigInfo[Index].Board, "PECFX");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_FX1;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, REGREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, PEREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_PECFXHV:
            if (ev_ts->UserConfigBds[index].status  == INSTALLED)
                pecFound = true;
            if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"PECFXHV")))
            {
               format = PINS_PER_PE;
               strcpy(dcv_ConfigInfo[Index].Board, "PECFXHV");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_HV;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, REGREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, PEREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_PECHS:
            if (ev_ts->UserConfigBds[index].status  == INSTALLED)
                pecFound = true;
            if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"PECHS")))
            {
               format = PINS_PER_PE;
               strcpy(dcv_ConfigInfo[Index].Board, "PECHS");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_HS;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, REGREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, PEREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         case EVb_PECFX2:
            if (ev_ts->UserConfigBds[index].status  == INSTALLED)
                pecFound = true;
            if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"PECHD")))
            {
               /*Count = 5;*/ format = PINS_PER_PE;
               strcpy(dcv_ConfigInfo[Index].Board, "PECHD");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_HD;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, REGREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, PEREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
               // for the upper 16 pin on HD board
               strcpy(dcv_ConfigInfo[Index].Board, "PECHD");
               dcv_ConfigInfo[Index].Fxpec = EVr_DIGITAL_HD;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance + 32;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, REGREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, PEREV,~(dcv_ConfigInfo[Index].Inst*PINS_PER_PE) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
	    break;
         case EVb_HSIO:
           if ((ev_ts->UserConfigBds[index].status  == INSTALLED) && (!strcmp(Board,"HSIO")))
            {
               format = Pins_Per_Hsio;
               strcpy(dcv_ConfigInfo[Index].Board, "HSIO");
               dcv_ConfigInfo[Index].Fxpec = Local_Evr_Digital_Hsio;
               dcv_ConfigInfo[Index].BoardMaxItem = MAX_TESTER_PINS/format;
               dcv_ConfigInfo[Index].Inst = ev_ts->UserConfigBds[index].instance;
               dcv_ConfigInfo[Index].BdRev = tr_read_int( TPA_0, BREVHS,~(dcv_ConfigInfo[Index].Inst) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index].PeRev = tr_read_int( TPA_0, SFPGAREV,~(dcv_ConfigInfo[Index].Inst) ,0) & 0xFF;  //BdRev
               dcv_ConfigInfo[Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[index].tpa ));
            }
            break;
         default:
            break;
      }
   }
   int tempIndex = 0;
   assert(Index < MAX_DIGITAL_BOARD);
   for (tempIndex = 0; tempIndex < Index; tempIndex++)
      dcv_ConfigInfo[tempIndex].InstalledBoards = Index;
}

//-------------------------------------------------------
// Determining number of registers to be tested as well as to calculate write and read data
//-------------------------------------------------------

void dcv_VX6RegisterTest::GetTestedReg()
{
   int Index = 0;
   int Count = 0;
   dcv_SizeTestArray = 0;
   int max_pins = 0;

   Index = 0;
   for ( Count = 0; Count < DiagInfoSize ; Count++ )
   {
      assert(Index < VX6_MAX_NUMBER_REGISTER);
      if ( (!strcmp(getString(dcv_ConfigInfo[bd].Board), DiagInfo[Count].board)) && //scan for registes on board
           (((dcv_ConfigInfo[bd].Fxpec)&(DiagInfo[Count].digital_specific)) != 0) && //remove not suited for board type registers
           ((DiagInfo[Count].base & 0xFF000000) != 0xD2000000) && //remove psuedo registers
           (DiagInfo[Count].write_mask & DiagInfo[Count].read_mask) && //remove read or write only registers
           (!NotTestReg((int32)(reg_names)DiagInfo[Count].index)) && //remove exception registers
           (!NotRevReg(DiagInfo[Count].regname, DiagInfo[Count].regfpga_min, dcv_ConfigInfo[bd].BdRev, dcv_ConfigInfo[bd].PeRev)) && //remove registers from test list for not-up-to-rev boards
           (!NotTestRegBdType((int32)(reg_names)DiagInfo[Count].index, dcv_ConfigInfo[bd].Fxpec )) ) //remove exception registers per specific board type
      {
		  if ((!strcmp(Board,"HSIO")))
			 max_pins = Pins_Per_Hsio;
         if ((!strcmp(Board,"TMBDFX")) ||
             (!strcmp(Board,"TMUFX")))
            max_pins = 128;
         if(!strcmp(Board,"FACFX"))
            max_pins = MAX_TESTER_PINS;
         if ((!strcmp(Board,"PECFX"))  ||
             (!strcmp(Board,"PECFXHV"))||
             (!strcmp(Board,"PECHS"))  ||
             (!strcmp(Board,"PECHD")))
            max_pins = PINS_PER_PE;
         //filtering out testable regs and stuff them into the RegInfo array
         dcv_AllRegInfo[Index].RegName = (int32)((reg_names)DiagInfo[Count].index);

         if ((!strcmp(Board,"TMBDFX")) ||
             (!strcmp(Board,"TMUFX"))  ||
             (!strcmp(Board,"FACFX"))  ||
             (!strcmp(Board,"PECFX"))  ||
             (!strcmp(Board,"PECFXHV"))||
             (!strcmp(Board,"PECHS"))  ||
             (!strcmp(Board,"PECHD"))  ||
             (!strcmp(Board,"HSIO")))
         {
            if(FormatTwo( dcv_AllRegInfo[Index].RegName )) //rdbu does not support format two registers
            {
               dcv_AllRegInfo[Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : max_pins);
               dcv_AllRegInfo[Index].RegMaxItem   = (max_pins/dcv_AllRegInfo[Index].RegFormat) / 2;
            }
            else
            {
               if(dcv_AllRegInfo[Index].RegName == _FCSEGID)
                  dcv_AllRegInfo[Index].RegFormat    = 512;
               else if(dcv_AllRegInfo[Index].RegName == _TMSEGID)
                  dcv_AllRegInfo[Index].RegFormat    = 128;
               else
                  dcv_AllRegInfo[Index].RegFormat = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : max_pins);

               dcv_AllRegInfo[Index].RegMaxItem   = (max_pins/dcv_AllRegInfo[Index].RegFormat);
            }

            if(DoubleRegisters( dcv_AllRegInfo[Index].RegName )) //FPGA's A & B
               {
                  dcv_AllRegInfo[Index].DoubleCount   = 2;
               }
            else
               {
                  dcv_AllRegInfo[Index].DoubleCount   = 1;
               }

            dcv_AllRegInfo[Index].FormatRatio  = dcv_AllRegInfo[Index].RegMaxItem;

            if (IgnoreTheWriteProtect( dcv_AllRegInfo[Index].RegName ))
            {
               dcv_AllRegInfo[Index].WriteProtect = 0;
            }
            else
            {
               dcv_AllRegInfo[Index].WriteProtect = (DiagInfo[Count].specific_wr_protect_bits);
            }

            if (dcv_AllRegInfo[Index].RegName == FADPM) //Hacking
            {
               dcv_AllRegInfo[Index].WriteMask    =  DiagInfo[Count].write_mask_all_digital;
               dcv_AllRegInfo[Index++].ReadMask   = (DiagInfo[Count].read_mask_all_digital & DiagInfo[Count].write_mask_all_digital);
            }
            else
            {
				if ((!strcmp(Board,"HSIO")) && simulateMode){//hack because in simulation the following registers has only 1k size
					if ((dcv_AllRegInfo[Index].RegName == STXBRIX)||(dcv_AllRegInfo[Index].RegName == SRXBRIX)||
						(dcv_AllRegInfo[Index].RegName == SSDRIX)){
						dcv_AllRegInfo[Index].WriteMask    = 0x3ff;
						dcv_AllRegInfo[Index++].ReadMask   = 0x3ff;
					}
					else{

						dcv_AllRegInfo[Index].WriteMask    = DiagInfo[Count].write_mask_specific_digital;
						dcv_AllRegInfo[Index++].ReadMask   = (DiagInfo[Count].read_mask_specific_digital & DiagInfo[Count].write_mask_specific_digital);
					}
				}
				else{

					dcv_AllRegInfo[Index].WriteMask    = DiagInfo[Count].write_mask_specific_digital;
					dcv_AllRegInfo[Index++].ReadMask   = (DiagInfo[Count].read_mask_specific_digital & DiagInfo[Count].write_mask_specific_digital);
				}
            }
         }

         else
         {
            dcv_AllRegInfo[Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : max_pins);
            dcv_AllRegInfo[Index].RegMaxItem   = (max_pins/dcv_AllRegInfo[Index].RegFormat);
            dcv_AllRegInfo[Index].DoubleCount  = 1;
            dcv_AllRegInfo[Index].FormatRatio  = dcv_AllRegInfo[Index].RegMaxItem;
            dcv_AllRegInfo[Index].WriteProtect = (DiagInfo[Count].specific_wr_protect_bits);
            if (dcv_AllRegInfo[Index].RegName == FADPM) // unless HS is in 32 pins mode
            {
               dcv_AllRegInfo[Index].WriteMask    =  DiagInfo[Count].write_mask_all_digital;
               dcv_AllRegInfo[Index++].ReadMask   = (DiagInfo[Count].read_mask_all_digital & DiagInfo[Count].write_mask_all_digital);
            }
            else
            {
				dcv_AllRegInfo[Index].WriteMask    =  DiagInfo[Count].write_mask_specific_digital;
				dcv_AllRegInfo[Index++].ReadMask   = (DiagInfo[Count].read_mask_specific_digital & DiagInfo[Count].write_mask_specific_digital);
            }
         }
      }

   }
   dcv_ConfigInfo[bd].TestedRegs = Index;
}


//-------------------------------------------------------
// Filtering out not testable registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::NotTestReg(int32 Reg)
{
   int Count;
   if (NotUseSkipList)
      return FALSE;
   else
   {
      for ( Count = 0; Count < sizeof(SkipTestReg)/sizeof(SkipTestReg[0]) ; Count++ )
      {
         if ( Reg == SkipTestReg[Count] )
         {
            return TRUE;
         }	// end if ...
      }

      return FALSE;
   }
}
//-------------------------------------------------------
// Filtering out not testable registers per board type
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::NotTestRegBdType(int32 Reg, int type)
{
   int Count;
   switch(type){
      case EVr_DIGITAL_FX1:
         for ( Count = 0; Count < sizeof(NotFxpecReg)/sizeof(NotFxpecReg[0]) ; Count++ )
         {
            if ( Reg == NotFxpecReg[Count] )
            {
               return TRUE;
            }	// end if ...
         }
         break;
      case EVr_DIGITAL_HV:
         for ( Count = 0; Count < sizeof(NotHvpecReg)/sizeof(NotHvpecReg[0]) ; Count++ )
         {
            if ( Reg == NotHvpecReg[Count] )
            {
               return TRUE;
            }	// end if ...
         }
         break;
      case EVr_DIGITAL_HS:
         for ( Count = 0; Count < sizeof(NotHspecReg)/sizeof(NotHspecReg[0]) ; Count++ )
         {
            if ( Reg == NotHspecReg[Count] )
            {
               return TRUE;
            }	// end if ...
         }
         break;
      case EVr_DIGITAL_HD:
         for ( Count = 0; Count < sizeof(NotHdpecReg)/sizeof(NotHdpecReg[0]) ; Count++ )
         {
            if ( Reg == NotHdpecReg[Count] )
            {
               return TRUE;
            }	// end if ...
         }
         break;
      case Local_Evr_Digital_Hsio:
         for ( Count = 0; Count < sizeof(NotHsioReg)/sizeof(NotHsioReg[0]) ; Count++ )
         {
            if ( Reg == NotHsioReg[Count] )
            {
               return TRUE;
            }	// end if ...
         }
         break;
      default:
         break;
   }
   return FALSE;
}
//-------------------------------------------------------
// Filtering out not met rev registers
//-------------------------------------------------------
boolean dcv_VX6RegisterTest::NotRevReg(char* regrev, int rev, int hwrev, int perev)
{
   int Count;
   for ( Count = 0; Count < sizeof(RevReg)/sizeof(RevReg[0]) ; Count++ )
   {
      switch (Count){
         case 0:
            if ( !strcmp(RevReg[Count].regName,regrev))
            {
               if (hwrev < rev) return TRUE;
            }
            break;
         case 1:
            if ( !strcmp(RevReg[Count].regName,regrev))
            {
               if (perev < rev) return TRUE;
            }
            break;
         default: break;
      }
   }
   return FALSE;
}


//-------------------------------------------------------
// for igdat register
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::IgnoreTheWriteProtect(int32 Reg)
{
   for ( int Count = 0; Count < sizeof(IgnoreWriteProtect)/sizeof(IgnoreWriteProtect[0]) ; Count++ )
   {
      if ( Reg == IgnoreWriteProtect[Count] )
      {
         return TRUE;
      }	// end if ...
   }
   return FALSE;
}


//-------------------------------------------------------
// Initialize format two registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::FormatTwo(int32 Reg)
{
   for ( int Count = 0; Count < sizeof(FormatTwoReg)/sizeof(FormatTwoReg[0]) ; Count++ )
   {
      if ( Reg == FormatTwoReg[Count] )
      {
         return TRUE;
      }	// end if ...
   }

   return FALSE;
}


//-------------------------------------------------------
// Initialize format two registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::DoubleRegisters(int32 Reg)
{
   for ( int Count = 0; Count < sizeof(DoubleReg)/sizeof(DoubleReg[0]) ; Count++ )
   {
      if ( Reg == DoubleReg[Count] )
      {
         return TRUE;
      }	// end if ...
   }

   return FALSE;
}




void dcv_VX6RegisterTest::Display( const int32 indexIn, int32 Instance )
{
   char  InfoBuf[ 256 ];

   if( DebugMode ) {
      snprintf( InfoBuf, sizeof(InfoBuf),"\n   RegName       = %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName) );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   Instance      = ~%d", Instance );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   WriteData     = ( 0x%8X )", dcv_AllRegInfo[indexIn].WriteData );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   ReadData      = ( 0x%8X )", dcv_AllRegInfo[indexIn].ReadData );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   FormatRatio   = ( 0x%8X )", dcv_AllRegInfo[indexIn].FormatRatio );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   RegFormat     = ( 0x%8X )", dcv_AllRegInfo[indexIn].RegFormat );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   ReadInit      = ( 0x%8X )", dcv_AllRegInfo[indexIn].ReadInit );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   RegMaxItem    = ( 0x%8X )", dcv_AllRegInfo[indexIn].RegMaxItem );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   WriteProtect  = ( 0x%8X )", dcv_AllRegInfo[indexIn].WriteProtect );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   ReadMask      = ( 0x%8X )", dcv_AllRegInfo[indexIn].ReadMask );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   WriteMask     = ( 0x%8X )", dcv_AllRegInfo[indexIn].WriteMask );
      MemLogger.printf (" %s \n", InfoBuf);
      snprintf( InfoBuf, sizeof(InfoBuf), "   WriteRestored = ( 0x%8X )", dcv_AllRegInfo[indexIn].WriteRestored );
      MemLogger.printf (" %s \n", InfoBuf);
      if( IgnoreTheWriteProtect( dcv_AllRegInfo[indexIn].RegName ) ) {
         snprintf( InfoBuf, sizeof(InfoBuf), "   WriteProtect is ignored\n");
      }
      else snprintf( InfoBuf, sizeof(InfoBuf), "\n");
      MemLogger.printf (" %s \n", InfoBuf);
   }
}




//-------------------------------------------------------
// Destructor
//-------------------------------------------------------

dcv_VX6RegisterTest::~dcv_VX6RegisterTest()
{
   delete [] dcv_AllRegInfo; dcv_AllRegInfo = NULL;
   delete [] dcv_ConfigInfo; dcv_ConfigInfo = NULL;
}

//----------------------------------------------------------------------
// Save the data of the first instance of all registers in a slot.
// These values will be restored after the test is done (to all instances). AdelS.
//-----------------------------------------------------------------------
//-------------------------------------------------------
// Test register on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void dcv_VX6RegisterTest::InitRegData()
{
   int32 Temp;
   int32 Temp1;
   int32 RestoredData;
   int pins_Per_Pe =PINS_PER_PE;

   if (!strcmp(Board,"HSIO"))
	   pins_Per_Pe=1;

   for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[bd].TestedRegs; RegIndex++ )
   {  //search through register array

      if ((dcv_AllRegInfo[RegIndex].RegName == VXAMSU) || (dcv_AllRegInfo[RegIndex].RegName ==_VXAMSU16))
      {
         dcv_AllRegInfo[RegIndex].WriteMask = 0x6F000000;
         dcv_AllRegInfo[RegIndex].ReadMask  = 0X6F000000;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == PEPMEM)
      {
         Temp = 0xffff;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xffff;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == CAPHCNL)
      {
         Temp = 0xfffbffdf;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffbffdf;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }
      if (dcv_AllRegInfo[RegIndex].RegName == DCLCR)
      {
         Temp = 0xfffffff0;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffffff0;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == PEBIBBMD)
      {
         Temp = 0xfffffffe;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xffff;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == FASCPER)
      {
         Temp = 0xfffffff;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffffff;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == PERLY)
      {
         Temp = 0xffff;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xffff;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }
      if (dcv_AllRegInfo[RegIndex].RegName == DCLCR) // HV bit 0 and 2 is deal with by software
      {
         Temp = 0xfffffff0;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffffff0;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }
      if (dcv_AllRegInfo[RegIndex].RegName == FMSCAN)
      {
         Temp = 0xfffff1ff;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffff1ff;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if ((dcv_AllRegInfo[RegIndex].RegName == _CTSOF4) || (dcv_AllRegInfo[RegIndex].RegName ==_CTSOF16))
      {
         Temp = 0xfffffffe;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffffffe;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
            dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }
      if((!strcmp(Board,"PECHD")) && (dcv_AllRegInfo[RegIndex].RegName == VXTSMAP))
      {
         Temp = 0x20202020;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0x20202020;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }
      // FADPM memory access for 8 channel bug fix on HD card caused the pointer on channel PATGEN increaments by 8.
      if((!strcmp(Board,"PECHD")) && (dcv_AllRegInfo[RegIndex].RegName == _DPASTR4))
      {
         Temp = 0xfffffff8;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadMask;
         dcv_AllRegInfo[RegIndex].ReadMask = Temp1 & Temp;
         Temp = 0xfffffff8;
         Temp1 = dcv_AllRegInfo[RegIndex].WriteMask;
         dcv_AllRegInfo[RegIndex].WriteMask = Temp1 & Temp;
      }

      if (dcv_AllRegInfo[RegIndex].RegName == CAPMIFC)
         dcv_AllRegInfo[RegIndex].WriteData = ((WriteData & dcv_AllRegInfo[RegIndex].WriteMask) |
                                               (dcv_AllRegInfo[RegIndex].WriteProtect)) + 64;

      else
         dcv_AllRegInfo[RegIndex].WriteData = (WriteData & dcv_AllRegInfo[RegIndex].WriteMask) |
                                              (dcv_AllRegInfo[RegIndex].WriteProtect);
      dcv_AllRegInfo[RegIndex].ReadData  = (WriteData & dcv_AllRegInfo[RegIndex].ReadMask) &
                                           (dcv_AllRegInfo[RegIndex].WriteProtect ^ dcv_AllRegInfo[RegIndex].ReadMask);

      if (dcv_AllRegInfo[RegIndex].RegName == PPBUG)
      {
         Temp = 0x154;
         Temp1 = dcv_AllRegInfo[RegIndex].ReadData;
         dcv_AllRegInfo[RegIndex].ReadData = Temp1 & Temp;
      }
      if (dcv_AllRegInfo[RegIndex].RegName == CAPMIFC)
         dcv_AllRegInfo[RegIndex].WriteInit = (64 & dcv_AllRegInfo[RegIndex].WriteMask) |
                                              (dcv_AllRegInfo[RegIndex].WriteProtect);
      else
         dcv_AllRegInfo[RegIndex].WriteInit = (0x0 & dcv_AllRegInfo[RegIndex].WriteMask) |
                                              (dcv_AllRegInfo[RegIndex].WriteProtect);

      dcv_AllRegInfo[RegIndex].ReadInit  = (0x0 & dcv_AllRegInfo[RegIndex].ReadMask) &
         (dcv_AllRegInfo[RegIndex].WriteProtect ^ dcv_AllRegInfo[RegIndex].ReadMask);
      RestoredData = tr_read_int(TPA_0, dcv_AllRegInfo[RegIndex].RegName, ~(dcv_ConfigInfo[bd].Inst*pins_Per_Pe), &Temp); //read back data the first location
      dcv_AllRegInfo[RegIndex].WriteRestored = (RestoredData & dcv_AllRegInfo[RegIndex].WriteMask) |
                                               (dcv_AllRegInfo[RegIndex].WriteProtect);
   }
}


// loop on all HSIO Pins and find out if the pin is installed on the tester
boolean dcv_VX6RegisterTest::isHSIOPinAvailable (int32 hsioPin){
	//	int baseRes = UTL_GetFirstHsioResource();
  if ((hsioPin >=UTL_GetFirstHsioResource()) || (hsioPin <=UTL_GetLastHsioResource()))
    return true;

  return false;

}

//-------------------------------------------------------
// Test all registers on a board type  base on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestReg()
{
   int FormatIndex;
   assert(dcv_ConfigInfo[bd].TestedRegs < VX6_MAX_NUMBER_REGISTER);
   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
		  InitRegData();
         if(dcv_ConfigInfo[0].InstalledBoards !=0)
         {
            MemLogger.setTestIDIncrement(0);
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[bd].TestedRegs; RegIndex++ )
            {  //search through register array
               dcv_RegIndex = RegIndex;
               dcv_SizeTestArray = dcv_ConfigInfo[bd].TestedRegs;
               dcv_InstancesSize = (dcv_ConfigInfo[bd].InstalledBoards > 0) ? 1 : 0;

               dcv_Tpa    = dcv_ConfigInfo[bd].Tpa;
               dcv_BdInst = dcv_ConfigInfo[bd].Inst;

               SetHdTgMode(dcv_AllRegInfo[dcv_RegIndex].RegName);

               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
               {  //search through instances array

                  dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}

				  if (!strcmp(Board,"HSIO")){
					  dcv_Instance = dcv_BdInst + (dcv_AllRegInfo[dcv_RegIndex].RegFormat * FormatIndex);
					  if ( isHSIOPinAvailable(dcv_Instance))
						  CheckReg();
				  }
				  else if ( pinInfo.isAvailable(dcv_Instance) || (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
                     CheckReg();
               }

			   RestoreTestedReg();
			   UnsetHdTgMode(dcv_AllRegInfo[dcv_RegIndex].RegName);

            }

            MemLogger.setTestIDIncrement(1);

         }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}

//-------------------------------------------------------
// Test only one register base on the information from test object
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestSingleReg()
{
   int FormatIndex;
   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();
         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
         {
            MemLogger.setTestIDIncrement(0);
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[bd].TestedRegs; RegIndex++ )
               if ( TestRegister == dcv_AllRegInfo[RegIndex].RegName)
               {  //search through register array
                  dcv_RegIndex = RegIndex;
                  dcv_SizeTestArray = dcv_ConfigInfo[bd].TestedRegs;
                  dcv_InstancesSize = (dcv_ConfigInfo[bd].InstalledBoards > 0) ? 1 : 0;

                  dcv_Tpa    = dcv_ConfigInfo[bd].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[bd].Inst;

                  SetHdTgMode(dcv_AllRegInfo[dcv_RegIndex].RegName);

                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                  {  //search through instances array

                     dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}

                     if(pinInfo.isAvailable(dcv_Instance) || (!strcmp(Board,"FACFX"))|| (!strcmp(Board,"TMBDFX")))
                        CheckReg();
                  }

                  RestoreTestedReg();

                  UnsetHdTgMode(dcv_AllRegInfo[dcv_RegIndex].RegName);

               }
            MemLogger.setTestIDIncrement(1);
         }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}

boolean dcv_VX6RegisterTest::GetWriteData()
{
   switch (genericEnum) {

      case VX6_RegisterDiagnostics::AllOnes:

         WriteData = 0xFFFFFFFF;  BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::AllZeros:

         WriteData = 0x0; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::Alternating_0F:

         WriteData = 0xF0F0F0F; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::Alternating_F0:

         WriteData = 0xF0F0F0F0; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::Alternating_5A:

         WriteData = 0x5A5A5A5A; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::Alternating_A5:

         WriteData = 0xA5A5A5A5; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::WalkingOne:

         WriteData = 0x1; BitShift = 1;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::WalkingZero:

         WriteData = 0xFFFFFFFE; BitShift = 1;   BitOr = 1;

         break;

      case VX6_RegisterDiagnostics::Alternating_96:

         WriteData = 0x96969696; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::Alternating_69:

         WriteData = 0x69696969; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::ByteBus:

         WriteData = genericInt >= TR_NO_INT ? 0x0 : genericInt; BitShift = 32;  BitOr = 0;

         break;

      case VX6_RegisterDiagnostics::UserDefined:

         WriteData = genericInt >= TR_NO_INT ? 0x0 : genericInt; BitShift = 32;  BitOr = 0;

         break;

      default:

         printf("Undefined pattern in Registers Test\n");

         return FALSE;
   }
   return TRUE;
}

//-------------------------------------------------------
// Test cross talk on board by writing to a register and reading back all others
// All register will be tested as described
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestCrossTalkOnBoard()
{
   int InstIndex, FormatIndex;

   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();

         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[0].TestedRegs; RegIndex++ )
            {
               //search through register array

               if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                  continue;

               dcv_RegIndex   = RegIndex;

               dcv_SizeTestArray = dcv_ConfigInfo[0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[0].InstalledBoards;

               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {
                  //search through board instances array

                  dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                  { //search through instances array

                     dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                     CheckCrossTalkOnBoardReg();
                  }
                  RestoreTestedReg();
               }
            }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}


//-------------------------------------------------------
// All registers of a board type will be tested for cross talk with any registers on TMBD, FACB, VXBUFF, CPEC16
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestCrossTalkWithThisBoard()
{
   int InstIndex, FormatIndex;

   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();

         if(strcmp(Board, CrossTalkBoard))
            if(dcv_ConfigInfo[0].InstalledBoards !=0 )
               for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[bd].TestedRegs; RegIndex++ )
               {
                  if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                     continue;

                  //search through register array

                  dcv_RegIndex = RegIndex;

                  dcv_SizeTestArray = dcv_ConfigInfo[bd].TestedRegs;
                  dcv_InstancesSize = dcv_ConfigInfo[bd].InstalledBoards;

                  for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
                  {  //search through board instances array
                     dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                     dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                     for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                     {  //search through instances array

                        dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                        if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                        CheckCrossTalkOnOtherBoards();
                     }
                  }
                  RestoreTestedReg();
               }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}

//-------------------------------------------------------
// Test cross talk on board by writing to a register and reading back all others
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestSingleRegCrossTalkOnBoard()
{
   int InstIndex, FormatIndex;

   if  ( CrossTalkExceptionReg(TestRegister) )
      return;

   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();
         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[bd].TestedRegs; RegIndex++ )
            {
               if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                  continue;

               //search through register array

               dcv_RegIndex = RegIndex;

               dcv_SizeTestArray = dcv_ConfigInfo[bd].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[bd].InstalledBoards;

               if ( TestRegister == dcv_AllRegInfo[dcv_RegIndex].RegName)
               {
                  for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
                  {
                     //search through board instances array

                     dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                     dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                     for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                     {
                        //search through instances array

                        dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                        if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                        CheckCrossTalkOnBoardReg();
                     }
                  }
               }
               RestoreTestedReg();
            }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}

//-------------------------------------------------------
// Test cross talk across all installed instances of a board type.
// A single installed instance register is tested, while reading back all other instances.
// All registers of the board type will be tested as described
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestCrossTalkOneBoardType()
{
   int InstIndex, FormatIndex;

   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();
         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
         {
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[0].TestedRegs; RegIndex++ )
            {
               if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                  continue;

               //search through register array

               dcv_RegIndex = RegIndex;

               dcv_SizeTestArray = dcv_ConfigInfo[0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[0].InstalledBoards;

               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {
                  //search through board instances array

                  dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                  {
                     //search through instances array

                     dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                     //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                     CheckCrossTalkAcrossBoardsReg();
                  }
               } // end for ( InstIndex
               RestoreTestedReg();
            } // end for ( int RegIndex

         } // end if

      } // end for ( int BoardIndex
   WriteData = (WriteData << BitShift) | BitOr;
}

//-------------------------------------------------------
// Test cross talk across all installed instances of a board type.
// A single installed instance register is tested, while reading back all other instances
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestSingleRegCrossTalkOneBoardType()
{
   int InstIndex, FormatIndex;

   if ( CrossTalkExceptionReg(TestRegister) )
      return;

   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();

         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[0].TestedRegs; RegIndex++ )
            {
               if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                  continue;

               //search through register array

               dcv_RegIndex = RegIndex;

               dcv_SizeTestArray = dcv_ConfigInfo[0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[0].InstalledBoards;

               if ( TestRegister == dcv_AllRegInfo[dcv_RegIndex].RegName)
               {
                  for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
                  {
                     //search through board instances array
                     dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                     dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                     for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                     {
                        //search through instances array

                        dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                        if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                        //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                        CheckCrossTalkAcrossBoardsReg();
                     }
                  }
                  RestoreTestedReg();
               }
            }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}


//-------------------------------------------------------
// All registers of a board type will be tested for cross talk with any registers on any
// of the following boards:  FACB, TMBD, CPEC16, VXBUF
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestCrossTalkWithAllBoards()
{
   int InstIndex, FormatIndex;
   if (GetWriteData())
      for (int i = 0; i < 32; i = i + BitShift)
      {
         InitRegData();

         if(dcv_ConfigInfo[0].InstalledBoards !=0 )
            for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[0].TestedRegs; RegIndex++ )
            {
               if ( CrossTalkExceptionReg(dcv_AllRegInfo[RegIndex].RegName) )
                  continue;

               //search through register array

               dcv_RegIndex = RegIndex;

               dcv_SizeTestArray = dcv_ConfigInfo[0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[0].InstalledBoards;

               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {
                  //search through board instances array
                  dcv_Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++)
                  {
                     //search through instances array

                     dcv_Instance = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio) + (FormatIndex));

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {RestoreTestedReg(); RegistersReset();return;}
                     //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                     CheckCrossTalkAllOtherBoards();
                  }
                  RestoreTestedReg();
               }
            }
      }
   WriteData = (WriteData << BitShift) | BitOr;
}

//-------------------------------------------------------
// write and read back the register as well as read back all other registers on board to check for cross talk
//-------------------------------------------------------

void dcv_VX6RegisterTest::CheckCrossTalkOnBoardReg()
{
   ClearOutAllReg();
   WriteReg();
   ReadReg();
   ReadInternalReg();
}

//-------------------------------------------------------
// write and read back the register as well as read back other instances register across a board type
//-------------------------------------------------------

void dcv_VX6RegisterTest::CheckCrossTalkAcrossBoardsReg()
{
   ClearOutAllReg();
   WriteReg();
   ReadReg();
   ReadExternalReg();
}

//-------------------------------------------------------
// write and read back the register as well as read back all registers of a defined board type
//-------------------------------------------------------

void dcv_VX6RegisterTest::CheckCrossTalkOnOtherBoards()
{
   ClearOutAllReg();
   WriteReg();
   ReadReg();
   ReadInternalReg();
   ReadOtherBoardsReg();
}

//-------------------------------------------------------
// write and read back the register as well as reading back all registers of all board types
//-------------------------------------------------------

void dcv_VX6RegisterTest::CheckCrossTalkAllOtherBoards()
{
   ClearOutAllReg();
   WriteReg();
   ReadReg();
   ReadInternalReg();
   ReadAllOtherBoardsReg();
}


//-------------------------------------------------------
// Clear out all instances of an interested register
//-------------------------------------------------------

void dcv_VX6RegisterTest::InitTestedReg(int32 InitData)
{
   int numberofwrite = 0, write = 0;
   int pins_Per_Pe =PINS_PER_PE;

   if (!strcmp(Board,"HSIO"))
	   pins_Per_Pe=Pins_Per_Hsio;

   if ((dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == CAPDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA32))
   {
      numberofwrite = 4; // data only writen to hardware after the buffer has been filled.
   }
   else
   {
      numberofwrite = 1;
   }
   WritePointer(dcv_AllRegInfo[dcv_RegIndex].RegName);
   for (int i = 0; i < pins_Per_Pe; i = i + dcv_AllRegInfo[dcv_RegIndex].RegFormat )
      for (write = 0; write < numberofwrite; write++)
      {
        int inst = (dcv_ConfigInfo[bd].Inst*pins_Per_Pe + i );
        if (!strcmp(Board,"HSIO"))
          inst = (dcv_ConfigInfo[bd].Inst + i );
      tr_write_int(dcv_AllRegInfo[dcv_RegIndex].RegName, ~(inst), InitData, 0);
}
}
//-------------------------------------------------------
//Restore all instances of an interested register
//-------------------------------------------------------

void dcv_VX6RegisterTest::RestoreTestedReg()
{
   int i;
   int numberofwrite = 0, write = 0;
   int pins_Per_Pe =PINS_PER_PE;

   if (!strcmp(Board,"HSIO"))
	   pins_Per_Pe=Pins_Per_Hsio;

   if ((dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == CAPDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA32))
   {
      numberofwrite = 4; // data only writen to hardware after the buffer has been filled.
   }
   else
   {
      numberofwrite = 1;
   }
   WritePointer(dcv_AllRegInfo[dcv_RegIndex].RegName);
   for (i = 0; i < pins_Per_Pe; i = i + dcv_AllRegInfo[dcv_RegIndex].RegFormat)
      for (write = 0; write < numberofwrite; write++)
      {
        int inst = (dcv_ConfigInfo[bd].Inst*pins_Per_Pe + i );
        if (!strcmp(Board,"HSIO"))
          inst = (dcv_ConfigInfo[bd].Inst + i );
      tr_write_int(dcv_AllRegInfo[dcv_RegIndex].RegName, ~inst, dcv_AllRegInfo[dcv_RegIndex].WriteRestored, 0);
}
}

void dcv_VX6RegisterTest::SetHdTgMode(int32 RegName)
{
   switch (RegName)
   {
      case FATG3:
      case FATG4:
      case FATG34EV:
      case TGD3:
      case TGD4:
      case TGD34EV:
      {
         tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
         tr_write_int(SETUP, ~0, 0x18000000, 0);
         tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
      }
      break;
      default:
      {
         break;		// test
      }
   }

}

void dcv_VX6RegisterTest::UnsetHdTgMode(int32 RegName)
{
   switch (RegName)
   {
      case FATG3:
      case FATG4:
      case FATG34EV:
      case TGD3:
      case TGD4:
      case TGD34EV:
      {
         tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
         tr_write_int(SETUP, ~0, 0x10000000, 0);
         tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
      }
      break;
      default:
      {
         break;		// test
      }
   }

}

//-------------------------------------------------------
// Clear out all instances of all registers
//-------------------------------------------------------

void dcv_VX6RegisterTest::ClearOutAllReg()
{
   for ( int Index = 0; Index < dcv_ConfigInfo[bd].TestedRegs; Index++ )
   {  //search through register array to clear all registers
      WritePointer(dcv_AllRegInfo[Index].RegName);
      tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
      tr_write_int(dcv_AllRegInfo[Index].RegName, ~0, dcv_AllRegInfo[Index].WriteInit, 0);
      tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
   }
}

//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void dcv_VX6RegisterTest::CheckReg()
{
   int32 Temp, ReadInst, LogData;
   int numberofwrite = 0, numberofread = 0, write = 0;
   char InfoBuf[256];
   DiagCriteriaInt log;
   log.set(HexFormat);
   int g_slot = GetTmbdFxSlot(dcv_BdInst);
   MemLogger.setAttributeColumnTitle("Testing & Checking","");

   snprintf(InfoBuf, sizeof(InfoBuf),"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName));
   InitTestedReg(dcv_AllRegInfo[dcv_RegIndex].WriteInit);

   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   if ((dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == CAPDATA) ||
       (dcv_AllRegInfo[dcv_RegIndex].RegName == REGDATA32))
   {
      numberofwrite = 4; // data only writen to hardware after the buffer has been filled.
      numberofread  = 0; // first read to switch the bus around
   }
   else
   {
      numberofwrite = 1;
      numberofread  = 0;
   }

   WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, dcv_Instance);
   for (write = 0; write < numberofwrite; write++)
   {
   tr_write_int(dcv_AllRegInfo[dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_RegIndex].WriteData, 0);
   }
   breakInTest->now(InfoBuf, ctx.SubTestTitle);

    if (simulateMode)
    {
       LogData = dcv_AllRegInfo[dcv_RegIndex].ReadData;
    }
    else
    {
       WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, dcv_Instance);
      for (write = 0; write < numberofread; write++)
      {
         tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
      }
       LogData = dcv_AllRegInfo[dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
    }

    NumberOfTests++;
    Display( dcv_RegIndex, dcv_Instance );
    if( DebugMode ) {
       char tmp[ 256 ];
       snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
       MemLogger.printf( tmp );
    }
    if (!strcmp(Board,"HSIO") )
	{
		if ( !MemLogger.equal(DCV::SlotChannel{HSIOpinNoToSlot(dcv_Instance), HSIOpinNoToChan(dcv_Instance)}, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadData))
		{
			//tr_write_int(BDIAGHS, ~dcv_Instance, 0x32145, 0);
		    breakOnFail->now(InfoBuf, ctx.SubTestTitle);
		    NumberOfFails++;
		}
	}
    else if ((!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
	{
	    if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(dcv_Instance)}, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadData))
		{
		    breakOnFail->now(InfoBuf, ctx.SubTestTitle);
		    NumberOfFails++;
		}
	    else
		{
		    if (!strcmp(Board,"FACFX"))
			{
			    for (int tmbdnum = 1; tmbdnum < 4; tmbdnum++)
				{
				    if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
					log.pass(GetTmbdFxSlot(tmbdnum), 0);
				}
			}
		}
	}
    else if ( !MemLogger.equal(dcv_Instance, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadData))
	{
	    breakOnFail->now(InfoBuf, ctx.SubTestTitle);
	    NumberOfFails++;
	}

    snprintf(InfoBuf, sizeof(InfoBuf),"Checking other %s instances", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName));
    for ( int DReg = 0; DReg < dcv_AllRegInfo[dcv_RegIndex].DoubleCount; DReg++){ //checking double reg

		if (!strcmp(Board,"HSIO")){
			for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++){  //search through instances array and read back other instances
				ReadInst = dcv_BdInst + (dcv_AllRegInfo[dcv_RegIndex].RegFormat * FormatIndex);
				if ((dcv_Instance != ReadInst) && (isHSIOPinAvailable(ReadInst))){
					if (simulateMode){
						LogData = dcv_AllRegInfo[dcv_RegIndex].ReadInit;
					}
					else{
						// WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, ReadInst); // I don't think we need this because HSIO will test the memory registers in the MemDiag.
						LogData = dcv_AllRegInfo[dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_RegIndex].RegName, ~ReadInst, &Temp);
					}

					NumberOfTests++;

					if ( !MemLogger.equal(DCV::SlotChannel{HSIOpinNoToSlot(ReadInst), HSIOpinNoToChan(ReadInst)}, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadInit)){
						breakOnFail->now(InfoBuf, ctx.SubTestTitle);
						NumberOfFails++;
					}
				}
			}
		} // end if (!strcmp(Board,"HSIO"))
		else{
       for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_RegIndex].FormatRatio; FormatIndex++) //checking other instances
       {  //search through instances array and read back other instances
          ReadInst = dcv_AllRegInfo[dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_RegIndex].FormatRatio ) + FormatIndex) ;
          if ((dcv_Instance != ReadInst) && (pinInfo.isAvailable(ReadInst) || (!strcmp(Boards[0],"FACFX")) || (!strcmp(Boards[0],"TMBDFX"))))
          {
             if (simulateMode)
             {
                LogData = dcv_AllRegInfo[dcv_RegIndex].ReadInit;
             }
             else
             {
				WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, ReadInst);
                LogData = dcv_AllRegInfo[dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_RegIndex].RegName, ~ReadInst, &Temp);
             }

             NumberOfTests++;
		 if ((!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
		 {
		     if (!log.equal(DCV::SlotChannel{g_slot, pinNoToChan(dcv_Instance)}, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadData))
			 {
			     breakOnFail->now(InfoBuf, ctx.SubTestTitle);
			     NumberOfFails++;
			 }
		 }
	     else if (!MemLogger.equal(ReadInst, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadInit))
		 {
		     breakOnFail->now(InfoBuf, ctx.SubTestTitle);
		     NumberOfFails++;
		 }
          }
       }//FormatIndex
	  }//else HSIO
    }

}

//-------------------------------------------------------
// write the pointer first
//-------------------------------------------------------

void dcv_VX6RegisterTest::WritePointer(int32 Reg)
{
   const int kMemoryAddress = 0x0;  // memory address to use for memory registers
   int pins_Per_Pe =PINS_PER_PE;

   if (!strcmp(Board,"HSIO"))
	   pins_Per_Pe=Pins_Per_Hsio;

   for ( int PointerIndex = 0; PointerIndex < PointerArraySize; PointerIndex++)
   {
      if (( Reg == PointerArray[PointerIndex].Memory)&&(PointerArray[PointerIndex].allPinWrite))
      {
         tr_write_int(CBALL, ~0, 0xb, 0);      //turn on write all and turn off auto increment
         tr_write_int( PointerArray[PointerIndex].Pointer, ~0, kMemoryAddress | PointerArray[PointerIndex].PtrMask, 0);
         tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
         break;
      }
      else if (( Reg == PointerArray[PointerIndex].Memory)&&(!PointerArray[PointerIndex].allPinWrite))
      {
         for (int i = 0; i < pins_Per_Pe; i = i + dcv_AllRegInfo[dcv_RegIndex].RegFormat )
            tr_write_int( PointerArray[PointerIndex].Pointer, ~(dcv_ConfigInfo[bd].Inst*pins_Per_Pe + i), kMemoryAddress | PointerArray[PointerIndex].PtrMask, 0);
      }
   }
}

//-------------------------------------------------------
// write memory pointer to 0 value before read or write
//-------------------------------------------------------

void dcv_VX6RegisterTest::WriteMemPointer(int32 regname, int inst)
{

   for( int pointer = 0; pointer < PointerArraySize; pointer++)
      if(regname == PointerArray[pointer].Memory)
      {
         if (PointerArray[pointer].Pointer == LGPTR)
            tr_write_int(PointerArray[pointer].Pointer, ~0, 0x0 | PointerArray[pointer].PtrMask, 0);
         else
            tr_write_int(PointerArray[pointer].Pointer, ~inst, 0x0 | PointerArray[pointer].PtrMask, 0);

         tr_read_int(dcv_Tpa,PointerArray[pointer].Pointer, ~inst,0);
         break;
      }
}

//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void dcv_VX6RegisterTest::WriteReg(char *Buffer)
{
   char InfoBuf[256];

   if (Buffer != NULL)
      snprintf(InfoBuf, sizeof(InfoBuf),"%s", EV_NS(Buffer));
   else
      snprintf(InfoBuf, sizeof(InfoBuf),"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName));

   InitTestedReg(dcv_AllRegInfo[dcv_RegIndex].WriteInit);

   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, dcv_Instance);
   tr_write_int(dcv_AllRegInfo[dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_RegIndex].WriteData, 0);

}

//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadReg(char *Buffer)
{
   int32 Temp,LogData;
   char InfoBuf[256];

   MemLogger.setAttributeColumnTitle("Testing & Checking","");

   if (Buffer != NULL)
      snprintf(InfoBuf, sizeof(InfoBuf),"%s", EV_NS(Buffer));
   else
      snprintf(InfoBuf, sizeof(InfoBuf),"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName));

   if (simulateMode)
   {
      LogData = dcv_AllRegInfo[dcv_RegIndex].ReadData;
   }
   else
   {
      WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, dcv_Instance);
      LogData = dcv_AllRegInfo[dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
   }

   NumberOfTests++;
   Display( dcv_RegIndex, dcv_Instance );
   if( DebugMode ) {
      char tmp[ 256 ];
      snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
      MemLogger.printf( tmp );
   }
   if (!MemLogger.equal(dcv_Instance, InfoBuf, LogData, dcv_AllRegInfo[dcv_RegIndex].ReadData))
   {
      breakOnFail->now(InfoBuf, ctx.SubTestTitle);
      NumberOfFails++;
   }
}


//*******************************************************//
//*******************************************************//
//                                                       //
//          Cross talk test member functions             //
//                                                       //
//*******************************************************//
//*******************************************************//


//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadInternalReg(char *)
{
   int32 Temp, ReadInst, LogData;
   char InfoBuf[256];
   reg_names TestReg = (reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName;
   int32 ExpectedData;

   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int Index = 0; Index < dcv_SizeTestArray; Index++ )
   {
      if ( CrossTalkExceptionReg(dcv_AllRegInfo[Index].RegName) )
         continue;


      snprintf(InfoBuf, sizeof(InfoBuf),"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[Index].RegName));
      ExpectedData = dcv_AllRegInfo[Index].ReadInit;

      for ( int DReg = 0; DReg < dcv_AllRegInfo[Index].DoubleCount; DReg++) //checking double reg
      {

         for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[Index].FormatRatio; FormatIndex++) //checking other instances
         {

            //search through instances array and read back other instances

            ReadInst = dcv_AllRegInfo[Index].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[Index].FormatRatio ) + FormatIndex);

            if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[Index].RegName == TestReg)) //skip reading tested instance
            {
               continue;
            }
            if ( ReadInst == FASCPER)
            {
               continue;
            }
            if ((simulateMode && pinInfo.isAvailable(ReadInst))|| (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
            {
               LogData = ExpectedData;
            }
            else if ((pinInfo.isAvailable(ReadInst))|| (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
            {
               WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName,  ReadInst);
               LogData = dcv_AllRegInfo[Index].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[Index].RegName, ~ReadInst, &Temp);
            }
            else
               continue;

            NumberOfTests++;

            if (!MemLogger.equal(ReadInst, InfoBuf, LogData, ExpectedData))
            {
               breakOnFail->now(InfoBuf, ctx.SubTestTitle);
               NumberOfFails++;
            }

            Display( Index, ReadInst );
            if( DebugMode ) {
               char tmp[ 256 ];
               snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
               MemLogger.printf( tmp );
            }

         }// go throught all instances
      }

   }// go through the register array
}


//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadExternalReg(char *)
{
   int32 Temp, ReadInst, LogData;
   char       InfoBuf[256];
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;

   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int Index = 0; Index < dcv_SizeTestArray; Index++ )
   {
      if ( CrossTalkExceptionReg(dcv_AllRegInfo[Index].RegName) )
         continue;


      snprintf(InfoBuf, sizeof(InfoBuf),"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[Index].RegName));
      ExpectedData = dcv_AllRegInfo[Index].ReadInit;

      for ( int DReg = 0; DReg < dcv_AllRegInfo[Index].DoubleCount; DReg++) //checking double reg
      {
         for ( int InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
         {
            //search through board instances array
            Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
            BdInst = dcv_ConfigInfo[InstIndex].Inst;

            for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[Index].FormatRatio; FormatIndex++) //checking other instances
            {  //search through instances array and read back other instances

               ReadInst = dcv_AllRegInfo[Index].RegFormat * ((BdInst * dcv_AllRegInfo[Index].FormatRatio ) + FormatIndex);

               if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[Index].RegName == TestReg)) //skip reading tested instance
               {
                  continue;
               }
               if (ReadInst == FASCPER)
               {
                  continue;
               }

               if (simulateMode)
               {
                  LogData = ExpectedData;
               }
               else  if ((pinInfo.isAvailable(ReadInst))|| (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
               {
                  WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, ReadInst);
                  LogData = dcv_AllRegInfo[Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[Index].RegName, ~ReadInst, &Temp);
               }

               else
                  continue;

               NumberOfTests++;

               if (!MemLogger.equal(ReadInst, InfoBuf, LogData, ExpectedData))
               {
                  breakOnFail->now(InfoBuf, ctx.SubTestTitle);
                  NumberOfFails++;
               }

               Display( Index, ReadInst );
               if( DebugMode ) {
                  char tmp[ 256 ];
                  snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
                  MemLogger.printf( tmp );
               }

            }// go throught all instances
         }
      }
   }// go through the register array
}


//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadOtherBoardsReg(char *)
{
   int32      Temp, ReadInst, LogData;
   char       InfoBuf[256];
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;

   MemLogger.setAttributeColumnTitle("Checking register","");
   if(dcv_ConfigInfo[0].InstalledBoards !=0 )
      for ( int Index = 0; Index < dcv_ConfigInfo[0].TestedRegs; Index++ )
      {
         if ( CrossTalkExceptionReg(dcv_AllRegInfo[Index].RegName) )
            continue;

         snprintf(InfoBuf, sizeof(InfoBuf),"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[Index].RegName));
         ExpectedData = dcv_AllRegInfo[Index].ReadInit;

         for ( int DReg = 0; DReg < dcv_AllRegInfo[Index].DoubleCount; DReg++) //checking double reg
         {

            for ( int InstIndex = 0; InstIndex < dcv_ConfigInfo[0].InstalledBoards; InstIndex++)
            {  //search through board instances array
               Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
               BdInst = dcv_ConfigInfo[InstIndex].Inst;

               for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[Index].FormatRatio; FormatIndex++) //checking other instances
               {  //search through instances array and read back other instances

                  ReadInst = dcv_AllRegInfo[Index].RegFormat * ((BdInst * dcv_AllRegInfo[Index].FormatRatio ) + FormatIndex);

                  if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[Index].RegName == TestReg)) //skip reading tested instance
                  {
                     continue;
                  }

                  if (ReadInst == FASCPER)
                  {
                     continue;
                  }

                  if (simulateMode)
                  {
                     LogData = ExpectedData;
                  }
                  else if ((pinInfo.isAvailable(ReadInst))|| (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
                  {
                     WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, ReadInst);
                     LogData = dcv_AllRegInfo[Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[Index].RegName, ~ReadInst, &Temp);
                  }
                  else
                     continue;

                  NumberOfTests++;

                  if (!MemLogger.equal(ReadInst, InfoBuf, LogData, ExpectedData))
                  {
                     breakOnFail->now(InfoBuf, ctx.SubTestTitle);
                     NumberOfFails++;
                  }

                  Display( Index, ReadInst );
                  if( DebugMode ) {
                     char tmp[ 256 ];
                     snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
                     MemLogger.printf( tmp );
                  }

               }// go throught all instances
            }
         }
      }// go through the register array
}


//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadAllOtherBoardsReg(char *)
{
   int32      Temp, ReadInst, LogData;
   char       InfoBuf[256];
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;

   MemLogger.setAttributeColumnTitle("Checking register","");
   if(dcv_ConfigInfo[0].InstalledBoards !=0 )
      for ( int Index = 0; Index < dcv_ConfigInfo[0].TestedRegs; Index++ )
      {
         if ( CrossTalkExceptionReg(dcv_AllRegInfo[Index].RegName) )
            continue;

         snprintf(InfoBuf, sizeof(InfoBuf),"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[Index].RegName));
         ExpectedData = dcv_AllRegInfo[Index].ReadInit;

         for ( int DReg = 0; DReg < dcv_AllRegInfo[Index].DoubleCount; DReg++) //checking double reg
         {

            for ( int InstIndex = 0; InstIndex < dcv_ConfigInfo[0].InstalledBoards; InstIndex++)
            {  //search through board instances array
               Tpa    = dcv_ConfigInfo[InstIndex].Tpa;
               BdInst = dcv_ConfigInfo[InstIndex].Inst;

               for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[Index].FormatRatio; FormatIndex++) //checking other instances
               {  //search through instances array and read back other instances

                  ReadInst = dcv_AllRegInfo[Index].RegFormat * ((BdInst * dcv_AllRegInfo[Index].FormatRatio ) + FormatIndex);

                  if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[Index].RegName == TestReg)) //skip reading tested instance
                  {
                     continue;
                  }

                  if (ReadInst == FASCPER)
                  {
                     continue;
                  }
                  if (simulateMode)
                  {
                     LogData = ExpectedData;
                  }
                  else  if((pinInfo.isAvailable(ReadInst))|| (!strcmp(Board,"FACFX")) || (!strcmp(Board,"TMBDFX")))
                  {
                     WriteMemPointer(dcv_AllRegInfo[dcv_RegIndex].RegName, ReadInst);
                     LogData = dcv_AllRegInfo[Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[Index].RegName, ~ReadInst, &Temp);
                  }
                  else
                     continue;

                  NumberOfTests++;

                  if (!MemLogger.equal(ReadInst, InfoBuf, LogData, ExpectedData) )
                  {
                     breakOnFail->now(InfoBuf, ctx.SubTestTitle);
                     NumberOfFails++;
                  }

                  Display( Index, ReadInst );
                  if( DebugMode ) {
                     char tmp[ 256 ];
                     snprintf( tmp, sizeof(tmp), "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
                     MemLogger.printf( tmp );
                  }

               }// go throught all instances
            }
         }
      }// go through the register array
}

//----------------------------------------------------------------------------
// Check if Reg is a crosstalk exception register
//
//	Input:  Reg   - Register in question
//
//	Return: TRUE  - Is an exception register and should not be tested
//		FALSE - To be tested
//----------------------------------------------------------------------------

boolean dcv_VX6RegisterTest::CrossTalkExceptionReg(int32 Reg)
{
   switch (Reg)         // Exception registers *** N O T *** to be tested!!!
   {

      case FACPM:
      case FACPMA:
      case FADPM:
      case FADPST:
      case FASCPER:
      case FAPFM:
      case FATG1:
      case FATG2:
      case FATG3:
      case FATG4:
      case FATG12EV:
      case FATG34EV:
      {
         return TRUE;	// do not test
      }
      default:
      {
         break;		// test
      }
   }
   return FALSE;


}


//--------------------------------------------------------------------------------
// Search for register name based on register in case reg_limits[] fails to do so
//--------------------------------------------------------------------------------

const char* dcv_VX6RegisterTest::getname_from_regname(reg_names reg)
{
   int iii;
   for (iii = 0; iii < DiagInfoSize; iii++)
      if (reg == (reg_names)DiagInfo[iii].index)
         return DiagInfo[iii].symbol;
   return("UNKNOWN");
}


//--------------------------------------------------------------------------------
// Fill the array with vxbuf register
//--------------------------------------------------------------------------------

void dcv_VX6RegisterTest::FillVXBUFregisterArray()
{
}

//-------------------------------------------------------
// reset timing sub system and reload spac dac values
//-------------------------------------------------------



void dcv_VX6RegisterTest::RegistersReset()
{

   switch (genericEnum) {

      case VX6_RegisterDiagnostics::WalkingOne:
      case VX6_RegisterDiagnostics::WalkingZero:
         system_reset((ev_RTLS_sys_resources) (RESET_DCV), __FILE__, __LINE__, FALSE);
         break;

      default:
      system_reset((ev_RTLS_sys_resources) (RESET_DCV), __FILE__, __LINE__, FALSE);
      break;
   }
}
