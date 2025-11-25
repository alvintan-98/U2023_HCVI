////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  RegCaptureTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060307  htc  Rev. 1.0  Created from PecFx_PatCpmRegSendTest.cpp
//          060320 -mpb- Rev. 1.1  SPR 105949 - Broke into sub-tests.
//          060809 -mpb- Rev. 1.2  SPR 107986 - Corrected problem with Address Integrity Test #1.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "RegCapMem.hxx"
#include "RegCapMem.mid"
#include <checker_dlog.hxx>
#include "diagPinInfo.hxx"
#include <diagOpVar.hxx>

// Local Utilities

#define UpperHDPins 512
using namespace DCV;
//------------------------------------------------------------------------------
namespace
{
    int GenericInt_arg[2]    = {TR_NO_INT, TR_NO_INT};
    tr_float_t GenericFloat_arg[2] = {0.0, 0.0};
    int NumberOfTests_arg[2] = {0, 0};
    int NumberOfFails_arg[2] = {0, 0};
}
//------------------------------------------------------------------------------
tm_rslt RegCapMem::Execute( void )
{
	DiagCriteriaInt log;
#if 0
   EVt_global_result = NO_TEST;
#endif
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   boolean*                            FPGA_RevReg_arg      = ( boolean* )FPGA_RevReg.GetArray(); 
   boolean*                            FPGA_DataBus_arg     = ( boolean* )FPGA_DataBus.GetArray(); 
   boolean*                            Send_Memory_Data_arg = ( boolean* )Send_Memory_Data.GetArray(); 
   boolean*                            Send_Memory_Addr_arg = ( boolean* )Send_Memory_Addr.GetArray();
   boolean*                            Capture_Memory_Data_arg = ( boolean* )Capture_Memory_Data.GetArray(); 
   boolean*                            Capture_Memory_Addr_1_arg = ( boolean* )Capture_Memory_Addr_1.GetArray(); 
   boolean*                            Capture_Memory_Addr_2_arg = ( boolean* )Capture_Memory_Addr_2.GetArray(); 
#if 0
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
#endif
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
   int column = 0;
   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests        = 0;
   TotalFails        = 0;
   char title[256];
   const int       MAX_ADDRESS_TEMP     = 64;
   char            msgBuff[2048];
   //int	           pecSlot		= 0;
   int	           pinNum, pecNum, i;
   int	           Head                 = 0;
   int             maxAddress           = MAX_ADDRESS_TEMP;    //used to set depth of memory test
   int32           pin_mem_data;
   int32           mem_addr             = 0;
   int32           mem_value            = 0;
   int32           mem_data             = 0;
   int32           mem_addr1            = 0;
   DiagOpVar       PmMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   
   DiagPinInfo pinInfo(Head,PinUT);
#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckRegCaptMem");
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0,0xE);
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   
   for (column = 0; column < number_of_columns; column++){


      //////////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      /////////////////////////////////////////////////////////////////////////////////////////////
      
      if (!TestEnable_arg[column]) continue;
#if 0
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif

      //////////////////////////////////////////////////////////////////////////////////////////////
      // Test RegCapMem 
      //////////////////////////////////////////////////////////////////////////////////////////////
      DLog.Printf ("    Pec_Fx REGISTER CAPTURE Memory Test \n");
      
      ////////////////////////////////////////////////////////////////
      // Print out test name and check if test should run
      ////////////////////////////////////////////////////////////////
      if (ev_ts->TesterHWConfig.GetBaseline() < 1) //exit if baseline <1
      {
         DLog.Printf ("    PecFx Board baseline is 0 \n");
         DLog.Printf ("    PecFx_RegCapMem SKIPPED. \n");
#if 0
         EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif
      }
      ///////////////////////////////////////////////////////////////////////////
      // Perform RESET
      ///////////////////////////////////////////////////////////////////////////
      tr_write_int(RESET, ~0, 0x4000000,0); 
      tr_write_int(FCMASKA, ~0, 0xffffffff, 0);
      int entries = Entries(pinInfo,0 ); // All board type
      ///////////////////////////////////////////////////////////////////////////
      // Reads the REGISTER CAPTURE FPGA REVISION REGISTER and displays revision in hex format
      // Note: This test is run during Factory Test mode of operation only
      ///////////////////////////////////////////////////////////////////////////
      if (FPGA_RevReg_arg[column] || (PmMode.Boolean()))
      {
         DLog.DispSubTitle("PecFx Register/Capture FPGA REVISION REGISTER Test");
         DLog.setTestIDIncrement(0);
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            pinNum = pinAvailable(pinInfo, i,0);
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pecNum = pinNum / PINS_PER_PE;
            //pecSlot = PinToTestHeadSlot(pinNum);
            
#if 0
            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
            else
               printf(".");
#endif
             sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
             log.dlog_printf(msgBuff);
            // READ FPGA REV
            pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, REGREV, ~(pinNum % UpperHDPins), 0) : 0xF; 
            sprintf (msgBuff, "    REGISTER/CAPTURE FPGA Revision = %d (0x%.4X)", pin_mem_data, pin_mem_data);
            
            // Fail if FPGA rev less than 0xE
            if (!DLog.Above(pinNum, pin_mem_data, 0xE, msgBuff))
            {
               strcat(msgBuff, " - Halt On Error!");
               DLog.HaltOnError(msgBuff);
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               strcat(msgBuff, " - Halt On Test!");
               DLog.HaltOnTest(msgBuff);
               NumberOfTests_arg[column]++;
            }
         }  //pin loop
         //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (FPGA_RevReg_Test || (PmMode.Boolean()))
      
      // ------------------------------------------------------------------------------------------------------
      // R/C FPGA Data Bus Integrity Test
      // Note: This test is always run
      //
      // Verifies R/C FPGA is working by writing to its test register
      // Verifies bus interface between R/C FPGA and B/I FPGA
      // ------------------------------------------------------------------------------------------------------
      
      if (FPGA_DataBus_arg[column])
      {
         DLog.DispSubTitle("PecFx Register/Capture FPGA Data Bus Integrity Test");
         DLog.setTestIDIncrement(0);
         
         int z;
         for (z = 0; z <= 5; z++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            if (z == 0) mem_value = 0x12345678; 
            if (z == 1) mem_value = 0x00000000; 
            if (z == 2) mem_value = 0xffffffff; 
            if (z == 3) mem_value = 0x55555555;
            if (z == 4) mem_value = 0xAAAAAAAA;
            if (z == 5) mem_value = 0x00000000; 
            
            for (i = 0; i < entries; i++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pinNum = pinAvailable(pinInfo, i,0);
               if ((pinNum % PINS_PER_PE) != 0) continue;
               
               pecNum = pinNum / PINS_PER_PE;
               //pecSlot = PinToTestHeadSlot(pinNum);
               
               if (z == 0)
               {
#if 0
                  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                     printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                  else
                     printf(".");
#endif
                  sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                  log.dlog_printf(msgBuff);
               }
               
               tr_write_int(REGTEST, ~(pinNum % UpperHDPins), mem_value,0); 
               pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0,REGTEST, ~(pinNum % UpperHDPins),0) : mem_value; 
               
               sprintf (msgBuff, "        R/C FPGA Test-Register read Read= 0x%.8X, Expected= 0x%.8X", pin_mem_data, mem_value);
               if (!DLog.Equal(pinNum, pin_mem_data, mem_value, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }  //pin loop
         }
         //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (FPGA_DataBus)
      
      //ALL REGISTER MEMORY TESTS
      // ------------------------------------------------------------------------------------------------------
      // REGISTER Memory Data Integrity Test - Internal RC FPGA Memory test
      // Note: This test is always run
      //
      // Quick test writes patterns to register memory to verify data integrity
      // Writes Register memory across all channels and reads it back -  up to address 256 of Register Mem
      // Register memory is FFF deep x 16 bits (64Kx16bits)
      // ------------------------------------------------------------------------------------------------------
      
      if (Send_Memory_Data_arg[column])
      {
         DLog.DispSubTitle("PecFx Register/Send Memory Data Integrity Test");
         DLog.setTestIDIncrement(0);
         
         int k;
         for (k = 0; k <= 3; k++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            if (k == 0) mem_value = 0xffff; //writes all ones
            if (k == 1) mem_value = 0x0000; // writes all zeroes
            if (k == 2) mem_value = 0x1515; // writes all 01s
            if (k == 3) mem_value = 0x2A2A; // writes all 10s
            
            for (i = 0; i < entries; i++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pinNum = pinAvailable(pinInfo, i,0);
               if ((pinNum % PINS_PER_PE) != 0) continue;
               
               pecNum = pinNum / PINS_PER_PE;
               //pecSlot = PinToTestHeadSlot(pinNum);
               
               if (k == 0)
               {
#if 0
                  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                     printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                  else
                     printf(".");
#endif
                   sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                   log.dlog_printf(msgBuff);
               }
               
               // Write register memory
               for (mem_addr = 0; mem_addr < 256 ; mem_addr = mem_addr + 1)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  tr_write_int(REGADDR, ~(pinNum % UpperHDPins), mem_addr,0); // mem pointer address
                  tr_write_int(REGDATA, ~(pinNum % UpperHDPins), mem_value,0); // write address=data into memory
               }
               
               // Read Back from Register Memory
               for (mem_addr = 0; mem_addr < 256; mem_addr = mem_addr + 1) 
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  tr_write_int(REGADDR, ~(pinNum % UpperHDPins), mem_addr, 0); // mem pointer
                  pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, REGDATA, ~(pinNum % UpperHDPins), 0) : mem_value; //read mem_data
                  
                  sprintf(msgBuff,"        Register Memory read pin %x at location %x = %x, expected %x", pinNum, mem_addr, pin_mem_data, mem_value);
                  if (!DLog.Equal(pinNum, pin_mem_data, mem_value, msgBuff))
                  {
                     strcat(msgBuff, " - Halt On Error!");
                     DLog.HaltOnError(msgBuff);
                     NumberOfTests_arg[column]++;
                     NumberOfFails_arg[column]++;
                  }
                  else
                  {
                     strcat(msgBuff, " - Halt On Test!");
                     DLog.HaltOnTest(msgBuff);
                     NumberOfTests_arg[column]++;
                  }
                  
               }
            }  //pin loop
         }
         //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (Send_Memory_Data)
      
      // ------------------------------------------------------------------------------------------------------
      // REGISTER Memory Address Integrity Test - Internal RC FPGA Memory test
      // Note: This test is always run
      //
      // Writes Address=Data to verify data and address integrity (FFF deep currently = 4K)
      // Register memory is FFF deep x 16 bits (4Kx16bits) = 64Kb
      // ------------------------------------------------------------------------------------------------------
      if (Send_Memory_Addr_arg[column])
      {
         DLog.DispSubTitle("PecFx Register/Send Memory Address Integrity Test");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            pinNum = pinAvailable(pinInfo, i,0);
            if ((pinNum % PINS_PER_PE) != 0) continue;
            
            pecNum = pinNum / PINS_PER_PE;
            //pecSlot = PinToTestHeadSlot(pinNum);
            
#if 0
            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
            else
               printf(".");
#endif
            sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
            log.dlog_printf(msgBuff);
            // Write Register Memory
            for (mem_addr = 0; mem_addr < 0xfff; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(REGADDR, ~(pinNum % UpperHDPins), mem_addr, 0); // mem pointer address
               tr_write_int(REGDATA, ~(pinNum % UpperHDPins), mem_addr, 0); //write address=data into memory
            }
            
            // Read Back from Register Memory
            for (mem_addr = 0; mem_addr < 0xfff; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(REGADDR, ~(pinNum % UpperHDPins), mem_addr, 0); // mem pointer
               pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, REGDATA, ~(pinNum % UpperHDPins), 0) : mem_addr; //read mem_data
               
               sprintf(msgBuff,"        Register Memory read pin %x at location %x = %x, expected %x", pinNum,mem_addr, pin_mem_data, mem_addr);
               if (!DLog.Equal(pinNum, pin_mem_data, mem_addr, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
               
            }
         }  //pin loop
         //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (Send_Memory_Addr)
      
      //ALL CAPTURE TESTS   
      // ------------------------------------------------------------------------------------------------------
      // CAPTURE Memory Data Integrity Test - DDR1 SDRAM TEST
      // Note: This test is always run
      //
      // Quick test writes patterns to capture memory to verify data integrity
      // Writes Capture memory across all channels and reads it back - writes from 0x0 to 0xFF
      // Capture memory is FFFFFF deep x 16 bits (16Mx16bits=256Mb)
      // NOTE: Burst of 4 writes at a time to DDR1 SDRAM is necessary!
      // ------------------------------------------------------------------------------------------------------
      if (Capture_Memory_Data_arg[column])
      {
         DLog.DispSubTitle("PecFx Capture Memory Data Integrity Test");
         DLog.setTestIDIncrement(0);
         
         int k;
         for (k = 0; k <= 7; k++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            if (k == 0) mem_value = 0xFFFF;
            if (k == 1) mem_value = 0x0000; 
            if (k == 2) mem_value = 0x5555; 
            if (k == 3) mem_value = 0xAAAA; 
            if (k == 4) mem_value = 0x00FF;  
            if (k == 5) mem_value = 0xFF00;
            if (k == 6) mem_value = 0x1234;
            if (k == 7) mem_value = 0x0000; 
            
            for (i = 0; i < entries; i++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pinNum = pinAvailable(pinInfo, i,0);
               if ((pinNum % PINS_PER_PE) != 0) continue;
               
               pecNum = pinNum / PINS_PER_PE;
               //pecSlot = PinToTestHeadSlot(pinNum);
               
               if (k == 0)
               {
#if 0
                  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                     printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                  else
                     printf(".");
#endif
                   sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                   log.dlog_printf(msgBuff);
               }
               
               // WRITE capture memory
               // Set capture memory pointer to zero (it auto increments)
               tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), 0x0, 0); // mem pointer address
               
               for (mem_addr = 0; mem_addr < 0x100 ; mem_addr = mem_addr + 1)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  //tr_write_int(CAPDATA, ~i, mem_value); 
                  tr_write_int(CAPDATA, ~(pinNum % UpperHDPins), mem_value, 0); 
                  //WaitmSec(captureDelay);
               }
               
               // READ Back from CAPTURE Memory
               // Set capture memory pointer to zero (it auto increments)
               tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), 0x0, 0); // mem pointer address
               
               for (mem_addr = 0; mem_addr < 0x100; mem_addr = mem_addr + 1) 
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, CAPDATA,~(pinNum % UpperHDPins),0) : mem_value; //read mem_data
                  
                  sprintf (msgBuff, "        Capture Memory read from 0x%x, Read= 0x%.4X, Expected= 0x%.4X", mem_addr, pin_mem_data, mem_value);
                  if (!DLog.Equal(pinNum, pin_mem_data, mem_value, msgBuff))
                  {
                     strcat(msgBuff, " - Halt On Error!");
                     DLog.HaltOnError(msgBuff);
                     NumberOfTests_arg[column]++;
                     NumberOfFails_arg[column]++;
                  } 
                  else
                  {
                     strcat(msgBuff, " - Halt On Test!");
                     DLog.HaltOnTest(msgBuff);
                     NumberOfTests_arg[column]++;
                  }
               }
            }  //pin loop
         }
        // if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (Capture_Memory_Data)
      
      // ------------------------------------------------------------------------------------------------------
      // CAPTURE Memory Address Integrity Test #1 - DDR1 SDRAM TEST
      // Note: This test is always run 
      //
      // Writes Address=Data to verify data and address integrity 
      // Writes up to address 0x10000 = 64K (max data width)
      // Capture memory is (FFFFFF) 24 bits deep x 16 data bits (16Mx16bits=256Mb)
      // NOTE: Burst of 4 writes at a time to DDR1 SDRAM is necessary!
      //
      // Execution time: 1.6 seconds/board in Testscape
      // ------------------------------------------------------------------------------------------------------
      if (Capture_Memory_Addr_1_arg[column])
      {
         DLog.DispSubTitle("PecFx Capture Memory Address Integrity Test #1 (Address=Data Test)");
         DLog.setTestIDIncrement(0);
         
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            pinNum = pinAvailable(pinInfo, i,0);
            if ((pinNum % PINS_PER_PE) != 0) continue;    	        
            pecNum = pinNum / PINS_PER_PE;
            //pecSlot = PinToTestHeadSlot(pinNum);
            
#if 0
            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
            else
               printf(".");
#endif
             sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
             log.dlog_printf(msgBuff);
            // WRITE Capture Memory
            // Set capture memory pointer to zero (it auto increments)
            tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), 0x0, 0);
            
            for (mem_addr = 0; mem_addr < 0x10000; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(CAPDATA, ~(pinNum % UpperHDPins), mem_addr, 0); //write address=data into memory
               //WaitmSec(captureDelay);
            }
            
            // READ Capture Memory
            // Set capture memory pointer to zero (it auto increments)
            tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), 0x0, 0); 
            for (mem_addr = 0; mem_addr < 0x10000; mem_addr++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, CAPDATA, ~(pinNum % UpperHDPins), 0) : mem_addr; //read mem_data
               
               //WaitmSec(captureDelay);
               sprintf (msgBuff, "        Capture Memory read from 0x%x, Read= 0x%.4X, Expected= 0x%.4X", mem_addr, pin_mem_data, mem_addr);
               
               if (!DLog.Equal(pinNum, pin_mem_data, mem_addr, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }  //pin loop
         //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         log.dlog_printf("\n");
         DLog.setTestIDIncrement(1);
      }  //if (Capture_Memory_Addr_1)
      
      // ------------------------------------------------------------------------------------------------------
      // CAPTURE Memory Address Integrity Test #2a - LONG
      // Note: This test is run during Factory Test mode of operation only
      //
      // Slides a one through the address pointer and writes data in 64K locations each time 
      //  (data = (0..65512) + (0..23))
      // First writes to all locations, then reads back all locations
      // Starts at address 64K to prevent data overlap (previous test verifies up to this point)
      //
      // Capture memory is (FFFFFF) 24 bits deep x 16 data bits (16Mx16bits=256Mb)
      // NOTE: Burst of 4 writes at a time to DDR1 SDRAM is necessary!
      //
      // Execution time: 13 seconds/board in Testscape
      // ------------------------------------------------------------------------------------------------------
      if (Capture_Memory_Addr_2_arg[column])
      {
         int j, aa;
         DLog.setTestIDIncrement(0);
         if ((PmMode.Boolean()))
         {
            DLog.DispSubTitle("PecFx Capture Memory Address Integrity Test #2a (Extended Long Sliding Address)");
            
            for (i = 0; i < entries; i++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pinNum = pinAvailable(pinInfo, i,0);
               if ((pinNum % PINS_PER_PE) != 0) continue;
               
               pecNum = pinNum / PINS_PER_PE;
               //pecSlot = GetSlotNum(pecNum);
               
#if 0
               if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                  printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
               else
                  printf(".");
#endif
                sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
                log.dlog_printf(msgBuff);
               // WRITE CYCLE -----------------------------------------------------------------------------
               mem_addr = 0;
               for (j = 16; j <= 23; j++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  
                  mem_addr = 1 << j; // writes a sliding one through the address
                  if ((mem_addr % 4) !=0) continue; // skip if address is not a multiple of 4
                  
                  // Write starting address
                  tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), mem_addr, 0);
                  
                  // Write data 64K in locations without incrementing pointer (auto increment)
                  for (aa = 0; aa < 65512; aa++)
                  {
                     if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                     
                     mem_data = aa + j; 
                     tr_write_int(CAPDATA, ~(pinNum % UpperHDPins), mem_data, 0); 
                  }
               }
               
               // READBACK CYCLE -------------------------------------------------------------------------
               for (j = 16; j <= 23; j++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  
                  mem_addr = 1 << j; // writes a sliding one through the address
                  if ((mem_addr % 4) !=0 ) continue; // skip if address is not a multiple of 4
                  
                  // Write starting address
                  tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), mem_addr, 0);
                  
                  // Read data to 64K locations without incrementing pointer (auto increment)
                  for (aa = 0; aa < 65512; aa++)
                  {
                     if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                     
                     // Set up expect data
                     mem_data = aa + j;
                     
                     // Calculate actual memory Address
                     mem_addr1 = mem_addr+aa;
                     
                     pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, CAPDATA, ~(pinNum % UpperHDPins), 0) : mem_data;
                     //WaitmSec(100);
                     
                     // Compare stage
                     sprintf (msgBuff, "        Capture Memory read from 0x%x, Read= 0x%.4X, Expected= 0x%.4X",mem_addr1, pin_mem_data, mem_data);
                     if (!DLog.Equal(pinNum, pin_mem_data, mem_data, msgBuff))
                     {
                        strcat(msgBuff, " - Halt On Error!");
                        DLog.HaltOnError(msgBuff);
                        NumberOfTests_arg[column]++;
                        NumberOfFails_arg[column]++;
                     }
                     else
                     {
                        NumberOfTests_arg[column]++;
                        strcat(msgBuff, " - Halt On Test!");
                        DLog.HaltOnTest(msgBuff);
                     }
                  }  //
               }  //
            }  //pin loop
            //if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            log.dlog_printf("\n");
         }  //if ((PmMode.Boolean()))
         
         // boolean for not and extended mode
         // ------------------------------------------------------------------------------------------------------
         // CAPTURE Memory Address Integrity Test #2 - QUICK
         // Note: This test is run during normal checker operation (but not in Factory Mode)
         //
         // Slides a one through the address pointer and writes data in 4K locations each time 
         //  (data = (0..65512) + (0..23))
         // First writes to all locations, then reads back all locations
         // Starts at address 64K to prevent data overlap (previous test verifies up to this point)
         //
         // Capture memory is (FFFFFF) 24 bits deep x 16 data bits (16Mx16bits=256Mb)
         // NOTE: Burst of 4 writes at a time to DDR1 SDRAM is necessary!
         //
         // Execution time: 13 seconds/board in Testscape
         // ------------------------------------------------------------------------------------------------------
         else
         {
            DLog.DispSubTitle("PecFx Capture Memory Address Integrity Test #2 (Quick Sliding Address)");
            
            for (i = 0; i < entries; i++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               pinNum = pinAvailable(pinInfo, i,0);
               if ((pinNum % PINS_PER_PE) != 0) continue;
               pecNum = pinNum / PINS_PER_PE;
               //pecSlot = PinToTestHeadSlot(pinNum);
               
#if 0
               if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                  printf("Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
               else
                  printf(".");
#endif
               sprintf(msgBuff,"Testing PecFx for channels %d -> %d\n", pecNum * 16, (pecNum * 16) + 15);
               log.dlog_printf(msgBuff);
               // WRITE CYCLE -----------------------------------------------------------------------------
               mem_addr = 0;
               for (j = 16; j <= 23; j++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  
                  mem_addr = 1 << j; // writes a sliding one through the address
                  if ((mem_addr % 4) != 0) continue; // skip if address is not a multiple of 4
                  
                  // Write starting address
                  tr_write_int(CAPADDR, ~(pinNum % UpperHDPins), mem_addr, 0);
                  
                  // Write data 4K in locations without incrementing pointer (auto increment)
                  for (aa = 0; aa < 4072; aa++)
                  {
                     mem_data= aa + j; 
                     tr_write_int(CAPDATA, ~(pinNum % UpperHDPins), mem_data, 0); 
                  }
               }
               
               // READBACK CYCLE -------------------------------------------------------------------------
               for (j = 16; j <= 23; j++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  
                  mem_addr = 1 << j; // writes a sliding one through the address
                  if ((mem_addr % 4) != 0) continue; // skip if address is not a multiple of 4
                  
                  // Write starting address
                  tr_write_int(CAPADDR,~(pinNum % UpperHDPins), mem_addr, 0);
                  
                  // Read data to 4K locations without incrementing pointer (auto increment)
                  for (aa = 0; aa < 4072; aa++)
                  {
                     if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                     
                    
                     // Set up expect data
                     mem_data = aa + j;
                     
                     // Calculate actual memory Address
                     mem_addr1 = mem_addr+aa;
                     
                     pin_mem_data = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, CAPDATA,~(pinNum % UpperHDPins), 0) : mem_data;
                     //WaitmSec(100);

                     // Compare stage
                     sprintf (msgBuff, "        Capture Memory read from 0x%x, Read= 0x%.4X, Expected= 0x%.4X",mem_addr1, pin_mem_data, mem_data);
                     if (!DLog.Equal(pinNum, pin_mem_data, mem_data, msgBuff))
                     {
                        strcat(msgBuff, " - Halt On Error!");
                        DLog.HaltOnError(msgBuff);
                        NumberOfTests_arg[column]++;
                        NumberOfFails_arg[column]++;
                     }
                     else
                     {
                        NumberOfTests_arg[column]++;
                        strcat(msgBuff, " - Halt On Test!");
                        DLog.HaltOnTest(msgBuff);
                     }
                  }
               }
            }  //pin loop
           // if (!EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
            log.dlog_printf("\n");
         }  //if !((PmMode.Boolean()))
         DLog.setTestIDIncrement(1);
      }  //if (Capture_Memory_Addr_2A)
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
#if 0
      DLog.DisplayFailPins();
#endif
      }
#if 0
   DLog.DisplayTestSummary();

   EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   
   EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif

   return ((tm_rslt)FALSE);
} // RegCapMem::Execute */

//////////////////////////////////////
// Local functions                  //
//----------------------------------//


//------------------------------------------------------------------------------
void RegCapMem::MakeReady( EVt_MethodStages  )
{
} // RegCapMem::MakeReady */

//------------------------------------------------------------------------------
void RegCapMem::StartUp( void )
{
} // RegCapMem::StartUp */

//------------------------------------------------------------------------------
boolean RegCapMem::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // RegCapMem::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue RegCapMem::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // RegCapMem::RTParamCheck */

//------------------------------------------------------------------------------
void RegCapMem::Reset( void )
{
} // RegCapMem::Reset */

//------------------------------------------------------------------------------
void RegCapMem::Release( void )
{
} // RegCapMem::Release */

//------------------------------------------------------------------------------
void RegCapMem::Help( void )
{
} // RegCapMem::Help */

//------------------------------------------------------------------------------
void RegCapMem::ProgramLoad( void )
{
} // RegCapMem::ProgramLoad */

//------------------------------------------------------------------------------
void RegCapMem::ProgramUnLoad( void )
{
} // RegCapMem::ProgramUnLoad */

//------------------------------------------------------------------------------
void RegCapMem::ProcessStart( void )
{
} // RegCapMem::ProcessStart */

//------------------------------------------------------------------------------
void RegCapMem::ProcessEnd( void )
{
} // RegCapMem::ProcessEnd */

//------------------------------------------------------------------------------
void RegCapMem::ResetRecover( void )
{
} // RegCapMem::ResetRecover */

//------------------------------------------------------------------------------
const char* RegCapMem::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // RegCapMem::CompileDate */

