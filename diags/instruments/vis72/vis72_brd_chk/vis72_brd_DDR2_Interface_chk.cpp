
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_brd_DDR2_Interface_chk.cpp
/// \brief    The purpose of this test is to check the DDR2 interface in the DPS FPGA. 
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include "vis72_brd_DDR2_Interface_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_DDR2_Interface_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int DDR2_Contents[100], ptr;
    bool Chan_Info;
    std::ostringstream Str_Value;
    std::ostringstream cmd;
    IntM2D Read_Data;
    IntM1D Single_Data;
    int Sample_No,Pin_No,Loop_Cnt;
    int No_Samples=1000;

    UTL::PinML mypins;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    int     XMLPARAM_MemDepth;


    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MEM_DEPTH",XMLPARAM_MemDepth );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
        
    DLOG::DLogTestTitle("DDR2 Interface Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    if ((XMLPARAM_MemDepth<10) || (XMLPARAM_MemDepth>65536)) No_Samples=1000;
    else No_Samples=XMLPARAM_MemDepth;

    int testId=0;

    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);
    // Create array for the Number of Fails counter to log pro VI
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    DDR2_Contents[0] = 0x12345678; DDR2_Contents[1] = 0x12341111; DDR2_Contents[2] = 0x12342222; DDR2_Contents[3] = 0x1234333C;
    DDR2_Contents[4] = 0x12344444; DDR2_Contents[5] = 0x12345555; DDR2_Contents[6] = 0x12346666; DDR2_Contents[7] = 0x12347777;
    DDR2_Contents[8] = 0x12348888; DDR2_Contents[9] = 0x12349999; DDR2_Contents[10] = 0x12355678; DDR2_Contents[11] = 0x12351111;
    DDR2_Contents[12] = 0x12352222; DDR2_Contents[13] = 0x1235333C; DDR2_Contents[14] = 0x12354444; DDR2_Contents[15] = 0x12355555;
    DDR2_Contents[16] = 0x12356666; DDR2_Contents[17] = 0x12357777; DDR2_Contents[18] = 0x12358888; DDR2_Contents[19] = 0x12359999;

    for (int Memory_Type=0; Memory_Type<2; Memory_Type++)
    {
        std::ostringstream Log_Comment("");
        int Mem_Data,Mem_Ptr;

        measPassFail=0;
        // Reinitialize the array for the Number of Fails counter to log pro VI
        numberOfFailsToLog[SITE_1] = XMLPARAM_nrErrorLogs;

        if (Memory_Type==1)
        {
            //***************************************************************************************************
            //Source Memory
            //***************************************************************************************************
            Log_Comment << "DDR2 Source Memory Checker";
            Mem_Data = SOURCE_MEMORY_DATA;
            Mem_Ptr = DDR_SOURCE_POINTER;
        }
        else
        {
            //***************************************************************************************************
            //CAPTURE Memory
            //***************************************************************************************************
            Log_Comment << "DDR2 Capture Memory Checker";
            Mem_Data = CAPTURE_MEMORY_DATA;
            Mem_Ptr = DDR_CAPTURE_POINTER;
        }
        DCVSelectMode(SELECT_PARALLEL);     //Max 72 per board
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            //Fill the memory with pre-defined data (All channels)
            for (ptr=0; ptr<20; ptr++)
            {
                VI_DIAGS().RegWrite(mypins,Mem_Data, DDR2_Contents[ptr]);
            }
        }

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Chan_Info = false;
           
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            for (ptr=0; ptr<20; ptr++)
            {
                Single_Data = VI_DIAGS().RegRead(mypins, Mem_Data);
                //Single_Data = VI_DIAGS().RegRead(mypins, SOURCE_MEMORY_DATA, 0x123);
                if (DDR2_Contents[ptr] != Single_Data[SITE_1][0])
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                    {
                        if (Chan_Info == false)
                        {
                            cmd.str("");
                            cmd << "Memory single read. Channel:" << mypins[0].GetName() << std::endl;
                            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                            Chan_Info = true;
                        }
                        
                        cmd.str("");
                        cmd << "Address:";
                        Str_Value << std::hex << std::setfill('0');
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << ptr;
                        cmd << Str_Value.str();
                        cmd << "  Expected Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << DDR2_Contents[ptr];
                        cmd << Str_Value.str();
                        cmd << "  Actual Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                        cmd << Str_Value.str();
                        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");

                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                    }
                }
            }
        }

        //Write the memory with a counter.
        DCVSelectMode(SELECT_PARALLEL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            //Fill the memory with pre-defined data
            for (ptr=0; ptr<No_Samples; ptr++)
            {
                VI_DIAGS().RegWrite(mypins,Mem_Data, ptr);
            }
        }


        Loop_Cnt=0;
        DCVSelectMode(SELECT_PARALLEL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            Read_Data = VI_DIAGS().HydrantRead(mypins, Mem_Data, No_Samples);  //is the return a pointer to an array?

            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                for (Sample_No=0; Sample_No< No_Samples; Sample_No++)
                {
                    //std::cout << Read_Data[SITE_1][Pin_No][Sample_No] << std::endl;
                    if (Read_Data[SITE_1][Pin_No][Sample_No] != Sample_No)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(mypins[Pin_No])]=1.0;                //Fail
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                        {
                            cmd.str("");
                            cmd << "Pin Number:" << Pin_No;
                            cmd << "  Address:";
                            Str_Value << std::hex << std::setfill('0');
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No;
                            cmd << Str_Value.str();
                            cmd << "  Expected Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No;
                            cmd << Str_Value.str();
                            cmd << "  Actual Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Read_Data[SITE_1][Pin_No][Sample_No];
                            cmd << Str_Value.str();
                            cmd << std::endl;
                            DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                        }
                    }
                }
            }
            Loop_Cnt++;
        }

        //Write the memory with a counter + channel_Info.
        Pin_No=0;
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            //Fill the memory with pre-defined data
            for (ptr=0; ptr<No_Samples; ptr++)
            {
                VI_DIAGS().RegWrite(mypins,Mem_Data, ptr + (Pin_No*1000));
            }
            Pin_No++;
        }

        DCVSelectMode(SELECT_PARALLEL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            Read_Data = VI_DIAGS().HydrantRead(mypins, Mem_Data, No_Samples);  //is the return a pointer to an array?

            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                for (Sample_No=0; Sample_No< No_Samples; Sample_No++)
                {
                    //std::cout << Read_Data[SITE_1][Pin_No][Sample_No] << std::endl;
                    if (Read_Data[SITE_1][Pin_No][Sample_No] != Sample_No + (Pin_No*1000))
                    {
                        measPassFail[SITE_1][GetPinMLIndex(mypins[Pin_No])]=1.0;                //Fail
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                        {
                            cmd.str("");
                            cmd << "Address1:";
                            Str_Value << std::hex << std::setfill('0');
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No;
                            cmd << Str_Value.str();
                            cmd << "  Expected Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No + (Pin_No*1000);
                            cmd << Str_Value.str();
                            cmd << "  Actual Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Read_Data[SITE_1][Pin_No][Sample_No];
                            cmd << Str_Value.str();
                            cmd << std::endl;
                            DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                            
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                        }
                    }
                }
            }
        }

        //Write the memory with a counter + channel_Info + different pointers.
        Pin_No=0;
        No_Samples = 100;
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, (Pin_No*100));
            //Check if dependant.
            if (Mem_Ptr == DDR_SOURCE_POINTER)  VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0);
            else  VI_DIAGS().RegWrite(mypins,DDR_SOURCE_POINTER, 0);

            //Fill the memory with pre-defined data
            for (ptr=0; ptr<No_Samples; ptr++)
            {
                VI_DIAGS().RegWrite(mypins,Mem_Data, ptr + (Pin_No*1000));
            }
            Pin_No++;
        }

        //Set back all pointers
        Pin_No=0;
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, (Pin_No*100));
            Pin_No++;
        }

        //int Sample_No,Pin_No;
        DCVSelectMode(SELECT_PARALLEL);
        while(DCVSelectNextPins(mypins))
        {
            Read_Data = VI_DIAGS().HydrantRead(mypins, Mem_Data, No_Samples);  //is the return a pointer to an array?

            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                for (Sample_No=0; Sample_No< No_Samples; Sample_No++)
                {
                    //std::cout << Read_Data[SITE_1][Pin_No][Sample_No] << std::endl;
                    if (Read_Data[SITE_1][Pin_No][Sample_No] != Sample_No + (Pin_No*1000))
                    {
                        measPassFail[SITE_1][GetPinMLIndex(mypins[Pin_No])]=1.0;                //Fail
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                        {
                            cmd.str("");
                            cmd << "Address2:";
                            Str_Value << std::hex << std::setfill('0');
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No;
                            cmd << Str_Value.str();
                            cmd << "  Expected Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Sample_No + (Pin_No*1000);
                            cmd << Str_Value.str();
                            cmd << "  Actual Data:";
                            Str_Value.str("");  
                            Str_Value << "0x" << std::setw(8) << Read_Data[SITE_1][Pin_No][Sample_No];
                            cmd << Str_Value.str();
                            cmd << std::endl;
                            DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                            
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                        }
                    }
                }
            }
        }


        //With this test the first entry in the buffer is written for every channel. Then it is checked
        DCVSelectMode(SELECT_PARALLEL);
        while(DCVSelectNextPins(mypins))
        {
            DCVSelectFirstPins(mypins);
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            VI_DIAGS().RegWrite(mypins,Mem_Data, 0x12356789);
        }
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            Single_Data=VI_DIAGS().RegRead(mypins, Mem_Data);
            if (Single_Data[SITE_1][0] != 0x12356789)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    cmd.str("");
                    cmd << "Memory even/odd setup. Channel:" << mypins[0].GetName();
                    cmd << "  Address:";
                    Str_Value << std::hex << std::setfill('0');
                    Str_Value.str("");  
                    Str_Value << "0x" << std::setw(8) << 0x0;
                    cmd << Str_Value.str();
                    cmd << "  Expected Data:";
                    Str_Value.str("");  
                    Str_Value << "0x" << std::setw(8) << 0x12356789;
                    cmd << Str_Value.str();
                    cmd << "  Actual Data:";
                    Str_Value.str("");  
                    Str_Value << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                    cmd << Str_Value.str();
                    cmd << std::endl;
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                    
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }

        //Select all Even channels and write data to them. Then verify if only the even channels are modified.
        DCVSelectMode(SELECT_EVEN_ODD);
        DCVSelectFirstPins(mypins);  // loop not used because only even channels are used

        //If only one odd channel is selected this channel is selected with the DCVSelectFirstPins(mypins) command
        //and then the memory must not be written
        if (((*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 2) == 0)
        {   //Write to the even channels 0x12358888 (even channels stays the same)
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            VI_DIAGS().RegWrite(mypins,Mem_Data, 0x12358888);
        }

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            VI_DIAGS().RegWrite(mypins,Mem_Ptr, 0x00000000);
            if (((*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 2)== 0)
            {
                //Even channels
                Single_Data=VI_DIAGS().RegRead(mypins, Mem_Data);
                if (Single_Data[SITE_1][0] != 0x12358888)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                    {
                        cmd.str("");
                        cmd << "Memory even/odd test. Channel:" << mypins[0].GetName();
                        cmd << "  Address:";
                        Str_Value << std::hex << std::setfill('0');
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << 0x0;
                        cmd << Str_Value.str();
                        cmd << "  Expected Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << 0x12356789;
                        cmd << Str_Value.str();
                        cmd << "  Actual Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                        cmd << Str_Value.str();
                        cmd << std::endl;
                        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");

                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                    }
                }
            }
            else
            {
                //Odd Channels
                Single_Data=VI_DIAGS().RegRead(mypins, Mem_Data);
                if (Single_Data[SITE_1][0] != 0x12356789)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                    {
                        cmd.str("");
                        cmd << "Memory even/odd test. Channel:" << mypins[0].GetName();
                        cmd << "  Address:";
                        Str_Value << std::hex << std::setfill('0');
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << 0x0;
                        cmd << Str_Value.str();
                        cmd << "  Expected Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << 0x12356789;
                        cmd << Str_Value.str();
                        cmd << "  Actual Data:";
                        Str_Value.str("");  
                        Str_Value << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                        cmd << Str_Value.str();
                        cmd << std::endl;
                        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                        
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                    }
                }
            }
        }

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);  // loop not used because its done always once
        dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId,
                                        measPassFail,
                                        0,
                                        0,
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_NONE,
                                        Log_Comment );
        
        ++testId;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
