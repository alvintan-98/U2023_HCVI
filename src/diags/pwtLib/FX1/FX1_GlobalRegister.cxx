//#########################################################################################//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: vx6GlobalRegister.cxx
// Created: January 17, 2004
// Description: This vx6GlobalRegister.cxx contains all member functions for defined class
//              in $ms/include/VX6/vx6GlobalRegister.hxx
// History:
// 01/17/04  -htc-  VX6 for global registers testing.
//
//#########################################################################################//

#include "vx6GlobalRegister.hxx"
#include "diagFindFile.hxx"

//========================================================================================//
//            Local declaration to avoid duplicate
//========================================================================================//
   const char* BoardNames[] = {"GLOBFX","PECFX"};
   int32 WriteProtectIgnoredList[] = {IGDAT};

   int32 SkipTestGlobalReg[] = {TTMODE, TSSMODE, SEGEN, RESET, CBALL, DCMPSTS, SQSTOP, EXECMD };


   struct pointerStruct CrosstalkRegException[] = {
                                   { SQSA,         DPAIM0    },
                                   { SQSA,         DPAIM1    },
                                   { SQSA,         TSDLTSA   },
                                   { SQSO,         DPAIM0    },
                                   { SQSO,         DPAIM1    },
                                   { SQSO,         TSDLTSA   },
                                   { SQCN,         DPAIM0    },
                                   { SQCN,         DPAIM1    },
                                   { SQCN,         TSDLTSA   },
                                   { APGINS,       VREGX     },
                                   { APGINS,       VREGY     },
                                   { APGINS,       VREGZ     },
                                   { VREGX,        VREGY     },
                                   { VREGX,        VREGZ     },
                                   { LGPTR,        FLMYPTR   }
                                   };

   struct pointerStruct pointerArray[] = {
                                   { IGSTART,      IGDAT     },
                                   { IGSTART,      IGINS     },
                                   { CPMPTR,       APGINS    },
                                   { DPASTR,       DPAIM0    },
                                   { DPASTR,       DPAIM1    },
                                   { DPASTR,       SQSA      },
                                   { DPASTR,       SQSO      },
                                   { DPASTR,       SQCN      },
                                   { DPASTR,       TSDLTSA   },
                                   { IGSTKP,       IGSTK     },
                                   { CPMPTR,       TSCLTSA   },
                                   { DPASTR,       TSDLTSA   },
                                   { TSPLTSA,      TSPER     },
                                   { LGPTR,       _DLOGU0    },
                                   { LGPTR,       _DLOGU0_16 },
                                   { LGPTR,       _DLOGU1    },
                                   { LGPTR,       _DLOGU1_16 },
                                   { LGPTR,       _DLOGU2    },
                                   { LGPTR,       _DLOGU2_16 },
                                   { LGPTR,       _DLOGU3    },
                                   { LGPTR,       _DLOGU3_16 },
                                   { _CPMPTR16,   _DPACM16   },
                                   { _DPASTR16,   _DPAIM016  },
                                   { _DPASTR16,   _SQCN16    },
                                   { _DPASTR4,    _SQCN4     },
                                   { _DPASTR16,   _SQSA16    },
                                   { _DPASTR4,    _SQSA4     },
                                   { _DPASTR16,   _SQSO16    },
                                   { _DPASTR4,    _SQSO4     },
                                   { _DPASTR16,   _TSDLTSA16 },
                                   { _DPASTR16,   DPREC      },
                                   { _IGSTKP16,   _IGSTK16   },
                                   { _IGSTKP4,    _IGSTK4    },
                                   { _IGSTART16,  _IGDAT16   },
                                   { _IGSTART4,   _IGDAT4    },
                                   { _IGSTART16,  _IGINS16   },
                                   { _IGSTART4,   _IGINS4    },
                                   { _DPASTR4,    FADPM      },
                                   { FACPMA,      FACPM      },    //FACPMA is CPMPTR_D2
                                   { _CPMPTR16,   _TSCLTSA16 },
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

   int RegExceptionSize = { sizeof(CrosstalkRegException) / sizeof(CrosstalkRegException[0]) };
   int pointerArraySize = { sizeof(pointerArray) / sizeof(pointerArray[0]) };

//===============================================================================================
//          Main function to setup VX4GlobalRegisterTest
//
// This object will test all the registers from the base class register array dcv_AllRegInfo.
//================================================================================================

void runGlobalRegisterTest(vx6RegisterContext& VX6reg) {

  VX6GlobalRegisterTest regTest(VX6reg);

  regTest.SetupExecute();

  regTest.TestAllReg(); regTest.TestCrossTalkOnBoard();

  }



void runGlobalSingleRegisterTest(vx6RegisterContext& VX6reg) {

  VX6GlobalRegisterTest regTest(VX6reg);

  regTest.SetupExecute();

  regTest.TestSingleRegisterCrossTalkOnBoard();

  }


//-------------------------------------------------------
// Constructor
//-------------------------------------------------------

VX6GlobalRegisterTest::VX6GlobalRegisterTest(vx6RegisterContext& VX6reg): ctx(VX6reg),
   col(ctx.col),
   simulateMode(ctx.simulateMode),
   NumberOfFails(ctx.NumberOfFails[col]),
   NumberOfTests(ctx.NumberOfTests[col]),
   genericEnum(ctx.genericEnum[col]),
   genericInt(ctx.genericInt[col]),
   NotUseSkipList(ctx.NotUseSkipList),
   WriteData(0),
   BitShift(0),
   BitOr(0),
   TestRegister(ctx.TestRegister),
   DebugMode(ctx.DebugMode),
   MemLogger(ctx.MemLogger)
   {
   removeQuotes(ctx.BoardName[col], BoardName);
   }

void VX6GlobalRegisterTest::SetupExecute()
{
   char InfoBuf[256];
   breakOnFail = BreakOnFail::create();
   breakInTest = BreakInTest::create();

   MemLogger.set(HexFormat);
   tr_write_int(CBALL, ~0, 0x0000000A, 0); //turn off auto-increment and allpinwrite
   //Initialize dcv_ConfigInfo array
   for (int i = 0; i < VX6_MAX_BOARD_TYPE; i++)
      for (int j = 0; j < MAX_TESTER_PINS; j++)
      {
         strcpy(dcv_ConfigInfo[i][j].Board , "GLOBAL");
         dcv_ConfigInfo[i][j].BoardMaxItem = 0;
         dcv_ConfigInfo[i][j].NumberOfBoard = 0;
         dcv_ConfigInfo[i][j].TestedRegs = 0;
         dcv_ConfigInfo[i][j].Inst = 0;
         dcv_ConfigInfo[i][j].Tpa = (ev_tpa_num)(0x1);
      }
   // Clear CPM memory ( for VREGX,Y, Z test)
   tr_write_int(VREGX, ~0, 0, 0);
   tr_write_int(VREGY, ~0, 0, 0);
   tr_write_int(VREGZ, ~0, 0, 0);

   sprintf(InfoBuf,"Before Testing");
   breakInTest->now(InfoBuf, ctx.SubTestTitle);
   GetBoards();
   GetTestableReg();

}


//-------------------------------------------------------
// Check for existing board type
//-------------------------------------------------------

void VX6GlobalRegisterTest::GetBoards()
{
   int Cnt;

   for ( int Count = 0; Count < sizeof(BoardNames)/sizeof(BoardNames[0]) ; Count++ )
   {
      Cnt = 0;
      while( (Cnt < DiagInfoSize) && (strcmp(BoardNames[Count], DiagInfo[Cnt].board)) )
         Cnt++;

      if (Cnt < DiagInfoSize)
      {
               //initialze config array with installed instances only
               strcpy(dcv_ConfigInfo[Count][0].Board , DiagInfo[Cnt].board);
               dcv_ConfigInfo[Count][0].BoardMaxItem = 1;
               dcv_ConfigInfo[Count][0].Inst = 0;
               dcv_ConfigInfo[Count][0].Tpa = (ev_tpa_num)(0x1);
               dcv_ConfigInfo[Count][0].NumberOfBoard = 1;
      }
   }
}
//-------------------------------------------------------
// Determining number of registers to be tested as well as to calculate write and read data
//-------------------------------------------------------

void VX6GlobalRegisterTest::GetTestableReg()
{
   int Index = 0;
   dcv_SizeTestArray = 0;

   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
   {
      Index = 0;
      for ( int Count = 0; Count < DiagInfoSize ; Count++ )
      {
         if ( (!strcmp( dcv_ConfigInfo[BoardIndex][0].Board, DiagInfo[Count].board)) && //scan for registes on board
              ((DiagInfo[Count].base & 0xFF000000) != 0xD2000000) && //remove psuedo registers
              (DiagInfo[Count].write_mask & DiagInfo[Count].read_mask) && //remove read or write only registers
              (!SkipTestReg((int32)(reg_names)DiagInfo[Count].index) )) //remove exception registers
         {  //filtering out testable regs and stuff them into the RegInfo array
              dcv_AllRegInfo[BoardIndex][Index].RegName = (int32)((reg_names)DiagInfo[Count].index);

            {
               if(!strcmp(BoardNames[BoardIndex],"GLOBAL"))
               {
                  dcv_AllRegInfo[BoardIndex][Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : MAX_TESTER_PINS);
                  dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (MAX_TESTER_PINS/dcv_AllRegInfo[BoardIndex][Index].RegFormat);
                  dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (DiagInfo[Count].max_item);
                  dcv_AllRegInfo[BoardIndex][Index].DoubleCount  = 1;
                  dcv_AllRegInfo[BoardIndex][Index].FormatRatio  = ((dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem) < 1) ? (1) : (dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem);

                  if (WriteProtectIgnored( dcv_AllRegInfo[BoardIndex][Index].RegName ))
                  {
                     dcv_AllRegInfo[BoardIndex][Index].WriteProtect = 0;
                  }
                  else
                  {
                     dcv_AllRegInfo[BoardIndex][Index].WriteProtect = (DiagInfo[Count].wr_protect_bits);
                  }

                  dcv_AllRegInfo[BoardIndex][Index].WriteMask    = DiagInfo[Count].write_mask;
                  dcv_AllRegInfo[BoardIndex][Index++].ReadMask   = (DiagInfo[Count].read_mask & DiagInfo[Count].write_mask);
               }
             else
             {
                dcv_AllRegInfo[BoardIndex][Index].RegFormat    = (DiagInfo[Count].format > 0 ? DiagInfo[Count].format : MAX_TESTER_PINS);
                dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (MAX_TESTER_PINS/dcv_AllRegInfo[BoardIndex][Index].RegFormat);
                dcv_AllRegInfo[BoardIndex][Index].RegMaxItem   = (DiagInfo[Count].max_item);
                dcv_AllRegInfo[BoardIndex][Index].DoubleCount  = 1;
                dcv_AllRegInfo[BoardIndex][Index].FormatRatio  = ((dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem) < 1) ? (1) : (dcv_AllRegInfo[BoardIndex][Index].RegMaxItem / dcv_ConfigInfo[BoardIndex][0].BoardMaxItem);
                dcv_AllRegInfo[BoardIndex][Index].WriteProtect = (DiagInfo[Count].wr_protect_bits);
                dcv_AllRegInfo[BoardIndex][Index].WriteMask    =  DiagInfo[Count].write_mask;
                dcv_AllRegInfo[BoardIndex][Index++].ReadMask   = (DiagInfo[Count].read_mask & DiagInfo[Count].write_mask);
             }

            }

         }
      }
         dcv_ConfigInfo[BoardIndex][0].TestedRegs = Index;
   }
  }

//-------------------------------------------------------
// Test all registers on a board type  base on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void VX6GlobalRegisterTest::TestAllReg()
{
 int InstIndex, FormatIndex;
 if (GetWriteData())
  for ( int i = 0; i < 32; i = i + BitShift)
   {
   InitRegData();
   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
    {
      if(!strcmp( BoardName,BoardNames[BoardIndex]))
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {  //search through register array
            dcv_RegIndex = RegIndex;
            dcv_BoardIndex = BoardIndex;
            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].NumberOfBoard;

            for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
            {  //search through board instances array
               dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
               dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
               for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
               {  //search through instances array

                  if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                  dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                  //if (ev_ts->UserConfig.GetTesterChannel(0, dcv_Instance))
                 CheckReg();
               }
            }
            InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);

         }

     WriteData = (WriteData << BitShift) | BitOr;
    }
   }

}

//-------------------------------------------------------
// Test only one register base on the information from test object
//-------------------------------------------------------

void VX6GlobalRegisterTest::TestSingleReg()
{
 int InstIndex, FormatIndex;
 if (GetWriteData())
  for (int i = 0; i < 32; i = i + BitShift)
   {
    InitRegData();
    for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
     {
      if(!strcmp( BoardName,BoardNames[BoardIndex])&& dcv_ConfigInfo[BoardIndex][0].NumberOfBoard !=0)
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
            if ( TestRegister == dcv_AllRegInfo[BoardIndex][RegIndex].RegName)
            {  //search through register array
               dcv_RegIndex = RegIndex;
               dcv_BoardIndex = BoardIndex;
               dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
               dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].NumberOfBoard;

               for ( InstIndex = 0; InstIndex < dcv_InstancesSize; InstIndex++)
               {  //search through board instances array
                  dcv_Tpa    = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Tpa;
                  dcv_BdInst = dcv_ConfigInfo[dcv_BoardIndex][InstIndex].Inst;
                  for ( FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++)
                  {  //search through instances array

                     if (tr_sp->reset_flag != EVs_RUN_MODE) {InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored); RegistersReset();return;}

                     dcv_Instance = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio) + (FormatIndex));
                     CheckReg();
                  }
               }
               InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteRestored);
            }
     }
    WriteData = (WriteData << BitShift) | BitOr;
  }
}

boolean VX6GlobalRegisterTest::GetWriteData()
{
  switch (genericEnum) {

   case VX6_RegisterDiagnostics::AllOnes:

     WriteData = 0x11111111;  BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::AllZeros:

     WriteData = 0x00000000; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::Alternating_0F:

     WriteData = 0xF0F0F0F; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::Alternating_F0:

     WriteData = 0xF0F0F0F0; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::Alternating_5A:

     WriteData = 0x5A5A5A5A; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::Alternating_A5:

     WriteData = 0xA5A5A5A5; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::WalkingOne:

     WriteData = 0x1; BitShift = 1; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::WalkingZero:

     WriteData = 0x11111110; BitShift = 1; BitOr = 1;

     break;

   case VX6_RegisterDiagnostics::Alternating_96:

     WriteData = 0x96969696; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::Alternating_69:

     WriteData = 0x69696969; BitShift = 32; BitOr = 0;

     break;

   case VX6_RegisterDiagnostics::ByteBus:

    WriteData = genericInt >= TR_NO_INT ? 0x0 : genericInt; BitShift = 32; BitOr = 0;

    break;

   case VX6_RegisterDiagnostics::UserDefined:

    WriteData = genericInt >= TR_NO_INT ? 0x0 : genericInt; BitShift = 32; BitOr = 0;

    break;
   default:

     printf("Undefined pattern in Registers Test\n");

     return FALSE;
   }
  return TRUE;
}
//-------------------------------------------------------
// Filtering out not testable registers
//-------------------------------------------------------

boolean VX6GlobalRegisterTest::SkipTestReg(int32 Reg)
{
   if (NotUseSkipList)
      return FALSE;
   else
   {
      for ( int Count = 0; Count < sizeof(SkipTestGlobalReg)/sizeof(SkipTestGlobalReg[0]) ; Count++ )
      {
         if ( Reg == SkipTestGlobalReg[Count] )
         {
            return TRUE;
         }	// end if ...
      }
   }
   return FALSE;
}

//-------------------------------------------------------
// Test register on the information from the register array dcv_AllRegInfo
//-------------------------------------------------------

void VX6GlobalRegisterTest::InitRegData()
{
   int32 Temp;
   int32 RestoredData;

   for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
   {
      for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
      {  //search through register array
        if( dcv_AllRegInfo[BoardIndex][RegIndex].RegName ==  TSSOF){
           dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask = 0XFFFE;
           dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask  = 0XFFFE;
        }
         dcv_AllRegInfo[BoardIndex][RegIndex].WriteData = (WriteData & dcv_AllRegInfo[BoardIndex][RegIndex].WriteMask) |
                                                          (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect);
         dcv_AllRegInfo[BoardIndex][RegIndex].ReadData  = (WriteData & dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask) &
                                                          (dcv_AllRegInfo[BoardIndex][RegIndex].WriteProtect ^ dcv_AllRegInfo[BoardIndex][RegIndex].ReadMask);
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
// for igdat register
//-------------------------------------------------------

boolean VX6GlobalRegisterTest::WriteProtectIgnored(int32 Reg)
{
   for ( int Count = 0; Count < sizeof(WriteProtectIgnoredList)/sizeof(WriteProtectIgnoredList[0]) ; Count++ )
   {
      if ( Reg == WriteProtectIgnoredList[Count] )
      {
         return TRUE;
      }	// end if ...
   }
   return FALSE;
}

//-------------------------------------------------------
// write the pointer first
//-------------------------------------------------------

void VX6GlobalRegisterTest::WritePointer(int32 Reg)
{
   const int kMemoryAddress = 0x0;  // memory address to use for memory registers
   boolean FoundPointer = FALSE;
   tr_write_int(CBALL, ~0, 0xb, 0);      //turn on write all and turn off auto increment
   for ( int PointerIndex = 0; (PointerIndex < pointerArraySize) && !FoundPointer; PointerIndex++)
   {
      if ( Reg == pointerArray[PointerIndex].Memory)
      { //CBALL is already set
         tr_write_int( pointerArray[PointerIndex].Pointer, ~0, kMemoryAddress, 0);
         FoundPointer = TRUE; //to break the loop
      }
   }
   tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
}

//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void VX6GlobalRegisterTest::CheckReg(char *Buffer)
{
   int32 Temp, ReadInst, LogData;
   char InfoBuf[256];

   MemLogger.setAttributeColumnTitle("Testing & Checking","");
   if (Buffer != NULL)
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
      sprintf(InfoBuf,"Testing %s", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));

   InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteInit);
   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);
   tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);

   if (simulateMode)
   {
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData;
   }
   else
   {   // PATIQ bug
     for( int PATIBug = 0; PATIBug < pointerArraySize; PATIBug++)
       if(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName == pointerArray[PATIBug].Memory)
         {
           if (pointerArray[PATIBug].Pointer == LGPTR)
             tr_write_int(pointerArray[PATIBug].Pointer, ~0, 0x0, 0);
           else
             tr_write_int(pointerArray[PATIBug].Pointer, ~dcv_Instance, 0x0, 0);

           EVt_delay(16E-6, "Delay added", __FILE__, __LINE__); // Add delay time
           tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
           break;
         }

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

   sprintf(InfoBuf,"Checking other %s instances", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));
   for ( int DReg = 0; DReg < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].DoubleCount; DReg++) //checking double reg
   {

      for ( int FormatIndex = 0; FormatIndex < dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio; FormatIndex++) //checking other instances
      {  //search through instances array and read back other instances
         ReadInst = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegFormat * ((dcv_BdInst * dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].FormatRatio ) + FormatIndex) ;
         breakInTest->now(InfoBuf, ctx.SubTestTitle);

         if ((dcv_Instance != ReadInst))
         {
            if (simulateMode)
            {
               LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadInit;
            }
            else
            {   // PATIQ bug
               for( int PATIBug1 = 0; PATIBug1 < pointerArraySize; PATIBug1++)
                  if(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName == pointerArray[PATIBug1].Memory)
                    {
                     if (pointerArray[PATIBug1].Pointer == LGPTR)
                        tr_write_int(pointerArray[PATIBug1].Pointer, ~0, 0x0, 0);
                     else
                        tr_write_int(pointerArray[PATIBug1].Pointer, ~dcv_Instance, 0x0, 0);
                     EVt_delay(16E-6, "Delay added", __FILE__, __LINE__); // Add delay time
                     tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~ReadInst, &Temp);
                     break;
                    }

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
// Clear out all instances of an interested register
//-------------------------------------------------------

void VX6GlobalRegisterTest::InitTestedReg(int32 InitData)
{
   WritePointer(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName);
   tr_write_int(CBALL, ~0, 0x3, 0);      //turn on write all
   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~0, InitData, 0);
   tr_write_int(CBALL, ~0, 0x2, 0);      //turn off write all
}
//-------------------------------------------------------
// Destructor
//-------------------------------------------------------

VX6GlobalRegisterTest::~VX6GlobalRegisterTest()
{}

//*******************************************************//
//*******************************************************//
//                                                       //
//          Cross talk test member functions             //
//                                                       //
//*******************************************************//
//*******************************************************//

//-------------------------------------------------------
// Test cross talk on board by writing to a register and reading back all others
// All register will be tested as described
//-------------------------------------------------------

void VX6GlobalRegisterTest::TestCrossTalkOnBoard()
{
 int InstIndex, FormatIndex;
 if (GetWriteData())
  for ( int i = 0; i < 32; i = i + BitShift)
   {
    InitRegData();

    for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
     {
      if(!strcmp(BoardName,BoardNames[BoardIndex]) && dcv_ConfigInfo[BoardIndex][0].NumberOfBoard !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {

            dcv_RegIndex   = RegIndex;
            dcv_BoardIndex = BoardIndex;

            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].NumberOfBoard;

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
// Test cross talk on board by writing to a register and reading back all others
// All register will be tested as described
//-------------------------------------------------------

void VX6GlobalRegisterTest::TestSingleRegisterCrossTalkOnBoard()
{
 int InstIndex, FormatIndex;
 if (GetWriteData())
  for ( int i = 0; i < 32; i = i + BitShift)
   {
    InitRegData();
    for ( int BoardIndex = 0; BoardIndex < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BoardIndex++ )
     {
      if(!strcmp(BoardName,BoardNames[BoardIndex]) && dcv_ConfigInfo[BoardIndex][0].NumberOfBoard !=0 )
         for ( int RegIndex = 0; RegIndex < dcv_ConfigInfo[BoardIndex][0].TestedRegs; RegIndex++ )
         {
          if ( TestRegister == dcv_AllRegInfo[BoardIndex][RegIndex].RegName)
           {
            dcv_RegIndex   = RegIndex;
            dcv_BoardIndex = BoardIndex;

            dcv_SizeTestArray = dcv_ConfigInfo[dcv_BoardIndex][0].TestedRegs;
            dcv_InstancesSize = dcv_ConfigInfo[dcv_BoardIndex][0].NumberOfBoard;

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
     }
    WriteData = (WriteData << BitShift) | BitOr;
   }
}

//----------------------------------------------------------------------------
// Check if Reg si a crosstalk exception register
//
//	Input:  Reg   - Register in question
//
//	Return: TRUE  - Is an exception register and should not be tested
//		FALSE - To be tested
//----------------------------------------------------------------------------

boolean VX6GlobalRegisterTest::CrossTalkExceptionReg(int32 Reg, int32 Reg1)
{
  for ( int i = 0; i < RegExceptionSize; i++)
  if (((Reg == CrosstalkRegException[i].Pointer)&&(Reg1 == CrosstalkRegException[i].Memory))
     || ((Reg == CrosstalkRegException[i].Memory)&&(Reg1 == CrosstalkRegException[i].Pointer)))
        return TRUE;

   return FALSE;


}
//-------------------------------------------------------
// write and read back the register as well as read back all other registers on board to check for cross talk
//-------------------------------------------------------

void VX6GlobalRegisterTest::CheckCrossTalkOnBoardReg()
{
         ClearOutAllReg();
         WriteReg();
         ReadReg();
         ReadInternalReg();
}

//-------------------------------------------------------
// Clear out all instances of all registers
//-------------------------------------------------------

void VX6GlobalRegisterTest::ClearOutAllReg()
{
   for ( int BdCount = 0; BdCount < sizeof(BoardNames)/sizeof(BoardNames[0]) ; BdCount++ )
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

void VX6GlobalRegisterTest::WriteReg(char *Buffer)
{
   char InfoBuf[256];

   if (Buffer != NULL)
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
   sprintf(InfoBuf,"Testing %s", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));

   InitTestedReg(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteInit);

   breakInTest->now(InfoBuf, ctx.SubTestTitle);

   tr_write_int(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].WriteData, 0);

}

//-------------------------------------------------------
// write and read back the register
//-------------------------------------------------------

void VX6GlobalRegisterTest::ReadReg(char *Buffer)
{
   int32 Temp,LogData;
   char InfoBuf[256];

   MemLogger.setAttributeColumnTitle("Testing & Checking","");

   if (Buffer != NULL)
      sprintf(InfoBuf,"%s", EV_NS(Buffer));
   else
      sprintf(InfoBuf,"Testing %s", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName));

   if (simulateMode)
   {
      LogData = dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].ReadData;
   }
   else
   {
     for( int PATIBug = 0; PATIBug < pointerArraySize; PATIBug++)
       if(dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName == pointerArray[PATIBug].Memory)
         {if (pointerArray[PATIBug].Pointer == LGPTR)
           tr_write_int(pointerArray[PATIBug].Pointer, ~0, 0x0, 0);
          else
           tr_write_int(pointerArray[PATIBug].Pointer, ~dcv_Instance, 0x0, 0);
          EVt_delay(16E-6, "Delay added", __FILE__, __LINE__); // Add delay time
          tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName, ~dcv_Instance, &Temp);
          break;
         }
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
//-------------------------------------------------------
// read back all registers expecting value 0x0 except the tested one
//-------------------------------------------------------

void VX6GlobalRegisterTest::ReadInternalReg(char *)
{
   int32 Temp, ReadInst, LogData;
   char InfoBuf[256];
   reg_names TestReg = (reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName;
   int32 ExpectedData;

   MemLogger.setAttributeColumnTitle("Checking other register","");
   for ( int Index = 0; Index < dcv_SizeTestArray; Index++ )
   {
      if ( CrossTalkExceptionReg( TestReg,dcv_AllRegInfo[dcv_BoardIndex][Index].RegName ))
          continue;

      sprintf(InfoBuf,"Checking register %s", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][Index].RegName));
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
           if (simulateMode)
            {
               LogData = ExpectedData;
            }
            else
            {
              for( int PATIBug = 0; PATIBug < pointerArraySize; PATIBug++)
                if(dcv_AllRegInfo[dcv_BoardIndex][Index].RegName == pointerArray[PATIBug].Memory)
                  {tr_write_int(pointerArray[PATIBug].Pointer, ~dcv_Instance, 0x0, 0); break; }
               LogData = dcv_AllRegInfo[dcv_BoardIndex][Index].ReadMask & tr_read_int(dcv_Tpa, dcv_AllRegInfo[dcv_BoardIndex][Index].RegName, ~ReadInst, &Temp);
            }

            NumberOfTests++;

            if (!MemLogger.equal(ReadInst, InfoBuf, LogData, ExpectedData))
            {
               breakOnFail->now(InfoBuf, ctx.SubTestTitle);
               NumberOfFails++;
            }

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
// reset timing sub system and reload spac dac values
//-------------------------------------------------------

void VX6GlobalRegisterTest::RegistersReset()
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



void VX6GlobalRegisterTest::Display( const int32 indexIn, int32 Instance )
{
   char  InfoBuf[ 512 ];

   if( DebugMode ) {
      sprintf( InfoBuf, "\n   RegName       = %s", name_from_regname((reg_names)dcv_AllRegInfo[dcv_BoardIndex][dcv_RegIndex].RegName) );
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
      if( WriteProtectIgnored( dcv_AllRegInfo[dcv_BoardIndex][indexIn].RegName ) ) {
         sprintf( InfoBuf, "   WriteProtect is ignored\n");
      }
      else sprintf( InfoBuf, "\n");
      MemLogger.printf (" %s \n", InfoBuf);
   }
}

//--------------------------------------------------------------------------------
// Search for register name based on register in case reg_limits[] fails to do so
//--------------------------------------------------------------------------------

const char* VX6GlobalRegisterTest::name_from_regname(reg_names reg)
{
  int iii;
  for (iii = 0; iii < DiagInfoSize; iii++)
    if (reg == (reg_names)DiagInfo[iii].index)
      return DiagInfo[iii].symbol;
  return("UNKNOWN");
}
