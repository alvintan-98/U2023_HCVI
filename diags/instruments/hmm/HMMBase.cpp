// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Author: Dennis Lia
// Date: July, 18 2014
// Description: HMM DCV source file
//

#include "HMMBase.h"
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "config/xseries_hmm/HMM_HardwareDefines.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#define EXCLUDE_DATACORE

#include "AwgHsb/AwgHsb.h"
#include "InitTester.h"

#include "cosmos/cap/area/CapArea.h"         // for GlobalOptions
#include "system/diag/SYSTEMDiag.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace UDS;
using namespace DCV;
using namespace LTXC::Xseries;

// Initialize Static Parameters
RFAutoCalStatusS HMMBase::CalLbStatus = RF_AUTOCAL_NUM;  // no status

BoolS HMMBase::FactoryMode = false;
BoolS HMMBase::ExpandedDatalog = false;
BoolS HMMBase::ResumeCal = false;
BoolS HMMBase::ForceFullCal = true;
BoolS HMMBase::DoSerialMeasure = false;
BoolS HMMBase::AlwaysSaveCalFile = false;
BoolS HMMBase::UseOpToolOpVars = false;
BoolS HMMBase::TaskSetupPass = true;          // assigned by HMMSetupTask TRUE by default - TRUE = Task Setup passed.
BoolS HMMBase::ContinueOnSetupFail = false;   // TRUE = Continue Checker Tests on HMMCheckSetup fail.
BoolS HMMBase::CalConfigPass = false;         // TRUE = passed

StringS HMMBase::TesterNameStr = "";
StringS HMMBase::Brick1SnRevStr = "";
StringS HMMBase::Brick2SnRevStr = "";
StringS HMMBase::SysIdStr = "";
StringS HMMBase::SysIdStr_NS = "";
StringS HMMBase::StartTimeStr = "";
StringS HMMBase::SysIdStr_StartTimeStr = "";
StringS HMMBase::SysIdStr_StartTimeStr_NS = "";

FloatS HMMBase::MaxSourceLevel = 15.0; //10.0;                   
FloatS HMMBase::MinSourceLevel = -10.0;  
                                       //                 
FloatS HMMBase::MeasureLevelBelowMax = 3.0; 
FloatS HMMBase::RefRFFreq = 17.0e9;            

StringS HMMBase::UserCalModeString = "FULL";                       
RFCalibrationScopeS HMMBase::UserCalMode = RF_CALIBRATION_FULL_CAL;              
StringS HMMBase::EngineeringCalModeString = "PARALLEL";               
RFEngineeringCalibrationModeS HMMBase::EngineeringCalMode = RF_ENG_CAL_PARALLEL;
RFEngineeringCalibrationModeS HMMBase::PreviousCalMode = RF_ENG_CAL_PARALLEL; 
  
BoolS HMMBase::HMMTrace = false;  
BoolS HMMBase::DRVTrace = false;  
 
StringS HMMBase::WdspHwType = "WDSP"; 
StringS HMMBase::DigHBHwType = "DIGHB"; // FIXME: Need to support "DIGHB_PHX" as well

FloatS HMMBase::InitializeDelay = 2.0;      // After RF.Initialize()
FloatS HMMBase::LBConnectDelay = 0.100;    // After making ALB port connections
FloatS HMMBase::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS HMMBase::SourceDelay = 0.002;       // Measure After SetSource
FloatS HMMBase::ReflectDelay = 0.0002;     // Measure After switching vector port reflection path
FloatS HMMBase::DigitizerDelay = 0.030;    // Measure After Digitizer change
FloatS HMMBase::FilterDelay = 0.010;       // Measure After IF Filter Path change
FloatS HMMBase::NoiseDelay = 0.025;        // Measure After IF Filter Path change
FloatS HMMBase::DetectorDelay = 0.050;     // Measure After Detector change
FloatS HMMBase::FrequencyDelay = 0.001;    // Measure After Source frequency change
FloatS HMMBase::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS HMMBase::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS HMMBase::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS HMMBase::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS HMMBase::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS HMMBase::AwgDelay = 0.010;          // After Awg change

UnsignedS HMMBase::Override_DownConvertCaptureSize = 0;
FloatS    HMMBase::Override_DownConvertIfFreq = 0.0;
FloatS    HMMBase::Override_DownConvertSampleFreq = 0.0;
UnsignedS HMMBase::Override_DownConvertNumUtps = 0;
UnsignedS HMMBase::Override_DownConvertCapturesPerLoop = 0;
FloatS    HMMBase::Override_DownConvertLevelSettleTime = 0.0;
BoolS     HMMBase::DownConvertEnabled = true;

// Constructor
//--------------------------------------------------------------------------------------------------------
HMMBase::HMMBase()
{
    // defaults here...assigned in TaskGroupSetup()
    HMMDiagName = ""; 
    UserCalModeString = "FULL";
    UserCalMode = RF_CALIBRATION_FULL_CAL;
    EngineeringCalModeString = "PARALLEL";
    EngineeringCalMode = RF_ENG_CAL_PARALLEL;
    UseServiceFFF = false;
    UseDefaultFFF = false;
    OpVarName = "";
}


//--------------------------------------------------------------------------------------------------------
// Destructor
HMMBase::~HMMBase()
{

}

//--------------------------------------------------------------------------------------------------------
BoolS HMMBase::GetResumeCal()          // get Global Option: OpVar "ResumeCal"
{
    HMM_TRACE_BEGIN("GetResumeCal")

    BoolS rtnCalResume = ResumeCal; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "ResumeCal";
        rtnCalResume = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("HMM");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ResumeCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ResumeCal" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnCalResume = bValue;
            if( HMMTrace ) cout << "HMM Instrument Specific Global Variable: ResumeCal = " << rtnCalResume  << endl;
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "HMM Instrument Specific Global Variable ResumeCal Error:" << endl << err.what() << endl << ", Defaulting to " << rtnCalResume << endl;
        }
        catch( ... )
        {
            cout << "HMM Instrument Specific Global Variable ResumeCal Error: Unknown error detected" << ", Defaulting to " << rtnCalResume << endl;
        }
    }

    HMM_TRACE_END("GetResumeCal")
    return( rtnCalResume );
} // GetResumeCal

//--------------------------------------------------------------------------------------------------------
BoolS HMMBase::GetForceFullCal()       // get Global Option: OpVar "ForceFullCal"
{
    HMM_TRACE_BEGIN("GetForceFullCal")

    BoolS rtnForceFullCal = ForceFullCal; // initially defined statically as true

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "IncrementalCal";
        rtnForceFullCal = !GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("HMM");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "IncrementalCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "Incremental" parameters type is 'Checkbox'(bool), so use getB() - inverse of ForceFullCal
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnForceFullCal = !bValue;
            if( HMMTrace ) cout << "HMM Instrument Specific Global Variable: ForceFullCal = " << rtnForceFullCal  << endl;
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "HMM Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error:" << endl << err.what() << endl << ", Defaulting to " << rtnForceFullCal << endl;
        }
        catch( ... )
        {
            cout << "HMM Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error: Unknown error detected" << ", Defaulting to " << rtnForceFullCal << endl;
        }
    }

    HMM_TRACE_END("GetForceFullCal")
    return( rtnForceFullCal );
} // GetForceFullCal

//--------------------------------------------------------------------------------------------------------
BoolS HMMBase::GetExpandedDatalog()    // get Global Option:  "ExpandedDatalog"
{
    HMM_TRACE_BEGIN("GetExpandedDatalog")

    BoolS rtnExpandedDatalog = ExpandedDatalog; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "ExpandedDatalog";
        rtnExpandedDatalog = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("HMM");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ExpandedDatalog";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ExpandedDatalog" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnExpandedDatalog = bValue;
            if( HMMTrace ) cout << "HMM Instrument Specific Global Variable: ExpandedDatalog = " << rtnExpandedDatalog  << endl;
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "HMM Instrument Specific Global Variable ExpandedDatalog Error:" << endl << err.what() << endl << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
        catch( ... )
        {
            cout << "HMM Instrument Specific Global Variable ExpandedDatalog Error: Unknown error detected" << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
    }

    HMM_TRACE_END("GetExpandedDatalog")
    return( rtnExpandedDatalog );
} // GetExpandedDatalog

//--------------------------------------------------------------------------------------------------------
BoolS HMMBase::GetUseServiceFFF()      // get Global Option:  "UseServiceFFF"
{
    HMM_TRACE_BEGIN("GetUseServiceFFF")

    BoolS rtnUseServiceFFF = UseServiceFFF; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "UseServiceFFF";
        rtnUseServiceFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("HMM");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseServiceFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseServiceFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseServiceFFF = bValue;
            if( HMMTrace ) cout << "HMM Instrument Specific Global Variable: UseServiceFFF = " << rtnUseServiceFFF  << endl;
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "HMM Instrument Specific Global Variable UseServiceFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
        catch( ... )
        {
            cout << "HMM Instrument Specific Global Variable UseServiceFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
    }

    HMM_TRACE_END("GetUseServiceFFF")
    return( rtnUseServiceFFF );
} // GetUseServiceFFF

//--------------------------------------------------------------------------------------------------------
BoolS HMMBase::GetUseDefaultFFF()      // get Global Option:  "UseDefaultFFF"
{
    HMM_TRACE_BEGIN("GetUseDefaultFFF")

    BoolS rtnUseDefaultFFF = UseDefaultFFF; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "UseDefaultFFF";
        rtnUseDefaultFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("HMM");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseDefaultFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseDefaultFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseDefaultFFF = bValue;
            if( HMMTrace ) cout << "HMM Instrument Specific Global Variable: UseDefaultFFF = " << rtnUseDefaultFFF  << endl;
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "HMM Instrument Specific Global Variable UseDefaultFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
        catch( ... )
        {
            cout << "HMM Instrument Specific Global Variable UseDefaultFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
    }

    HMM_TRACE_END("GetUseDefaultFFF")
    return( rtnUseDefaultFFF );
} // GetUseDefaultFFF

//--------------------------------------------------------------------------------------------------------
void HMMBase::GetGlobalOptions()       // get Global Options GetResumeCal,GetForceFullCal,GetExpandedDatalog,GetUseServiceFFF,GetUseDefaultFFF
{
    HMM_TRACE_BEGIN("GetGlobalOptions")


    if( IS_SIM )
    {
        cout << "USING SIMULATION " << endl;

        // Indicate whether the Target value will be datalogged instead of the Actual value ( Get DLogUseTargetInSim SMC+ Datalog Preferences )
        if( HMMTrace )
        {
            try
            {
                LTXC::Cosmos::CapArea::Pointer capDatalogArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
                cout << " HMMBase CAP created: capDatalogArea = " << capDatalogArea->getAreaName().c_str() << std::endl;
                cout << "HMMBase CAP HELP: " << capDatalogArea->help("") << endl;

                // "Datalog target value when simulating" boolean preference
                bool dLogUseTargetInSim;
                capDatalogArea->getB("DLogUseTargetInSim", dLogUseTargetInSim);
                cout << "capDatalogArea->getB(\"DLogUseTargetInSim\", " << dLogUseTargetInSim  << ")" << endl;
            }
            catch( Cosmos::RuntimeError& err )
            {
                cout << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: " << std::endl << err.what() << std::endl << std::endl;
            }
            catch( ... )
            {
                cout << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: Unknown error detected." << std::endl;
            }
        }
    }

    FactoryMode  = GetFactoryMode();
    ResumeCal    = GetResumeCal();
    ForceFullCal = GetForceFullCal();
    ExpandedDatalog = GetExpandedDatalog();
    UseServiceFFF = GetUseServiceFFF();
    UseDefaultFFF = GetUseDefaultFFF();
    if( UseServiceFFF || UseDefaultFFF ) ForceFullCal = false;  // must have an existing RF32Calibration file in incremental mode
    if( HMMTrace || UseServiceFFF || UseDefaultFFF )
    {
        cout << "FactoryMode = " << FactoryMode <<  endl;
        cout << "ResumeCal = " << ResumeCal <<  endl;
        cout << "ForceFullCal = " << ForceFullCal <<  endl;
        cout << "ExpandedDatalog = " << ExpandedDatalog <<  endl;
        cout << "UseServiceFFF = " << UseServiceFFF <<  endl;
        cout << "UseDefaultFFF = " << UseDefaultFFF <<  endl;
    }

    HMM_TRACE_END("GetGlobalOptions")
} // GetGlobalOptions()

//--------------------------------------------------------------------------------------------------------
void HMMBase::Inventory()
{
    HMM_TRACE_BEGIN("Inventory")

    cout << endl << endl << "********************************************************************************" << endl;
    cout <<                 "******************************   RF System Inventory   *************************" << endl;
    cout <<                 "********************************************************************************" << endl << endl;

    InventoryDIGs();

    InventoryGENs();

    InventoryBRICKs();

    HMM_TRACE_END("Inventory")
} // Inventory


//--------------------------------------------------------------------------------------------------------
void HMMBase::InventoryDIGs()
{
    HMM_TRACE_BEGIN("InventoryDIGs")

    StringS dlogMessage;
    StringS readString;
    StringS readPN;

    dlogMessage = StringS("***************************     DIG (WDSP or DIGHB)     *****************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    StringS digType = "";
    StringS digPN = "";

    const int maxNumDigSlots = RFDIAG.GetNumDIGs();
    for( int digSlotIndex = 0; digSlotIndex < maxNumDigSlots; digSlotIndex++ )
    {
        // Skip empty slots
        HMM_TRACE("digSlotIndex",digSlotIndex)
        IntS  digTesterBusSlot = RFDIAG.GetDIGSlot(digSlotIndex);
        HMM_TRACE("digTesterBusSlot",digTesterBusSlot)
        if( digTesterBusSlot < 0 )
        {
            continue;
        }

        LTXC::Core::Instrument *dig = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digTesterBusSlot);
        const LTXC::Core::Instrument::InstrModList &mods(dig->getModules());
        const LTXC::Core::InstrumentModule &mod(*mods[0]);
        const LTXC::Core::InstrumentInfo &iInfo(mod.getInstrInfo());
        const LTXC::Core::InstrumentId &instrId(iInfo.getId());

        // Identify slots with wrong instrumets
        HMM_TRACE("digTesterBusSlot",digTesterBusSlot)
        const std::string &partNum(instrId.partNum());
        readPN   = partNum.substr(0, 8).c_str();
        HMM_TRACE("readPN",readPN)

        dlogMessage = StringS("Slot ") + digTesterBusSlot +  StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Part Number
        const std::string &partName(instrId.partName());
        digType = partName.c_str();
        HMM_TRACE_STR("Reading Dig Part Number")
        dlogMessage = StringS("\t") + digType + StringS(" Part Number     ") + StringS(partNum.c_str()) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Serial Number
        const std::string &serialNum(instrId.serialNum());
        HMM_TRACE_STR("Reading Dig Serial Number")
        dlogMessage = StringS("\t") + digType + StringS(" Serial Number   ") + StringS(serialNum.c_str()) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Version
        const std::string &boardVersion(instrId.variationId());
        HMM_TRACE_STR("Reading Dig Board Version")
        dlogMessage = StringS("\t") + digType + StringS(" Board Version   ") + StringS(boardVersion.c_str()) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revisiom
        const std::string &boardRevision(instrId.revisionId());
        HMM_TRACE_STR("Reading Dig BoardRevision")
        dlogMessage = StringS("\t") + digType + StringS(" Board Revision  ") + StringS(boardRevision.c_str()) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //FPGA Revisiom
        HMM_TRACE_STR("Reading Dig FPGA Revision")

        HMM_TRACE_STR("FPGA_Revision = dig->getModule(\"SEG1\").getFpga(digType).getDesignRev();")
        unsigned int FPGA_Revision = 0;
        if (mod.getFpgaList().size() > 0) FPGA_Revision = mod.getFpgaList()[0]->getDesignRev();
        HMM_TRACE("FPGA_Revision", FPGA_Revision)

        std::string modNameSeg1;
        std::string modNameSeg2;
        std::string fpgaName;
        bool validDig(false);
        if (digType.Find(WdspHwType) >= 0) 
        {
          modNameSeg1 = "WDSP_DIGSeg1";
          modNameSeg2 = "WDSP_DIGSeg2";
          fpgaName = "Sailboat";
          validDig = true;
        }
        else if (digType.Find(DigHBHwType) >= 0) 
        {
          modNameSeg1 = "SEG1";
          modNameSeg2 = "SEG2";
          fpgaName = "DIGHB";
          validDig = true;
        }
        if (validDig)
        {
          LTXC::Core::Instrument *digInstr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digTesterBusSlot);
          // Check Seg1, fpga revision
          Core::InstrumentModule &digSeg1Mod = digInstr->getModule(modNameSeg1);
          Core::Fpga &digSeg1Fpga(digSeg1Mod.getFpga(fpgaName));
          int fpgaRevSeg1(digSeg1Fpga.getDesignRev());      
          IO.Print(dlogMessage, "\t%s FPGA Revision Seg 1   %hu.%hu.%hu", digType,(UnsignedS)((fpgaRevSeg1 >> 16) & 0xFF), (UnsignedS)((fpgaRevSeg1 >> 8) & 0xFF), (UnsignedS)(fpgaRevSeg1 & 0xFF));
          pDatalogger->DLogTestMessage(1, dlogMessage);

          // Check Seg2, fpga revision
          Core::InstrumentModule &digSeg2Mod = digInstr->getModule(modNameSeg2);
          Core::Fpga &digSeg2Fpga(digSeg2Mod.getFpga(fpgaName));
          int fpgaRevSeg2(digSeg2Fpga.getDesignRev());  
          IO.Print(dlogMessage, "\t%s FPGA Revision Seg 2   %hu.%hu.%hu", digType,(UnsignedS)((fpgaRevSeg2 >> 16) & 0xFF), (UnsignedS)((fpgaRevSeg2 >> 8) & 0xFF), (UnsignedS)(fpgaRevSeg2 & 0xFF));
          pDatalogger->DLogTestMessage(1, dlogMessage);
        }

    } // for digSlotIndex

    dlogMessage = StringS("\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    HMM_TRACE_END("InventoryDIGs")
}

//--------------------------------------------------------------------------------------------------------
void HMMBase::InventoryGENs()
{
    HMM_TRACE_BEGIN("InventoryGENs")

//    IF_SIM return; // don't do inventory on sim

    StringS dlogMessage;
    StringS readString;
    StringS readPN;
    StringS ManuFactureString;
    StringS GeneratorTypeString;
    StringS GeneratorIDString;
    StringS GeneratorFirmWare;
    StringS GeneratorSerialNumber;
    int commaCount, lastComma;
    int crPos;

    // ---------
    // Find GENs
    // ---------

    dlogMessage = StringS("***************************       RF Generators      ***************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);
    PinM hmmPin;

    bool generator1 = false;
    bool generator2 = false;
    bool generator3 = false;
    bool generator4 = false;

    for( int BrickNum = 1; BrickNum <= RFDIAG.GetNumBricks(); BrickNum++ )
    {
        hmmPin = "Slot230_HMM_1";

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            if( HMMTrace ) cout << "generatorOption = " << generatorOption << endl;

            // Define Setups
            if( hmmPin.Valid() )
            {
                IF_TESTER RFDIAG.DefineSetup("Setup", hmmPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                IF_TESTER RF.SelectSetup("Setup");
                IF_TESTER RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                cout << "Setup is not valid" << endl;
            }


            if( IS_TESTER && RFDIAG.GetSetupResolved() )
            {

                RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(hmmPin);
                //skip generators that were already done
                if( (generatorID[SITE_1][0] == RF_GENERATOR_1 && generator1) || (generatorID[SITE_1][0] == RF_GENERATOR_2 && generator2) || (generatorID[SITE_1][0] == RF_GENERATOR_3 && generator3) || (generatorID[SITE_1][0] == RF_GENERATOR_4 && generator4) ) continue;

                switch( generatorID[SITE_1][0] )
                {
                case RF_GENERATOR_1:
                    generator1 = true; break;
                case RF_GENERATOR_2:
                    generator2 = true; break;
                case RF_GENERATOR_3:
                    generator3 = true; break;
                case RF_GENERATOR_4:
                    generator4 = true; break;
                } //Switch

                // get generator name and model number
                IF_TESTER RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                readString = "No Gen Response";
                IF_TESTER readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);

                for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
                {
                    if( readString[crPos] == ',' )
                    {
                        commaCount++;
                        switch( commaCount )
                        {
                        case 1:
                            ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
                        case 2:
                            GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
                        case 3:
                            GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                            GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
                        } //Switch
                    } //if = ","
                } //if ReadString =","


                //Strip out the serial number
                for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
                {
                    if( GeneratorIDString[charcount] == '/' ) GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
                }

                hmmPin = "Slot230_HMM_1";
                IF_TESTER RF.DefineSetup("TestSetup", hmmPin, RF_MEASURE);
                IF_TESTER RF.SelectSetup("TestSetup");
                IF_TESTER RF.ResolveSetup("TestSetup");
                IF_TESTER RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);
                StringS optString = "Sim Response";
                IF_TESTER optString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);


                cout << "Generator ID " << generatorID[SITE_1][0] << endl;
                cout << "\tManuFacture               " << ManuFactureString << endl;
                cout << "\tGenerator Type            " << GeneratorTypeString << endl;
                //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
                cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
                cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
                cout << "\tGenerator Options         " << optString << endl << endl;
            } //if resolved
        } //for generator option
    } //for Brick


    // ---------
    // Find LOs
    // ---------

    //Generator options
    IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);
    readString = "No LO Gen";
    IF_TESTER readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);

    //Parse the generator string
    for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
    {
        if( readString[crPos] == ',' )
        {
            commaCount++;
            switch( commaCount )
            {
            case 1:
                ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
            case 2:
                GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
            case 3:
                GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
            } //Switch
        } //if = ","
    } //for commaCount


    //parse the Gen serial number
    for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
    {
        if( GeneratorIDString[charcount] == '/' ) GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
    }

    //Generator options
    hmmPin = "Slot230_HMM_1";
    IF_TESTER RF.DefineSetup("TestSetup", hmmPin, RF_MEASURE);
    IF_TESTER RF.SelectSetup("TestSetup");
    IF_TESTER RF.ResolveSetup("TestSetup");

    IF_TESTER RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_OPTIONS_ID);

    StringS optString = "No Response";
    IF_TESTER optString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);
    cout << "Generator ID 5" << endl;
    cout << "\tManufacture               " << ManuFactureString << endl;
    cout << "\tGenerator Type            " << GeneratorTypeString << endl;
    //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
    cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
    cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
    cout << "\tGenerator Options         " << optString << endl << endl;

    HMM_TRACE_END("InventoryGENs")
}

//--------------------------------------------------------------------------------------------------------
void HMMBase::InventoryBRICKs()
{
    HMM_TRACE_BEGIN("InventoryBRICKs")

 //   IF_SIM return; // don't do inventory in sim

    StringS dlogMessage;
    StringS readString;
    StringS readPN;

        // -----------
    // Find BRICKs
    // -----------

	dlogMessage = StringS("**************************    RF32 or RED DRAGON Bricks   **********************\n");
	pDatalogger->DLogTestMessage(1, dlogMessage);
	UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
	static UnsignedS Slot, Offset, Module;
	static StringS  SerialNum, PartNum, BoardVer, BoardRev;
	string BrickName;

	// Get Brick Name
	BrickName = SYSTEMDIAG.GetInstrumentNameForSlot(228);
	// Remove "_BRICK" from RF32_BRICK
	string EraseBrick = "_BRICK";
	std::string::size_type BrickNameSize = BrickName.find(EraseBrick);
	if (BrickNameSize != std::string::npos)
		BrickName.erase(BrickNameSize, EraseBrick.length());

	if (BrickName == "RED_DRAGON")
		RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
	else if (BrickName == "RF32")
		RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);

	for( UnsignedS brickIndex = 1; brickIndex <= RFDIAG.GetNumBricks(); ++brickIndex )
	{

		IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)brickIndex));
		if( brickTesterBusSlot < 0 )
		{
			continue;                   //	if the slot is not there, then don't try for it
		}

		UnsignedS PortmoduleIndex = 1;
		UnsignedS MuxmoduleIndex = 1;

		// ---------------------
		// MODULE SUPPORT BOARDs
		// ---------------------

		dlogMessage = StringS(BrickName.c_str()) + StringS(" Brick Number ") + brickIndex;
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// Part Number
		dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// Serial Number
		dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		//Board Version
		dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		//Board Revisiom
		dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// FPGA Revisiom
		dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(brickIndex) + StringS("\n\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);


		// -------
		// MODULEs
		// -------

		for( UnsignedS moduleIndex = 1; moduleIndex <= 7; ++moduleIndex )
		{

			IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)brickIndex));

			if( moduleIndex == 2 || moduleIndex == 3 || moduleIndex == 5 || moduleIndex == 6 )  //port module
			{

				Offset = 0x10 + moduleIndex;
				dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Revsion  ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" CPLD Revision  ") + RFDIAG.GetPortCPLDRevision(brickIndex, PortmoduleIndex) + StringS("\n\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				++PortmoduleIndex;
			}
			else  //mux module
			{
				Offset = 0x10 + moduleIndex;
				dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex + StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex + StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision(brickIndex, MuxmoduleIndex) + StringS("\n\n");
				pDatalogger->DLogTestMessage(1, dlogMessage);
				++MuxmoduleIndex;
			}
		}
	} //For Brick

	dlogMessage = StringS("**************************           HMM Brick          **********************\n");
	pDatalogger->DLogTestMessage(1, dlogMessage);

	RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
	UnsignedS hmmBrick = 3;
	IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)hmmBrick));

	if( brickTesterBusSlot > 0 ) //	if the slot is not there, then don't try for it
	{
		// ---------------------
		// MODULE SUPPORT BOARDs
		// ---------------------

		dlogMessage = StringS("HMM Brick Number ") + hmmBrick;
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// Part Number
		dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// Serial Number
		dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		//Board Version
		dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		//Board Revisiom
		dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// FPGA Revisiom
		dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(hmmBrick) + StringS("\n\n");
		pDatalogger->DLogTestMessage(1, dlogMessage);

		// -------
		// MODULEs
		// -------

		PinML hmmPins("ALL_HMM"); // All pins from adapter board.
		UnsignedS numHmmModules = hmmPins.GetNumPins() / 2;
		for (UnsignedS hmmModuleNum = 1; hmmModuleNum <= numHmmModules; ++hmmModuleNum )
		{
			if ( !RFDIAG.IsHmmValid(hmmBrick, hmmModuleNum))
			{
				continue;
			}
			Offset = 0x10 + hmmModuleNum; // Offset required for SYSTEMDIAG reads.
			dlogMessage = StringS("\tModule ") + hmmModuleNum + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
			pDatalogger->DLogTestMessage(1, dlogMessage);
			dlogMessage = StringS("\tModule ") + hmmModuleNum + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
			pDatalogger->DLogTestMessage(1, dlogMessage);
			dlogMessage = StringS("\tModule ") + hmmModuleNum + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
			pDatalogger->DLogTestMessage(1, dlogMessage);
			dlogMessage = StringS("\tModule ") + hmmModuleNum + StringS(" Board Revsion  ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
			pDatalogger->DLogTestMessage(1, dlogMessage);
			dlogMessage = StringS("\tModule ") + hmmModuleNum + StringS(" CPLD Revision  ") + RFDIAG.GetHmmCPLDRevision(hmmBrick, hmmModuleNum) + StringS("\n\n");
			pDatalogger->DLogTestMessage(1, dlogMessage);
		}
	} // if( brickTesterBusSlot > 0 )


	// Calibration State
	GetRFCalFileStatus(dlogMessage);
	dlogMessage = StringS("\t") + dlogMessage + StringS("\n\n");
	pDatalogger->DLogTestMessage(1, dlogMessage);


    dlogMessage = StringS("********************************************************************************\n\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    HMM_TRACE_END("InventoryBRICKs")
}

//--------------------------------------------------------------------------------------------------------
void HMMBase::Identification()
{
    HMM_TRACE_BEGIN("Identification")

    TesterNameStr = getenv("LTX_TESTER");
    for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum )
    {

        IntS testerBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((unsigned int)brickNum));
        if( testerBusSlot < 0 )
        {
            continue;
        }
        if( brickNum == 1 )
        {
            Brick1SnRevStr = SYSTEMDIAG.ReadSerialNumber(testerBusSlot) + "_" + SYSTEMDIAG.ReadBoardRevision(testerBusSlot);
            SysIdStr = TesterNameStr + " " + Brick1SnRevStr;
            SysIdStr_NS = TesterNameStr + "_" + Brick1SnRevStr; // NS = no space
        }
        else
        {
            Brick2SnRevStr = SYSTEMDIAG.ReadSerialNumber(testerBusSlot) + "_" + SYSTEMDIAG.ReadBoardRevision(testerBusSlot);
            SysIdStr += " " + Brick2SnRevStr;
            SysIdStr_NS += "_" + Brick2SnRevStr; // NS = no space
        }
    } //for(UnsignedS brickNum

    // Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock
    StartTimeStr = GetDateTimeString();
    SysIdStr_StartTimeStr = SysIdStr + " " + StartTimeStr;
    SysIdStr_StartTimeStr_NS = SysIdStr_NS + "_" + StartTimeStr;

    HMM_TRACE( "SysIdStr_StartTimeStr",SysIdStr_StartTimeStr)
    HMM_TRACE( "SysIdStr_StartTimeStr_NS",SysIdStr_StartTimeStr_NS)   

    HMM_TRACE_END("Identification")
}


//--------------------------------------------------------------------------------------------------------
void HMMBase::TaskGroupSetup(HMM_DIAG_TYPE diagType)                // Hardware setup for Group
{


    HMM_TRACE_BEGIN("TaskGroupSetup")
    HMM_TRACE("diagType",diagType)

    //-----------------Get TaskGroupSetup CharParams ----------------------------------------------------------------------------------------------------------------------------


    // set DCVBase::DRVTrace to communicate to the drivers that they should display verbose RF32 tracing .
    // CharParam or Opvar Overrides is equivalent to environment variable RF32_DEBUG_INFO and RF32_DEBUG_TRACE 
    DRVTrace = false;
    if( !GetCharParameter("DRVTrace", DRVTrace) ) cout << "HMMTrace CharParam Not Found: Default to  " << DRVTrace << endl;
    if( UseOpToolOpVars ) { OpVarName = "RF32_TRACE"; DRVTrace = GetBoolOpVar(OpVarName); }

	// Do not turn on DRVTrace if any of these RF32_DEBUG_XXX environment variables are set. 
	if (getenv("RF32_DEBUG_FILE") ||
		getenv("RF32_DEBUG_TRACE") ||
		getenv("RF32_DEBUG_TRACE_MODULE") ||
		getenv("RF32_DEBUG_INFO") ||
		getenv("RF32_DEBUG_REGISTERS") ||
		getenv("RF32_DEBUG_GENERATORS") ||
		getenv("RF32_DEBUG_DUMP")
		)
	{
		DRVTrace = false;
	}
	else // Debug should initially be OFF, otherwise we cannot turn it OFF once it is set to ON and we disable DRVTrace
	{
		RFDIAG.SetDebug( RF_DEBUG_OFF);
	}
    if(DRVTrace) RFDIAG.SetDebug( (UTL::RF_DEBUG)( RF_DEBUG_INFO | RF_DEBUG_TRACE ) );

    //--------------------Set Simulation Values ----------------------------------------------------------------------------------------------------------------

    if( IS_SIM )
    {
    }

    //--------------------Initialize HMM ------------------------------------------------------------------------------------------------------------------------

    //HMM_TRACE_STR("Initializing the RF Subsystem RF_INITIALIZE_FULL")
    //RF.Initialize();
    //TODO put back to full
    HMM_TRACE_STR("Initializing the RF Subsystem RF_INITIALIZE_PARTIAL MCOLLINS PUT back to full")
    IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER TIME.Wait(InitializeDelay);

    // make sure we reset the timeout back to 1s
    float tOut = 1000e-3;
    DSP.SetTimeout(tOut);

    //--------------------Inventory -----------------------------------------------------------------------------------------------------------------------------

    Inventory();

    //--------------------Test System Identification -----------------------------------------------------------------------------------------------------------------------------

    Identification();

    //--------------------Global Options ------------------------------------------------------------------------------------------------------------------------

    GetGlobalOptions();

    //--------------------Turn on Loadboard Power ---------------------------------------------------------------------------------------------------------------

    TurnOnLoadboardPower();

    //--------------------Open the Loadboard --------------------------------------------------------------------------------------------------------------------

    OpenLoadboard();

    //--------------------Diag Type Specific---------------------------------------------------------------------------------------------------------------------

    switch( diagType )
    {
    case HMM_DIAG_TYPE_CAL:
        HMMDiagName = "HMMCal";

        CalPass = true; // initialize static variable. &= with TaskPass in DCVBase.
       // pHMMCalObj = getHMMCalObj(); // assure that calfile matches the HMM calfile on the system

        HMM_TRACE_STR("Use Nominal cal Factors")
        IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);

        // set the HMMBase::DoSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        HMMBase::DoSerialMeasure = false;
        if( !GetCharParameter("DoSerialMeasure", DoSerialMeasure) ) cout << "Internal Error: Characaterization Parameter DoSerialMeasure not found, defaulting to " << DoSerialMeasure << endl;
        if( UseOpToolOpVars )
        { OpVarName = "DO_SERIAL_MEASURE"; DoSerialMeasure = GetBoolOpVar(OpVarName); }
        if( UseServiceFFF || UseDefaultFFF ) DoSerialMeasure = true; // this will make it easier for manufactring and service when trouble shooting
        if( DoSerialMeasure != false ) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

        HMMBase::AlwaysSaveCalFile = false;
        if( !GetCharParameter("AlwaysSaveCalFile", AlwaysSaveCalFile) ) cout << "Internal Error: Characaterization Parameter AlwaysSaveCalFile not found, defaulting to " << AlwaysSaveCalFile << endl;
        if( UseOpToolOpVars )
        { OpVarName = "HMM_ALWAYS_SAVE_CALFILE"; AlwaysSaveCalFile = GetBoolOpVar(OpVarName); }
        if( AlwaysSaveCalFile != false ) cout << "AlwaysSaveCalFile = " << AlwaysSaveCalFile <<  endl;

        //---------------------------------------------
        // Override Down Conveter properties for debug
        //---------------------------------------------
        HMMBase::Override_DownConvertCaptureSize = 0;
        if( !GetCharParameter("Override_DownConvertCaptureSize", Override_DownConvertCaptureSize) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertCaptureSize not found, defaulting to " << Override_DownConvertCaptureSize << endl;
        if( UseOpToolOpVars ) 
        { OpVarName = "HMM_OVERRIDE_DDC_CAPTURESIZE"; Override_DownConvertCaptureSize = GetInt_OpVar(OpVarName); }
        if( Override_DownConvertCaptureSize != 0 ) cout << "Override_DownConvertCaptureSize = " << Override_DownConvertCaptureSize <<  endl;

        HMMBase::Override_DownConvertIfFreq = 0.0;
        if( !GetCharParameter("Override_DownConvertIfFreq", Override_DownConvertIfFreq) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertIfFreq not found, defaulting to " << Override_DownConvertIfFreq << endl;
        if( UseOpToolOpVars ) 
        { OpVarName = "HMM_OVERRIDE_DDC_IFFREQ"; Override_DownConvertIfFreq = GetFloatOpVar(OpVarName); }
        if( Override_DownConvertIfFreq != 0.0 ) cout << "Override_DownConvertIfFreq = " << Override_DownConvertIfFreq <<  endl;

        HMMBase::Override_DownConvertSampleFreq = 0.0;
        if( !GetCharParameter("Override_DownConvertSampleFreq", Override_DownConvertSampleFreq) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertSampleFreq not found, defaulting to " << Override_DownConvertSampleFreq << endl;
        if( UseOpToolOpVars ) 
        { OpVarName = "HMM_OVERRIDE_DDC_SAMPLEFREQ"; Override_DownConvertSampleFreq = GetFloatOpVar(OpVarName); }
        if( Override_DownConvertSampleFreq != 0.0 ) cout << "Override_DownConvertSampleFreq = " << Override_DownConvertSampleFreq <<  endl;

        HMMBase::Override_DownConvertNumUtps = 0;
        if( !GetCharParameter("Override_DownConvertNumUtps", Override_DownConvertNumUtps) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertNumUtps not found, defaulting to " << Override_DownConvertNumUtps << endl;
        if( UseOpToolOpVars ) 
        { OpVarName = "HMM_OVERRIDE_DDC_NUMUTPS"; Override_DownConvertNumUtps = GetInt_OpVar(OpVarName); }
        if( Override_DownConvertNumUtps != 0 ) cout << "Override_DownConvertNumUtps = " << Override_DownConvertNumUtps <<  endl;

        HMMBase::Override_DownConvertCapturesPerLoop = 0;
        if( !GetCharParameter("Override_DownConvertCapturesPerLoop", Override_DownConvertCapturesPerLoop) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertCapturesPerLoop not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if( UseOpToolOpVars )
        { OpVarName = "HMM_OVERRIDE_DDC_CAPTURESPERLOOP"; Override_DownConvertCapturesPerLoop = GetInt_OpVar(OpVarName); }
        if( Override_DownConvertCapturesPerLoop != 0 ) cout << "Override_DownConvertCapturesPerLoop = " << Override_DownConvertCapturesPerLoop <<  endl;

        HMMBase::Override_DownConvertLevelSettleTime = 0.0;
        if( !GetCharParameter("Override_DownConvertLevelSettleTime", Override_DownConvertLevelSettleTime) ) cout << "Internal Error: Characaterization Parameter Override_DownConvertLevelSettleTime not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if( UseOpToolOpVars ) 
        { OpVarName = "HMM_OVERRIDE_DDC_LEVELSETTLETIME"; Override_DownConvertLevelSettleTime = GetFloatOpVar(OpVarName); }
        if( Override_DownConvertLevelSettleTime != 0 ) cout << "Override_DownConvertLevelSettleTime = " << Override_DownConvertLevelSettleTime <<  endl;

        HMMBase::DownConvertEnabled = true;
        if( !GetCharParameter("DownConvertEnabled", DownConvertEnabled) ) cout << "DownConvertEnabled CharParam Not Found: Default to  " << DownConvertEnabled << endl;
        if( UseOpToolOpVars )
        { OpVarName = "HMM_DDC_ENABLED"; DownConvertEnabled = GetBoolOpVar(OpVarName); }
        if( DownConvertEnabled != true ) cout << "DownConvertEnabled = " << DownConvertEnabled <<  endl; 

		// ContinueOnSetupFail is mainly used for DCV debug to communicate to other checker tasks that they should Enable Checker Tests that do not require AutoCalLB, SWG or DragonRF calibration.
		ContinueOnSetupFail = false;
		if( !GetCharParameter("ContinueOnSetupFail", ContinueOnSetupFail) ) cout << "ContinueOnSetupFail CharParam Not Found: Default to  " << ContinueOnSetupFail << endl;
		if( UseOpToolOpVars )
		{ OpVarName = "CONTINUE_ON_SETUP_FAIL"; ContinueOnSetupFail = GetBoolOpVar(OpVarName); }
		if( ContinueOnSetupFail != false ) cout << "ContinueOnSetupFail = " << ContinueOnSetupFail <<  endl;

		// Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
		CalConfigPass = ConfigureCalObject(diagType);
		HMM_TRACE("CalConfigPass",CalConfigPass)
        break;

    case HMM_DIAG_TYPE_CHECK:
        HMMDiagName = "HMMCheck";

		HMM_TRACE_STR("Use Nominal cal Factors")
		IF_TESTER RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
        break;

    case HMM_DIAG_TYPE_VERIFY:
        HMMDiagName = "HMMVerfiy";

       // pHMMCalObj = getHMMCalObj(); // assures that calfile matches the HMM calfile on the system

        // set the HMMBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        HMMBase::DoSerialMeasure = false;
        if( !GetCharParameter("DoSerialMeasure", DoSerialMeasure) ) cout << "DoSerialMeasure CharParam Not Found: Default to  " << DoSerialMeasure << endl;
        if( UseOpToolOpVars )
        { OpVarName = "DO_SERIAL_MEASURE"; DoSerialMeasure = GetBoolOpVar(OpVarName); }
        if( UseServiceFFF || UseDefaultFFF ) DoSerialMeasure = true;  // this will make it easier for manufactring and service when trouble shooting
        if( DoSerialMeasure != false ) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

		// Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
		CalConfigPass = ConfigureCalObject(diagType);
		HMM_TRACE("CalConfigPass",CalConfigPass)
		break;

    default:
        HMMDiagName = "HMMUnknown";
        break;

    } // switch( diagType)

	if (HMMBase::CalLbStatus==!RF_AUTOCAL_OK && IS_TESTER)
           pDatalogger->DLogFailMessage(228, 1, 0, "HMM Loadboard not open","");






    HMM_TRACE_END("TaskGroupSetup")
} // TaskGroupSetup


//--------------------------------------------------------------------------------------------------------
void HMMBase::TaskGroupCleanup(bool is_reset, HMM_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    HMM_TRACE_BEGIN("TaskGroupCleanup")
    HMM_TRACE("diagType",diagType)

    // Reset any Instruments connected to the Loadboard 
	if (HMMBase::CalLbStatus==RF_AUTOCAL_OK && IS_TESTER)
	{
		HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSourceOff")
		IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();  
	}

    // Close the LoadBoard
	if(IS_TESTER) TIME.Wait(2e-3);

	// Close that AutoCalLoadBoard
	if (HMMBase::CalLbStatus==RF_AUTOCAL_OK && IS_TESTER)
	{
		IF_TESTER HMMBase::CalLbStatus = RF.CloseAutoCalLoadBoard();
		HMM_TRACE_STR("RF.CloseAutoCalLoadBoardf")
	}

 
    // Initializes the Full RF Subsystem:
    //HMM_TRACE_STR( "Initializing the Full RF Subsystem")
    //RF.Initialize();
    //TODO put back to full
    HMM_TRACE_STR("Initializing the RF Subsystem RF_INITIALIZE_PARTIAL MCOLLINS 02102014 PUT back to fullwhen dosent crash")
    IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

    IF_TESTER TIME.Wait(InitializeDelay);

    switch( diagType )
    {
    case HMM_DIAG_TYPE_CAL:
        if( CalPass == true || AlwaysSaveCalFile == true )
        {
            cout << endl << "Saving CalFile. Please Wait." << endl;
          IF_TESTER  getHMMCalObj()->Save(true, CalPass, AlwaysSaveCalFile);
            if( CalPass == false ) 
                cout << "Calibration Failed: " << endl << "CalFile Saved Anyway. Save time = " <<  endl;
            else 
                cout << "Calibration Passed: " << endl << "CalFile Saved. Save time = " << endl;
        }
        else
        {
            cout << endl << "Calibration Failed: " << endl << "CalFile Not Saved." << endl;
          IF_TESTER getHMMCalObj()->Save(true, CalPass, AlwaysSaveCalFile);

        }
        break;

    case HMM_DIAG_TYPE_CHECK:
        break;
    case HMM_DIAG_TYPE_VERIFY:
        break;
    default:
        break;
    }

    HMM_TRACE_END("TaskGroupCleanup")
} // TaskGroupCleanup

// Turns on 48V, 15V and 5V power and waits 20sec
//--------------------------------------------------------------------------------------------------------
void HMMBase::TurnOnLoadboardPower()
{
    HMM_TRACE_BEGIN("TurnOnLoadboardPower")

    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if( DutPowerPin.Valid() )  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "SDUP15V1";
    if( DutPowerPin.Valid() )  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "SDUP5V1";
    if( DutPowerPin.Valid() )
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "Waiting for LoadBoard Power up(20 seconds)....." << endl;
        IF_TESTER TIME.Wait(20.0);
    }

    HMM_TRACE_END("TurnOnLoadboardPower")
} // TurnOnLoadboardPower

    
// Turns on 48V, 15V and 5V power and waits 20sec
//--------------------------------------------------------------------------------------------------------
void HMMBase::OpenLoadboard()
{
    HMM_TRACE_BEGIN("OpenLoadboard")

     IF_TESTER  
         HMMBase::CalLbStatus = RF.OpenAutoCalLoadBoard();
     HMM_TRACE( "HMMBase::CalLbStatus", HMMBase::CalLbStatus)

     if (HMMBase::CalLbStatus==RF_AUTOCAL_OK && IS_TESTER)
     {
         HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSourceOn")
         IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();  
     }

    HMM_TRACE_END("OpenLoadboard")
} // TurnOnLoadboardPower



//--------------------------------------------------------------------------------------------------------
bool HMMBase::ConfigureCalObject(HMM_DIAG_TYPE diagType)
{
    HMM_TRACE_BEGIN("ConfigureCalObject")
    HMM_TRACE("diagType",diagType)

    bool configStatus = false;
    bool resumeStatus = false;

    // Configure the Cal Object based on UserCalMode and EngineeringCalMode
    HMM_TRACE_STR("const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins();")
    const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins(); // Get all pins that match the Hardware Type Attribute in Task Description

    HMM_TRACE_STR("GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML);")
    PinML taskConfigPinML;
    GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML);

    HMM_TRACE_VAL(taskConfigPinML)
    if( taskConfigPinML == UTL_VOID ) 
        throw TaskIncompleteException("GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML ) returned taskConfigPinML = UTL_VOID", __FILE__, __LINE__);

    BoolS resumeIsAvailable = false; // pHMMCalObj->IsResumeAvailable();
    HMM_TRACE("resumeIsAvailable",resumeIsAvailable)

    // Determine UserCalMode based on ForceFullCal and ResumeCal Global Options
    if( diagType == HMM_DIAG_TYPE_CAL )
    {
        if( ResumeCal == true && resumeIsAvailable == true )
        {
            UserCalMode = RF_CALIBRATION_RESUME_CAL;
            UserCalModeString = "RESUME";
        }
        else
        {
            if( ForceFullCal == true )
            {
                UserCalMode = RF_CALIBRATION_FULL_CAL;
                UserCalModeString = "FULL";
            }
            else
            {
                UserCalMode = RF_CALIBRATION_SMART_CAL;
                UserCalModeString = "SMART";
            }
        }
    }
    else
    {
        UserCalMode = RF_CALIBRATION_VERIFY;
        UserCalModeString = "FULL";
    }
    HMM_TRACE("UserCalMode",UserCalMode)
    HMM_TRACE_STR(UserCalModeString)
    HMM_TRACE("UseServiceFFF",UseServiceFFF)
    HMM_TRACE("UseDefaultFFF",UseDefaultFFF)

    HMM_TRACE_STR("resumeStatus = pHMMCalObj->SetupCalObject(UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF)")
    resumeStatus = getHMMCalObj()->SetupCalObject(UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF);
    IF_SIM resumeStatus = true;
    HMM_TRACE("resumeStatus",resumeStatus)

    // TODO: UserCalMode, taskConfigPinML, calFactorType Arguments not handled yet by calobject.
    // TODO: ResumeCal not handled yet by calobject

    if( UserCalMode==RF_CALIBRATION_RESUME_CAL && resumeStatus==false ) 
        throw TaskIncompleteException("Setup Cal Object can not Resume.", __FILE__, __LINE__);

    configStatus = taskConfigPinML.ValidGroup();
    IF_SIM configStatus = true;
    HMM_TRACE("configStatus",configStatus)   
     
    HMM_TRACE("taskConfigPinML",taskConfigPinML)
    if( configStatus == false ) 
        throw TaskIncompleteException("Setup Cal Object returned an Invalid Port Group", __FILE__, __LINE__);

    // Determine EngineeringCalMode based on DoSerialMeasure characterization parameter
    if( DoSerialMeasure == true )
    {
        EngineeringCalMode = RF_ENG_CAL_SERIAL;
        EngineeringCalModeString = "SERIAL";
    }
    else
    {
        EngineeringCalMode = RF_ENG_CAL_PARALLEL;
        EngineeringCalModeString = "PARALLEL";
    }
    HMM_TRACE("EngineeringCalMode",EngineeringCalMode)
    HMM_TRACE_STR(EngineeringCalModeString)

    HMM_TRACE_STR("pHMMCalObj->LoadEngineeringCalMode(EngineeringCalMode)")
    IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(EngineeringCalMode);   // SERIAL or PARALLEL

    HMM_TRACE_END("ConfigureCalObject")
    return( configStatus );
} // ConfigureCalObject()


//--------------------------------------------------------------------------------------------------------
void HMMBase::PlotFloatS2DArray(
   const UTL::FloatS2D& inArray,          // the S2D inArray
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of inArray
   const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
   const UTL::StringS plotFileName,       // plotFileName,
   const UTL::StringS plotTitle,          // plotTitle,
   const UTL::StringS plotXLabel,         // XLabel,
   const UTL::StringS plotYLabel,         // YLabel,
   const UTL::StringS plotDescription,    // Series 0 description
   const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
   const UTL::BoolS plotShowGrid,         // Show Grid
   const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
   const UTL::StringS1D& plotSeriesSuffixArray,
   const UTL::BoolS enablePlot,
   const UTL::BoolS enableLabelNumbers
   )
{
    HMM_TRACE_BEGIN("PlotFloatS2DArray")
    HMM_TRACE_STR(plotTitle)
    HMM_TRACE("inArray",inArray)

    // Create a new array without the empty rows and plot it

    // count the rows that are not empty
       int rowCount = 0;
    for( int i_row = 0; i_row < length; i_row++ )
    {
        if( inArray[0][i_row] != emptyVal )
        {
            rowCount++;
            //if( HMMTrace )	cout << "count i_row=" << i_row << endl;
        }
        // Check for reset until generic datalogger or system throws an exception
        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
    }
    HMM_TRACE("rowCount",rowCount)
    // don't try to plot unless there at least 2 non-empty rows
    if( rowCount >= 2 )
    {
        // create and fill the new array
        FloatS2D plotArray(width, rowCount);
        int i_plot_row = 0;
        for( int i_row = 0; i_row < length; i_row++ )
        {

            if( inArray[0][i_row] != emptyVal )
            {
                for( int i_col = 0; i_col < width; i_col++ )
                {
                    if( i_plot_row < rowCount ) plotArray[i_col][i_plot_row] =  inArray[i_col][i_row];
                }
                i_plot_row++;
            }
            // Check for reset until generic datalogger or system throws an exception
            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
        }
        // Plot the new array
        StringS TesterNameString = getenv("LTX_TESTER");
        GNUPlotSV  plotSV(plotFileName + StringS("_") + TesterNameString);
        plotSV.SetTitle(plotTitle);
        plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
        plotSV.SetPersist(true);
        plotSV.SetXLabel(plotXLabel  + StringS(" (") + TesterNameString + StringS(")"));
        plotSV.SetYLabel(plotYLabel);
        StringS1D seriesLabels(width);
        seriesLabels[0] = plotDescription;
        if( plotSeriesSuffixArray.Valid() )
        {
            for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + (enableLabelNumbers ? i.GetText() : "") + plotSeriesSuffixArray[i];
        }
        else
        {
            for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + (enableLabelNumbers ? i.GetText() : "");
        }
        seriesLabels[width - 2] = "LoLimit";
        seriesLabels[width - 1] = "HiLimit";
        plotSV.SetGrid(plotShowGrid);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle); // 0=line, 1=point, 2=linepoint
        if( enablePlot ) plotSV.PlotXY(plotArray, seriesLabels);
        if( EnableWritePlotFiles ) WriteSVArray(plotArray, seriesLabels, StringS("/tmp/") + plotFileName + StringS("_") + TesterNameString  + ".txt");
//      plotSV.DoPlot(StringS("/tmp/") + plotFileName + ".png"); // running this line causes the on-screen plot to be frozen
//      plotSV.PlotXY( plotArray, seriesLabels, "", StringS("/tmp/") + plotFileName + ".png");
        plotSV.Close();
    } // if( rowCount>2 )
    else
    {
        HMM_TRACE_STR(" Skipping Plot since Array has less than 2 rows of data.")
    }

    HMM_TRACE_END("PlotFloatS2DArray")
} // PlotFloatS2DArray()


//--------------------------------------------------------------------------------------------------------
void HMMBase::StatisticsOfFloatS2DArray(
   const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of the Array
   const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
   )
{
    HMM_TRACE_BEGIN("StatisticsOfFloatS2DArray")
    HMM_TRACE("inArray",inArray)

    // Calculate Statistics on the new array Don't count values = emptyVal
    // Calculate Mean
    for( int icol = 1; icol < width; icol++ )
    {
        // display the Column being processed
        cout << "Port = " << icol << endl;

        // Calculate Mean
        double sum = 0.0;
        double varsumsqr = 0.0;
        unsigned int count = 0;
        double mean = 0.0;
        double std = 0.0;
        for( int irow = 0; irow < length; irow++ )
        {
            if( inArray[icol][irow] != emptyVal )
            {
                // debugprint    cout << "inArray[" << icol << "][" << irow << "]" << inArray[icol][irow] << endl;
                sum += inArray[icol][irow];
                count++;
            }
        }
        if( count > 0 ) mean = sum / count;
        else mean = 99999.9;
        cout << "  Count          = " << count << endl;
        cout << "  Mean           = " << mean << endl;

        // Calculate Std
        sum = 0.0;
        count = 0;
        varsumsqr = 0.0;
        std = 0.0;
        for( int irow = 0; irow < length; irow++ )
        {
            if( inArray[icol][irow] != emptyVal )
            {
                varsumsqr += (inArray[icol][irow] - mean) * (inArray[icol][irow] - mean);
                count++;
            }
        }
        if( count > 0 ) std = sqrt(varsumsqr / count);
        else std = 99999.9;
        cout << "  Sigma          = " << std << endl;

        // Calculate +6Sigma
        cout << "  + 6Signma = " << +6 * std << endl;

        // Calculate -6Sigma
        cout << "  - 6Signma = " << -6 * std << endl << endl;

    } // for icol

    HMM_TRACE_END("StatisticsOfFloatS2DArray")
} // StatisticsOfFloatS2DArray


//This method plots a time domain and frequency domain plot for each port in the port list, for debug purposes.
//This method is intended to be called on a very limited basis.
//"enable" should be for a single level and frequency, otherwise you will be overwhelmed with plots
//--------------------------------------------------------------------------------------------------------
void HMMBase::ReadTimeAndFreqDomainAndPlot( bool enable, const PinML& msrPorts, StringS& conditionsString )
{
    HMM_TRACE_BEGIN("HMMBase::ReadTimeAndFreqDomainAndPlot")

    if( enable==true)
    {                  
        // measure time domain
        UnsignedS numPorts = msrPorts.GetNumPins();
        FloatM2D time_domain; 
        IF_TESTER RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
        HMM_TRACE_STR("RF.ReadTimeDomain done")

        // plot time domain
        for( int pidx=0; pidx<numPorts; pidx++)
        {
            PinM msrPort = msrPorts[pidx];
            IntS PortNum=IntS(GetChanFromPinM(msrPort));
            StringS plotTitle = StringS("Time Domain: Port") +  PortNum.GetText() + StringS(" ") + conditionsString;
            GNUPlotSV  timePlotSV( "time_domain_plot_name");
            timePlotSV.SetTitle( plotTitle );
            timePlotSV.SetBinaryDataFileMode(false);
            timePlotSV.SetPersist(true);
            timePlotSV.PlotYSeries( 0, time_domain[SITE_1][pidx] ); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
            timePlotSV.Close();
        }

        // measure frequency domain
        FloatM2D frequency_domain;
        IF_TESTER RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
        HMM_TRACE_STR("RF.ReadFrequencyDomain done")

        // plot frequency domain
        for( int pidx=0; pidx<numPorts; pidx++)
        {
            PinM msrPort = msrPorts[pidx];
            IntS Port2Num=IntS(GetChanFromPinM(msrPort));
            StringS plotTitle  = StringS("Frequency Domain: Port") +  Port2Num.GetText() +StringS(" ") + conditionsString;
            GNUPlotSV freqPlotSV( "freq_domain_plot_name" );
            freqPlotSV.SetTitle(plotTitle);
            freqPlotSV.SetBinaryDataFileMode(false);
            freqPlotSV.SetPersist(true);
            freqPlotSV.PlotYSeries( 0, frequency_domain[SITE_1][pidx] );
            freqPlotSV.Close();        
        }
    }

    HMM_TRACE_END("HMMBase::ReadTimeAndFreqDomainAndPlot")
    return;
} // end ReadTimeAndFreqDomainAndPlot()


// Returns the brick and module for the msrPort
//--------------------------------------------------------------------------------------------------------
bool HMMBase::GetBrickModuleMonitor(PinML msrPort, RF_BRICK& brick, RF_MODULE& module, RF_HMM_MONITOR& monitor)
{
    HMM_TRACE_BEGIN("HMMBase::GetBrickAndModule")
    HMM_TRACE("msrPort", msrPort)

       bool rtnVal = false;
    utl_IPinML ipins = UTL_GetInternalPinML(msrPort);
    utl_IPinMLIter iter_ipins = ipins.Begin();
    if( !iter_ipins.End() )
    {
        const int channel = (*iter_ipins).GetInstance() / 4;
        brick  = (RF_BRICK)3;
        const int instance((*iter_ipins).GetInstance());
        module = (RF_MODULE)HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance);
        monitor = (HMM_HARDWARE_DEFINES::instanceToHwModChan(instance) == 2) ? RF_HMM_RF_VOUT_CH2 : RF_HMM_RF_VOUT_CH1;
        rtnVal = true;
    }
    else
    {
        brick  = RF_BRICK_NONE;
        module = RF_MODULE_NONE;
        monitor = RF_HMM_UNUSED;
        rtnVal = false;
    }
    HMM_TRACE("brick", brick)
    HMM_TRACE("module", module)

    HMM_TRACE("rtnVal", rtnVal)
    HMM_TRACE_END("HMMBase::GetBrickAndModule") 
    return( rtnVal );
}


// Get calfactors from Loadboard
//--------------------------------------------------------------------------------------------------------
FloatM1D HMMBase::GetCalLbS12Mag(const PinML& msrPorts, const FloatM1D& frequencies)
{
    HMM_TRACE_BEGIN("HMMBase::GetCalLbS12Mag")
    HMM_TRACE("msrPorts", msrPorts)
    HMM_TRACE("frequencies", frequencies)

    // get autocal loadboard cal factors
    UnsignedS numPorts = msrPorts.GetNumPins();

    FloatM2D lb_factors(numPorts, 8); // [0]s11real, [1]s11imag, [2]s12real, [3]s12imag, 4] s21real [5]s21imag, [6]s22real [7]s22imag
    lb_factors = 0.0; //dB
    FloatM2D sim_data(numPorts, 8);
    sim_data = 0.0; //dB

    HMM_TRACE_STR("RF.ReadAutoCalLoadBoardFactors(NULL, msrPorts, connectMode, frequencies, lb_factors, sim_data );")
    RFAutoCalConnectModeS connectMode = RF_AUTOCAL_EXTERNAL_SOURCE;

    IF_TESTER RF.ReadAutoCalLoadBoardFactors( msrPorts, connectMode, frequencies, lb_factors, sim_data);
    HMM_TRACE("lb_factors", lb_factors)

    // Temporary check to make sure that the calfactors are not all zero
    double sumlbFactors = 0.0;
    for( int z = 0; z < 8; z++ ) sumlbFactors = lb_factors[SITE_1][0][2];
    if( sumlbFactors == 0.0 && IS_TESTER ) cout << endl << endl << "Error:  Reading AutoCalLoadBoard Calfactors - All Values are Zero." << endl << endl << endl;

    // calcuate the loadboard s12 mag in dB from loadboard s12real and s12imaginary factors
    //FloatM2D lb_s12s(numSrcPorts,2); lb_s12s = lb_factors.Slice(2,3);
    FloatM1D lb_s12Mags(numPorts);
    FloatS1D RealImagArgs(2);
    for( int i = 0; i < numPorts; i++ )
    {
        RealImagArgs[0] = lb_factors[SITE_1][i][2];
        RealImagArgs[1] = lb_factors[SITE_1][i][3];
        HMM_TRACE("RealImagArgs[0]", RealImagArgs[0])
        HMM_TRACE("RealImagArgs[1]", RealImagArgs[1])

        if( RealImagArgs[0] != 0.0 || RealImagArgs[1] != 0.0 ) // protect against all zero factors
            lb_s12Mags.SetValue(i, 10.0 * MATH.Log(MATH.SumOfSquares(RealImagArgs)));
        HMM_TRACE("lb_s12Mags[i]", lb_s12Mags[i])
    }

    HMM_TRACE("lb_s12Mags", lb_s12Mags)
    HMM_TRACE_END("HMMBase::GetCalLbS12Mag")
    return( lb_s12Mags );
}

// Get the SVM Tolerance from what was read from the xml file here
//--------------------------------------------------------------------------------------------------------
FloatS HMMBase::HMMMeasureVerifyGetTolerance(float frequency, float level)
{
    HMM_TRACE_BEGIN("HMMBase::HMMMeasureVerifyGetTolerance")
    FloatS toleranceS;

    FloatS targS=0.0, loLimS=-1.0, hiLimS=+1.0;
    if ( frequency < 8.0e9 ) 
    {
       GetTaskLimits("HMMVrfLimit_1", targS, loLimS, hiLimS, targS, loLimS, hiLimS);
    }
    else if ( frequency < 8.5e9 )
    {
       GetTaskLimits("HMMVrfLimit_2", targS, loLimS, hiLimS, targS, loLimS, hiLimS);
    }
    else if ( frequency < 9.0e9 )
    {
       GetTaskLimits("HMMVrfLimit_3", targS, loLimS, hiLimS, targS, loLimS, hiLimS);
    }
    else if ( frequency < 16e9 )
    {
       GetTaskLimits("HMMVrfLimit_1", targS, loLimS, hiLimS, targS, loLimS, hiLimS);
    }
    else
    {
       GetTaskLimits("HMMVrfLimit_3", targS, loLimS, hiLimS, targS, loLimS, hiLimS);
    }
    toleranceS = hiLimS;

    HMM_TRACE_END("HMMBase::HMMMeasureVerifyGetTolerance")
    return( toleranceS );
} // HMMMeasureVerifyGetTolerance

// Get the Sampling Plan parameters to be used for harmonic measurements
// planNum starts with 0 and defaults to 0
//--------------------------------------------------------------------------------------------------------
void HMMBase::GetSamplingPlan( IntS& planNum, FloatS& fRes, FloatS& freqC0, IntS& numC0, FloatS& freqC1, IntS& numC1, bool &hasConverter1, FloatS& fNom, FloatS& fStep) 
{
    HMM_TRACE_BEGIN("HMMBase::GetSamplingPlan")
    HMM_TRACE("planNum", planNum)

    switch ( planNum )
    {
    case 1:
        break;
    case 2:
        break;
    default:
        if (getDigType().find("WDSP") != std::string::npos)
        {
            // for WDSP there is only one converter option, so set both C0 and C1 to the same values
            freqC0 = freqC1 = 2164.65408e6;
            numC0 = numC1 = 147456;//12288;
            hasConverter1 = false;
        }
        else
        {
            // DIGHB has two converter options
            freqC0 = 180.387840e6;
            numC0 = 24576;
            freqC1 = 360.77568e6;
            numC1 = 24576;
            hasConverter1 = true;
        }

        fRes=14.68e3;
        fNom=1.101e6;
        fStep=998.24e3;
        // 1.101MHz is in bin 75
        // bin step size is 68 bins
        // 60MHz is bin 4087 in 60 steps
        // 240MHz is bin 16320 in 240 steps
        // 960MHz is bin 65348 in 961 steps
        break;        
    }
    HMM_TRACE("fRes", fRes)
    HMM_TRACE("freqC0", freqC0)
    HMM_TRACE("numC0", numC0)
    HMM_TRACE("freqC1", freqC1)
    HMM_TRACE("numC1", numC1)
    HMM_TRACE("hasConverter1", hasConverter1)
    HMM_TRACE("fNom", fNom)
    HMM_TRACE("fStep", fStep)

    HMM_TRACE_END("HMMBase::GetSamplingPlan")
} // GetSamplingPlan

// Gets RF32 calfile status and returns status message
DragonRFCalFileStatusS HMMBase::GetRFCalFileStatus(StringS &msgString)
{
	HMM_TRACE_BEGIN("HMMBase::GetRFCalFileStatus")

	DragonRFCalFileStatusS result(DRAGONRF_CALFILE_NOT_CALIBRATED);
	PinML pins("ALL_HMM");
	BoolM1D status(RFDIAG.IsOverlayCalValid(pins, false));
	if(status.AnyEqual(false))
	{
		msgString = StringS("*** RF NOT Calibrated ***");
		result = DRAGONRF_CALFILE_NOT_CALIBRATED;
	} else
	{
		msgString = "RF CALIBRATED";
		result = DRAGONRF_CALFILE_OK;
	}

	HMM_TRACE_END("HMMBase::GetRFCalFileStatus")
	return result;
}


//=================================Calculate Bin===================================================
int HMMBase::CalculateBin(int    N,       // (in)    number of samples
						  double Fs,      // (in)    sampling frequency 
						  double Ftone)   // (in)    desired tone frequency 
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (Ftone *(double)(N))/Fs;         // calculate fractional M: 
    M  =  (int)(M_local + 0.5);                 // round to get an integer value for M:
    Mtemp = M;

    while( Mtemp > (N/2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if( Mtemp<0 )
        {
            Mtemp = (Mtemp * (-1));
        }
    }           
    M = (int)Mtemp;
    return M;
}


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less 50MGhz
//Remove all frequencies greater than 8.5Ghz
fffMap MapFFFRemoveBelow50MHzAbove8Ghz(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "<BEGIN>MapFFFRemoveBelow50MHzAbove8Ghz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter = (*pOrigFreqList).begin();
        while (myFreqIter != pOrigFreqList->end()){
          if (*myFreqIter < 50.0e6 || *myFreqIter > 8.5e9)
            myFreqIter = (*pOrigFreqList).erase(myFreqIter);
          else
            ++myFreqIter;
        }
    }//mapiter

    if( mapFFFTrace ) cout << "Executing -> " << "<END  >MapFFFRemoveBelow50MHzAbove8Ghz " << endl;
    return origMap;
} // end MapFFFRemoveBelow50MHzAbove8Ghz
//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than or equal to 8.5Ghz
//Remove all frequencies greater than 18Ghz
fffMap MapFFFRemoveBelow8GHzAbove18Ghz(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "<BEGIN>MapFFFRemoveBelow8GHzAbove18Ghz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter = (*pOrigFreqList).begin();
        while (myFreqIter != pOrigFreqList->end()){
          if (*myFreqIter < 8.5e9 || *myFreqIter > 18.0e9)
            myFreqIter = (*pOrigFreqList).erase(myFreqIter);
          else
            ++myFreqIter;
        }
    }//mapiter

    if( mapFFFTrace ) cout << "Executing -> " << "<END  >MapFFFRemoveBelow8GHzAbove18Ghz " << endl;
    return origMap;
} // end MapFFFRemoveBelow8GHzAbove18Ghz

//--------------------------------------------------------------------------------------------------------

//need to dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
void HMMBase::dlogHmmSlot(bool taskPass, IntS testId)
{
    UnsignedS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)3); // TODO: change to RF32_CONFIG::GetHmmBrick();

    if( taskPass)
    {
          pDatalogger->DLogPassMessage((int)slotNum, 0, testId, "PASSED: ", "");
    } 
    else
    {
          pDatalogger->DLogFailMessage((int)slotNum, 0, testId, "Failed: See above failure ", "");
    }
}

// Accessor for cal object instance
UTL_CAL_OBJECT* HMMBase::getHMMCalObj()
{
    static UTL_CAL_OBJECT* pHMMCalObj = 0;
    if (pHMMCalObj == 0) {
        std::string serial("00000000");
        Core::Resource hmmRsrc("HMM");
        if (hmmRsrc.any()) {
            const Core::InstrumentId &instrId(hmmRsrc.getFirstResourceItem().getInstrInfo().getId());
            serial = instrId.serialNum();
        }
        std::string calObjectName = "HMM_" + serial;
        pHMMCalObj = RFDIAG.GetCalObject(calObjectName.c_str()); 
    }
    return pHMMCalObj;
}

const bool HMMBase::hmmPortValid(const int portFromBoardChannel)
{
    return ((portFromBoardChannel > 0) && (portFromBoardChannel <= 8));
}

int HMMBase::hmmPinToCalPort(const utl_PinSRec &srec)
{
    return srec.GetBoardChannel() + RF_PORT_8;
}

const std::string HMMBase::getDigType()
{
    static std::string digType("");

    if (digType.empty())
    {
        BoolS slotValid(false);
        int digSlot(RFDIAG.GetDIGSlot(0));
        BoardInfoStruct boardInfo(SYS.TesterBoardInfo(TESTHEAD_CRATE, digSlot, slotValid));

        if (slotValid == true) digType = boardInfo.PartName;
    }

    return digType;
}

const std::string HMMBase::getRfType()
{
    static std::string rfType("");

    if (rfType.empty())
    {
        LTXC::Core::Resource rsrc("RF_OVERLAID_PORT");
        rfType = rsrc.getFirstResourceItem().getInstrInfo().getName();
    }

    return rfType;
}
