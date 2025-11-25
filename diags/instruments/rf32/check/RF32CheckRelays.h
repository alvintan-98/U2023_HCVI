// Copyright (C) COHU 2025
// All Rights Reserved
#include "RF32Base.h"
#include "dsp/diag/DSPDiag.h"


class RF32CheckRelays : public RF32Base
{
    //SMC+ Functions
    BoolS DlogBool;
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameter

    //Test Functions
    void CheckDigHBRelays(PinML srcPins, PinML msrPins, FloatS soakTime);
    void CheckMSBRelays(PinML srcPins, PinML msrPins, FloatS soakTime);

    //Support Functions
    void SetMSBSwitchRegs(int brickNum, UnsignedS swReg1, UnsignedS swReg4);
    void FlipSwitch(PinML msrPin, unsigned int switches, unsigned int wes, bool open, int index);
    std::string ToBinary(unsigned int regVal);
    void CheckOverRange(PinML msrPorts);
    void DumpMSBSWRegs();
};

//Char Parameters
FloatS soakTime;
FloatS numLoops;

struct relayPaths
{
    FloatS freqS ;
    FloatS levelS;
    UnsignedS samples;
    FloatS sampleRate;
    UnsignedS avgs;
    FloatS diplexerFreq;
    FloatS ifFilterFreq;
    FloatS loOffset;
    FloatS digFilterFreq;
    RF_FILTER_TYPE filterType; 
    DSP_FILTER_TYPE dspFilter;
};



//DigHB Switch Register Bit Definitions
unsigned int CoaxA = 1;                 //Bit 0
unsigned int CoaxB = 2;                 //Bit 1
unsigned int CoaxAB = 4;                //Bit 2
unsigned int CoaxABwe = 8;              //Bit 3

unsigned int CoaxC = 16;                //Bit 4
unsigned int CoaxD= 32;                 //Bit 5
unsigned int CoaxCD = 64;               //Bit 6
unsigned int CoaxCDwe = 128;            //Bit 7

unsigned int FiltByPIn = 256;           //Bit 8
unsigned int FiltBP150In = 512;         //Bit 9
unsigned int FiltBP150Out = 1024;       //Bit 10
unsigned int FiltBP150we = 2048;        //Bit 11

unsigned int ADC250 = 4096;             //Bit 12
unsigned int ADC250_XFrmOutP = 8192;    //Bit 13
unsigned int ADC250_XFrmOutN = 16384;   //Bit 14
unsigned int ADC400 = 32768;            //Bit 15
unsigned int ADC400_XFrmOutP = 65536;   //Bit 16
unsigned int ADC400_XFrmOutN = 131072;  //Bit 17
unsigned int ADCwe = 262144;            //Bit 18

unsigned int FiltByPOut = 524288;       //Bit 19
unsigned int FiltBP300In = 1048576;     //Bit 20
unsigned int FiltBP300Out = 2097152;    //Bit 21
unsigned int ADC400DCCpl = 4194304;     //Bit 22
unsigned int ADC400DCSE = 8388602;      //Bit 23
unsigned int ADC400DCTP = 16777216;     //Bit 24 
unsigned int FiltBP300we = 33554432;    //Bit 25

const relayPaths paths[4] = 
{   // freqS, levelS, samples , sampleRate, avgs, diplexerFreq, ifFilterFreq, loOffset, digFilterFreq, IF Filter type, DSP Filter type 
    {1e9,   -9.0,  393216,   393.216e6,     16,    200e6,         200e6,       50e6,       1000e6,  RF_FILTER_LOW_PASS,  DSP_FILTER_BYPASS   }, //Bypass, 400Mhz ADC Path
    {1e9,   -6.0,  393216,   393.216e6,     16,    200e6,         200e6,      150e6,        150e6,  RF_FILTER_LOW_PASS,  DSP_FILTER_BANDPASS }, //150Mhz, 400Mhz ADC Path
    {1e9,    8.0,  393216,   393.216e6,     16,    200e6,         200e6,      220e6,        300e6,  RF_FILTER_LOW_PASS,  DSP_FILTER_BANDPASS }, //300Mhz, 400Mhz ADC Path
    {1e9,   -3.0,    4096,     4.096e6,     16,      7e6,           1e6,    1.101e6,       1000e6,  RF_FILTER_BAND_PASS, DSP_FILTER_BYPASS   }  //Bypass 250Mhz ADC Path

};

unsigned int OpenPaths[4][5] =
{ 
    {CoaxA, CoaxAB,  FiltByPIn, FiltByPOut, ADC400},  //Relays to open Bypass, 400Mhz ADC Path
    {CoaxA, CoaxAB,  FiltBP150In, FiltBP150Out, 0},   //Relays to open 150Mhz, 400Mhz ADC Path
    {CoaxA, CoaxAB,  FiltBP300In, FiltBP300Out, 0},   //Relays to open 300Mhz, 400Mhz ADC Path
    {CoaxA, CoaxAB,  FiltByPIn, FiltByPOut, ADC250}        //Relays to open 300Mhz, 250hz ADC Path
};

//StringS  refDes[Port][Path][SW]   
StringS  refDes[4][4][5]=
{
    {//Dig 1
        {"K001","K038", "K040", "K086", "K008"},      //ByPass 
        {"K001","K038", "K039", "K041", ""},          //150Mhz filter 
        {"K001","K038", "K004", "K005", ""},          //300Mhz Filter
        {"K001","K038", "K040", "K086", "K003"}       //250Mhz ADC
    },
   
   {//Dig 2
        {"K015","K020", "K022", "K009", "K031"}, //ByPass 
        {"K015","K020", "K027", "K023", ""}, //150Mhz filter 
        {"K015","K032", "K027", "K028", ""}, //300Mhz Filter
        {"K015","K020", "K022", "K009", "K025"}//250Mhz ADC
   },
   
   {//Dig 3
        {"K081","K079", "K077", "K007", "K075"},//ByPass 
        {"K081","K079", "K078", "K072", ""},//150Mhz filter 
        {"K081","K079", "K066", "K067", ""},//300Mhz Filter
        {"K081","K079", "K077", "K007", "K068"}//250Mhz ADC
    },
    {//Dig 4
        {"K060","K058", "K056", "K010", "K054"}, //ByPass 
        {"K060","K058", "K057", "K051", ""},    //150Mhz filter 
        {"K060","K058", "K045", "K046", ""},     //300Mhz Filter
        {"K060","K058", "K056", "K010", "K047"}  //250Mhz ADC
    }
};

unsigned int OpenWrEnables[4][5] =
{ 
    {CoaxABwe, CoaxABwe,  FiltBP150we, FiltBP300we, ADCwe},  //Relays to open Bypass, 400Mhz ADC Path Write enable 
    {CoaxABwe, CoaxABwe,  FiltBP150we, FiltBP150we, 0},      //Relays to open 150Mhz, 400Mhz ADC Path  Write enable 
    {CoaxABwe, CoaxABwe,  FiltBP300we, FiltBP300we, 0},      //Relays to open 300Mhz, 400Mhz ADC Path  Write enable 
    {CoaxABwe, CoaxABwe,  FiltBP150we, FiltBP300we, ADCwe}       //Relays to open 300Mhz, 250Mhz ADC Path  Write enable 
};

StringS OpenNames[4][5] = 
{
    {"CoaxA", "CoaxAB", "Bypass Filter In", "Filter Bypass Out", "ADC400Mhz"},
    {"CoaxA", "CoaxAB", "150Mhz Filter In", "150Mhz Filter Out", "0"},
    {"CoaxA", "CoaxAB", "300Mhz Filter In", "300Mhz Filter Out", "0"},
    {"CoaxA", "CoaxAB", "150Mhz Filter In", "150Mhz Filter Out", "ADC250Mhz"}
};

StringS pathNames[4] = {"Filter Bypass", "150Mhz Filter" , "300Mhz Filter",  "250Mhz ADC" };


// **********    MSB Reg Definitions
//MSB Switch Register 0. CPLD register address  0x030
unsigned int SysCoaxAB4      = 1;
unsigned int SysCoaxAB4We    = 2;
unsigned int SysCoaxAB3      = 4;
unsigned int SysCoaxAB3We    = 8;
unsigned int SysCoaxAB2      = 16;
unsigned int SysCoaxAB2We    = 32;
unsigned int SysCoaxAB1      = 64;
unsigned int SysCoaxAB1We    = 128;
unsigned int UserCoaxAB2     = 256;
unsigned int UserCoaxAB2We   = 512;
unsigned int UserCoaxAB1     = 1024;
unsigned int UserCoaxAB1We   = 2048;
unsigned int AnaMonB         = 4096;
unsigned int AnaMonBWe       = 8192;
unsigned int AnaMonA         = 16384;
unsigned int AnaMonAWe       = 32768;


unsigned int swReg0Wes = SysCoaxAB4We + SysCoaxAB3We + SysCoaxAB2We + SysCoaxAB1We;


//MSB Switch Register 4. CPLD register address  0x034
unsigned int GaliOut1   = 1;        //Select Gali output
unsigned int OpAmpOut1  = 2;        //Select Amp output
unsigned int GainInput1 = 4;        //Select Either 1 for OpAmp, 0 for Gali
unsigned int GainWE1    = 8;        //Write Enable
unsigned int GaliOut2   = 16;
unsigned int OpAmpOut2  = 32;
unsigned int GainInput2 = 64;
unsigned int GainWE2    = 128;
unsigned int GaliOut3   = 256;
unsigned int OpAmpOut3  = 512;
unsigned int GainInput3 = 1024;
unsigned int GainWE3    = 2048;
unsigned int GaliOut4   = 4096;
unsigned int OpAmpOut4  = 8192;
unsigned int GainInput4 = 16384;
unsigned int GainWE4    = 32768;

unsigned int swReg4Wes = GainWE1 + GainWE2 + GainWE3 + GainWE4;



unsigned int swMSBReg0[4][2][4] = 
{
    {
        {SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1We},
        {SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1 + SysCoaxAB1We, SysCoaxAB1We }   
    },   
    {
        {UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1We},   
        {UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1 + UserCoaxAB1We, UserCoaxAB1We},   

    },   
    {
        {SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2We},
        {SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2 + SysCoaxAB2We, SysCoaxAB2We } 
    },   
    {
        {UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2We},   
        {UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2 + UserCoaxAB2We, UserCoaxAB2We},   
    }   
};




unsigned swMSBReg4[4][2][4] =
{
    {       //Ref Path                      //Flip Input SW                    Flip Gali out         Back to ref path
        {GaliOut1 + GainWE1,                GainInput1 + GaliOut1 + GainWE1,  GainWE1,               GaliOut1 + GainWE1},
        {GainInput1 + OpAmpOut1 + GainWE1,  OpAmpOut1 + GainWE1,              GainInput1 + GainWE1,  GainInput1 + OpAmpOut1 + GainWE1}
    }, 
    {
        {GaliOut3 + GainWE3,                  GainInput3 + GaliOut3 + GainWE3,  GainWE3,               GaliOut3 + GainWE3},
        {GainInput3 + OpAmpOut3 + GainWE3,    OpAmpOut3 + GainWE3,              GainInput3 + GainWE3,  GainInput3 + OpAmpOut3 + GainWE3}
    }, 
    {
        {GaliOut2 + GainWE2,                 GainInput2 + GaliOut2 + GainWE2,  GainWE2,               GaliOut2 + GainWE2},
        {GainInput2 + OpAmpOut2 + GainWE2,   OpAmpOut2 + GainWE2,              GainInput2 + GainWE2,  GainInput2 + OpAmpOut3 + GainWE3}
    }, 
    {
        {GaliOut4 + GainWE4,                  GainInput4 + GaliOut4 + GainWE4,  GainWE4,               GaliOut4 + GainWE4},
        {GainInput4 + OpAmpOut4 + GainWE4,    OpAmpOut4 + GainWE4,              GainInput4 + GainWE4,  GainInput4 + OpAmpOut4 + GainWE4}
    }
}; 


//IC ref designators on the MSB Board 
 StringS  swRefDesMSB[4][2][4]=
    {
        {
            {"", "U64", "K009", "K002"},
            {"", "U64", "K010", "K002"} 
           
        },
        {

            {"", "U19", "K011", "K006"},
            {"", "U19", "K012", "K006"}
        },
        {
            {"", "U67", "K013", "K008"},
            {"", "U67", "K014", "K008"}

        },
        {
            {"", "U69","K015", "K007"},
            {"", "U69", "K016", "K007"}

        }
    };

 //Switch names same for all ports
StringS swNamesMSB[2][4]= 
{
    {"Gaili Path Reference", "Gaili Path, Open GainInput", "Gaili Path, Open Gali Output",  "Gaili Path, Open SysCoax"},
    {"OpAmp Path Reference", "OpAmp Path, Open GainInput", "OpAmp Path, Open OpAmp Output", "OpAmp Path, Open SysCoax"},

};


