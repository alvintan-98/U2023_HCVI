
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
/// \file     vis72_brd_Revision.cpp
/// \brief    reads the FPGA-Board-revision and print it to the screen with 
///           date-information, also the PVM revision is printed
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "boost/lexical_cast.hpp"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "VIS72Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <map>
#include <vector>
#include "vis72_brd_Revision.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Revision::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    IntM1D FPGA_Rev;
    IntM1D FPGA_Build_Date;
    char Str_Value[20];
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream cmd;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;


    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );  

    DLOG::DLogTestTitle("Board Revision Reader", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    ///////////////first determine number of slots/////////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    int number_of_slots = 0;
    
    while( DCVSelectNextPins( mypins ))
    {
        number_of_slots++;
    }
    
    ////////now fill the perBoardPins with the PinMLs/////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML perBoardPins( number_of_slots );
    for( int i = 0; i < number_of_slots; i++ )
    {
        perBoardPins[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }

    //////now fill the per firstPvmChannelPerBoard with the PinMLs
    DCVSelectMode( SELECT_FIRST_PVM_MODULE_CHANNELS_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML firstPvmChannelPerBoard( number_of_slots );
    for( int i = 0; i < number_of_slots; i++ )
    {
        firstPvmChannelPerBoard[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }
    
    //////now fill the per perSegBusPerBoard with the PinMLs
    DCVSelectMode( SELECT_PER_SEGBUS_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML perSegBusPerBoard( number_of_slots );
    for( int i = 0; i < number_of_slots; i++ )
    {
        perSegBusPerBoard[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }
    
    int testId=0;

    //now run trough all the boards sequential
    for( int i = 0; i < number_of_slots; ++i )
    {
        UTL::PinML myPvmPins = firstPvmChannelPerBoard[i];
        UTL::PinML mySegBusPerBoard = perSegBusPerBoard[i];
        std::ostringstream strStream;
        
        StringS pinName = myPvmPins[0].GetName();
        /*before copying the mypins to the auxpins, check if it is an valid pin
         and if the name is correct */ 
        if(
           ( true    ==     myPvmPins[0].ValidPin()  )  &&
           ( -1      !=     pinName.Find("VI_", 0) )
          )
        {
            int startNumber = pinName.Find("_",0);

            StringS slotName = pinName.Substring( 0 ,startNumber );
            strStream << slotName;
        }
  
        bool rsrcValid;
        Core::Resource rsrc(strStream.str().c_str(), &rsrcValid); //idx is a variable
        Core::SlotRsrcIter rItr(rsrc);
        Core::Instrument &inst(rItr.getInstrument());        
        Core::InstrumentInfo const &instrInfo(inst.getInstrInfo());
        int const instBaseRsrc(inst.getBaseRsrc());
        // Testing information from all InstrumentModules
        struct ModuleValues 
        {
            std::string name; // module name
            int baserRsrc; // module base resource
        };
        ModuleValues moduleVals[] =
         {
           {"PVM0", instBaseRsrc},
           {"PVM1", instBaseRsrc},
           {"PVM2", instBaseRsrc} 
        };

        std::ostringstream pvmSerialNumberStream;

        int smallestArray = sizeof(moduleVals)/sizeof(moduleVals[0]);
        if( myPvmPins.GetNumPins() < smallestArray )
        {
            smallestArray = myPvmPins.GetNumPins();
        }
        int moduleCount = 0;
        utl_IPinML ipins = UTL_GetInternalPinML(myPvmPins);
        utl_IPinMLIter pinIter = ipins.Begin();
        for (int mdx = 0; mdx < smallestArray; ++pinIter, ++mdx ) 
        {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if( chan >= ((moduleCount+1)*24) )
            {
                moduleCount++;
            }
            
            Core::InstrumentModule &module(inst.getModule(moduleVals[moduleCount].name));       
            pvmSerialNumberStream << module << std::endl;
            StringS subStr(pvmSerialNumberStream.str().c_str());
            int startNumber = subStr.Find("VRev ", 0 );
            StringS PVMRevNumber = subStr.Substring( startNumber + 5 ,5 );
            startNumber = subStr.Find("SN# ", 0 );
            StringS SerialNumber = subStr.Substring( startNumber + 4 ,8 );
            
            if(using_sim)
            {
                PVMRevNumber = "xx.xx";
                SerialNumber = "xxxxxxxx";
            }
            pvmSerialNumberStream.str("");
            pvmSerialNumberStream << moduleVals[moduleCount].name << "_REV="  << PVMRevNumber << " SN=" << SerialNumber;
            if((-1 != PVMRevNumber.Find("*",0)) ||  (-1 != SerialNumber.Find("*",0)  )) 
            {
                DLOG::DLogFailMessage( slot, chan, 0, "-ERROR no valid PVM rev/sn number" , "");
            }
            else
            {
                DLOG::DLogPassMessage( slot, chan, 0, pvmSerialNumberStream.str().c_str() , "");
            }
            pvmSerialNumberStream.str(""); //clear stream
            
        }
    
            FPGA_Rev=VI_DIAGS().RegRead(mySegBusPerBoard, LTXC::PHX_VIS72::SEG0::CPIN::FPGA_REV ,0x00000200);
            FPGA_Build_Date=VI_DIAGS().RegRead(mySegBusPerBoard, FPGA_BUILD_DATE,0x20131121);
            bool firstFPGA = false;
            bool secondFPGA = false;
            
            utl_IPinML imySegBusPerBoard = UTL_GetInternalPinML(mySegBusPerBoard);
            pinIter = imySegBusPerBoard.Begin();
            for (int ptr=0; ptr<mySegBusPerBoard.GetNumPins(); ++pinIter, ptr++)
            {
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel(); 
                IntM pinIndex = chan;
                if (( pinIndex < 40 ) && ( false == firstFPGA ))
                {
                    firstFPGA = true;
                    cmd.str("");
                    cmd << "FPGA1 Revision: " << std::dec << ((FPGA_Rev[SITE_1][ptr] & 0xFF0000)>>16);
                    cmd << "." << ((FPGA_Rev[SITE_1][ptr] & 0xFF00)>>8);
                    cmd << "." << (FPGA_Rev[SITE_1][ptr] & 0xFF);
                    cmd << " Build Date: ";

                    if( using_sim )
                    {
                        cmd << "Jan ";
                    }
                    else
                    {
                        switch ((FPGA_Build_Date[SITE_1][ptr] & 0xFF00)>>8)
                        {
                            case 1: cmd << "Jan "; break;
                            case 2: cmd << "Feb "; break;
                            case 3: cmd << "Mrt "; break;
                            case 4: cmd << "Apr "; break;
                            case 5: cmd << "May "; break;
                            case 6: cmd << "Jun "; break;
                            case 7: cmd << "Jul "; break;
                            case 8: cmd << "Aug "; break;
                            case 9: cmd << "Sep "; break;
                            case 16: cmd << "Oct "; break;
                            case 17: cmd << "Nov "; break;
                            case 18: cmd << "Dec "; break;
                            default:
                            {
                                cmd << "-ERROR-"; 
                                DLOG::DLogFailMessage( (*mySegBusPerBoard.Begin()).GetSlotNumber()[ SITE_1 ], chan, 2, "-ERROR-" , "");
                                break;
                            }
                        }
                    }
                    
                    cmd << std::hex << (FPGA_Build_Date[SITE_1][ptr] & 0xFF) << ", ";
                    cmd << std::hex << ((FPGA_Build_Date[SITE_1][ptr] & 0xFFFF0000)>>16);
                    DLOG::DLogPassMessage( (*mySegBusPerBoard.Begin()).GetSlotNumber()[ SITE_1 ], chan, 1, cmd.str().c_str() , "");
                    cmd.str("");
                }
                else
                if (( pinIndex >= 40 ) && ( false == secondFPGA ))
                {
                    secondFPGA = true;
                    cmd << "FPGA2 Revision: "  << std::dec << ((FPGA_Rev[SITE_1][ptr] & 0xFF0000)>>16);
                    cmd << "." << ((FPGA_Rev[SITE_1][ptr] & 0xFF00)>>8);
                    cmd << "." << (FPGA_Rev[SITE_1][ptr] & 0xFF);
                    cmd << " Build Date: ";

                    if( using_sim )
                    {
                        cmd << "Jan ";
                    }
                    else
                    {
                        switch ((FPGA_Build_Date[SITE_1][ptr] & 0xFF00)>>8)
                        {
                            case 1: cmd << "Jan "; break;
                            case 2: cmd << "Feb "; break;
                            case 3: cmd << "Mrt "; break;
                            case 4: cmd << "Apr "; break;
                            case 5: cmd << "May "; break;
                            case 6: cmd << "Jun "; break;
                            case 7: cmd << "Jul "; break;
                            case 8: cmd << "Aug "; break;
                            case 9: cmd << "Sep "; break;
                            case 16: cmd << "Oct "; break;
                            case 17: cmd << "Nov "; break;
                            case 18: cmd << "Dec "; break;
                            default:
                            {
                                cmd << "-ERROR-"; 
                                DLOG::DLogFailMessage( (*mySegBusPerBoard.Begin()).GetSlotNumber()[ SITE_1 ], chan, 2, "-ERROR-" , "");
                                break;
                            }
                        }
                    }
                    
                    cmd << std::hex << (FPGA_Build_Date[SITE_1][ptr] & 0xFF) << ", ";
                    cmd << std::hex << ((FPGA_Build_Date[SITE_1][ptr] & 0xFFFF0000)>>16);
                    DLOG::DLogPassMessage( (*mySegBusPerBoard.Begin()).GetSlotNumber()[ SITE_1 ], chan, 1, cmd.str().c_str() , ""); 
                    cmd.str("");
                }        
            }
        }
   
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
