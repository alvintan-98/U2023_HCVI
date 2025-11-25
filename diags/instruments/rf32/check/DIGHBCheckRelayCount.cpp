// Copyright (C) COHU 2023
// All Rights Reserved
// Author: Hussain Valiuddin
// Date: Dec 03, 2023
// File: DIGHBCheckRelayCount.cpp
// Description: Report/Reset DigHB relay switch count


#include "DIGHBCheck.h"
#include "dsp/diag/DSPDiag.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "config/icpi_dighb/DIGHBGlobals.h"                     // for CHANNELS_PER_SEGMENT
#include "/vobs/diags/libdiags/DcvUtils/DcvRelayCounterUtil.h" //For launchRelayCountGUI
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace LTXC::HBDIG;
using namespace LTXC::HBDIG::SEG1;
using namespace DcvRlyCntUtil;

namespace {

    typedef struct RelayData {
        int addr;
        std::string name;
        std::string refName;
        int testId;
    } RelayData;
    
    bool verbose(false);
    bool status(true);

    const std::vector<RelayData> relayDataTable
    {
        { 0,  "REL_CHN_NU_ADC_400_TP",  "SEG1:CH1:K014",  1000 },
        { 1,  "REL_CHN_NU_ADC_400_SE",  "SEG1:CH1:K010",  2000 },
        { 2,  "REL_CHN_NU_ADC_400_DC_CPL",  "SEG1:CH1:K009",  3000 },
        { 3,  "REL_CHN_FLTR_BP_300_OUT",  "SEG1:CH1:K005",  4000 },
        { 4,  "REL_CHN_FLTR_BP_300_IN",  "SEG1:CH1:K004",  5000 },
        { 5,  "REL_CHN_FLTR_BYP_OUT",  "SEG1:CH1:K042",  6000 },
        { 6,  "REL_CHN_NU_ADC_400_XFRM_OUTN",  "SEG1:CH1:K012",  7000 },
        { 7,  "REL_CHN_NU_ADC_400_XFRM_OUTP",  "SEG1:CH1:K011",  8000 },
        { 8,  "REL_CHN_ADC_400",  "SEG1:CH1:K008",  9000 },
        { 9,  "REL_CHN_NU_ADC_250_XFRM_OUTN",  "SEG1:CH1:K007",  10000 },
        { 10,  "REL_CHN_NU_ADC_250_XFRM_OUTP",  "SEG1:CH1:K006",  11000 },
        { 11,  "REL_CHN_ADC_250",  "SEG1:CH1:K003",  12000 },
        { 12,  "REL_CHN_FLTR_BP_120_OUT",  "SEG1:CH1:K041",  13000 },
        { 13,  "REL_CHN_FLTR_BP_120_IN",  "SEG1:CH1:K039",  14000 },
        { 14,  "REL_CHN_FLTR_BYP_IN",  "SEG1:CH1:K040",  15000 },
        { 15,  "REL_CHN_COAX_CD_COM",  "SEG1:CH1:K035",  16000 },
        { 16,  "REL_CHN_COAX_IFD",  "SEG1:CH1:K024",  17000 },
        { 17,  "REL_CHN_COAX_IFC",  "SEG1:CH1:K013",  18000 },
        { 18,  "REL_CHN_COAX_IFAB_COM",  "SEG1:CH1:K038",  19000 },
        { 19,  "REL_CHN_COAX_IFB",  "SEG1:CH1:K002",  20000 },
        { 20,  "REL_CHN_COAX_IFA",  "SEG1:CH1:K001",  21000 },
        
        { 21,  "REL_CHN_NU_ADC_400_TP",  "SEG1:CH2:K034",  22000 },
        { 22,  "REL_CHN_NU_ADC_400_SE",  "SEG1:CH2:K033",  23000 },
        { 23,  "REL_CHN_NU_ADC_400_DC_CPL",  "SEG1:CH2:K032",  24000 },
        { 24,  "REL_CHN_FLTR_BP_300_OUT",  "SEG1:CH2:K028",  25000 },
        { 25,  "REL_CHN_FLTR_BP_300_IN",  "SEG1:CH2:K027",  26000 },
        { 26,  "REL_CHN_FLTR_BYP_OUT",  "SEG1:CH2:K026",  27000 },
        { 27,  "REL_CHN_NU_ADC_400_XFRM_OUTN",  "SEG1:CH2:K037",  28000 },
        { 28,  "REL_CHN_NU_ADC_400_XFRM_OUTP",  "SEG1:CH2:K036",  29000 },
        { 29,  "REL_CHN_ADC_400",  "SEG1:CH2:K031",  30000 },
        { 30,  "REL_CHN_NU_ADC_250_XFRM_OUTN",  "SEG1:CH2:K030",  31000 },
        { 31,  "REL_CHN_NU_ADC_250_XFRM_OUTP",  "SEG1:CH2:K029",  32000 },
        { 32,  "REL_CHN_ADC_250",  "SEG1:CH2:K025",  33000 },
        { 33,  "REL_CHN_FLTR_BP_120_OUT",  "SEG1:CH2:K023",  34000 },
        { 34,  "REL_CHN_FLTR_BP_120_IN",  "SEG1:CH2:K021",  35000 },
        { 35,  "REL_CHN_FLTR_BYP_IN",  "SEG1:CH2:K022",  36000 },
        { 36,  "REL_CHN_COAX_CD_COM",  "SEG1:CH2:K019",  37000 },
        { 37,  "REL_CHN_COAX_IFD",  "SEG1:CH2:K018",  38000 },
        { 38,  "REL_CHN_COAX_IFC",  "SEG1:CH2:K017",  39000 },
        { 39,  "REL_CHN_COAX_IFAB_COM",  "SEG1:CH2:K020",  40000 },
        { 40,  "REL_CHN_COAX_IFB",  "SEG1:CH2:K016",  41000 },
        { 41,  "REL_CHN_COAX_IFA",  "SEG1:CH2:K015",  42000 },
        
        { 42,  "REL_CHN_NU_ADC_400_TP",  "SEG2:CH3:K065",  43000 },
        { 43,  "REL_CHN_NU_ADC_400_SE",  "SEG2:CH3:K073",  44000 },
        { 44,  "REL_CHN_NU_ADC_400_DC_CPL",  "SEG2:CH3:K076",  45000 },
        { 45,  "REL_CHN_FLTR_BP_300_OUT",  "SEG2:CH3:K067",  46000 },
        { 46,  "REL_CHN_FLTR_BP_300_IN",  "SEG2:CH3:K066",  47000 },
        { 47,  "REL_CHN_FLTR_BYP_OUT",  "SEG2:CH3:K069",  48000 },
        { 48,  "REL_CHN_NU_ADC_400_XFRM_OUTN",  "SEG2:CH3:K070",  49000 },
        { 49,  "REL_CHN_NU_ADC_400_XFRM_OUTP",  "SEG2:CH3:K071",  50000 },
        { 50,  "REL_CHN_ADC_400",  "SEG2:CH3:K075",  51000 },
        { 51,  "REL_CHN_NU_ADC_250_XFRM_OUTN",  "SEG2:CH3:K064",  52000 },
        { 52,  "REL_CHN_NU_ADC_250_XFRM_OUTP",  "SEG2:CH3:K065",  53000 },
        { 53,  "REL_CHN_ADC_250",  "SEG2:CH3:K068",  54000 },
        { 54,  "REL_CHN_FLTR_BP_120_OUT",  "SEG2:CH3:K072",  55000 },
        { 55,  "REL_CHN_FLTR_BP_120_IN",  "SEG2:CH3:K078",  56000 },
        { 56,  "REL_CHN_FLTR_BYP_IN",  "SEG2:CH3:K077",  57000 },
        { 57,  "REL_CHN_COAX_CD_COM",  "SEG2:CH3:K080",  58000 },
        { 58,  "REL_CHN_COAX_IFD",  "SEG2:CH3:K084",  59000 },
        { 59,  "REL_CHN_COAX_IFC",  "SEG2:CH3:K082",  60000 },
        { 60,  "REL_CHN_COAX_IFAB_COM",  "SEG2:CH3:K079",  61000 },
        { 61,  "REL_CHN_COAX_IFB",  "SEG2:CH3:K083",  62000 },
        { 62,  "REL_CHN_COAX_IFA",  "SEG2:CH3:K081",  63000 },
        
        { 63,  "REL_CHN_NU_ADC_400_TP",  "SEG2:CH4:K043",  64000 },
        { 64,  "REL_CHN_NU_ADC_400_SE",  "SEG2:CH4:K052",  65000 },
        { 65,  "REL_CHN_NU_ADC_400_DC_CPL",  "SEG2:CH4:K055",  66000 },
        { 66,  "REL_CHN_FLTR_BP_300_OUT",  "SEG2:CH4:K046",  67000 },
        { 67,  "REL_CHN_FLTR_BP_300_IN",  "SEG2:CH4:K045",  68000 },
        { 68,  "REL_CHN_FLTR_BYP_OUT",  "SEG2:CH4:K048",  69000 },
        { 69,  "REL_CHN_NU_ADC_400_XFRM_OUTN",  "SEG2:CH4:K049",  70000 },
        { 70,  "REL_CHN_NU_ADC_400_XFRM_OUTP",  "SEG2:CH4:K050",  71000 },
        { 71,  "REL_CHN_ADC_400",  "SEG2:CH4:K031",  72000 },
        { 72,  "REL_CHN_NU_ADC_250_XFRM_OUTN",  "SEG2:CH4:K044",  73000 },
        { 73,  "REL_CHN_NU_ADC_250_XFRM_OUTP",  "SEG2:CH4:K043",  74000 },
        { 74,  "REL_CHN_ADC_250",  "SEG2:CH4:K025",  75000 },
        { 75,  "REL_CHN_FLTR_BP_120_OUT",  "SEG2:CH4:K051",  76000 },
        { 76,  "REL_CHN_FLTR_BP_120_IN",  "SEG2:CH4:K057",  77000 },
        { 77,  "REL_CHN_FLTR_BYP_IN",  "SEG2:CH4:K056",  78000 },
        { 78,  "REL_CHN_COAX_CD_COM",  "SEG2:CH4:K059",  79000 },
        { 79,  "REL_CHN_COAX_IFD",  "SEG2:CH4:K063",  80000 },
        { 80,  "REL_CHN_COAX_IFC",  "SEG2:CH4:K061",  81000 },
        { 81,  "REL_CHN_COAX_IFAB_COM",  "SEG2:CH4:K058",  82000 },
        { 82,  "REL_CHN_COAX_IFB",  "SEG2:CH4:K062",  83000 },
        { 83,  "REL_CHN_COAX_IFA",  "SEG2:CH4:K060",  84000 }

    };
}

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

bool processRelayData(const UnsignedS2D& currentSwitchCount, std::vector<RelayInfo>& inputFileData, bool isSim)
{
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        RelayInfo rlyDataBuff;
        unsigned int count = using_sim ? it->testId * 1000 : currentSwitchCount[0][it->addr];
        rlyDataBuff.name = it->refName;
        rlyDataBuff.count = count;
        inputFileData.push_back(rlyDataBuff);

    }
    return true;
}
 
UnsignedS2D updateRelayCounts(const std::vector<RelayInfo>& outputFileData, UnsignedS2D& currentSwitchCount, PinM digPin, IntS digSlotNum)
{
    UnsignedS2D valuesToWrite = currentSwitchCount; //Single site digPin, one dimensional result array at index 0
    auto out = outputFileData.begin();
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        if (out != outputFileData.end() && out->name == it->refName)
        {
            auto updatedCount = out->count;
            valuesToWrite[0][it->addr] = updatedCount;
            std::string dlogMsg = "Reset " + it->refName;
            status &= GenericDlog::DLog(it->testId, digSlotNum, 0, updatedCount, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, dlogMsg.c_str());

            ++out;
        }
    }
    return valuesToWrite;
}



void DIGHBCheckRelayCount::InitParams() // Used to initialize Task data
{
	if(!RFDIAG.IsHummingbird()) return;
	
    AddCharParameter( "RelayCycleCountReset", "TRUE=Reset Switch Count, FALSE=Report Switch Count", BoolS(false));
    AddCharParameter( "RemoveDataFiles", "TRUE=Delete Temporary Files, FALSE=Save Temp files from count reset", BoolS(true));

	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void DIGHBCheckRelayCount::TaskSetup() // Hardware setup
{
	if(!RFDIAG.IsHummingbird()) return;

	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void DIGHBCheckRelayCount::DCVTaskExecute() // Used to execute a Task
{
	// Basic task attributes
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

	// Use generic datalogger
	GenericDlog::useRegistry(localRegistry);

	GenericDlog::DLogTestTitle("DIGHBCheckRelayCount");

	if(!RFDIAG.IsHummingbird()) return;
	
	IntS       digSlotNum;

	PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
	utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);
	
	PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);	// Select any available channel on the slot
	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());

	// loop pins
	for (utl_IPinMLIter i_pins = onePinPerSlot.Begin(); !i_pins.End(); ++i_pins)
	{
		PinM digpin = (*i_pins).GetPinName();
		digSlotNum = (*i_pins).GetBoardSlot();
		if (TaskTrace) cout << "\tdigpin = " << digpin << endl;

			        
        if (RelayCycleCountReset)
        {
            TaskPass = DIGHBResetRelayTest(digpin, digSlotNum);
        }
        else
        {
            TaskPass = DIGHBReportRelayCountTest(digpin, digSlotNum);
        }
    }

	DatalogPassFailForRFBrick(TaskPass);
}


void DIGHBCheckRelayCount::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
	if(!RFDIAG.IsHummingbird()) return;

	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

	RF.Initialize(RF_INITIALIZE_PARTIAL);
	if (!using_sim) TIME.Wait(3e-3);
}

void DIGHBCheckRelayCount::UpdateCharParams() // Used to update Char parameters
{
	if(!RFDIAG.IsHummingbird()) return;
	
	GetCharParameter ("RelayCycleCountReset", RelayCycleCountReset);
    GetCharParameter ("RemoveDataFiles", RemoveDataFiles);

	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

LTXC::DCVAPI::DiagStatus DIGHBCheckRelayCount::DIGHBResetRelayTest(PinM digPin, IntS digSlotNum)
{
    StringS filesDirectoryPathStr;
    std::string filesDirectoryPath;
    if(GetTaskParameter("FilesDirectoryPath", filesDirectoryPathStr, "/tmp/"))
    {
        filesDirectoryPath = std::string(filesDirectoryPathStr);
    } else {
        std::cout << "Failed to get path name." << std::endl;
    }
    
    GenericDlog::DLogSubtitle("DIGHB: Relay Count Run Reset.");

    // Gets a copy of the current switch count of the driver map
    UnsignedS2D currentSwitchCount;
    DSPDIAG.GetRelayCount(digPin, currentSwitchCount);
           
    std::vector<RelayInfo> inputFileData;
    processRelayData(currentSwitchCount, inputFileData, using_sim);
 
    std::string inputFileTitle, inputFileName, outputFileName;
    getInputFileNameTitle(digSlotNum, inputFileName, inputFileTitle);
    outputFileName = filesDirectoryPath + "Output_" + inputFileName;
    inputFileName = filesDirectoryPath + inputFileName;
  
    if (createInputFile(inputFileName, inputFileTitle, inputFileData)) {
        GenericDlog::DLogFailMessage(digSlotNum, TR_NO_INT, 0, "A problem occured reading instrument relay data input file: ", inputFileName.c_str());
        return DCVAPI::DIAGSTATUS_FAIL;
    }
 
    // Launches python GUI to select which relays to resent switchcount for. The relay nams and count are stored in the outputFile
    launchRelayCountGUI(inputFileName, outputFileName);
    //Delete input file
    if(RemoveDataFiles)
    {
        std::remove(inputFileName.c_str());
    }
    
    std::vector<RelayInfo> outputFileData;
    if (readOutputFile(outputFileName, outputFileData)) {
        //Do not fail just for exiting window. Allows to only reset for a single slot
        GenericDlog::DLogTestMessage(0, "No relay selected to be reset. Window exited");
        return DCVAPI::DIAGSTATUS_PASS;
    }
    
    //Update and reset the switch count of relays in the outputFileData
    UnsignedS2D valuesToWrite  = updateRelayCounts(outputFileData, currentSwitchCount, digPin, digSlotNum);
    
    //Delete output file
    if(RemoveDataFiles)
    {
        std::remove(outputFileName.c_str());
    }
    
    DSPDIAG.WriteRelayCount(digPin, valuesToWrite);
    return DCVAPI::DIAGSTATUS_PASS;
 }
 
LTXC::DCVAPI::DiagStatus DIGHBCheckRelayCount::DIGHBReportRelayCountTest(PinM digPin, IntS digSlotNum)
{
    GenericDlog::DLogSubtitle("DIGHB: Relay Count Report Count.");
    bool status = true;
    
    UnsignedS2D currentSwitchCount;
    DSPDIAG.GetRelayCount(digPin, currentSwitchCount);
 
    //Gets a copy of the current switch count of the driver map 
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        unsigned int count = using_sim ? it->testId * 1000 : currentSwitchCount[0][it->addr]; //Single site digPin, one dimensional result array at index 0
        std::string dlogMsg = "Relay Cycle Count: " + it->refName + " - " + it->name;
        status &= GenericDlog::DLog(it->testId, digSlotNum, 0, count, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, dlogMsg.c_str());
    }
    return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


UDSTASK_CLASS(DIGHBCheckRelayCount)

