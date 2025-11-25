#include <Unison.h>
#include "thor.h"
//#include "thordcv.h"

#include "thorpmeter.h"

#include "SearchMod.h"
#include "sgs100a.h"
#include "profileTT.h"
#include "DlogMod.h"


enum    msrSelect {
//    HPRF1_scalar,        // no good
    HPRF_powerMeter,
    HPRF_incident,
    HPRF_H2,
    HPRF_H3,
    RX_scalar
};
typedef EnumS<msrSelect> msrSelectEnum;

void ConvertStringtoThorPort(StringS srcString, StringS msrString, ThorRFPort &srcThorPort, ThorRFPort &msrThorPort) {

    if (srcString == "HPRF1")
        srcThorPort = HPRF1;
    else if (srcString == "HPRF2")
        srcThorPort = HPRF2;
    else if (srcString == "HPRF3")
        srcThorPort = HPRF3;
    else if (srcString == "HPRF4")
        srcThorPort = HPRF4;
	
#if SHARETHOR
    else if (srcString == "HPRF5")
        srcThorPort = HPRF5;
    else if (srcString == "HPRF6")
        srcThorPort = HPRF6;
    else if (srcString == "HPRF7")
        srcThorPort = HPRF7;
    else if (srcString == "HPRF8")
        srcThorPort = HPRF8;
    else if (srcString == "HPRF9")
        srcThorPort = HPRF9;
    else if (srcString == "HPRF10")
        srcThorPort = HPRF10;
    else if (srcString == "HPRF11")
        srcThorPort = HPRF11;
    else if (srcString == "HPRF12")
        srcThorPort = HPRF12;
    else if (srcString == "HPRF13")
        srcThorPort = HPRF13;
    else if (srcString == "HPRF14")
        srcThorPort = HPRF14;
    else if (srcString == "HPRF15")
        srcThorPort = HPRF15;
    else if (srcString == "HPRF16")
        srcThorPort = HPRF16;
#endif

    else if (srcString == "TRX1")
        srcThorPort = TRX1;
    else if (srcString == "TRX2")
        srcThorPort = TRX2;
    else if (srcString == "TRX3")
        srcThorPort = TRX3;
    else if (srcString == "TRX4")
        srcThorPort = TRX4;
#if SHARETHOR
    else if (srcString == "TRX5")
        srcThorPort = TRX5;
    else if (srcString == "TRX6")
        srcThorPort = TRX6;
    else if (srcString == "TRX7")
        srcThorPort = TRX7;
    else if (srcString == "TRX8")
        srcThorPort = TRX8;
    else if (srcString == "TRX9")
        srcThorPort = TRX9;
    else if (srcString == "TRX10")
        srcThorPort = TRX10;
    else if (srcString == "TRX11")
        srcThorPort = TRX11;
    else if (srcString == "TRX12")
        srcThorPort = TRX12;
    else if (srcString == "TRX13")
        srcThorPort = TRX13;
    else if (srcString == "TRX14")
        srcThorPort = TRX14;
    else if (srcString == "TRX15")
        srcThorPort = TRX15;
    else if (srcString == "TRX16")
        srcThorPort = TRX16;
#endif
    
    if (msrString == "HPRF1")
        msrThorPort = HPRF1;
    else if (msrString == "HPRF2")
        msrThorPort = HPRF2;
    else if (msrString == "HPRF3")
        msrThorPort = HPRF3;
    else if (msrString == "HPRF4")
        msrThorPort = HPRF4;

#if SHARETHOR
    else if (msrString == "HPRF5")
        msrThorPort = HPRF5;
    else if (msrString == "HPRF6")
        msrThorPort = HPRF6;
    else if (msrString == "HPRF7")
        msrThorPort = HPRF7;
    else if (msrString == "HPRF8")
        msrThorPort = HPRF8;
    else if (msrString == "HPRF9")
        msrThorPort = HPRF9;
    else if (msrString == "HPRF10")
        msrThorPort = HPRF10;
    else if (msrString == "HPRF11")
        msrThorPort = HPRF11;
    else if (msrString == "HPRF12")
        msrThorPort = HPRF12;
    else if (msrString == "HPRF13")
        msrThorPort = HPRF13;
    else if (msrString == "HPRF14")
        msrThorPort = HPRF14;
    else if (msrString == "HPRF15")
        msrThorPort = HPRF15;
    else if (msrString == "HPRF16")
        msrThorPort = HPRF16;
#endif

    else if (msrString == "TRX1")
        msrThorPort = TRX1;
    else if (msrString == "TRX2")
        msrThorPort = TRX2;
    else if (msrString == "TRX3")
        msrThorPort = TRX3;
    else if (msrString == "TRX4")
        msrThorPort = TRX4;
	
#if SHARETHOR
    else if (msrString == "TRX5")
        msrThorPort = TRX5;
    else if (msrString == "TRX6")
        msrThorPort = TRX6;
    else if (msrString == "TRX7")
        msrThorPort = TRX7;
    else if (msrString == "TRX8")
        msrThorPort = TRX8;
    else if (msrString == "TRX9")
        msrThorPort = TRX9;
    else if (msrString == "TRX10")
        msrThorPort = TRX10;
    else if (msrString == "TRX11")
        msrThorPort = TRX11;
    else if (msrString == "TRX12")
        msrThorPort = TRX12;
    else if (msrString == "TRX13")
        msrThorPort = TRX13;
    else if (msrString == "TRX14")
        msrThorPort = TRX14;
    else if (msrString == "TRX15")
        msrThorPort = TRX15;
    else if (msrString == "TRX16")
        msrThorPort = TRX16;
#endif
        
    else if (msrString == "RX1")
        msrThorPort = RX1;
    else if (msrString == "RX2")
        msrThorPort = RX2;
    else if (msrString == "RX3")
        msrThorPort = RX3;        
    else if (msrString == "RX4")
        msrThorPort = RX4; 
    else if (msrString == "RX5")
        msrThorPort = RX5; 
    else if (msrString == "RX6")
        msrThorPort = RX6; 
    else if (msrString == "RX7")
        msrThorPort = RX7; 
    else if (msrString == "RX8")
        msrThorPort = RX8; 
    else if (msrString == "RX9")
        msrThorPort = RX9; 
    else if (msrString == "RX10")
        msrThorPort = RX10; 
    else if (msrString == "RX11")
        msrThorPort = RX11; 
    else if (msrString == "RX12")
        msrThorPort = RX12; 
    else if (msrString == "RX13")
        msrThorPort = RX13; 
    else if (msrString == "RX14")
        msrThorPort = RX14; 
    else if (msrString == "RX15")
        msrThorPort = RX15; 
    else if (msrString == "RX16")
        msrThorPort = RX16; 

#if SHARETHOR
    else if (msrString == "RX17")
        msrThorPort = RX17;
    else if (msrString == "RX18")
        msrThorPort = RX18;
    else if (msrString == "RX19")
        msrThorPort = RX19;        
    else if (msrString == "RX20")
        msrThorPort = RX20; 
    else if (msrString == "RX21")
        msrThorPort = RX21; 
    else if (msrString == "RX22")
        msrThorPort = RX22; 
    else if (msrString == "RX23")
        msrThorPort = RX23; 
    else if (msrString == "RX24")
        msrThorPort = RX24; 
    else if (msrString == "RX25")
        msrThorPort = RX25; 
    else if (msrString == "RX26")
        msrThorPort = RX26; 
    else if (msrString == "RX27")
        msrThorPort = RX27; 
    else if (msrString == "RX28")
        msrThorPort = RX28; 
    else if (msrString == "RX29")
        msrThorPort = RX29; 
    else if (msrString == "RX30")
        msrThorPort = RX30; 
    else if (msrString == "RX31")
        msrThorPort = RX31; 
    else if (msrString == "RX32")
        msrThorPort = RX32; 
    else if (msrString == "RX33")
        msrThorPort = RX33;
    else if (msrString == "RX34")
        msrThorPort = RX34;
    else if (msrString == "RX35")
        msrThorPort = RX35;        
    else if (msrString == "RX36")
        msrThorPort = RX36; 
    else if (msrString == "RX37")
        msrThorPort = RX37; 
    else if (msrString == "RX38")
        msrThorPort = RX38; 
    else if (msrString == "RX39")
        msrThorPort = RX39; 
    else if (msrString == "RX40")
        msrThorPort = RX40; 
    else if (msrString == "RX41")
        msrThorPort = RX41; 
    else if (msrString == "RX42")
        msrThorPort = RX42; 
    else if (msrString == "RX43")
        msrThorPort = RX43; 
    else if (msrString == "RX44")
        msrThorPort = RX44; 
    else if (msrString == "RX45")
        msrThorPort = RX45; 
    else if (msrString == "RX46")
        msrThorPort = RX46; 
    else if (msrString == "RX47")
        msrThorPort = RX47; 
    else if (msrString == "RX48")
        msrThorPort = RX48; 
    else if (msrString == "RX49")
        msrThorPort = RX49;
    else if (msrString == "RX50")
        msrThorPort = RX50;
    else if (msrString == "RX51")
        msrThorPort = RX51;        
    else if (msrString == "RX52")
        msrThorPort = RX52; 
    else if (msrString == "RX53")
        msrThorPort = RX53; 
    else if (msrString == "RX54")
        msrThorPort = RX54; 
    else if (msrString == "RX55")
        msrThorPort = RX55; 
    else if (msrString == "RX56")
        msrThorPort = RX56; 
    else if (msrString == "RX57")
        msrThorPort = RX57; 
    else if (msrString == "RX58")
        msrThorPort = RX58; 
    else if (msrString == "RX59")
        msrThorPort = RX59; 
    else if (msrString == "RX60")
        msrThorPort = RX60; 
    else if (msrString == "RX61")
        msrThorPort = RX61; 
    else if (msrString == "RX62")
        msrThorPort = RX62; 
    else if (msrString == "RX63")
        msrThorPort = RX63; 
    else if (msrString == "RX64")
        msrThorPort = RX64; 
#endif
               
}

//TMResultM   RunChecker()
//{
//    return THORDCV.Checker();
//}

//TMResultM   RunCalibrate()
//{
//    return THORDCV.Calibrate();
//}

//TMResultM   RunVerify()
//{
//    return THORDCV.Verify();
//}

//TMResultM   RunPCBChecker()
//{
//    return THORDCV.PCBChecker();
//}

TMResultM   OnLoad()
{

    // Check Thor driver and return configuration
    // Select Adapterboard accordingly
    ThorDriverConfigS activeThorDriver = THORRF.GetThorDriverConfig();
    Adapterboard activeAdapterboard;
    OpVar SetThorDriverShared("ThorDriverShared");
    StringS shared("TRUE");
    StringS notshared("FALSE");
    
    OpVar SetThorDriverPingpong("ThorDriverPingpong");
    StringS pingpong("TRUE");
    StringS notpingpong("FALSE");
    
    switch (activeThorDriver) {
        case (STANDARD): {
            // set active adapterboard to quad site
            activeAdapterboard = "Thor_Standard_4_Sites";
            TestProg.SetActiveAdapterboard(activeAdapterboard);
            
            // set OpVar ThorDriverShared and ThorDriverPingpong to false
            SetThorDriverShared.SetContent(notshared);
            SetThorDriverPingpong.SetContent(notpingpong);
            break;
        }
        case (PINGPONG): {
            // set active adapterboard to octal site
            activeAdapterboard = "Thor_Pingpong_8_Sites";
            TestProg.SetActiveAdapterboard(activeAdapterboard);
            
            // set OpVar ThorDriverPingpong to true
            SetThorDriverPingpong.SetContent(pingpong);
            
            // set OpVar ThorDriverShared to false
            SetThorDriverShared.SetContent(notshared);
            
            break;
        }
        case (SHARED): {
            // set active adapterboard to single site
            activeAdapterboard = "SingleSite";
            TestProg.SetActiveAdapterboard(activeAdapterboard);
            
            // set OpVar ThorDriverShared to true
            SetThorDriverShared.SetContent(shared);
            
            // set OpVar ThorDriverPingpong to false
            SetThorDriverPingpong.SetContent(notpingpong);
            
            break;
        }
    }
    
    BoolM initSuccess = THORRF.Initialize();
    
    std::cout << std::endl << "Active Adapterboard Set to: " << activeAdapterboard << std::endl << std::endl;
    
    std::cout << "**********************************************************************************" << std::endl;
    std::cout << "**********************************************************************************" << std::endl;
    std::cout << "**** THOR DRIVER VERIFICATION PROGRAM HARDWARE REQUIREMENTS                   ****" << std::endl;
    std::cout << "**** Standard Driver: Loopback HPRF1 to RX1 all 4 Enclosures                  ****" << std::endl;
    std::cout << "**** PingPong Driver: Loopback HPRF1 to RX1 and HPRF3 to RX5 all 4 Enclosures ****" << std::endl;
    std::cout << "**** Shared Driver:   Loopback HPRF1 to RX1 all 4 Enclosures                  ****" << std::endl;
    std::cout << "**********************************************************************************" << std::endl;
    std::cout << "**********************************************************************************" << std::endl;
    
    return (DLOG.Value(initSuccess, true, true, "", "Thor Initialize Status", "FAIL"));
}

//TMResultM   OnLoadDCV(BoolS loadCalFiles)
//{
//    BoolM initSuccess = THORDCV.Initialize(loadCalFiles);
//    return (DLOG.Value(initSuccess, true, true, "", "Thor Initialize Status", "FAIL"));
//}

/////////////////////////////////////////////////
void    OnInit()
{

    UnsignedS profileTTMode("ProfileTTMode");
    
    // Setup Timing Output
    ProfileTT::OnStartProfileTTime(profileTTMode, TestProg.GetDevice());
    
   ThorDriverConfigS activeThorDriver = THORRF.GetThorDriverConfig();
    
    if (activeThorDriver == STANDARD) {
        std::cout << std::endl << "Using Standard Thor Driver Configuration:"  << std::endl;
    }
    else if (activeThorDriver == PINGPONG) {
        std::cout << std::endl << "Using Pingpong Thor Driver Configuration:"  << std::endl;
    }
    else if (activeThorDriver == SHARED) {
        std::cout << std::endl << "Using Shared Thor Driver Configuration:"  << std::endl;
    }
    
    switch (activeThorDriver) {
        case (STANDARD): {
            std::cout << "Each site in the program uses 1 Thor enclosure."  << std::endl;
            std::cout << "Enclosure 1 --> Site 1"  << std::endl;
            std::cout << "Enclosure 2 --> Site 2"  << std::endl;
            std::cout << "Enclosure 3 --> Site 3"  << std::endl;
            std::cout << "Enclosure 4 --> Site 4"  << std::endl;
            break;
        }
        case (PINGPONG): {
            std::cout << "Each Thor enclosure covers 2 sites, for 8 site programs."  << std::endl;
            std::cout << "Enclosure 1 --> Sites 1 and 2"  << std::endl;
            std::cout << "Enclosure 2 --> Sites 3 and 4"  << std::endl;
            std::cout << "Enclosure 3 --> Sites 5 and 6"  << std::endl;
            std::cout << "Enclosure 4 --> Sites 7 and 8"  << std::endl;
            break;
        }
        case (SHARED): {
            std::cout << "Up to 4 Thor Enclosures available for single site program."  << std::endl;
            std::cout << "Enclosure 1/2/3/4 --> Site 1"  << std::endl;
            break;
        }
    }
        
    // start SearchMod
    //-----------------------------------------
    SEARCHM.SetSearchModDebugMode   ( UnsignedS ("SearchModMode") );     
    SEARCHM.SetPersistenceOn        ( BoolS     ("persistanceOn")      );
    if (BoolS("clearSearchModPlot")) { 
        // clear SearchMod plt files if true
        SEARCHM.DeleteSearchDataFiles(); 
        Expression        clearSearchModPlot_OpVar("clearSearchModPlot");  
        clearSearchModPlot_OpVar.SetValue("false"); // must be "Output"
    }
    SEARCHM.WriteToSMPipe       ("set key bottom center outside horizontal \n");
    SEARCHM.PlotTarget          (false);
    
    
}

void    OnStop()
{

    double totalTT = ProfileTT::OnStopProfileTTime()/1000; // in seconds
    FloatM measuredTT = totalTT;
    double indexT = ProfileTT::GetIndexTime()/1000; // in seconds
    FloatM indexTT = indexT;
    
    
}

void    OnStart()
{
    TMResultM       result      (TM_NOTEST);
    StringS         RFSync      ("RFSync");
    PinM            SysTrigOut  ("SYSTRIGOUT");    
    StringS         waveName    ("25_percent_duty_cycle"); 
    UnsignedS       arraySize   (1000);
    FloatS          awgFs           = arraySize / 100us;
    FloatS          dutyCycle       = 0.25;
    
    FloatM1D    iData(arraySize, 0),    qData(arraySize, 0);
    UnsignedS   pulseWidthSize = dutyCycle * arraySize;
    for (unsigned dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    
    FloatM1D timeDomain(4000);
    THORRF.SourceMod(HPRF1, 35dBm, 900MHz, waveName, iData, qData, awgFs, UnsignedS(10), RFSync);
    THORRF.MeasureUser(RX1, SCALAR, 35dBm, 900MHz, -1.16MHz, 50MHz, 4000, 1, RF_DATA_CALIBRATED, RFSync );
    TIME.Wait(3ms);
    THORRF.Start(SysTrigOut, RFSync);
    TIME.Wait(20ms);
    //timeDomain = THORRF.ReadTimeDomain(RX1);
    THORRF.ReadTimeDomain();
    
    THORRF.CleanUp(SysTrigOut);
}

void    OnUnload()
{
    THORRF.ShutDown();
}

void    TestCase_OnStart()
{
    PinM Src_HP("Src_HP"), SysTrigOut("SYSTRIGOUT");
    StringS waveName("Source_25pct_100uS_10x_Pulse"), RFSync("RFSync");
    static StringS lastWaveform;
    UnsignedS arraySize = 1000, pulseWidthSize = 250, loopCount = 10;
    FloatS sampleRate = 10MHz, rfFreq = 1GHz;
    FloatM1D iData(arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatM rf32Level = 0dBm;
    
    // Setup Definition
    RF.DefineSetup("Source_Src_HP", Src_HP, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Src_HP");
    RF.SelectSetup("Source_Src_HP");
    
    // Waveform
    if (lastWaveform != waveName) {
        StringS1D definedWaveforms = RF.GetWaveforms(Src_HP);
        if (definedWaveforms.AllNotEqual(waveName)) {
            RF.DefineWaveform(waveName, Src_HP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveName, iData, qData, RF_TONE_1);
            RF.SetWaveformSampleRate(waveName, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveName, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveName, loopCount, RF_MODULATION_I_Q, RF_TONE_1);
        }  
        RF.SelectWaveform(waveName, Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
    }
    lastWaveform = waveName;
    
    RF.ConnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
    RF.EnableModulation(Src_HP);
    RF.ConnectTrigger(Src_HP, DSP_TRIGGER_START, RFSync, RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.SetSource(Src_HP, rf32Level, rfFreq);
    SYS.ConnectSyncRef(SysTrigOut, RFSync);
    TIME.Wait(1ms);
    RF.StartAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
    TIME.Wait(1ms);
    SYS.GenerateTrigger(SysTrigOut);
    TIME.Wait(10ms);
}

void    EUT_CW_Source           (StringS thorPortString, FloatM sourceLevel, FloatS rfFreq, FloatS pulseWidth)
{

    // Parse Thor Port String
    ThorRFPort thorPort;
    if (thorPortString.Find("HPRF") >= 0) {
        thorPortString = thorPortString.Substring(4, thorPortString.Length() - 4);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = HPRF1;
                break;
            case 2:
                thorPort = HPRF2;
                break;
            case 3:
                thorPort = HPRF3;
                break;
            case 4:
                thorPort = HPRF4;
                break;
        }
    } else if (thorPortString.Find("TRX") >= 0) {
        thorPortString = thorPortString.Substring(3, thorPortString.Length() - 3);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = TRX1;
                break;
            case 2:
                thorPort = TRX2;
                break;
            case 3:
                thorPort = TRX3;
                break;
            case 4:
                thorPort = TRX4;
                break;
        }
    } else if (thorPortString.Find("RX") >= 0) {
        thorPortString = thorPortString.Substring(2, thorPortString.Length() - 2);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = RX1;
                break;
            case 2:
                thorPort = RX2;
                break;
            case 3:
                thorPort = RX3;
                break;
            case 4:
                thorPort = RX4;
                break;
            case 5:
                thorPort = RX5;
                break;
            case 6:
                thorPort = RX6;
                break;
            case 7:
                thorPort = RX7;
                break;
            case 8:
                thorPort = RX8;
                break;
            case 9:
                thorPort = RX9;
                break;
            case 10:
                thorPort = RX10;
                break;
            case 11:
                thorPort = RX11;
                break;
            case 12:
                thorPort = RX12;
                break;
            case 13:
                thorPort = RX13;
                break;
            case 14:
                thorPort = RX14;
                break;
            case 15:
                thorPort = RX15;
                break;
            case 16:
                thorPort = RX16;
                break;    
        }
    }
    
    // Thor Source CW
    THORRF.Source       (thorPort, sourceLevel, rfFreq, pulseWidth);
    
    // Shutting Down
    THORRF.ShutDown     ();
}

void    EUT_CW_Measure          (StringS thorPortString, StringS measurementType, FloatM measureLevel, FloatS rfFreq, FloatS resBW, UnsignedS average, RFDataModeS dataMode)
{
    
    // Parse Thor Port String
    ThorRFPort thorPort;
    if (thorPortString.Find("HPRF") >= 0) {
        thorPortString = thorPortString.Substring(4, thorPortString.Length() - 4);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = HPRF1;
                break;
            case 2:
                thorPort = HPRF2;
                break;
            case 3:
                thorPort = HPRF3;
                break;
            case 4:
                thorPort = HPRF4;
                break;
        }
    } else if (thorPortString.Find("TRX") >= 0) {
        thorPortString = thorPortString.Substring(3, thorPortString.Length() - 3);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = TRX1;
                break;
            case 2:
                thorPort = TRX2;
                break;
            case 3:
                thorPort = TRX3;
                break;
            case 4:
                thorPort = TRX4;
                break;
        }
    } else if (thorPortString.Find("RX") >= 0) {
        thorPortString = thorPortString.Substring(2, thorPortString.Length() - 2);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = RX1;
                break;
            case 2:
                thorPort = RX2;
                break;
            case 3:
                thorPort = RX3;
                break;
            case 4:
                thorPort = RX4;
                break;
            case 5:
                thorPort = RX5;
                break;
            case 6:
                thorPort = RX6;
                break;
            case 7:
                thorPort = RX7;
                break;
            case 8:
                thorPort = RX8;
                break;
            case 9:
                thorPort = RX9;
                break;
            case 10:
                thorPort = RX10;
                break;
            case 11:
                thorPort = RX11;
                break;
            case 12:
                thorPort = RX12;
                break;
            case 13:
                thorPort = RX13;
                break;
            case 14:
                thorPort = RX14;
                break;
            case 15:
                thorPort = RX15;
                break;
            case 16:
                thorPort = RX16;
                break;    
        }
    }
    
    // Thor Measure CW
    MEASUREMENTTYPE measType;
    if        (measurementType == "SCALAR") {
        measType = SCALAR;
    } else if (measurementType == "PIN") {
        measType = PIN;
    } else if (measurementType == "H2") {
        measType = H2;
    } else if (measurementType == "H3") {
        measType = H3;
    }
    
    FloatM1D timeDomain;
    FloatM measPower = THORRF.Measure(thorPort, measType, measureLevel, rfFreq, resBW, average, dataMode, timeDomain);
}

void    EUT_Measure_1Port       (StringS thorPortString, FloatM measureLevel, FloatS rfFreq, RFVectorResultTypeS resultType, FloatS resBW, UnsignedS average)
{
    
    // Parse Thor Port String
    ThorRFPort thorPort;
    if (thorPortString.Find("HPRF") >= 0) {
        thorPortString = thorPortString.Substring(4, thorPortString.Length() - 4);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = HPRF1;
                break;
            case 2:
                thorPort = HPRF2;
                break;
            case 3:
                thorPort = HPRF3;
                break;
            case 4:
                thorPort = HPRF4;
                break;
        }
    } else if (thorPortString.Find("TRX") >= 0) {
        thorPortString = thorPortString.Substring(3, thorPortString.Length() - 3);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = TRX1;
                break;
            case 2:
                thorPort = TRX2;
                break;
            case 3:
                thorPort = TRX3;
                break;
            case 4:
                thorPort = TRX4;
                break;
        }
    } else if (thorPortString.Find("RX") >= 0) {
        thorPortString = thorPortString.Substring(2, thorPortString.Length() - 2);
        switch(CONV.StringToUnsigned(thorPortString)) {
            case 1:
                thorPort = RX1;
                break;
            case 2:
                thorPort = RX2;
                break;
            case 3:
                thorPort = RX3;
                break;
            case 4:
                thorPort = RX4;
                break;
            case 5:
                thorPort = RX5;
                break;
            case 6:
                thorPort = RX6;
                break;
            case 7:
                thorPort = RX7;
                break;
            case 8:
                thorPort = RX8;
                break;
            case 9:
                thorPort = RX9;
                break;
            case 10:
                thorPort = RX10;
                break;
            case 11:
                thorPort = RX11;
                break;
            case 12:
                thorPort = RX12;
                break;
            case 13:
                thorPort = RX13;
                break;
            case 14:
                thorPort = RX14;
                break;
            case 15:
                thorPort = RX15;
                break;
            case 16:
                thorPort = RX16;
                break;    
        }
    }
    
    // Thor Measure 1 Port Vector
    FloatM1D onePortMeas = THORRF.Measure1PortVector(thorPort, measureLevel, rfFreq, resultType, resBW, average);
}

void    EUT_Measure_2Ports      (StringS thorPort1String, StringS thorPort2String, FloatM measureLevel, FloatS rfFreq, RFVectorResultTypeS resultType, FloatS resBW, UnsignedS average)
{
    
    // Parse Thor Port String
    ThorRFPort thorPort1, thorPort2;
    // Thor Port 1
    if (thorPort1String.Find("HPRF") >= 0) {
        thorPort1String = thorPort1String.Substring(4, thorPort1String.Length() - 4);
        switch(CONV.StringToUnsigned(thorPort1String)) {
            case 1:
                thorPort1 = HPRF1;
                break;
            case 2:
                thorPort1 = HPRF2;
                break;
            case 3:
                thorPort1 = HPRF3;
                break;
            case 4:
                thorPort1 = HPRF4;
                break;
        }
    } else if (thorPort1String.Find("TRX") >= 0) {
        thorPort1String = thorPort1String.Substring(3, thorPort1String.Length() - 3);
        switch(CONV.StringToUnsigned(thorPort1String)) {
            case 1:
                thorPort1 = TRX1;
                break;
            case 2:
                thorPort1 = TRX2;
                break;
            case 3:
                thorPort1 = TRX3;
                break;
            case 4:
                thorPort1 = TRX4;
                break;
        }
    } else if (thorPort1String.Find("RX") >= 0) {
        thorPort1String = thorPort1String.Substring(2, thorPort1String.Length() - 2);
        switch(CONV.StringToUnsigned(thorPort1String)) {
            case 1:
                thorPort1 = RX1;
                break;
            case 2:
                thorPort1 = RX2;
                break;
            case 3:
                thorPort1 = RX3;
                break;
            case 4:
                thorPort1 = RX4;
                break;
            case 5:
                thorPort1 = RX5;
                break;
            case 6:
                thorPort1 = RX6;
                break;
            case 7:
                thorPort1 = RX7;
                break;
            case 8:
                thorPort1 = RX8;
                break;
            case 9:
                thorPort1 = RX9;
                break;
            case 10:
                thorPort1 = RX10;
                break;
            case 11:
                thorPort1 = RX11;
                break;
            case 12:
                thorPort1 = RX12;
                break;
            case 13:
                thorPort1 = RX13;
                break;
            case 14:
                thorPort1 = RX14;
                break;
            case 15:
                thorPort1 = RX15;
                break;
            case 16:
                thorPort1 = RX16;
                break;    
        }
    }
    
    // Thor Port 2
    if (thorPort2String.Find("HPRF") >= 0) {
        thorPort2String = thorPort2String.Substring(4, thorPort2String.Length() - 4);
        switch(CONV.StringToUnsigned(thorPort2String)) {
            case 1:
                thorPort2 = HPRF1;
                break;
            case 2:
                thorPort2 = HPRF2;
                break;
            case 3:
                thorPort2 = HPRF3;
                break;
            case 4:
                thorPort2 = HPRF4;
                break;
        }
    } else if (thorPort2String.Find("TRX") >= 0) {
        thorPort2String = thorPort2String.Substring(3, thorPort2String.Length() - 3);
        switch(CONV.StringToUnsigned(thorPort2String)) {
            case 1:
                thorPort2 = TRX1;
                break;
            case 2:
                thorPort2 = TRX2;
                break;
            case 3:
                thorPort2 = TRX3;
                break;
            case 4:
                thorPort2 = TRX4;
                break;
        }
    } else if (thorPort2String.Find("RX") >= 0) {
        thorPort2String = thorPort2String.Substring(2, thorPort2String.Length() - 2);
        switch(CONV.StringToUnsigned(thorPort2String)) {
            case 1:
                thorPort2 = RX1;
                break;
            case 2:
                thorPort2 = RX2;
                break;
            case 3:
                thorPort2 = RX3;
                break;
            case 4:
                thorPort2 = RX4;
                break;
            case 5:
                thorPort2 = RX5;
                break;
            case 6:
                thorPort2 = RX6;
                break;
            case 7:
                thorPort2 = RX7;
                break;
            case 8:
                thorPort2 = RX8;
                break;
            case 9:
                thorPort2 = RX9;
                break;
            case 10:
                thorPort2 = RX10;
                break;
            case 11:
                thorPort2 = RX11;
                break;
            case 12:
                thorPort2 = RX12;
                break;
            case 13:
                thorPort2 = RX13;
                break;
            case 14:
                thorPort2 = RX14;
                break;
            case 15:
                thorPort2 = RX15;
                break;
            case 16:
                thorPort2 = RX16;
                break;    
        }
    }
    
    // Thor Measure 2 Ports Vector
    if (resultType == RF_VECTOR_VSWR || resultType == RF_VECTOR_RETURN_LOSS) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Result Type only valid for One Port Vector!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
    FloatM1D twoPortsMeas = THORRF.Measure2PortsVector(thorPort1, thorPort2, measureLevel, rfFreq, resultType, resBW, average);
}

void    SourceMeasureTriggered  (FloatM  srcPower)
{

    PinM SYSTRIGOUT("SYSTRIGOUT");
    StringS RFSync("RFSync"), waveName("25_percent_100us_DutyCycle");
    
    // Source
    UnsignedS   arraySize(1000);
    FloatM1D    iData(arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < 0.25*arraySize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatS      awgFs = 10MHz;
    //THORRF.SourceMod        (HPRF1, srcPower, 900MHz, RFSync, waveName, iData, qData, awgFs, 1);
    THORRF.SourceMod        (HPRF1, srcPower, 900MHz, waveName, iData, qData, awgFs, 1, RFSync);
    PinM Src_HP("Src_HP");
    //THORRF.Source(HPRF1, 35dBm, 900MHz, 50ms);
    //std::cout << "AWG Gain = " << RF.GetAWGGain(Src_HP, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1) << std::endl;
    //std::cout << " Source Level = " << RF.GetSourceLevel(Src_HP) << std::endl;
    //std::cout << "Waveform Filter Freq = " << RF.GetWaveformFilterFrequency("CWPulse_Src_HP", RF_MODULATION_I_Q, RF_TONE_1) << std::endl;
    
    // Measure
    FloatS          digFs   = 5.12MHz, loOffset = -1.16MHz;
    UnsignedS       digN    = 512, triggerDelay = 14;
    UnsignedS       ifBin   = (digN/4*MATH.Abs(loOffset))/digFs;
    
    THORRF.MeasureUser   (HPRF1, PIN, srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
    //THORRF.SourceMod(HPRF1, 35dBm, 900MHz, RFSync, waveName, iData, qData, awgFs, 10);

    // Start Trigger
    THORRF.Start(SYSTRIGOUT, RFSync);
    
    // Calculate Power
    FloatM1D    pinTimeDomainCapture    = THORRF.ReadTimeDomain         ();
    FloatM1D    pinTimeDomainSliced     = pinTimeDomainCapture.Slice    (triggerDelay, triggerDelay + 127);
    FloatM1D    pinMagFFT               = MATH.MagFFT                   (pinTimeDomainSliced);
    FloatM      measPower               = CONV.VoltsTodBm               (pinMagFFT[ifBin]/MATH.Sqrt(2.0)+1.0fV, 50);
    
    // Cleanup
    THORRF.CleanUp(SYSTRIGOUT);
   
   
    std::cout << "Measured Power = " << measPower << std::endl;
}
////////////////////////////////////////////////////////////////////////////////////////////////
// thor sweeps

void    CW_RX_Sweep        (msrSelectEnum msrSelect, FloatM  srcStart, FloatM  srcStop, FloatM  stepSize)
{

//SEARCHM.SetSMPipeDebug(1);

//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
    FloatM      measPower;
    FloatM      srcPower = 11;
    StringS     srcPathSTR ("50ms CW_sweep HPRF1 to ");
    
    NhPowerMeter pwrMeter;
    
    StringS start_sweep("Start CW RX Sweep");
    StringS step_sweep("Next CW RX");
    StringS end_sweep("End CW RX Sweep");
    ProfileTT::SnapProfileTTime(start_sweep);
    
    std::cout <<  std::endl;
    switch  (msrSelect) {
//        case HPRF1_scalar   : std::cout << srcPathSTR << "HPRF1_scalar   "<< std::endl; break;   // path does not work
        case HPRF_powerMeter   : 
            pwrMeter.OpenPowerMeter();
            pwrMeter.Init();        
            std::cout << srcPathSTR << "HPRF1_powerMeter  "<<pwrMeter.GetMeterIdString()<< std::endl; break;
        case HPRF_incident     : std::cout << srcPathSTR << "HPRF1_incident    "<< std::endl; break;
        case HPRF_H2           : std::cout << srcPathSTR << "HPRF1_H2          "<< std::endl; break;
        case HPRF_H3           : std::cout << srcPathSTR << "HPRF1_H3          "<< std::endl; break;
        case RX_scalar         : std::cout << srcPathSTR << "RX1_scalar        "<< std::endl; break;
    }    
         
// sweep pwr
    SEARCHM.LinearSearchBegin   ( srcStart , srcStop , stepSize , 100 , 0.1, 1000);
    while (SEARCHM.searchNotDone){

        srcPower = SEARCHM.xForceValueMS;
        if(srcPower >46.0){ srcPower = 46.0;}    
        if(srcPower <10.0){ srcPower = 10.0;}    
 
        THORRF.Source               (HPRF1, srcPower, 900MHz, 50ms);
        TIME.Wait(3ms);
        
        switch  (msrSelect) {
//            case HPRF1_scalar   : measPower =  THORRF.Measure (HPRF1, SCALAR, srcPower,     900MHz); break;       // path does not work
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm() +30.1                    ; break;     // with 30db pad +30.1   ;  30.85
// Increased 40.6 to 41.2 for longer DI cables
            case HPRF_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm() +41.2                    ;  break;     // with 40db pad ;
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm()                          ; break;     // no pad     cable loss 0.7
            case HPRF_incident     : measPower =  THORRF.Measure (HPRF1, PIN,    srcPower,     900MHz)     ; break;
            case HPRF_H2           : measPower =  THORRF.Measure (HPRF1, H2,          -70,     900MHz)     ; break;
            case HPRF_H3           : measPower =  THORRF.Measure (HPRF1, H3,          -70,     900MHz)     ; break;
            case RX_scalar         : measPower =  THORRF.Measure (RX1,   SCALAR, srcPower,     900MHz) +0.0; break;// cable loss 0.7
        }    

//        THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);  
//        TIME.Wait(100ms);
        
        //SEARCHM.SearchNext      ( measPower );
        SEARCHM.SearchNext      ( measPower - srcPower);
        ProfileTT::SnapProfileTTime(step_sweep);

    }

    // turn off src
    THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);   
    TIME.Wait(1000ms);
    pwrMeter.ClosePowerMeter();
    ProfileTT::SnapProfileTTime(end_sweep);

}

TMResultM    CW_RX_Measure_Single        (IntS testNum, msrSelectEnum msrSelect, StringS srcPort, StringS msrPort, FloatM  srcPower, FloatS  srcFreq)
{

//SEARCHM.SetSMPipeDebug(1);

//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
    TMResultM test_result(TM_NOTEST);
    FloatM      measPower;
    StringS     srcPathSTR ("50ms CW_sweep HPRF1 to ");
    
    ThorRFPort srcThorPort;
    ThorRFPort msrThorPort;
    ConvertStringtoThorPort(srcPort, msrPort, srcThorPort, msrThorPort);
    
    
    NhPowerMeter pwrMeter;
    
    StringS start_sweep("Start CW RX Sweep");
    StringS step_sweep("Next CW RX");
    StringS end_sweep("End CW RX Sweep");
    // ProfileTT::SnapProfileTTime(start_sweep);
   
    Sites currentActiveSites = ActiveSites; 
    ThorDriverConfigS activeThorDriver = THORRF.GetThorDriverConfig();
   
    if (activeThorDriver == PINGPONG) {
        Sites OddSites  = SITE_1 + SITE_3 + SITE_5 + SITE_7;
        Sites EvenSites = SITE_2 + SITE_4 + SITE_6 + SITE_8;
        if (srcThorPort == HPRF1 || srcThorPort == HPRF2 || srcThorPort == TRX1 || srcThorPort == TRX2) {
            if ((currentActiveSites & OddSites).GetNumSites() > 0) {
                RunTime.SetActiveSites(currentActiveSites & OddSites);
            }
            else {
                return test_result;
            }
        }
        else {
            if ((currentActiveSites & EvenSites).GetNumSites() > 0) {
                RunTime.SetActiveSites(currentActiveSites & EvenSites);
            }
            else {
                return test_result;
            }
        }
    }
   
   
   
    
//    std::cout <<  std::endl;
//    switch  (msrSelect) {
////        case HPRF1_scalar   : std::cout << srcPathSTR << "HPRF1_scalar   "<< std::endl; break;   // path does not work
//        case HPRF_powerMeter   : 
//            pwrMeter.OpenPowerMeter();
//            pwrMeter.Init();        
//            std::cout << srcPathSTR << srcPort << "_powerMeter  "<<pwrMeter.GetMeterIdString()<< std::endl; break;
//        case HPRF_incident     : std::cout << srcPathSTR << srcPort << "_incident    "<< std::endl; break;
//        case HPRF_H2           : std::cout << srcPathSTR << srcPort << "_H2          "<< std::endl; break;
//        case HPRF_H3           : std::cout << srcPathSTR << srcPort << "_H3          "<< std::endl; break;
//        case RX_scalar         : std::cout << srcPathSTR << msrPort << "scalar        "<< std::endl; break;
//    }    
   
    if(srcPower >46.0){ srcPower = 46.0;}    
    //if(srcPower <10.0){ srcPower = 10.0;}    
 
    THORRF.Source               (srcThorPort, srcPower, srcFreq, 50ms);

        
    switch  (msrSelect) {
//            case HPRF1_scalar   : measPower =  THORRF.Measure (HPRF1, SCALAR, srcPower,     900MHz); break;       // path does not work
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm() +30.1                    ; break;     // with 30db pad +30.1   ;  30.85
// Increased 40.6 to 41.2 for longer DI cables
        case HPRF_powerMeter   : 
            std::cout << "Power Meter not used for Thor Driver Config check"<< std::endl;
            break;     // with 40db pad ;
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm()                          ; break;     // no pad     cable loss 0.7
        case HPRF_incident     : 
            measPower =  THORRF.Measure (msrThorPort, PIN,    srcPower+3,     srcFreq);
            DLOG.AccumulateResults(test_result, DLOG.ValueLS(measPower, testNum));
            break;
        case HPRF_H2           : 
            measPower =  THORRF.Measure (msrThorPort, H2,          -70,     srcFreq);
            DLOG.AccumulateResults(test_result, DLOG.ValueLS(measPower, testNum));
            break;
        case HPRF_H3           : 
            measPower =  THORRF.Measure (msrThorPort, H3,          -70,     srcFreq);
            DLOG.AccumulateResults(test_result, DLOG.ValueLS(measPower, testNum));
            break;
        case RX_scalar         : 
            measPower =  THORRF.Measure (msrThorPort, SCALAR, srcPower+3,     srcFreq) +0.0;
            DLOG.AccumulateResults(test_result, DLOG.ValueLS(measPower, testNum));
            break;// cable loss 0.7
    }    

    // turn off src
    //THORRF.Source               (srcThorPort, -100.0, 900MHz, 50ms);
    
    RunTime.SetActiveSites(currentActiveSites);

    return test_result;
}

void    CW_TRX_Sweep        (msrSelectEnum msrSelect, FloatM  srcStart, FloatM  srcStop, FloatM  stepSize)
{

//SEARCHM.SetSMPipeDebug(1);

//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
    FloatM      measPower;
    FloatM      srcPower = 11;
    StringS     srcPathSTR ("50ms CW_sweep HPRF1 to ");
    
    NhPowerMeter pwrMeter;
    
    StringS start_sweep("Start CW TRX Sweep");
    StringS step_sweep("Next CW TRX");
    StringS end_sweep("End CW TRX Sweep");
    ProfileTT::SnapProfileTTime(start_sweep);
    
    std::cout <<  std::endl;
    switch  (msrSelect) {
//        case HPRF1_scalar   : std::cout << srcPathSTR << "HPRF1_scalar   "<< std::endl; break;   // path does not work
        case HPRF_powerMeter   : 
            pwrMeter.OpenPowerMeter();
            pwrMeter.Init();        
            std::cout << srcPathSTR << "HPRF1_powerMeter  "<<pwrMeter.GetMeterIdString()<< std::endl; break;
        case HPRF_incident     : std::cout << srcPathSTR << "HPRF1_incident    "<< std::endl; break;
        case HPRF_H2           : std::cout << srcPathSTR << "HPRF1_H2          "<< std::endl; break;
        case HPRF_H3           : std::cout << srcPathSTR << "HPRF1_H3          "<< std::endl; break;
        case RX_scalar         : std::cout << srcPathSTR << "RX1_scalar        "<< std::endl; break;
    }    
         
// sweep pwr
    SEARCHM.LinearSearchBegin   ( srcStart , srcStop , stepSize , 100 , 0.1, 1000);
    while (SEARCHM.searchNotDone){

        srcPower = SEARCHM.xForceValueMS;
        if(srcPower >46.0){ srcPower = 46.0;}    
        if(srcPower <10.0){ srcPower = 10.0;}    
 
        THORRF.Source               (HPRF1, srcPower, 900MHz, 50ms);
        TIME.Wait(3ms);
        
        switch  (msrSelect) {
//            case HPRF1_scalar   : measPower =  THORRF.Measure (HPRF1, SCALAR, srcPower,     900MHz); break;       // path does not work
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm() +30.1                    ; break;     // with 30db pad +30.1   ;  30.85
// Increased 40.6 to 41.2 for longer DI cables
            case HPRF_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm() +41.2                    ;  break;     // with 40db pad ;
//            case HPRF1_powerMeter   : measPower =  pwrMeter.MeasurePowerDbm()                          ; break;     // no pad     cable loss 0.7
            case HPRF_incident     : measPower =  THORRF.Measure (HPRF1, PIN,    srcPower,     900MHz)     ; break;
            case HPRF_H2           : measPower =  THORRF.Measure (HPRF1, H2,          -70,     900MHz)     ; break;
            case HPRF_H3           : measPower =  THORRF.Measure (HPRF1, H3,          -70,     900MHz)     ; break;
            case RX_scalar         : measPower =  THORRF.Measure (TRX1,   SCALAR, srcPower,     900MHz) +0.0; break;// cable loss 0.7
        }    

//        THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);  
//        TIME.Wait(100ms);
        
        //SEARCHM.SearchNext      ( measPower );
        SEARCHM.SearchNext      ( measPower - srcPower);
        ProfileTT::SnapProfileTTime(step_sweep);
        
    }

    // turn off src
    THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);   
    TIME.Wait(1000ms);
    pwrMeter.ClosePowerMeter();
    ProfileTT::SnapProfileTTime(end_sweep);

}

TMResultM    TriggeredMeasureSingle  (IntS testNum, msrSelectEnum msrSelect, StringS srcPort, StringS msrPort, FloatM  srcPower, FloatS srcFreq)
{
//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    TMResultM test_result(TM_NOTEST);
    PinM        SYSTRIGOUT         ("SYSTRIGOUT");
    StringS     RFSync             ("RFSync");
    StringS     RFSync_Shared      ("RFSync_Shared");
    StringS     waveName           ("25_percent_100us_DutyCycle");

    FloatM      measPower;
    FloatM1D    pinTimeDomainCapture;
    UnsignedS   loopN       (1);

    ThorRFPort srcThorPort;
    ThorRFPort msrThorPort;
    ConvertStringtoThorPort(srcPort, msrPort, srcThorPort, msrThorPort);
 
    // Source
    UnsignedS   arraySize       (10000);
    FloatM1D    iData           (arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < 0.25*arraySize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatS      awgFs   = 100MHz;
   
    FloatS          digFs   = 5.12MHz, loOffset = -1.16MHz;
    UnsignedS       digN    = 512, triggerDelay = 14;
    UnsignedS       ifBin   = (digN/4*MATH.Abs(loOffset))/digFs;
 
    Sites currentActiveSites = ActiveSites;
    ThorDriverConfigS activeThorDriver = THORRF.GetThorDriverConfig();
    
    if (activeThorDriver == PINGPONG) {
        Sites OddSites  = SITE_1 + SITE_3 + SITE_5 + SITE_7;
        Sites EvenSites = SITE_2 + SITE_4 + SITE_6 + SITE_8;
        if (srcThorPort == HPRF1 || srcThorPort == HPRF2 || srcThorPort == TRX1 || srcThorPort == TRX2) {
            if ((currentActiveSites & OddSites).GetNumSites() > 0) {
                RunTime.SetActiveSites(currentActiveSites & OddSites);
            }
            else {
                return test_result;
            }
        }
        else {
            if ((currentActiveSites & EvenSites).GetNumSites() > 0) {
                RunTime.SetActiveSites(currentActiveSites & EvenSites);
            }
            else {
                return test_result;
            }
        }
    }

        
    if(srcPower >46.0){ srcPower = 46.0;}    
    
    if (activeThorDriver == SHARED) {
        THORRF.SourceMod        (srcThorPort, srcPower, srcFreq, waveName, iData, qData, awgFs, loopN, RFSync_Shared);
        switch  (msrSelect) {
            case HPRF_incident     : THORRF.MeasureUser   (msrThorPort, PIN,    srcPower+3, srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync_Shared); break;
            case RX_scalar         : THORRF.MeasureUser   (msrThorPort, SCALAR, srcPower+3, srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync_Shared); break;
            case HPRF_H2           : THORRF.MeasureUser   (msrThorPort, H2,     -70,      srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync_Shared); break;
            case HPRF_H3           : THORRF.MeasureUser   (msrThorPort, H3,     -70,      srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync_Shared); break;
        }
    }
    else { 
        THORRF.SourceMod        (srcThorPort, srcPower, srcFreq, waveName, iData, qData, awgFs, loopN, RFSync);
        switch  (msrSelect) {
            case HPRF_incident     : THORRF.MeasureUser   (msrThorPort, PIN,    srcPower+3, srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync); break;
            case RX_scalar         : THORRF.MeasureUser   (msrThorPort, SCALAR, srcPower+3, srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H2           : THORRF.MeasureUser   (msrThorPort, H2,     -70,      srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H3           : THORRF.MeasureUser   (msrThorPort, H3,     -70,      srcFreq, loOffset, digFs, digN, loopN, RF_DATA_CALIBRATED, RFSync); break;
        }
    }
    
    // Start Trigger
    if (activeThorDriver == SHARED)
        THORRF.Start            (SYSTRIGOUT, RFSync_Shared);
    else    
        THORRF.Start            (SYSTRIGOUT, RFSync);
    
    // get measured time
    switch  (msrSelect) {
        case HPRF_incident     : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        case RX_scalar         : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        case HPRF_H2           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        case HPRF_H3           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
    }    
              
    // Calculate Power
    FloatM1D    pinTimeDomainSliced     = pinTimeDomainCapture.Slice  (triggerDelay, triggerDelay + 127);
    FloatM1D    pinMagFFT               = MATH.MagFFT                 (pinTimeDomainSliced);
    
    measPower = CONV.VoltsTodBm(pinMagFFT[ifBin]/MATH.Sqrt(2.0)+1.0fV, 50);
    DLOG.AccumulateResults(test_result, DLOG.ValueLS(measPower, testNum));

    // Cleanup
    THORRF.CleanUp(SYSTRIGOUT);

    // turn off src
    //THORRF.Source               (srcThorPort, -100.0, srcFreq, 50ms);
    
    RunTime.SetActiveSites(currentActiveSites);
    
    return test_result;
  
}

void    TriggeredSweep  (msrSelectEnum msrSelect, FloatM  srcStart, FloatM  srcStop, FloatM  stepSize)
{
//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    PinM        SYSTRIGOUT  ("SYSTRIGOUT");
    StringS     RFSync      ("RFSync");
    StringS     waveName    ("25_percent_100us_DutyCycle");

    FloatM      measPower;
    FloatM      srcPower;
    FloatM1D    pinTimeDomainCapture;
    UnsignedS   loopN       (1);
    StringS     srcPathSTR  (waveName +" TriggeredSweep HPRF1 to ");
 
    // Source
    UnsignedS   arraySize       (1000);
    FloatM1D    iData           (arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < 0.25*arraySize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatS      awgFs   = 10MHz;
    PinM        Src_HP  ("Src_HP");
   
    FloatS          digFs   = 5.12MHz, loOffset = -1.16MHz;
    UnsignedS       digN    = 512, triggerDelay = 14;
    UnsignedS       ifBin   = (digN/4*MATH.Abs(loOffset))/digFs;
  

    std::cout <<  std::endl;
    switch  (msrSelect) {
        case HPRF_powerMeter   : std::cout << srcPathSTR << "HPRF1_powerMeter npt usable !!!!!"<< std::endl; return; break;
        case HPRF_incident     : std::cout << srcPathSTR << "HPRF1_incident    "<< std::endl; break;
        case HPRF_H2           : std::cout << srcPathSTR << "HPRF1_H2          "<< std::endl; break;
        case HPRF_H3           : std::cout << srcPathSTR << "HPRF1_H3          "<< std::endl; break;
        case RX_scalar         : std::cout << srcPathSTR << "RX1_scalar        "<< std::endl; break;
    }    
    
// sweep pwr
//------------------------------------------------------------
    SEARCHM.LinearSearchBegin   ( srcStart , srcStop , stepSize , 100 , 0.1, 1000);
    while (SEARCHM.searchNotDone){

        srcPower = SEARCHM.xForceValueMS;
        if(srcPower >46.0){ srcPower = 46.0;}    
    
        THORRF.SourceMod        (HPRF1, srcPower, 900MHz, waveName, iData, qData, awgFs, loopN, RFSync);        
        
        switch  (msrSelect) {
            case HPRF_incident     : THORRF.MeasureUser   (HPRF1, PIN,    srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case RX_scalar         : THORRF.MeasureUser   (TRX1,   SCALAR, srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H2           : THORRF.MeasureUser   (HPRF1, H2,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H3           : THORRF.MeasureUser   (HPRF1, H3,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
        }    


        // Start Trigger
        THORRF.Start            (SYSTRIGOUT, RFSync);
    
        // get measured time
        switch  (msrSelect) {
            case HPRF_incident     : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case RX_scalar         : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H2           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H3           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        }    
              
        // Calculate Power
        FloatM1D    pinTimeDomainSliced     = pinTimeDomainCapture.Slice    (triggerDelay, triggerDelay + 127);
        FloatM1D    pinMagFFT               = MATH.MagFFT                   (pinTimeDomainSliced);
                    measPower               = CONV.VoltsTodBm               (pinMagFFT[ifBin]/MATH.Sqrt(2.0)+1.0fV, 50);

        // Cleanup
        THORRF.CleanUp(SYSTRIGOUT);


//        SEARCHM.SearchNext      ( measPower );
        SEARCHM.SearchNext      ( measPower - srcPower);
    }

     // turn off src
    THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);
    TIME.Wait(1000ms);
  
}

void    TriggeredSweep_RX  (msrSelectEnum msrSelect, FloatM  srcStart, FloatM  srcStop, FloatM  stepSize)
{
//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    StringS start_sweep("Start Triggered RX Sweep");
    StringS step_sweep("Next Triggered RX");
    StringS end_sweep("End Triggered RX Sweep");
    ProfileTT::SnapProfileTTime(start_sweep);
    
    PinM        SYSTRIGOUT  ("SYSTRIGOUT");
    StringS     RFSync      ("RFSync");
    StringS     waveName    ("25_percent_100us_DutyCycle");

    FloatM      measPower;
    FloatM      srcPower;
    FloatM1D    pinTimeDomainCapture;
    UnsignedS   loopN       (1);
    StringS     srcPathSTR  (waveName +" TriggeredSweep HPRF1 to ");
 
    // Source
    UnsignedS   arraySize       (1000);
    FloatM1D    iData           (arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < 0.25*arraySize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatS      awgFs   = 10MHz;
    PinM        Src_HP  ("Src_HP");
   
    FloatS          digFs   = 5.12MHz, loOffset = -1.16MHz;
    UnsignedS       digN    = 512, triggerDelay = 14;
    UnsignedS       ifBin   = (digN/4*MATH.Abs(loOffset))/digFs;
  

    std::cout <<  std::endl;
    switch  (msrSelect) {
        case HPRF_powerMeter   : std::cout << srcPathSTR << "HPRF1_powerMeter npt usable !!!!!"<< std::endl; return; break;
        case HPRF_incident     : std::cout << srcPathSTR << "HPRF1_incident    "<< std::endl; break;
        case HPRF_H2           : std::cout << srcPathSTR << "HPRF1_H2          "<< std::endl; break;
        case HPRF_H3           : std::cout << srcPathSTR << "HPRF1_H3          "<< std::endl; break;
        case RX_scalar         : std::cout << srcPathSTR << "RX1_scalar        "<< std::endl; break;
    }    
    
// sweep pwr
//------------------------------------------------------------
    SEARCHM.LinearSearchBegin   ( srcStart , srcStop , stepSize , 100 , 0.1, 1000);
    while (SEARCHM.searchNotDone){

        srcPower = SEARCHM.xForceValueMS;
        if(srcPower >46.0){ srcPower = 46.0;}    
    
        THORRF.SourceMod        (HPRF2, srcPower, 900MHz, waveName, iData, qData, awgFs, loopN, RFSync);        
        
        switch  (msrSelect) {
            case HPRF_incident     : THORRF.MeasureUser   (HPRF2, PIN,    srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case RX_scalar         : THORRF.MeasureUser   (RX1,   SCALAR, srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H2           : THORRF.MeasureUser   (HPRF2, H2,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H3           : THORRF.MeasureUser   (HPRF2, H3,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
        }    


        // Start Trigger
        THORRF.Start            (SYSTRIGOUT, RFSync);
    
        // get measured time
        switch  (msrSelect) {
            case HPRF_incident     : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case RX_scalar         : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H2           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H3           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        }    
              
        // Calculate Power
        FloatM1D    pinTimeDomainSliced     = pinTimeDomainCapture.Slice    (triggerDelay, triggerDelay + 127);
        FloatM1D    pinMagFFT               = MATH.MagFFT                   (pinTimeDomainSliced);
                    measPower               = CONV.VoltsTodBm               (pinMagFFT[ifBin]/MATH.Sqrt(2.0)+1.0fV, 50);

        // Cleanup
        THORRF.CleanUp(SYSTRIGOUT);


//        SEARCHM.SearchNext      ( measPower );
        SEARCHM.SearchNext      ( measPower - srcPower);
        ProfileTT::SnapProfileTTime(step_sweep);
    }

     // turn off src
    THORRF.Source               (HPRF2, -100.0, 900MHz, 50ms);
    TIME.Wait(1000ms);
    ProfileTT::SnapProfileTTime(end_sweep);
  
}

void    TriggeredSweep_TRX  (msrSelectEnum msrSelect, FloatM  srcStart, FloatM  srcStop, FloatM  stepSize)
{
//stepSize = 0.1;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

    StringS start_sweep("Start Triggered TRX Sweep");
    StringS step_sweep("Next Triggered TRX");
    StringS end_sweep("End Triggered TRX Sweep");
    ProfileTT::SnapProfileTTime(start_sweep);

    PinM        SYSTRIGOUT  ("SYSTRIGOUT");
    StringS     RFSync      ("RFSync");
    StringS     waveName    ("25_percent_100us_DutyCycle");

    FloatM      measPower;
    FloatM      srcPower;
    FloatM1D    pinTimeDomainCapture;
    UnsignedS   loopN       (1);
    StringS     srcPathSTR  (waveName +" TriggeredSweep HPRF1 to ");
 
    // Source
    UnsignedS   arraySize       (1000);
    FloatM1D    iData           (arraySize, 0), qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < 0.25*arraySize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    FloatS      awgFs   = 10MHz;
    PinM        Src_HP  ("Src_HP");
   
    FloatS          digFs   = 5.12MHz, loOffset = -1.16MHz;
    UnsignedS       digN    = 512, triggerDelay = 14;
    UnsignedS       ifBin   = (digN/4*MATH.Abs(loOffset))/digFs;
  

    std::cout <<  std::endl;
    switch  (msrSelect) {
        case HPRF_powerMeter   : std::cout << srcPathSTR << "HPRF1_powerMeter npt usable !!!!!"<< std::endl; return; break;
        case HPRF_incident     : std::cout << srcPathSTR << "HPRF1_incident    "<< std::endl; break;
        case HPRF_H2           : std::cout << srcPathSTR << "HPRF1_H2          "<< std::endl; break;
        case HPRF_H3           : std::cout << srcPathSTR << "HPRF1_H3          "<< std::endl; break;
        case RX_scalar         : std::cout << srcPathSTR << "RX1_scalar        "<< std::endl; break;
    }    
    
// sweep pwr
//------------------------------------------------------------
    SEARCHM.LinearSearchBegin   ( srcStart , srcStop , stepSize , 100 , 0.1, 1000);
    while (SEARCHM.searchNotDone){

        srcPower = SEARCHM.xForceValueMS;
        if(srcPower >46.0){ srcPower = 46.0;}    
    
        THORRF.SourceMod        (HPRF1, srcPower, 900MHz, waveName, iData, qData, awgFs, loopN, RFSync);        
        
        switch  (msrSelect) {
            case HPRF_incident     : THORRF.MeasureUser   (HPRF1, PIN,    srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case RX_scalar         : THORRF.MeasureUser   (TRX1,   SCALAR, srcPower, 900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H2           : THORRF.MeasureUser   (HPRF1, H2,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
            case HPRF_H3           : THORRF.MeasureUser   (HPRF1, H3,     -70,      900MHz, loOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync); break;
        }    


        // Start Trigger
        THORRF.Start            (SYSTRIGOUT, RFSync);
    
        // get measured time
        switch  (msrSelect) {
            case HPRF_incident     : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case RX_scalar         : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H2           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
            case HPRF_H3           : pinTimeDomainCapture = THORRF.ReadTimeDomain         (); break;
        }    
              
        // Calculate Power
        FloatM1D    pinTimeDomainSliced     = pinTimeDomainCapture.Slice    (triggerDelay, triggerDelay + 127);
        FloatM1D    pinMagFFT               = MATH.MagFFT                   (pinTimeDomainSliced);
                    measPower               = CONV.VoltsTodBm               (pinMagFFT[ifBin]/MATH.Sqrt(2.0)+1.0fV, 50);

        // Cleanup
        THORRF.CleanUp(SYSTRIGOUT);


//        SEARCHM.SearchNext      ( measPower );
        SEARCHM.SearchNext      ( measPower - srcPower);
        ProfileTT::SnapProfileTTime(step_sweep);
    }

     // turn off src
    THORRF.Source               (HPRF1, -100.0, 900MHz, 50ms);
    TIME.Wait(1000ms);
    ProfileTT::SnapProfileTTime(end_sweep);
  
}
///////////////////////////////////////////////////////////////////////////////
// dragon sweeps

FloatS      GetCLF          (FloatS  rfFreq)
{
    FloatS      cableLoss   = 0.0;    
    FloatS      m           =  ( (-0.281)-(-0.710)) / (1GHz-6GHz);
    FloatS      b           =  (-0.281) - m * 1GHz;
    cableLoss = m*rfFreq + b;

    return  (cableLoss);
}


TMResultM   SweepFreq       (FloatS  tonePower)
{
    TMResultM results(TM_PASS); //TM_PASS, TM_FAIL, TM_NOTEST
    PinM        srcPin              ("RfSource");
    PinM        msrPin              ("RfMeasure");

//    PinM        srcPin              ("RfMeasure");
//    PinM        msrPin              ("RfSource");
    
    SITE        firstSite   = *(ActiveSites.Begin());

    StringS     waveName            ("PulsedCW1");
    StringS     setupName           ("CW");   
    StringS     srcSetupName        (setupName+srcPin.GetName());
    StringS     msrSetupName        (setupName+msrPin.GetName());
    
//    FloatS      tonePower           (-0.0dBm);
    FloatS      msrRange            (tonePower + 5.0dB);
    FloatS      rfFreq              (832.0MHz);
    FloatS      ifFreq              (150.0MHz);
    FloatS      cableLoss       = 0.0;    

    FloatS      rbw             =   1.0kHz;        
    UnsignedS   avgN            = 10; //0.0kHz 0.1kHz 0.3kHz 1.0kHz 3.0kHz 10.0kHz 30.0kHz 100.0kHz

    FloatM      measuredPout;
    FloatM      measuredError;

// CW setup 
    RF.DefineSetup  (setupName, srcPin, RF_SOURCE_CW);
    RF.DefineSetup  (setupName, msrPin, RF_MEASURE  );
    RF.ResolveSetup (setupName);
    RF.SelectSetup  (setupName);
    RF.SetTimeout   (0.1);   



    // set up NRPZ
    NhPowerMeter pwrMeter;
    pwrMeter.OpenPowerMeter();
    pwrMeter.Init();        
    std::cout<<pwrMeter.GetMeterIdString()<< std::endl; 
    //NhPowerMeter    powerMeter(PWR_MTR_NRPZ);   //"PWR_MTR_NRPZ" 
//    NhPowerMeter    powerMeter(1);   //"PWR_MTR_NRPZ" 
//    cout<< powerMeter.GetMeterIdString()<<endl;
//    powerMeter.OpenPowerMeter();
//    TIME.Wait(10ms);  
//    measuredPout [SITE_1] = powerMeter.MeasurePowerDbm(rfFreq); // first measure is junk


    std::cout<<std::endl<<std::endl;
    std::cout<< "SRC freqSweep 100 to 6000MHz tonePower  "<<tonePower<<std::endl;

    // sweep freq     
    SEARCHM.LinearSearchBegin       ( 100 , 6000 , 100 , 99.0 , 0.1, 1000 );
    while (SEARCHM.searchNotDone){

        rfFreq      = SEARCHM.xForceValueMS[firstSite]  *1MHz;
        cableLoss   = GetCLF   (rfFreq);
          
        RF.SetSource    (srcPin,               tonePower   , rfFreq);
        RF.SetMeasure   (msrPin, RF_SCALAR   , tonePower-0., rfFreq, rbw, avgN, RF_AVERAGE_UTP);      
        RF.Prepare();

        TIME.Wait(1ms);  
        RF.StartMeasure (msrPin);        
        RF.ReadPower    (msrPin, measuredPout, tonePower);
        measuredPout = measuredPout - cableLoss;
        
        // Power Meter Measurement uncomment below lines
//        measuredPout =  pwrMeter.MeasurePowerDbm() ;
//        measuredPout =  pwrMeter.MeasurePowerDbm(rfFreq) ;

        measuredError = measuredPout - tonePower;

//        SEARCHM.SearchNext      ( measuredPout );
        SEARCHM.SearchNext      ( measuredError );   
//        SEARCHM.SearchNext      ( cableLoss );   
    }
    
    RF.SetSource    (srcPin,               -100.   , rfFreq);
    pwrMeter.ClosePowerMeter();

    return results;
}
TMResultM   SweepPower      (FloatS  rfFreq)
{
    TMResultM results(TM_PASS); //TM_PASS, TM_FAIL, TM_NOTEST
//    PinM        srcPin              ("RfSource");
//    PinM        msrPin              ("RfMeasure");

//    PinM        srcPin              ("RfMeasure");
//    PinM        msrPin              ("RfSource");
    PinM        srcPin              ("Src_HP");
    PinM        msrPin              ("Meas_A");
 
    SITE        firstSite   = *(ActiveSites.Begin());

    StringS     waveName            ("PulsedCW1");
    StringS     setupName           ("CW");   
    StringS     srcSetupName        (setupName+srcPin.GetName());
    StringS     msrSetupName        (setupName+msrPin.GetName());
    
    FloatS      tonePower           (-0.0dBm);
    FloatS      msrRange            (tonePower + 5.0dB);
//    FloatS      rfFreq              (832.0MHz);
    FloatS      ifFreq              (150.0MHz);

    FloatS      rbw             =   1.0kHz;        
    UnsignedS   avgN            = 10; //0.0kHz 0.1kHz 0.3kHz 1.0kHz 3.0kHz 10.0kHz 30.0kHz 100.0kHz

    FloatM      measuredPout;
    FloatM      measuredError;

// CW setup 
    RF.DefineSetup  (setupName, srcPin, RF_SOURCE_CW);
    RF.DefineSetup  (setupName, msrPin, RF_MEASURE  );
    RF.ResolveSetup (setupName);
    RF.SelectSetup  (setupName);
    RF.SetTimeout   (0.1);   



    // set up NRPZ
    NhPowerMeter pwrMeter;
    pwrMeter.OpenPowerMeter();
    pwrMeter.Init();        
    std::cout<<pwrMeter.GetMeterIdString()<< std::endl; 
    //NhPowerMeter    powerMeter(PWR_MTR_NRPZ);   //"PWR_MTR_NRPZ" 
//    NhPowerMeter    powerMeter(1);   //"PWR_MTR_NRPZ" 
//    cout<< powerMeter.GetMeterIdString()<<endl;
//    powerMeter.OpenPowerMeter();
//    TIME.Wait(10ms);  
//    measuredPout [SITE_1] = powerMeter.MeasurePowerDbm(rfFreq); // first measure is junk

    FloatS  cableLoss   = GetCLF   (rfFreq);

    std::cout<<std::endl<<std::endl;
    std::cout<< "SRC powerSweep  freq_MHz  "<< rfFreq/1MHz  <<std::endl;

    // power sweep     
    SEARCHM.LinearSearchBegin       ( -80, 5 , 0.5 , 99.0 , 0.1, 1000 );
//    SEARCHM.LinearSearchBegin       ( -40, 5 , 0.5 , 99.0 , 0.1, 1000 );
    while (SEARCHM.searchNotDone){

        tonePower = SEARCHM.xForceValueMS[firstSite] ;

        RF.SetSource    (srcPin,               tonePower   , rfFreq);
        RF.SetMeasure   (msrPin, RF_SCALAR   , tonePower-0., rfFreq, rbw, avgN, RF_AVERAGE_UTP);      
        RF.Prepare();

        TIME.Wait(1ms);  
        RF.StartMeasure (msrPin);        
        RF.ReadPower    (msrPin, measuredPout, tonePower);
        measuredPout = measuredPout - cableLoss;
       
        // Power Meter Measurement uncomment below lines
//        measuredPout =  pwrMeter.MeasurePowerDbm() ;
//        measuredPout [SITE_1] = powerMeter.MeasurePowerDbm(rfFreq); 
//        measuredPout [SITE_2] = powerMeter.MeasurePowerDbm(rfFreq); 
        //measuredPout[SITE_2] = powerMeter.MeasurePowerDbm(rfFreq) + rfSplitterPathLoss[SITE_2] + 3.0; // due to 50% duty

        measuredError = measuredPout - tonePower;

//        SEARCHM.SearchNext      ( measuredPout );
        SEARCHM.SearchNext      ( measuredError );
             
    }

    RF.SetSource    (srcPin,               -100.   , rfFreq);
    pwrMeter.ClosePowerMeter();

    return results;
}
   
  
TMResultM   SweepPowerSS    (FloatS  rfFreq)
{
    TMResultM results(TM_PASS); //TM_PASS, TM_FAIL, TM_NOTEST
    PinM        srcPin              ("RfSource");
    PinM        msrPin              ("RfMeasure");

//    PinM        srcPin              ("RfMeasure");
//    PinM        msrPin              ("RfSource");

    // stepping stone src 
    SGS100A     sgs100a_1   ( "/ltx/testers/" + SYS.GetTesterName ( ) + "/rssgs100a_0_HostId", 5025, 7GHz, -120dBm);

    SITE        firstSite   = *(ActiveSites.Begin());

    StringS     waveName            ("PulsedCW1");
    StringS     setupName           ("CW");   
    StringS     srcSetupName        (setupName+srcPin.GetName());
    StringS     msrSetupName        (setupName+msrPin.GetName());
    
    FloatS      tonePower           (-0.0dBm);
    FloatS      msrRange            (tonePower + 5.0dB);
//    FloatS      rfFreq              (832.0MHz);
    FloatS      ifFreq              (150.0MHz);

    FloatS      rbw             =   1.0kHz;        
    UnsignedS   avgN            = 10; //0.0kHz 0.1kHz 0.3kHz 1.0kHz 3.0kHz 10.0kHz 30.0kHz 100.0kHz

    FloatM      measuredPout;
    FloatM      measuredError;

// CW setup 
    RF.DefineSetup  (setupName, srcPin, RF_SOURCE_CW);
    RF.DefineSetup  (setupName, msrPin, RF_MEASURE  );
    RF.ResolveSetup (setupName);
    RF.SelectSetup  (setupName);
    RF.SetTimeout   (0.1);   



    // set up NRPZ
    NhPowerMeter pwrMeter;
    pwrMeter.OpenPowerMeter();
    pwrMeter.Init();        
    std::cout<<pwrMeter.GetMeterIdString()<< std::endl; 
    //NhPowerMeter    powerMeter(PWR_MTR_NRPZ);   //"PWR_MTR_NRPZ" 
//    NhPowerMeter    powerMeter(1);   //"PWR_MTR_NRPZ" 
//    cout<< powerMeter.GetMeterIdString()<<endl;
//    powerMeter.OpenPowerMeter();
//    TIME.Wait(10ms);  
//    measuredPout [SITE_1] = powerMeter.MeasurePowerDbm(rfFreq); // first measure is junk

    FloatS  cableLoss   = GetCLF   (rfFreq);

    std::cout<<std::endl<<std::endl;
    std::cout<< "SRC powerSweep  freq_MHz  "<< rfFreq/1MHz  <<std::endl;

    // power sweep     
    SEARCHM.LinearSearchBegin       ( -80, 5 , 1 , 99.0 , 0.1, 1000 );
//    SEARCHM.LinearSearchBegin       ( -40, 5 , 0.5 , 99.0 , 0.1, 1000 );
    while (SEARCHM.searchNotDone){

        tonePower = SEARCHM.xForceValueMS[firstSite] ;

//        RF.SetSource    (srcPin,               tonePower   , rfFreq);
        sgs100a_1.Set   ( true , false , rfFreq ,  tonePower );  // CW with SS


        RF.SetMeasure   (msrPin, RF_SCALAR   , tonePower-0., rfFreq, rbw, avgN, RF_AVERAGE_UTP);      
        RF.Prepare();

        TIME.Wait(10ms);  
        RF.StartMeasure (msrPin);        
        RF.ReadPower    (msrPin, measuredPout, tonePower);
        measuredPout = measuredPout - cableLoss;
       
        // Power Meter Measurement uncomment below lines
//        measuredPout =  pwrMeter.MeasurePowerDbm() ;
//        measuredPout [SITE_1] = powerMeter.MeasurePowerDbm(rfFreq); 
//        measuredPout [SITE_2] = powerMeter.MeasurePowerDbm(rfFreq); 
        //measuredPout[SITE_2] = powerMeter.MeasurePowerDbm(rfFreq) + rfSplitterPathLoss[SITE_2] + 3.0; // due to 50% duty

        measuredError = measuredPout - tonePower;

        SEARCHM.SearchNext      ( measuredPout );
//        SEARCHM.SearchNext      ( measuredError );
             
    }

//    RF.SetSource    (srcPin,               -100.   , rfFreq);
    RF.SetSource    (srcPin,               -100.   , 1GHz);
    pwrMeter.ClosePowerMeter();

    return results;
}
   
  