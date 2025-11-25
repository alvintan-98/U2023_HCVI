//#include <Unison.h>
#include <UnisonDiag.h>
//#include <UnisonIncludeDiag.h>
//#include <UnisonBIFs.h>
#include <math.h>
#include "RF32.h"
//#include "StepBusIo.h"
#include <DiagCommonSupport.h>
#include "/vobs/testscape/AppsLib/MathUtilLib/mathConstants.h"
#include "dspMeasurementSV.h"
#include "dspFunctionsSV.h"
//#include "signalGeneration.h"
//#include "RavenGlobals.h"
#include "RavenRegisters.h"
#include "RavenGlobals.h"
#include "SpectrumAnalyzer.h"
#include <stdio.h>
//#include <raven_lo_mux_module.h>

#define GEN_SETTLING_TIME 0.1
#define ANALYZER_WAIT 1.5

using namespace std;
//using namespace UTL;
//using namespace RAVEN;


const unsigned short RF32_REG_MSB_ID            = 0x00;
const unsigned short RF32_REG_MSB_REV_EEPROM    = 0x01;
const unsigned short RF32_REG_MSB_RESET         = 0x09;
const unsigned short RF32_REG_MSB_TEST_1        = 0x20;
const unsigned short RF32_REG_MSB_DIG           = 0x30;
const unsigned short RF32_REG_MSB_DIG_MUX_IN    = 0x31;
const unsigned short RF32_REG_MSB_DIG_MUX_OUT   = 0x32;
const unsigned short RF32_REG_MSB_POWER_MONITOR = 0x33;
const unsigned short RF32_REG_MSB_DIG_GAIN      = 0x34;
const unsigned short RF32_REG_MSB_ADC           = 0x40;
const unsigned short RF32_REG_MSB_ADC_DATA      = 0x41;
const unsigned short RF32_REG_MSB_TEST_2        = 0x51;
const unsigned short RF32_REG_MSB_TEST_3        = 0x52;
const unsigned short RF32_REG_MSB_TEST_4        = 0x54;
const unsigned short RF32_REG_MSB_TEST_5        = 0x58;
const unsigned short RF32_REG_MSB_CLOCK_STATUS  = 0xD0;
const unsigned short RF32_REG_MSB_MOD_BROADCAST = 0xDF;

// module register address
const unsigned short RF32_REG_MOD_TEST      = 0x00;
const unsigned short RF32_REG_MOD_REV_RESET = 0x01;
const unsigned short RF32_REG_MOD_UFM_SETUP = 0x02;
const unsigned short RF32_REG_MOD_UFM_WRITE = 0x03;
const unsigned short RF32_REG_MOD_UFM_READ  = 0x04;
const unsigned short RF32_REG_MOD_ATTEN     = 0x05;
const unsigned short RF32_REG_MOD_DET_ENA   = 0x06;
const unsigned short RF32_REG_MOD_PWR_ENA   = 0x08;
const unsigned short RF32_REG_MOD_ADC_CONF  = 0x09;
const unsigned short RF32_REG_MOD_ADC_DATA  = 0x0A;
const unsigned short RF32_REG_MOD_IF_FILTER = 0x17;
const unsigned short RF32_REG_MOD_DP1       = 0x18;
const unsigned short RF32_REG_MOD_DP2       = 0x19;
const unsigned short RF32_REG_MOD_ANA_MUX   = 0x1A;

static const StringS data_path = "/RF_DATA/";



double dsptest_dual_raven(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq);
double dsptest_dual_raven_2(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq);
FloatS Power(int numPoints, FloatS1D inArray, double clkFreq, double chFreq);
void RelayControlRaven();
void RelayControlDragon();
void RelayControlMux();
FloatS AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,
          FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm);

FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin);



void MuxType()
{
    RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
    printf("\n");
}

void MuxRegisters()
{
    RFDIAG.WriteMuxRegister(4, 1, 0x00, 0x1234);
    int regs[] = {0x00, 0x01, 0x05, 0x06, 0x08, 0x10, 0x11, 0x18, 0x19};
    for (int i = 0 ; i < 9 ; i++)
        printf("M%02X=%04X\n", regs[i], (int)RFDIAG.ReadMuxRegister(4, 1, regs[i]));
    //RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
    //RFDIAG.WriteMuxRegister(2, 1, 0x00, 0x4321);
    //int mregs[] = {0x00, 0x05, 0x08, 0x10, 0x11};
    //for (int i = 0 ; i < 5 ; i++)
    //  printf("M%02X=%04X\n", mregs[i], (int)RFDIAG.ReadMuxRegister(2, 1, mregs[i]));
}

void PortRegisters()
{
    RFDIAG.WritePortRegister(4, 1, 0x00, 0x1234);
    int regs[] = {0x00, 0x01, 0x05, 0x06, 0x08, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    for (int i = 0 ; i < 15 ; i++)
        printf("P%02X=%04X\n", regs[i], (int)RFDIAG.ReadPortRegister(4, 1, regs[i]));
    //RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
    //RFDIAG.WriteMuxRegister(2, 1, 0x00, 0x4321);
    //int mregs[] = {0x00, 0x05, 0x08, 0x10, 0x11};
    //for (int i = 0 ; i < 5 ; i++)
    //  printf("M%02X=%04X\n", mregs[i], (int)RFDIAG.ReadMuxRegister(2, 1, mregs[i]));
    RFDIAG.ReadPortMonitor(4, 1, (UTL::RF_PORT_MONITOR)2);
}

void TestGenLevel(FloatS Freq, FloatS Level)
{

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFGeneratorS RFGeneratorID = RF_GENERATOR_1;
    FloatS1D    rfFreqLevel(2);
    rfFreqLevel[0]=Freq;
    rfFreqLevel[1]=Level;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    //int junk = system( "xmessage -b ok BRKPT" );
    TIME.Wait(000.1);

}

TMResultM P1dB_Test_Mux (PinM spins, PinM mpins, BoolS OperInteractive)

{

    UnsignedS Brick = 3;
    UnsignedS MuxModule = 1;
    UnsignedS MuxChannel = 0;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 1e9;
    FloatS LevStart = 3;
    FloatS LevStop = 13.9;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 20;
    BoolS UseAnalyzer = false;
    BoolS pwrmeter = true;
    StringS folder = "05292019_Mux";


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 1000;
    FloatS2D FreqAndLimits, FreqAndLimits1, FreqAndLimits1dB ;
    FloatS EstGain =0; //Check with Wei
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path


    FloatS1D    rfFreqLevel(2);

    FloatS      MonitorWait = 1.0e-3;
    int         AnalyzerAddr = 18;
    double      AnalyzerMaxLevel=0.0;

    double      lastAnalyzerMaxLevel=0.0;
    StringS     testChan, sourceChan;
    STISTATUS status;

    IntS   arraySize = 16;
    StringS       testName;

    FloatS expectedLevel;   // This would be the ideal linear level
    

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_A, 0.0);

    const char* PathName[4] = { "RF PORT 1",
                                "RF PORT 2",
                                "RF PORT 3",
                                "RF PORT 4",
                              };
    BoolS1D channel(4);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");

    for (int MuxPort = 0; MuxPort  < 4; ++MuxPort)

    {


        StringS Path = PathName[MuxPort];

        switch(MuxPort) {

        case 0 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_10";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_1, 0.0, false);
            channel[0]=true;
            channel[1]=false;
            channel[2]=false;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 1 :
            spins = "Slot229_RF_8";;
            mpins = "Slot229_RF_4";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_2, 0.0, false);
            channel[0]=false;
            channel[1]=true;
            channel[2]=false;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 2 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_6";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_3, 0.0, false);
            channel[0]=false;
            channel[1]=false;
            channel[2]=true;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 3 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_16";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_4, 0.0, false);
            channel[0]=false;
            channel[1]=false;
            channel[2]=false;
            channel[3]=true;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;

        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        //RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        //RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 10);
        //RFDIAG.SetPortSrcInputDSA(Brick, Module, RF_PORT_SRC_MODE_A, 0);

        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SelectSetup("MySetup");
        RF.SetSource (spins, LevStart , FreqStart);
        RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(1);

        FloatM power, simdata;
        FloatM msrPwr;


        STISTATUS status;
        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

        IntS StepNum = (LevStop-LevStart)/LevStep+1;
        IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

        //IntS m, n=0;


        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        FloatS1D rfFreqLevel(2);
        double AnalyzerMaxLevel;
        int AnalyzerAddr = 18;

        IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

        FloatS2D PowerSweep(PowerStepNum, 4);
        FloatS2D P1dB(FreqStepNum, 2);

        StringS1D PowerSweepHeader(4);
        StringS1D P1dBHeader(2);

        PowerSweepHeader[0]="Input Level (dBm)";
        PowerSweepHeader[1]="Output Level (dBm)";
        PowerSweepHeader[2]="Gain (dB)";
        PowerSweepHeader[3]="Generator Level (dBm)";

        P1dBHeader[0]="Frequency (GHz)";
        P1dBHeader[1]="P1dBOut (dBm)";

        IntS i=0; //frequency index
        IntS j=0; //power index
        IntS p=0;
        IntS jj=0;
        FloatS Level;
        FloatS InputLevel;
        FloatS FreqInName;
        FloatS Delta;
        FloatS Frequency;
        //FloatS CalFactor_cab1;
        //FloatS CalFactor_cab2;

        for(i=0; i<FreqStepNum; i=i+1)
        {
            Frequency = FreqStart + (i*FreqStep);
            /*//now locate the correct cal factor for both cable
            for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
            {
                if(Frequency == SrcInCableCal[jj][0])
                {   CalFactor_cab1 = SrcInCableCal[jj][2];
                    CalFactor_cab2 = SrcOutCableCal[jj][2];
                    jj=m;
                }

                else
                {
                    if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                    {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                        CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                        jj=m;
                    }
                }
            }*/
            //after getting the cal factor, start the measure

            j=0;   //this is the level index, it should be 0 before any level loop

            rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
            for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
            {
                rfFreqLevel[1]=Level;
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
                RF.SetSource (spins, Level , rfFreqLevel[0]);
                //  RF.SelectSetup("MySetup");
                RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
                RF.Prepare();
                TIME.Wait(25ms);
                if(UseAnalyzer)
                {
                    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                    TIME.Wait(1s);

                    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

                    if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                }

                else
                {
                    RF.StartMeasure(mpins);
                    RF.ReadPower(mpins, power, simdata);
                }
                msrPwr = power;

                //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

                FloatS tempGain, tempInput, tempOut;

                PowerSweep[j][0]=Level;
                //PowerSweep[j][1]=AnalyzerMaxLevel - SrcOutCableCal[i][2] + Pad;   //Calculate the output power at the module
                PowerSweep[j][1]= msrPwr[SITE_1];
                PowerSweep[j][2]=PowerSweep[j][1] - Level;   //Calculate the gain
                PowerSweep[j][3]=Level;   //Generator level

                tempOut = PowerSweep[j][2];
                tempInput = PowerSweep[j][0];

                //cout<<Level<<"   "<<PowerSweep[j][1]<<"   "<<PowerSweep[j][2]<<endl;

                FloatS Freq = rfFreqLevel[0]/1e9;
                MuxChannel = MuxPort +1;               
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Mux_PowerGain_"+Freq.GetText()+"GHz"+"_J1J2_Limits.txt");
                FreqAndLimits1 = ReadSVArray(folderPath +"../Limits/Mux_PowerGain_"+Freq.GetText()+"GHz"+"_J3J4_Limits.txt");
                FreqAndLimits1dB = ReadSVArray(folderPath +"../Limits/Mux_P1dB_Limits.txt");

                DatalogString = StringS(PathName[MuxPort]) + " Gain at " + Freq.GetText() + " GHz Input Power = " + tempInput + "dBm";
                
                if(MuxPort == 0 || MuxPort == 1)
                {
                    DLOG.Value(tempOut, FreqAndLimits[j][1], FreqAndLimits[j][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                }
                else
                { 
                    DLOG.Value(tempOut, FreqAndLimits1[j][1], FreqAndLimits1[j][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                }
                j=j+1;

            }

            FreqInName = rfFreqLevel[0]/1e9;

            date = DateTimeStamp();
            OutputFileName = ModuleSerialNum;

            WriteSVArray(PowerSweep, PowerSweepHeader, folderPath + "../../../../../../../../../RF_DATA/Mux_PowerSweep_"+OutputFileName+"_J"+MuxChannel.GetText()+"_"+FreqInName.GetText()+"GHz_"+".txt");
            //now find P1dB

            for(p=3; p<j-1; p=p+1)
            {
                Delta = (PowerSweep[p+1][1]-PowerSweep[p][1])/LevStep;

                if(Delta<0.7)
                {
                    FloatS P1dBc;
                    P1dB[i][0]=rfFreqLevel[0]/1e9;
                    P1dB[i][1]=PowerSweep[p+1][1];
                    //cout<<"P1dB= "<<P1dB[i][1]<<" dB"<<endl;
                    DatalogString1 = "P1dB Compression_" + FreqInName.GetText() + " GHz";
                    P1dBc = P1dB[i][1];
                    DLOG.Value(P1dBc, FreqAndLimits1dB[i][1], FreqAndLimits1dB[i][2], "dB", DatalogString1, UTL_VOID, Test_Failed, ++TNum);

                    p=j-1;
                }

            }

//     if(P1dB[i][1] == PowerSweep[j-1][1])
//     {cout<<"Warning! Might not have compressed"<<endl;}

        }

        date = DateTimeStamp();
        OutputFileName = ModuleSerialNum;

        StringS test = MuxChannel.GetText();

        WriteSVArray(P1dB, P1dBHeader, folderPath + "../../../../../../../../../RF_DATA/Mux_P1dB_J"+MuxChannel.GetText()+"_"+OutputFileName+".txt");


    }
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

//====================================



void diag()
{
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
}



void probeMux()
{
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD_15G);
    RFDIAG.ProbeTestModule();
    RFDIAG.ProbeTestModule();
    std::cout << "done probing" << std::endl;
    RFDIAG.WriteMuxRegister(3, 1, 0x00, 0x1234);
    int regs[] = {0x00, 0x01, 0x05, 0x06, 0x08, 0x10, 0x11, 0x18, 0x19};
    for (int i = 0 ; i < 9 ; i++)
        printf("P%02X=%04X\n", regs[i], (int)RFDIAG.ReadMuxRegister(3, 1, regs[i]));
}

void MuxMonitor(RFBrickS brick)
{
    //double value = RFDIAG.ReadMuxMonitor((int)brick, 1, RF_MUX_P5V_AMP_U37);
    //printf("U37 5V=%f\n", value);
}

void PortMonitor(RFBrickS brick)
{
    double value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_P2_75V);
    printf("2.75V=%f\n", value);
    value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_P5V);
    printf("5V=%f\n", value);
    value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_IF_AMP1_U88);
    printf("U88 7V=%f\n", value);
    value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_LO_AMP2_U99);
    printf("U99 5V=%f\n", value);
    value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_LO_AMP1_U91);
    printf("U91 7V=%f\n", value);
    value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_IF_AMP2_U89);
    printf("U89 5V=%f\n", value);
}

void CalibratePA_mux(UnsignedS brick)
{
    RFDIAG.CalibrateMuxPA(brick,1);
}


void SetMuxDigPot()
{
    RFDIAG.SetMuxDigPot(4,1,RF_PORT_DIG_POT_1_CH_1, 0x90);
}

//SetMuxSrcNoise(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& NoiseOn);
void MuxNoiseOn()
{
    RFDIAG.SetMuxInput(4, 1, RF_MUX_INPUT_A, 0.0);
    RFDIAG.SetMuxOutput(4, 1, RF_PORT_4, 0.0, false);
    RFDIAG.SetMuxSrcNoise(4, 1, true);


}
void MuxNoiseOff()
{
    RFDIAG.SetMuxInput(4, 2, RF_MUX_INPUT_A, 0.0);
    RFDIAG.SetMuxOutput(4, 2, RF_PORT_4, 0.0, false);
    RFDIAG.SetMuxSrcNoise(4, 2, false);


}

void SetPortDigPot()
{
    RFDIAG.SetPortDigPot(2,1,RF_PORT_DIG_POT_2_CH_1,0xBE);
}



void PortNoiseTest(IntS brick, IntS module, BoolS NoiseOn)

{   RFDIAG.SetPortSrcNoise(brick, module, NoiseOn, 1);

}

TMResultM Test_Mux_Aux (BoolS OperInteractive )

{

    UnsignedS Brick = 3;
    UnsignedS MuxModule = 1;
    UnsignedS MuxChannel = 0;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 1e9;
    FloatS LevStart = -10;
    FloatS LevStop = -10;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 20;
    BoolS UseAnalyzer = false;
    BoolS pwrmeter = true;
    StringS folder = "05292019_Mux";
    PinM  spins = "Slot229_RF_8";
    PinM mpins = "Slot229_RF_2";


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 4000;
    FloatS2D FreqAndLimits, FreqAndLimits1dB ;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    //FloatS1D    rfFreqLevel(2);

    FloatS      MonitorWait = 1.0e-3;
    int         AnalyzerAddr = 18;
    double      AnalyzerMaxLevel=0.0;

    double      lastAnalyzerMaxLevel=0.0;
    StringS     testChan, sourceChan;
    //STISTATUS status;

    IntS   arraySize = 16;
    StringS       testName;
    FloatS EstGain =0; //Check with Wei

    FloatS expectedLevel;   // This would be the ideal linear level

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_B, 0.0);

    const char* PathName[4] = { "RF PORT 1",
                                "RF PORT 2",
                                "RF PORT 3",
                                "RF PORT 4",
                              };


//   for (int MuxPort = 0; MuxPort  < 1; ++MuxPort)

//       {


    // StringS Path = PathName[MuxPort];

    //switch(MuxPort){
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");

    RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_1, 0.0, false);

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    //RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SelectSetup("MySetup");
    RF.SetSource (spins, LevStart , FreqStart);
    RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
    RF.Prepare();
    TIME.Wait(1);

    FloatM power, simdata;
    FloatM msrPwr;

    //break;
    //}

    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }


    STISTATUS status;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    IntS StepNum = (LevStop-LevStart)/LevStep+1;
    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

    //IntS m, n=0;


    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    FloatS1D rfFreqLevel(2);
    //double AnalyzerMaxLevel;
    //int AnalyzerAddr = 18;

    IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

    FloatS2D PowerSweep(5, 4);
    FloatS2D P1dB(FreqStepNum, 2);

    StringS1D PowerSweepHeader(4);
    StringS1D P1dBHeader(2);

    PowerSweepHeader[0]="Input Level (dBm)";
    PowerSweepHeader[1]="Output Level (dBm)";
    PowerSweepHeader[2]="Gain (dB)";
    PowerSweepHeader[3]="Generator Level (dBm)";

    P1dBHeader[0]="Frequency (GHz)";
    P1dBHeader[1]="P1dBOut (dBm)";

    IntS i=0; //frequency index
    IntS j=0; //power index
    IntS p=0;
    IntS jj=0;
    FloatS Level = -10;
    FloatS InputLevel;
    FloatS FreqInName;
    FloatS Delta;
    FloatS Frequency;
    FloatS CalFactor_cab1;
    FloatS CalFactor_cab2;
    
    
    FreqAndLimits = ReadSVArray(folderPath + "../Limits/Mux_Aux_J7_Limits.txt");

    for(i=0; i<FreqStepNum; i=i+1)
    {
        Frequency = FreqStart + (i*FreqStep);
        /*now locate the correct cal factor for both cable
        for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
        {
            if(Frequency == SrcInCableCal[jj][0])
            {   CalFactor_cab1 = SrcInCableCal[jj][2];
                CalFactor_cab2 = SrcOutCableCal[jj][2];
                jj=m;
            }

            else
            {
                if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                    CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                    jj=m;
                }
            }
        }*/
        //after getting the cal factor, start the measure

        rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
        //for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
        // {
        rfFreqLevel[1]=Level;
        RF.SetSource (spins, Level, Frequency);
        RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(25ms);
        //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

            TIME.Wait(1s);

            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else
        {
            RF.StartMeasure(mpins);
            RF.ReadPower(mpins, power, simdata);
        }

        msrPwr = power;

        //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

        FloatS tempGain, tempInput, tempOut;

        PowerSweep[i][0]=Level;
        //PowerSweep[i][1]=AnalyzerMaxLevel - SrcOutCableCal[i][2] + Pad;   //Calculate the output power at the module
        PowerSweep[i][1]= msrPwr[SITE_1];
        PowerSweep[i][2]=PowerSweep[i][1] - Level;   //Calculate the gain
        PowerSweep[i][3]=Level;   //Generator level

        tempOut = PowerSweep[i][2];
        tempInput = PowerSweep[i][0];

        //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

        //cout<<Level<<"   "<<PowerSweep[j][1]<<"   "<<PowerSweep[j][2]<<endl;

        FloatS Freq = rfFreqLevel[0]/1e9;
        //MuxChannel = MuxPort +1;

        DatalogString = " Gain at " + Freq.GetText() + " GHz Input Power = " + tempInput + "dBm";
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        //} //sweep level

        FreqInName = rfFreqLevel[0]/1e9;

    } //freq Sweep


    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum;

    WriteSVArray(PowerSweep, PowerSweepHeader, folderPath + "../../../../../../../../../RF_DATA/Mux_Aux_J7_"+OutputFileName+"_"+".txt");


//} //Sweep Port


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

TMResultM RavenMuxDetectorFrequency(BoolS OperInteractive )

{


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 5000;
    StringS folder = "05292019_Mux";

    IntS Brick = 3;
    IntS Module = 1;
    UnsignedS MuxModule = 1;
    FloatS Level = 7;
    FloatS FreqStart =10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep =  200e6;
    StringS SN = "11223344";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    PinM spins="Slot229_RF_8";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    DLOG.Text("Connect  J1--> P10\n");
    DLOG.Text("         J2--> P4\n");
    DLOG.Text("         J3--> P6\n");
    DLOG.Text("         J4--> P16\n");
    DLOG.Text("         J5--> P14\n");
    DLOG.Text("         J6--> P8\n");
    //DLOG.Text("Connect 50 Ohm termination to J7\n");
    //cout<<"Please kindly connect the RF generator to the spectrum analyzer through the cable and follow the instruction. Remember, always use the torque wrench!"<<endl;

    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_B, 0.0);


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    FloatS1D rfFreqLevel(2);
    //setting the src generator
    rfFreqLevel[0]=FreqStart;
    rfFreqLevel[1]=Level;

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level, FreqStart);
    RF.Prepare();

    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/20171120/Raven_SrcIn_Cal.txt");
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");
    
    FreqAndLimits = ReadSVArray(folderPath + "../Limits/MUX_Detector_FrequencySweep_Limits.txt");

    //IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    IntS StepNum=(FreqStop-FreqStart)/FreqStep+1;
    IntS i=0;
    IntS jj=0;
    //FloatS CalFactor_cab1;
    FloatS Frequency;
    FloatS GenLevel;

    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="Input Frequency (dBm)";
    Header[1]="Generator Level (dBm)";
    Header[2]="Detector Reading (V)";



    for(i=0; i<StepNum; i=i+1)
    {   Frequency= FreqStart+i*FreqStep;

        GenLevel=Level;

        rfFreqLevel[0]=Frequency;
        rfFreqLevel[1]=GenLevel;

        RF.SetSource (spins, Level, Frequency);
        data[i][0]=Frequency;
        data[i][1]=GenLevel;

        TIME.Wait(200ms);

        data[i][2]=RFDIAG.ReadMuxMonitor(Brick, Module, RF_MUX_DETECTOR_2);

        FloatS tempOut = data[i][2];

        //cout<<"RF_MUX_DETECTOR_2 = "<<data[i][2]<<" dBm"<<endl;

        DatalogString = Frequency.GetText() + " GHz Input Power = " + GenLevel + "dBm";
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

    } //Freq Sweep
    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum;

    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/MUX_Detector_FrequencySweep_"+OutputFileName+"_.txt");


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

//=================================================================================


TMResultM RavenMuxDetectorLevel(BoolS OperInteractive )

{
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 6000;

    IntS Brick = 3;
    IntS Module = 1;
    UnsignedS MuxModule = 1;
    FloatS Frequency = 11e9;
    FloatS LevStart = 0;
    FloatS LevStop = 15;
    FloatS LevStep = 1;
    StringS SN = "44332211";
    StringS folder = "05292019_Mux";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    PinM spins="Slot229_RF_8";
    FloatS FreqStart = 12e9;

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    DLOG.Text("Connect  J1--> P10\n");
    DLOG.Text("         J2--> P4\n");
    DLOG.Text("         J3--> P6\n");
    DLOG.Text("         J4--> P16\n");
    DLOG.Text("         J5--> P14\n");
    DLOG.Text("         J6--> P8\n");

    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_B, 0.0);

    //cout<<"Please kindly connect the RF generator to the spectrum analyzer through the cable and follow the instruction. Remember, always use the torque wrench!"<<endl;

    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    FloatS1D rfFreqLevel(2);
    FloatS Level = LevStart;
    //setting the src generator
    rfFreqLevel[0]=FreqStart;
    rfFreqLevel[1]=Level;

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, LevStart, FreqStart);
    RF.Prepare();

    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/20171120/Raven_SrcIn_Cal.txt");
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    
    FreqAndLimits = ReadSVArray(folderPath + "../Limits/MUX_Detector_LevelSweep_Limits.txt");


    //IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    IntS StepNum=(LevStop-LevStart)/LevStep+1;
    IntS i=0;
    IntS jj=0;
    //FloatS CalFactor_cab1;

    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="Input Level (dBm)";
    Header[1]="Generator Level (dBm)";
    Header[2]="Detector Reading (V)";

    /*now locate the correct cal factor for both cable
    for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
    {
        if(Frequency == SrcInCableCal[jj][0])
        {   CalFactor_cab1 = SrcInCableCal[jj][2];
            // CalFactor_cab2 = SrcOutCableCal[jj][2];
            jj=m;
        }

        else
        {
            if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
            {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                //CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                jj=m;
            }
        }
    }*/

    for(i=0; i<StepNum; i=i+1)
    {

        Level=LevStart+i*LevStep;

        rfFreqLevel[0]=FreqStart;
        rfFreqLevel[1]=Level;

        RF.SetSource (spins, Level, Frequency);

        data[i][0]=rfFreqLevel[1];
        data[i][1]=rfFreqLevel[1];

        TIME.Wait(200ms);

        data[i][2]=RFDIAG.ReadMuxMonitor(Brick, Module, RF_MUX_DETECTOR_2);

        //cout<<"RF_MUX_DETECTOR_2 = "<<data[i][2]<<" dBm"<<endl;

        FloatS tempOut = data[i][2];

        DatalogString = Frequency.GetText() + " GHz Input Power = " + rfFreqLevel + "dBm";
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

    }

    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum  ;

    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/MUX_Detector_LevelSweep_"+OutputFileName+"_.txt");


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}
//==================================================================================
TMResultM RavenMuxDSA(PinM spins, PinM mpins, BoolS OperInteractive)

{
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 7000;

    IntS Brick = 3;
    IntS Module = 1;
    UnsignedS MuxModule = 1;
    FloatS Freq = 12e9;
    FloatS Level = 0;
    FloatS DSAstart = 0;
    FloatS DSAstop = 31.5;
    FloatS DSAstep = 0.5;
    FloatS AnaRefLev =  10;
    StringS SN = "55667788";
    BoolS UseAnalyzer =  false;

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;
    StringS folder = "05292019_Mux";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS date;
    StringS OutputFileName;
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");
    
    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;

    BoolS1D channel(4);

    //RFDIAG.SetMuxInput(Brick, Module, RF_MUX_INPUT_A, 0.0);
    //RFDIAG.SetMuxOutput(Brick, Module, 1, 0.0, true); //set the output to ch1

    channel[0]=true;
    channel[1]=false;
    channel[2]=false;
    channel[3]=false;

    RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
    spins = "Slot229_RF_8";
    mpins = "Slot229_RF_10";

    IntS StepNum=(DSAstop-DSAstart)/DSAstep+1;

    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="DSA Setting (dB)";
    Header[1]="Measured level (dBm)";
    Header[2]="Measured Step (dB)";


    FloatS1D rfFreqLevel(2);
    double AnalyzerMaxLevel;
    FloatM power;
    FloatM powersim;
    int AnalyzerAddr = 18;
    IntS i=0;

    //setting the src generator
    rfFreqLevel[0]=Freq;
    rfFreqLevel[1]=Level;

    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);


    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level , Freq);
    RF.SelectSetup("MySetup");
    RF.SetMeasure (mpins, RF_SCALAR, Level, Freq, 5000, 1, RF_AVERAGE_UTP);
    RF.Prepare();

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

    FloatS DSASetting;
    if(UseAnalyzer)
    {
        status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

        status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
        if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

    }
    for (i=0; i<StepNum; i=i+1)

    {
        DSASetting = DSAstart+i*DSAstep;
        RFDIAG.SetMuxInput(Brick, Module, RF_MUX_INPUT_A, DSASetting);
        TIME.Wait(0.5);

        if(UseAnalyzer)
        {
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);
            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }
        else
        {   RF.StartMeasure(mpins);
            RF.ReadPower(mpins, power, powersim);
            AnalyzerMaxLevel=power[SITE_1];
        }

        data[i][0]=DSASetting;
        data[i][1]=AnalyzerMaxLevel;

        //cout<<"DSA Level = "<<data[i][1]<<" dBm"<<endl;

        if(i==0)
        {
            data[i][2]=-DSAstep;
        }
        else
        {
            data[i][2]=data[i][1]-data[i-1][1];
        }

        FloatS tempOut = data[i][2];

        DatalogString = " DSA Settings = " + DSASetting + "dBm";
        DLOG.Value(tempOut, -0.75, -0.325, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

    }

    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum ;
    
    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/MUX_DSA_"+OutputFileName+"_.txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

//=================================================================================

TMResultM RavenPortDiag(IntS Brick)
{
    TMResultS testResult      = TM_PASS;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "fail";
    BoolS			UserQuit        = false;
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            =0;


    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFDIAG.ProbeTestModule();
    RFDIAG.ProbeTestModule();
    //std::cout << "done probing" << std::endl;


    UnsignedM readData = 0x9999;
    //readData = RFDIAG.....read CPLD version
    //DlogTestName = "CPLD revision REVISION" ;
    //DLOG.Value(readData, 8452 , 8455, " ", DlogTestName, bin, Test_Failed,++TNum);

    DlogTestName = "RAVEN REGISTER TEST" ;

    RFDIAG.WritePortRegister(Brick, 1, 0x00, 0xaaaa);
    readData = RFDIAG.ReadPortRegister(Brick, 1, 0x00);
    DLOG.Value(readData, 0xaaaa , 0xaaaa, " ", DlogTestName, UTL_VOID, Test_Failed,++TNum);

    RFDIAG.WritePortRegister(Brick, 1, 0x00, 0x5555);
    readData = RFDIAG.ReadPortRegister(Brick, 1, 0x00);
    DLOG.Value(readData, 0x5555 , 0x5555, " ", DlogTestName, UTL_VOID, Test_Failed,++TNum);

    RFDIAG.WritePortRegister(Brick, 1, 0x00, 0x0000);
    readData = RFDIAG.ReadPortRegister(Brick, 1, 0x00);
    DLOG.Value(readData, 0x0000 , 0x0000, " ", DlogTestName, UTL_VOID, Test_Failed,++TNum);

    RFDIAG.WritePortRegister(Brick, 1, 0x00, 0x1111);
    readData = RFDIAG.ReadPortRegister(Brick, 1, 0x00);
    DLOG.Value(readData, 0x1111 , 0x1111, " ", DlogTestName, UTL_VOID, Test_Failed,++TNum);


    //printf("P%02X=%04X\n", 0x00, (int)RFDIAG.ReadPortRegister(Brick, 1, 0x00));

    //RFDIAG.WritePortRegister(Brick, 1, 0x00, 0x1234);
    //int regs[] = {0x00, 0x01, 0x05, 0x06, 0x08, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    //printf("\n");
    //printf("\n");
    //for (int i = 0 ; i < 15 ; i++)
    //    printf("P%02X=%04X\n", regs[i], (int)RFDIAG.ReadPortRegister(Brick, 1, regs[i]));

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

/*********************************/

void CalibratePA_port(IntS Brick)
{
    RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    
    DLOG.Text("Make sure the fixture is disengaged");
    DLOG.Text("when Calibrating the PA\n");
    DLOG.Text("\n");
    
    
    RFDIAG.CalibratePA(Brick, 1);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
}

/*************************************/


void RavenPortMsrPath(UnsignedS Brick, UnsignedS Module, IntS mode, IntS port,  FloatS SrcInDSA, FloatS DUTDSA, FloatS VecDSA, BoolS Gain1, BoolS Gain2, FloatS IFDSA)

// The measurement congiguration depends upon the cal files.

{   cout<<"Please kindly make sure that the physical connections are correct and then follow the instruction"<<endl;


    STISTATUS status;
    StringS filename_mode;

    RFDIAG.WritePortRegister(4, 1, 0x13, 0x20);

    if (mode == 1)
    {   //RFDIAG.SetPortRcv(Brick, 1, 1, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_LP_45MHZ);
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
        //RFDIAG.SetPortRcv(Brick, Module, port);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
        filename_mode= "Incident";

    }

    if (mode == 2)
    {   //RFDIAG.SetPortRcv(Brick, 1, 1, RF_PORT_RCV_MODE_REFLECTED_SRC, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_LP_45MHZ);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_REFLECTED_SRC, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
        filename_mode= "Reflected";
    }

    if (mode == 3)
    {   //RFDIAG.SetPortRcv(Brick, 1, 1, RF_PORT_RCV_MODE_REFLECTED_TERM, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_LP_45MHZ);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_REFLECTED_TERM, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
        filename_mode= "Reflected_DUT";

    }

    if (mode == 4)
    {   //RFDIAG.SetPortRcv(Brick, 1, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_LP_45MHZ);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_SCALAR, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
        //RFDIAG.SetPortRcv(Brick, 1, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_HP_180MHZ);
        filename_mode= "Scalar";

    }

    if (mode == 0)
    {   cout<<"Ignore Modules"<<endl;
        filename_mode= "EvalTest";

    }

}

/*******************************************************************/

TMResultM RavenP1dB(PinM spins, PinM mpins, BoolS OperInteractive)

{
    RF.Initialize();
    IntS Brick = 3;
    IntS Module =  1;
    IntS MuxChannel = 1;
    IntS port = 1;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 1e9;
    FloatS LevStart = -10;
    FloatS LevStop = 13.9;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 30;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 2000;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    BoolS1D channels(4, false);
    channels[MuxChannel-1]=true;


    STISTATUS status;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    IntS StepNum = (LevStop-LevStart)/LevStep+1;
    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

    //IntS m, n=0;


    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    FloatS1D rfFreqLevel(2);
    double AnalyzerMaxLevel;
    int AnalyzerAddr = 18;

    IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

    FloatS2D PowerSweep(PowerStepNum, 4);
    FloatS2D P1dB(FreqStepNum, 2);

    StringS1D PowerSweepHeader(4);
    StringS1D P1dBHeader(2);

    PowerSweepHeader[0]="Input Level (dBm)";
    PowerSweepHeader[1]="Output Level (dBm)";
    PowerSweepHeader[2]="Gain (dB)";
    PowerSweepHeader[3]="Generator Level (dBm)";

    P1dBHeader[0]="Frequency (GHz)";
    P1dBHeader[1]="P1dBOut (dBm)";

    IntS i=0; //frequency index
    IntS j=0; //power index
    IntS p=0;
    IntS jj=0;
    FloatS Level;
    FloatS InputLevel;
    FloatS FreqInName;
    FloatS Delta;
    FloatS Frequency;
    FloatS Freq;
    FloatS CalFactor_cab1;
    FloatS CalFactor_cab2;
    IntS pNumber;
    FloatS2D FreqAndLimits, FreqAndLimits1 ;
    FloatS EstGain =0; //Check with Wei

    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
            //DLOG.Text("Connect  J1--> P14\n");
            //DLOG.Text("         J3--> P2\n");
            DLOG.Text(" \n");
            spins = "Slot229_RF_2";
            mpins = "Slot229_RF_14";
            break;
        case 2 :
            //DLOG.Text("Connect  J1--> P14\n");
            //DLOG.Text("         J3--> P2\n");
            DLOG.Text(" \n");
            spins = "Slot229_RF_2";
            mpins = "Slot229_RF_12";
            break;
        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 10);
        //RFDIAG.SetPortSrcInputDSA(Brick, Module, RF_PORT_SRC_MODE_A, 0);

        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SelectSetup("MySetup");
        RF.SetSource (spins, LevStart , FreqStart);
        RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(1);

        FloatM power, simdata;
        FloatM msrPwr;

        for(i=0; i<FreqStepNum; i=i+1)
        {
            Frequency = FreqStart+i*FreqStep;
            Freq = Frequency/1e9;
            //StringS test = "/u/rmzaouak/RavenData/Limits/Port_PowerGain_"+Frequency.GetText()+"GHz"+"_Limits.txt";
            FreqAndLimits = ReadSVArray(folderPath +"../"+ "/Limits/Port_PowerGain_"+Freq.GetText()+"GHz"+"_Limits.txt");
            FreqAndLimits1 = ReadSVArray(folderPath +"../"+ "/Limits/Port_P1dB_Limits.txt");

            /*now locate the correct cal factor for both cable
            for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
            {
                if(Frequency == SrcInCableCal[jj][0])
                {   CalFactor_cab1 = SrcInCableCal[jj][2];
                    CalFactor_cab2 = SrcOutCableCal[jj][2];
                    jj=m;
                }

                else
                {
                    if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                    {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                        CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                        jj=m;
                    }
                }
            }*/

            j=0;   //this is the level index, it should be 0 before any level loop
            rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
            for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
            {

                rfFreqLevel[1]=Level;

                // RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
                // RF.DefineSetup("MySetup", mpins, RF_MEASURE);
                //  RF.ResolveSetup("MySetup");
                //  RF.SetPathMode (spins, RF_PATH_NORMAL);
                RF.SetSource (spins, Level , rfFreqLevel[0]);
                //  RF.SelectSetup("MySetup");
                RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
                RF.Prepare();
                TIME.Wait(25ms);
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

                if(UseAnalyzer)
                {
                    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);


                    TIME.Wait(0.5s);

                    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

                    if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                }
                else
                {
                    RF.StartMeasure(mpins);
                    RF.ReadPower(mpins, power, simdata);
                }
                msrPwr = power+10;
                //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

                PowerSweep[j][0]=Level;
                //PowerSweep[j][1]=AnalyzerMaxLevel-SrcOutCableCal[i][2]+Pad;   //Calculate the output power at the module
                PowerSweep[j][1]= msrPwr[SITE_1];
                PowerSweep[j][2]=PowerSweep[j][1]-Level;   //Calculate the gain
                PowerSweep[i][3]=Level;   //Src level

                FloatS tempOut = PowerSweep[j][2];
                date = DateTimeStamp();
                DatalogString = "Raven P1dB Port " + pNumber + " Frequency = " + Freq.GetText() + "GHz  " + "Level = " + Level.GetText() + "dB" ;

                DLOG.Value(tempOut, FreqAndLimits[j][1], FreqAndLimits[j][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                //DLOG.Value(tempOut, 0, 10, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

                //cout<<Level<<"   "<<PowerSweep[j][1]<<"   "<<PowerSweep[j][2]<<endl;
                j=j+1;

            }

            FreqInName = rfFreqLevel[0]/1e9;

            WriteSVArray(PowerSweep, PowerSweepHeader, folderPath + "../../../../../../../../../RF_DATA/PowerSweep_"+ModuleSerialNum+"_"+"P_"+pNumber+"_"+FreqInName.GetText()+"_"+".txt");

            //now find P1dB

            for(p=3; p<j-1; p=p+1)
            {
                Delta = (PowerSweep[p+1][1]-PowerSweep[p][1])/LevStep;

                if(Delta<0.7)
                {
                    FloatS P1dBc;
                    P1dB[i][0]=rfFreqLevel[0]/1e9;
                    P1dB[i][1]=PowerSweep[p+1][1];
                    P1dBc = P1dB[i][1];
                    DatalogString1 = "P1dB Compression at " + FreqInName.GetText() + " GHz";
                    DLOG.Value(P1dBc, FreqAndLimits1[0][1], FreqAndLimits1[0][2], "dB", DatalogString1, UTL_VOID, Test_Failed, ++TNum);
                    //DLOG.Value(P1dBc, 10, 20, "dB", DatalogString1, UTL_VOID, Test_Failed, ++TNum);
                    //cout<<"P1dB= "<<P1dB[i][1]<<" dB"<<endl;
                    p=j-1;
                }

            }

            if(P1dB[i][1] == PowerSweep[j-1][1])
            {
                cout<<"Warning! Might not have compressed"<<endl;
            }

        } //Freq Loop

        WriteSVArray(P1dB, P1dBHeader, folderPath + "../../../../../../../../../RF_DATA/P1dB_"+ModuleSerialNum+"_P"+pNumber+"_"+".txt");

    }


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}

//==================================================================================/

void RacvhidLoop(PinM spins, PinM mpins)
{
    RFDIAG.SetPortSrcInput(3, 1, RF_PORT_SRC_MODE_A, 0.0, false);
    printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));
    RFDIAG.SetPortSrcOutput(3, 1, 1, 0.0);
    // RFDIAG.ReadPortRegister(3, 1, 0x05);
    printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));
    //RFDIAG.WritePortRegister(3, 1, 0x05, 0x400);
    //printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));


    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    //   RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SelectSetup("MySetup");

    printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));

    RF.SetSource (spins, -15 , 12e9);

    printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));

    RFDIAG.SetPortSrcInput(3, 1, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(3, 1, 1, 0.0);

    printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));

    //printf("P%02X=%04X\n", 0x05, (int)RFDIAG.ReadPortRegister(3, 1, 0x05));

    //RFDIAG.WritePortRegister(3, 1, 0x05, 0x400);
    RF.SetMeasure (mpins, RF_SCALAR, -15, 12e9, 5000, 64, RF_AVERAGE_UTP);

    // RF.SetMeasureUser(mpins, RF_INCIDENT, testLevel, tFreq, 40e6, RF_FILTER_LOW_PASS, 100e6) ;
    RF.Prepare();
    TIME.Wait(1);

    RF.StartMeasure(mpins);

    FloatM power;
    FloatM powersim;
    RF.ReadPower(mpins, power, powersim);

    FloatS POWER;
    POWER=power[SITE_1];

    //RFDIAG.WritePortRegister(3, 1, 0x05, 0x400);
    std::cout<<POWER<<std::endl;
    cout<<"Rachid, look at this!!!"<<endl;




}





//================================================================================

TMResultM RavenPortConversionGain(PinM spins, PinM lopins, BoolS OperInteractive)

// The measurement congiguration depends upon the cal files.

{
    RF.Initialize();
    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS mode = 4;
    IntS port = 1;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 100e6;
    FloatS RFLevel = -50;
    FloatS IF_Frequency = 1.101e6;
    FloatS LOPwr = 2;
    FloatS InputPad = 0;
    FloatS AnaRefLev = 20;
    FloatS SrcInDSA =  0;
    FloatS DUTDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    FloatS IFDSA = 0;
    StringS folder = "05292019_Port";
    BoolS HighSideLO = true;
    BoolS UseAnalyzer = false;
    

    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 4000;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    STISTATUS status;
    StringS filename_mode;
    IntS pNumber;
    FloatS2D FreqAndLimits;
    FloatM HighLimit, LowLimit;
    lopins = "Slot228_RF_7";

    //  RFDIAG.WritePortRegister(4, 1, 0x13, 0x20);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");

    for(mode = 1; mode < 6; mode = mode + 1)
    {

        for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

        {

            port = pNumber;


            if (mode == 1)
            {

                Gain1 = false;
                Gain2 = true;
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Incident_Conversion_Limits.txt");
                RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
                RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
                RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
                filename_mode= "Incident";
                spins = "Slot229_RF_2";
                              
                PinM mpin = "Slot229_RF_14";
                IntS Brick2=RFDIAG.GetBrick(mpin);
                IntS Module2=RFDIAG.GetPortModule(mpin);
                IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
                RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

                mpin = "Slot229_RF_12";
                IntS Brick3=RFDIAG.GetBrick(mpin);
                IntS Module3=RFDIAG.GetPortModule(mpin);
                IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
                RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

                //HighLimit = 35;
                //LowLimit = 25;
            }

            if (mode == 2)
            {

                Gain1 = false;
                Gain2 = true;
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Reflected_Conversion_Limits.txt");
                RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_REFLECTED_SRC, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
                RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
                RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
                filename_mode= "Reflected";
                spins = "Slot229_RF_2";
                
                PinM mpin = "Slot229_RF_14";
                IntS Brick2=RFDIAG.GetBrick(mpin);
                IntS Module2=RFDIAG.GetPortModule(mpin);
                IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
                RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

                mpin = "Slot229_RF_12";
                IntS Brick3=RFDIAG.GetBrick(mpin);
                IntS Module3=RFDIAG.GetPortModule(mpin);
                IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
                RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

                //HighLimit = 25;
                //LowLimit = UTL_VOID;
            }

            if (mode == 3)
            {
                if (pNumber == 1)
                {

                    spins = "Slot229_RF_14";

                }
                if (pNumber == 2)
                {

                    spins = "Slot229_RF_12";
                }
                Gain1 = false;
                Gain2 = false;
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Reflected_DUT_Conversion_Limits.txt");
                RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_REFLECTED_TERM, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
                filename_mode= "Reflected_DUT";
                //HighLimit = 5;
                //LowLimit = -5;

            }

            if (mode == 4)
            {
                if (pNumber == 1)
                {

                    spins = "Slot229_RF_14";
                }
                if (pNumber == 2)
                {

                    spins = "Slot229_RF_12";
                }
                Gain1 = false;
                Gain2 = false;
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Scalar_AmpOff_Conversion_Limits.txt");
                RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_SCALAR, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
                filename_mode= "Scalar";
                //HighLimit = 17;
                //LowLimit = 7;

            }

            if (mode == 5)
            {
                if (pNumber == 1)
                {

                    spins = "Slot229_RF_14";
                }
                if (pNumber == 2)
                {

                    spins = "Slot229_RF_12";
                }
                Gain1 = true;
                Gain2 = false;
                FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Scalar_AmpOn_Conversion_Limits.txt");
                RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_SCALAR, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
                filename_mode= "Scalar_AmpOn";
                //HighLimit = 35;
                //LowLimit = 25;

            }

            if(OperInteractive) {
                std::string message;
                IntS Result = PromptUserForOk(message);
                if(!Result) {
                    DLOG.Text("Program Quit by Operator\n");
                    testResult= TM_NOTEST;
                    return testResult;
                }
            }

            StringS gain1name;
            StringS gain2name;

            if(Gain1)
            {
                gain1name="Gain1ON";
            }
            else
            {
                gain1name="Gain1OFF";
            }

            if(Gain2)
            {
                gain2name="Gain2ON";
            }
            else
            {
                gain2name="Gain2OFF";
            }


            //set module support path:
            RFDIAG.SetIFMatrix(4, 1,1, true, 1);

            FloatS2D RFSrc;
            FloatS2D LOSrc;
            //RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
            //RFSrc=ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_Pax/Limits//Raven_SrcIn_Cal.txt");


            int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
            IntS i=0, j=0, m=0, n=0, q=0, power_step=0;

            m=RFSrc.GetSize(2);      //Define the loop steps
            //TODO:
            m = FreqStepNum;
            n=RFSrc.GetSize(1);
            FloatS1D rfFreqLevel(2);
            FloatS1D loFreqLevel(2);
            //  FloatS IF_Freq;
            double AnalyzerMaxLevel;
            rfFreqLevel[0]=10.7e9;
            rfFreqLevel[1]=-50;
            RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
            RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
            RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

            FloatS2D ConvGain(m, 7, 0.0);    //This the data array
            //define the data structure of the final LO calibration and conversion gain
            StringS1D Header(7);
            Header[0]="Frequency";
            Header[1]="ConvGain";
            Header[2]="IFLevel";
            Header[3]="Noiminal LO Input to Mux";
            Header[4]="LO Monitor";
            Header[5]="LO Frequency";
            Header[6]="Doubler Current (A)";

            // define the data structure of the power sweep at different frequency
            StringS1D PowerSweepHeader(4);
            PowerSweepHeader[0]="LO_Nominal_Power";
            PowerSweepHeader[1]="LO_Monitor";
            PowerSweepHeader[2]="ConvGain";
            PowerSweepHeader[3]="IF_Level";

            FloatS delta;
            FloatS LOMonitor;
            FloatS MonitorWait = 1e-3;
            FloatS DoublerCurrent;
            FloatS frequency_in_name;

            PinML dspPin;
            //dspPin = "Slot12_DIG_1";
            dspPin = "Slot11_DIG_1";
            FloatS tFreq = rfFreqLevel[0];
            FloatS SrcLev =RFLevel; //-RFSrc[i][2];
            loFreqLevel[1]= LOPwr;

            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
            RF.ResolveSetup("MySetup_D");
            RF.SelectSetup("MySetup_D");
            RF.SetSource (lopins, LOPwr , 1e9);
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
            
            RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
            RF.ResolveSetup("MySetup_R");
            RF.SelectSetup("MySetup_R");
            RF.SetSource (spins, SrcLev , tFreq);

            RF.Prepare();

            //int junk = system( "xmessage -b ok BRKPT" );

            for (i=0; i<FreqStepNum; i=i+1)    //This is the frequency loop

            {   tFreq = FreqStart+i*FreqStep;
                loFreqLevel[0]= (tFreq+IF_Frequency)/2;
                FloatS loFreq = loFreqLevel[0];

                RF.SelectSetup("MySetup_R");
                RF.SetSource (spins, SrcLev , tFreq);   //Set src

                //RF.SelectSetup("MySetup_D");
                //loFreqLevel[0] = 6e9;
                //RF.SetSource (lopins, LOPwr , loFreqLevel[0]);   //Set LO

                RF.Prepare();
                //loFreqLevel[0]= (tFreq+IF_Frequency)/2;

                //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                RF.SelectSetup("MySetup_D");
                RF.SetSource (lopins, LOPwr, loFreq);
                //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
                //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);


                // loFreqLevel[1] = LOPwr;

                ConvGain[i][0]=tFreq;   //Write the RF freuqnecy into the data array
                ConvGain[i][5]=loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

                //Configure the RF src generator
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
                // TIME.Wait(GEN_SETTLING_TIME);

                //Configure the LO generator
                //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
                //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
                //TIME.Wait(GEN_SETTLING_TIME);



                if(UseAnalyzer)
                {
                    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                    TIME.Wait(500ms);

                    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

                    if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                }

                else     //during a regular production process, this should be used.
                {
                    AnalyzerMaxLevel = dsptest_dual_raven_2(dspPin, 102.4e6, 1, false, IF_Frequency);
                    //int junk = system( "xmessage -b ok BRKPT" );

                }

                LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
                DoublerCurrent = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_LO, MonitorWait);

                ConvGain[i][1] = AnalyzerMaxLevel - RFLevel;  //+InputPad;   //conv gain
                ConvGain[i][2] = AnalyzerMaxLevel;  // IF level
                ConvGain[i][3] = LOPwr;  //Nominal LO Pwr
                ConvGain[i][4] = LOMonitor;           //Minoter inside the Port module Lo side
                ConvGain[i][6] = DoublerCurrent;

                FloatS tempOut;
                tempOut = ConvGain[i][1];
                DatalogString = filename_mode + " Port Conversion Gain Port " + port.GetText() +" "+" RF Level= "+ SrcLev.GetText()+" dBm"+" Frequency= "+(tFreq/1e9).GetText() + "GHz" ; 
                //TODO:
                if (mode == 2)
                {
                    HighLimit = 31;
                    LowLimit = UTL_VOID;
                    DLOG.Value(tempOut, LowLimit, HighLimit, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                }
                else {
                    DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                }
                //DLOG.Value(tempOut, -20, 20, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                //DLOG.Value(tempOut, LowLimit, HighLimit, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                //cout<<"RF_Freq="<<rfFreqLevel[0]<<"  Hz"<<"  IF_Lev="<<AnalyzerMaxLevel<<"dBm    ConvGain="<<ConvGain[i][1]<<"dB"<<endl;

            }   //Freq  Loop
            date = DateTimeStamp();
            WriteSVArray(ConvGain, Header, folderPath + "../../../../../../../../../RF_DATA/ConvGain_"+filename_mode+"Port_"+port.GetText()+"_"+gain1name+"_"+gain2name+"_"+ModuleSerialNum+"_"+".txt");

        } //Port loop

    }//Mode loop


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}



/******************************************************/

TMResultM RavenPortSrcInDetFreqSweep(BoolS OperInteractive)

{   RF.Initialize();   
    PinM spins="Slot229_RF_2";
    IntS Brick= 3;
    IntS Module = 1;
    FloatS Level =10;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 200e6;
    StringS folder = "05292019_Port";

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 5000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //cout<<"Please connect the generator to J3. Type ok and hit enter to proceed!"<<endl;

    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");

    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_SrcInDetFreqSweep_Limits.txt");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    FloatS1D rfFreqLevel(2);
    //setting the src generator
    rfFreqLevel[0]=FreqStart;
    rfFreqLevel[1]=Level;

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level, FreqStart);
    RF.Prepare();

    // FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_SrcInDetFreqSweep_Limits.txt");
    // IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    IntS StepNum=(FreqStop-FreqStart)/FreqStep+1;
    IntS i=0;
    IntS jj=0;
    FloatS CalFactor_cab1;
    FloatS Frequency;
    FloatS GenLevel;

    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="Input Frequency (dBm)";
    Header[1]="Generator Level (dBm)";
    Header[2]="Detector Reading (V)";

    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);


    for(i=0; i<StepNum; i=i+1)
    {
        Frequency= FreqStart+i*FreqStep;
        GenLevel=Level;

        rfFreqLevel[0]=Frequency;
        rfFreqLevel[1]=GenLevel;

        RF.SetSource (spins, Level, Frequency);
        data[i][0]=Frequency;
        data[i][1]=GenLevel;

        TIME.Wait(200ms);

        data[i][2]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1);

        FloatS tempOut;

        tempOut = data[i][2];

        //DatalogString = "Port Detector Frequency Sweep";
        DatalogString = "Port Source Detector Frequency Sweep= " + (Frequency/1e9).GetText() + "GHz "+ "Level= "+Level.GetText()+ " dBm" ;
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
    }

    date = DateTimeStamp();
    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/Port_Detector_FrequencySweep_"+ModuleSerialNum+"_"+".txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);
}

//===================================

TMResultM RavenPortDetLevelSweep(BoolS OperInteractive)

{   RF.Initialize();
    PinM spins="Slot229_RF_2";
    IntS Brick= 3;
    IntS Module = 1;
    FloatS LevelStart =-15;
    FloatS LevelStop =14;
    FloatS LevelStep =1;
    FloatS FreqStart = 12e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 200e6;
    StringS folder = "05292019_Port";

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 6000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //cout<<"Please connect the generator to J3. Type ok and hit enter to proceed!"<<endl;

    DLOG.Text("Connect RF Generator to J3.\n");

    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_SrcInDetLevelSweep_Limits.txt");

    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");
    
    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    FloatS1D rfFreqLevel(2);
    FloatS Level = LevelStart;
    //setting the src generator
    rfFreqLevel[0]=FreqStart;
    rfFreqLevel[1]=Level;

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level, FreqStart);
    RF.Prepare();

    // FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_SrcInDetFreqSweep_Limits.txt");
    // IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    //IntS StepNum=(FreqStop-FreqStart)/FreqStep+1;
    IntS StepNum=(LevelStop-LevelStart)/LevelStep+1;
    IntS i=0;
    IntS jj=0;
    FloatS CalFactor_cab1;
    FloatS Frequency = FreqStart;


    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="Input Frequency (dBm)";
    Header[1]="Generator Level (dBm)";
    Header[2]="Detector Reading (V)";

    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);


    for(i=0; i<StepNum; i=i+1)
    {
        Level= LevelStart+i*LevelStep;
        //GenLevel=Level;

        rfFreqLevel[0]=FreqStart;
        rfFreqLevel[1]=Level;

        RF.SetSource (spins, Level, Frequency);


        TIME.Wait(200ms);
        FloatS tempOut;
        data[i][2]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1);
        tempOut = data[i][2];

        data[i][0]=Level;
        data[i][1]=tempOut;


        //DatalogString = "Port Detector Frequency Sweep";
        DatalogString = "Port Source Detector Level Sweep = " + Level.GetText()+"dBm " + "Frequency= "+ (Frequency/1e9).GetText() + "GHz" ;
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut, 0.2, 0.9, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
    }

    date = DateTimeStamp();
    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/Port_Detector_LevelSweep_"+ModuleSerialNum+"_"+".txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);
}

//===================================


//===================================


TMResultM RavenPortSrcDSAtest(BoolS OperInteractive, FloatS Level)

{
    RF.Initialize();
    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 2;
    FloatS Freq = 14e9;
    //FloatS Level = -20;
    FloatS AnaRefLev = 10;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM mpins="Slot229_RF_12";

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 7000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }


    STISTATUS status;
    FloatS DSAStart=0;
    FloatS DSAStop=31.5;
    FloatS DSAStep=0.5;
    FloatS DSA=0;
    int AnalyzerAddr=18;

    IntS StepNum=(DSAStop-DSAStart)/DSAStep+1;
    IntS i=0;

    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    FloatS1D rfFreqLevel(2);

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Src_DSA_Limits.txt");

    //IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    //FloatS CalFactor_cab1;
    //FloatS CalFactor_cab2;

    rfFreqLevel[0]=Freq;
    rfFreqLevel[1]=Level;
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level , Freq);
    RF.SelectSetup("MySetup");
    RF.SetMeasure (mpins, RF_SCALAR, Level + 10, Freq, 5000, 1, RF_AVERAGE_UTP);
    RF.Prepare();


    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="DSA Setting (dB)";
    Header[1]="Output Power (dBm)";
    Header[2]="Measured Step (dB)";


    //now set the src path to port1 and sweep the src in DSA and port1 DSA.
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, port, 0.0);

    double AnalyzerMaxLevel;
    FloatM power;
    FloatM powersim;



    for(i=0; i<StepNum; i=i+1)
    {
        DSA=DSAStart+i*DSAStep;
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, DSA, false);  //program the DSA at the port src input

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freq);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, Freq-1e6, Freq+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

            TIME.Wait(500ms);

            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, Freq);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }
        else
        {   RF.StartMeasure(mpins);
            RF.ReadPower(mpins, power, powersim);
            AnalyzerMaxLevel=power[SITE_1];
        }

        data[i][0]=DSA;
        data[i][1]=AnalyzerMaxLevel;
        FloatS maxlevel = AnalyzerMaxLevel;
        if (i==0)
        {   data[i][2]=-DSAStep;
        }
        else
        {   data[i][2]=data[i][1]-data[i-1][1];
        }
        FloatS tempOut;
        tempOut = data[i][2];
        DatalogString = "Port Source DSA Step = " + DSAStep.GetText() + " Measured Level= " + maxlevel.GetText()+ " dBm " + " Reference Level= "+ Level.GetText()+" dBm";
        DLOG.Value(tempOut, -0.75, -0.325, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<endl;

    }

    date = DateTimeStamp();
    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/DSAsweep_SrcIn_"+ModuleSerialNum+"_"+".txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}

//=================================


TMResultM RavenPortDUTDSAtest(BoolS OperInteractive, FloatS Level)

{
    RF.Initialize();
    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 1;
    FloatS Freq = 14e9;
    //FloatS Level = -20;
    FloatS AnaRefLev = 10;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 8000;
    StringS                 DatalogString = "", DatalogString1 = "";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    STISTATUS status;
    FloatS DSAStart=0;
    FloatS DSAStop=31.5;
    FloatS DSAStep=0.5;
    FloatS DSA=0;
    int AnalyzerAddr=18;
    IntS pNumber;

    PinM spins="Slot229_RF_2";
    PinM mpins="Slot229_RF_4";
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");
    
    
    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
            mpins="Slot229_RF_14";
            break;
        case 2 :
            mpins="Slot229_RF_12";
            break;
        }


        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        IntS StepNum=(DSAStop-DSAStart)/DSAStep+1;
        IntS i=0;

        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
        FloatS1D rfFreqLevel(2);

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");
        FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_DUT_DSA_Test_Limits.txt");

        //IntS m, n=0;
        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        //FloatS CalFactor_cab1;
        //FloatS CalFactor_cab2;


        rfFreqLevel[0]=Freq;
        rfFreqLevel[1]=Level;
        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SetSource (spins, Level , Freq);
        RF.SelectSetup("MySetup");
        RF.SetMeasure (mpins, RF_SCALAR, Level + 10, Freq, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();

        FloatS2D data(StepNum, 3);
        StringS1D Header(3);
        Header[0]="DSA Setting (dB)";
        Header[1]="Output Power (dBm)";
        Header[2]="Measured Step (dB)";


        //now set the src path to port1 and sweep the src in DSA and port1 DSA.
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 0.0);

        double AnalyzerMaxLevel;
        FloatM power;
        FloatM powersim;

        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);  //zero the src in dsa

        for(i=0; i<StepNum; i=i+1)
        {
            DSA=DSAStart+i*DSAStep;
            RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, DSA);   //program the DUT DSA

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freq);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, Freq-1e6, Freq+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                TIME.Wait(500ms);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, Freq);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }

            else
            {
                RF.StartMeasure(mpins);
                RF.ReadPower(mpins, power, powersim);
                AnalyzerMaxLevel=power[SITE_1];
            }

            data[i][0]=DSA;
            data[i][1]=AnalyzerMaxLevel;
            FloatS maxlevel = AnalyzerMaxLevel;
            if (i==0)
            {   data[i][2]=-DSAStep;
            }
            else
            {   data[i][2]=data[i][1]-data[i-1][1];
            }

            FloatS tempOut;
            tempOut = data[i][2];
            //DatalogString = "Port DUT DSA test";
            DatalogString = "DUT DSA Port "+ pNumber+ " Step = " + DSAStep.GetText() + " Measured Level= " + maxlevel.GetText()+ " dBm " + " Reference Level= "+ Level.GetText()+" dBm";
            //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            DLOG.Value(tempOut, -0.75, -0.325, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<endl;

        }
        date = DateTimeStamp();
        WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/DSAsweep_SrcOut_Port"+pNumber.GetText()+"_"+ModuleSerialNum+"_"+".txt");
    }
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);
}





//==================================

TMResultM RavenPortIFDSA(BoolS OperInteractive)

{   //cout<<"Please connect Src generator to the Src and spectrum analyzer to J5"<<endl;
    //cout<<"Please connect LO generator to the J6 and terminate J1 and J4"<<endl;
 
    RF.Initialize();
    IntS Brick = 3;
    IntS Module =  1;
    IntS port = 1;
    FloatS Freq = 14e9;
    FloatS Level = -30;
    FloatS IF_Freq = 1.101e6;
    FloatS LO_Lev = 2;
    FloatS AnaRefLev = 20;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 9000;
    StringS                 DatalogString = "", DatalogString1 = "";
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    STISTATUS status;
    FloatS DSAStart=0;
    FloatS DSAStop=31.75;
    FloatS DSAStep=0.25;
    FloatS DSA=0;
    int AnalyzerAddr = 18;

    IntS pNumber;

    for(pNumber = 1; pNumber<2; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                break;
        case 2 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                break;
        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        IntS StepNum=(DSAStop-DSAStart)/DSAStep+1;
        IntS i=0;

        // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
        //  RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    //RF Src generator

        FloatS1D rfFreqLevel(2);
        FloatS1D loFreqLevel(2);

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_IF_DSA_Limits.txt");

        //IntS m, n=0;
        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        //FloatS CalFactor_cab1;

        //  RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
        //   RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

        int jj=0;


        rfFreqLevel[0]=Freq;
        rfFreqLevel[1]=Level;

        loFreqLevel[0]=(Freq+IF_Freq)/2;
        FloatS loFreq = loFreqLevel[0];
        loFreqLevel[1]=LO_Lev;


        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.ResolveSetup("MySetup_D");
        RF.SelectSetup("MySetup_D");
        RF.SetSource (lopins, LO_Lev , loFreq);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

        RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.ResolveSetup("MySetup_R");
        RF.SelectSetup("MySetup_R");
        RF.SetSource (spins, Level , Freq);

        FloatS2D data(StepNum, 4);
        StringS1D Header(4);
        Header[0]="DSA Setting (dB)";
        Header[1]="Output Power (dBm)";
        Header[2]="Measured Step (dB)";
        Header[3]="Conversion Gain (dB)";


        //now set the src path to port1 ans sweep the DSA in DUT 1 vector path.
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, port, 0.0);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS, 0.0);
        
        
        BoolS Gain1 = false;
        BoolS Gain2 = true;
        FloatS IFDSA = 0;
        FloatS VecDSA = 0;
        PinM mpin = "Slot229_RF_14";
        IntS Brick2=RFDIAG.GetBrick(mpin);
        IntS Module2=RFDIAG.GetPortModule(mpin);
        IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

        mpin = "Slot229_RF_12";
        IntS Brick3=RFDIAG.GetBrick(mpin);
        IntS Module3=RFDIAG.GetPortModule(mpin);
        IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

        double AnalyzerMaxLevel;

        for (i=0; i<StepNum; i=i+1)
        {
            DSA = DSAStart+i*DSAStep;
            RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, DSA, RF_PORT_FILTER_BYPASS, 0.0);

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Freq);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Freq-1e6, IF_Freq+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                TIME.Wait(500ms);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Freq);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }

            else     //during a regular production process, this should be used.
            {
                AnalyzerMaxLevel = dsptest_dual_raven_2(dspPin, 102.4e6, 1, false, IF_Freq);
            }

            data[i][0]=DSA;
            data[i][1]=AnalyzerMaxLevel;
            FloatS maxlevel = AnalyzerMaxLevel;
            if(i==0)
            {
                data[i][2]=-DSAStep;
            }
            else
            {
                data[i][2] = data[i][1]-data[i-1][1];
            }

            data[i][3] = AnalyzerMaxLevel-Level;
            FloatS tempOut;
            tempOut = data[i][2];
            //DatalogString = "Port IF DSA";
            DatalogString = "IF DSA Port "+ pNumber+ " Step = " + DSAStep.GetText() + " Measured Level= " + maxlevel.GetText()+ " dBm " + " Reference Level= "+ Level.GetText()+" dBm";
            //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            DLOG.Value(tempOut, -0.35, -0.1, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<endl;
            //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<"   "<<data[i][3]<<endl;
        }

        date = DateTimeStamp();
        WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/DSAsweep_IF"+"_"+ModuleSerialNum+"_"+".txt");
    }
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}
//===================================

TMResultM RavenPortVectorDSA(BoolS OperInteractive)

{

    
    IntS Brick = 3;
    IntS Module =  1;
    IntS port = 1;
    FloatS Freq = 14e9;
    FloatS Level = -30;
    FloatS IF_Freq = 1.101e6;
    FloatS LO_Lev = 2;
    FloatS AnaRefLev = 10;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    
    RF.Initialize();
    //DSP.Initialize(dspPin);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 10000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;

    RelayControlRaven();
    
    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);
    // RFDIAG.WritePortRegister(4, 1, 0x13, 0x20);

    STISTATUS status;
    FloatS DSAStart=0;
    FloatS DSAStop=31.5;
    FloatS DSAStep=0.5;
    FloatS DSA=0;
    int AnalyzerAddr = 18;

    IntS pNumber;
    
    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                //spins="Slot229_RF_2";
                break;
        case 2 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                //spins="Slot229_RF_4";
                break;
        }


        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        IntS StepNum=(DSAStop-DSAStart)/DSAStep+1;
        IntS i=0;

        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
        RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    //RF Src generator

        FloatS1D rfFreqLevel(2);
        FloatS1D loFreqLevel(2);

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Vector_DSA_Limits.txt");

        //IntS m, n=0;
        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        //  RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
        // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

        rfFreqLevel[0]=Freq;
        rfFreqLevel[1]=Level;

        loFreqLevel[0]=(Freq+IF_Freq)/2;
        FloatS loFreq = loFreqLevel[0];

        RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.ResolveSetup("MySetup_R");
        RF.SelectSetup("MySetup_R");
        RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);
        
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.ResolveSetup("MySetup_D");
        RF.SelectSetup("MySetup_D");
        RF.SetSource (lopins, LO_Lev , loFreq);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

        FloatS2D data(StepNum, 4);
        StringS1D Header(4);
        Header[0]="DSA Setting (dB)";
        Header[1]="Output Power (dBm)";
        Header[2]="Measured Step (dB)";
        Header[3]="Conversion Gain (dB)";


        //now set the src path to port1 ans sweep the DSA in DUT 1 vector path.
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, DSAStart, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, DSAStart);
        RFDIAG.SetPortRcv(Brick, Module, pNumber, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS, 0.0);
        
        BoolS Gain1 = false;
        BoolS Gain2 = true;
        FloatS IFDSA = 0;
        FloatS VecDSA = 0;
        
        PinM mpin = "Slot229_RF_14";
        IntS Brick2=RFDIAG.GetBrick(mpin);
        IntS Module2=RFDIAG.GetPortModule(mpin);
        IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

        mpin = "Slot229_RF_12";
        IntS Brick3=RFDIAG.GetBrick(mpin);
        IntS Module3=RFDIAG.GetPortModule(mpin);
        IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        double AnalyzerMaxLevel;

        for (i=0; i<StepNum; i=i+1)
        {
            DSA = DSAStart+i*DSAStep;
            RFDIAG.SetPortRcv(Brick, Module, pNumber, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS, DSA);

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Freq);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Freq-1e6, IF_Freq+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                TIME.Wait(500ms);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Freq);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }

            else     //during a regular production process, this should be used.
            {
                AnalyzerMaxLevel = dsptest_dual_raven_2(dspPin, 102.4e6, 1, false, IF_Freq);
            }



            data[i][0]=DSA;
            data[i][1]=AnalyzerMaxLevel;
            FloatS maxlevel = AnalyzerMaxLevel;

            if(i==0)
            {
                data[i][2]=-DSAStep;
            }
            else
            {
                data[i][2] = data[i][1]-data[i-1][1];
            }

            data[i][3] = AnalyzerMaxLevel-Level;

            FloatS tempOut;
            tempOut = data[i][2];
            //DatalogString = "Port Vector DUT DSA Test";
            DatalogString = "Vector DSA Port "+ pNumber+ " Step = " + DSAStep.GetText() + " Measured Level= " + maxlevel.GetText()+ " dBm " + " Reference Level= "+ Level.GetText()+" dBm";
            //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            DLOG.Value(tempOut, -0.7, -0.2, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<"   "<<data[i][3]<<endl;
        }

        date = DateTimeStamp();
        WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/DSAsweep_Vector_Port"+pNumber.GetText()+ModuleSerialNum+"_"+".txt");

    }
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}


//===================================
//===================================

TMResultM   IF_BandWidth_DR(BoolS OperInteractive)

{   //This program sweeps the LO freq. THe RF frequency and level are fixed

    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 1;
    IntS ModInput = 1;
    IntS ModSupportChannel = 1;
    IntS ChannelPort = 1;
    FloatS RFFreq = 14.75e9;
    FloatS RFLev = -50;
    FloatS IFFreqStart = 200e6;
    FloatS IFFreqStop = 2e9;
    FloatS IFFreqStep = 50e6;
    FloatS LOLev = 2;
    FloatS AnaRefLev = 20;
    FloatS IFDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    StringS folder = "05292019_Port";
    StringS SNnum = "11223334";
    BoolS UseAnalyzer = false;
    
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    PinM mpins="Slot228_RF_1";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 200;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    FloatM power, simdata;
    
    RelayControlDragon();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //DLOG.Text("Connect RF Generator to J3.\n");
    //DLOG.Text("Connect LO Generator to J6.\n");
    //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
    DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;
    IntS StepNum=((IFFreqStop-IFFreqStart)/IFFreqStep)+1;
    FloatS LOFreq=(RFFreq+IFFreqStart)/2;

    
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, 0.0);
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, 1, 0.0);
    
    PinM mpin = "Slot229_RF_14";
    IntS Brick2=RFDIAG.GetBrick(mpin);
    IntS Module2=RFDIAG.GetPortModule(mpin);
    IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    mpin = "Slot229_RF_12";
    IntS Brick3=RFDIAG.GetBrick(mpin);
    IntS Module3=RFDIAG.GetPortModule(mpin);
    IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    
    // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    //  RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    FloatS2D IF_Gain(StepNum, 3);
    StringS1D Header(3);
    Header[0]="IF Freq";
    Header[1]="IF Lev";
    Header[2]="Gain";

    FloatS2D RFSrc;
    RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_IF_BW_DR_Limits.txt");
    IntS m, n;
    m=RFSrc.GetSize(2);      //Define the loop steps
    n=RFSrc.GetSize(1);
    FloatS CalFactor;

    IntS i=0;
    FloatS1D rfFreqLevel(2);
    rfFreqLevel[0]=RFFreq;
    rfFreqLevel[1]=RFLev;
    FloatS1D loFreqLevel(2);
    loFreqLevel[0]=LOFreq;
    loFreqLevel[1]=LOLev;
     
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN); 
    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RF.DefineSetup("MyDMSetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MyDMSetup");
    RF.SelectSetup("MyDMSetup");
    RF.SetMeasure (mpins, RF_SCALAR, 0, 1e9, 1000, 32, RF_AVERAGE_UTP);
  
    RF.DefineSetup("MyDSSetup", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MyDSSetup");
    RF.SelectSetup("MyDSSetup");
    RF.SetSource (lopins, LOLev, LOFreq);
    TIME.Wait(0.1);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RF.Prepare();

    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
    double AnalyzerMaxLevel;
    FloatS IF_freq;
    i=0;

    for (i=0; i<StepNum; i=i+1)

    {   IF_freq=IFFreqStart+i*IFFreqStep;
        LOFreq=(RFFreq+IF_freq)/2;
        loFreqLevel[0]=LOFreq;
        //RF.SetSource (lopins, loFreqLevel[1],loFreqLevel[0]);

        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.SelectSetup("MyDMSetup");
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        
                if(IF_freq>=600MHz)
                            {
                            
                                   RF.SetMeasure(mpins ,RF_SCALAR, 0, IF_freq,1e3);
                            }else
                            {
                                FloatM LoOffset = 1.125e6;
                                FloatS sampleRate = 3.2768MHz;
                                FloatS FF = 0.1KHz;
                                UnsignedS numSamples = sampleRate/FF;
                                FloatS dspFiltFreq = 200MHz;
                                RF.SetDigitizer (mpins,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                                RF.SetMeasureUser (mpins, RF_SCALAR, 0, IF_freq, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                            
                            
                            }
        

        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        RF.SelectSetup("MyDSSetup");
        RF.SetSource (lopins, 0, LOFreq);
         //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        RF.Prepare();
        //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
        //TIME.Wait(GEN_SETTLING_TIME);

        if(UseAnalyzer)

        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_freq);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
            //   TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_freq-1e6, IF_freq+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            //  TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_freq);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else {
            //AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 400e6, 1, false, IF_freq);
            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF.StartMeasure(mpins);
            TIME.Wait(0.1);
            RF.ReadPower(mpins, power, simdata);
            AnalyzerMaxLevel=power[SITE_1];
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

            //std::cout<<IF_freq<<"   "<<power<<std::endl;
        }

        IF_Gain[i][0]=IF_freq;
        IF_Gain[i][1]=AnalyzerMaxLevel;
        IF_Gain[i][2]=AnalyzerMaxLevel-RFLev;
        FloatS maxlevel = AnalyzerMaxLevel;

        FloatS tempOut;
        tempOut = IF_Gain[i][2];
        //DatalogString = "Raven Port IF Bandwidth Test IF frequency = " + IF_freq.GetText() + "GHz  " ;
        DatalogString = "Port IF BW using DR RF= " + IF_freq.GetText() + " MHz  IF Level= "+ maxlevel+" dBm Input Level= "+RFLev+" dBm" ;

        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut,22, 35, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        //cout<<IF_freq<<"       "<<AnalyzerMaxLevel<<"        "<<IF_Gain[i][2]<<endl;

    }
    date = DateTimeStamp();
    WriteSVArray(IF_Gain, Header, folderPath + "../../../../../../../../../RF_DATA/IFBW_DR_"+"_"+ModuleSerialNum+"_"+".txt");
    // turn generators off
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    // Configure the LO generator
    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //cout<<"end"<<endl;


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}


//====================================

//====================================

TMResultM RavenIFFilterTest(BoolS OperInteractive)

// The measurement congiguration depends upon the cal files.

{   //cout<<"USE INCIDENT PATH"<<endl;

    RF.Initialize();
    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS port = 1;
    FloatS RFFreq = 12e9;
    FloatS RFLev = -50;
    FloatS LOPwr = 2;
    FloatS AnaRefLev = 20;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    DSP.Initialize(dspPin);


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 11000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
      DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;

    // read in the cal file first
    FloatS2D RFSrc;
    RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Filter_LP_45MHz_limits.txt");

    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.

    IntS i=0, j=0, m=0, n=0, q=0, power_step=0;

    m=RFSrc.GetSize(2);      //Define the loop steps
    n=RFSrc.GetSize(1);

    FloatS1D rfFreqLevel(2);
    FloatS1D loFreqLevel(2);

    double AnalyzerMaxLevel;
    // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    // RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    loFreqLevel[1] = LOPwr;

    //Configure the LO generator
    //  RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //   TIME.Wait(GEN_SETTLING_TIME);

    FloatS2D ConvGainL(61, 8, 9999.9);    //This the data array
    //define the data structure of the final LO calibration and conversion gain
    StringS1D Header(8);
    Header[0]="IFFrequency";
    Header[1]="ConvGainL";
    Header[2]="IFLevel";
    Header[3]="Noiminal LO Input to Mux";
    Header[4]="LO Monitor";
    Header[5]="LO Frequency";
    Header[6]="Src Monitor";
    Header[7]="IF Monitor";


    FloatS LOMonitor;
    FloatS SrcMonitor;
    FloatS IFMonitor;

    FloatS MonitorWait = 1e-3;
    FloatS frequency_in_name;
    FloatS IF_freq;    //this will be used in the loop

    // define a variable for the process of the code
    double Complete=0;
    double I;
    double M;
    // FloatS CalFactor;
    FloatS IF_Frequency;

    rfFreqLevel[0] = RFFreq;     //  RF frequency
    rfFreqLevel[1] = RFLev;     // Calculat the RF Pwr
    

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_R");
    RF.SelectSetup("MySetup_R");
    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_D");
    RF.SelectSetup("MySetup_D");
    RF.SetSource (lopins, loFreqLevel[1], (rfFreqLevel[0]+1.101e6)/2);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, port, 0.0);
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_LP_45MHZ, 0.0);
    
    BoolS Gain1 = false;
    BoolS Gain2 = true;
    FloatS IFDSA = 0;
    FloatS VecDSA = 0;

    Gain1 = false;
    Gain2 = true;
    IFDSA = 0;
    VecDSA = 0;
    
    PinM mpin = "Slot229_RF_14";
    IntS Brick2=RFDIAG.GetBrick(mpin);
    IntS Module2=RFDIAG.GetPortModule(mpin);
    IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    mpin = "Slot229_RF_12";
    IntS Brick3=RFDIAG.GetBrick(mpin);
    IntS Module3=RFDIAG.GetPortModule(mpin);
    IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
     
    i=0;

    for (IF_Frequency=1e6; IF_Frequency<=61e6; IF_Frequency=IF_Frequency+1e6)    //This is the frequency loop

    {
        loFreqLevel[0] = (RFFreq+IF_Frequency)/2;     //Calculate the LO frequency
        loFreqLevel[1] = LOPwr;

        ConvGainL[i][0] = IF_Frequency;   //Write the IF freuqnecy into the data array
        ConvGainL[i][5] = loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

        //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RF.SetSource (lopins, loFreqLevel[1], loFreqLevel[0]);
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        RF.SelectSetup("MySetup_D");
        RF.SetSource (lopins, loFreqLevel[1], loFreqLevel[0]);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else {
            AnalyzerMaxLevel = dsptest_dual_raven_2(dspPin, 400e6, 1, false, IF_Frequency);
        }

        LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
        SrcMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1, MonitorWait);
        IFMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_5, MonitorWait);

        //cout<<"RF_Freq="<<rfFreqLevel[0]<<"  Hz"<<"  LO_freq="<<loFreqLevel[0]<<" Hz"<<endl;
        //cout<<"IF measured power = "<<AnalyzerMaxLevel<<" dBm"<<endl;

        ConvGainL[i][1] = AnalyzerMaxLevel - RFLev;   //conv gain
        ConvGainL[i][2] = AnalyzerMaxLevel;  // IF level
        ConvGainL[i][3] = LOPwr;  //Noiminal LO Pwr
        ConvGainL[i][4] = LOMonitor;           //Minoter inside the Port module Lo side

        ConvGainL[i][6] = SrcMonitor;
        ConvGainL[i][7] = IFMonitor;
        FloatS maxlevel = AnalyzerMaxLevel;

        FloatS tempOut;
        tempOut = ConvGainL[i][1];
        DatalogString = "Port 45 MHz LP Filter IF Frequency = " + IF_Frequency.GetText() + " MHz  IF Level= "+ maxlevel+" dBm Input Level= "+RFLev+" dBm" ;
        //DLOG.Value(tempOut, 30, 35, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);


        //cout<<"Frequency Change! Here we go..."<<endl;
        //cout<<" "<<endl;
        //cout<<" "<<endl;
        i=i+1;
    }
    date = DateTimeStamp();
    WriteSVArray(ConvGainL, Header, folderPath + "../../../../../../../../../RF_DATA/FilterTest_LowPass_"+ModuleSerialNum+"_"+".txt");

    //Change to high pass filter
    // RFDIAG.SetPortRcv(Brick, Module, path, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_HP_180MHZ);

    /* Moved to Dragon RF
    FloatS2D ConvGainH(70, 8, 9999.9);

    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_HP_180MHZ, 0.0);
    i=0;
    FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_Filter_HP_180MHz_limits.txt");

    for (IF_Frequency=150.5e6; IF_Frequency<=220e6; IF_Frequency=IF_Frequency+1e6)    //This is the frequency loop

    {
        loFreqLevel[0] = (RFFreq+IF_Frequency)/2;     //Calculate the LO frequency------there is a doubler!
        loFreqLevel[1] = LOPwr;

        //IF_freq = rfFreqLevel[0]-2*loFreqLevel[0];

        ConvGainH[i][0] = IF_Frequency;   //Write the IF freuqnecy into the data array
        ConvGainH[i][5] = loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

       // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RF.SetSource (lopins, loFreqLevel[1], loFreqLevel[0]);
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
            //  TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            //  TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

    else{
        AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 400e6, 1, false, IF_Frequency);
        }

        LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
        SrcMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1, MonitorWait);
        IFMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_5, MonitorWait);

        ConvGainH[i][1] = AnalyzerMaxLevel - RFLev;   //conv gain
        ConvGainH[i][2] = AnalyzerMaxLevel;  // IF level
        ConvGainH[i][3] = LOPwr;  //Noiminal LO Pwr
        ConvGainH[i][4] = LOMonitor;           //Minoter inside the Port module Lo side

        ConvGainH[i][6] = SrcMonitor;
        ConvGainH[i][7] = IFMonitor;

        FloatS tempOut;
        tempOut = ConvGainH[i][1];
        DatalogString = "Raven Port High Pass Filter Test IF frequency = " + IF_Frequency.GetText() + "MHz  " ;
        //DLOG.Value(tempOut, 30, 35, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        i=i+1;
    }
    date = DateTimeStamp();
    WriteSVArray(ConvGainH, Header, "/u/rmzaouak/RavenData/"+folder+"/Filte_HP_HB_"+ModuleSerialNum+"_"+".txt");

    */

    // turn generators off
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //  RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //cout<<"end"<<endl;

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}
//====================================


double dsptest_dual_raven(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
{

    //rev(pin);
    UnsignedS loops = 1;
    FloatS Res = 1000;
    FloatM rate = ClkRate;
    FloatS ddsClk = ClkRate;
    UnsignedS point = ClkRate/Res;
    //point = 4096;
    BoolS extClk = false;
    PinM pinslot = pin.GetPinM();//"DIGHB45";
    PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
    double maxLevel = 0.0;

    //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
    //DSP.Initialize(otherpin);
    //DSP.Initialize(pin);

    DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    //DSPDIAG.CloseRelay(pin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    //DSPDIAG.CloseRelay(pin[0],0x064);
    
    DSPDIAG.OpenRelay(pin[0], 0x03);
    DSPDIAG.OpenRelay(pin[0], 0x03);
    DSPDIAG.CloseRelay(pin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    DSPDIAG.CloseRelay(pin[0],0x064);

    //DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
    //   DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
    //   DSP.SetCommonModeOffset(pin, 0.0);               //for HSB

    //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
    if (loops > 1)
        DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
    DSP.DefineWaveform("wave", pin);
    DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6); //for HSB
    DSP.SetRange("wave", 1.0); //for HSB
    DSP.SetSampleRate("wave", rate); //163.84e6

    DSP.SetUTPAveraging("wave", avg);
    DSP.SetPoints("wave", point*loops);
    DSP.Select("wave", pin);
    DSP.Prepare();
    //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
    //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
    if(extClk == true)
    {
        ddsClk = ClkRate;//100.0e6;
        DSPDIAG.SetDDS(pinslot, ddsClk);
        DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
    }
    //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
    //DSPDIAG.SetDDS(pinslot, ddsClk);
    //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
    TIME.Wait(0.1);
    DSP.Start(pin);
// DSPDIAG.DumpRegisters(pinslot);
// DSPDIAG.DumpRegisters(pinNext);
    TIME.Wait(avg/Res);
    FloatM2D data, data_sim(2, point*loops);
//  cout << DSP.Wait(pin) <<endl;
    DSP.Wait(pin);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    //FloatS1D data(DigNumSamples);
    FloatS1D c1(point*loops);
    FloatS1D c2(point*loops);
    c1= data[SITE_1][0];
    //c2= data[SITE_1][1];

    if(debugPlot == true)
    {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        myPlot.PlotTimeDomain(mySeries, c1, ClkRate);
        //myPlot.Close();

        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);
        my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
        //my2ndPlot.Close();
    }
    IntS pincount = pin.GetNumPins();
    if(pincount >1)
    {
        c2= data[SITE_1][1];
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, c2, ClkRate);
            //myPlot.Close();

            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);
            my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
            //my2ndPlot.Close();
        }

    }
    double chFreq = inputFreq;//10.0e6;
    FloatS outTHD_dB = 0;
    FloatS outSINAD_dB = 0;
    FloatS outSNHR_dB = 0;
    FloatS outSFDR_dB = 0;
    FloatS fundAmp    = 999.99;
    AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
    maxLevel = fundAmp.GetScalarValue();
    //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
    //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;

#if 0
    //---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {
        sinadLLimit = 50;
    }
    DlogTestName = pin.GetText() + " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
#endif
    if(pincount >1)
    {
        AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
        std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
    }
    //std::cout << "--------------------------------------------"<<endl;

    return maxLevel;
}
double dsptest_dual_raven_2(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
{

    //rev(pin);
    UnsignedS loops = 1;
    FloatS Res = 1000;
    FloatM rate = ClkRate;
    FloatS ddsClk = ClkRate;
    UnsignedS point = ClkRate/Res;
    //point = 4096;
    BoolS extClk = false;
    PinM pinslot = pin.GetPinM();//"DIGHB45";
    PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
    double maxLevel = 0.0;

    //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
    //DSP.Initialize(otherpin);
    //DSP.Initialize(pin);

    DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    DSPDIAG.OpenRelay(pin[0], 0x03);
    DSPDIAG.OpenRelay(pin[0], 0x03);
    DSPDIAG.CloseRelay(pin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    DSPDIAG.CloseRelay(pin[0],0x064);

    //DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);  //coax1 should be user coax
    //   DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
    //   DSP.SetCommonModeOffset(pin, 0.0);               //for HSB

    //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
    if (loops > 1)
        DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
    DSP.DefineWaveform("wave", pin);
    DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6); //for HSB
    DSP.SetRange("wave", 1.0); //for HSB
    DSP.SetSampleRate("wave", rate); //163.84e6

// DSP.SetUTPAveraging("wave", avg);
    DSP.SetPoints("wave", point*loops);
    DSP.Select("wave", pin);
    DSP.Prepare();
    //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
    //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
    if(extClk == true)
    {
        ddsClk = ClkRate;//100.0e6;
        DSPDIAG.SetDDS(pinslot, ddsClk);
        DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
    }
    //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
    //DSPDIAG.SetDDS(pinslot, ddsClk);
    //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
    TIME.Wait(0.1);
    DSP.Start(pin);
// DSPDIAG.DumpRegisters(pinslot);
// DSPDIAG.DumpRegisters(pinNext);
    TIME.Wait(avg/Res);
    FloatM2D data, data_sim(2, point*loops);
//  cout << DSP.Wait(pin) <<endl;
    DSP.Wait(pin);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    //FloatS1D data(DigNumSamples);
    FloatS1D c1(point*loops);
    FloatS1D c2(point*loops);
    c1= data[SITE_1][0];
    //c2= data[SITE_1][1];

    if(debugPlot == true)
    {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        myPlot.PlotTimeDomain(mySeries, c1, ClkRate);
        //myPlot.Close();

        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);
        my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
        //my2ndPlot.Close();
    }
    IntS pincount = pin.GetNumPins();
    if(pincount >1)
    {
        c2= data[SITE_1][1];
        if(debugPlot == true)
        {
            BoolS Persist_Mode = true;
            GNUPlotSV  myPlot("MeasureData", "TimeDomain");
            myPlot.SetPersist(Persist_Mode);
            IntS mySeries = 0;
            myPlot.PlotTimeDomain(mySeries, c2, ClkRate);
            //myPlot.Close();

            GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
            my2ndPlot.SetPersist(Persist_Mode);
            my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
            //my2ndPlot.Close();
        }

    }
    double chFreq = inputFreq;//10.0e6;
//  FloatS outTHD_dB = 0;
//  FloatS outSINAD_dB = 0;
//  FloatS outSNHR_dB = 0;
//  FloatS outSFDR_dB = 0;
//  FloatS fundAmp    = 999.99;
    FloatS powerVal = Power(point, c1, ClkRate, chFreq);
    maxLevel = powerVal.GetScalarValue();
    //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
    //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;



    //std::cout << "--------------------------------------------"<<endl;

    return maxLevel;
}
FloatS Power(int numPoints, FloatS1D inArray, double clkFreq, double chFreq)
{

    char timeStamp[200];
    struct tm* t;
// char filename[512];

    time_t curTime;
    curTime=time(0);
    t=localtime(&curTime);
    sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

    int index = 7;
// Allocate Data Array Memory
    int *binArray    = new int [index];
    float *harmArray = new float[index];
    int fundBin = 1101;
    int numHarms = 2;
    bool inDB    = true;

    int lowerInBandBin = 1;
    int UpperInBandBin = (int)(numPoints/2.0) - 2;
    bool avgPwr  = false;
    bool rmsBool = false;
    float percent = 10.0;
    double *fundTone = new double[1];
    FloatS1D MagTempSV(numPoints);
    FloatS1D outHarmArray(numHarms);
    fundTone[0]= chFreq;
    if(clkFreq != 0)
    {
        fundBin = CalculateBin (numPoints, clkFreq, fundTone);
    }
//printf("Fund Bin = %i  Size = %i\n", fundBin, MagTempSV.GetSize());
    LogdBm(numPoints, 50.0, inArray,  MagTempSV);

    return MagTempSV[fundBin];
}
//===========================================================

FloatS AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,
          FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm)
{

    char timeStamp[200];
    struct tm* t;
// char filename[512];

    time_t curTime;
    curTime=time(0);
    t=localtime(&curTime);
    sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

    int index = 7;
// Allocate Data Array Memory
    int *binArray    = new int [index];
    float *harmArray = new float[index];
    int fundBin = 1101;
    int numHarms = 2;
    bool inDB    = true;

    int lowerInBandBin = 1;
    int UpperInBandBin = (int)(numPoints/2.0) - 2;
    bool avgPwr  = false;
    bool rmsBool = false;
    float percent = 10.0;
    double *fundTone = new double[1];
    FloatS1D MagTempSV(numPoints);
    FloatS1D outHarmArray(numHarms);
    fundTone[0]= chFreq;
    if(clkFreq != 0)
    {
        fundBin = CalculateBin (numPoints, clkFreq, fundTone);
    }
//printf("Fund Bin = %i  Size = %i\n", fundBin, MagTempSV.GetSize());
    LogdBm(numPoints, 50.0, inArray,  MagTempSV);
    fundAmp_dBm = MagTempSV[fundBin];
    FloatS noiseBin = MagTempSV[fundBin-2];
    if(fundAmp_dBm > MagTempSV[fundBin+2])
    {

        outSNHR_dB  = measureSNHR (numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
        outSINAD_dB = measureSINAD(numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
        outSFDR_dB  = measureSFDR (numPoints, fundBin, inArray, percent);
        outTHD_dB   = measureTHDLocal(numPoints, fundBin, numHarms, inArray, outHarmArray, inDB, lowerInBandBin, UpperInBandBin);
    }
    else
    {
        outTHD_dB   = -999.99;
        outSNHR_dB  = 999.99;
        outSINAD_dB = 999.99;
        outSFDR_dB  = 999.99;
    }

    delete [] binArray;
    delete [] harmArray;
    return noiseBin;
}

FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin)
{
    FloatS harmonicPwr = 0.0;
    FloatS local_THD_dB = 0;
    int index = 0;
    int bin   = 0;
    int i     = 0;
    int imageBand = 0;
    int image = 0;
    int tempBin = 0;
    int toneBin = fundBin;
    FloatS1D powerSpec(inPoints);
    Pwrfft (inPoints, false, timeArray , powerSpec);
    for(index = 2, i = 0; index <= numHarms; index++, i++)  //number of harmonic is 7
    {
        bin = ((index*toneBin)%inPoints);
        if(bin > inPoints/2)
        {
            bin = inPoints - bin;
            imageBand = (int)(2*bin/inPoints - 0.5);
            image = (int)(bin - imageBand*inPoints/2);
            if ((imageBand%2) == 0)
            {
                bin = image;
            }
            else
            {
                bin = inPoints/2 - image;
            }
        }
        if(bin == inPoints)
        {
            harmonicPwr = harmonicPwr + (0.5*powerSpec[bin]);
        }
        //if((bin != 0)&&(bin != toneBin)&&(bin != tempBin))
        if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(inPoints/2)))
        {
            harmonicPwr = harmonicPwr + powerSpec[bin];
            outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
            tempBin = bin;
        }
        else
        {
            ;
        }
        //outBinHarm[i] = bin;
    }
    local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]);
    return (local_THD_dB);
}

int CalculateBin (int N, double Fs, double *Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
    int    M;										/*	Output Bin Number */
    double Mtemp, M_local;
    int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs;
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */


    M_local =  (*Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
    M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
    Mtemp = M;

    *Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
    while (Mtemp > (N/2))
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if (Mtemp<0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }
    M = (int)Mtemp;
    return M;
}


//===========================================================================================================


TMResultM RavenPortReturnLoss(BoolS OperInteractive)

{
    RF.Initialize();
    IntS Brick = 3;
    IntS Module = 1;
    IntS Port = 1;
    FloatS Level = 0;
    FloatS RBW = 10e3; //10Khz
    IntS Avg = 3;
    BoolS NoiseOn;
    BoolS OpenAutoCal;
    StringS folder = "05292019_Port";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 13000;
    StringS                 DatalogString = "", DatalogString1 = "";

    FloatS DUTDSA = 0;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.75e9;
    FloatS FreqStep=100e6;
    
    RelayControlRaven();
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    FloatS Freq;

    IntS StepNum=(FreqStop-FreqStart)/FreqStep+1;
    IntS i=0;
    IntS j=0;

    FloatM2D My1PortData, My1PortSimData;
    FloatS2D VecData;

    FloatS2D RefDataLog(StepNum, 3);
    FloatS2D RefDataComp(StepNum, 3);

    StringS1D HeaderLog(3);
    StringS1D HeaderComp(3);

    HeaderLog[0]="Frequency";
    HeaderLog[1]="S11_LOG";
    HeaderLog[2]="S11_PHASE";

    HeaderComp[0]="Frequency";
    HeaderComp[1]="S11_Real";
    HeaderComp[2]="S11_Imag";
    StringS TermName;

    IntS pNumber;
    PinM mpin;

    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                mpin = "Slot229_RF_14";
                break;
        case 2 :
                //DLOG.Text("Connect  J1--> P14\n");
                //DLOG.Text("         J3--> P2\n");
                //DLOG.Text("         J4--> P12\n");
                //DLOG.Text("         J5--> A2\n");
                DLOG.Text(" \n");
                mpin = "Slot229_RF_12";
                break;
        }

        RF.DefineSetup("MySetup", mpin, RF_SOURCE_CW);
        RF.DefineSetup("MySetup", mpin, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        RF.SelectSetup("MySetup");
        RF.SetMeasure1PortVector(mpin, Level, 10.7GHz, RBW, Avg);
        RF.Prepare();

        for(j=0; j<3; j=j+1)
        {
            // set the Port under test path
            if (j==0) {
                RFDIAG.SetPortRcv(Brick, Module, pNumber, RF_PORT_RCV_MODE_REFLECTED_TERM, DUTDSA, false, false, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_BYPASS, 0.0);
                TermName = "Termination";
            }
            if (j==1) {
                RFDIAG.SetPortRcv(Brick, Module, pNumber, RF_PORT_RCV_MODE_SCALAR, DUTDSA, false, false, UTL_VOID, true, false, false, UTL_VOID, 0, RF_PORT_FILTER_BYPASS, 0.0);
                TermName = "AmpOn";
            }
            if (j==2) {
                RFDIAG.SetPortRcv(Brick, Module, pNumber, RF_PORT_RCV_MODE_SCALAR, DUTDSA, false, false, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_BYPASS, 0.0);
                TermName = "AmpOff";
            }
            for(i=0; i<StepNum; i=i+1)
            {
                Freq=FreqStart+i*FreqStep;
                RefDataLog[i][0]=Freq;
                RefDataComp[i][0]=Freq;

                RF.SetMeasure1PortVector (mpin, Level, Freq, RBW, Avg);
                //RF.SetMeasure1PortVector (mpin, -15, Freq, 0,
                RF.Prepare();


                RF.StartMeasure(mpin);
                TIME.Wait(25msec);
                FloatM1D S11;
                RF.Read1PortVector(mpin, RF_VECTOR_LOG_POLAR, S11, UTL_VOID);
                FloatS ReturnLoss = S11[SITE_1][0];
                RefDataLog[i][1 ] = ReturnLoss;
                DatalogString = "Return Loss Port = " +pNumber+" "+ TermName+" Frequency = "+ (Freq/1e9).GetText() + " GHz  " ;
                DLOG.Value(ReturnLoss, UTL_VOID, -9, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

            }
            StringS ModulePartNum;
            StringS ModuleVariantNum;
            StringS ModuleBoardRev;
            StringS ModuleSerialNum;

            Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

            WriteSVArray(RefDataLog, HeaderLog, folderPath + "../../../../../../../../../RF_DATA/ReturnLoss_"+pNumber+"_"+TermName+"_"+ModuleSerialNum+".txt");

        }

        // Deembed the s parameter to remove the loop back cable section

        //WriteSVArray(data, Header, "/u/rmzaouak/RavenData/"+folder+"/RL_"+spin.GetText()+"_Rcv_"+mpin.GetText()+".txt");
        //WriteSVArray(RefDataLog, HeaderLog, "/u/wyu/projects/raven/data/20190115/ColdNoiseCalLog_DUTDSA24_NoiseDiodeOff.txt");
        //WriteSVArray(RefDataComp, HeaderComp, "/u/wyu/projects/raven/data/20190115/ColdNoiseCalComp_DUTDSA24_NoiseDiodeOff.txt");
    }
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

TMResultM PortRavenNoiseTest(PinM spin, PinM mpin, BoolS OperInteractive)

{
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 14000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folder = "05292019_Port";
    mpin = "Slot229_RF_14";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    RelayControlRaven();
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RF.Initialize();
    IntS Brick= 3; //RFDIAG.GetBrick(spin);
    IntS module= 1; //RFDIAG.GetPortModule(spin);
    IntS port =  1; //RFDIAG.GetPortModuleOutPort(spin);

    //Brick=2;
    //module=1;
    // port=1;

    FloatM level=-120;
    //FloatM Freq=11.9e9;
    FloatM LOoffset=22.5e6;
    FloatS Resband=1000;
    IntS numAvgs= 1; //64;//256;
    FloatS ConverterRate=204.8e6;
    IntS DecRatio=8;
    FloatS DUTDSA = 0;
    IntS samples=ConverterRate/Resband;
    FloatS SampleRate = ConverterRate/DecRatio;
    FloatM2D Spectra;
    FloatS2D SpectraData;
    FloatM2D SpectraSim;
    FloatM1D Power;
    FloatM1D PowerSim;
    FloatS filterFreq=100e6;
    BoolS NoiseOn =false;

    FloatS Fbin=SampleRate/samples;
    IntS SamplesFreq=samples/2;

    FloatM2D timeData;//(samples*2);
    FloatS2D TimeDataS;//(samples*2);

    FloatM FreqStart=10.7e9;
    FloatM FreqStop=13.75e9;
    FloatM FreqStep=1e9;

    IntM stepNumM=(FreqStop-FreqStart)/FreqStep+1;
    IntS stepNum;
    stepNum = stepNumM[SITE_1];

    FloatS2D Ndata(stepNum, 3);
    FloatS2D data(stepNum, 3);
    StringS1D Header(3);
    Header[0]="Frequency (MHz)";
    Header[1]="Power Hot (dBm)";
    Header[2]="Power Cold(W)";

    IntS i=0;
    IntS j=1;
    FloatM Freq;

    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");

    //terminate the msr port to src port through 24dB DSA setting
    //  RFDIAG.SetPortRcv(2, 1, 1, RF_PORT_RCV_MODE_REFLECTED_TERM, 24, false, false, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS, 0.0);

    //RF.DefineSetup("MySetup", spin, RF_SOURCE_NOISE, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpin, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    //RF.SetPathMode (spin, RF_PATH_NORMAL);
    // RF.SetSource (spin, level, Freq);
    RF.SelectSetup("MySetup");

    FloatS1D I_sample(samples);
    FloatS1D Q_sample(samples);
    FloatS Amp_Real;
    FloatS Amp_Imag;
    FloatS Amp_linear;
    FloatS Amp_dBm;

    IntS s=0;


    for(Freq=FreqStart; Freq<=FreqStop; Freq=Freq+FreqStep)
    {
        for(IntS jj = 1; jj < 3; jj=jj+1)
        {
            if (jj==1) {
                NoiseOn=true;
            }
            if (jj==2) {
                NoiseOn=false;
            }

            RFDIAG.SetPortSrc(Brick, module, RF_PORT_SRC_MODE_B, 0.0, false, port, DUTDSA);
            RFDIAG.SetPortSrcNoise(Brick, module, NoiseOn, port);

            RF.SetMeasureUser(mpin, RF_SCALAR, level, Freq, LOoffset, RF_FILTER_LOW_PASS, 100e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);
            //set digitizer to enable DDC
            //   RF.SetDigitizer(mpin, ConverterRate, DecRatio, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), filterFreq, RF_HIGH_PRECISION,
            //     numAvgs, RF_AVERAGE_UTP, 1, LOoffset, RF_LO_FREQUENCY, LOoffset, BoolS (true), BoolS(true));

            RF.SetDigitizer(mpin, ConverterRate, DecRatio, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), filterFreq, RF_HIGH_PRECISION,
                            numAvgs, RF_AVERAGE_UTP, 1, LOoffset, RF_IF_FREQUENCY, 0, BoolS (true), BoolS(true));
            RF.Prepare();

            RFDIAG.SetPortSrc(Brick, module, RF_PORT_SRC_MODE_B, 0.0, false, port, DUTDSA);
            RFDIAG.SetPortSrcNoise(Brick, module, NoiseOn, port);
            //TIME.Wait(1);
            RF.StartMeasure(mpin);
            TIME.Wait(1.5s);
            RF.ReadTimeDomain (mpin, RF_DATA_RAW, timeData, UTL_VOID);
            TimeDataS = timeData[SITE_1];

            //separate I and Q
            for(s=0; s<samples; s=s+1)

            {   I_sample[s]=TimeDataS[0][2*s]*TimeDataS[0][2*s]/50;
                Q_sample[s]=TimeDataS[0][2*s+1]*TimeDataS[0][2*s+1]/50;

            }

            Amp_Real = MATH.Average(I_sample);
            Amp_Imag = MATH.Average(Q_sample);

            //Amp_linear = MATH.Sqrt(Amp_Real*Amp_Real+Amp_Imag*Amp_Imag);

            Amp_linear = Amp_Real+Amp_Real;
            Amp_dBm = 30+10*MATH.Log(Amp_linear);

            if(NoiseOn)
            {
                data[i][0]=Freq[SITE_1];
                data[i][1]=Amp_dBm;
                //data[i][2]=Amp_linear;
            }
            else
            {
                //data[i][0]=Freq[SITE_1];
                data[i][2]=Amp_dBm;
                //data[i][2]=Amp_linear;
            }

        }

        //cout<<Freq<<"   "<<data[i][1]- data[i][2]<<endl;
        FloatS tempOut = data[i][1]- data[i][2];
        DatalogString = "Port Noise Source Frequency = "+ (Freq/1e9).GetText() + " GHz  " ;
        DLOG.Value(tempOut, 2, 7, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        i=i+1;
    }

    //if(NoiseOn)

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);
    WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/PortHotNoiseFloor_Src_"+spin.GetText()+"_Rcv_"+mpin.GetText()+"_"+ModuleSerialNum+".txt");
    //}

    //else
    //{WriteSVArray(data, Header, "/u/wyu/projects/raven/data/20190116/PortColdNoiseFloor_Src_"+spin.GetText()+"_Rcv_"+mpin.GetText()+".txt");
    //}
    //}
    //std::cout<<"end"<<std::endl;

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}



/*******************************************************************/

TMResultM RavenPortGainTest(PinM spins, PinM mpins, BoolS OperInteractive)

{
    RF.Initialize();
    IntS Brick = 3;
    IntS Module =  1;
    IntS MuxChannel = 1;
    IntS port = 1;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 50e6;
    FloatS LevStart = -10;
    FloatS LevStop = -10;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 30;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 3000;

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    BoolS1D channels(4, false);
    channels[MuxChannel-1]=true;


    STISTATUS status;
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
    RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    IntS StepNum = (LevStop-LevStart)/LevStep+1;
    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

    //IntS m, n=0;


    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    FloatS1D rfFreqLevel(2);
    double AnalyzerMaxLevel;
    int AnalyzerAddr = 18;

    IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

    FloatS2D PowerSweep(FreqStepNum, 4);
    FloatS2D P1dB(FreqStepNum, 2);

    StringS1D PowerSweepHeader(4);
    StringS1D P1dBHeader(2);

    PowerSweepHeader[0]="Input Level (dBm)";
    PowerSweepHeader[1]="Output Level (dBm)";
    PowerSweepHeader[2]="Gain (dB)";
    PowerSweepHeader[3]="Generator Level (dBm)";

    P1dBHeader[0]="Frequency (GHz)";
    P1dBHeader[1]="P1dBOut (dBm)";

    IntS i=0; //frequency index
    IntS j=0; //power index
    IntS p=0;
    IntS jj=0;
    FloatS Level;
    FloatS InputLevel;
    FloatS FreqInName;
    FloatS Delta;
    FloatS Frequency;
    FloatS Freq;
    FloatS CalFactor_cab1;
    FloatS CalFactor_cab2;
    IntS pNumber;
    FloatS2D FreqAndLimits, FreqAndLimits1 ;
    FloatS EstGain =8; //Check with Wei

    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        switch(pNumber) {

        case 1 :
            //DLOG.Text("Connect  J1--> P14\n");
            //DLOG.Text("         J3--> P2\n");
            DLOG.Text(" \n");
            spins = "Slot229_RF_2";
            mpins = "Slot229_RF_14";
            break;
        case 2 :
            //DLOG.Text("Connect  J1--> P14\n");
            //DLOG.Text("         J3--> P2\n");
            DLOG.Text(" \n");
            spins = "Slot229_RF_2";
            mpins = "Slot229_RF_12";
            break;
        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 0.0);
        //RFDIAG.SetPortSrcInputDSA(Brick, Module, RF_PORT_SRC_MODE_A, 0);

        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SelectSetup("MySetup");
        RF.SetSource (spins, LevStart , FreqStart);
        RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(1);

        FloatM power, simdata;
        FloatM msrPwr;

        for(i=0; i<FreqStepNum; i=i+1)
        {
            Frequency = FreqStart+i*FreqStep;
            Freq = Frequency/1e9;
            //StringS test = "/u/rmzaouak/RavenData/Limits/Port_PowerGain_"+Frequency.GetText()+"GHz"+"_Limits.txt";
            FreqAndLimits = ReadSVArray(folderPath +"../"+"Limits/PortGain_Limits.txt");
            //FreqAndLimits1 = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/PortGain_Limits.txt");

            /*now locate the correct cal factor for both cable
            for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
            {
                if(Frequency == SrcInCableCal[jj][0])
                {   CalFactor_cab1 = SrcInCableCal[jj][2];
                    CalFactor_cab2 = SrcOutCableCal[jj][2];
                    jj=m;
                }

                else
                {
                    if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                    {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                        CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                        jj=m;
                    }
                }
            }*/

            //j=0;   //this is the level index, it should be 0 before any level loop
            rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
            //for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
            //{

            rfFreqLevel[1]=Level;

            // RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
            // RF.DefineSetup("MySetup", mpins, RF_MEASURE);
            //  RF.ResolveSetup("MySetup");
            //  RF.SetPathMode (spins, RF_PATH_NORMAL);
            RF.SetSource (spins, Level , rfFreqLevel[0]);
            //  RF.SelectSetup("MySetup");
            RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
            RF.Prepare();
            TIME.Wait(25ms);
            //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);


                TIME.Wait(0.5s);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }
            else
            {
                RF.StartMeasure(mpins);
                RF.ReadPower(mpins, power, simdata);
            }
            msrPwr = power;
            //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

            PowerSweep[i][0]=Frequency;
            //PowerSweep[i][1]=AnalyzerMaxLevel-SrcOutCableCal[i][2]+Pad;   //Calculate the output power at the module
            PowerSweep[i][1]= msrPwr[SITE_1];
            PowerSweep[i][2]=PowerSweep[i][1]-Level;   //Calculate the gain
//               PowerSweep[i][3]=Level;   //Src level

            FloatS tempOut = PowerSweep[i][2];
            date = DateTimeStamp();
            DatalogString = "Raven Port Gain Port " + pNumber + " Frequency = " + Freq.GetText() + "GHz  " + "Level = " + Level.GetText() + "dB" ;

            DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //DLOG.Value(tempOut, 0, 10, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

            //cout<<Level<<"   "<<PowerSweep[i][1]<<"   "<<PowerSweep[i][2]<<endl;
            //j=j+1;
            //i=i+1;
            //}

        } //Freq Loop

        FreqInName = rfFreqLevel[0]/1e9;
        WriteSVArray(PowerSweep, PowerSweepHeader, folderPath + "../../../../../../../../../RF_DATA/Port_Gain_"+ModuleSerialNum+"_"+"P_"+pNumber+"_"+".txt");

        //WriteSVArray(P1dB, P1dBHeader, "/u/rmzaouak/RavenData/"+folder+"/P1dB_"+ModuleSerialNum+"_P"+pNumber+"_"+".txt");

    } //Port Loop


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}

//==================================================================================


TMResultM RavenPortCouplerDirectivity(PinM spins, PinM lopins, BoolS OperInteractive)

{
    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS mode = 4;
    IntS port = 1;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 100e6;
    FloatS RFLevel = -50;
    FloatS IF_Frequency = 1.101e6;
    FloatS LOPwr = 1;
    FloatS InputPad = 0;
    FloatS AnaRefLev = 20;
    FloatS SrcInDSA =  0;
    FloatS DUTDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    FloatS IFDSA = 0;
    StringS folder = "05292019_Port";
    BoolS HighSideLO = true;
    BoolS UseAnalyzer = false;
    PinM mpin;

    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 100;

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    STISTATUS status;
    StringS filename_mode;
    IntS pNumber;
    FloatS2D FreqAndLimits;
    FloatM HighLimit, LowLimit;

    for(pNumber = 1; pNumber<3; pNumber=pNumber + 1)

    {

        port = pNumber;

        switch(pNumber) {

        case 1 :
                DLOG.Text("Connect  J1--> P14\n");
                DLOG.Text("         J3--> P2\n");
                DLOG.Text("         J4--> P12\n");
                DLOG.Text("         J5--> A2\n");
                DLOG.Text("         J3--> A4\n");
                spins = "Slot229_RF_6";
                mpin = "Slot229_RF_2";
                break;
        case 2 :
                DLOG.Text("Connect  J1--> P14\n");
                DLOG.Text("         J3--> P2\n");
                DLOG.Text("         J4--> P12\n");
                DLOG.Text("         J5--> A2\n");
                DLOG.Text("         J3--> A4\n");
                spins = "Slot229_RF_6";
                mpin = "Slot229_RF_4";
                break;
        }

        //DLOG.Text("Connect RF Generator to J3.\n");
        //DLOG.Text("Connect LO Generator to J6.\n");
        //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
        //DLOG.Text("Terminate J1 and J4 with 50 Ohm.\n");
        Gain1 = false;
        Gain2 = true;
        //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Directivity_Limits.txt");
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
        RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
        RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
        //filename_mode= "Incident";
        spins = "Slot229_RF_6";
        //HighLimit = 35;
        //LowLimit = 25;

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        StringS gain1name;
        StringS gain2name;

        if(Gain1)
        {
            gain1name="Gain1ON";
        }
        else
        {
            gain1name="Gain1OFF";
        }

        if(Gain2)
        {
            gain2name="Gain2ON";
        }
        else
        {
            gain2name="Gain2OFF";
        }


        //set module support path:
        RFDIAG.SetIFMatrix(4, 1,1, true, 1);

        FloatS2D RFSrc;
        //FloatS2D LOSrc;
        //RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        //RFSrc=ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_Pax/Limits//Raven_SrcIn_Cal.txt");


        int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
        IntS i=0, j=0, m=0, n=0, q=0, power_step=0;

        m=RFSrc.GetSize(2);      //Define the loop steps
        //TODO:
        m = FreqStepNum;
        n=RFSrc.GetSize(1);
        FloatS1D rfFreqLevel(2);
        FloatS1D loFreqLevel(2);
        //  FloatS IF_Freq;
        double AnalyzerMaxLevel;
        rfFreqLevel[0]=10.7e9;
        rfFreqLevel[1]=-50;
        RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
        RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

        FloatS2D ConvGain(m, 7, 0.0);    //This the data array
        FloatS2D ConvGainR(m, 7, 0.0);    //This the data array
        FloatS2D PortDirectivity(m, 7, 0.0);    //This the data array
        //define the data structure of the final LO calibration and conversion gain
        StringS1D Header(7);
        Header[0]="Frequency";
        Header[1]="ConvGain Inc";
        Header[2]="ConvGain  Ref";
        Header[3]="Directivity";
        Header[4]="LO Monitor";
        Header[5]="LO Frequency";
        Header[6]="Doubler Current (A)";

        // define the data structure of the power sweep at different frequency
        StringS1D PowerSweepHeader(4);
        PowerSweepHeader[0]="LO_Nominal_Power";
        PowerSweepHeader[1]="LO_Monitor";
        PowerSweepHeader[2]="ConvGain";
        PowerSweepHeader[3]="IF_Level";

        FloatS delta;
        FloatS LOMonitor;
        FloatS MonitorWait = 1e-3;
        FloatS DoublerCurrent;
        FloatS frequency_in_name;

        PinML dspPin;
        //dspPin = "Slot12_DIG_1";
        dspPin = "Slot11_DIG_1";

        FloatS tFreq = rfFreqLevel[0];
        FloatS SrcLev =RFLevel; //-RFSrc[i][2];
        loFreqLevel[1]= LOPwr;


        //RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        //RF.ResolveSetup("MySetup_D");

        RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.ResolveSetup("MySetup_R");

        //RF.SelectSetup("MySetup_D");
        //RF.SetSource (lopins, LOPwr , 1e9);

        RF.SelectSetup("MySetup_R");
        RF.SetSource (spins, SrcLev , tFreq);

        //RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        //RF.SetPathMode (lopins, RF_PATH_NORMAL);
        //RF.SetMeasure (mpins, RF_SCALAR, SrcLev, tFreq, 1000, 1, RF_AVERAGE_UTP);
        RF.Prepare();

        //int junk = system( "xmessage -b ok BRKPT" );


        PinM mpin = "Slot229_RF_14";
        IntS Brick2=RFDIAG.GetBrick(mpin);
        IntS Module2=RFDIAG.GetPortModule(mpin);
        IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

        mpin = "Slot229_RF_12";
        IntS Brick3=RFDIAG.GetBrick(mpin);
        IntS Module3=RFDIAG.GetPortModule(mpin);
        IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
        RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);


        for (i=0; i<FreqStepNum; i=i+1)    //This is the frequency loop

        {   tFreq = FreqStart+i*FreqStep;
            loFreqLevel[0]= (tFreq+IF_Frequency)/2;



            //DLOG.Text("Connect RF Generator to J3.\n");
            //DLOG.Text("Connect LO Generator to J6.\n");
            //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
            //DLOG.Text("Terminate J1 and J4 with 50 Ohm.\n");
            Gain1 = false;
            Gain2 = true;
            //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_Incident_Conversion_Limits.txt");
            RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
            RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
            RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
            //filename_mode= "Incident";
            spins = "Slot229_RF_6";




            RF.SelectSetup("MySetup_R");
            RF.SetSource (spins, SrcLev , tFreq);   //Set src

            //RF.SelectSetup("MySetup_D");
            //loFreqLevel[0] = 6e9;
            //RF.SetSource (lopins, LOPwr , loFreqLevel[0]);   //Set LO

            RF.Prepare();
            //loFreqLevel[0]= (tFreq+IF_Frequency)/2;

            RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
            RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);


            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);


            loFreqLevel[1] = LOPwr;

            ConvGain[i][0]=tFreq;   //Write the RF freuqnecy into the data array
            ConvGain[i][5]=loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                TIME.Wait(500ms);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }

            else     //during a regular production process, this should be used.
            {
                AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 102.4e6, 1, false, IF_Frequency);
                //int junk = system( "xmessage -b ok BRKPT" );

            }

            LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
            DoublerCurrent = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_LO, MonitorWait);

            ConvGain[i][1] = AnalyzerMaxLevel - RFLevel;  //+InputPad;   //conv gain
            ConvGain[i][2] = AnalyzerMaxLevel;  // IF level
            ConvGain[i][3] = LOPwr;  //Nominal LO Pwr
            ConvGain[i][4] = LOMonitor;           //Minoter inside the Port module Lo side
            ConvGain[i][6] = DoublerCurrent;

            //}

            //DLOG.Text("Connect RF Generator to J3.\n");
            //DLOG.Text("Connect LO Generator to J6.\n");
            //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
            //DLOG.Text("Terminate J1 and J4 with 50 Ohm.\n");
            Gain1 = false;
            Gain2 = true;
            //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_Reflected_Conversion_Limits.txt");
            RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_REFLECTED_SRC, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
            RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
            RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
            filename_mode= "Directivity";
            spins = "Slot229_RF_6";
            HighLimit = UTL_VOID;
            LowLimit = 10;


            //FloatS2D RFSrc;

            //RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
            //RFSrc=ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_Pax/Limits//Raven_SrcIn_Cal.txt");



            //i=0,
            j=0, m=0, n=0, q=0, power_step=0;

            m=RFSrc.GetSize(2);      //Define the loop steps
            //TODO:
            m = FreqStepNum;
            n=RFSrc.GetSize(1);
            //rfFreqLevel(2);
            //loFreqLevel(2);
            //  FloatS IF_Freq;
            AnalyzerMaxLevel;
            rfFreqLevel[0]=10.7e9;
            rfFreqLevel[1]=-50;



            //define the data structure of the final LO calibration and conversion gain
            //StringS1D Header(7);
            //Header[0]="Frequency";
            //Header[1]="ConvGain";
            //Header[2]="IFLevel";
            //Header[3]="Noiminal LO Input to Mux";
            //Header[4]="LO Monitor";
            //Header[5]="LO Frequency";
            //Header[6]="Doubler Current (A)";

            // define the data structure of the power sweep at different frequency
            //StringS1D PowerSweepHeader(4);
            //PowerSweepHeader[0]="LO_Nominal_Power";
            //PowerSweepHeader[1]="LO_Monitor";
            //PowerSweepHeader[2]="ConvGain";
            //PowerSweepHeader[3]="IF_Level";

            //FloatS delta;
            //FloatS LOMonitor;
            //FloatS MonitorWait = 1e-3;
            //FloatS DoublerCurrent;
            //FloatS frequency_in_name;

            //PinML dspPin;
            //dspPin = "Slot12_DIG_1";

            tFreq = rfFreqLevel[0];
            SrcLev =RFLevel; //-RFSrc[i][2];
            loFreqLevel[1]= LOPwr;


            //RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
            //RF.ResolveSetup("MySetup_D");

            RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
            RF.ResolveSetup("MySetup_R");

            //RF.SelectSetup("MySetup_D");
            //RF.SetSource (lopins, LOPwr , 1e9);

            //RF.SelectSetup("MySetup_R");
            //RF.SetSource (spins, SrcLev , tFreq);

            //RF.DefineSetup("MySetup", mpins, RF_MEASURE);
            //RF.SetPathMode (spins, RF_PATH_NORMAL);
            //RF.SetPathMode (lopins, RF_PATH_NORMAL);
            //RF.SetMeasure (mpins, RF_SCALAR, SrcLev, tFreq, 1000, 1, RF_AVERAGE_UTP);
            //RF.Prepare();

            //int junk = system( "xmessage -b ok BRKPT" );

            //for (i=0; i<FreqStepNum; i=i+1)    //This is the frequency loop

            //{
            tFreq = FreqStart+i*FreqStep;
            loFreqLevel[0]= (tFreq+IF_Frequency)/2;

            RF.SelectSetup("MySetup_R");
            RF.SetSource (spins, SrcLev , tFreq);   //Set src

            //RF.SelectSetup("MySetup_D");
            //loFreqLevel[0] = 6e9;
            //RF.SetSource (lopins, LOPwr , loFreqLevel[0]);   //Set LO

            RF.Prepare();

            RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
            RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

            //loFreqLevel[0]= (tFreq+IF_Frequency)/2;

            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);


            // loFreqLevel[1] = LOPwr;

            ConvGainR[i][0]=tFreq;   //Write the RF freuqnecy into the data array
            ConvGainR[i][5]=loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

            if(UseAnalyzer)
            {
                status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
                if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
                if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                TIME.Wait(500ms);

                status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

                if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
            }

            else     //during a regular production process, this should be used.
            {
                AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 102.4e6, 1, false, IF_Frequency);
                //int junk = system( "xmessage -b ok BRKPT" );

            }

            LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
            DoublerCurrent = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_LO, MonitorWait);

            ConvGainR[i][1] = AnalyzerMaxLevel - RFLevel;  //+InputPad;   //conv gain
            ConvGainR[i][2] = AnalyzerMaxLevel;  // IF level
            ConvGainR[i][3] = LOPwr;  //Nominal LO Pwr
            ConvGainR[i][4] = LOMonitor;           //Minoter inside the Port module Lo side
            ConvGainR[i][6] = DoublerCurrent;

            PortDirectivity[i][0]=tFreq;
            PortDirectivity[i][1]=ConvGain[i][1];
            PortDirectivity[i][2]=ConvGainR[i][1];
            PortDirectivity[i][3] = ConvGainR[i][1] - ConvGain[i][1];

            FloatS tempOut;
            tempOut = PortDirectivity[i][3];
            DatalogString = "Raven Port Directivity   " + port.GetText() +" "+ filename_mode; ;
            //TODO:
            //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //DLOG.Value(tempOut, -20, 20, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            DLOG.Value(tempOut, UTL_VOID, -10, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
            //cout<<"RF_Freq="<<rfFreqLevel[0]<<"  Hz"<<"  IF_Lev="<<AnalyzerMaxLevel<<"dBm    ConvGain="<<ConvGain[i][1]<<"dB"<<endl;

        }   //Freq  Loop
        date = DateTimeStamp();
        //WriteSVArray(PortDirectivity, Header, "/u/rmzaouak/RavenData/"+folder.GetText()+"/ConvGain_"+filename_mode+"Port_"+port.GetText()+"_"+gain1name+"_"+gain2name+"_"+ModuleSerialNum+"_"+".txt");

    } //Port loop

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}



//================================================================================

TMResultM RavenHVMPortMonitor(PinM spins, PinM lopins, BoolS OperInteractive)

// The measurement congiguration depends upon the cal files.

{
    RF.Initialize();
    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS mode = 4;
    IntS port = 1;
    FloatS FreqStart = 12.7e9;
    FloatS FreqStop = 12.7e9;
    FloatS FreqStep = 100e6;
    FloatS RFLevel = -50;
    FloatS IF_Frequency = 1.101e6;
    FloatS LOPwr = 2;
    FloatS InputPad = 0;
    FloatS AnaRefLev = 20;
    FloatS SrcInDSA =  0;
    FloatS DUTDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    FloatS IFDSA = 0;
    StringS folder = "05292019_Port";
    BoolS HighSideLO = true;
    BoolS UseAnalyzer = false;
    FloatS tempOut;

    FloatS2D MonReadings(2, 12);
    StringS1D Header(12);

    Header[0]="TEMP4";
    Header[1]="IF_AMP_U88";
    Header[2]="Port_5V";
    Header[3]="P2V7";
    Header[4]="P3V3_B2";
    Header[5]="P3V3_B2";
    Header[6]="LO_AMP1_U91";
    Header[7]="LO_AMP2_U99";
    Header[8]="IF_AMP1_U88";
    Header[9]="IF_AMP2_U89";
    Header[10]="VDD_U93";
    Header[11]="TEMP5";
    
    lopins = "Slot228_RF_7";

    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 1000;

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS SRCMonitor;
    FloatS LOMonitor;
    FloatS IFMonitor;
    FloatS delta;
    FloatS MonitorWait = 1e-3;

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator
    
    RelayControlRaven();

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);


    DatalogString = "Raven HVM Port Monitor";

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RFDIAG.ProbeTestModule();
    RFDIAG.ProbeTestModule();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    //DLOG.Text("         J3--> A4\n");

    MonReadings[0][0]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P7V_IF_AMP1_U88);
    MonReadings[1][0]=7;
    tempOut = MonReadings[0][0];
    DLOG.Value(tempOut, 6.5, 7.5, " V", "RF_PORT_P7V_IF_AMP1_U88", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][1]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P5V);
    MonReadings[1][1]=5;
    tempOut = MonReadings[0][1];
    DLOG.Value(tempOut, 4.7, 5.3, " V", "RF_PORT_P5V", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][1]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P2_7V);
    MonReadings[1][1]=2.7;
    tempOut = MonReadings[0][1];
    DLOG.Value(tempOut, 2.4, 3, " V", "RF_PORT_P2_7V", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][2]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P3_3V_B2);
    MonReadings[1][2]=3.3;
    tempOut = MonReadings[0][2];
    DLOG.Value(tempOut, 3.1, 3.5, " V", "RF_PORT_P3_3V_B2", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][3]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P3_3V_B3);
    MonReadings[1][3]=3.3;
    tempOut = MonReadings[0][3];
    DLOG.Value(tempOut, 3.1, 3.5, " V", "RF_PORT_P3_3V_B3", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][4]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_LO_AMP1_U91);
    MonReadings[1][4]=0.052;
    tempOut = MonReadings[0][4];
    DLOG.Value(tempOut, 0.042, 0.062, " A", "RF_PORT_LO_AMP1_U91", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][5]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_LO_AMP2_U99);
    MonReadings[1][5]=0.092;
    tempOut = MonReadings[0][5];
    DLOG.Value(tempOut, 0.077, 0.115, " A", "RF_PORT_LO_AMP2_U99", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][6]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_IF_AMP1_U88);
    MonReadings[1][6]=0.045;
    tempOut = MonReadings[0][6];
    DLOG.Value(tempOut, 0.035, 0.060, " A", "RF_PORT_IF_AMP1_U88", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][7]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_IF_AMP2_U89);
    MonReadings[1][7]=0.085;
    tempOut = MonReadings[0][7];
    DLOG.Value(tempOut, 0.075, 0.095, " A", "RF_PORT_IF_AMP2_U89", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][8]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_AMP2);
    MonReadings[1][8]=0.220;
    tempOut = MonReadings[0][8];
    DLOG.Value(tempOut, 0.190, 0.250, " A", "RF_PORT_VDD_AMP2", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][8]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_U93);
    MonReadings[1][8]=0.053;
    tempOut = MonReadings[0][8];
    DLOG.Value(tempOut, 0.043, 0.073, " A", "RF_PORT_VDD_U93", UTL_VOID, Test_Failed, ++TNum);


    MonReadings[0][9]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_TEMP_4);
    MonReadings[1][9]=30;
    tempOut = MonReadings[0][9];
    DLOG.Value(tempOut, 15, 55, " Deg", "RF_PORT_TEMP_4", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][10]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_TEMP_5);
    MonReadings[1][10]=30;
    tempOut = MonReadings[0][10];
    DLOG.Value(tempOut, 15, 55, " Deg", "RF_PORT_TEMP_5", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][11]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1);
    MonReadings[1][11]=0.295;
    tempOut = MonReadings[0][11];
    DLOG.Value(tempOut, 0.195, 0.395, " V", "RF_PORT_DETECTOR_1", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][11]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4);
    MonReadings[1][11]=2.14;
    tempOut = MonReadings[0][11];
    DLOG.Value(tempOut, 1.8, 2.5, " V", "RF_PORT_DETECTOR_4", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][11]=RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_5);
    MonReadings[1][11]=2.14;
    tempOut = MonReadings[0][11];
    DLOG.Value(tempOut, 1.8, 2.5, " V", "RF_PORT_DETECTOR_5", UTL_VOID, Test_Failed, ++TNum);


    STISTATUS status;
    StringS filename_mode;
    IntS pNumber;
    FloatS2D FreqAndLimits;
    FloatM HighLimit, LowLimit;

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    ///RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    mode =1;
    pNumber = 1;

    Gain1 = false;
    Gain2 = true;
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "/Limits/Port_Incident_Conversion_Limits.txt");
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, SrcInDSA, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, port, DUTDSA);
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, DUTDSA, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
    filename_mode= "Incident";
    spins = "Slot229_RF_6";
    //HighLimit = 35;
    //LowLimit = 25;

    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    StringS gain1name;
    StringS gain2name;

    if(Gain1)
    {
        gain1name="Gain1ON";
    }
    else
    {
        gain1name="Gain1OFF";
    }

    if(Gain2)
    {
        gain2name="Gain2ON";
    }
    else
    {
        gain2name="Gain2OFF";
    }


    //set module support path:
    RFDIAG.SetIFMatrix(4, 1,1, true, 1);

    FloatS2D RFSrc;
    FloatS2D LOSrc;
    //RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //RFSrc=ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_Pax/Limits//Raven_SrcIn_Cal.txt");


    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
    IntS i=0, j=0, m=0, n=0, q=0, power_step=0;

    m=RFSrc.GetSize(2);      //Define the loop steps
    //TODO:
    m = FreqStepNum;
    n=RFSrc.GetSize(1);
    FloatS1D rfFreqLevel(2);
    FloatS1D loFreqLevel(2);
    //  FloatS IF_Freq;
    double AnalyzerMaxLevel;
    rfFreqLevel[0]=10.7e9;
    rfFreqLevel[1]=-50;
    //RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
    //RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    //RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    FloatS2D ConvGain(m, 7, 0.0);    //This the data array
    //define the data structure of the final LO calibration and conversion gain


    // define the data structure of the power sweep at different frequency
    StringS1D PowerSweepHeader(4);
    PowerSweepHeader[0]="LO_Nominal_Power";
    PowerSweepHeader[1]="LO_Monitor";
    PowerSweepHeader[2]="ConvGain";
    PowerSweepHeader[3]="IF_Level";


    FloatS DoublerCurrent;
    FloatS frequency_in_name;

    PinML dspPin;
    //dspPin = "Slot12_DIG_1";
    dspPin = "Slot11_DIG_1";

    FloatS tFreq = rfFreqLevel[0];
    FloatS SrcLev =RFLevel; //-RFSrc[i][2];
    loFreqLevel[1]= LOPwr;

    loFreqLevel[0]= (tFreq+IF_Frequency)/2;
    FloatS loFreq = loFreqLevel[0];


    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_D");
    RF.SelectSetup("MySetup_D");
    RF.SetSource (lopins, LOPwr , loFreq);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_R");
    RF.SelectSetup("MySetup_R");
    RF.SetSource (spins, SrcLev , tFreq);
    
    //RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    //RF.SetPathMode (spins, RF_PATH_NORMAL);
    //RF.SetPathMode (lopins, RF_PATH_NORMAL);
    //RF.SetMeasure (mpins, RF_SCALAR, SrcLev, tFreq, 1000, 1, RF_AVERAGE_UTP);
   

    //int junk = system( "xmessage -b ok BRKPT" );

    for (i=0; i<FreqStepNum; i=i+1)    //This is the frequency loop

    {   tFreq = FreqStart+i*FreqStep;
        loFreqLevel[0]= (tFreq+IF_Frequency)/2;
        loFreq = loFreqLevel[0];

        RF.SelectSetup("MySetup_R");
        RF.SetSource (spins, SrcLev , tFreq);   //Set src

        //RF.SelectSetup("MySetup_D");
        //loFreqLevel[0] = 6e9;
        //RF.SetSource (lopins, LOPwr , loFreqLevel[0]);   //Set LO

        //RF.Prepare();
        //loFreqLevel[0]= (tFreq+IF_Frequency)/2;

        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.SelectSetup("MySetup_D");
        RF.SetSource (lopins, LOPwr, loFreq);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);


        // loFreqLevel[1] = LOPwr;

        ConvGain[i][0]=tFreq;   //Write the RF freuqnecy into the data array
        ConvGain[i][5]=loFreqLevel[0];   //Write the LO generator freuqnecy into the data array


        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

            TIME.Wait(500ms);

            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else     //during a regular production process, this should be used.
        {
            AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 102.4e6, 1, false, IF_Frequency);
            //int junk = system( "xmessage -b ok BRKPT" );

        }

        SRCMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1, MonitorWait);
        LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
        IFMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_5, MonitorWait);

        //DoublerCurrent = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_VDD_LO, MonitorWait);

        ConvGain[i][1] = AnalyzerMaxLevel - RFLevel;  //+InputPad;   //conv gain
        ConvGain[i][2] = AnalyzerMaxLevel;  // IF level
        ConvGain[i][3] = LOPwr;  //Nominal LO Pwr
        ConvGain[i][4] = LOMonitor;           //Minoter inside the Port module Lo side
        ConvGain[i][6] = DoublerCurrent;

        FloatS tempOut;
        tempOut = ConvGain[i][1];
        DatalogString = "Port Conversion Test Port " + port.GetText() +" "+ filename_mode;

        DLOG.Value(SRCMonitor, 0.195, 0.395, " V", "RF_PORT_DETECTOR_1", UTL_VOID, Test_Failed, ++TNum);
        DLOG.Value(LOMonitor, 1.0, 1.5, "V", "RF_PORT_DETECTOR_4", UTL_VOID, Test_Failed, ++TNum);
        DLOG.Value(IFMonitor, 1.0, 1.6, "V", "RF_PORT_DETECTOR_5", UTL_VOID, Test_Failed, ++TNum);

    }   //Freq  Loop
    //date = DateTimeStamp();

    WriteSVArray(MonReadings, Header, folderPath + "../../../../../../../../../RF_DATA/MonitorReadings_"+ModuleSerialNum+".txt");
    //WriteSVArray(MonReadings, Header, data_path + "/MonitorReadings_"+ModuleSerialNum+".txt");
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}



/******************************************************/

//====================================

TMResultM IF_BandWidth_HB(BoolS OperInteractive)

// The measurement congiguration depends upon the cal files.

{   //cout<<"USE INCIDENT PATH"<<endl;


    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS port = 1;
    FloatS RFFreq = 12e9;
    FloatS RFLev = -50;
    FloatS LOPwr = 2; //1;
    FloatS AnaRefLev = 20;

    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    
    RF.Initialize();
    //DSP.Initialize(dspPin);

    StringS folderPath = SYS.GetProgramPath() ;  //get folder path


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 12000;
    StringS                 DatalogString = "", DatalogString1 = "";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    
    RelayControlRaven();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;

    // read in the cal file first
    FloatS2D RFSrc;
    //RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_IF_BW_HB_Limits.txt");

    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.

    IntS i=0, j=0, m=0, n=0, q=0, power_step=0;

    m=RFSrc.GetSize(2);      //Define the loop steps
    n=RFSrc.GetSize(1);

    FloatS1D rfFreqLevel(2);
    FloatS1D loFreqLevel(2);

    double AnalyzerMaxLevel;
    // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    // RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    loFreqLevel[1] = LOPwr;

    //Configure the LO generator
    //  RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
    //   TIME.Wait(GEN_SETTLING_TIME);


    //define the data structure of the final LO calibration and conversion gain
    StringS1D Header(8);
    Header[0]="IFFrequency";
    Header[1]="ConvGainL";
    Header[2]="IFLevel";
    Header[3]="Noiminal LO Input to Mux";
    Header[4]="LO Monitor";
    Header[5]="LO Frequency";
    Header[6]="Src Monitor";
    Header[7]="IF Monitor";


    FloatS LOMonitor;
    FloatS SrcMonitor;
    FloatS IFMonitor;

    FloatS MonitorWait = 1e-3;
    FloatS frequency_in_name;
    FloatS IF_freq;    //this will be used in the loop

    // define a variable for the process of the code
    double Complete=0;
    double I;
    double M;
    // FloatS CalFactor;
    FloatS IF_Frequency;
    FloatS IF_OffsetFreq = 500KHz;
    FloatS IF_FrequencyStart = 1e6 + IF_OffsetFreq;
    FloatS IF_FrequencyStop = 200e6 + IF_OffsetFreq;
    FloatS IF_FreqNumber = IF_FrequencyStop - IF_FrequencyStart;
    FloatS2D ConvGainL(200, 8, 9999.9);    //This the data array

    rfFreqLevel[0] = RFFreq;     //  RF frequency
    rfFreqLevel[1] = RFLev;     // Calculat the RF Pwr

    //Configure the RF src generator
    //  RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);
    

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RF.DefineSetup("MySetup_R", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_R");
    RF.SelectSetup("MySetup_R");
    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    RF.DefineSetup("MySetup_D", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup_D");
    RF.SelectSetup("MySetup_D");
    RF.SetSource (lopins, loFreqLevel[1], (rfFreqLevel[0]+1.101e6)/2);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, port, 0.0);
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, 0, RF_PORT_FILTER_BYPASS, 0.0);
    
    BoolS Gain1 = false;
    BoolS Gain2 = true;
    FloatS IFDSA = 0;
    FloatS VecDSA = 0;
    
    PinM mpin = "Slot229_RF_14";
    IntS Brick2=RFDIAG.GetBrick(mpin);
    IntS Module2=RFDIAG.GetPortModule(mpin);
    IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    mpin = "Slot229_RF_12";
    IntS Brick3=RFDIAG.GetBrick(mpin);
    IntS Module3=RFDIAG.GetPortModule(mpin);
    IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);
    
    i=0;

    for (IF_Frequency=IF_FrequencyStart; IF_Frequency<=IF_FrequencyStop; IF_Frequency=IF_Frequency+1e6)    //This is the frequency loop

    {
        loFreqLevel[0] = (RFFreq+IF_Frequency)/2;     //Calculate the LO frequency
        loFreqLevel[1] = LOPwr;

        ConvGainL[i][0] = IF_Frequency;   //Write the IF freuqnecy into the data array
        ConvGainL[i][5] = loFreqLevel[0];   //Write the LO generator freuqnecy into the data array

        //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RF.SetSource (lopins, loFreqLevel[1], loFreqLevel[0]);
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.SelectSetup("MySetup_D");
        RF.SetSource (lopins, loFreqLevel[1], loFreqLevel[0]);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_Frequency);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_Frequency-1e6, IF_Frequency+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_Frequency);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else {
            AnalyzerMaxLevel = dsptest_dual_raven_2(dspPin, 400e6, 1, false, IF_Frequency);
        }

        LOMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_4, MonitorWait);
        SrcMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_1, MonitorWait);
        IFMonitor = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_DETECTOR_5, MonitorWait);

        //cout<<"RF_Freq="<<rfFreqLevel[0]<<"  Hz"<<"  LO_freq="<<loFreqLevel[0]<<" Hz"<<endl;
        //cout<<"IF measured power = "<<AnalyzerMaxLevel<<" dBm"<<endl;

        ConvGainL[i][1] = AnalyzerMaxLevel - RFLev;   //conv gain
        ConvGainL[i][2] = AnalyzerMaxLevel;  // IF level
        FloatS maxlevel = AnalyzerMaxLevel;
        ConvGainL[i][3] = LOPwr;  //Noiminal LO Pwr
        ConvGainL[i][4] = LOMonitor;           //Minoter inside the Port module Lo side

        ConvGainL[i][6] = SrcMonitor;
        ConvGainL[i][7] = IFMonitor;

        FloatS tempOut;
        tempOut = ConvGainL[i][1];
        //DatalogString = "Raven Port IBW using HB = " + IF_Frequency.GetText() + "MHz  " ;
        
        DatalogString = "Port IF BW using HB= " + IF_Frequency.GetText() + " MHz  IF Level= "+ maxlevel+" dBm Input Level= "+RFLev+" dBm" ;
        //DLOG.Value(tempOut, 33, 37, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);


        //cout<<"Frequency Change! Here we go..."<<endl;
        //cout<<" "<<endl;
        //cout<<" "<<endl;
        i=i+1;
    }
    //DatalogString ="/u/rmzaouak/RavenData/"+folder+"/IFBW_HB_"+ModuleSerialNum+"_"+".txt";
    date = DateTimeStamp();
    WriteSVArray(ConvGainL, Header, data_path + "/IFBW_HB_"+ModuleSerialNum+"_"+".txt");


    // turn generators off
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //  RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //cout<<"end"<<endl;

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}
//====================================


//===================================

TMResultM   HPFilter_Dragon(BoolS OperInteractive)

{   //This program sweeps the LO freq. THe RF frequency and level are fixed

    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 1;
    IntS ModInput = 1;
    IntS ModSupportChannel = 1;
    IntS ChannelPort = 1;
    FloatS RFFreq = 14.75e9;
    FloatS RFLev = -50;
    FloatS IFFreqStart = 150e6;
    FloatS IFFreqStop = 300e6;
    FloatS IFFreqStep = 1e6;
    FloatS LOLev = 1;
    FloatS AnaRefLev = 20;
    FloatS IFDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    StringS folder = "05292019_Port";
    StringS SNnum = "11223334";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    PinM mpins="Slot228_RF_1";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 15000;
    StringS                 DatalogString = "", DatalogString1 = "";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    FloatM power, simdata;
    
    RelayControlDragon();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //DLOG.Text("Connect RF Generator to J3.\n");
    //DLOG.Text("Connect LO Generator to J6.\n");
    //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
    DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;
    IntS StepNum=((IFFreqStop-IFFreqStart)/IFFreqStep)+1;
    FloatS LOFreq=(RFFreq+IFFreqStart)/2;

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_HP_180MHZ, 0.0);
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, 1, 0.0);
    
    
    PinM mpin = "Slot229_RF_14";
    IntS Brick2=RFDIAG.GetBrick(mpin);
    IntS Module2=RFDIAG.GetPortModule(mpin);
    IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    mpin = "Slot229_RF_12";
    IntS Brick3=RFDIAG.GetBrick(mpin);
    IntS Module3=RFDIAG.GetPortModule(mpin);
    IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    //  RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    FloatS2D IF_Gain(StepNum, 3);
    StringS1D Header(3);
    Header[0]="IF Freq";
    Header[1]="IF Lev";
    Header[2]="Gain";

    FloatS2D RFSrc;
    RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Filter_HP_180MHz_limits.txt");
    IntS m, n;
    m=RFSrc.GetSize(2);      //Define the loop steps
    n=RFSrc.GetSize(1);
    FloatS CalFactor;

    IntS i=0;
    FloatS1D rfFreqLevel(2);
    rfFreqLevel[0]=RFFreq;
    rfFreqLevel[1]=RFLev;
    FloatS1D loFreqLevel(2);
    loFreqLevel[0]=LOFreq;
    loFreqLevel[1]=LOLev;

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    //DSP.Initialize(dspPin);
    //RF.Initialize();
    //DSP.Connect(dspPin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    //DSPDIAG.CloseRelay(dspPin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    //DSPDIAG.CloseRelay(dspPin[0],0x064);
    //DSP.SetDUTImpedance(dspPin ,50);

//    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
//    // RF.DefineSetup("MySetup", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
//    RF.ResolveSetup("MySetup");
//    RF.SelectSetup("MySetup");
//    RF.SetPathMode (spins, RF_PATH_NORMAL);
//    //RF.SetPathMode (lopins, RF_PATH_NORMAL);
//    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);
//    //RF.SetSource (lopins, loFreqLevel[1],loFreqLevel[0]);
//    RF.Prepare();
//    
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN); 
    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
//    RF.DefineSetup("MyDSetup", mpins, RF_MEASURE);
//    RF.ResolveSetup("MyDSetup");
//    RF.SelectSetup("MyDSetup");
//    RF.SetMeasure (mpins, RF_SCALAR, 0, 1e7, 1000, 32, RF_AVERAGE_UTP);
//    RF.Prepare();
//    TIME.Wait(0.1);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RF.DefineSetup("MyDMSetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MyDMSetup");
    RF.SelectSetup("MyDMSetup");
    RF.SetMeasure (mpins, RF_SCALAR, 0, 1e9, 1000, 32, RF_AVERAGE_UTP);
  
    RF.DefineSetup("MyDSSetup", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MyDSSetup");
    RF.SelectSetup("MyDSSetup");
    RF.SetSource (lopins, LOLev, LOFreq);
    TIME.Wait(0.1);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RF.Prepare();

    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
    double AnalyzerMaxLevel;
    FloatS IF_freq;
    i=0;

    for (i=0; i<StepNum; i=i+1)

    {   IF_freq=IFFreqStart+i*IFFreqStep;
        LOFreq=(RFFreq+IF_freq)/2;
        loFreqLevel[0]=LOFreq;
        //RF.SetSource (lopins, loFreqLevel[1],loFreqLevel[0]);

        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        //RF.Prepare();

        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.SelectSetup("MyDMSetup");
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        
        if(IF_freq>=600MHz)
                            {
                            
                                   RF.SetMeasure(mpins ,RF_SCALAR, 0, IF_freq,1e3);
                            }else
                            {
                                FloatM LoOffset = 1.125e6;
                                FloatS sampleRate = 3.2768MHz;
                                FloatS FF = 0.1KHz;
                                UnsignedS numSamples = sampleRate/FF;
                                FloatS dspFiltFreq = 200MHz;
                                RF.SetDigitizer (mpins,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                                RF.SetMeasureUser (mpins, RF_SCALAR, 0, IF_freq, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                            
                            
                            }
        
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        

        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        RF.SelectSetup("MyDSSetup");
        RF.SetSource (lopins, 0, LOFreq);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        RF.Prepare();
        

        //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
        //TIME.Wait(GEN_SETTLING_TIME);

        if(UseAnalyzer)

        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_freq);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
            //   TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_freq-1e6, IF_freq+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            //  TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_freq);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else {
            //AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 400e6, 1, false, IF_freq);
            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF.StartMeasure(mpins);
            TIME.Wait(0.1);
            RF.ReadPower(mpins, power, simdata);
            AnalyzerMaxLevel=power[SITE_1];
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

            //std::cout<<IF_freq<<"   "<<power<<std::endl;
        }

        IF_Gain[i][0]=IF_freq;
        IF_Gain[i][1]=AnalyzerMaxLevel;
        IF_Gain[i][2]=AnalyzerMaxLevel-RFLev;
        FloatS maxlevel = AnalyzerMaxLevel;
        
        FloatS tempOut;
        tempOut = IF_Gain[i][2];
        //DatalogString = "Port IF Bandwidth Test";
        //DatalogString = "Raven Port HP Filter using Dragon = " + IF_freq.GetText() + "GHz  " ;
        DatalogString = "Port 180 MHz HP Filter IF Frequency = " + IF_freq.GetText() + " MHz  IF Level= "+ maxlevel+" dBm Input Level= "+RFLev+" dBm" ;
        
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut,22, 35, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        //cout<<IF_freq<<"       "<<AnalyzerMaxLevel<<"        "<<IF_Gain[i][2]<<endl;

    }
    date = DateTimeStamp();
    WriteSVArray(IF_Gain, Header, data_path + "/FilterTest_HighPass_"+ModuleSerialNum+"_"+".txt");
    // turn generators off
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    // Configure the LO generator
    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //cout<<"end"<<endl;


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}


//====================================

TMResultM Mux_Gain_Test (PinM spins, PinM mpins, BoolS OperInteractive)

{

    UnsignedS Brick = 3;
    UnsignedS MuxModule = 1;
    UnsignedS MuxChannel = 0;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 50e6;
    FloatS LevStart = -10;
    FloatS LevStop = -10;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 20;
    BoolS UseAnalyzer = false;
    BoolS pwrmeter = true;
    StringS folder = "05292019_Mux";


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 2000;
    FloatS2D FreqAndLimits, FreqAndLimits1dB ;
    FloatS EstGain =0; //Check with Wei
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    FloatS1D    rfFreqLevel(2);

    FloatS      MonitorWait = 1.0e-3;
    int         AnalyzerAddr = 18;
    double      AnalyzerMaxLevel=0.0;

    double      lastAnalyzerMaxLevel=0.0;
    StringS     testChan, sourceChan;
    STISTATUS status;

    IntS   arraySize = 16;
    StringS       testName;

    FloatS expectedLevel;   // This would be the ideal linear level

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_A, 0.0);

    const char* PathName[4] = { "RF PORT 1",
                                "RF PORT 2",
                                "RF PORT 3",
                                "RF PORT 4",
                              };
    BoolS1D channel(4);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");

    for (int MuxPort = 0; MuxPort  < 4; ++MuxPort)

    {


        StringS Path = PathName[MuxPort];

        switch(MuxPort) {

        case 0 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_10";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_1, 0.0, false);
            channel[0]=true;
            channel[1]=false;
            channel[2]=false;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 1 :
            spins = "Slot229_RF_8";;
            mpins = "Slot229_RF_4";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_2, 0.0, false);
            channel[0]=false;
            channel[1]=true;
            channel[2]=false;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 2 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_6";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_3, 0.0, false);
            channel[0]=false;
            channel[1]=false;
            channel[2]=true;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 3 :
            spins = "Slot229_RF_8";
            mpins = "Slot229_RF_16";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_4, 0.0, false);
            channel[0]=false;
            channel[1]=false;
            channel[2]=false;
            channel[3]=true;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;

        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        //RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        //RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 10);
        //RFDIAG.SetPortSrcInputDSA(Brick, Module, RF_PORT_SRC_MODE_A, 0);

        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SelectSetup("MySetup");
        RF.SetSource (spins, LevStart , FreqStart);
        RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(1);

        FloatM power, simdata;
        FloatM msrPwr;


        STISTATUS status;
        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

        IntS StepNum = (LevStop-LevStart)/LevStep+1;
        IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

        //IntS m, n=0;


        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        FloatS1D rfFreqLevel(2);
        double AnalyzerMaxLevel;
        int AnalyzerAddr = 18;

        IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

        FloatS2D PowerSweep(FreqStepNum, 4);
        FloatS2D P1dB(FreqStepNum, 2);

        StringS1D PowerSweepHeader(4);
        StringS1D P1dBHeader(2);

        PowerSweepHeader[0]="Input Level (dBm)";
        PowerSweepHeader[1]="Output Level (dBm)";
        PowerSweepHeader[2]="Gain (dB)";
        PowerSweepHeader[3]="Generator Level (dBm)";

        P1dBHeader[0]="Frequency (GHz)";
        P1dBHeader[1]="P1dBOut (dBm)";

        IntS i=0; //frequency index
        IntS j=0; //power index
        IntS p=0;
        IntS jj=0;
        FloatS Level;
        FloatS InputLevel;
        FloatS FreqInName;
        FloatS Delta;
        FloatS Frequency;
        //FloatS CalFactor_cab1;
        //FloatS CalFactor_cab2;

        for(i=0; i<FreqStepNum; i=i+1)
        {
            Frequency = FreqStart + (i*FreqStep);
            /*//now locate the correct cal factor for both cable
            for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
            {
                if(Frequency == SrcInCableCal[jj][0])
                {   CalFactor_cab1 = SrcInCableCal[jj][2];
                    CalFactor_cab2 = SrcOutCableCal[jj][2];
                    jj=m;
                }

                else
                {
                    if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                    {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                        CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                        jj=m;
                    }
                }
            }*/
            //after getting the cal factor, start the measure

            //j=0;   //this is the level index, it should be 0 before any level loop

            rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
            for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
            {
                rfFreqLevel[1]=Level;
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
                RF.SetSource (spins, Level , rfFreqLevel[0]);
                //  RF.SelectSetup("MySetup");
                RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
                RF.Prepare();
                TIME.Wait(25ms);
                if(UseAnalyzer)
                {
                    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                    TIME.Wait(1ms);

                    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

                    if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                }

                else
                {
                    RF.StartMeasure(mpins);
                    RF.ReadPower(mpins, power, simdata);
                }
                msrPwr = power;

                //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

                FloatS tempGain, tempInput, tempOut;

                PowerSweep[i][0]=Frequency;
                //PowerSweep[i][1]=AnalyzerMaxLevel - SrcOutCableCal[i][2] + Pad;   //Calculate the output power at the module
                PowerSweep[i][1]= msrPwr[SITE_1];
                PowerSweep[i][2]=PowerSweep[i][1] - Level;   //Calculate the gain
                PowerSweep[i][3]=Level;   //Generator level

                tempOut = PowerSweep[i][2];
                tempInput = PowerSweep[i][0];

                //cout<<Level<<"   "<<PowerSweep[j][1]<<"   "<<PowerSweep[j][2]<<endl;

                FloatS Freq = rfFreqLevel[0]/1e9;
                MuxChannel = MuxPort +1;
                
                FreqAndLimits = ReadSVArray(folderPath +"../Limits/Mux_Gain_Limits.txt");
                //FreqAndLimits1dB = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Mux_P1dB_Limits.txt");

                DatalogString = StringS(PathName[MuxPort]) + " Gain at " + Freq.GetText() + " GHz Input Power = " + tempInput + "dBm";
                DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                //DLOG.Value(tempOut, -3, 3, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

                //i=i+1;

            } //LevelSweep

           //now find P1dB

            /*for(p=3; p<j-1; p=p+1)
            {
                Delta = (PowerSweep[p+1][1]-PowerSweep[p][1])/LevStep;

                if(Delta<0.7)
                {
                    FloatS P1dBc;
                    P1dB[i][0]=rfFreqLevel[0]/1e9;
                    P1dB[i][1]=PowerSweep[p+1][1];
                    //cout<<"P1dB= "<<P1dB[i][1]<<" dB"<<endl;
                    DatalogString1 = "P1dB Compression_" + FreqInName.GetText() + " GHz";
                    P1dBc = P1dB[i][1];
                    DLOG.Value(P1dBc, FreqAndLimits1dB[i][1], FreqAndLimits1dB[i][2], "dB", DatalogString1, UTL_VOID, Test_Failed, ++TNum);

                    p=j-1;
                }

            }*/

//     if(P1dB[i][1] == PowerSweep[j-1][1])
//     {cout<<"Warning! Might not have compressed"<<endl;}

        } //FreqSweep
        
    FreqInName = rfFreqLevel[0]/1e9;

    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum;

    WriteSVArray(PowerSweep, PowerSweepHeader, data_path + "/Mux_Gain_Test"+OutputFileName+"_J"+MuxChannel.GetText()+"_"+".txt");
 

        //date = DateTimeStamp();
        //OutputFileName = ModuleSerialNum;

        //StringS test = MuxChannel.GetText();

        //WriteSVArray(P1dB, P1dBHeader, "/u/rmzaouak/RavenData/"+folder+"/Mux_P1dB_J"+MuxChannel.GetText()+"_"+OutputFileName+".txt");


    }  //PortSweep
    
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

//====================================

void TwoPortVectorMsr(PinM P1, PinM P2, FloatS Level, IntS AvgNum)

{
   //RF.OpenAutoCalLoadBoard();
   //RF.ConnectAutoCalLoadBoard(P1, P2, RF_AUTOCAL_THRU);
   FloatS ResBand=1000;
   StringS folder = "03072019";
   
   P1 = "Slot229_RF_8";
   P2 = "Slot229_RF_10";
   Level = -10;
   AvgNum = 1;
   PinML PinPair=P1.GetText()+"+"+P2.GetText();
   
   FloatS FreqStart=10.7e9;
   FloatS FreqStop=14.75e9;
   FloatS FreqStep=50e6;
   IntS StepNum=(FreqStop-FreqStart)/FreqStep+1;
   
   IntS i, j, p;
   FloatS Frequency;
   
   RF.DefineSetup ("MySetup", P1, P2, RF_MEASURE_VECTOR);
   RF.ResolveSetup("MySetup");
   RF.SelectSetup ("MySetup");
   RF.SetMeasure2PortVector (P1, P2, -10.0dBm, 10.7GHz, 1kHz, 1);
   RF.Prepare();
   
   FloatM2D My2PortData, My2PortSimData;
   FloatS2D My2PortDataS;
   FloatS2D Data(StepNum, 13);
   StringS1D Header(13);
   Header[0]="Frequency";
   Header[1]="S11_Real";
   Header[2]="S11_Imag";
   Header[3]="S12_Real";
   Header[4]="S12_Imag";
   Header[5]="S21_Real";
   Header[6]="S21_Imag";
   Header[7]="S22_Real";
   Header[8]="S22_Imag";
   
   Header[9]="S11_LOG";
   Header[10]="S12_LOG";
   Header[11]="S21_LOG";
   Header[12]="S22_LOG";
   
   for (i=0; i<StepNum; i=i+1)
    {
     Frequency = FreqStart+i*FreqStep;
     Data[i][0]=Frequency;
     
     RF.SetMeasure2PortVector (P1, P2, Level, Frequency, ResBand, AvgNum);
     RF.Prepare();
     RF.StartMeasure (PinPair);
     
     RF.Read2PortVector (P1, P2, RF_VECTOR_CARTESIAN, My2PortData, My2PortSimData);
     My2PortDataS=My2PortData[SITE_1];
     
      for(j=0; j<8; j=j+1)
      {
        Data[i][j+1]=My2PortDataS[0][j];

       }
     
     RF.Read2PortVector (P1, P2, RF_VECTOR_LOG_POLAR, My2PortData, My2PortSimData);
     My2PortDataS=My2PortData[SITE_1];
     
     p=9;
     for(j=0; j<8; j=j+2)
      {
        Data[i][p]=My2PortDataS[0][j];
        p=p+1;

       }
    
    }
   
   //WriteSVArray(Data, Header, "/u/rmzaouak/RavenData/"+folder+"/S21"+".txt");

   //WriteSVArray(Data, Header, "/u/wyu/projects/raven/data/20190304/P2P4path.txt");


}

TMResultM Mux_Isolation_Test (PinM spins, PinM mpins, BoolS OperInteractive)

{

    UnsignedS Brick = 3;
    UnsignedS MuxModule = 1;
    UnsignedS MuxChannel = 0;
    FloatS FreqStart = 10.7e9;
    FloatS FreqStop = 14.7e9;
    FloatS FreqStep = 50e6;
    FloatS LevStart = -10;
    FloatS LevStop = -10;
    FloatS LevStep = 1;
    FloatS Pad = 0;
    FloatS AnaRefLev = 20;
    BoolS UseAnalyzer = false;
    BoolS pwrmeter = true;
    StringS folder = "05292019_Mux";


    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 3000;
    FloatS2D FreqAndLimits, FreqAndLimits1dB ;
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path
    FloatS EstGain =0; //Check with Wei


    FloatS1D    rfFreqLevel(2);

    FloatS      MonitorWait = 1.0e-3;
    int         AnalyzerAddr = 18;
    double      AnalyzerMaxLevel=0.0;

    double      lastAnalyzerMaxLevel=0.0;
    StringS     testChan, sourceChan;
    STISTATUS status;

    IntS   arraySize = 16;
    StringS       testName;

    FloatS expectedLevel;   // This would be the ideal linear level

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);


    //Set Mux module path
    RFDIAG.SetMuxInput(Brick, MuxModule, RF_MUX_INPUT_A, 0.0);

    const char* PathName[4] = { "RF PORT 1",
                                "RF PORT 2",
                                "RF PORT 3",
                                "RF PORT 4",
                              };
    BoolS1D channel(4);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");

    for (int MuxPort = 0; MuxPort  < 2; ++MuxPort)

    {


        StringS Path = PathName[MuxPort];

        switch(MuxPort) {

        case 0 :
            spins = "Slot229_RF_10";
            mpins = "Slot229_RF_4";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_1, 0.0, false);
            channel[0]=true;
            channel[1]=true;
            channel[2]=false;
            channel[3]=false;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;
        case 1 :
            spins = "Slot229_RF_6";;
            mpins = "Slot229_RF_16";
            //RFDIAG.SetMuxOutput(Brick, MuxModule, RF_PORT_2, 0.0, false);
            channel[0]=false;
            channel[1]=false;
            channel[2]=true;
            channel[3]=true;
            RFDIAG.SetMuxOutput(Brick, MuxModule, channel, 0.0, true); //set the output channels
            break;

        }

        if(OperInteractive) {
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result) {
                DLOG.Text("Program Quit by Operator\n");
                testResult= TM_NOTEST;
                return testResult;
            }
        }

        //RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
        //RFDIAG.SetPortSrcOutput(Brick, Module, pNumber, 10);
        //RFDIAG.SetPortSrcInputDSA(Brick, Module, RF_PORT_SRC_MODE_A, 0);

        RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
        RF.DefineSetup("MySetup", mpins, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        //RF.SetPathMode (spins, RF_PATH_NORMAL);
        RF.SelectSetup("MySetup");
        RF.SetSource (spins, LevStart , FreqStart);
        RF.SetMeasure (mpins, RF_SCALAR, LevStart+EstGain, FreqStart, 5000, 1, RF_AVERAGE_UTP);
        RF.Prepare();
        TIME.Wait(1);

        FloatM power, simdata;
        FloatM msrPwr;


        STISTATUS status;
        RFGeneratorS RFGeneratorID = RF_GENERATOR_2;
        RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

        IntS StepNum = (LevStop-LevStart)/LevStep+1;
        IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

        //FloatS2D SrcInCableCal, SrcOutCableCal;
        //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
        //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");

        //IntS m, n=0;


        //m=SrcInCableCal.GetSize(2);   //rows
        //n=SrcInCableCal.GetSize(1);   //Columns

        FloatS1D rfFreqLevel(2);
        double AnalyzerMaxLevel;
        int AnalyzerAddr = 18;

        IntS PowerStepNum=(LevStop-LevStart)/LevStep+1;

        FloatS2D PowerSweep(FreqStepNum, 4);
        FloatS2D P1dB(FreqStepNum, 2);

        StringS1D PowerSweepHeader(4);
        StringS1D P1dBHeader(2);

        PowerSweepHeader[0]="Input Level (dBm)";
        PowerSweepHeader[1]="Output Level (dBm)";
        PowerSweepHeader[2]="Gain (dB)";
        PowerSweepHeader[3]="Generator Level (dBm)";

        P1dBHeader[0]="Frequency (GHz)";
        P1dBHeader[1]="P1dBOut (dBm)";

        IntS i=0; //frequency index
        IntS j=0; //power index
        IntS p=0;
        IntS jj=0;
        FloatS Level;
        FloatS InputLevel;
        FloatS FreqInName;
        FloatS Delta;
        FloatS Frequency;
        //FloatS CalFactor_cab1;
        //FloatS CalFactor_cab2;

        for(i=0; i<FreqStepNum; i=i+1)
        {
            Frequency = FreqStart + (i*FreqStep);
            /*//now locate the correct cal factor for both cable
            for (jj=1; jj<m; jj=jj+1)      //finding the correct cal factor
            {
                if(Frequency == SrcInCableCal[jj][0])
                {   CalFactor_cab1 = SrcInCableCal[jj][2];
                    CalFactor_cab2 = SrcOutCableCal[jj][2];
                    jj=m;
                }

                else
                {
                    if (SrcInCableCal[jj-1][0]<Frequency && Frequency<SrcInCableCal[jj][0])
                    {   CalFactor_cab1 =0.5*(SrcInCableCal[jj][2]+SrcInCableCal[jj-1][2]);
                        CalFactor_cab2 =0.5*(SrcOutCableCal[jj][2]+SrcOutCableCal[jj-1][2]);
                        jj=m;
                    }
                }
            }*/
            //after getting the cal factor, start the measure

            //j=0;   //this is the level index, it should be 0 before any level loop

            rfFreqLevel[0] = Frequency; // pass the frequency to the generator setting vector
            for(Level=LevStart; Level<=LevStop; Level=Level+LevStep)
            {
                rfFreqLevel[1]=Level;
                //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
                RF.SetSource (spins, Level , rfFreqLevel[0]);
                //  RF.SelectSetup("MySetup");
                RF.SetMeasure (mpins, RF_SCALAR, Level+EstGain, rfFreqLevel[0], 5000, 1, RF_AVERAGE_UTP);
                RF.Prepare();
                TIME.Wait(25ms);
                if(UseAnalyzer)
                {
                    status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, rfFreqLevel[0]);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, rfFreqLevel[0]-1e6, rfFreqLevel[0]+1e6);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

                    status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);
                    if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

                    TIME.Wait(1ms);

                    status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, rfFreqLevel[0]);

                    if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
                }

                else
                {
                    RF.StartMeasure(mpins);
                    RF.ReadPower(mpins, power, simdata);
                }
                msrPwr = power;

                //InputLevel=Level+SrcInCableCal[i][2];  //Calculate the input level at the DUT plane

                FloatS tempGain, tempInput, tempOut;

                PowerSweep[i][0]=Frequency;
                //PowerSweep[i][1]=AnalyzerMaxLevel - SrcOutCableCal[i][2] + Pad;   //Calculate the output power at the module
                PowerSweep[i][1]= msrPwr[SITE_1];
                PowerSweep[i][2]=PowerSweep[i][1] - Level;   //Calculate the gain
                PowerSweep[i][3]=Level;   //Generator level

                tempOut = PowerSweep[i][2];
                tempInput = PowerSweep[i][0];

                //cout<<Level<<"   "<<PowerSweep[j][1]<<"   "<<PowerSweep[j][2]<<endl;

                FloatS Freq = rfFreqLevel[0]/1e9;
                MuxChannel = MuxPort +1;
                
                FreqAndLimits = ReadSVArray(folderPath + "../Limits/Mux_isolation_Limits.txt");
                //FreqAndLimits1dB = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Mux_P1dB_Limits.txt");

                DatalogString = StringS(PathName[MuxPort]) + " Isolation " + Freq.GetText() + " GHz Input Power = " + tempInput + "dBm";
                DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);
                //DLOG.Value(tempOut, -3, 3, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

                //i=i+1;

            } //LevelSweep

           //now find P1dB

            /*for(p=3; p<j-1; p=p+1)
            {
                Delta = (PowerSweep[p+1][1]-PowerSweep[p][1])/LevStep;

                if(Delta<0.7)
                {
                    FloatS P1dBc;
                    P1dB[i][0]=rfFreqLevel[0]/1e9;
                    P1dB[i][1]=PowerSweep[p+1][1];
                    //cout<<"P1dB= "<<P1dB[i][1]<<" dB"<<endl;
                    DatalogString1 = "P1dB Compression_" + FreqInName.GetText() + " GHz";
                    P1dBc = P1dB[i][1];
                    DLOG.Value(P1dBc, FreqAndLimits1dB[i][1], FreqAndLimits1dB[i][2], "dB", DatalogString1, UTL_VOID, Test_Failed, ++TNum);

                    p=j-1;
                }

            }*/

//     if(P1dB[i][1] == PowerSweep[j-1][1])
//     {cout<<"Warning! Might not have compressed"<<endl;}

        } //FreqSweep
        
    FreqInName = rfFreqLevel[0]/1e9;

    date = DateTimeStamp();
    OutputFileName = ModuleSerialNum;

    WriteSVArray(PowerSweep, PowerSweepHeader, data_path + "/Mux_Isolation_Test"+OutputFileName+"_J"+MuxChannel.GetText()+"_"+".txt");
 

        //date = DateTimeStamp();
        //OutputFileName = ModuleSerialNum;

        //StringS test = MuxChannel.GetText();

        //WriteSVArray(P1dB, P1dBHeader, "/u/rmzaouak/RavenData/"+folder+"/Mux_P1dB_J"+MuxChannel.GetText()+"_"+OutputFileName+".txt");


    }  //PortSweep
    
    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}

//====================================



void RelayControlRaven()
{
//PinML MyOviPins = "OVI1+OVI2+OVI3+OVI4+OVI5+OVI6+OVI7+OVI8";
//PinML MyOviCbits = "OVICBIT1+OVICBIT2+OVICBIT3+OVICBIT4+OVICBIT5+OVICBIT6+OVICBIT7+OVICBIT8"; 
StringS testSlot ;
StringS testerType= SYS.GetTestHeadType();

PinML MyCbits ;

    if (testerType == "DMDx"){
        MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8";
        testSlot = "Slot0";}
    else if (testerType == "LX"){
        MyCbits = "Slot2_CBIT_1+Slot2_CBIT_2+Slot2_CBIT_3+Slot2_CBIT_4+Slot2_CBIT_5+Slot2_CBIT_6+Slot2_CBIT_7+Slot2_CBIT_8";
        testSlot = "Slot2";}

    //PinML MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8"; 

    //VI.Initialize(MyOviPins);
    CBIT.Open(MyCbits);		
    PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit1);
    PinM cbit5 = testSlot+"_CBIT_5";
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit5);  
}


void RelayControlDragon()
{
//PinML MyOviPins = "OVI1+OVI2+OVI3+OVI4+OVI5+OVI6+OVI7+OVI8";
//PinML MyOviCbits = "OVICBIT1+OVICBIT2+OVICBIT3+OVICBIT4+OVICBIT5+OVICBIT6+OVICBIT7+OVICBIT8"; 
StringS testSlot ;
StringS testerType= SYS.GetTestHeadType();

PinML MyCbits ;

    if (testerType == "DMDx"){
        MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8";
        testSlot = "Slot0";}
    else if (testerType == "LX"){
        MyCbits = "Slot2_CBIT_1+Slot2_CBIT_2+Slot2_CBIT_3+Slot2_CBIT_4+Slot2_CBIT_5+Slot2_CBIT_6+Slot2_CBIT_7+Slot2_CBIT_8";
        testSlot = "Slot2";}

    //PinML MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8"; 

    //VI.Initialize(MyOviPins);
    CBIT.Open(MyCbits);		
    PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit1);
    PinM cbit6 = testSlot+"_CBIT_6";
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit6);

}


void RelayControlMux()
{
//PinML MyOviPins = "OVI1+OVI2+OVI3+OVI4+OVI5+OVI6+OVI7+OVI8";
//PinML MyOviCbits = "OVICBIT1+OVICBIT2+OVICBIT3+OVICBIT4+OVICBIT5+OVICBIT6+OVICBIT7+OVICBIT8"; 
StringS testSlot ;
StringS testerType= SYS.GetTestHeadType();

PinML MyCbits ;

    if (testerType == "DMDx"){
        MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8";
        testSlot = "Slot0";}
    else if (testerType == "LX"){
        MyCbits = "Slot2_CBIT_1+Slot2_CBIT_2+Slot2_CBIT_3+Slot2_CBIT_4+Slot2_CBIT_5+Slot2_CBIT_6+Slot2_CBIT_7+Slot2_CBIT_8";
        testSlot = "Slot2";}

    //PinML MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8"; 

    //VI.Initialize(MyOviPins);0
    CBIT.Open(MyCbits);		
    PinM cbit2 = testSlot+"_CBIT_2";   //1.9 MHz LPF
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit2);
    PinM cbit7 = testSlot+"_CBIT_7";
    //CBIT.Open(MyCbits);
    CBIT.Close(cbit7);

}

TMResultM RavenPortSrcDSAtestNew(BoolS OperInteractive)

{
    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 2;
    FloatS Freq = 14e9;
    FloatS Level = -20;
    FloatS AnaRefLev = 10;
    StringS folder = "05292019_Port";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM mpins="Slot229_RF_12";

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 200;
    StringS                 DatalogString = "", DatalogString1 = "";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;


    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    DLOG.Text("Connect  J1--> P14\n");
    DLOG.Text("         J3--> P2\n");
    DLOG.Text("         J4--> P12\n");
    DLOG.Text("         J5--> A2\n");
    DLOG.Text("         J3--> A4\n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }


    STISTATUS status;
    FloatS DSAStart=0;
    FloatS DSAStop=31.5;
    FloatS DSAStep=0.5;
    FloatS DSA=0;
    int AnalyzerAddr=18;

    IntS StepNum=(DSAStop-DSAStart)/DSAStep+1;
    IntS i=0;

    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    FloatS1D rfFreqLevel(2);

    //FloatS2D SrcInCableCal, SrcOutCableCal;
    //SrcInCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    //SrcOutCableCal=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcOut_Cal.txt");
    //FreqAndLimits = ReadSVArray("/u/rmzaouak/Raven_HVM_mod_test_bench/Limits/Port_Src_DSA_Limits.txt");

    //IntS m, n=0;
    //m=SrcInCableCal.GetSize(2);   //rows
    //n=SrcInCableCal.GetSize(1);   //Columns

    //FloatS CalFactor_cab1;
    //FloatS CalFactor_cab2;

    rfFreqLevel[0]=Freq;
    rfFreqLevel[1]=Level;
    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);

    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, Level , Freq);
    RF.SelectSetup("MySetup");
    RF.SetMeasure (mpins, RF_SCALAR, Level + 10, Freq, 5000, 1, RF_AVERAGE_UTP);
    RF.Prepare();


    FloatS2D data(StepNum, 3);
    StringS1D Header(3);
    Header[0]="DSA Setting (dB)";
    Header[1]="Output Power (dBm)";
    Header[2]="Measured Step (dB)";


    //now set the src path to port1 and sweep the src in DSA and port1 DSA.
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, port, 0.0);

    double AnalyzerMaxLevel;
    FloatM power;
    FloatM powersim;



    for(i=0; i<StepNum; i=i+1)
    {
        DSA=DSAStart+i*DSAStep;
        RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, DSA, false);  //program the DSA at the port src input

        if(UseAnalyzer)
        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, Freq);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, Freq-1e6, Freq+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);

            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);

            TIME.Wait(500ms);

            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, Freq);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }
        else
        {   RF.StartMeasure(mpins);
            RF.ReadPower(mpins, power, powersim);
            AnalyzerMaxLevel=power[SITE_1];
        }

        data[i][0]=DSA;
        data[i][1]=AnalyzerMaxLevel;
        FloatS maxlevel = AnalyzerMaxLevel;
        if (i==0)
        {   data[i][2]=-DSAStep;
        }
        else
        {   data[i][2]=data[i][1]-data[i-1][1];
        }
        FloatS tempOut;
        tempOut = data[i][2];
        DatalogString = "Port Source DSA Step = " + DSAStep.GetText() + " Measured Level= " + maxlevel.GetText()+ " dBm " + " Reference Level= "+ Level.GetText()+" dBm";
        DLOG.Value(tempOut, -0.75, -0.325, "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "V", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //cout<<DSA<<"   "<<data[i][1]<<"   "<<data[i][2]<<endl;

    }

    date = DateTimeStamp();
    //WriteSVArray(data, Header, "/u/rmzaouak/RavenData/"+folder+"/DSAsweep_SrcIn_"+ModuleSerialNum+"_"+".txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}

TMResultM RavenHVMMuxMonitor(BoolS OperInteractive)

// The measurement congiguration depends upon the cal files.

{
    UnsignedS Brick = 3;
    UnsignedS Module = 1;
    IntS mode = 4;
    IntS port = 1;
    FloatS FreqStart = 12.7e9;
    FloatS FreqStop = 12.7e9;
    FloatS FreqStep = 100e6;
    FloatS RFLevel = -50;
    FloatS IF_Frequency = 1.101e6;
    FloatS LOPwr = 1;
    FloatS InputPad = 0;
    FloatS AnaRefLev = 20;
    FloatS SrcInDSA =  0;
    FloatS DUTDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    FloatS IFDSA = 0;
    StringS folder = "06192019_Port";
    BoolS HighSideLO = true;
    BoolS UseAnalyzer = false;
    FloatS tempOut;

    FloatS2D MonReadings(2, 12);
    StringS1D Header(12);

    Header[0]="RF_MUX_TEMP_1";
    Header[1]="RF_MUX_VDD_AMP_1";
    Header[2]="RF_MUX_VDD_AMP_1";
    Header[3]="P2V7";
    Header[4]="P3V3_B2";
    Header[5]="P3V3_B2";
    Header[6]="LO_AMP1_U91";
    Header[7]="LO_AMP2_U99";
    Header[8]="IF_AMP1_U88";
    Header[9]="IF_AMP2_U89";
    Header[10]="VDD_U93";
    Header[11]="TEMP5";

    IntS FreqStepNum = (FreqStop-FreqStart)/FreqStep+1;

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 100;

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS SRCMonitor;
    FloatS LOMonitor;
    FloatS IFMonitor;
    FloatS delta;
    FloatS MonitorWait = 1e-3;

    RFGeneratorS DRFGeneratorID = RF_GENERATOR_1;    //RF Src generator
    RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);


    DatalogString = "Raven HVM MUX Monitor";

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //RFDIAG.SendGeneratorCommand(DRFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFDIAG.ProbeTestModule();
    RFDIAG.ProbeTestModule();
    
    RelayControlMux();

    Globals::GetEepromIdMux(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);
    
    //DLOG.Text("Connect  J1--> P14\n");
    //DLOG.Text("         J3--> P2\n");
    //DLOG.Text("         J4--> P12\n");
    //DLOG.Text("         J5--> A2\n");
    DLOG.Text(" ");

    MonReadings[0][0]=RFDIAG.ReadMuxMonitor(Brick, Module, RF_MUX_TEMP_1);
    MonReadings[1][0]=7;
    tempOut = MonReadings[0][0];
    DLOG.Value(tempOut, 10, 50, " C", "RF_MUX_TEMP_1", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][1]=RFDIAG.ReadMuxMonitor(Brick, Module, RF_MUX_VDD_AMP1);
    MonReadings[1][1]=5;
    tempOut = MonReadings[0][1];
    DLOG.Value(tempOut, 0.073, 0.102, " A", "RF_MUX_VDD_AMP_1", UTL_VOID, Test_Failed, ++TNum);

    MonReadings[0][1]=RFDIAG.ReadMuxMonitor(Brick, Module, RF_MUX_VDD_AMP2);
    MonReadings[1][1]=2.7;
    tempOut = MonReadings[0][1];
    DLOG.Value(tempOut, 0.073, 0.102, " A", "RF_MUX_VDD_AMP_2", UTL_VOID, Test_Failed, ++TNum);

    STISTATUS status;
    StringS filename_mode;
    IntS pNumber;
    FloatS2D FreqAndLimits;
    FloatM HighLimit, LowLimit;

    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }


    //date = DateTimeStamp();
    //WriteSVArray(MonReadings, Header, "/u/rmzaouak/RavenData/"+folder+"/MonitorReadings_"+ModuleSerialNum+".txt");

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);


}

/******************************************************/

//===================================

TMResultM   LPFilter_Dragon(BoolS OperInteractive)

{   //This program sweeps the LO freq. THe RF frequency and level are fixed

    IntS Brick = 3;
    IntS Module = 1;
    IntS port = 1;
    IntS ModInput = 1;
    IntS ModSupportChannel = 1;
    IntS ChannelPort = 1;
    FloatS RFFreq = 14.75e9;
    FloatS RFLev = -50;
    FloatS IFFreqStart = 10e6;
    FloatS IFFreqStop = 80e6;
    FloatS IFFreqStep = 2e6;
    FloatS LOLev = 1;
    FloatS AnaRefLev = 20;
    FloatS IFDSA = 0;
    FloatS VecDSA =  0;
    BoolS Gain1 = true;
    BoolS Gain2 = false;
    StringS folder = "05292019_Port";
    StringS SNnum = "11223334";
    BoolS UseAnalyzer = false;
    PinM spins="Slot229_RF_2";
    PinM lopins="Slot228_RF_7";
    PinM mpins="Slot228_RF_1";
    //PinML dspPin = "Slot12_DIG_1";
    PinML dspPin = "Slot11_DIG_1";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 15000;
    StringS                 DatalogString = "", DatalogString1 = "";

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    StringS date;
    StringS OutputFileName;
    FloatS2D FreqAndLimits;
    FloatM power, simdata;
    
    RelayControlDragon();

    Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    //DLOG.Text("Connect RF Generator to J3.\n");
    //DLOG.Text("Connect LO Generator to J6.\n");
    //DLOG.Text("Connect Spectrum Analyzer to J5.\n");
    DLOG.Text(" \n");


    if(OperInteractive) {
        std::string message;
        IntS Result = PromptUserForOk(message);
        if(!Result) {
            DLOG.Text("Program Quit by Operator\n");
            testResult= TM_NOTEST;
            return testResult;
        }
    }

    STISTATUS status;
    IntS StepNum=((IFFreqStop-IFFreqStart)/IFFreqStep)+1;
    FloatS LOFreq=(RFFreq+IFFreqStart)/2;

    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    RFDIAG.SetPortRcv(Brick, Module, port, RF_PORT_RCV_MODE_INCIDENT, 0.0, false, true, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_LP_45MHZ, 0.0);
    RFDIAG.SetPortSrcInput(Brick, Module, RF_PORT_SRC_MODE_A, 0.0, false);
    RFDIAG.SetPortSrcOutput(Brick, Module, 1, 0.0);
    
    
    PinM mpin = "Slot229_RF_14";
    IntS Brick2=RFDIAG.GetBrick(mpin);
    IntS Module2=RFDIAG.GetPortModule(mpin);
    IntS Port2 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick2, Module2, Port2, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    mpin = "Slot229_RF_12";
    IntS Brick3=RFDIAG.GetBrick(mpin);
    IntS Module3=RFDIAG.GetPortModule(mpin);
    IntS Port3 = RFDIAG.GetPortModuleOutPort(mpin);
    RFDIAG.SetPortRcv(Brick3, Module3, Port3, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, Gain1, Gain2, UTL_VOID, false, false, false, UTL_VOID, IFDSA, RF_PORT_FILTER_BYPASS, VecDSA);

    // RFGeneratorS RFGeneratorID = RF_GENERATOR_2;    //RF Src generator
    //  RFGeneratorS LOGeneratorID = RF_GENERATOR_5;    // LO generator

    FloatS2D IF_Gain(StepNum, 3);
    StringS1D Header(3);
    Header[0]="IF Freq";
    Header[1]="IF Lev";
    Header[2]="Gain";

    FloatS2D RFSrc;
    RFSrc=ReadSVArray("/u/wyu/projects/raven/data/RavenCal/Raven_SrcIn_Cal.txt");
    FreqAndLimits = ReadSVArray(folderPath +"../"+ "Limits/Port_Filter_LP_45MHz_limits.txt");
    IntS m, n;
    m=RFSrc.GetSize(2);      //Define the loop steps
    n=RFSrc.GetSize(1);
    FloatS CalFactor;

    IntS i=0;
    FloatS1D rfFreqLevel(2);
    rfFreqLevel[0]=RFFreq;
    rfFreqLevel[1]=RFLev;
    FloatS1D loFreqLevel(2);
    loFreqLevel[0]=LOFreq;
    loFreqLevel[1]=LOLev;

    //RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, rfFreqLevel);
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_ON);

    //DSP.Initialize(dspPin);
    //RF.Initialize();
    //DSP.Connect(dspPin, DSP_TO_COAX2, DSP_MODE_SE); // original code
    //DSPDIAG.CloseRelay(dspPin[0],0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)
    //DSPDIAG.CloseRelay(dspPin[0],0x064);
    //DSP.SetDUTImpedance(dspPin ,50);

//    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
//    // RF.DefineSetup("MySetup", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
//    RF.ResolveSetup("MySetup");
//    RF.SelectSetup("MySetup");
//    RF.SetPathMode (spins, RF_PATH_NORMAL);
//    //RF.SetPathMode (lopins, RF_PATH_NORMAL);
//    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);
//    //RF.SetSource (lopins, loFreqLevel[1],loFreqLevel[0]);
//    RF.Prepare();
//    
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN); 
    RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    RF.SetPathMode (spins, RF_PATH_NORMAL);
    RF.SetSource (spins, rfFreqLevel[1], rfFreqLevel[0]);

    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
//    RF.DefineSetup("MyDSetup", mpins, RF_MEASURE);
//    RF.ResolveSetup("MyDSetup");
//    RF.SelectSetup("MyDSetup");
//    RF.SetMeasure (mpins, RF_SCALAR, 0, 1e7, 1000, 32, RF_AVERAGE_UTP);
//    RF.Prepare();
//    TIME.Wait(0.1);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RF.DefineSetup("MyDMSetup", mpins, RF_MEASURE);
    RF.ResolveSetup("MyDMSetup");
    RF.SelectSetup("MyDMSetup");
    RF.SetMeasure (mpins, RF_SCALAR, 0, 1e9, 1000, 32, RF_AVERAGE_UTP);
  
    RF.DefineSetup("MyDSSetup", lopins, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MyDSSetup");
    RF.SelectSetup("MyDSSetup");
    RF.SetSource (lopins, LOLev, LOFreq);
    TIME.Wait(0.1);
    //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
    
    RF.Prepare();

    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
    //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);

    int  AnalyzerAddr = 18;     //This is the spectrum analyzer address.
    double AnalyzerMaxLevel;
    FloatS IF_freq;
    i=0;

    for (i=0; i<StepNum; i=i+1)

    {   IF_freq=IFFreqStart+i*IFFreqStep;
        LOFreq=(RFFreq+IF_freq)/2;
        loFreqLevel[0]=LOFreq;
        //RF.SetSource (lopins, loFreqLevel[1],loFreqLevel[0]);

        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        //RF.Prepare();

        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        RF.SelectSetup("MyDMSetup");
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        
        if(IF_freq>=600MHz)
                            {
                            
                                   RF.SetMeasure(mpins ,RF_SCALAR, 0, IF_freq,1e3);
                            }else
                            {
                                FloatM LoOffset = 1.125e6;
                                FloatS sampleRate = 3.2768MHz;
                                FloatS FF = 0.1KHz;
                                UnsignedS numSamples = sampleRate/FF;
                                FloatS dspFiltFreq = 200MHz;
                                RF.SetDigitizer (mpins,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                                RF.SetMeasureUser (mpins, RF_SCALAR, 0, IF_freq, LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);

                            
                            
                            }
        
        //RF.SetMeasure (mpins, RF_SCALAR, 0, IF_freq, 1000, 32, RF_AVERAGE_UTP);
        

        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        RF.SelectSetup("MyDSSetup");
        RF.SetSource (lopins, 0, LOFreq);
        //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
        
        RF.Prepare();
        

        //RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_FREQUENCY_AND_LEVEL, loFreqLevel);
        // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_ON);
        //TIME.Wait(GEN_SETTLING_TIME);

        if(UseAnalyzer)

        {
            status = Set_spectrum_analyzer_center_freq(AnalyzerAddr, IF_freq);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Center Freq. Status 0x%x\n", status);
            //   TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_freq_range(AnalyzerAddr, IF_freq-1e6, IF_freq+1e6);
            if(status != STISTATUS_OK) printf("Error Setting Analyzer Freq range. Status 0x%x\n", status);
            //  TIME.Wait(ANALYZER_WAIT);
            status = Set_spectrum_analyzer_ref_level(AnalyzerAddr, AnaRefLev);   //This should be decided carefully
            if(status != STISTATUS_OK) printf("Error Setting Analyzer ref level. Status 0x%x\n", status);
            TIME.Wait(500ms);
            status = Read_max_level_from_spectrum(AnalyzerAddr, &AnalyzerMaxLevel, IF_freq);

            if(status != STISTATUS_OK) printf("Error reading max level from analyzer %d. Status 0x%x \n", AnalyzerAddr, status);
        }

        else {
            //AnalyzerMaxLevel = dsptest_dual_raven(dspPin, 400e6, 1, false, IF_freq);
            //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF.StartMeasure(mpins);
            TIME.Wait(0.1);
            RF.ReadPower(mpins, power, simdata);
            AnalyzerMaxLevel=power[SITE_1];
            //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

            //std::cout<<IF_freq<<"   "<<power<<std::endl;
        }

        IF_Gain[i][0]=IF_freq;
        IF_Gain[i][1]=AnalyzerMaxLevel;
        IF_Gain[i][2]=AnalyzerMaxLevel-RFLev;
        FloatS maxlevel = AnalyzerMaxLevel;
        
        FloatS tempOut;
        tempOut = IF_Gain[i][2];
        //DatalogString = "Port IF Bandwidth Test";
        //DatalogString = "Raven Port HP Filter using Dragon = " + IF_freq.GetText() + "GHz  " ;
        DatalogString = "Port 45 MHz LP Filter IF Frequency = " + IF_freq.GetText() + " MHz  IF Level= "+ maxlevel+" dBm Input Level= "+RFLev+" dBm" ;
        
        DLOG.Value(tempOut, FreqAndLimits[i][1], FreqAndLimits[i][2], "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);
        //DLOG.Value(tempOut,22, 35, "dBm", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        //cout<<IF_freq<<"       "<<AnalyzerMaxLevel<<"        "<<IF_Gain[i][2]<<endl;

    }
    date = DateTimeStamp();
    WriteSVArray(IF_Gain, Header, data_path + "/FilterTest_LowPass_"+ModuleSerialNum+"_"+".txt");
    // turn generators off
    // RFDIAG.SendGeneratorCommand(RFGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    // Configure the LO generator
    // RFDIAG.SendGeneratorCommand(LOGeneratorID, RF_GENERATOR_OUTPUT_OFF);
    //cout<<"end"<<endl;


    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);

}


//====================================
