// Copyright (C) LTX-Credence Corporation 2010-2023
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckAutoLoadBoard.cpp
// Description: REDDRAGON DCV source file
//


#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "DcvDlogControl.h"

#include "REDDRAGONCheckAutoLoadBoard.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "UnisonDlog.h"

#include "reddragon.h"

#include "support_lib/rf_support/rf32_autocal_utils.cpp" // todo dbm dbm hack hack
#include "support_lib/rf/rf32AutoCal_Switches.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


#include "arrayMetricsSV.h"

using namespace REDDRAGON;

static bool evenPortsAvailable = false;
static UnsignedS numBricks = 0;
static bool reddragonCalFixture = false;
static RFAutoCalTypeS fixtureType = RF_AUTOCAL_NONE;
static int brick1Slot = 0;
static int brick2Slot = 0;
static int brick1Chan = 0;
static int brick2Chan = 0;

static const unsigned int BrickSlotOffset_xseries = 227;
static const unsigned int BrickSlotOffset_phx     =  19;

//ALB Variations
static const int VAR00 = 0;
static const int VAR01 = 1;
static const int VAR10 = 2;
static const int VAR20 = 3;
static const int AlbVars[VAR20+1] {0,1,10,20};

// ----------------------------- limits --------------------------------{


// -------- port switches to power meter

#define minPowerWhenSignalPresent -34
#define maxPowerWhenSignalAbsent  -55


// -------- port-to-port connections

#define minMiddleSwitchThruPower 1.0  //Observe +7.0dB gain in Path 4 on RD high freq -12.5 //-32.5 move from absolute to relative 
#define maxMiddleSwitchThruPower 26.0 //Observe +20.0dB gain in Path 4 on RD low freq -5.5  //-25.5 move from absolute to relative
#define middleSwitch10dbTolerance 0.5f


// -------- noise

#define noiseOnOffDelta 28        // ENR of the diode typical
#define noiseOnOffDeltaSlop 2.0f
#define noiseOffMin -83.0f
#define noiseOffMax -71.0f


// -------- vector

#define shortOverOpenMin 0.8f
#define shortOverOpenMax 1.3f
#define shortOverOpenPhaseMin 160.0f
#define shortOverOpenPhaseMax 200.0f
#define shortOver75ohmsMin 3.0f
#define shortOver75ohmsMax 13.5f
#define loadOver75ohmsMax  2.0f


// -------- cal fixture characterization factors
#define RF_AUTOCAL_THRU_max 0
#define RF_AUTOCAL_THRU_min -3.0f
#define RF_AUTOCAL_THRU_10DB_max -10.0f
#define RF_AUTOCAL_THRU_10DB_min -13.0f
#define RF_AUTOCAL_OPEN_max 0
#define RF_AUTOCAL_OPEN_min -2.0f
#define RF_AUTOCAL_SHORT_max 0
#define RF_AUTOCAL_SHORT_min -2.0f
#define RF_AUTOCAL_50OHM_max -16.0f
#define RF_AUTOCAL_50OHM_min -125.0f
#define RF_AUTOCAL_75OHM_max -10.0f
#define RF_AUTOCAL_75OHM_min -22.0f

// -------- external source
#define externalSourceOnMax -11.0f
#define externalSourceOnMin -21.0f 
#define externalSourceOffMax -65.0f + 3.0
#define externalSourceOffMin -999.0f 
#define externalSourceToPortMax -28.0f - 12.0 + 10.0 + 20.0 //-12 because RD 1MHz BPF filter has poor response; +8 to raise upper limit
#define externalSourceToPortMin -41.0f - 12.0 + 20.0


// ------------------------- end limits --------------------------------}




// ---------------------------------------------------------------{




// ---------------------------------------------------------------
// Goodies from HwgUtils
// ---------------------------------------------------------------




// zero-based port numbers (if you want port1 then index 0)
static const char *portNames[32] =
{
    "REDDRAGON_1",
    "REDDRAGON_2",
    "REDDRAGON_3",
    "REDDRAGON_4",
    "REDDRAGON_5",
    "REDDRAGON_6",
    "REDDRAGON_7",
    "REDDRAGON_8",
    "REDDRAGON_9",
    "REDDRAGON_10",
    "REDDRAGON_11",
    "REDDRAGON_12",
    "REDDRAGON_13",
    "REDDRAGON_14",
    "REDDRAGON_15",
    "REDDRAGON_16",
    "REDDRAGON_17",
    "REDDRAGON_18",
    "REDDRAGON_19",
    "REDDRAGON_20",
    "REDDRAGON_21",
    "REDDRAGON_22",
    "REDDRAGON_23",
    "REDDRAGON_24",
    "REDDRAGON_25",
    "REDDRAGON_26",
    "REDDRAGON_27",
    "REDDRAGON_28",
    "REDDRAGON_29",
    "REDDRAGON_30",
    "REDDRAGON_31",
    "REDDRAGON_32"
};

static const char illegalString[] = "illegal";




// returns a port name for a port number 1..32
const char* ConvertREDDRAGONPortNumberToPortName(int portNum1to32)
{
    if((portNum1to32 < 1) ||
       (portNum1to32 > 32))
    {
        return illegalString;
    }
    //return portNames[portNum1to32 - 1];
    return (REDDRAGONBase::GetGabPin(portNum1to32).GetName());
}




static const char *partnerPortNames[32] =
{
    "RED_DRAGON_3",  // partnered with "RED_DRAGON_1"
    "RED_DRAGON_4",  // partnered with "RED_DRAGON_2"
    "RED_DRAGON_1",  // partnered with "RED_DRAGON_3"
    "RED_DRAGON_2",  // partnered with "RED_DRAGON_4"
    "RED_DRAGON_7",  // partnered with "RED_DRAGON_5"
    "RED_DRAGON_8",  // partnered with "RED_DRAGON_6"
    "RED_DRAGON_5",  // partnered with "RED_DRAGON_7"
    "RED_DRAGON_6",  // partnered with "RED_DRAGON_8"
    "RED_DRAGON_11", // partnered with "RED_DRAGON_9"
    "RED_DRAGON_12", // partnered with "RED_DRAGON_10"
    "RED_DRAGON_9",  // partnered with "RED_DRAGON_11"
    "RED_DRAGON_10", // partnered with "RED_DRAGON_12"
    "RED_DRAGON_15", // partnered with "RED_DRAGON_13"
    "RED_DRAGON_16", // partnered with "RED_DRAGON_14"
    "RED_DRAGON_13", // partnered with "RED_DRAGON_15"
    "RED_DRAGON_14", // partnered with "RED_DRAGON_16"
    "RED_DRAGON_19", // partnered with "RED_DRAGON_17"
    "RED_DRAGON_20", // partnered with "RED_DRAGON_18"
    "RED_DRAGON_17", // partnered with "RED_DRAGON_19"
    "RED_DRAGON_18", // partnered with "RED_DRAGON_20"
    "RED_DRAGON_23", // partnered with "RED_DRAGON_21"
    "RED_DRAGON_24", // partnered with "RED_DRAGON_22"
    "RED_DRAGON_21", // partnered with "RED_DRAGON_23"
    "RED_DRAGON_22", // partnered with "RED_DRAGON_24"
    "RED_DRAGON_27", // partnered with "RED_DRAGON_25"
    "RED_DRAGON_28", // partnered with "RED_DRAGON_26"
    "RED_DRAGON_25", // partnered with "RED_DRAGON_27"
    "RED_DRAGON_26", // partnered with "RED_DRAGON_28"
    "RED_DRAGON_31", // partnered with "RED_DRAGON_29"
    "RED_DRAGON_32", // partnered with "RED_DRAGON_30"
    "RED_DRAGON_29", // partnered with "RED_DRAGON_31"
    "RED_DRAGON_30"  // partnered with "RED_DRAGON_32"
};




static int reddragonToRf16Decoder[33] =
{
// 16, // RF 32
    0, // 0
    1, // 1
    0, // 2
    2, // 3
    0, // 4
    5, // 5
    0, // 6
    6, // 7
    0, // 8
    9, // 9
    0, // 10
    10, // 11
    0, // 12
    13, // 13
    0, // 14
    14, // 15
    0, // 16
    3, // 17
    0, // 18
    4, // 19
    0, // 20
    7, // 21
    0, // 22
    8, // 23
    0, // 24
    11, // 25
    0, // 26
    12, // 27
    0, // 28
    15, // 29
    0, // 30
    16, // 31
    0, // 32
};



#ifdef UNUSED_CODE
// converts REDDRAGON port number (1..32) to RF16 port number (1..16)
// returns 0 if no valid conversion
int ConvertReddragonPortNumToRf16PortNum(int reddragonPortNum1to32)
{
    if(!(reddragonPortNum1to32 & 1))
    {
        // even port number is illegal for single brick REDDRAGON
        return 0;
    }
    if(reddragonPortNum1to32 >= 32)
    {
        return 0;
    }
    return reddragonToRf16Decoder[reddragonPortNum1to32];
}
#endif //UNUSED_CODE



typedef struct
{
    int m_port1;
    int m_port2;
} PortPairStruct;




// terminate with all zeroes
// Note: this is bidirectional so only one legal pair is given
//       and you should check both ports for equality.
//       That is, a legal combo like 1 to 23 is not also given as 23 to 1
//       even though that is a legal combo.
static PortPairStruct legalReddragonPortPairs[] =
{
    1,  3,
    1,  7,
    1, 19,
    1, 23,

    5,  7,
    5, 23,
    5, 31,

    9, 11,
    9, 15,
    9, 27,
    9, 31,

    13, 15,

    17, 19,

    21, 23,

    25, 27,

    29, 31,

    0, 0,
    0, 0
};




static PortPairStruct characterizationRf16PortPairs[] =
{
    1,  2,
    3,  4,
    5,  6,
    7,  8,
    9, 10,
    11, 12,
    13, 14,
    15, 16,

    0, 0,
    0, 0
};




#ifdef UNUSED_CODE
// both port numbers are 1 based (port 1..32)
bool IsLegalRf16CalFixtureCombo(int srcPortNum1to32, int msrPortNum1to32)
{
    if(!ConvertReddragonPortNumToRf16PortNum(srcPortNum1to32))
    {
        return false; // illegal input port number
    }

    if(!ConvertReddragonPortNumToRf16PortNum(msrPortNum1to32))
    {
        return false; // illegal input port number
    }
    int looper = 0;
    for( /* no init */; legalReddragonPortPairs[looper].m_port1; looper += 1 )
    {
        if((srcPortNum1to32 == legalReddragonPortPairs[looper].m_port1) &&
           (msrPortNum1to32 == legalReddragonPortPairs[looper].m_port2))
        {
            return true;
        }
        if((srcPortNum1to32 == legalReddragonPortPairs[looper].m_port2) &&
           (msrPortNum1to32 == legalReddragonPortPairs[looper].m_port1))
        {
            return true;
        }
    }
    return false;
} // IsLegalRf16CalFixtureCombo




// both port numbers are 1 based (port 1..32)
bool HasRf16CalFixtureCharacterization(int srcPortNum1to32, int msrPortNum1to32)
{
    if(!ConvertReddragonPortNumToRf16PortNum(srcPortNum1to32))
    {
        return false; // illegal input port number
    }
    srcPortNum1to32 = ConvertReddragonPortNumToRf16PortNum(srcPortNum1to32);

    if(!ConvertReddragonPortNumToRf16PortNum(msrPortNum1to32))
    {
        return false; // illegal input port number
    }
    msrPortNum1to32 = ConvertReddragonPortNumToRf16PortNum(msrPortNum1to32);

    int looper = 0;
    for( /* no init */; legalReddragonPortPairs[looper].m_port1; looper += 1 )
    {
        if((srcPortNum1to32 == characterizationRf16PortPairs[looper].m_port1) &&
           (msrPortNum1to32 == characterizationRf16PortPairs[looper].m_port2))
        {
            return true;
        }
        if((srcPortNum1to32 == characterizationRf16PortPairs[looper].m_port2) &&
           (msrPortNum1to32 == characterizationRf16PortPairs[looper].m_port1))
        {
            return true;
        }
    }
    return false;
} // HasRf16CalFixtureCharacterization
#endif //UNUSED_CODE



bool ConvertREDDRAGONPortNumToBrickEtc
(
   int portNum1to32,              // input
   unsigned& brickNum1or2,        // output
   unsigned& portModuleNum1to4,   // output
   unsigned& outputPath,          // output
   unsigned& portWithinModule1to4 // output
   )
{
    // Determine Brick, module and path from portNum so that
    //        Brick 1                                   Brick 2
    //   mod1    mod2    mod3    mod4        mod1    mod2    mod3    mod4
    //     1       3       5       7           2       4       6       8      path1
    //     9      11      13      15          10      12      14      16      path2
    //    17      19      21      23          18      20      22      24      path3
    //    25      27      29      31          26      28      30      32      path4

    int remainder;
    remainder = (portNum1to32 % 8);

    if(portNum1to32 <= 0)
    {
        return false;
    }

    portModuleNum1to4    = (((portNum1to32 - 1) / 2) % 4) + 1; // from Josue 18Aug10
    portWithinModule1to4 =  ((portNum1to32 - 1) / 8) + 1;       // ditto

    if((remainder % 2) == 0)  // even remainder is an even brick
    {
        brickNum1or2 = 2;

        if(portModuleNum1to4 == 4)
        {
            outputPath = (int)(portNum1to32 / 8);
        }
        else
        {
            outputPath = (int)(portNum1to32 / 8) + 1;
        }
    }
    else
    {
        brickNum1or2 = 1;

        if(portModuleNum1to4 == 4)
        {
            outputPath = (int)((portNum1to32 + 1) / 8);
        }
        else
        {
            outputPath = (int)((portNum1to32 + 1) / 8) + 1;
        }
    }
    return true;
} // ConvertREDDRAGONPortNumToBrickEtc



#ifdef UNUSED_CODE
bool ConvertREDDRAGONPortNumToSlotEtc
(
   int portNum1to32,               // input
   unsigned& brickNum1or2,         // output
   unsigned& portModuleNum1to4,    // output
   unsigned& outputPath,           // output
   unsigned& portWithinModule1to4, // output
   unsigned& moduleSlotAddr,       // output
   unsigned& moduleConnAddr,       // output
   unsigned& BaseAddrOffset        // output
   )
{
    if
       (
        !ConvertREDDRAGONPortNumToBrickEtc
        (
          portNum1to32,
          brickNum1or2,
          portModuleNum1to4,
          outputPath,
          portWithinModule1to4
          )
        )
    {
        return false;
    }

    moduleSlotAddr = (brickNum1or2 + 3) + (7 * 32);

    // brickNum    SlotAddr
    //    1          228 (decimal)
    //    2          229 (decimal)
    //    3          230 (decimal)
    //    4          231 (decimal)

    moduleConnAddr = (portModuleNum1to4 + 15);

    // Module  Address
    //   1       0x10
    //   2       0x11
    //   3       0x12
    //   4       0x13

    BaseAddrOffset = 0x100 + ((portModuleNum1to4 - 1) * 0x20) + 0x18;

    // Module  BaseAddressOffset
    //   1       0x118
    //   2       0x138
    //   3       0x158
    //   4       0x178

    return true;
} // ConvertREDDRAGONPortNumToSlotEtc
#endif //UNUSED_CODE



// ---------------------------------------------------------------}

class CalCheckerPort
{

public:

    unsigned m_portNum;
    bool m_connects;
    bool m_disconnects;

    CalCheckerPort(unsigned portNum)
    {
        m_portNum     = portNum;
        m_connects    = false;
        m_disconnects = false;
    }
}; // CalCheckerPort




class CalCheckerSwitch : public HwgString
{

public:

    std::vector<CalCheckerPort> m_ports;

    CalCheckerSwitch(void)
    {
    }


    CalCheckerSwitch(const char *name)
       :
         HwgString(name)
    {
    }


    CalCheckerPort* Append(const CalCheckerPort& value)
    {
        m_ports.push_back(value);
        return (CalCheckerPort*)&value;
        //return m_ports.push_back(value);
    }
}; // CalCheckerSwitch



#ifdef UNUSED_CODE
static void ReadDataFromDigitizer
(
   PinML msrPortName,
   HwgComplex& inc,   // output
   HwgComplex& ref,   // output
   BoolM1D notTimedOut,
   unsigned digN,
   unsigned capturesPerFreq
   );
#endif //UNUSED_CODE



using namespace DCV;



#ifdef UNUSED_CODE
void REDDRAGONCheckAutoLoadBoard::CheckVectorStandards()
{
    unsigned baseTestId = m_testId;
    char tempStr[1024];

    //EnterExit exx("CheckVectorStandards()", &eeeo, &eewf);

    ResetMuxesAndPorts();

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    //-----------------------------------------------------------------------------------
    // Source and receive paths variables
    //-----------------------------------------------------------------------------------
    RFRcvPathS rfMeasurePath = (RFRcvPathS)10;
    RFSrcPathS rfSourcePath  = (RFSrcPathS)11;

    //-----------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-----------------------------------------------------------------------------------
    FloatM digSampleRate = 3.5232e6; //3.2e6; //3.2MHz;
    FloatS sampleFreq = digSampleRate[SITE_1];
    FloatS IFfreq = 1.101e6;
    UnsignedM CaptureSize = 16;
    UnsignedS complexData = 2;
    UnsignedS capturesPerFreq = 2;
    UnsignedS numUtps = 16; // >>>>>>><<<<<<<<>>>>>>>
    FloatS captureTime = ((double)(CaptureSize[SITE_1] * numUtps) / sampleFreq);
    FloatS utpTime = ((double)(CaptureSize[SITE_1]) / sampleFreq);

    int digM = (int)(CaptureSize[SITE_1] * IFfreq / digSampleRate[SITE_1]);
    int digN =       CaptureSize[SITE_1] * complexData;

    FloatS srcLevel;
    FloatS IF_atten = 0.0;

    //-----------------------------------------------------------------------------------
    // loop through the ports under cal
    //-----------------------------------------------------------------------------------

    std::vector<CalCheckerSwitch> vectorSwitches;

    CalCheckerSwitch s7("S7");
    CalCheckerSwitch s8("S8");
    CalCheckerSwitch s15("S15");
    CalCheckerSwitch s16("S16");

    CalCheckerPort port(0);

    port.m_portNum = 1;
    s7.m_ports.push_back(port);
    vectorSwitches.push_back(s7);

    port.m_portNum = 2;
    s8.m_ports.push_back(port);
    vectorSwitches.push_back(s8);

    port.m_portNum = 3;
    s15.m_ports.push_back(port);
    vectorSwitches.push_back(s15);

    port.m_portNum = 4;
    s16.m_ports.push_back(port);
    vectorSwitches.push_back(s16);

    //HwgLinked<CalCheckerSwitch> *switchUnderTest;
    //HwgLinked<CalCheckerPort> *portUnderTest;

    // datalogger stuff

    char commentString[1024];
    int numDigits = 3;
    FloatS limitTarget, limitHigh, limitLow;

    unsigned hundreds = 0;

    for
       (
         int i = 0; //switchUnderTest = vectorSwitches.First();
         i < vectorSwitches.size(); //switchUnderTest;
         i++ //switchUnderTest = switchUnderTest->Next()
         )
    { // for all vectorSwitches
        CalCheckerSwitch* switchUnderTest = &vectorSwitches[i];
        hundreds += 100;

        sprintf
           (
           tempStr,
           "testing switch %s",
           switchUnderTest->GetChars()
           );
        //EnterExit exx(tempStr, &eeeo, &eewf);


        unsigned tens = 0;

        for
           (
             int j = 0; //portUnderTest = switchUnderTest->m_ports.First();
             j < switchUnderTest->m_ports.size(); //portUnderTest;
             j++ //portUnderTest = portUnderTest->Next()
             )
        { // for all ports
            CalCheckerPort* portUnderTest = &(switchUnderTest->m_ports[j]);
            tens += 10;

            sprintf
               (
               tempStr,
               "testing port %u to vector standards",
               portUnderTest->m_portNum
               );
            //EnterExit exx(tempStr, &eeeo, &eewf);

            if((!evenPortsAvailable) && !(portUnderTest->m_portNum & 1))
            {
                // it's an even port number and we don't have the even brick
                sprintf
                   (
                   tempStr,
                   "Port %u is even and we don't have an even brick",
                   portUnderTest->m_portNum
                   );
                //exx.Report(tempStr);
                continue; // blow out and get to next iteration
            }

            PinM measurePortName = ConvertREDDRAGONPortNumberToPortName(portUnderTest->m_portNum);
            PinML measurePortNameML = measurePortName;

            UnsignedS digitizerOption = 1;
            UnsignedS generatorOption = 1;

            // Define Setups for source pins

            RFDIAG.DefineSetup
               (
               "VectorSetup",
               measurePortNameML,
               RF_SOURCE_CW,
               RF_DEFAULT_MODE,
               generatorOption
               );

            RFDIAG.DefineSetup
               (
               "VectorSetup",
               measurePortNameML,
               RF_MEASURE,
               RF_DEFAULT_MODE,
               digitizerOption
               );

            RF.ResolveSetup("VectorSetup");

            Set_Brick_PortModule_PortPath_Variables(measurePortName);

            int numFreqs = 2;
            UnsignedS numLoops = capturesPerFreq * numFreqs;

            TerminateOutputsOfAllMuxes();

            //-------------------------------------------------------------------
            // One-Port Vector Cal
            //-------------------------------------------------------------------
            //
            // For each Standard  (OPEN, SHORT, LOAD, 75 OHM)

            HwgComplex answersArray[4];
            const char *stdStrings[4] =
            {
                "open",
                "short",
                "load",
                "75 ohms"
            };

            // datalogger stuff
            m_testId = baseTestId + hundreds + tens;

            //---------------------------------------------------------------
            // Define trigger pin and digitizer pin variables
            //---------------------------------------------------------------

            PinML digitizerPins =  RFDIAG.GetDIGPins(measurePortNameML);
            BoolM1D timedOut(measurePortNameML.GetNumPins(), true);
            BoolM1D notTimedOut(measurePortNameML.GetNumPins(), false);

            for( int stdIndex = 0; stdIndex < 4; stdIndex++ )
            {

                //EnterExit exx("", &eeeo, &eewf);
                switch( stdIndex )
                {
                case 0:
                    sprintf(tempStr, "connecting %u to open", portUnderTest->m_portNum);
                    //exx.Report(tempStr);
                    RF.ConnectAutoCalLoadBoard(measurePortName, RF_AUTOCAL_OPEN);
                    break;
                case 1:
                    sprintf(tempStr, "connecting %u to short", portUnderTest->m_portNum);
                    //exx.Report(tempStr);
                    RF.ConnectAutoCalLoadBoard(measurePortName, RF_AUTOCAL_SHORT);
                    break;
                case 2:
                    sprintf(tempStr, "connecting %u to load", portUnderTest->m_portNum);
                    //exx.Report(tempStr);
                    RF.ConnectAutoCalLoadBoard(measurePortName, RF_AUTOCAL_50OHM);
                    break;
                default:
                    sprintf(tempStr, "connecting %u to 75 ohms", portUnderTest->m_portNum);
                    //exx.Report(tempStr);
                    RF.ConnectAutoCalLoadBoard(measurePortName, RF_AUTOCAL_75OHM);
                    break;
                } // switch

                TIME.Wait(150e-3);

                DownConvert_Connect(measurePortNameML);

                UnsignedS usNumFreqs = numFreqs;
                UnsignedS usCapturesPerFreq = capturesPerFreq;
                FloatS usIFfreq = FloatS(IFfreq);
                FloatS usSampleFreq = FloatS(sampleFreq);
                UnsignedS usNumUtps = UnsignedS(numUtps);

                DownConvert_SetupForLooping
                   (
                   RF_RCV_PATH(10), // rfMeasurePath,
                   measurePortNameML,
                   usNumFreqs,
                   usCapturesPerFreq,
                   usIFfreq,
                   usSampleFreq,
                   usNumUtps
                   );

                //END DownConvert Setup Digitizer for frequency loop ******* DDC

                //-----------------------------------------------------
                // For each frequency capture incident and reflected
                // measurements into digitizer memory
                //-----------------------------------------------------
                for( int i = 0; i < numFreqs; i++ )
                {
                    FloatS testFreq = 1e9f;

                    // setup source level, path 11, and output dsa to 4dbm
                    if(1)
                    {
                        srcLevel = 4;
                        RFDIAG.SetSource(measurePortName, RF_SRC_PATH_11, srcLevel, testFreq);
                        RFDIAG.SetPortSrcOutputDSA(BrickNum, PortModuleNum, PortNum, 4.0);
                    }

                    //-----------------------------------------------------
                    // Setup measure
                    //-----------------------------------------------------

                    RFDIAG.SetMeasureUser
                       (
                       measurePortName,
                       RFRcvPathS(10),
                       RF_INCIDENT,
                       0.0,
                       testFreq,
                       -IFfreq,
                       RF_FILTER_BAND_PASS,
                       1e6,
                       1e6
                       );

                    //-----------------------------------------------------
                    // setup incident receive path measure range
                    //-----------------------------------------------------

                    TIME.Wait(15e-3);

                    //-----------------------------------------------------
                    // Generate internal trigger
                    //-----------------------------------------------------

                    RFDIAG.GenerateTrigger(measurePortNameML);
                    ForceTrigger(measurePortNameML);   //Force the trigger to happen now by reading a test registerin the DigHsb

                    TIME.Wait(100e-3);

                    //-----------------------------------------------------
                    // switch to reflected receive path measure range
                    //-----------------------------------------------------

                    RFDIAG.SetPortRcvInput
                       (
                       BrickNum,
                       PortModuleNum,
                       PortNum,
                       RF_PORT_RCV_MODE_REFLECTED,
                       4.0,
                       false
                       );

                    TIME.Wait(100e-3);

                    //-----------------------------------------------------
                    // Generate internal trigger
                    //-----------------------------------------------------

                    RFDIAG.GenerateTrigger(measurePortNameML);
                    ForceTrigger(measurePortNameML);   //Force the trigger to happen now by reading a test registerin the DigHsb
                    TIME.Wait(100e-3);

                    // Check for reset until generic datalogger or system throws an exception
                    if(tr_sp->reset_flag != EVs_RUN_MODE)
                    {
                        throw std::exception();
                    }

                } // For each frequency

                //-----------------------------------------------------
                // Read back data from digitizer memory
                //-----------------------------------------------------

                HwgComplex inc;
                HwgComplex ref;
                ReadDataFromDigitizer
                   (
                   measurePortName,
                   inc,
                   ref,
                   notTimedOut,
                   digN,
                   capturesPerFreq
                   );

                HwgComplex cpx = ref / inc;

                sprintf
                   (
                   tempStr,
                   "S11 port %u = %s",
                   unsigned(1),
                   cpx.PrintToString0_360().c_str()
                   );
                //exx.Report(tempStr);

                answersArray[stdIndex] = cpx;

            } // For each Standard

            RFDIAG.SetSource(measurePortName, RF_SRC_PATH_19, -120.0, 100e6);

            // short over open should be mag =  0.85, phase = 191.76

            HwgComplex shortOverOpen   = answersArray[1] / answersArray[0];
            HwgComplex shortOver75ohms = answersArray[1] / answersArray[3];
            HwgComplex loadOver75ohms  = answersArray[2] / answersArray[3];

            sprintf
               (
               tempStr,
               "port %u short over open %s",
               portUnderTest->m_portNum,
               shortOverOpen.PrintToString0_360().c_str()
               );
            //exx.Report(tempStr);

            // datalogger stuff
            limitHigh   = shortOverOpenMax;
            limitLow    = shortOverOpenMin;
            limitTarget = (limitHigh + limitLow) / 2;
            pDatalogger->DLog
               (
               ++m_testId,
               ConvertREDDRAGONPortNumberToPortName(portUnderTest->m_portNum),
               shortOverOpen.Mag(),
               limitTarget,
               limitLow,
               limitHigh,
               DLOG_SCALE_NONE,
               DLOG_UNIT_VOLT, // DLOG_UNIT_DBM, // DLOG_UNIT_DEGREE, // DLOG_UNIT_VOLT;
               tempStr,
               numDigits
               );

            // datalogger stuff
            limitHigh   = shortOverOpenPhaseMax;
            limitLow    = shortOverOpenPhaseMin;
            limitTarget = (limitHigh + limitLow) / 2;
            pDatalogger->DLog
               (
               ++m_testId,
               ConvertREDDRAGONPortNumberToPortName(portUnderTest->m_portNum),
               shortOverOpen.PhaseDeg0_360(),
               limitTarget,
               limitLow,
               limitHigh,
               DLOG_SCALE_NONE,
               DLOG_UNIT_DEGREE, // DLOG_UNIT_DBM, // DLOG_UNIT_DEGREE, // DLOG_UNIT_VOLT;
               tempStr,
               numDigits
               );

            // {
            //     "open",
            //     "short",
            //     "load",
            //     "75 ohms"
            // };

            if
               (
                (shortOverOpen.Mag() < shortOverOpenMin) ||
                (shortOverOpen.Mag() > shortOverOpenMax)
                )
            {
                sprintf
                   (
                   tempStr,
                   "bad:  port %u short over open magnitude ratio %5.2f "
                   "out of limits of %5.2f to %5.2f",
                   portUnderTest->m_portNum,
                   (double)shortOverOpen.Mag(),
                   (double)shortOverOpenMin,
                   (double)shortOverOpenMax
                   );
            }

            // short over open phase should be around 180 degrees
            if
               (
                (shortOverOpen.PhaseDeg0_360() < shortOverOpenPhaseMin) ||
                (shortOverOpen.PhaseDeg0_360() > shortOverOpenPhaseMax)
                )
            {
                sprintf
                   (
                   tempStr,
                   "bad:  port %u short over open phase difference %5.2f "
                   "out of limits of %5.2f to %5.2f",
                   portUnderTest->m_portNum,
                   (double)shortOverOpen.PhaseDeg0_360(),
                   (double)shortOverOpenPhaseMin,
                   (double)shortOverOpenPhaseMax
                   );
            }

            sprintf
               (
               tempStr,
               "port %u short over 75 ohms %s",
               portUnderTest->m_portNum,
               shortOver75ohms.PrintToString0_360().c_str()
               );
            //exx.Report(tempStr);

            // datalogger stuff
            limitHigh   = shortOver75ohmsMax;
            limitLow    = shortOver75ohmsMin;
            limitTarget = (limitHigh + limitLow) / 2;
            pDatalogger->DLog
               (
               ++m_testId,
               ConvertREDDRAGONPortNumberToPortName(portUnderTest->m_portNum),
               shortOver75ohms.Mag(),
               limitTarget,
               limitLow,
               limitHigh,
               DLOG_SCALE_NONE,
               DLOG_UNIT_VOLT, // DLOG_UNIT_DBM, // DLOG_UNIT_DEGREE, // DLOG_UNIT_VOLT;
               tempStr,
               numDigits
               );

            if
               (
                (shortOver75ohms.Mag() < shortOver75ohmsMin) ||
                (shortOver75ohms.Mag() > shortOver75ohmsMax)
                )
            {
                sprintf
                   (
                   tempStr,
                   "bad:  port %u short over 75 ohms magnitude ratio %5.2f "
                   "out of limits of %5.2f to %5.2f",
                   portUnderTest->m_portNum,
                   (double)shortOver75ohms.Mag(),
                   (double)shortOver75ohmsMin,
                   (double)shortOver75ohmsMax
                   );
            }

            sprintf
               (
               tempStr,
               "port %u load over 75 ohms %s",
               portUnderTest->m_portNum,
               loadOver75ohms.PrintToString0_360().c_str()
               );
            //exx.Report(tempStr);

            // datalogger stuff
            limitHigh   = loadOver75ohmsMax;
            limitLow    = 0;
            limitTarget = (limitHigh + limitLow) / 2;
            pDatalogger->DLog
               (
               ++m_testId,
               ConvertREDDRAGONPortNumberToPortName(portUnderTest->m_portNum),
               loadOver75ohms.Mag(),
               limitTarget,
               limitLow,
               limitHigh,
               DLOG_SCALE_NONE,
               DLOG_UNIT_VOLT, // DLOG_UNIT_DBM, // DLOG_UNIT_DEGREE, // DLOG_UNIT_VOLT;
               tempStr,
               numDigits
               );

            if(loadOver75ohms.Mag() > loadOver75ohmsMax)
            {
                sprintf
                   (
                   tempStr,
                   "bad:  port %u load over 75 ohms magnitude ratio %5.2f "
                   "greater than max limit of %5.2f",
                   portUnderTest->m_portNum,
                   (double)loadOver75ohms.Mag(),
                   (double)loadOver75ohmsMax
                   );
            }


            unsigned ix, jx;
            for( ix = 0; ix < 4; ++ix )
            {
                for( jx = 0; jx < 4; ++jx )
                {
                    HwgComplex result = answersArray[jx] / answersArray[ix];

                    sprintf
                       (
                       tempStr,
                       "port %u ratio %s over %s = %s",
                       portUnderTest->m_portNum,
                       stdStrings[jx],
                       stdStrings[ix],
                       result.PrintToString0_360().c_str()
                       );
                    //exx.Report(tempStr);
                }
            }

        } // for all ports

    } // for all vectorSwitches

    DownConvert_Disconnect();

    ResetMuxesAndPorts();

} // CheckVectorStandards



//-------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------
void REDDRAGONCheckAutoLoadBoard::Set_Brick_PortModule_PortPath_Variables(PinM msrPin)
{
    // determine the Brick, Port Module, and Port Path for internal pin
    const utl_IPinML& ipins = UTL_GetInternalPinML(msrPin);
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if(!ipinsIter.End())
    {
        int portInst = (*ipinsIter).GetBoardChannel();
        BrickNum = REDDRAGON_BRICK_PORT(UTL::RF_PORT(portInst));
        PortModuleNum = REDDRAGON_PORT_MOD_PORT(UTL::RF_PORT(portInst));
        PortNum = REDDRAGON_MUX_MOD_PORT_PORT(UTL::RF_PORT(portInst));

        std::string testerTypeName = LTXC::Core::TesterBusIf().getSystemTypeName();
        unsigned int BrickSlotOffset = 0;
        if(testerTypeName == "PHX")
        {
            if(DCVTrace)
            {
                std::cout << "BrickSlotOffset_phx = " << BrickSlotOffset_phx << std::endl;
            }
            BrickSlotOffset = BrickSlotOffset_phx;
        }
        else
        {
            if(DCVTrace)
            {
                std::cout << "BrickSlotOffset_xseries = " << BrickSlotOffset_xseries << std::endl;
            }
            BrickSlotOffset = BrickSlotOffset_xseries;
        }

        // Serial Number
        BrickSerialNum = SYSTEMDIAG.ReadSerialNumber(BrickNum + BrickSlotOffset);

        // Brick Revision
        BrickRev = SYSTEMDIAG.ReadBoardRevision(BrickNum + BrickSlotOffset);

    }
    else
    {
        BrickNum = 0;
        PortModuleNum = 0;
        PortNum = 0;
    }

}




//-------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------
void REDDRAGONCheckAutoLoadBoard::TerminateOutputsOfAllMuxes()
{
    BoolS1D termMux(4, true);
    RFDIAG.SetMuxOutputTerminated(BrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems
}



//-------------------------------------------------------------------------------
// setup measure to incident, path 7, 1 MHz bandpass and 1 MHz diplexer filters, LOLowFreqBool
//-------------------------------------------------------------------------------
void REDDRAGONCheckAutoLoadBoard::SetupForMeasure(PinM msrPin, FloatS testFreq)
{
    RFDIAG.SetMeasureUser
       (
       msrPin,
       RF_RCV_PATH_7,
       RF_INCIDENT,
       0.0,
       testFreq,
       -IFfreq,
       RF_FILTER_BAND_PASS,
       1e6,
       1e6
       );

    TIME.Wait(15e-3);

    // setup LO
    FloatS LOfreq = testFreq - FloatS(IFfreq);

    // Setup LO source mux levels based on frequency
    if(LOfreq < 3.4e9)
    {
        LOLowFreqBool = true;
        if(LOfreq < 600e6)
        {
            RFDIAG.SetSourceMux
               (
               BrickNum,
               (UnsignedS)3,
               LOfreq,
               7.5 - 6.0 * (LOfreq - 10.0e6) / 600e6,
               RF_MUX_INPUT_A
               );
        }
        else
        {
            RFDIAG.SetSourceMux
               (
               BrickNum,
               (UnsignedS)3,
               LOfreq,
               1.5 + 1.607 * (LOfreq - 600e6) / 600e6,
               RF_MUX_INPUT_A
               );
        }
    }
    else
    {
        LOLowFreqBool = false;
        RFDIAG.SetSourceMux
           (
           BrickNum,
           (UnsignedS)3,
           LOfreq,
           6.0 + 9.231 * (LOfreq - 3400e6) / 6000e6,
           RF_MUX_INPUT_A
           );
    }
    RFDIAG.SetMux
       (
       BrickNum,
       (UnsignedS)3,
       RF_MUX_INPUT_A,
       (FloatS)0.0,
       PortModuleNum,
       (FloatS)0.0,
       false
       );

} // SetupForMeasure




//-------------------------------------------------------------------------------
// setup receive path measure range, incident/reflected, with output DSA set to 4dB
//-------------------------------------------------------------------------------
void REDDRAGONCheckAutoLoadBoard::SetupReceivePath
(
   int msrRange,
   RFPortRcvModeS rcvMode,
   FloatS IF_atten
   )
{
    switch( msrRange )
    {
    case 1 :
        RFDIAG.SetPortRcv
           (
           BrickNum,
           PortModuleNum,
           PortNum,
           rcvMode,
           4.0,
           false,
           true,
           RF_PORT_DISCRIMINATOR_BYPASS,
           false,
           false,
           LOLowFreqBool,
           RF_PORT_DIPLEXER_7MHZ,
           IF_atten,
           RF_PORT_FILTER_BP_1MHZ
           );
        break;
    case 2 :
        RFDIAG.SetPortRcv
           (
           BrickNum,
           PortModuleNum,
           PortNum,
           rcvMode,
           4.0,
           false,
           true,
           RF_PORT_DISCRIMINATOR_BYPASS,
           true,
           false,
           LOLowFreqBool,
           RF_PORT_DIPLEXER_7MHZ,
           IF_atten,
           RF_PORT_FILTER_BP_1MHZ
           );
        break;
    default :
        RFDIAG.SetPortRcv
           (
           BrickNum,
           PortModuleNum,
           PortNum,
           rcvMode,
           4.0,
           false,
           false,
           RF_PORT_DISCRIMINATOR_BYPASS,
           false,
           false,
           LOLowFreqBool,
           RF_PORT_DIPLEXER_7MHZ,
           IF_atten,
           RF_PORT_FILTER_BP_1MHZ
           );
        break;
    }
} // SetupReceivePath




//-------------------------------------------------------------------------------
//
// Read back data from digitizer memory
//
// Inputs:
//
//   etc
//
// Outputs:
//
//   HwgComplex inc, ref
//
//-------------------------------------------------------------------------------
// void REDDRAGONCheckAutoLoadBoard::ReadDataFromDigitizer
static void ReadDataFromDigitizer
(
   PinML msrPortName,
   HwgComplex& inc,   // output
   HwgComplex& ref,   // output
   BoolM1D notTimedOut,
   unsigned digN,
   unsigned capturesPerFreq
   )
{
    char tempStr[1024];
    //EnterExit ex("ReadDataFromDigitizer()", &eeeo, &eewf);

    FloatS1D fArraySV(digN * capturesPerFreq, 0.0);
    FloatM1D dArraySV(digN * capturesPerFreq, 0.0);
    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM1D waitStatus;
    waitStatus = RF.Wait(msrPortName);

    if(waitStatus == notTimedOut)
    {
        RF.ReadTimeDomain(msrPortName[0], RF_DATA_RAW, dArraySV, UTL_VOID);
    }
    fArraySV = dArraySV[SITE_1];
    FloatS1D meanData(digN, 0.0);
    IntS startDex, stopDex, stepDex;

    startDex = 0;
    stopDex  = digN - 2;

    inc.Real(Mean(startDex, stopDex, 2, fArraySV));
    inc.Imag(Mean(startDex + 1, stopDex + 1, 2, fArraySV));

    ref.Real(Mean(startDex + digN, stopDex + digN, 2, fArraySV));
    ref.Imag(Mean(startDex + digN + 1, stopDex + digN + 1, 2, fArraySV));

    sprintf
       (
       tempStr,
       "incident  %f %f",
       double(inc.Real()),
       double(inc.Imag())
       );
    //ex.Report(tempStr);

    sprintf
       (
       tempStr,
       "reflected %f %f",
       double(ref.Real()),
       double(ref.Imag())
       );
    //ex.Report(tempStr);

    sprintf
       (
       tempStr,
       "incident  %s",
       inc.PrintToString0_360().c_str()
       );
    //ex.Report(tempStr);

    sprintf
       (
       tempStr,
       "reflected %s",
       ref.PrintToString0_360().c_str()
       );
    //ex.Report(tempStr);

} // ReadDataFromDigitizer
#endif //UNUSED_CODE



// ----------------------------------------------------------------------------{
// ----------------- test memory stick
// -----------------------------------------------------------------------------

const char *memoryStickFileNames[] =
{
    "LB_INFO_BAK.txt",
    "lb_info.txt",
    "LB_INSERTIONS.txt",
    "LB_Switch_actuations.txt",
    "NoiseDiode.cal.txt",
    "NoiseS11.txt",
    ""
}; //Memory Stick files w/o Serial Number

std::vector<const char*> memoryStickFileNamesWithSNOld =
{
    "RFMSA_13.txt",
    "RFMSA_1315.txt",
    "rfmsa_13.txt",
    "rfmsa_14.txt",
    "RFMSA_1719.txt",
    "RFMSA_1820.txt",
    "RFMSA_2123.txt",
    "RFMSA_2224.txt",
    "rfmsa_24.txt",
    "RFMSA_2527.txt",
    "RFMSA_2931.txt",
    "rfmsa_57.txt",
    "rfmsa_68.txt",
    "RFMSA_911.txt",
    "RFMSP_1315.txt",
    "rfmsp_13.txt",
    "rfmsp_14.txt",
    "RFMSP_1719.txt",
    "RFMSP_1820.txt",
    "RFMSP_2123.txt",
    "RFMSP_2224.txt",
    "rfmsp_24.txt",
    "RFMSP_2527.txt",
    "RFMSP_2931.txt",
    "rfmsp_57.txt",
    "rfmsp_68.txt",
    "RFMSP_911.txt",
    "rfns_10.txt",
    "rfns_11.txt",
    "rfns_12.txt",
    "rfns_13.txt",
    "rfns_14.txt",
    "rfns_15.txt",
    "rfns_16.txt",
    "rfns_17.txt",
    "rfns_18.txt",
    "rfns_19.txt",
    "rfns_1.txt",
    "rfns_20.txt",
    "rfns_21.txt",
    "rfns_22.txt",
    "rfns_23.txt",
    "rfns_24.txt",
    "rfns_25.txt",
    "rfns_26.txt",
    "rfns_27.txt",
    "rfns_28.txt",
    "rfns_29.txt",
    "rfns_2.txt",
    "rfns_30.txt",
    "rfns_31.txt",
    "rfns_32.txt",
    "rfns_3.txt",
    "rfns_4.txt",
    "rfns_5.txt",
    "rfns_6.txt",
    "rfns_7.txt",
    "rfns_8.txt",
    "rfns_9.txt",
    "rfsrc_10.txt",
    "rfsrc_11.txt",
    "rfsrc_12.txt",
    "rfsrc_13.txt",
    "rfsrc_14.txt",
    "rfsrc_15.txt",
    "rfsrc_16.txt",
    "rfsrc_17.txt",
    "rfsrc_18.txt",
    "rfsrc_19.txt",
    "rfsrc_1.txt",
    "rfsrc_20.txt",
    "rfsrc_21.txt",
    "rfsrc_22.txt",
    "rfsrc_23.txt",
    "rfsrc_24.txt",
    "rfsrc_25.txt",
    "rfsrc_26.txt",
    "rfsrc_27.txt",
    "rfsrc_28.txt",
    "rfsrc_29.txt",
    "rfsrc_2.txt",
    "rfsrc_30.txt",
    "rfsrc_31.txt",
    "rfsrc_32.txt",
    "rfsrc_3.txt",
    "rfsrc_4.txt",
    "rfsrc_5.txt",
    "rfsrc_6.txt",
    "rfsrc_7.txt",
    "rfsrc_8.txt",
    "rfsrc_9.txt",
    "RFSTD_A_1316.txt",
    "RFSTD_A_14.txt",
    "RFSTD_A_1720.txt",
    "RFSTD_A_2124.txt",
    "RFSTD_A_2528.txt",
    "RFSTD_A_2932.txt",
    "RFSTD_A_58.txt",
    "RFSTD_A_912.txt",
    "RFSTD_B_1316.txt",
    "RFSTD_B_14.txt",
    "RFSTD_B_1720.txt",
    "RFSTD_B_2124.txt",
    "RFSTD_B_2528.txt",
    "RFSTD_B_2932.txt",
    "RFSTD_B_58.txt",
    "RFSTD_B_912.txt",
    "RFSTD_C_1316.txt",
    "RFSTD_C_14.txt",
    "RFSTD_C_1720.txt",
    "RFSTD_C_2124.txt",
    "RFSTD_C_2528.txt",
    "RFSTD_C_2932.txt",
    "RFSTD_C_58.txt",
    "RFSTD_C_912.txt",
    "RFSTD_D_1316.txt",
    "RFSTD_D_14.txt",
    "RFSTD_D_1720.txt",
    "RFSTD_D_2124.txt",
    "RFSTD_D_2528.txt",
    "RFSTD_D_2932.txt",
    "RFSTD_D_58.txt",
    "RFSTD_D_912.txt",
    "rfsyn_10.txt",
    "rfsyn_11.txt",
    "rfsyn_12.txt",
    "rfsyn_13.txt",
    "rfsyn_14.txt",
    "rfsyn_15.txt",
    "rfsyn_16.txt",
    "rfsyn_17.txt",
    "rfsyn_18.txt",
    "rfsyn_19.txt",
    "rfsyn_1.txt",
    "rfsyn_20.txt",
    "rfsyn_21.txt",
    "rfsyn_22.txt",
    "rfsyn_23.txt",
    "rfsyn_24.txt",
    "rfsyn_25.txt",
    "rfsyn_26.txt",
    "rfsyn_27.txt",
    "rfsyn_28.txt",
    "rfsyn_29.txt",
    "rfsyn_2.txt",
    "rfsyn_30.txt",
    "rfsyn_31.txt",
    "rfsyn_32.txt",
    "rfsyn_3.txt",
    "rfsyn_4.txt",
    "rfsyn_5.txt",
    "rfsyn_6.txt",
    "rfsyn_7.txt",
    "rfsyn_8.txt",
    "rfsyn_9.txt",
    "rfsyn_a1.txt",
    "rfsyn_a2.txt",
    ""
}; //Memory Stick Files w/ Serial Number

std::vector<const char*> memoryStickFileNamesWithSNVar21 =
{
    "RFMSA_1012.txt",
    "RFMSA_1112.txt",
    "RFMSA_1113.txt",
    "RFMSA_111.txt",
    "RFMSA_119.txt",
    "RFMSA_1214.txt",
    "RFMSA_127.txt",
    "RFMSA_12.txt",
    "RFMSA_1314.txt",
    "RFMSA_1315.txt",
    "RFMSA_13.txt",
    "RFMSA_1416.txt",
    "RFMSA_14.txt",
    "RFMSA_1516.txt",
    "RFMSA_1718.txt",
    "RFMSA_1719.txt",
    "RFMSA_1820.txt",
    "RFMSA_1920.txt",
    "RFMSA_1921.txt",
    "RFMSA_2022.txt",
    "RFMSA_2122.txt",
    "RFMSA_2123.txt",
    "RFMSA_212.txt",
    "RFMSA_220.txt",
    "RFMSA_2224.txt",
    "RFMSA_228.txt",
    "RFMSA_2324.txt",
    "RFMSA_24.txt",
    "RFMSA_2526.txt",
    "RFMSA_2527.txt",
    "RFMSA_2628.txt",
    "RFMSA_2728.txt",
    "RFMSA_2729.txt",
    "RFMSA_2830.txt",
    "RFMSA_2930.txt",
    "RFMSA_2931.txt",
    "RFMSA_3032.txt",
    "RFMSA_3132.txt",
    "RFMSA_34.txt",
    "RFMSA_35.txt",
    "RFMSA_46.txt",
    "RFMSA_56.txt",
    "RFMSA_57.txt",
    "RFMSA_68.txt",
    "RFMSA_78.txt",
    "RFMSA_910.txt",
    "RFMSA_911.txt",
    "RFMSP_1012.txt",
    "RFMSP_1112.txt",
    "RFMSP_1113.txt",
    "RFMSP_111.txt",
    "RFMSP_119.txt",
    "RFMSP_1214.txt",
    "RFMSP_127.txt",
    "RFMSP_12.txt",
    "RFMSP_1314.txt",
    "RFMSP_1315.txt",
    "RFMSP_13.txt",
    "RFMSP_1416.txt",
    "RFMSP_14.txt",
    "RFMSP_1516.txt",
    "RFMSP_1718.txt",
    "RFMSP_1719.txt",
    "RFMSP_1820.txt",
    "RFMSP_1920.txt",
    "RFMSP_1921.txt",
    "RFMSP_2022.txt",
    "RFMSP_2122.txt",
    "RFMSP_2123.txt",
    "RFMSP_212.txt",
    "RFMSP_220.txt",
    "RFMSP_2224.txt",
    "RFMSP_228.txt",
    "RFMSP_2324.txt",
    "RFMSP_24.txt",
    "RFMSP_2526.txt",
    "RFMSP_2527.txt",
    "RFMSP_2628.txt",
    "RFMSP_2728.txt",
    "RFMSP_2729.txt",
    "RFMSP_2830.txt",
    "RFMSP_2930.txt",
    "RFMSP_2931.txt",
    "RFMSP_3032.txt",
    "RFMSP_3132.txt",
    "RFMSP_34.txt",
    "RFMSP_35.txt",
    "RFMSP_46.txt",
    "RFMSP_56.txt",
    "RFMSP_57.txt",
    "RFMSP_68.txt",
    "RFMSP_78.txt",
    "RFMSP_910.txt",
    "RFMSP_911.txt",
    "RFNS_10.txt",
    "RFNS_11.txt",
    "RFNS_12.txt",
    "RFNS_13.txt",
    "RFNS_14.txt",
    "RFNS_15.txt",
    "RFNS_16.txt",
    "RFNS_17.txt",
    "RFNS_18.txt",
    "RFNS_19.txt",
    "RFNS_1.txt",
    "RFNS_20.txt",
    "RFNS_21.txt",
    "RFNS_22.txt",
    "RFNS_23.txt",
    "RFNS_24.txt",
    "RFNS_25.txt",
    "RFNS_26.txt",
    "RFNS_27.txt",
    "RFNS_28.txt",
    "RFNS_29.txt",
    "RFNS_2.txt",
    "RFNS_30.txt",
    "RFNS_31.txt",
    "RFNS_32.txt",
    "RFNS_3.txt",
    "RFNS_4.txt",
    "RFNS_5.txt",
    "RFNS_6.txt",
    "RFNS_7.txt",
    "RFNS_8.txt",
    "RFNS_9.txt",
    "RFSRC_10.txt",
    "RFSRC_11.txt",
    "RFSRC_12.txt",
    "RFSRC_13.txt",
    "RFSRC_14.txt",
    "RFSRC_15.txt",
    "RFSRC_16.txt",
    "RFSRC_17.txt",
    "RFSRC_18.txt",
    "RFSRC_19.txt",
    "RFSRC_1.txt",
    "RFSRC_20.txt",
    "RFSRC_21.txt",
    "RFSRC_22.txt",
    "RFSRC_23.txt",
    "RFSRC_24.txt",
    "RFSRC_25.txt",
    "RFSRC_26.txt",
    "RFSRC_27.txt",
    "RFSRC_28.txt",
    "RFSRC_29.txt",
    "RFSRC_2.txt",
    "RFSRC_30.txt",
    "RFSRC_31.txt",
    "RFSRC_32.txt",
    "RFSRC_3.txt",
    "RFSRC_4.txt",
    "RFSRC_5.txt",
    "RFSRC_6.txt",
    "RFSRC_7.txt",
    "RFSRC_8.txt",
    "RFSRC_9.txt",
    "RFSTD_A_1316.txt",
    "RFSTD_A_14.txt",
    "RFSTD_A_1720.txt",
    "RFSTD_A_2124.txt",
    "RFSTD_A_2528.txt",
    "RFSTD_A_2932.txt",
    "RFSTD_A_58.txt",
    "RFSTD_A_912.txt",
    "RFSTD_B_1316.txt",
    "RFSTD_B_14.txt",
    "RFSTD_B_1720.txt",
    "RFSTD_B_2124.txt",
    "RFSTD_B_2528.txt",
    "RFSTD_B_2932.txt",
    "RFSTD_B_58.txt",
    "RFSTD_B_912.txt",
    "RFSTD_C_1316.txt",
    "RFSTD_C_14.txt",
    "RFSTD_C_1720.txt",
    "RFSTD_C_2124.txt",
    "RFSTD_C_2528.txt",
    "RFSTD_C_2932.txt",
    "RFSTD_C_58.txt",
    "RFSTD_C_912.txt",
    "RFSTD_D_1316.txt",
    "RFSTD_D_14.txt",
    "RFSTD_D_1720.txt",
    "RFSTD_D_2124.txt",
    "RFSTD_D_2528.txt",
    "RFSTD_D_2932.txt",
    "RFSTD_D_58.txt",
    "RFSTD_D_912.txt",
    "RFSYN_10.txt",
    "RFSYN_11.txt",
    "RFSYN_12.txt",
    "RFSYN_13.txt",
    "RFSYN_14.txt",
    "RFSYN_15.txt",
    "RFSYN_16.txt",
    "RFSYN_17.txt",
    "RFSYN_18.txt",
    "RFSYN_19.txt",
    "RFSYN_1.txt",
    "RFSYN_20.txt",
    "RFSYN_21.txt",
    "RFSYN_22.txt",
    "RFSYN_23.txt",
    "RFSYN_24.txt",
    "RFSYN_25.txt",
    "RFSYN_26.txt",
    "RFSYN_27.txt",
    "RFSYN_28.txt",
    "RFSYN_29.txt",
    "RFSYN_2.txt",
    "RFSYN_30.txt",
    "RFSYN_31.txt",
    "RFSYN_32.txt",
    "RFSYN_3.txt",
    "RFSYN_4.txt",
    "RFSYN_5.txt",
    "RFSYN_6.txt",
    "RFSYN_7.txt",
    "RFSYN_8.txt",
    "RFSYN_9.txt",
    "RFSYN_A1.txt",
    "RFSYN_A2.txt",
    ""
}; //Memory Stick Files w/ Serial Number



void REDDRAGONCheckAutoLoadBoard::TestMemoryStick()
{
    char tempStr[1024];

    //EnterExit exx("TestMemoryStick()", &eeeo, &eewf);

    // datalogger stuff

    FloatS limitTarget, limitHigh, limitLow;
    limitHigh   = 1.1f;
    limitLow    = 0.9f;
    limitTarget = 1.0f;

    HwgString fileName;
    FILE *theFile;

    if(numBricks > 1)
    {
        // we don't test the second brick but we need to supress the "u" in the summary
        GenericDlog::DLog
           (
           int(m_testId),
           brick2Slot,
           brick2Chan,
           true, // test passed
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           DLOG_SCALE_NONE,
           DLOG_UNIT_BOOL,
           ""
           );
    }

    int ix;
    for( ix = 0; strlen(memoryStickFileNames[ix]); ++ix )
    {
        ++m_testId;
        fileName = "/media/RF32AUTOLB/";
        fileName += memoryStickFileNames[ix];

        theFile = fopen((const char *)fileName, "r");
        if(!theFile)
        {
            sprintf
               (
               tempStr,
               "Could not open file %s",
               (const char *)fileName
               );
            //exx.Report(tempStr);

            GenericDlog::DLog
               (
               int(m_testId),
               brick1Slot,
               brick1Chan,
               false, // test failed
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               DLOG_SCALE_NONE,
               DLOG_UNIT_BOOL,
               tempStr
               );

            continue;
        }

        fclose(theFile);
    }

    BoardInfoStruct info =
       SYS.ReadDUTBoardInfo(DUTBoardIDPromS(DUT_BOARD_MAIN));

    sprintf
       (
       tempStr,
       "DUT_BOARD_MAIN Prefix = %d PartNumber = %d, Variation = 0x%x, Revision [%s] "
       "SerialNumber = [%s], Date = [%s]",
       (unsigned)info.Prefix,
       (unsigned)info.PartNumber,
       (unsigned)info.Variation,
       (const char *)info.Revision,
       (const char *)info.SerialNumber,
       (const char *)info.Date
       );
    //exx.Report(tempStr);
    //Use different file list based on variation ID.
    std::vector<const char*> memoryStickFileNamesWithSN;
    if(info.Variation == 21)
    {
        memoryStickFileNamesWithSN = memoryStickFileNamesWithSNVar21;
    } 
    else 
    {
        memoryStickFileNamesWithSN = memoryStickFileNamesWithSNOld;
    }
    
    for( ix = 0; strlen(memoryStickFileNamesWithSN[ix]); ++ix )
    {
        ++m_testId;
        fileName = "/media/RF32AUTOLB/";
        fileName += memoryStickFileNamesWithSN[ix];

        theFile = fopen((const char *)fileName, "r");
        if(!theFile)
        {
            sprintf
               (
               tempStr,
               "Could not open file %s",
               (const char *)fileName
               );
            //exx.Report(tempStr);


            GenericDlog::DLog
               (
               int(m_testId),
               brick1Slot,
               brick1Chan,
               false, // test failed
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               DLOG_SCALE_NONE,
               DLOG_UNIT_BOOL,
               tempStr
               );
            continue;
        }

        int fileSerialNum;

        bool foundSn = false;
        int theChar;
        int lineNum = 1;
        theChar = getc(theFile);
        while( EOF != theChar )
        {
            if('\n' == theChar)
            {
                ++lineNum;
            }
            if('S' != theChar)
            {
                theChar = getc(theFile);
                continue;
            }
            theChar = getc(theFile);
            if('N' != theChar)
            {
                continue;
            }
            theChar = getc(theFile); // skip the ':'
            for
               (
                 theChar = getc(theFile);
                 (theChar == ' ') || (theChar == '\t');
                 theChar = getc(theFile)
                 )
            {
            }

            if(!isdigit(theChar))
            {
                theChar = getc(theFile);
                continue;
            }
            ungetc(theChar, theFile);

            int numReturned = fscanf(theFile, "%d", &fileSerialNum);
            if((EOF == numReturned) || !numReturned)
            {
                theChar = getc(theFile);
                continue;
            }
            foundSn = true;
            break;
        }

        fclose(theFile);

        if(foundSn)
        {
            char fileSerialNumString[64];
            int cmpResult;

            sprintf(fileSerialNumString, "%d", fileSerialNum);
            cmpResult = strcmp
               (
               (const char *)info.SerialNumber,
               (const char *)fileSerialNumString
               );

            if(!cmpResult)
            {
                // good serial number comparison
                sprintf
                   (
                   tempStr,
                   "found correct serial number %d in file %s",
                   fileSerialNum,
                   (const char *)fileName
                   );
                //exx.Report(tempStr);


                GenericDlog::DLog
                   (
                   int(m_testId),
                   brick1Slot,
                   brick1Chan,
                   true, // test passed
                   TR_NO_FLOAT,
                   TR_NO_FLOAT,
                   TR_NO_FLOAT,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_BOOL,
                   tempStr
                   );
            }
            else // bad serial number comparison
            {
                sprintf
                   (
                   tempStr,
                   "found wrong serial number %d in file %s",
                   fileSerialNum,
                   (const char *)fileName
                   );
                //exx.Report(tempStr);

                GenericDlog::DLog
                   (
                   int(m_testId),
                   brick1Slot,
                   brick1Chan,
                   false, // test failed
                   TR_NO_FLOAT,
                   TR_NO_FLOAT,
                   TR_NO_FLOAT,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_BOOL,
                   tempStr
                   );
            } // bad serial number comparison
        }
        else
        {
            sprintf
               (
               tempStr,
               "Could not find a serial number in file %s",
               (const char *)fileName
               );
            //exx.Report(tempStr);

            GenericDlog::DLog
               (
               int(m_testId),
               brick1Slot,
               brick1Chan,
               false, // test failed
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               DLOG_SCALE_NONE,
               DLOG_UNIT_BOOL,
               tempStr
               );
        }
    }
} // TestMemoryStick




// -----------------------------------------------------------------------------
// ----------------- end test memory stick
// ----------------------------------------------------------------------------}




static float srcLevel = -3.0;
static double testFreq = 0;




void ConnectTwoPorts
(
   unsigned portNum1to32,
   unsigned measurePort1to32,
   bool     use10dbPath
   )
{
    char tempStr[1024];

    sprintf
       (
       tempStr,
       "ConnectTwoPorts(port = %u, port = %u, %s)",
       portNum1to32,
       measurePort1to32,
       use10dbPath ? "RF_AUTOCAL_THRU_10DB" : "RF_AUTOCAL_THRU"
       );
    //EnterExit ex(tempStr, &eeeo, &eewf);

    PinM sourcePortName = ConvertREDDRAGONPortNumberToPortName(portNum1to32);
    PinM measurePortName = ConvertREDDRAGONPortNumberToPortName(measurePort1to32);

    RF.ConnectAutoCalLoadBoard
       (
       sourcePortName,
       measurePortName,
       use10dbPath ? RF_AUTOCAL_THRU_10DB : RF_AUTOCAL_THRU
       );
    TIME.Wait(1000e-3);

} // ConnectTwoPorts




void ConnectToPowerSensor(unsigned portNum1to32)
{
    //RF.OpenAutoCalLoadBoard (false);
    PinM sourcePortName = ConvertREDDRAGONPortNumberToPortName(portNum1to32);

    RF.ConnectAutoCalLoadBoard(sourcePortName, RF_AUTOCAL_POWER_SENSOR);
    TIME.Wait(100e-3);

} // ConnectToPowerSensor




void DefineSetup(unsigned portNum1to32)
{
    PinM sourcePortName = ConvertREDDRAGONPortNumberToPortName(portNum1to32);
    RF.DefineSetup("MySetup", sourcePortName, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.ResolveSetup("MySetup");

    RF.SelectSetup("MySetup");
    TIME.Wait(50e-3);

} // DefineSetup




void DefineSetup
(
   unsigned portNum1to32,
   unsigned measurePort1to32
   )
{
    PinM sourcePortName  = ConvertREDDRAGONPortNumberToPortName(portNum1to32);
    PinM measurePortName = ConvertREDDRAGONPortNumberToPortName(measurePort1to32);

    RF.DefineSetup("MySetup", sourcePortName, RF_SOURCE_CW, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", measurePortName, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    RF.SelectSetup("MySetup");
    TIME.Wait(50e-3);

} // DefineSetup




void SourceOnPort(unsigned portNum1to32)
{
    PinM sourcePortName = ConvertREDDRAGONPortNumberToPortName(portNum1to32);

    RF.SetSource(sourcePortName, srcLevel, testFreq);
    TIME.Wait(50e-3);

} // SourceOnPort




float SourceOnPortMeasureOnPort
(
   unsigned sourcePort1to32,
   unsigned measurePort1to32
   )
{
    char tempStr[1024];

    sprintf
       (
       tempStr,
       "SourceOnPortMeasureOnPort(sourcePort = %u, measurePort = %u)",
       sourcePort1to32,
       measurePort1to32
       );
    //EnterExit ex(tempStr, &eeeo, &eewf);

    // digitizer stuff

    const float IFfreq         = 1.101e6;
    const float digSampleRate  = 4.096e6;
    const unsigned captureSize = 4096;
    unsigned digM = (int)((captureSize * IFfreq) / digSampleRate);
    unsigned digN = captureSize;
    FloatM1D dArraySV(digN);
    float powerDbm;

    PinM sourcePortName = ConvertREDDRAGONPortNumberToPortName(sourcePort1to32);
    // pins for talking to autocalibration board

    // calculate the source brick and source module numbers from the source port

    unsigned brickNum1or2;
    unsigned portModuleNum1to4;
    unsigned outputPath;
    unsigned portWithinModule1to4;
    ConvertREDDRAGONPortNumToBrickEtc
       (
       sourcePort1to32,     // input
       brickNum1or2,        // output
       portModuleNum1to4,   // output
       outputPath,          // output
       portWithinModule1to4 // output
       );

    unsigned mBrick;
    unsigned mModule;
    unsigned mInPath;
    unsigned mPortWithinModule1to4;
    PinM measurePortName;

    // calculate the measure brick and module numbers from the measure port

    measurePortName = ConvertREDDRAGONPortNumberToPortName(measurePort1to32);

    ConvertREDDRAGONPortNumToBrickEtc
       (
       measurePort1to32,     // input
       mBrick,               // output
       mModule,              // output
       mInPath,              // output
       mPortWithinModule1to4 // output
       );

    // Initialize the measure port path setup

    PinML mmeasurePortName = measurePortName;
    //FloatS mdigSampleRate = digSampleRate;
    //UnsignedS mcaptureSize = captureSize;
    //FloatM m50e6 = 50e6f;
    //RFPrecisionS precision = RF_HIGH_PRECISION;
    //UnsignedS s512 = 512;
    //RFAverageModeS sRF_AVERAGE_UTP = RF_AVERAGE_UTP;
    //UnsignedS s1 = 1;
    //BoolS sfalse = false;
 /*   RF.SetDigitizer
       (
       mmeasurePortName,
       digSampleRate,
       captureSize,
       50e6f,
       RF_HIGH_PRECISION,
       512, // number of averages
       RF_AVERAGE_UTP,
       1,
       false // LowSampling
       );*/
    //srcLevel -=3.0;
    //cout << "Source Port, Level, Freq " << sourcePortName << "\t" << srcLevel<< "\t"  << testFreq;
/*
    RF.SetMeasureUser
       (
       measurePortName,
       RF_SCALAR,
       0.0, // IF DSA
       testFreq,
       IFfreq,
       RF_FILTER_LOW_PASS,
       1e6, // diplexer freq
       1e6  // filter freq
       );*/
       
    RFDIAG.SetMeasureUser(measurePortName, RF_RCV_PATH_4, RF_SCALAR, 0.0, testFreq, IFfreq, RF_FILTER_LOW_PASS, 1.0e6, UTL_VOID);
    RF.SetDigitizer(measurePortName, digSampleRate, captureSize, 50e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);

    RF.SetSource(sourcePortName, srcLevel, testFreq);
    TIME.Wait(50e-3);
       
    RF.Prepare();

    TIME.Wait(50e-3);

    RF.StartMeasure(measurePortName);
    TIME.Wait(10e-3);

    FloatM powerM = 0;
    FloatM simM = 0;
    RF.ReadPower(measurePortName, powerM, simM);
    powerDbm = powerM[SITE_1];


    sprintf
       (
       tempStr,
       "Measure port %u read %6.2f dBm with port %u sourcing",
       measurePort1to32,
       (double)powerDbm,
       sourcePort1to32
       );
    //ex.Report(tempStr);

    return powerDbm;
} // SourceOnPortMeasureOnPort




float PowerSensorReading(unsigned portNum1to32)
{
    char tempStr[1024];
    FloatM powerMeterReading;
    float powerDbm;

    sprintf
       (
       tempStr,
       "PowerSensorReading(port = %u)",
       portNum1to32
       );
    //EnterExit ex(tempStr, &eeeo, &eewf);

    PinM srcPortName = ConvertREDDRAGONPortNumberToPortName(portNum1to32);

    RF.MeasureAutoCalLoadBoardPower
       (
       srcPortName,
       srcLevel,
       FloatS(testFreq),
       powerMeterReading,
       0.0
       );
    powerDbm = powerMeterReading[SITE_1];

    sprintf
       (
       tempStr,
       "Power sensor read %5.2f on REDDRAGON port %d",
       (double)powerDbm,
       (int)portNum1to32
       );
    //ex.Report(tempStr);

    return powerDbm;
} //  PowerSensorReading




void REDDRAGONCheckAutoLoadBoard::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.

    //EnterExit ex("InitParams()", &eeeo, &eewf);

    if(DCVTrace)
    {
        cout << endl
           << "Executing -> "
           << GetInternalName()
           << "::InitParams()"
           << endl;
    }

} // InitParams




void REDDRAGONCheckAutoLoadBoard::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.

    //EnterExit ex("TaskSetup()", &eeeo, &eewf);

    if(DCVTrace)
    {
        cout << endl
           << "Executing -> "
           << GetInternalName()
           << "::TaskSetup()"
           << endl;
    }
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckAutoLoadBoard::TaskSetup", "EXIT");
        return;
    }

} // TaskSetup




void REDDRAGONCheckAutoLoadBoard::TestPortSwitches(void)
{
    unsigned baseTestId = m_testId;
    char tempStr[1024];

    //EnterExit ex("TestPortSwitches()", &eeeo, &eewf);

    // datalogger stuff

    char commentString[1024];
    int numDigits = 3;
    FloatS limitTarget, limitHigh, limitLow;

    std::vector<CalCheckerSwitch> portSwitches;

    CalCheckerSwitch s1("S1");
    CalCheckerSwitch s2("S2");
    CalCheckerSwitch s3("S3");
    CalCheckerSwitch s4("S4");
    CalCheckerSwitch s19("S19");
    CalCheckerSwitch s20("S20");
    CalCheckerSwitch s21("S21");
    CalCheckerSwitch s22("S22");

    CalCheckerPort port(0);

    port.m_portNum = 1;
    s1.m_ports.push_back(port);
    port.m_portNum = 9;
    s1.m_ports.push_back(port);
    portSwitches.push_back(s1);

    port.m_portNum = 17;
    s2.m_ports.push_back(port);
    port.m_portNum = 25;
    s2.m_ports.push_back(port);
    port.m_portNum = 5;
    s2.m_ports.push_back(port);
    port.m_portNum = 13;
    s2.m_ports.push_back(port);
    port.m_portNum = 21;
    s2.m_ports.push_back(port);
    port.m_portNum = 29;
    s2.m_ports.push_back(port);
    portSwitches.push_back(s2);

    port.m_portNum = 2;
    s3.m_ports.push_back(port);
    port.m_portNum = 10;
    s3.m_ports.push_back(port);
    port.m_portNum = 18;
    s3.m_ports.push_back(port);
    port.m_portNum = 26;
    s3.m_ports.push_back(port);
    port.m_portNum = 6;
    s3.m_ports.push_back(port);
    port.m_portNum = 14;
    s3.m_ports.push_back(port);
    portSwitches.push_back(s3);

    port.m_portNum = 22;
    s4.m_ports.push_back(port);
    port.m_portNum = 30;
    s4.m_ports.push_back(port);
    portSwitches.push_back(s4);

    port.m_portNum = 3;
    s19.m_ports.push_back(port);
    port.m_portNum = 11;
    s19.m_ports.push_back(port);
    portSwitches.push_back(s19);

    port.m_portNum = 19;
    s20.m_ports.push_back(port);
    port.m_portNum = 27;
    s20.m_ports.push_back(port);
    port.m_portNum = 7;
    s20.m_ports.push_back(port);
    port.m_portNum = 15;
    s20.m_ports.push_back(port);
    port.m_portNum = 23;
    s20.m_ports.push_back(port);
    port.m_portNum = 31;
    s20.m_ports.push_back(port);
    portSwitches.push_back(s20);

    port.m_portNum = 4;
    s21.m_ports.push_back(port);
    port.m_portNum = 12;
    s21.m_ports.push_back(port);
    port.m_portNum = 20;
    s21.m_ports.push_back(port);
    port.m_portNum = 28;
    s21.m_ports.push_back(port);
    port.m_portNum = 8;
    s21.m_ports.push_back(port);
    port.m_portNum = 16;
    s21.m_ports.push_back(port);
    portSwitches.push_back(s21);

    port.m_portNum = 24;
    s22.m_ports.push_back(port);
    port.m_portNum = 32;
    s22.m_ports.push_back(port);
    portSwitches.push_back(s22);

    //HwgLinked<CalCheckerSwitch> *switchUnderTest;
    //HwgLinked<CalCheckerPort> * connectedToSensor,*sourcingPort;

    unsigned hundreds = 0;

    for
       (
         int i = 0; //switchUnderTest = portSwitches.First();
         i < portSwitches.size(); //switchUnderTest;
         i++ //switchUnderTest = switchUnderTest->Next()
         )
    { // for all portSwitches
        CalCheckerSwitch* switchUnderTest = &portSwitches[i];
        hundreds += 100;

        sprintf
           (
           tempStr,
           "Testing switch %s",
           switchUnderTest->GetChars()
           );
        //EnterExit ex(tempStr, &eeeo, &eewf);

        unsigned tens = 0;

        for
           (
             int j = 0; //connectedToSensor = switchUnderTest->m_ports.First();
             j < switchUnderTest->m_ports.size(); //connectedToSensor;
             j++ //connectedToSensor = connectedToSensor->Next()
             )
        { // for all positions
            CalCheckerPort* connectedToSensor = &(switchUnderTest->m_ports[j]);
            tens += 10;

            sprintf
               (
               tempStr,
               "Connecting port %u to sensor",
               connectedToSensor->m_portNum
               );
            //EnterExit ex(tempStr, &eeeo, &eewf);

            if((!evenPortsAvailable) && !(connectedToSensor->m_portNum & 1))
            {
                // it's an even port number and we don't have the even brick
                sprintf
                   (
                   tempStr,
                   "Port %u is even and we don't have an even brick",
                   connectedToSensor->m_portNum
                   );
                //ex.Report(tempStr);
                continue; // blow out and get to next iteration
            }

            // need a setup before we can connect
            DefineSetup(connectedToSensor->m_portNum);
            ConnectToPowerSensor(connectedToSensor->m_portNum);

            unsigned ones = 0;

            for
               (
                 int k = 0; //sourcingPort = switchUnderTest->m_ports.First();
                 k < switchUnderTest->m_ports.size(); //sourcingPort;
                 k++ //sourcingPort = sourcingPort->Next()
                 )
            { // for all positions
                CalCheckerPort* sourcingPort = &(switchUnderTest->m_ports[k]);
                ones += 1;

                sprintf
                   (
                   tempStr,
                   "sourcing on port %u %s power sensor connected to port %u",
                   sourcingPort->m_portNum,
                   sourcingPort->m_portNum == connectedToSensor->m_portNum ? "and" : "but",
                   connectedToSensor->m_portNum
                   );
                //EnterExit ex(tempStr, &eeeo, &eewf);

                if((!evenPortsAvailable) && !(sourcingPort->m_portNum & 1))
                {
                    // it's an even port number and we don't have the even brick
                    sprintf
                       (
                       tempStr,
                       "Port %u is even and we don't have an even brick",
                       sourcingPort->m_portNum
                       );
                    //ex.Report(tempStr);
                    continue;
                }

                if(connectedToSensor->m_connects && sourcingPort->m_disconnects)
                {
                    // no need to test this port combination

                    sprintf
                       (
                       tempStr,
                       "Already found that port %u can connect and port %u can disconnect",
                       connectedToSensor->m_portNum,
                       sourcingPort->m_portNum
                       );
                    //ex.Report(tempStr);
                    continue;
                }

                DefineSetup(sourcingPort->m_portNum); // need a setup before we can connect
                SourceOnPort(sourcingPort->m_portNum);

                float powerDbm = PowerSensorReading(sourcingPort->m_portNum);

                // datalogger stuff
                sprintf
                   (
                   commentString,
                   "port %u connected to sensor, port %u sourcing, sensor power %5.2f dBm",
                   connectedToSensor->m_portNum,
                   sourcingPort->m_portNum,
                   (double)powerDbm
                   );

                m_testId = baseTestId + hundreds + tens + ones;

                if(sourcingPort->m_portNum == connectedToSensor->m_portNum)
                {
                    // testing for a connection

                    // datalogger stuff
                    limitTarget = minPowerWhenSignalPresent + 10;
                    limitHigh   = minPowerWhenSignalPresent + 20;
                    limitLow    = minPowerWhenSignalPresent;
                    pDatalogger->DLog
                       (
                       m_testId,
                       ConvertREDDRAGONPortNumberToPortName(connectedToSensor->m_portNum),
                       powerDbm,
                       limitTarget,
                       limitLow,
                       limitHigh,
                       DLOG_SCALE_NONE,
                       DLOG_UNIT_DBM,
                       commentString,
                       numDigits
                       );

                    if(powerDbm >= minPowerWhenSignalPresent)
                    {
                        // good
                        // testing for a connection and we've got enough power

                        connectedToSensor->m_connects = true;
                    }
                    else // power too low for connection
                    {
                        // bad
                        // we're checking for connection and power is too low

                        sprintf
                           (
                           tempStr,
                           "Error:  %5.2f dBm measured by power sensor with port %u "
                           "connected is less than acceptable level of %5.2f dBm",
                           (double)powerDbm,
                           connectedToSensor->m_portNum,
                           (double)minPowerWhenSignalPresent
                           );
                        //ex.Report(tempStr);
                        continue;
                    } // power too low for connection
                }
                else // testing for disconnect
                {
                    // datalogger stuff
                    limitTarget = maxPowerWhenSignalAbsent - 55;
                    limitHigh   = maxPowerWhenSignalAbsent;
                    limitLow    = -999;

                    // Datalog twice, once to detect failures with tight limits, and once with wide limits for the STDF file due to multi-modal distribution
                    DcvDlogControl::SetStdfEnable(false);
                    pDatalogger->DLog
                       (
                       m_testId,
                       ConvertREDDRAGONPortNumberToPortName(connectedToSensor->m_portNum),
                       powerDbm,
                       limitTarget,
                       limitLow,
                       limitHigh,
                       DLOG_SCALE_NONE,
                       DLOG_UNIT_DBM,
                       commentString,
                       numDigits
                       );
                    DcvDlogControl::SetStdfEnable(true);
                    pDatalogger->DLog
                       (
                       m_testId,
                       ConvertREDDRAGONPortNumberToPortName(connectedToSensor->m_portNum),
                       powerDbm,
                       limitTarget,
                       limitLow,
                       -limitLow,
                       DLOG_SCALE_NONE,
                       DLOG_UNIT_DBM,
                       commentString,
                       numDigits
                       );

                    if(powerDbm <= maxPowerWhenSignalAbsent)
                    {
                        // good
                        // we're checking for disconnect and the power
                        // is small enough

                        sourcingPort->m_disconnects = true;
                    }
                    else // no man's land
                    {
                        sprintf
                           (
                           tempStr,
                           "Error:  %5.2f dBm measured by power sensor with port %u "
                           "sourcing but disconnected is greater than acceptable "
                           "level of %5.2f dBm",
                           (double)powerDbm,
                           sourcingPort->m_portNum,
                           (double)maxPowerWhenSignalAbsent
                           );
                        //ex.Report(tempStr);
                    }
                } // testing for disconnect
            } // for all positions
        } // for all positions
    } // for all portSwitches
} // TestPortSwitches




void REDDRAGONCheckAutoLoadBoard::MeasureMiddleSwitches(PortsAndAttenStruct ports[])
{
    char tempStr[1024];
    float powerDbm, thruReading;
    unsigned ix;

    // datalogger stuff

    char commentString[1024];
    int numDigits = 3;
    FloatS limitTarget, limitHigh, limitLow;

    //EnterExit ex("MeasureMiddleSwitches(ports)", &eeeo, &eewf);

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    for( ix = 0; ports[ix].m_sourcePort; ++ix )
    {
        ++m_testId;

        sprintf
           (
           tempStr,
           "source port %u measure port %u with %u db atten",
           ports[ix].m_sourcePort,
           ports[ix].m_measurePort,
           ports[ix].m_atten
           );
        //ex.Report(tempStr);

        // need a setup before we can connect
        DefineSetup(ports[ix].m_sourcePort, ports[ix].m_measurePort);

        ConnectTwoPorts
           (
           ports[ix].m_sourcePort,
           ports[ix].m_measurePort,
           ports[ix].m_atten
           );
        powerDbm = SourceOnPortMeasureOnPort
           (
           ports[ix].m_sourcePort,
           ports[ix].m_measurePort
           );
        
        float minPower, maxPower;
        if(!ports[ix].m_atten)
        {
            thruReading = powerDbm;
            minPower = srcLevel + minMiddleSwitchThruPower;
            maxPower = srcLevel + maxMiddleSwitchThruPower;
        }
        else
        {
            // the 10dB path has a tighter tolerance around the thru reading
            // which MUST have directly preceded this reading.
            // So the ports[] table needs to be constructed to read the thru
            // and then the 10 dB path next.

            minPower = thruReading - 10 - middleSwitch10dbTolerance; 
            maxPower = thruReading - 10 + middleSwitch10dbTolerance;
        }

        sprintf
           (
           commentString,
           "source port %u connected to port %u with %u db atten measured %5.2f dBm",
           ports[ix].m_sourcePort,
           ports[ix].m_measurePort,
           ports[ix].m_atten,
           (double)powerDbm
           );

        // datalogger stuff
        limitHigh   = maxPower;
        limitLow    = minPower;
        limitTarget = (limitHigh + limitLow) / 2;
        pDatalogger->DLog
           (
           m_testId,
           ConvertREDDRAGONPortNumberToPortName(ports[ix].m_sourcePort),
           powerDbm,
           limitTarget,
           limitLow,
           limitHigh,
           DLOG_SCALE_NONE,
           DLOG_UNIT_DBM,
           commentString,
           numDigits
           );

        if((powerDbm <= maxPower) && (powerDbm >= minPower))
        {
            // good
            ports[ix].m_pass = true;
        }
        else
        {
            // bad
            sprintf
               (
               tempStr,
               "Bad:  source port %u measured by port %u as %5.2f dBm connected by %s"
               " is out of limits %5.2f to %5.2f dBm",
               (unsigned)ports[ix].m_sourcePort,
               (unsigned)ports[ix].m_measurePort,
               (double)powerDbm,
               ports[ix].m_atten ? "10_DB" : "THRU",
               (double)minPower,
               (double)maxPower
               );
            //ex.Report(tempStr);
            ports[ix].m_pass = false;
        }
    } // for all ports
} // MeasureMiddleSwitches



#ifdef UNUSED_CODE
void REDDRAGONCheckAutoLoadBoard::TestCharacterizationFactors()
{
    std::vector<RFS::LBInt> reddragonConnectionModeToString;

    reddragonConnectionModeToString = { RFS::LBInt("RF_AUTOCAL_DISCONNECTED", RF_AUTOCAL_DISCONNECTED),
                                    RFS::LBInt("RF_AUTOCAL_OPEN", RF_AUTOCAL_OPEN),
                                    RFS::LBInt("RF_AUTOCAL_SHORT", RF_AUTOCAL_SHORT),
                                    RFS::LBInt("RF_AUTOCAL_50OHM", RF_AUTOCAL_50OHM),
                                    RFS::LBInt("RF_AUTOCAL_75OHM", RF_AUTOCAL_75OHM),
                                    RFS::LBInt("RF_AUTOCAL_THRU", RF_AUTOCAL_THRU),
                                    RFS::LBInt("RF_AUTOCAL_THRU_10DB", RF_AUTOCAL_THRU_10DB),
                                    RFS::LBInt("RF_AUTOCAL_POWER_SENSOR", RF_AUTOCAL_POWER_SENSOR),
                                    RFS::LBInt("RF_AUTOCAL_NOISE_SOURCE", RF_AUTOCAL_NOISE_SOURCE),
                                    RFS::LBInt("RF_AUTOCAL_EXTERNAL_SOURCE", RF_AUTOCAL_EXTERNAL_SOURCE),
                                    RFS::LBInt("RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR) };

    std::vector<RFS::LBKeyedIntList> illegalReddragonPortCombinations;

    // Following are the ILLEGAL combinations for a system using an REDDRAGON cal fixture

    illegalReddragonPortCombinations = { RFS::LBKeyedIntList(1,{5,9,13,17,21,25,29}),
                                     RFS::LBKeyedIntList(3,{7,11,15,19,23,27,31}),
                                     RFS::LBKeyedIntList(9,{1,5,13,17,21,25,29}),
                                     RFS::LBKeyedIntList(11,{3,7,15,19,23,27,31}),
                                     RFS::LBKeyedIntList(22,{2,6,10,14,18,26,30}),
                                     RFS::LBKeyedIntList(24,{4,8,11,16,20,28,32}),
                                     RFS::LBKeyedIntList(30,{2,6,10,14,18,22,26}),
                                     RFS::LBKeyedIntList(32,{4,8,11,16,20,24,28}) };
                                     
//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       1,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(9)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(5)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(13)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(17)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(21)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(25)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(29))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       9,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(1)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(5)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(13)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(17)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(21)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(25)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(29))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       22,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(30)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(2)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(6)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(10)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(14)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(18)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(26))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       30,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(22)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(2)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(6)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(10)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(14)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(18)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(26))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       3,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(11)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(7)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(15)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(19)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(23)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(27)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(31))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       11,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(3)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(7)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(15)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(19)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(23)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(27)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(31))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       24,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(32)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(4)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(8)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(12)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(16)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(20)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(28))     // or this port
//       );

//    illegalReddragonPortCombinations += RFS::LBKeyedIntList
//       (
//       32,                          // this port is paired with
//       Dio96SimpleIntList(Dio96SimpleInt(24)) +   //    this port
//       Dio96SimpleIntList(Dio96SimpleInt(4)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(8)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(12)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(16)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(20)) +   // or this port
//       Dio96SimpleIntList(Dio96SimpleInt(28))     // or this port
//       );

    char tempStr[1024];
    //EnterExit exx("TestCharacterizationFactors()", &eeeo, &eewf);

    FloatS limitTarget, limitHigh, limitLow;
    limitHigh   = 50.0f;
    limitLow    = 1 + 1e-9f;
    limitTarget = (limitHigh + limitLow) / 2;
    limitTarget = 2.0f;

    unsigned portNum;

    for( portNum = 1; portNum <= 32; portNum += reddragonCalFixture ? 1 : 2 )
    {
        sprintf(tempStr, "port %d", portNum);
        //EnterExit exx(tempStr, &eeeo, &eewf);

        if(reddragonCalFixture && (numBricks == 1) && !(portNum & 1))
        {
            //exx.Report("skipping even port number since only one brick");
        }

        PinM portName = ConvertREDDRAGONPortNumberToPortName(portNum);

        //exx.Report(ConvertREDDRAGONPortNumberToPortName(portNum));

        int mode;
        for
           (
             mode = RF_AUTOCAL_OPEN;
             mode <= (reddragonCalFixture ?
                      RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR : // reddragon
                      RF_AUTOCAL_NOISE_SOURCE); // rf16
             mode += 1
             )
        {
            if((mode == RF_AUTOCAL_THRU) ||
               (mode == RF_AUTOCAL_THRU_10DB))
            {
                continue;
            }
            sprintf
               (
               tempStr,
               "testing mode %s [%d]",
               RFS::LBInt::Find(reddragonConnectionModeToString, mode),
               mode
               );
            //EnterExit exx(tempStr, &eeeo, &eewf);

            double freq;
            for( freq = 1e9f; freq <= 6e9f; freq += 2e9f )
            {
                FloatM testFreq = freq;
                FloatM1D gammaCalFactor;
                RF.ReadAutoCalLoadBoardFactors
                   (
                   portName,
                   RF_AUTOCAL_CONNECT_MODE(mode),
                   testFreq,
                   gammaCalFactor,
                   UTL_VOID
                   );
                double re = 0;
                double im = 0;

                // datalogger stuff

                if(mode == RF_AUTOCAL_OPEN)
                {
                    limitHigh   = RF_AUTOCAL_OPEN_max;
                    limitLow    = RF_AUTOCAL_OPEN_min;
                    limitTarget = (limitHigh + limitLow) / 2;
                    re = gammaCalFactor[SITE_1][0];
                    im = gammaCalFactor[SITE_1][1];
                }

                if(mode == RF_AUTOCAL_SHORT)
                {
                    limitHigh   = RF_AUTOCAL_SHORT_max;
                    limitLow    = RF_AUTOCAL_SHORT_min;
                    limitTarget = (limitHigh + limitLow) / 2;
                    re = gammaCalFactor[SITE_1][0];
                    im = gammaCalFactor[SITE_1][1];
                }

                if(mode == RF_AUTOCAL_50OHM)
                {
                    limitHigh   = RF_AUTOCAL_50OHM_max;
                    limitLow    = RF_AUTOCAL_50OHM_min;
                    limitTarget = (limitHigh + limitLow) / 2;
                    re = gammaCalFactor[SITE_1][0];
                    im = gammaCalFactor[SITE_1][1];
                }

                if(mode == RF_AUTOCAL_75OHM)
                {
                    limitHigh   = RF_AUTOCAL_75OHM_max;
                    limitLow    = RF_AUTOCAL_75OHM_min;
                    limitTarget = (limitHigh + limitLow) / 2;
                    re = gammaCalFactor[SITE_1][0];
                    im = gammaCalFactor[SITE_1][1];
                }

                if((mode == RF_AUTOCAL_THRU) ||
                   (mode == RF_AUTOCAL_POWER_SENSOR) ||
                   (mode == RF_AUTOCAL_NOISE_SOURCE) ||
                   (mode == RF_AUTOCAL_EXTERNAL_SOURCE) ||
                   (mode == RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR))
                {
                    limitHigh   = RF_AUTOCAL_THRU_max;
                    limitLow    = RF_AUTOCAL_THRU_min;
                    limitTarget = (limitHigh + limitLow) / 2;
                    re = gammaCalFactor[SITE_1][2];
                    im = gammaCalFactor[SITE_1][3];
                }

                HwgComplex cpx(re, im);
                float magDb = cpx.MagDb();

                if((magDb <= limitLow) || (magDb >= limitHigh))
                {
                    sprintf
                       (
                       tempStr,
                       "l@@k:  mag (db) of %f outside limits %f to %f",
                       double(magDb),
                       double(limitLow),
                       double(limitHigh)
                       );
                    //exx.Report(tempStr);
                }

                sprintf
                   (
                   tempStr,
                   "%s port %u %6.0f MHz = re %f, im %f",
                   RFS::LBInt::Find(reddragonConnectionModeToString, mode),
                   portNum,
                   double(freq / 1e6f),
                   re, im
                   );
                //exx.Report(tempStr);

                pDatalogger->DLog
                   (
                   ++m_testId,
                   ConvertREDDRAGONPortNumberToPortName(portNum),
                   float(cpx.MagDb()),
                   limitTarget,
                   limitLow,
                   limitHigh,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_DBM,
                   tempStr,
                   int(3) // numDigits
                   );
            } // freq
        } // mode
    } // port

    // now do thru and thru_10db
    for( portNum = 1; portNum <= 32; portNum += 1 )
    {
        if(reddragonCalFixture && (numBricks == 1) && !(portNum & 1))
        {
            //exx.Report("skipping even port number since only one brick");
        }

        unsigned portNum2;
        for( portNum2 = 1; portNum2 <= 32; portNum2 += 1 )
        {
            sprintf(tempStr, "port %d to port %d", portNum, portNum2);
            //EnterExit exx(tempStr, &eeeo, &eewf);

            if(portNum == portNum2)
            {
                //exx.Report("skipping");
                continue;
            }
            if((portNum & 7) == (portNum2 & 7))
            {
                //exx.Report("skipping");
                continue; // ports are in the same module
            }

            if(reddragonCalFixture && (numBricks == 1) && !(portNum2 & 1))
            {
                //exx.Report("skipping even port number since only one brick");
            }

            if(reddragonCalFixture)
            {
                if
                   (
                    RFS::LBKeyedIntList::Find
                    (
                      illegalReddragonPortCombinations,
                      portNum,
                      portNum2
                      )
                    )
                {
                    //exx.Report("skipping unsupported REDDRAGON port combination");
                    continue;
                }
            }
            else if(!HasRf16CalFixtureCharacterization(portNum, portNum2))
            {
                //exx.Report("skipping unsupported RF16 port combination");
                continue; // rf16
            }


            PinM portName = ConvertREDDRAGONPortNumberToPortName(portNum);
            PinM portName2 = ConvertREDDRAGONPortNumberToPortName(portNum2);

            int mode;
            for
               (
                 mode  = RF_AUTOCAL_THRU;
                 mode <= RF_AUTOCAL_THRU_10DB;
                 mode += 1
                 )
            {
                double freq;
                for( freq = 1e9f; freq <= 6e9f; freq += 2e9f )
                {
                    FloatM testFreq = freq;
                    FloatM1D gammaCalFactor;
                    RF.ReadAutoCalLoadBoardFactors
                       (
                       portName,
                       portName2,
                       RFAutoCalConnectModeS(mode),
                       testFreq,
                       gammaCalFactor,
                       UTL_VOID
                       );
                    double re = gammaCalFactor[SITE_1][2];
                    double im = gammaCalFactor[SITE_1][3];
                    HwgComplex cpx(re, im);

                    sprintf
                       (
                       tempStr,
                       "%s port %u to port %u %6.0f MHz = re %f, im %f",
                       RFS::LBInt::Find(reddragonConnectionModeToString, mode),
                       portNum,
                       portNum2,
                       double(freq / 1e6f),
                       re, im
                        //  cpx.PrintToString0_360().c_str()
                       );
                    //exx.Report(tempStr);

                    // datalogger stuff

                    if(mode == RF_AUTOCAL_THRU)
                    {
                        limitHigh   = RF_AUTOCAL_THRU_max;
                        limitLow    = RF_AUTOCAL_THRU_min;
                        limitTarget = (limitHigh + limitLow) / 2;
                    }

                    if(mode == RF_AUTOCAL_THRU_10DB)
                    {
                        limitHigh   = RF_AUTOCAL_THRU_10DB_max;
                        limitLow    = RF_AUTOCAL_THRU_10DB_min;
                        limitTarget = (limitHigh + limitLow) / 2;
                    }

                    pDatalogger->DLog
                       (
                       ++m_testId,
                       ConvertREDDRAGONPortNumberToPortName(portNum),
                       float(cpx.MagDb()),
                       limitTarget,
                       limitLow,
                       limitHigh,
                       DLOG_SCALE_NONE,
                       DLOG_UNIT_DBM,
                       tempStr,
                       int(3) // numDigits
                       );
                } // freq
            } // mode
        } // port2
    } // port
} // TestCharacterizationFactors
#endif //UNUSED_CODE



float MeasureOnPort
(
   double   testFreq,
   unsigned measurePort1to32
   )
{
    char tempStr[1024];

    sprintf
       (
       tempStr,
       "MeasureOnPort(measurePort = %u)",
       measurePort1to32
       );
    //EnterExit ex(tempStr, &eeeo, &eewf);

    // digitizer stuff

    const float IFfreq         = 1.101e6;
    const float digSampleRate  = 4.096e6;
    const unsigned captureSize = 4096;
    unsigned digM = (int)((captureSize * IFfreq) / digSampleRate);
    unsigned digN = captureSize;
    FloatM1D dArraySV(digN);
    float powerDbm;

    // calculate the source brick and source module numbers from the source port

    unsigned mBrick;
    unsigned mModule;
    unsigned mInPath;
    unsigned mPortWithinModule1to4;
    PinM measurePortName;

    // calculate the measure brick and module numbers from the measure port

    measurePortName = ConvertREDDRAGONPortNumberToPortName(measurePort1to32);

    ConvertREDDRAGONPortNumToBrickEtc
       (
       measurePort1to32,     // input
       mBrick,               // output
       mModule,              // output
       mInPath,              // output
       mPortWithinModule1to4 // output
       );

    // Initialize the measure port path setup

    PinML mmeasurePortName = measurePortName;
    //FloatM mdigSampleRate = digSampleRate;
    //UnsignedM mcaptureSize = captureSize;
    //FloatM m50e6 = 50e6f;
    //RFPrecisionS precision = RF_HIGH_PRECISION;
    //UnsignedS s512 = 512;
    //RFAverageModeS sRF_AVERAGE_UTP = RF_AVERAGE_UTP;
    //UnsignedS s1 = 1;
    //BoolS sfalse = false;
    RF.SetDigitizer
       (
       mmeasurePortName,
       digSampleRate,
       captureSize,
       50e6,
       RF_HIGH_PRECISION,
       512, // number of averages
       RF_AVERAGE_UTP,
       1,
       false // LowSampling
       );

    RF.SetMeasureUser
       (
       measurePortName,
       RF_SCALAR,
       0.0, // IF DSA
       FloatS(testFreq),
       IFfreq,
       RF_FILTER_BAND_PASS,
       1e6, // diplexer freq
       1e6  // filter freq
       );
    RF.Prepare();

    TIME.Wait(50e-3);

    RF.StartMeasure(measurePortName);
    TIME.Wait(10e-3);

    FloatM powerM = 0;
    FloatM simM = 0;
    RF.ReadPower(measurePortName, powerM, simM);
    powerDbm = powerM[SITE_1];


    sprintf
       (
       tempStr,
       "Measure port %u read %6.2f dBm",
       measurePort1to32,
       (double)powerDbm
       );
    //ex.Report(tempStr);

    return powerDbm;

} // MeasureOnPort




void REDDRAGONCheckAutoLoadBoard::TestExternalSource()
{
    char tempStr[256];
    //EnterExit exx("TestExternalSource()", &eeeo, &eewf);

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    bool vaunixToPowerMeterGood = true;

    bool everTestedPowerOff = false;
    unsigned portNum;
    for( portNum = 1; portNum <= 3; portNum += 2 )
    {
        sprintf(tempStr, "port %d", portNum);
        //EnterExit exx(tempStr, &eeeo, &eewf);

        PinM portName = ConvertREDDRAGONPortNumberToPortName(portNum);

        //exx.Report(ConvertREDDRAGONPortNumberToPortName(portNum));

        RF.DefineSetup
           (
           "ExternalSourceSetup",
           portName,
           RF_MEASURE
           );
        RF.ResolveSetup("ExternalSourceSetup");
        RF.SelectSetup("ExternalSourceSetup");

        RF.ConnectAutoCalLoadBoard(portName, RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);

        RF.SetAutoCalLoadBoardExternalSourceOff();

        double freq = 8e9;
        double level = 0;

        FloatM freqM  = freq;
        FloatM levelM = level;

        int sourceOn;
        for( sourceOn = 1; sourceOn >= 0; --sourceOn )
        {
            RF.SetAutoCalLoadBoardExternalSource(levelM, freqM);

            if(sourceOn)
            {
                RF.SetAutoCalLoadBoardExternalSourceOn();
            }
            else
            {
                everTestedPowerOff = true;
                RF.SetAutoCalLoadBoardExternalSourceOff();
            }
            TIME.Wait(0.1f);

            double powerDbm = PowerSensorReading(portNum);

            FloatM1D fixtureGain;
            RF.ReadAutoCalLoadBoardFactors
               (
               portName,
               RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR,
               freqM,
               fixtureGain,
               UTL_VOID
               );

            double re = fixtureGain[SITE_1][2]; // s21 real
            double im = fixtureGain[SITE_1][3]; // s21 imaginary
            HwgComplex cpx(re, im);
            double gainDb = 20 * log10(cpx.Mag());
            powerDbm -= gainDb;
            sprintf
               (
               tempStr,
               "port %d request %5.1f dBm %s at %6.1f MHz is actually %5.2f",
               portNum,
               level,
               sourceOn ? "power ON" : "power OFF",
               freq / 1e6,
               powerDbm
               );
            //exx.Report(tempStr);

            sprintf
               (
               tempStr,
               "external source to port %u's power sensor measured %5.2f dBm %s",
               portNum,
               (double)powerDbm,
               sourceOn ? "power ON" : "power OFF"
               );

            // datalogger stuff
            FloatS limitTarget, limitHigh, limitLow;
            limitHigh   = sourceOn ? externalSourceOnMax : externalSourceOffMax;
            limitLow    = sourceOn ? externalSourceOnMin : externalSourceOffMin;
            if(sourceOn)
            {
                limitTarget = (limitHigh + limitLow) / 2;
                if(powerDbm < limitLow)
                {
                    vaunixToPowerMeterGood = false;
                }
            }
            else
            {
                limitTarget = -100.0f; 
            }

            if(sourceOn)
            {
                // Datalog once
                pDatalogger->DLog
                   (
                   ++m_testId,
                   ConvertREDDRAGONPortNumberToPortName(portNum),
                   powerDbm,
                   limitTarget,
                   limitLow,
                   limitHigh,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_DBM,
                   tempStr,
                   int(3) // numDigits
                   );
            }
            else
            {
                // Datalog twice, once to detect failures with tight limits, and once with wide limits for the STDF file due to multi-modal distribution
                DcvDlogControl::SetStdfEnable(false);
                pDatalogger->DLog
                   (
                   ++m_testId,
                   ConvertREDDRAGONPortNumberToPortName(portNum),
                   powerDbm,
                   limitTarget,
                   limitLow,
                   limitHigh,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_DBM,
                   tempStr,
                   int(3) // numDigits
                   );
                DcvDlogControl::SetStdfEnable(true);
                pDatalogger->DLog
                   (
                   ++m_testId,
                   ConvertREDDRAGONPortNumberToPortName(portNum),
                   powerDbm,
                   limitTarget,
                   limitLow,
                   -limitLow,
                   DLOG_SCALE_NONE,
                   DLOG_UNIT_DBM,
                   tempStr,
                   int(3) // numDigits
                   );
            } // if (sourceOn) Datalog
        } // or (sourceOn
    } // port

    RF.SetAutoCalLoadBoardExternalSourceOn();
    
    vector<double> testFreq {6e9, 7e9, 8e9};
    int numFreqs = testFreq.size();
    double level = 0;

    // Dig settings
    const float IFfreq         = 1.101e6;
    const float digSampleRate  = 4.096e6;
    const unsigned captureSize = 4096;
    unsigned digM = (int)((captureSize * IFfreq) / digSampleRate);
    unsigned digN = captureSize;
    FloatM1D dArraySV(digN);

    for( portNum = 1; portNum <= 32; portNum += evenPortsAvailable ? 1 : 2 )
    {
      sprintf(tempStr, "external source to port %d", portNum);
      //EnterExit exx(tempStr, &eeeo, &eewf);

      PinM portName = ConvertREDDRAGONPortNumberToPortName(portNum);

      //exx.Report(ConvertREDDRAGONPortNumberToPortName(portNum));

      RF.DefineSetup
        (
         "ExternalSourceSetup",
         portName,
         RF_MEASURE
        );
      RF.ResolveSetup("ExternalSourceSetup");
      RF.SelectSetup("ExternalSourceSetup");

      RF.ConnectAutoCalLoadBoard(portName, RF_AUTOCAL_EXTERNAL_SOURCE);

      for ( unsigned int freqIndex = 0; freqIndex < numFreqs; ++ freqIndex)
      {
        ++m_testId;                
        double freq(testFreq[freqIndex]);
        FloatM freqM  = freq;
        FloatM levelM = level;

        PinML mmeasurePortName = portName;        
        RF.SetDigitizer
          (
           mmeasurePortName,
           digSampleRate,
           captureSize,
           50e6,
           RF_HIGH_PRECISION,
           64/*512*/, //1 number of averages
           RF_AVERAGE_POWER,  //RF_AVERAGE_UTP
           1,
           false // LowSampling
          );

        RF.SetMeasureUser
          (
           portName,
           RF_SCALAR,
           0.0, // IF DSA
           FloatS(freq),
           IFfreq,
           RF_FILTER_BAND_PASS,
           1e6, // diplexer freq
           1e6  // filter freq
          );
        RF.Prepare();
        TIME.Wait(50e-3);

        RF.SetAutoCalLoadBoardExternalSource(levelM, freqM);
        TIME.Wait(ExtSourceDelay);

        // Capture 10 times and check range to make sure the Vaunix is not
        // walking
        FloatS1D measuredData(10, 0);
        for (int loop(0); loop < 10; ++loop) {
          RF.StartMeasure(portName);
          if(!using_sim) TIME.Wait(SourceDelay + DigitizerDelay);                      
          FloatM1D digRdgM1D(1);
          FloatM1D expDigRdgM1D(1, 0);
          RF.SetTimeout( 1.0 );
          RF.Wait( portName );
          RF.ReadPower(portName, digRdgM1D, expDigRdgM1D);
          double powerDbm = digRdgM1D[SITE_1][0];

          REDDRAGON_TRACE_COUT << "Programmed Level: " << level 
            << " Frequency: " << freq
            << " Measured: " << digRdgM1D[SITE_1][0]
            << " Loop: " << loop
            << std::endl;

          measuredData[loop] = digRdgM1D[SITE_1][0];

          FloatM1D fixtureGain;
          RF.ReadAutoCalLoadBoardFactors
            (
             portName,
             RF_AUTOCAL_EXTERNAL_SOURCE,
             freqM,
             fixtureGain,
             UTL_VOID
            );

          double re = fixtureGain[SITE_1][2]; // s21 real
          double im = fixtureGain[SITE_1][3]; // s21 imaginary
          HwgComplex cpx(re, im);
          double gainDb = 20 * log10(cpx.Mag());
          powerDbm -= gainDb;
          sprintf
            (
             tempStr,
             "external source request %5.1f dBm at %6.1f MHz read on port %d %5.2f dBx",
             level,
             freq / 1e6,
             portNum,
             powerDbm
            );
          //exx.Report(tempStr);

          sprintf
            (
             tempStr,
             "external source to port %u measured %5.2f dBm %5.2fGHz Loop %u",
             portNum,
             (double)powerDbm,
             (freq/1e9),
             loop+1
            );

          // datalogger stuff
          FloatS limitTarget, limitHigh, limitLow;
          limitHigh   = externalSourceToPortMax;
          limitLow    = externalSourceToPortMin;
          limitTarget = (limitHigh + limitLow) / 2;

          if(vaunixToPowerMeterGood && (powerDbm < limitLow))
          {
            // Vaunix to power meter was good but to a port was bad.
            // This could indicate a 10 MHz problem.

            //exx.Report(">>>> Check calibration fixture synthesizer's 10 MHz reference");

            pDatalogger->DLog
              (
               m_testId, 
               ConvertREDDRAGONPortNumberToPortName(portNum),
               powerDbm,
               limitTarget,
               limitLow,
               limitHigh,
               DLOG_SCALE_NONE,
               DLOG_UNIT_DBM,
               ">>>> Check calibration fixture synthesizer's 10 MHz reference",
               int(3) // numDigits
              );
          } // vaunix to power meter good but to port is bad -- 10 MHz problem possible

          pDatalogger->DLog  
            (
             m_testId,
             ConvertREDDRAGONPortNumberToPortName(portNum),
             powerDbm,
             limitTarget,
             limitLow,
             limitHigh,
             DLOG_SCALE_NONE,
             DLOG_UNIT_DBM,
             tempStr,
             int(3) // numDigits
            );
        } // for loop
        double min = MATH.Min(measuredData);
        double max = MATH.Max(measuredData);
        double range = std::abs(max-min);
        std::stringstream comment;
        comment << "Digitizer Measure, Level " << level << "dBm, Freq: " << freq/1e9 << "GHz" << " Range";
        pDatalogger->DLog(  m_testId+1000, ConvertREDDRAGONPortNumberToPortName(portNum),  range, 0.0,  TR_NO_FLOAT,  0.8,   DLOG_SCALE_NONE,  DLOG_UNIT_DB,  comment.str().c_str(),   4);                        


      } // for freq
    } // port
} // TestExternalSource




void REDDRAGONCheckAutoLoadBoard::DCVTaskExecute() // Used to execute a Task
{
    char tempStr[256];
    //EnterExit exx("DCVTaskExecute()", &eeeo, &eewf);

    // Basic task attributes

    if(DCVTrace)
    {
        cout << endl
           << "Executing -> "
           << GetInternalName()
           << "::DCVTaskExecute()"
           << endl;
        cout << endl
           << "\tBASIC TASK ATTRIBUTES"
           << endl;
        cout << "\tInternalName: "
           << GetInternalName()
           << endl;
        cout << "\tExternalName: "
           << GetExternalName()
           << endl;
        cout << "\tDescription: "
           << GetDescription()
           << endl;
        cout << "\tStdfName: "
           << GetSTDFName()
           << endl;
    }
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckAutoLoadBoard::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    numBricks          = RFDIAG.GetNumBricks();             // set global variable
    fixtureType        = RF.GetAutoCalLoadBoardType();      // set global variable

    sprintf
       (
       tempStr,
       "Reported cal fixture type is %s",
       //(fixtureType == RF_AUTOCAL_16) ? "RF_AUTOCAL_16" :
                                        (fixtureType == RF_AUTOCAL_32) ? "RF_AUTOCAL_32" :
                                                                         "RF_AUTOCAL_NONE"
       );
    //exx.Report(tempStr);

    reddragonCalFixture     = (fixtureType == RF_AUTOCAL_32);    // set global variable
    evenPortsAvailable = reddragonCalFixture && (RFDIAG.GetBrickSlot(RF_BRICK_2) != -1) && isBrickSelected(2); // set global variable
    brick1Slot = 0;
    brick2Slot = 0;
    brick1Chan = 0;
    brick2Chan = 0;

    // determine slot and channel
    for( unsigned port = 1; port < 3; ++port )
    {
        PinM pinm = ConvertREDDRAGONPortNumberToPortName(port);
        const utl_IPinML& ipins = UTL_GetInternalPinML(pinm);
        utl_IPinMLIter ipinsIter = ipins.Begin();
        if(!ipinsIter.End())
        {
            if(port == 1)
            {
                brick1Slot = (*ipinsIter).GetBoardSlot();
                brick1Chan = (*ipinsIter).GetBoardChannel();
            }
            else
            {
                brick2Slot = (*ipinsIter).GetBoardSlot();
                brick2Chan = (*ipinsIter).GetBoardChannel();
            }
        }
    }

    srcLevel = -20;
    testFreq = 1e9f;

    //RF.OpenAutoCalLoadBoard (false);




// ---------------------------------------------------------------{
// -------------- test memory stick
// ----------------------------------------------------------------

    m_testId = 0;
    if(reddragonCalFixture)
    {
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_MemoryStick");
        //EnterExit exx("Testing memory stick", &eeeo, &eewf);
        TestMemoryStick();
    }

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test external source
// ----------------------------------------------------------------

    m_testId = 0;
    if(0)
    {
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_CharacterizationData");
        //TestCharacterizationFactors();
    } // scope

    m_testId = 0;
    if(1) //reddragonCalFixture
    {
        //EnterExit exx("Testing external source", &eeeo, &eewf);
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_ExternalSource");
        TestExternalSource();
    }

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test all ports to the power sensors
// ----------------------------------------------------------------

    if (1)
    {
        m_testId = 0;
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_PortSwitches");
        TestPortSwitches();
    }

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test transfer switches
// ----------------------------------------------------------------

// can't do this test unless we have even-numbered ports

/*
    port  1 to port  2 via thru
    port  1 to port  2 via 10 dB
    port 17 to port  2 via thru
    port 17 to port 22 via thru
    port  3 to port  4 via thru
    port  3 to port  4 via 10 dB
    port 19 to port  4 via thru
    port 19 to port 24 via thru
*/
    m_testId = 0;
    if(evenPortsAvailable)
    {
        //EnterExit ex("Testing transfer switches", &eeeo, &eewf);
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_TransferSwitches");

        m_testId = 1;
        // we don't test the second brick but we need to supress the "u" in the summary
        GenericDlog::DLog
           (
           int(m_testId),
           brick2Slot,
           brick2Chan,
           true, // test passed
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           DLOG_SCALE_NONE,
           DLOG_UNIT_BOOL,
           ""
           );

        PortsAndAttenStruct ports[] =
        {
            1,  2,  0, false,
            1,  2, 10, false, // the thru needs to preceed the 10 db path
            17,  2,  0, false,
            17, 22,  0, false,
            3,  4,  0, false,
            3,  4, 10, false, // the thru needs to preceed the 10 db path
            19,  4,  0, false,
            19, 24,  0, false,
            0,  0,  0, false // indicates end of list
        };
        MeasureMiddleSwitches(ports);

    } // evenPortsAvailable

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test two middle switches
// ----------------------------------------------------------------

/*
    port 1 to port 3 via thru
    source on port 1 and measure on port 3
    port 1 to port 3 via 10 dB
    source on port 1 and measure on port 3
*/
    {
        //EnterExit ex("testing two middle switches", &eeeo, &eewf);
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_LeftRightInterconnect");

        m_testId = 1;
        // we don't test the second brick but we need to supress the "u" in the summary
        GenericDlog::DLog
           (
           int(m_testId),
           brick2Slot,
           brick2Chan,
           true, // test passed
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           DLOG_SCALE_NONE,
           DLOG_UNIT_BOOL,
          ""
           );

        PortsAndAttenStruct ports[] =
        {
            1,  3,  0, false,
            1,  3, 10, false, // the thru needs to preceed the 10 db path
            0,  0,  0, false // indicates end of list
        };
        m_testId = 0;
        MeasureMiddleSwitches(ports);
    } // scope

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test noise source
// ----------------------------------------------------------------

/*
    noise source to port 1
    noise source off - do noise measurement
    noise source on  - do noise measurement
    noise source to port 3
    noise source off - do noise measurement
    noise source on  - do noise measurement
*/
    m_testId = 0;
    TestNoise();

// ---------------------------------------------------------------}




// ---------------------------------------------------------------{
// -------------- test open, short, 50 ohm, 75 ohms
// ----------------------------------------------------------------

/*
    port  1 to short, open, 50 ohms, 75 ohms
    port  3 to short, open, 50 ohms, 75 ohms
    port 22 to short, open, 50 ohms, 75 ohms
    port 24 to short, open, 50 ohms, 75 ohms

    Do S11 vector measurement on each termination standard
*/
    m_testId = 0;

    if(0) // until we get a good way to do this test
    {
        pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_VectorStandards");
        //CheckVectorStandards();
    }

// ---------------------------------------------------------------}




} // DCVTaskExecute




void REDDRAGONCheckAutoLoadBoard::TestNoise(void)
{

/*
    noise source to port 1
    noise source off - do noise measurement
    noise source on  - do noise measurement
    noise source to port 3
    noise source off - do noise measurement
    noise source on  - do noise measurement
*/

    RF.Initialize();
    //ResetMuxesAndPorts();

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    
    char tempStr[1024];

    // datalogger stuff

    char commentString[1024];
    int numDigits = 3;
    FloatS limitTarget, limitHigh, limitLow;

    //EnterExit ex("TestNoise()", &eeeo, &eewf);

    pDatalogger->DLogTestTitle("REDDRAGONCheckAutoLoadBoard_Noise");

    if(numBricks > 1)
    {
        // we don't test the second brick but we need to supress the "u" in the summary
        GenericDlog::DLog
           (
           int(m_testId),
           brick2Slot,
           brick2Chan,
           true, // test passed
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           TR_NO_FLOAT,
           DLOG_SCALE_NONE,
           DLOG_UNIT_BOOL,
           ""
           );
    }

    double noiseOn, noiseOff, powerDbm;
    double mean;

    const float    LOOffset      = 1.101E6;
    const unsigned digNumSamples = 4096;
    const float    digSampleRate = digNumSamples * 1000;
    const float    filterValue   = 1e6f;
    const float    diplexerValue = 7e6f;
    const float    rfFreq        = 1e9f;
    const float    expectedPower = -76.0;

    FloatM1D dataArray1;

    unsigned msrPortNum = 1;

    // do this for port 1 and 3

    for( msrPortNum = 1; msrPortNum <= 3; msrPortNum += 2 )
    {
        PinM msrPortName = ConvertREDDRAGONPortNumberToPortName(msrPortNum);

        RF.DefineSetup
           (
           "NoiseSetup",
           msrPortName,
           RF_MEASURE
           );
        RF.ResolveSetup("NoiseSetup");
        RF.SelectSetup("NoiseSetup");

        RF.ConnectAutoCalLoadBoard(msrPortName, RF_AUTOCAL_NOISE_SOURCE);
        TIME.Wait(0.1);

        // --------------- noise off ---------------------------

        RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);

        /* { // >>>>>>>>>>>>>>>>>>>>>><<<<<<<<<<<<>>>>>>>>>>>>

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM& MaxLevel,
   const FloatM& Frequency,
   const FloatM& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM& FilterFrequency
);

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM1D& MaxLevel,
   const FloatM1D& Frequency,
   const FloatM1D& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM1D& FilterFrequency
);

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM& MaxLevel,
   const FloatM& Frequency,
   const FloatM& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM& FilterFrequency,
   const FloatM& DiplexerFrequency
);

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM1D& MaxLevel,
   const FloatM1D& Frequency,
   const FloatM1D& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM1D& FilterFrequency,
   const FloatM1D& DiplexerFrequency
);

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM& MaxLevel,
   const FloatM& Frequency,
   const FloatM& LOOffset,
   const FloatM& OccupiedBandwidth
);

RF.SetMeasureUser
(
   const PinML& Pins,
   const RFMeasureModeS& Mode,
   const FloatM1D& MaxLevel,
   const FloatM1D& Frequency,
   const FloatM1D& LOOffset,
   const FloatM1D& OccupiedBandwidth
);

-------------------- special diag versions of the function:

RFDIAG.SetMeasureUser
(
   const PinML& Pins,
   const RFRcvPathS& Path, // establishes a specific measure path
   const RFMeasureModeS& Mode,
   const FloatM& Level,
   const FloatM& Frequency,
   const FloatM& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM& FilterFrequency,
   const FloatM& DiplexerFrequency,
   const RFIFPathS& if_path = RF_IF_PATH_AUTO,
   const UnsignedS& Harmonic = 1
);

RFDIAG.SetMeasureUser
(
   const PinML& Pins,
   const RFRcvPathS& Path, // establishes a specific measure path
   const RFMeasureModeS& Mode,
   const FloatM1D& Level,
   const FloatM1D& Frequency,
   const FloatM1D& LOOffset,
   const RFFilterTypeS& FilterType,
   const FloatM1D& FilterFrequency,
   const FloatM1D& DiplexerFrequency,
   const RFIFPathS& if_path = RF_IF_PATH_AUTO,
   const UnsignedS& Harmonic = 1
);

---------------- SetDigitizer

RF.SetDigitizer
(
   const PinML& Pins,
   const FloatM& SampleRate,
   const UnsignedM& Samples,
   const FloatM& FilterFrequency,
   const RFPrecisionS& Precision,
   const UnsignedS& Averages,
   const RFAverageModeS& AverageMode,
   const UnsignedS& Loops,
   const BoolS& LowSampling
);

RF.SetDigitizer
(
   const PinML& Pins,
   const FloatM& ConverterRate,
   const UnsignedM& DecimationRatio,
   const UnsignedM& Samples,
   const FloatM& FilterFrequency,
   const RFPrecisionS& Precision,
   const UnsignedS& Averages,
   const RFAverageModeS& AverageMode,
   const UnsignedS& Loops,
   const BoolS& LowSampling
);

RF.SetDigitizer
(
   const PinML& Pins,
   const FloatM& SampleRate,
   const UnsignedM& Samples,
   const FloatM& FilterFrequency,
   const RFPrecisionS& Precision,
   const UnsignedS& Averages,
   const RFAverageModeS& AverageMode,
   const UnsignedS& Loops,
   const BoolS& LowSampling,
   const FloatM& Carrier,
   const RFFrequencyTypeS& FrequencyType,
   const FloatM& Frequency
);

RF.SetDigitizer
(
   const PinML& Pins,
   const FloatM& ConverterRate,
   const UnsignedM& DecimationRatio,
   const UnsignedM& Samples,
   const FloatM& FilterFrequency,
   const RFPrecisionS& Precision,
   const UnsignedS& Averages,
   const RFAverageModeS& AverageMode,
   const UnsignedS& Loops,
   const BoolS& LowSampling,
   const FloatM& Carrier,
   const RFFrequencyTypeS& FrequencyType,
   const FloatM& Frequency
);

-------------------- special diag version of the function:

RFDIAG.SetDigitizer
(
   const PinML& Pins,
   const FloatM& ConverterRate,
   const UnsignedM& DecimationRatio,
   const UnsignedM& Samples,
   const FloatM& FilterFrequency,
   const RFPrecisionS& Precision,
   const UnsignedS& Loops,
   const UnsignedS& Averages,
   const RFAverageModeS& AverageMode,
   const BoolS& LowSampling,
   const FloatM& Carrier,
   const RFFrequencyTypeS& FrequencyType,
   const FloatM& Frequency,
   const BoolS& SyncDDC, // this is unique to the diag version
   const BoolS& UTPSync  // this is unique to the diag version
);

-------------------- read time domain

RF.ReadTimeDomain
(
   const PinM& Pin,
   const RFDataModeS& DataMode,
   FloatM1D& Data,
   const FloatM1D& SimData
);

RF.ReadTimeDomain
(
   const PinML& Pins,
   const RFDataModeS& DataMode,
   FloatM2D& Data,
   const FloatM2D& SimData
);

RF.ReadTimeDomain
(
   const PinM& Pin,
   const UnsignedS& Offset,
   const UnsignedS& Samples,
   const RFDataModeS& DataMode,
   FloatM1D& Data,
   const FloatM1D& SimData
);

RF.ReadTimeDomain
(
   const PinML& Pins,
   const UnsignedS& Offset,
   const UnsignedS& Samples,
   const RFDataModeS& DataMode,
   FloatM2D& Data,
   const FloatM2D& SimData
);

} */ // >>>>>>>>>>>>>>>>>>>>>><<<<<<<<<<<<>>>>>>>>>>>>

        int numofAverages = 1;

        RFDIAG.SetMeasureUser
           (
           msrPortName,
           RF_RCV_PATH_1,
           RFMeasureModeS(RF_SCALAR),
           FloatM(expectedPower),
           FloatM(rfFreq),
           FloatM(LOOffset),
           RFFilterTypeS(RF_FILTER_BAND_PASS),
           FloatS(filterValue),
           FloatS(diplexerValue)
           );

        RF.SetDigitizer
           (
           msrPortName,
           digSampleRate,
           digNumSamples,
           100e6, // FilterFrequency,
           RF_HIGH_PRECISION, // RFPrecisionS& Precision,
           1, // UnsignedS& Averages,
           RF_AVERAGE_UTP, // RFAverageModeS& AverageMode,
           1, // UnsignedS& Loops,
           true // BoolS& LowSampling
           );

        RF.Prepare();

        TIME.Wait(0.1f);

        noiseOff = 0;
        for( int n = 0; n < numofAverages; n++ )
        {
            RF.StartMeasure(msrPortName);
            TIME.Wait(0.1f);
            RF.ReadTimeDomain
               (
               msrPortName,
               RF_DATA_RAW, // RFDataModeS& DataMode,
               dataArray1,  // FloatM1D& Data,
               UTL_VOID     // FloatM1D& SimData
               );
            noiseOff +=
               MATH.SumOfSquares
               (
               dataArray1[SITE_1] - MATH.Average(dataArray1[SITE_1])
               ) / digNumSamples;
        }

        noiseOff /= numofAverages;

        powerDbm = 10.0f * log10(noiseOff);

        sprintf
           (
           tempStr,
           "port %u noise off = %8.6f %5.2f dBx",
           (unsigned)msrPortNum,
           (double)noiseOff,
           (double)powerDbm
           );
        //ex.Report(tempStr);

        noiseOff = powerDbm;

        // datalogger stuff
        sprintf
           (
           commentString,
           "port %u measured noise OFF %5.2f dBm",
           (unsigned)msrPortNum,
           (double)powerDbm
           );

        limitHigh   = noiseOffMax;
        limitLow    = noiseOffMin;
        limitTarget = (limitHigh + limitLow) / 2;
        pDatalogger->DLog
           (
           ++m_testId,
           ConvertREDDRAGONPortNumberToPortName(msrPortNum),
           powerDbm,
           limitTarget,
           limitLow,
           limitHigh,
           DLOG_SCALE_NONE,
           DLOG_UNIT_DBM,
           commentString,
           numDigits
           );

        if((powerDbm > noiseOffMax) || (powerDbm < noiseOffMin))
        {
            sprintf
               (
               tempStr,
               "bad:  port %u noise off %5.2f dBm out of limits of %5.2f to %5.2f",
               (unsigned)msrPortNum,
               (double)powerDbm,
               (double)noiseOffMin,
               (double)noiseOffMax
               );
            //ex.Report(tempStr);
        }

        // --------------- noise on ----------------------------


        RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
        RF.SetMeasureUser
           (
           msrPortName,
           RF_SCALAR,
           expectedPower,
           rfFreq,
           LOOffset,
           RF_FILTER_BAND_PASS,
           FloatS(filterValue),
           FloatS(diplexerValue)
           );

        RF.SetDigitizer
           (
           PinML(msrPortName),
           digSampleRate,
           digNumSamples,
           50e6f,
           RF_HIGH_PRECISION,
           512,
           RF_AVERAGE_UTP,
           1,
           false // LowSampling
           );

        RF.Prepare();

        TIME.Wait(1.0);  //Let noise source settle out first

        RF.StartMeasure(msrPortName);
        TIME.Wait(0.1);

        RF.ReadTimeDomain(msrPortName, RF_DATA_RAW, dataArray1, UTL_VOID);
        mean = 0;
        for( int x = 0; x < digNumSamples; x++ )
        {
            mean += dataArray1[SITE_1][x];
        }
        mean /= digNumSamples;

        noiseOn = 0;
        for( int x = 0; x < digNumSamples; x++ )
        {
            noiseOn += pow((dataArray1[SITE_1][x] - mean), 2);
        }

        noiseOn  = sqrt(noiseOn / digNumSamples);
        powerDbm = 10.0f * log10(noiseOn);

        sprintf
           (
           tempStr,
           "port %u noise on  = %8.6f %5.2f dBx, mean = %8.6f",
           (unsigned)msrPortNum,
           (double)noiseOn,
           (double)powerDbm,
           (double)mean
           );
        //ex.Report(tempStr);

        noiseOn = powerDbm;

        // datalogger stuff
        sprintf
           (
           commentString,
           "port %u measured noise ON %5.2f dBm",
           (unsigned)msrPortNum,
           (double)powerDbm
           );

        if(using_sim)
        {
            limitHigh   = 16.0;
            limitLow    = 12.0;
        }
        else
        {
            limitHigh   = noiseOff + noiseOnOffDelta + noiseOnOffDeltaSlop;
            limitLow    = noiseOff + noiseOnOffDelta - noiseOnOffDeltaSlop;
        }
        limitTarget = (limitHigh + limitLow) / 2;

        pDatalogger->DLog
           (
           ++m_testId,
           ConvertREDDRAGONPortNumberToPortName(msrPortNum),
           powerDbm,
           limitTarget,
           limitLow,
           limitHigh,
           DLOG_SCALE_NONE,
           DLOG_UNIT_DBM,
           commentString,
           numDigits
           );

        if((powerDbm > limitHigh) || (powerDbm < limitLow))
        {
            sprintf
               (
               tempStr,
               "bad:  port %u noise on  %5.2f dBm out of limits of %5.2f to %5.2f",
               (unsigned)msrPortNum,
               (double)powerDbm,
               (double)limitLow,
               (double)limitHigh
               );
            //ex.Report(tempStr);
        }
        
        RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
        RF.ConnectAutoCalLoadBoard(msrPortName, RF_AUTOCAL_DISCONNECTED);
        TIME.Wait(0.1);
        RF.DeleteSetup("NoiseSetup");

        
    } // for ports 1 and 3

} // TestNoise




// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckAutoLoadBoard::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    {
        //EnterExit ex((const char *)"TaskCleanup()", &eeeo, &eewf);

        if(DCVTrace)
        {
            cout << endl
               << "Executing -> "
               << GetInternalName()
               << "::TaskCleanup()"
               << endl;
        }

    } // scope to finish //EnterExit before the CloseLogFile()

} // TaskCleanup




void REDDRAGONCheckAutoLoadBoard::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.

    //EnterExit ex((const char *)"UpdateCharParams()", &eeeo, &eewf);

    if(DCVTrace)
    {
        cout << endl
           << "Executing -> "
           << GetInternalName()
           << "::UpdateCharParams()"
           << endl;
    }

} // UpdateCharParams




UDSTASK_CLASS(REDDRAGONCheckAutoLoadBoard)












