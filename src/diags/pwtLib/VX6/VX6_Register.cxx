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

//========================================================================================//
//            Local declaration to avoid duplicate 
//========================================================================================//
   
   int32 BoardIds[] = {TLBBID, VXBDID, TMBBID, FACBID, PEXBID};
   char* Boards[] = {"FACBX"};
   int32 DoubleReg[] = {FIRST_REG, FIRST_REG};
   int32 IgnoreWriteProtect[] = {_IGDATAB, _IGDATAC, _IGDAT4, _IGDAT16};
   
   int32 SkipTestReg[] = {_TSPERAB, _TSPERAC, _TSPER4, _TSPER16,
                          TTMODE, _TSSMODEAB, _TSSMODEAC, TSSMODE, _TSSMODE4, _TSSMODE16, TLSRST, FALFSRD,
                          TSVCO, _PESEGN16, _TMSEGEN, _FCSEGEN,_FCSEGENA, _FCSEGENB,
                          _DCMPSTSAB, _DCMPSTSAC, _DCMPSTS4, _DCMPSTS16, APFDAT,
                          DPCMP, DPCAB0, DPCAB1, DPCAB2, DPCSYNC, PPBUG, TGMODE,
                          _IGTSMD4,  _IGTSMD16,                            // need to run doit to be able to get the flag bit set
                          _VXTIME0, _VXTIME1, _VXTIME2, _VXTIME3,          // Cross talk test will mess up the timing
                          _SQSTOP16};                                      // New registers

   int32 Baseline6Reg[] = {FIRST_REG, FIRST_REG};      

   int32 FxpecReg[] = {FIRST_REG, FIRST_REG};

   int32 VXBUFregister[4][20];    

   int32 NoBUFArray[4]; 
   
   int32 FormatTwoReg[] = { FADPST, FALOGP, PEDIFF, PETMUCH, TGMODE };

   struct boardInfo BIdandBds[] = { 
                                   {"FACBID",   "FACBX"},
                                   {"PEXBID",  "CPEC16"},
                                   {"TMBBID",   "TMBDX"},
                                   {"VXBDID",   "VXBUF"}
                                  };
   
  int BIdandBdsSize = { sizeof(BIdandBds) / sizeof(BIdandBds[0]) };

  struct dcv_PointerStruct PointerArray[] = {

                                   { _CPMPTRAB,   CPACBS0    },
                                   { _CPMPTRAB,   CPACBS1    },
                                   { _CPMPTRAB,   CPACBS2    },
                                   { _CPMPTRAC,   CPSYNC     },
                                   { _DPASTRAB,   DPACB0     },
                                   { _DPASTRAB,   DPACB1     },
                                   { _DPASTRAB,   DPACB2     },
                                   { _DPASTRAB,   DPSYNC     },
                                   { _DPASTRAC,   DPRECAC    },
                                   { LGPTR,       _DLOGU0    },
                                   { LGPTR,       _DLOGU0_16 },
                                   { LGPTR,       _DLOGU1    },
                                   { LGPTR,       _DLOGU1_16 },
                                   { LGPTR,       _DLOGU2    },
                                   { LGPTR,       _DLOGU2_16 },
                                   { LGPTR,       _DLOGU3    },
                                   { LGPTR,       _DLOGU3_16 },
                                   { LGPTR,       _DLOGU0AC  },
                                   { LGPTR,       _DLOGU1AC  },
                                   { LGPTR,       _DLOGU2AC  },
                                   { LGPTR,       _DLOGU3AC  },
                                   { LGPTR,       _DLOGU0AB  },
                                   { LGPTR,       _DLOGU1AB  },
                                   { LGPTR,       _DLOGU2AB  },
                                   { LGPTR,       _DLOGU3AB  },
                                   { _CPMPTR16,   _DPACM16   },
                                   { _DPASTR16,   _DPAIM016  },
                                   { _DPASTRAC,   _DPAIM0AC  },
                                   { _DPASTR16,   _DPAIM116  },
                                   { _DPASTRAC,   _DPAIM1AC  },
                                   { _DPASTR16,   _SQCN16    },
                                   { _DPASTR4,    _SQCN4     },
                                   { _DPASTR16,   _SQSA16    },
                                   { _DPASTR4,    _SQSA4     },
                                   { _DPASTR16,   _SQSO16    },
                                   { _DPASTR4,    _SQSO4     },
                                   { _DPASTRAB,   _SQCNAB    },
                                   { _DPASTRAC,   _SQCNAC    },
                                   { _DPASTRAB,   _SQSAAB    },
                                   { _DPASTRAC,   _SQSAAC    },
                                   { _DPASTRAB,   _SQSOAB    },
                                   { _DPASTRAC,   _SQSOAC    },
                                   { _DPASTR16,   _TSDLTSA16 },
                                   { _DPASTR16,   DPREC      },
                                   { _IGSTKP16,   _IGSTK16   },
                                   { _IGSTKP4,    _IGSTK4    },
                                   { _IGSTARTAB,  _IGDATAB   },
                                   { _IGSTARTAC,  _IGDATAC   },
                                   { _IGSTART16,  _IGDAT16   },
                                   { _IGSTART4,   _IGDAT4    },
                                   { _IGSTART16,  _IGINS16   },
                                   { _IGSTART4,   _IGINS4    },
                                   { _DPASTR4,    FADPM      },
                                   { FACPMA,      FACPM      },    //FACPMA is CPMPTR_D2
                                   { _CPMPTR16,   _TSCLTSA16 },
                                   { _CPMPTRAC,   _TSCLTSAAC },
                                   { _DPASTR16,   _TSDLTSA16 },
                                   { _DPASTRAC,   _TSDLTSAAC },
                                   { _TSPLTSA16,  _TSPER16   },
                                   { _TSPLTSA4,   _TSPER4    },
                                   { FATSPTR,     FASCPER    },
                                   { FATSPTR,     FATG1      },
                                   { FATSPTR,     FATG2      },
                                   { FATSPTR,     FATG12EV   },
                                   { FATSPTR,     FATG3      },
                                   { FATSPTR,     FATG4      },
                                   { FATSPTR,     FATG34EV   }
                                  };

  int PointerArraySize = { sizeof(PointerArray) / sizeof(PointerArray[0]) };

  int32 DACRWRegisters[] = { PESLEW, PELVSW, PEVREF, PEDVH, PEDVL, PECVH, PECVL, PETCH,
                             PETCL, PEISRC, PEISNK, PEPPCH, PEPPCL, PEPPMU, PEIBAL,
                             PEACCA, PEACFA, PEACFL }; // Not DAC reg. but using serial bus

  int RWRegArraySize = { sizeof(DACRWRegisters) / sizeof(DACRWRegisters[0]) };

//===============================================================================================
//          Main function to setup dcv_VX6RegisterTest
//
// This object will test all the registers from the base class register array dcv_AllRegInfo.
//================================================================================================

void runRegisterTest(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute();
    
    regTest.TestReg();
    
    }

void runTestSingleReg(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestSingleReg();
    
    }

void runTestCrossTalkOnBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestCrossTalkOnBoard();
    
    }

void runTestSingleRegCrossTalkOnBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestSingleRegCrossTalkOnBoard();
    
    }

void runTestCrossTalkOneBoardType(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestCrossTalkOneBoardType();
    
    }

void runTestSingleRegCrossTalkOneBoardType(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestSingleRegCrossTalkOneBoardType();
    
    }

void runTestCrossTalkWithThisBoard(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestCrossTalkWithThisBoard();
    
    }

void runTestCrossTalkWithAllBoards(vx6RegisterContext& VX6reg){
    dcv_VX6RegisterTest regTest(VX6reg); 
    
    regTest.SetupExecute(); 
    
    regTest.TestCrossTalkWithAllBoards();
    
    }

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------

dcv_VX6RegisterTest::dcv_VX6RegisterTest(vx6RegisterContext& VX6reg): ctx(VX6reg),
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
   }

void dcv_VX6RegisterTest::SetupExecute()
{
   breakOnFail = BreakOnFail::create();
   breakInTest = BreakInTest::create();

   MemLogger.set(HexFormat);
   tr_write_int(CBALL, ~0, 0x0000000A, 0); //turn off auto-increment
   // Initialize dcv_ConfigInfo array
   for (int i = 0; i < VX6_MAX_BOARD_TYPE; i++)
      for (int j = 0; j < MAX_TESTER_PINS; j++)
      {
         strcpy(dcv_ConfigInfo[i][j].Board , "TLBD");
         dcv_ConfigInfo[i][j].BoardMaxItem = 0;
         dcv_ConfigInfo[i][j].InstalledBoards = 0;
         dcv_ConfigInfo[i][j].TestedRegs = 0;
         dcv_ConfigInfo[i][j].Inst = 0;
         dcv_ConfigInfo[i][j].Fxpec = 0;
         dcv_ConfigInfo[i][j].BdRev = 0;
         dcv_ConfigInfo[i][j].Tpa = (ev_tpa_num)(0x1);
      }
         
   GetInstalledBoards();
   FillVXBUFregisterArray();
   GetTestedReg();

}

//-------------------------------------------------------
// Check for existing board type
//-------------------------------------------------------

void dcv_VX6RegisterTest::GetInstalledBoards()
{
   int Cnt;
   int Index = 0;
   int format = 0;
   int max_item = 0;
   int BoardInst = 0;
   boolean realId;

   for ( int Count = 0; Count < sizeof(BoardIds)/sizeof(BoardIds[0]) ; Count++ )
   {
      Cnt = 0;
      realId = TRUE;
      while( (Cnt < DiagInfoSize) && (strcmp(ev_reg_name_to_name((reg_names)BoardIds[Count]), DiagInfo[Cnt].symbol)) )
         Cnt++;

      if (Cnt < DiagInfoSize)
      {
         Index = 0;
         format = (DiagInfo[Cnt].format > 0 ? DiagInfo[Cnt].format : MAX_TESTER_PINS);
         max_item = MAX_TESTER_PINS/format;
         for( BoardInst = 0; BoardInst < DiagInfo[Cnt].max_item; BoardInst++ )
         {
            if (ev_ts->GetUserBdStatus((reg_names)BoardIds[Count], ~0, BoardInst) == INSTALLED)

            {
               //initialze config array with installed instances only
               for(int ii = 0; ii <BIdandBdsSize; ii++)
                if (!strcmp(ev_reg_name_to_name((reg_names)BoardIds[Count]), BIdandBds[ii].BIds))
                {
                    strcpy(dcv_ConfigInfo[Count][Index].Board , BIdandBds[ii].Board);  realId = FALSE;
                    if (!strcmp(dcv_ConfigInfo[Count][Index].Board, "CPEC16" )) {
                        if ((ev_ts ->TesterHWConfig.GetPECType( 0, BoardInst*PINS_PER_PE )) != EVb_CPEC){
                            dcv_ConfigInfo[Count][Index].Fxpec = 1;
                        }
                    }
                    break;
                }
               if (realId)
                  strcpy(dcv_ConfigInfo[Count][Index].Board , DiagInfo[Cnt].board);
                dcv_ConfigInfo[Count][Index].BoardMaxItem = max_item;
               dcv_ConfigInfo[Count][Index].Inst = ev_ts->UserConfigBds[BoardInst].instance;
               dcv_ConfigInfo[Count][Index++].Tpa = (ev_tpa_num)(0x1 << (ev_ts->UserConfigBds[BoardInst].tpa ));
            }
         }
         int tempIndex = Index;
         int Inst = 0;
        // All 4 VXBUFs is considered as 1 board.
         if (!strcmp(ev_reg_name_to_name((reg_names)BoardIds[Count]),"VXBDID")) Index = 1;

         for( Inst = 0; Inst < tempIndex; Inst++ )
         {
            dcv_ConfigInfo[Count][Inst].InstalledBoards = Index;
         }
      }
   }
}

//-------------------------------------------------------
// Determining number of registers to be tested as well as to calculate write and read data
//-------------------------------------------------------

void dcv_VX6RegisterTest::GetTestedReg()
{
   int Index = 0;
   dcv_SizeTestArray = 0;

   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
   {
      Index = 0;
      for ( int Count = 0; Count < DiagInfoSize ; Count++ )
      {
         if ( (!strcmp( dcv_ConfigInfo[BoardIndex][0].Board, DiagInfo[Count].board)) && //scan for registes on board
              ((DiagInfo[Count].base & 0xFF000000) != 0xD2000000) && //remove psuedo registers
              (DiagInfo[Count].write_mask & DiagInfo[Count].read_mask) && //remove read or write only registers
              (!NotTestReg((int32)(reg_names)DiagInfo[Count].index) )&& //remove exception registers
              (!NotBaseLineReg((int32)(reg_names)DiagInfo[Count].index) ) && //remove not meet baseline registers
              (!NotTestVXBUFReg((int32)(reg_names)DiagInfo[Count].index) ))//remove not tested vxbuf register

         {  //filtering out testable regs and stuff them into the RegInfo array
                 dcv_AllRegInfo[BoardIndex][Index].RegName = (int32)((reg_names)DiagInfo[Count].index);
            
            switch(BoardIds[BoardIndex])
            {
               case FACBID:
               case TMBBID:
               case VXBDID:
               case PEXBID:
               {
                  if(FormatTwo( dcv_AllRegInfo[BoardIndex][Index].RegName )) //rdbu does not support format two registers
                  {
                     dcv_AllRegInfo[BoardIndex][Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : MAX_TESTER_PINS);
                     dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (MAX_TESTER_PINS/dcv_AllRegInfo[BoardIndex][Index].RegFormat) / 2;
                  }
                  else 
                  {
                     dcv_AllRegInfo[BoardIndex][Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : MAX_TESTER_PINS);
                     dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (MAX_TESTER_PINS/dcv_AllRegInfo[BoardIndex][Index].RegFormat);
                  }
                  
                  if(DoubleRegisters( dcv_AllRegInfo[BoardIndex][Index].RegName )) //FPGA's A & B 
                  {
                     dcv_AllRegInfo[BoardIndex][Index].DoubleCount   = 2;
                  }
                  else
                  {
                     dcv_AllRegInfo[BoardIndex][Index].DoubleCount   = 1;
                  }

                  dcv_AllRegInfo[BoardIndex][Index].FormatRatio  = ((dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem) < 1) ? (1) : (dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem);
                  
                  if (IgnoreTheWriteProtect( dcv_AllRegInfo[BoardIndex][Index].RegName ))
                  {
                     dcv_AllRegInfo[BoardIndex][Index].WriteProtect = 0;
                  }
                  else
                  {
                     dcv_AllRegInfo[BoardIndex][Index].WriteProtect = (DiagInfo[Count].wr_protect_bits);
                  }
                  
                  dcv_AllRegInfo[BoardIndex][Index].WriteMask    = DiagInfo[Count].write_mask;
                  dcv_AllRegInfo[BoardIndex][Index++].ReadMask   = (DiagInfo[Count].read_mask & DiagInfo[Count].write_mask);
                  break;
               }

               default:
               {
                  dcv_AllRegInfo[BoardIndex][Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : MAX_TESTER_PINS);
                  dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (MAX_TESTER_PINS/dcv_AllRegInfo[BoardIndex][Index].RegFormat);
                  dcv_AllRegInfo[BoardIndex][Index].DoubleCount  = 1;
                  dcv_AllRegInfo[BoardIndex][Index].FormatRatio  = ((dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem) < 1) ? (1) : (dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem);
                  dcv_AllRegInfo[BoardIndex][Index].WriteProtect = (DiagInfo[Count].wr_protect_bits);
                  dcv_AllRegInfo[BoardIndex][Index].WriteMask    =  DiagInfo[Count].write_mask;
                  dcv_AllRegInfo[BoardIndex][Index++].ReadMask   = (DiagInfo[Count].read_mask & DiagInfo[Count].write_mask);
                  break;
               }
               
            }
            
         }
      }
      for( int Inst = 0; Inst < dcv_ConfigInfo[BoardIndex][0].InstalledBoards; Inst++ )
      {
         dcv_ConfigInfo[BoardIndex][Inst].TestedRegs = Index;
      }
   }
  }


//-------------------------------------------------------
// Filtering out not testable registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::NotTestReg(int32 Reg)
{
   if (NotUseSkipList)
      return FALSE;
   else
   {
      for ( int Count = 0; Count < sizeof(SkipTestReg)/sizeof(SkipTestReg[0]) ; Count++ )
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
// Filtering out not met baseline registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::NotBaseLineReg(int32 Reg)
{
   if (ev_ts->TesterHWConfig.GetBaseline() < 6) {
       for ( int Count = 0; Count < sizeof(Baseline6Reg)/sizeof(Baseline6Reg[0]) ; Count++ )
       {
           if ( Reg == Baseline6Reg[Count] ) 
           {
               return TRUE;
           }  // end if ...
       
       }
   }

   return FALSE;
}

//-------------------------------------------------------
// Filtering out not testable VXBUF registers
//-------------------------------------------------------

boolean dcv_VX6RegisterTest::NotTestVXBUFReg(int32 Reg)
{
  for ( int i = 0; i < 4; i++)
   {
    for ( int Count = 0; Count < NoBUFArray[i]; Count++)
    if ( (Reg == VXBUFregister[i][Count]) && 
                                    ev_ts->GetUserBdStatus(VXBDID, ~0, i) != INSTALLED)
      {
         return TRUE;
      }	// end if ...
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
   char  InfoBuf[ 512 ];
   
   if( DebugMode ) {
      sprintf( InfoBuf, "\n   RegName       = %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName) );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   Instance      = ~%d", Instance );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   WriteData     = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].WriteData );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   ReadData      = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].ReadData );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   FormatRatio   = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].FormatRatio );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   RegFormat     = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].RegFormat );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   ReadInit      = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].ReadInit );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   RegMaxItem    = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].RegMaxItem );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   WriteProtect  = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].WriteProtect );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   ReadMask      = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].ReadMask );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   WriteMask     = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].WriteMask );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   WriteRestored = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].WriteRestored );
      MemLogger.printf (" %s \n", InfoBuf);
      sprintf( InfoBuf, "   ReadRestored  = ( 0x%8X )", dcv_AllRegInfo[dcv_BoardIndex][indexIn].ReadRestored );
      MemLogger.printf (" %s \n", InfoBuf);
      if( IgnoreTheWriteProtect( dcv_AllRegInfo[dcv_BoardIndex][indexIn].RegName ) ) {
         sprintf( InfoBuf, "   WriteProtect is ignored\n");
      }
      else sprintf( InfoBuf, "\n");
      MemLogger.printf (" %s \n", InfoBuf);      
   }
}




//-------------------------------------------------------
// Destructor
//-------------------------------------------------------

dcv_VX6RegisterTest::~dcv_VX6RegisterTest()
{}


//-------------------------------------------------------
// Test register on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void dcv_VX6RegisterTest::InitRegData()
{
   int32 Temp;
   int32 Temp1;
   int32 RestoredData;
   int   baseline = 5;
  
   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
   {
      for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
      {  //search through register array
        if ((dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _IGDATAB) || (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _IGDATAC) ||
            (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _IGDAT4) || (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _IGDAT16))
           {
             dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask = 0xFFFF;
             dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask = 0xFFFF;
           }
       if( (dcv_AllRegInfo[BoardIndex][RegIndex].RegName ==  _CTSOF4) || (dcv_AllRegInfo[BoardIndex][RegIndex].RegName ==  _CTSOF16) ||
           (dcv_AllRegInfo[BoardIndex][RegIndex].RegName ==  _CTSOFAB) || (dcv_AllRegInfo[BoardIndex][RegIndex].RegName ==  _CTSOFAC))
           {
             dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask = 0XFFFE;
             dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask  = 0XFFFE;
           }
       if (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == FALFSRP)
           {
            dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask = 0x1FF;
            dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask  = 0X1FF;
           }

        dcv_AllRegInfo[BoardIndex][RegIndex].WriteData = (WriteData & dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask) |
                                                         (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect);
        dcv_AllRegInfo[BoardIndex][RegIndex].ReadData  = (WriteData & dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask) &
                                                         (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect ^ dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask);
        
        if (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == PESTAT)
           {
            Temp = 0x33;
            Temp1 = dcv_AllRegInfo[BoardIndex][RegIndex].ReadData;
            dcv_AllRegInfo[BoardIndex][RegIndex].ReadData = Temp1 & Temp;
           }
        if ((dcv_AllRegInfo[BoardIndex][RegIndex].RegName == TSFREQM)||(dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _FCFREQM))
           {
            Temp = 0x7EFFF;
            Temp1 = dcv_AllRegInfo[BoardIndex][RegIndex].ReadData;
            dcv_AllRegInfo[BoardIndex][RegIndex].ReadData = Temp1 & Temp;
           }
        if (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == PPBUG)
           {
            Temp = 0x154;
            Temp1 = dcv_AllRegInfo[BoardIndex][RegIndex].ReadData;
            dcv_AllRegInfo[BoardIndex][RegIndex].ReadData = Temp1 & Temp;
           }
        if ( ev_ts->TesterHWConfig.GetBaseline() < baseline)
        {

            if (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == _FCSEGID)
               {
                Temp = 0x3;
                Temp1 = dcv_AllRegInfo[BoardIndex][RegIndex].ReadData;
                dcv_AllRegInfo[BoardIndex][RegIndex].ReadData = Temp1 & Temp;
               }

            if (dcv_AllRegInfo[BoardIndex][RegIndex].RegName == XSEGF)
               {
                Temp = 0xF;
                Temp1 = dcv_AllRegInfo[BoardIndex][RegIndex].ReadData;
                dcv_AllRegInfo[BoardIndex][RegIndex].ReadData = Temp1 & Temp;
               }
        }


         dcv_AllRegInfo[BoardIndex][RegIndex].WriteInit = (0x0 & dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask) |
                                                          (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect);
         dcv_AllRegInfo[BoardIndex][RegIndex].ReadInit  = (0x0 & dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask) &
                                                          (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect ^ dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask);
         RestoredData = tr_read_int(TPA_0, dcv_AllRegInfo[BoardIndex][RegIndex].RegName, ~0, &Temp); //read back data the first location

         dcv_AllRegInfo[BoardIndex][RegIndex].WriteRestored = (RestoredData & dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask) |
                                                              (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect);
         dcv_AllRegInfo[BoardIndex][RegIndex].ReadRestored  = (RestoredData & dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask) &
                                                              (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect ^ dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask);
      }
   }
}


//-------------------------------------------------------
// update all tester register elements in the structure
//-------------------------------------------------------

void dcv_VX6RegisterTest::UpdateWriteReadDataTestedReg()
{
   int Temp;
   int32 RestoredData;
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData = (WriteData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteMask) |
                                                            (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect);
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData  = (WriteData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask) &
                                                            (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect ^ dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask);
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteInit = (0x0 & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteMask) |
                                                            (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect);
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadInit  = (0x0 & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask) &
                                                            (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect ^ dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask);
   
   RestoredData = tr_read_int(TPA_0, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~0, &Temp); //read back data the first location
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored = (RestoredData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteMask) |
                                                                (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect);
   dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadRestored  = (RestoredData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask) &
                                                                (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect ^ dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask);
}


//-------------------------------------------------------
// set this register to the cross talk register
//-------------------------------------------------------

void dcv_VX6RegisterTest::SetRegData(int32 RegName)
{
   boolean FoundReg = FALSE;
   int Temp;
   
   for ( int RegIndex = 0; (RegIndex < dcv_SizeTestArray) && !FoundReg; RegIndex++ )
   {
      if(dcv_AllRegInfo[dcv_BoardIndex][RegIndex].RegName == RegName)
      {
         FoundReg = TRUE;
         dcv_AllRegInfo[dcv_BoardIndex][RegIndex].ReadInit  = (WriteData & dcv_AllRegInfo[dcv_BoardIndex][RegIndex].ReadMask) &
                                                  (dcv_AllRegInfo[dcv_BoardIndex][RegIndex].WriteProtect ^ dcv_AllRegInfo[dcv_BoardIndex][RegIndex].ReadMask);
         int32 RestoredData = tr_read_int(TPA_0, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~0, &Temp); //read back data the first location
         dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored = (RestoredData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteMask) |
                                                                      (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect);
         dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadRestored  = (RestoredData & dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask) &
                                                  (dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteProtect ^ dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask);
      }
   }
   
}



//-------------------------------------------------------
// Test all registers on a board type  base on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestReg()
{
 int InstIndex, FormatIndex;
   
 if (GetWriteData())
  for (int i = 0; i < 32; i = i + BitShift)
   {
     InitRegData();
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
     { 
      if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {  //search through register array
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {  //search through board instances array
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               {  //search through instances array
                  
                  if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  
                  if (pinInfo.isAvailable(dcv_Instance)) 
                      CheckReg();
               }
            }
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
         }
     }
     WriteData = (WriteData << BitShift) | BitOr;
   }
}


//-------------------------------------------------------
// Test only one register base on the information from test object
//-------------------------------------------------------

void dcv_VX6RegisterTest::TestSingleReg()
{
 int InstIndex, FormatIndex;
 if (GetWriteData())
  for (int i = 0; i < 32; i = i + BitShift)
   {
     InitRegData();
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      { 
      if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
            if ( TestRegister == dcv_AllRegInfo[BoardIndex][RegIndex].RegName)
            {  //search through register array
               dcv_RegIndex = RegIndex;
               dcv_BoardIndex = BoardIndex;
               dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
               
               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {  //search through board instances array
                  dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
                  {  //search through instances array
                     
                     if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                     dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                     
                     if(pinInfo.isAvailable(dcv_Instance))
                         CheckReg();
                  }
               }
               InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
            }
      }
     WriteData = (WriteData << BitShift) | BitOr;
    }
}

boolean dcv_VX6RegisterTest::GetWriteData()
{
  switch (genericEnum) {

   case VX6_RegisterDiagnostics::AllOnes:

     WriteData = 0x11111111;  BitShift = 32;  BitOr = 0;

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
   
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      { 
       if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
                //search through register array                    
            
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;          
            
            dcv_RegIndex   = RegIndex;
            dcv_BoardIndex = BoardIndex;
            
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {
                //search through board instances array
               
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               { //search through instances array
                  
                 if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}
                  
                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))                             
                  CheckCrossTalkOnBoardReg();
               }
            }
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
         }
      }
     WriteData = (WriteData << BitShift) | BitOr;
    }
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

     if(BoardId != CrossTalkBoardId)
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      { 
       if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;            
   
             //search through register array
            
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
            
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {  //search through board instances array
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               {  //search through instances array

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                  CheckCrossTalkOnOtherBoards();
               }
            }
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
         }
      }
     WriteData = (WriteData << BitShift) | BitOr;
   }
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
      for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      { 
        if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;
            
                //search through register array
            
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;


            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            if ( TestRegister == dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName)
            {
               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {
                  //search through board instances array
                  
                  dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
                  {              
                        //search through instances array

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                     dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                     //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                     CheckCrossTalkOnBoardReg();
                  }
               }
               InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
            }
         }  
      }
      WriteData = (WriteData << BitShift) | BitOr;
    }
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
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      {
       if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
       {   
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;
            
                //search through register array
            
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
         
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {               
               //search through board instances array
               
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               {
                  //search through instances array

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                  CheckCrossTalkAcrossBoardsReg();
               }
            } // end for ( InstIndex
            
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
            
         } // end for ( int RegIndex
         
       } // end if
      
     } // end for ( int BoardIndex
     WriteData = (WriteData << BitShift) | BitOr;
   }
   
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
    
     for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
      { 
       if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;            
            
                //search through register array
            
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
            
          
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            if ( TestRegister == dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName)
            {
               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {
                  //search through board instances array
                  dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
                  {
                     //search through instances array

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                     dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                     //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                     CheckCrossTalkAcrossBoardsReg();
                  }
               }
               InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
            }
         }  
      }
     WriteData = (WriteData << BitShift) | BitOr;
    }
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
   
    for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
    { 
      if(BoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][RegIndex].RegName) )
               continue;            
            
            //search through register array
            
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
            

            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].InstalledBoards;
            
            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {
               //search through board instances array
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               {                 
                  //search through instances array

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                  CheckCrossTalkAllOtherBoards();
               }
            }
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
         }
      }
    WriteData = (WriteData << BitShift) | BitOr;
  }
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
   WritePointer(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName);
   tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
   if (GetDACReg((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName))
     {
     for (int i = 0; i < PINS_PER_PE; i++)
       tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~i, InitData, 0);
     }
   else
     tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~0, InitData, 0);
   tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
}


//-------------------------------------------------------
// Clear out all instances of all registers
//-------------------------------------------------------

void dcv_VX6RegisterTest::ClearOutAllReg()
{
   for ( int BdCount = 0; BdCount < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BdCount++ )
   { 
      for ( int Index = 0; Index < dcv_ConfigInfo[BdCount][0].TestedRegs; Index++ )
      {  //search through register array to clear all registers
         WritePointer(dcv_AllRegInfo[BdCount][Index].RegName);
         tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
         tr_write_int(dcv_AllRegInfo[BdCount][Index].RegName, ~0, dcv_AllRegInfo[BdCount][Index].WriteInit, 0);
         tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
      }
   }
}


//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------
         
void dcv_VX6RegisterTest::CheckReg(char *Buffer)
{
   int32 Temp, ReadInst, LogData;
   char InfoBuf[256];
   
   MemLogger.setAttributeColumnTitle("Testing & Checking","");
   if (Buffer != NULL)
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
      sprintf(InfoBuf,"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));
   
   InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteInit);
   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);
   tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);  // Dummy read

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);
   
   if (simulateMode)
   {
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData;
   }
   else
   {
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
   }
   
   NumberOfTests++;
   Display( dcv_RegIndex, dcv_Instance );
   if( DebugMode ) {
      char tmp[ 256 ];
      sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
      MemLogger.printf( tmp );
   }
   if ( !MemLogger.equal(dcv_Instance, InfoBuf, LogData, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData)) 
   {
      breakOnFail->now(InfoBuf, ctx.SubTestTitle);
      NumberOfFails++;
   }
   
   sprintf(InfoBuf,"Checking other %s instances", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));
   for ( int DReg = 0; DReg < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].DoubleCount; DReg++) //checking double reg
   {
      
      for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++) //checking other instances
      {  //search through instances array and read back other instances
         ReadInst = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio ) + FormatIndex) ;
         if ((dcv_Instance != ReadInst) && pinInfo.isAvailable(ReadInst))
         {
            if (simulateMode)
            {
               LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadInit;
            }
            else
            {  
               LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~ReadInst, &Temp);
            }
            
            NumberOfTests++;
              if (!MemLogger.equal(ReadInst, InfoBuf, LogData, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadInit))
               {
               breakOnFail->now(InfoBuf, ctx.SubTestTitle);
               NumberOfFails++;
               }
         }
      }//FormatIndex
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
            tr_write_int(PointerArray[pointer].Pointer, ~0, 0x0, 0);
         else
            tr_write_int(PointerArray[pointer].Pointer, ~inst, 0x0, 0);
         break;
      }
}
//-------------------------------------------------------
// write the pointer first
//-------------------------------------------------------

void dcv_VX6RegisterTest::WritePointer(int32 Reg)
{
   const int kMemoryAddress = 0x0;  // memory address to use for memory registers
   boolean FoundPointer = FALSE;
   tr_write_int(CBALL, ~0, 0xb, 0);      //turn on write all and turn off auto increment
   for ( int PointerIndex = 0; (PointerIndex < PointerArraySize) && !FoundPointer; PointerIndex++)
   {
      if ( Reg == PointerArray[PointerIndex].Memory)
      { //CBALL is already set
         tr_write_int( PointerArray[PointerIndex].Pointer, ~0, kMemoryAddress, 0);
         FoundPointer = TRUE; //to break the loop
      }
   }
   tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
}


//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void dcv_VX6RegisterTest::WriteReg(char *Buffer)
{
   char InfoBuf[256];
   
   if (Buffer != NULL)
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
   sprintf(InfoBuf,"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));

   InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteInit);

   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);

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
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
      sprintf(InfoBuf,"Testing %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));
   
   if (simulateMode)
   {
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData;
   }
   else
   { 
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
   }
   
   NumberOfTests++;
   Display( dcv_RegIndex, dcv_Instance );
   if( DebugMode ) {
      char tmp[ 256 ];
      sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
      MemLogger.printf( tmp );
   }
   if (!MemLogger.equal(dcv_Instance, InfoBuf, LogData, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData))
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
   reg_names TestReg = (reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName;
   int32 ExpectedData;
   
   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int Index = 0; Index < dcv_SizeTestArray; Index++ )
   {
      if ( CrossTalkExceptionReg(dcv_AllRegInfo[dcv_BoardIndex][Index].RegName) )
         continue;
            
      
      sprintf(InfoBuf,"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][Index].RegName));
      ExpectedData = dcv_AllRegInfo[dcv_BoardIndex][Index].ReadInit;
           
      for ( int DReg = 0; DReg < dcv_AllRegInfo[dcv_BoardIndex][Index].DoubleCount; DReg++) //checking double reg
      {               
          
         for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][Index].FormatRatio; FormatIndex++) //checking other instances
         {
                   
                //search through instances array and read back other instances
         
            ReadInst = dcv_AllRegInfo[dcv_BoardIndex][Index].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][Index].FormatRatio ) + FormatIndex);
         
            if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[dcv_BoardIndex][Index].RegName == TestReg)) //skip reading tested instance
            {
               continue;
            }
           if ( ReadInst == FASCPER)
           {
                continue;
           }
           if (simulateMode && pinInfo.isAvailable(ReadInst))
           {
               LogData = ExpectedData;
           }
           else if (pinInfo.isAvailable(ReadInst))
           { 
              LogData = dcv_AllRegInfo[dcv_BoardIndex][Index].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][Index].RegName, ~ReadInst, &Temp);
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
               sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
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
// Add code here
   int32 Temp, ReadInst, LogData;
   char       InfoBuf[256];
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;   
   
   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int Index = 0; Index < dcv_SizeTestArray; Index++ )
   {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[dcv_BoardIndex][Index].RegName) )
               continue;
            

      sprintf(InfoBuf,"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][Index].RegName));
      ExpectedData = dcv_AllRegInfo[dcv_BoardIndex][Index].ReadInit;
      
      for ( int DReg = 0; DReg < dcv_AllRegInfo[dcv_BoardIndex][Index].DoubleCount; DReg++) //checking double reg
      {                  
         for ( int InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
         {                        
            //search through board instances array
            Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
            BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
            
            for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][Index].FormatRatio; FormatIndex++) //checking other instances
            {  //search through instances array and read back other instances

                
               ReadInst = dcv_AllRegInfo[dcv_BoardIndex][Index].RegFormat * ((BdInst * dcv_AllRegInfo[dcv_BoardIndex][Index].FormatRatio ) + FormatIndex);
               
               if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[dcv_BoardIndex][Index].RegName == TestReg)) //skip reading tested instance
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
               else  if (pinInfo.isAvailable(ReadInst))
               {
                  LogData = dcv_AllRegInfo[dcv_BoardIndex][Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[dcv_BoardIndex][Index].RegName, ~ReadInst, &Temp);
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
                  sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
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
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;

   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
   { 
      if(BoardId != BoardIds[BoardIndex] && CrossTalkBoardId == BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int Index = 0; Index < dcv_ConfigInfo[BoardIndex][0].TestedRegs; Index++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][Index].RegName) )
               continue;            
            
            sprintf(InfoBuf,"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[BoardIndex][Index].RegName));
            ExpectedData = dcv_AllRegInfo[BoardIndex][Index].ReadInit;
            
            for ( int DReg = 0; DReg < dcv_AllRegInfo[BoardIndex][Index].DoubleCount; DReg++) //checking double reg
            {              
         
               for ( int InstIndex = 0; InstIndex < dcv_ConfigInfo[BoardIndex][0].InstalledBoards; InstIndex++)
               {  //search through board instances array
                  Tpa    = dcv_ConfigInfo[BoardIndex][InstIndex].Tpa;
                  BdInst = dcv_ConfigInfo[BoardIndex][InstIndex].Inst;
                  
                  for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[BoardIndex][Index].FormatRatio; FormatIndex++) //checking other instances
                  {  //search through instances array and read back other instances                   
                     
                     ReadInst = dcv_AllRegInfo[BoardIndex][Index].RegFormat * ((BdInst * dcv_AllRegInfo[BoardIndex][Index].FormatRatio ) + FormatIndex);
                     
                     if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[BoardIndex][Index].RegName == TestReg)) //skip reading tested instance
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
                     else if (pinInfo.isAvailable(ReadInst))
                     {
                        LogData = dcv_AllRegInfo[BoardIndex][Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[BoardIndex][Index].RegName, ~ReadInst, &Temp);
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
                        sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
                        MemLogger.printf( tmp );
                     }
                     
                  }// go throught all instances
               }
            }
         }// go through the register array
   }
}


//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void dcv_VX6RegisterTest::ReadAllOtherBoardsReg(char *)
{
   int32      Temp, ReadInst, LogData;
   char       InfoBuf[256];
   reg_names  TestReg = (reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName;
   int32      ExpectedData;
   ev_tpa_num Tpa;
   int32      BdInst;

   MemLogger.setAttributeColumnTitle("Checking register","");
   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardIds)/sizeof(BoardIds[0]) ; BoardIndex++ )
   { 
      if(BoardId != BoardIds[BoardIndex] && dcv_ConfigInfo[BoardIndex][0].InstalledBoards !=0 )
         for ( int Index = 0; Index < dcv_ConfigInfo[BoardIndex][0].TestedRegs; Index++ )
         {
            if ( CrossTalkExceptionReg(dcv_AllRegInfo[BoardIndex][Index].RegName) )
               continue;            
             
            sprintf(InfoBuf,"Checking register %s", getname_from_regname((reg_names)dcv_AllRegInfo[BoardIndex][Index].RegName));
            ExpectedData = dcv_AllRegInfo[BoardIndex][Index].ReadInit;
            
            for ( int DReg = 0; DReg < dcv_AllRegInfo[BoardIndex][Index].DoubleCount; DReg++) //checking double reg
            {              

               for ( int InstIndex = 0; InstIndex < dcv_ConfigInfo[BoardIndex][0].InstalledBoards; InstIndex++)
               {  //search through board instances array
                  Tpa    = dcv_ConfigInfo[BoardIndex][InstIndex].Tpa;
                  BdInst = dcv_ConfigInfo[BoardIndex][InstIndex].Inst;
            
                  for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[BoardIndex][Index].FormatRatio; FormatIndex++) //checking other instances
                  {  //search through instances array and read back other instances
                     
                     ReadInst = dcv_AllRegInfo[BoardIndex][Index].RegFormat * ((BdInst * dcv_AllRegInfo[BoardIndex][Index].FormatRatio ) + FormatIndex);
                     
                     if ((ReadInst == dcv_Instance) && (dcv_AllRegInfo[BoardIndex][Index].RegName == TestReg)) //skip reading tested instance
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
                     else  if(pinInfo.isAvailable(ReadInst))
                     {
                        LogData = dcv_AllRegInfo[BoardIndex][Index].ReadMask & tr_read_int(Tpa, dcv_AllRegInfo[BoardIndex][Index].RegName, ~ReadInst, &Temp);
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
                        sprintf( tmp, "   LogData   = %10d( 0x%8X )\n", LogData, LogData );
                        MemLogger.printf( tmp );
                     }
                     
                  }// go throught all instances
               }
            }
         }// go through the register array
   }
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
// Search for register based on register name in case reg_limits[] fails to do so
//--------------------------------------------------------------------------------

boolean dcv_VX6RegisterTest::GetDACReg(int32 Reg)
{
  int ii;
  for (ii = 0; ii < RWRegArraySize; ii++)
    if (Reg == DACRWRegisters[ii])
      return TRUE;
  return FALSE;                                    /* token not found */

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
  char*  q;
  for (int n = 0; n < 4; n++) NoBUFArray[n] = 0;
    
  for (int i = 0; i < DiagInfoSize; i++)  {
    
    if (!strcmp(DiagInfo[i].board, "VXBUF"))  {
      q = strchr(DiagInfo[i].symbol,0) -1;
      if (q < DiagInfo[i].symbol) continue;
      switch(*q){
        case '0': VXBUFregister[0][NoBUFArray[0]++] = (reg_names)DiagInfo[i].index; break;
        case '1': VXBUFregister[1][NoBUFArray[1]++] = (reg_names)DiagInfo[i].index; break;
        case '2': VXBUFregister[2][NoBUFArray[2]++] = (reg_names)DiagInfo[i].index; break;
        case '3': VXBUFregister[3][NoBUFArray[3]++] = (reg_names)DiagInfo[i].index; break;
        default :                                                         break;
        }
      }
    }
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


