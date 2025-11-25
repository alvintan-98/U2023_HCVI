// *************************************************************************************
//  Module      : CID_Read_TSB.h
//  Description : Functional test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef CID_READ_TSB_H
#define CID_READ_TSB_H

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
enum ChipID_TestMode   { Display_Only, CompCRC, CompCRC_Display, CompAll, CompAll_Display };
enum ChipID_Line       { Line_200mm, Line_300mm };
enum ChipID_Revision   { Rev_00, Rev_01, Rev_10, Rev_11 };
enum ChipID_CR         { Ooita, Yokkaichi, Iwashiba, AMC, ASPLA, NSM, SEC, TSMC, Toubu};

using namespace LTXC;
using namespace std;

namespace TSB 
{

    class CID_Read_TSB : public CoreFamily
    {
     public:
        CID_Read_TSB();
        virtual ~CID_Read_TSB() { }

        // method entry points
        TM_RETURN        Execute();
        TM_RETURN        Execute(IntS Phase);
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
//      PinML                            TestPins;
        PinML                            GetPins;
        Levels                           LevelsSetup;
        FunctionCall                     CallAfterSetup;
//      EnumS<FUNC_MODE_ENUM>            TestMode;
        StringS                          TestPatterns;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             MinorID;
        BoolS                            DisablePatternDatalog;
        BoolS                            ExecuteSitesSerially;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;

        EnumS<ChipID_DeviceType>         Device_Type;
        EnumS<ChipID_TestMode>           Test_Mode;
        EnumS<ChipID_Line>               Line;
        EnumS<ChipID_Revision>           Revision;
        EnumS<ChipID_CR>                 CR_Factory;

        IntS1D                           CID_Address;
        IntS                             LotNo_Chr;
        IntS                             Free_Bit;

        // sub function
        void             CidAddr_chk(IntS Dnum, IntS F_data, IntS GPin);
        StringS          decoderev(StringS Val);
        StringS          decodeline(StringS Val);
        StringS          decodecr(StringS Val);
        StringS          decodelot(StringS Val);
        IntS             decodewaf(StringS Val);
        IntS             decodexax(StringS Val);
        IntS             decodeyax(StringS Val);
        StringS          decodefree(StringS Val);
        StringS          decodecrc(StringS Val);
        void             printCID(StringS CidRDData);

        
        // class variables
        BoolS                            run_time_characterization;

        // class functions
        TMResultM                        SetupPhase();
        TMResultM                        TestPhase();
        
    private:
        // characterization support
        static CID_Read_TSB  *ParamPtr;
        void                 SetParamPtr() { ParamPtr = this; }
        static TMResultM     Callback();

    };

} // namespace TSB

#endif  // CID_READ_TSB_H
