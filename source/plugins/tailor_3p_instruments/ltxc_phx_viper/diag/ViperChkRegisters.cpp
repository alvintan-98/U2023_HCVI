// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkRegisters.cpp
// Description: ViperChkRegisters DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "UnisonIncludeDiag.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"

#include "ViperChkRegisters.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"


using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkRegisters::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkRegisters::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout<<"Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperChkRegisters::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle( "ViperChkRegisters", StartTestID, EndTestID);

   // Initialize TX, RX and DDS
   VIPER.Initialize();

   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid()); 
   const int numPins = Pins.GetNumPins();

   for( utl_IPinMLIter ipinIter=ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
       int slot    = (*ipinIter).GetBoardSlot();
       int chan = (*ipinIter).GetBoardChannel();
       int pinIdx = (*ipinIter).GetPinIndex();
       PinM vipPin = Pins[pinIdx];
       bool validRead =  false;
       bool validWrite = false;
       int testINumber = 0;
       DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
       DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
       char comment[256] = "";
       StringS commentS = "";
       unsigned int regVal = 0x0000;

       // Skip non-selected slots and channels
       if(SelectedSlot != 0 && SelectedSlot != slot)
       {
           cout << "Skipping Non-selected Slot " << slot << endl;
           continue;
       }
       if(SelectedChannel != 0 && SelectedChannel != chan)
       {
           cout << "Skipping Non-selected Channel " << chan << endl;
           continue;
       }

       //-----------------------------------
       // Test Tophat Tx and Rx Registers
       //-----------------------------------

       for( int txrxIdx = 1; txrxIdx >= 0; txrxIdx-- )
       {
           bool isTx = (txrxIdx == 0 ? false : true);

           for( int regIdx = 0;  regIdx < 15; regIdx++ )
           {

               // Read Initial Register Value
               int initRegData = 0xFF;
               if(!SYS.TesterSimulated())
               {
                   validRead =	ReadTxRxReg(vipPin, isTx, chan, regIdx, initRegData);
                   if(validRead == false )
                   {
                       // Error: Read Timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - reading initial register value." );
                       TaskPassed = false;
                   }     
               }

               // Write 0x55 to Register
               if(!SYS.TesterSimulated())
               {
                   validWrite = WriteTxRxReg(vipPin, isTx, chan, regIdx, 0x55);
                   if(validWrite == false)
                   {
                       // Error: Write timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - writing 0x55." );
                       TaskPassed = false;
                   }               
               }

               // Read 0x55 from Register
               int regData = 0xFF;
               if(!SYS.TesterSimulated())
               {
                   validRead =	ReadTxRxReg(vipPin, isTx, chan, regIdx, regData);
                   if(validRead == false && !SYS.TesterSimulated())
                   {
                       // Error: Read Timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - reading 0x55." );
                       TaskPassed = false;
                   }
               }
               else
               {
                   regData = 0x55;
               }

               // Datalog 0x55 Register Value
               int testINumber = GetDlogTestID(0, 0, 0, 0, 0, 7, 0, txrxIdx, chan);
               if( isTx)
                   sprintf( comment, "ChkRegs Tx W/R 0x55 slot%i chan%i Reg%i", slot, chan, regIdx);
               else
                   sprintf( comment, "ChkRegs Rx W/R 0x55 slot%i chan%i Reg%i", slot, chan, regIdx);
               TaskPassed &= DLOG::DLog(testINumber,  slot, chan, regData, 0x55, 0x55, 0x55, displayScaling, baseUnit, comment); 


               // Write 0xAA to Register
               if( !SYS.TesterSimulated())
               {
                   validWrite = WriteTxRxReg(vipPin, isTx, chan, regIdx, 0xAA);
                   if(validWrite == false )
                   {
                       // Error: Write timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - writing 0xAA." );
                       TaskPassed = false;
                   }
               }

               // Read 0xAA from Register
               if( !SYS.TesterSimulated())
               {
                   validRead =	ReadTxRxReg(vipPin, isTx, chan, regIdx, regData);
                   if(validRead == false )
                   {
                       // Error: Read Timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - reading 0xAA." );
                       TaskPassed = false;
                   }
               }
               else
               {
                   regData = 0xAA;
               }

               // Datalog 0xAA Register Value
               testINumber = GetDlogTestID(0, 0, 0, 0, 0, 8, 0, txrxIdx, chan);
               if( isTx)
                   sprintf( comment, "ChkRegs Tx W/R 0xAA slot%i chan%i Reg%i", slot, chan, regIdx);
               else
                   sprintf( comment, "ChkRegs Rx W/R 0xAA slot%i chan%i Reg%i", slot, chan, regIdx);
               TaskPassed &= DLOG::DLog(testINumber,  slot, chan, regData, 0xAA, 0xAA, 0xAA, displayScaling, baseUnit, comment); 

               // Write Initial Register Value
               if( !SYS.TesterSimulated())
               {
                   validWrite = WriteTxRxReg(vipPin, isTx, chan, regIdx, initRegData);
                   if(validWrite == false && !SYS.TesterSimulated())
                   {
                       // Error: Write timed out
                       DLOG::DLogTestMessage( 0, "Error: Time Out - writing initial register value." );
                       TaskPassed = false;
                   }
               }
           } // for( int regIdx
       } // for( int txrxIdx 

       //-----------------------
       // Other Tophat Registers
       //-----------------------

       VIPER.Initialize();

       // VTHAT_STATUS = 0x0,  //  Module status register
       CheckVTHATRegRead( vipPin, VTHAT_STATUS, 0x4000, 0x4000, 9000+chan, slot, chan); // TODO: data 0x4000??? busy?

       // VTHAT_FPGA_REV = 0x4, //  FPGA Revision
       CheckVTHATRegRead( vipPin, VTHAT_FPGA_REV, 0x2105, 0xFFFF, 10000+chan, slot, chan); 

       // VTHAT_SBUS_LFSR = 0x8,              //  Segbus LFSR test register
       //CheckVTHATRegRead( vipPin, VTHAT_SBUS_LFSR, 0x0000, 0xFF00, 11000+chan, slot, chan); // TODO: probably not testable since this register increments

       // VTHAT_FPGA_DIAG = 0xC,              //  FieldNames : B0, B1, B2, B3
       CheckVTHATRegWrite( vipPin, VTHAT_FPGA_DIAG, 0x5550, 0xFFF0, 0x0000, 12000+chan, slot, chan);
       CheckVTHATRegWrite( vipPin, VTHAT_FPGA_DIAG, 0xAAA0, 0xFFF0, 0x0000, 13000+chan, slot, chan);

       // VTHAT_RSRC_MSK = 0x10,             //  Resource mask hydrant
       CheckVTHATRegRead( vipPin, VTHAT_RSRC_MSK, 0x0000, 0xFFFF, 14000+chan, slot, chan);

       // VTHAT_RSRC_MSK_P = 0x14,             //  Resource mask hydrant pointer
       CheckVTHATRegRead( vipPin, VTHAT_RSRC_MSK_P, 0x0000, 0xFFE0, 16000+chan, slot, chan);

       // VTHAT_RX1_SW = 0x44,             //  RX1 Switch config
       CheckVTHATRegWrite( vipPin, VTHAT_RX1_SW, 0x0055, 0x00FF, 0xFF00, 18000+chan, slot, chan);
       CheckVTHATRegWrite( vipPin, VTHAT_RX1_SW, 0x00AA, 0x00FF, 0xFF00, 19000+chan, slot, chan);


       // VTHAT_TX1_SW = 0x48,             //  TX1 Switch config
       CheckVTHATRegWrite( vipPin, VTHAT_TX1_SW, 0x0055, 0x00FF, 0xFF00, 20000+chan, slot, chan);
       CheckVTHATRegWrite( vipPin, VTHAT_TX1_SW, 0x00AA, 0x00FF, 0xFF00, 21000+chan, slot, chan);

       // VTHAT_RX2_SW = 0x4C,             //  RX2 Switch config
       CheckVTHATRegWrite( vipPin, VTHAT_RX2_SW, 0x0055, 0x00FF, 0xFF00, 22000+chan, slot, chan);
       CheckVTHATRegWrite( vipPin, VTHAT_RX2_SW, 0x00AA, 0x00FF, 0xFF00, 23000+chan, slot, chan);

       // VTHAT_TX2_SW = 0x50              //  TX2 Switch config
       CheckVTHATRegWrite( vipPin, VTHAT_TX2_SW, 0x0055, 0x00FF, 0xFF00, 24000+chan, slot, chan);
       CheckVTHATRegWrite( vipPin, VTHAT_TX2_SW, 0x00AA, 0x00FF, 0xFF00, 25000+chan, slot, chan);

       //---------------------------
       // Test Adaper DDS Registers
       //---------------------------

       VIPER.Initialize();

       //VDDS_STATUS            = 0x0,                  //  Module status register
       CheckVDDSRegRead( vipPin, VDDS_STATUS, 0x2000, 0x6000, 50000+chan, slot, chan);

       //VDDS_FPGA_REV          = 0x4,                  //  FPGA Revision
       CheckVDDSRegRead( vipPin, VDDS_FPGA_REV, 0x2101, 0xFFFF, 51000+chan, slot, chan);  // Data is version and revision
       
       //VDDS_SBUS_LFSR         = 0x8,                  //  Segbus LFSR test register
       //CheckVDDSRegRead( vipPin, VDDS_SBUS_LFSR, 0x0000, 0xFF00, 52000+chan, slot, chan); // TODO: probably not testable since this register increments

       // VDDS_FPGA_DIAG            = 0xC,                  //  FieldNames : B0, B1, B2, B3
       CheckVDDSRegRead( vipPin, VDDS_FPGA_DIAG, 0x74C0, 0xFFF0, 53000+chan, slot, chan);
                                                        //
       // VDDS_RSRC_MSK         = 0x10,                 //  Resource mask hydrant
       CheckVDDSRegRead( vipPin, VDDS_RSRC_MSK, 0x0000, 0xFFFF, 54000+chan, slot, chan);
                                                        //
       // VDDS_RSRC_MSK_P           = 0x14,                 //  Resource mask hydrant pointer
       CheckVDDSRegRead( vipPin, VDDS_RSRC_MSK_P, 0x0000, 0xE100, 55000+chan, slot, chan);

       // VDDS_DDS_DELAY            = 0x20,                 //  DDS Interface Delay Register
       CheckVDDSRegWrite( vipPin, VDDS_DDS_DELAY, 0x5555, 0x7FFF, 0x8000, 56000+chan, slot, chan);
       CheckVDDSRegWrite( vipPin, VDDS_DDS_DELAY, 0x2AAA, 0x7FFF, 0x8000, 57000+chan, slot, chan);

       // VDDS_RX1_DDSCSR           = 0x24,                 //  RX1 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_RX1_DDSCSR, 0x0000, 0x0000, 54000+chan, slot, chan);  // Only readable bit is the busy bit and it is busy some times.

       // VDDS_RX1_DDSINST      = 0x28,                 //  RX1 DDS Instruction
       // VDDS_RX1_DDSDAT0      = 0x2C,                 //  RX1 DDS Data0 (Byte 0)                                                    
       // VDDS_RX1_DDSDAT1      = 0x30,                 //  RX1 DDS Data1 (Byte 1)
       // VDDS_RX1_DDSDAT2      = 0x34,                 //  RX1 DDS Data2 (Byte 2)
       // VDDS_RX1_DDSDAT3      = 0x38,                 //  RX1 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_RX1_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 60000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_RX1_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 61000+chan, slot, chan);

       // VDDS_RX1_DDSSW            = 0x3C,                 //  RX1 DDS Switch Config
       CheckVDDSRegWrite( vipPin, VDDS_RX1_DDSSW, 0x0000, 0x0045, 0x008A, 70000+chan, slot, chan);
       CheckVDDSRegWrite( vipPin, VDDS_RX1_DDSSW, 0x0045, 0x0045, 0x008A, 71000+chan, slot, chan);

       // VDDS_RX2_DDSCSR           = 0x40,                 //  RX2 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_RX2_DDSCSR, 0x0000, 0x0000, 72000+chan, slot, chan);  // Only readable bit is the busy bit and it is busy some times.

       // VDDS_RX2_DDSINST      = 0x44,                 //  RX2 DDS Instruction
       // VDDS_RX2_DDSDAT0      = 0x48,                 //  RX2 DDS Data0 (Byte 0)
       // VDDS_RX2_DDSDAT1      = 0x4C,                 //  RX2 DDS Data1 (Byte 1)
       // VDDS_RX2_DDSDAT2      = 0x50,                 //  RX2 DDS Data2 (Byte 2)                                                 
       // VDDS_RX2_DDSDAT3      = 0x54,                 //  RX2 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_RX2_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 70000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_RX2_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 71000+chan, slot, chan);

       // VDDS_RX2_DDSSW            = 0x58,                 //  RX2 DDS Switch Config
       CheckVDDSRegWrite( vipPin, VDDS_RX2_DDSSW, 0x0000, 0x0045, 0x008A, 84000+chan, slot, chan);
       CheckVDDSRegWrite( vipPin, VDDS_RX2_DDSSW, 0x0045, 0x0045, 0x008A, 85000+chan, slot, chan);

       // VDDS_TX1_DDSCSR           = 0x5C,                 //  TX1 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_TX1_DDSCSR, 0x0000, 0x0000, 86000+chan, slot, chan); // Only readable bit is the busy bit and it is busy some times.

       // VDDS_TX1_DDSINST      = 0x60,                 //  TX1 DDS Instruction
       // VDDS_TX1_DDSDAT0      = 0x64,                 //  TX1 DDS Data0 (Byte 0)
       // VDDS_TX1_DDSDAT1      = 0x68,                 //  TX1 DDS Data1 (Byte 1)
       // VDDS_TX1_DDSDAT2      = 0x6C,                 //  TX1 DDS Data2 (Byte 2)
       // VDDS_TX1_DDSDAT3      = 0x70,                 //  TX1 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_TX1_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 100000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_TX1_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 101000+chan, slot, chan);

       // VDDS_TX1_DDSSW            = 0x74,                 //  TX1 DDS Switch Config
       CheckVDDSRegWrite( vipPin, VDDS_TX1_DDSSW, 0x0000, 0x0045, 0x008A, 98000+chan, slot, chan);
       CheckVDDSRegWrite( vipPin, VDDS_TX1_DDSSW, 0x0045, 0x0045, 0x008A, 99000+chan, slot, chan);

       // VDDS_TX2_DDSCSR           = 0x78,                 //  TX2 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_TX2_DDSCSR, 0x0000, 0x0000, 100000+chan, slot, chan);  // Only readable bit is the busy bit and it is busy some times.


       // VDDS_TX2_DDSINST      = 0x7C,                 //  TX2 DDS Instruction
       // VDDS_TX2_DDSDAT0      = 0x80,                 //  TX2 DDS Data0 (Byte 0)
       // VDDS_TX2_DDSDAT1      = 0x84,                 //  TX2 DDS Data1 (Byte 1)
       // VDDS_TX2_DDSDAT2      = 0x88,                 //  TX2 DDS Data2 (Byte 2)
       // VDDS_TX2_DDSDAT3      = 0x8C,                 //  TX2 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_TX2_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 100000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_TX2_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 101000+chan, slot, chan);

       // VDDS_TX2_DDSSW            = 0x90,                 //  TX2 DDS Switch Config
       CheckVDDSRegWrite( vipPin, VDDS_TX2_DDSSW, 0x0000, 0x0045, 0x008A, 112000+chan, slot, chan);
       CheckVDDSRegWrite( vipPin, VDDS_TX2_DDSSW, 0x0045, 0x0045, 0x008A, 113000+chan, slot, chan);

       // VDDS_CLKREF1_DDSCSR       = 0x94,                 //  CLKREF_1 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_CLKREF1_DDSCSR, 0x0000, 0x0000, 114000+chan, slot, chan);  // Only readable bit is the busy bit and it is busy some times.

       // VDDS_CLKREF1_DDSINST  = 0x98,                 //  CLKREF_1 DDS Instruction
       // VDDS_CLKREF1_DDSDAT0  = 0x9C,                 //  CLKREF_1 DDS Data0 (Byte 0)
       // VDDS_CLKREF1_DDSDAT1  = 0xA0,                 //  CLKREF_1 DDS Data1 (Byte 1)
       // VDDS_CLKREF1_DDSDAT2  = 0xA4,                 //  CLKREF_1 DDS Data2 (Byte 2)
       // VDDS_CLKREF1_DDSDAT3  = 0xA8,                 //  CLKREF_1 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_CLKREF1_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 100000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_CLKREF1_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 101000+chan, slot, chan);

       // VDDS_CLKREF2_DDSCSR       = 0xAC,                 //  CLKREF_2 DDS CSR
       //CheckVDDSRegRead( vipPin, VDDS_CLKREF2_DDSCSR, 0x0000, 0x0000, 126000+chan, slot, chan); // Only readable bit is the busy bit and it is busy some times.

       // VDDS_CLKREF2_DDSINST  = 0xB0,                 //  CLKREF_2 DDS Instruction
       // VDDS_CLKREF2_DDSDAT0  = 0xB4,                 //  CLKREF_2 DDS Data0 (Byte 0)
       // VDDS_CLKREF2_DDSDAT1  = 0xB8,                 //  CLKREF_2 DDS Data1 (Byte 1)
       // VDDS_CLKREF2_DDSDAT2  = 0xBC,                 //  CLKREF_2 DDS Data2 (Byte 2)                                                    
       // VDDS_CLKREF2_DDSDAT3  = 0xC0                  //  CLKREF_2 DDS Data3 (Byte 3)
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_CLKREF2_DDSINST, 0x0014, 0x5555, 0x5555, 0x5555, 0x5555, 100000+chan, slot, chan);
       CheckVDDSRegWriteReadInstData( vipPin, VDDS_CLKREF2_DDSINST, 0x0014, 0xAAAA, 0xAAAA, 0xAAAA, 0xAAAA, 101000+chan, slot, chan);


   } //for( utl_IPinMLIter ipinIter=ipins.Begin()

   // Re-Initialize TX, RX and DDS
   VIPER.Initialize();

    // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperChkRegisters::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   // Initialize TX, RX and DDS
   VIPER.Initialize();

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkRegisters::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}


void ViperChkRegisters::CheckVDDSRegWrite(PinM& vipPin, VIPER_DDS_ENUM reg, unsigned short data, unsigned short mask, unsigned short wenable, unsigned int testID, int slot, int chan)
{
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
    char comment[1000] = "";
    unsigned short maskedData = data & mask;
    unsigned short wenabledData = maskedData | wenable;
    VIPERDIAG.WriteRegVDDS(vipPin, reg, wenabledData);
    UnsignedM regValM = VIPERDIAG.ReadRegVDDS(vipPin, reg);
    unsigned int maskedVal = (unsigned int)regValM[SITE_1] & mask;
    sprintf(comment, "ChkRegs VDDS W/R slot%i chan%i Reg%i=0x%x Data=0x%x Mask=0x%x", slot, chan, reg/4+1, reg, data, mask);
    TaskPassed &= DLOG::DLog(testID, slot, chan, maskedVal, maskedData, maskedData, maskedData, displayScaling, baseUnit, comment); 
} // CheckVDDSRegWrite

void ViperChkRegisters::CheckVDDSRegRead(PinM& vipPin, VIPER_DDS_ENUM reg, unsigned short data, unsigned short mask, unsigned int testID, int slot, int chan)
{
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
    char comment[1000] = "";
    unsigned short maskedData = data & mask;
    UnsignedM regValM = VIPERDIAG.ReadRegVDDS(vipPin, reg);
    unsigned int maskedVal = (unsigned int)regValM[SITE_1] & mask;
    sprintf(comment, "ChkRegs VDDS  R    slot%i chan%i Reg%i=0x%x Data=0x%x Mask=0x%x", slot, chan, reg/4+1, reg, data, mask);
    TaskPassed &= DLOG::DLog(testID, slot, chan, maskedVal, maskedData, maskedData, maskedData, displayScaling, baseUnit, comment); 
} // CheckVDDSRegRead

void ViperChkRegisters::CheckVDDSRegWriteReadInstData(PinM& vipPin, VIPER_DDS_ENUM instreg, unsigned short instdata, unsigned short data0, unsigned short data1, unsigned short data2, unsigned short data3, unsigned int testID, int slot, int chan)
{
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
    char comment[1000] = "";
    unsigned short rememberInstData = 0x0;
    unsigned short rememberData0 = 0x0;
    unsigned short rememberData1 = 0x0;
    unsigned short rememberData2 = 0x0;
    unsigned short rememberData3 = 0x0;
    VIPER_DDS_ENUM data0Reg = (VIPER_DDS_ENUM)((int)instreg+0x4);
    VIPER_DDS_ENUM data1Reg = (VIPER_DDS_ENUM)((int)instreg+0x8);
    VIPER_DDS_ENUM data2Reg = (VIPER_DDS_ENUM)((int)instreg+0xC);
    VIPER_DDS_ENUM data3Reg = (VIPER_DDS_ENUM)((int)instreg+0x10);
    unsigned short readbackInstData = 0x0;
    unsigned short readbackData0 = 0x0;
    unsigned short readbackData1 = 0x0;
    unsigned short readbackData2 = 0x0;
    unsigned short readbackData3 = 0x0;

    // Read/Remember the registers
    UnsignedM instRegValM  = VIPERDIAG.ReadRegVDDS(vipPin, instreg );
    UnsignedM data0RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data0Reg);
    UnsignedM data1RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data1Reg);
    UnsignedM data2RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data2Reg);
    UnsignedM data3RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data3Reg);
    rememberInstData = instRegValM[SITE_1];
    rememberData0 = data0RegValM[SITE_1];
    rememberData1 = data1RegValM[SITE_1];
    rememberData2 = data2RegValM[SITE_1];
    rememberData3 = data3RegValM[SITE_1];
    VIPER_TRACE("rememberInstData", rememberInstData);
    VIPER_TRACE("rememberData0", rememberData0);
    VIPER_TRACE("rememberData1", rememberData1);
    VIPER_TRACE("rememberData2", rememberData2);
    VIPER_TRACE("rememberData3", rememberData3);


    // Write test data to the data registers
    VIPERDIAG.WriteRegVDDS(vipPin, data0Reg, data0);
    VIPERDIAG.WriteRegVDDS(vipPin, data1Reg, data1);
    VIPERDIAG.WriteRegVDDS(vipPin, data2Reg, data2);
    VIPERDIAG.WriteRegVDDS(vipPin, data3Reg, data3);

    // Transfer to test data to DDSs
    VIPERDIAG.WriteRegVDDS(vipPin, instreg, (instdata & 0x7F) | 0x0100 | 0x0000 ); // instruction data, mask bits, write enable, write transfer to DDS

    TIME.Wait(0.001);

    // Transfer from DDS to registers
    VIPERDIAG.WriteRegVDDS(vipPin, instreg, (instdata & 0x7F) | 0x0100 | 0x0080 ); // instruction data, mask bits, read enable, read transfer from DDS
    
    TIME.Wait(0.001);

    // Read test data from DDSs
    instRegValM  = VIPERDIAG.ReadRegVDDS(vipPin, instreg );
    data0RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data0Reg);
    data1RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data1Reg);
    data2RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data2Reg);
    data3RegValM = VIPERDIAG.ReadRegVDDS(vipPin, data3Reg);
    VIPER_TRACE("instRegValM", instRegValM);
    VIPER_TRACE("data0RegValM", data0RegValM);
    VIPER_TRACE("data1RegValM", data1RegValM);
    VIPER_TRACE("data2RegValM", data2RegValM);
    VIPER_TRACE("data3RegValM", data3RegValM);
    readbackInstData = instRegValM[SITE_1];
    readbackData0 = data0RegValM[SITE_1];
    readbackData1 = data1RegValM[SITE_1];
    readbackData2 = data2RegValM[SITE_1];
    readbackData3 = data3RegValM[SITE_1];

    // check and datalog test data
    sprintf(comment, "ChkRegs VDDS  W/R Inst/Data slot%i chan%i Reg=%i=0x%x Inst=0x%x", slot, chan, instreg/4+1, instreg, instdata);
    TaskPassed &= DLOG::DLog(testID, slot, chan, readbackInstData, instdata|0x0080, instdata|0x0080, instdata|0x0080, displayScaling, baseUnit, comment); 

    sprintf(comment, "ChkRegs VDDS  W/R Inst/Data slot%i chan%i Reg%i=0x%x Data0=0x%x", slot, chan, data0Reg/4+1, data0Reg, data0);
    TaskPassed &= DLOG::DLog(testID+10, slot, chan, readbackData0, data0, data0, data0, displayScaling, baseUnit, comment); 

    sprintf(comment, "ChkRegs VDDS  W/R Inst/Data slot%i chan%i Reg%i=0x%x Data1=0x%x", slot, chan, data1Reg/4+1, data1Reg, data1);
    TaskPassed &= DLOG::DLog(testID+20, slot, chan, readbackData1, data1, data1, data1, displayScaling, baseUnit, comment); 

    sprintf(comment, "ChkRegs VDDS  W/R Inst/Data slot%i chan%i Reg%i=0x%x Data2=0x%x", slot, chan, data2Reg/4+1, data2Reg, data2);
    TaskPassed &= DLOG::DLog(testID+30, slot, chan, readbackData2, data2, data2, data2, displayScaling, baseUnit, comment); 

    sprintf(comment, "ChkRegs VDDS  W/R Inst/Data slot%i chan%i Reg%i=0x%x Data3=0x%x", slot, chan, data3Reg/4+1, data3Reg, data3);
    TaskPassed &= DLOG::DLog(testID+40, slot, chan, readbackData3, data3, data3, data3, displayScaling, baseUnit, comment); 

    // Write remembered data to data registers
    VIPERDIAG.WriteRegVDDS(vipPin, data0Reg, rememberData0);
    VIPERDIAG.WriteRegVDDS(vipPin, data1Reg, rememberData1);
    VIPERDIAG.WriteRegVDDS(vipPin, data2Reg, rememberData2);
    VIPERDIAG.WriteRegVDDS(vipPin, data3Reg, rememberData3);

    // Transfer remembered data to DDS
    VIPERDIAG.WriteRegVDDS(vipPin, instreg, (rememberInstData & 0x7F) | 0x0100 | 0x0000 ); // remembered data, mask bits, write enable, write transfer to DDS



} // CheckVDDSRegWrite


void ViperChkRegisters::CheckVTHATRegWrite(PinM& vipPin, VIPER_WAVEG_ENUM reg, unsigned short data, unsigned short mask, unsigned short wenable, unsigned int testID, int slot, int chan)
{
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
    char comment[1000] = "";
    unsigned short maskedData = data & mask;
    unsigned short wenabledData = maskedData | wenable;
    VIPERDIAG.WriteRegVTHAT(vipPin, reg, wenabledData);
    UnsignedM regValM = VIPERDIAG.ReadRegVTHAT(vipPin, reg);
    unsigned int maskedVal = (unsigned int)regValM[SITE_1] & mask;
    sprintf(comment, "ChkRegs VTHAT W/R slot%i chan%i Reg%i=0x%x Data=0x%x Mask=0x%x", slot, chan, reg/4+1, reg, data, mask);
    TaskPassed &= DLOG::DLog(testID, slot, chan, maskedVal, maskedData, maskedData, maskedData, displayScaling, baseUnit, comment); 
} // CheckVTHATRegWrite

void ViperChkRegisters::CheckVTHATRegRead(PinM& vipPin, VIPER_WAVEG_ENUM reg, unsigned short data, unsigned short mask, unsigned int testID, int slot, int chan)
{
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_HEX16;
    char comment[1000] = "";
    unsigned short maskedData = data & mask;
    UnsignedM regValM = VIPERDIAG.ReadRegVTHAT(vipPin, reg);
    unsigned int maskedVal = (unsigned int)regValM[SITE_1] & mask;
    sprintf(comment, "ChkRegs VTHAT R    slot%i chan%i Reg%i=0x%x Data=0x%x Mask=0x%x", slot, chan, reg/4+1, reg, data, mask);
    TaskPassed &= DLOG::DLog(testID, slot, chan, maskedVal, maskedData, maskedData, maskedData, displayScaling, baseUnit, comment); 
} // CheckVTHATRegRead
