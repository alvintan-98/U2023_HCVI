// *************************************************************************************
//  Module      : CID_Write_TSB.h
//  Description : CHIP_ID Write test include file
//
//  Copyright 2013 by TOSHIBA CORPORATION. All rights reserved.
// =====================================================================================
//  Version: 1.00  [2013.01.11]  (SHK)Kawamoto       First Edit(Base:CID_WRITE_v222.alg)
// -------------------------------------------------------------------------------------
//     Log_Disp_SW=TURE : Data Log
//                      : No CONTACT OFF(ALLTEST)
// *************************************************************************************

#ifndef CID_Write_H
#define CID_Write_H

#include <Unison.h>
#include "CoreFamily.h" 
#include <iostream>
#include <iomanip>

//enum FUNC_MODE_ENUM { 
//    SETUP,              // Prepares a functional pattern for execution - not currently supported
//    EXECUTE,            // Executes a previously setup functional pattern - not currently supported
//    SETUP_AND_EXECUTE   // Prepares the functional pattern and executes it
//};

enum ChipID_DeviceType { Type_96bitA, Type_96bitB, Type_64bit };
enum ChipID_Revision   { Rev_00, Rev_01, Rev_10, Rev_11 };
enum ChipID_CR         { Ooita, Yokkaichi, Iwashiba, AMC, ASPLA, NSM, SEC, TSMC, Toubu};

using namespace LTXC;
using namespace std;

namespace TSB 
{

    class CID_Write : public CoreFamily
    {
     public:
        CID_Write();
        virtual ~CID_Write() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        EnumS<ChipID_DeviceType>         Device_Type;
        EnumS<ChipID_Revision>           Revision;
        EnumS<ChipID_CR>                 CR_Factory;

        IntS                             LotNo_Chr;
        IntM                             Free_Bit1;
        IntM                             Free_Bit2;
        IntM                             Free_Bit3;
        IntM                             Free_Bit4;
        StringM                          cid_fuse;
        BoolS                            CRC_SW;
        BoolS                            eFuse_SW;
        BoolS                            Data_reverse_SW;
        BoolS                            Dummy_Write_SW;
//        StringSL                         asciic[];
//        StringSL                         refcrc96[];
//        StringSL                         refcrc64[];
//        StringSL                         hexcode[];
//        StringSL                         bincode[];
        
        
        // sub function
        IntM                             FreeBit_Make();
        StringM                          eFuse_Make96();
        BoolS                            IsStartedByProber();

        void                             make_chipid96(IntM free_bitx,StringM& cid_fusex);
        void                             make_chipid64(IntM free_bitx,StringM& cid_fusex);
        

        // class functions
        
    private:
        // characterization support
        static CID_Write    *ParamPtr;
        void                 SetParamPtr() { ParamPtr = this; }

    };

} // namespace TSB

#endif  // CID_Write_H
