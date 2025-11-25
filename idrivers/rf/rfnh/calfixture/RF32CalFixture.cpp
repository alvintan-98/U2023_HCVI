#include "RF32CalFixture.h"    // First include to assure can compile standalone.

//------------------------------------------------------------------------------------------
// rf32calfixture.cpp
//------------------------------------------------------------------------------------------
// 2011-04-22 dmarshal
//------------------------------------------------------------------------------------------




//------------------------------------------------------------------------------------------
// INCLUDES
//------------------------------------------------------------------------------------------

// Dio96
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <asm/types.h>
#include <sys/ioctl.h>
#include <linux/hiddev.h>
#include <dirent.h>
#include <sys/utsname.h> // for uname call

#include <sys/types.h>
#include <sys/stat.h>

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "LMShid.h" // for Vaunix Lab Brick 6-8 GHz source
#include <stdbool.h>

#include "LoadBoardType.h"    // RF_LBType
#include "PortsSpF.h"
#include "support_lib/rf_support/rf32_autocal_utils.cpp"
#include "VectorZFlash.h"
#include "InventoryTag.h"
#include "LbSupport.h"      // LB_TYPE
#include "StringArray.h"
#include "LoadBoard.h"
#include "ENRTable.h"

// sti

// system
#include "stdlib.h"

// idrivers/config
//
#include "xseries_rf32_brick/RF32_BRICKGlobals.h"

// lc-comp/core/testerbus
//
#include "UnisonDriver.h"

extern StiTesterApi* tester;

using namespace UTL;

static CLoadBoard*  *CharacterizationArrays = 0;
static CENRTable     bogusEnrTable;
static CENRTable    *enrTablePointer = 0;

bool CalFixtureClass::m_printFileInfo = false;


//------------------------------------------------------------------------------------------
// DEFINITIONS
//------------------------------------------------------------------------------------------




//------------------------------------------------------------------------------------------
// LOCAL DATA
//------------------------------------------------------------------------------------------
static const int FakeModeForNoiseSourceZ = -1;
static bool DEBUG_MESSAGES = false; 




// ------------------------------------------------------------------------------{
//
// Rf32 Cal fixture
//
// -------------------------------------------------------------------------------
#define NumDio96Ports 16

static char SerialNumber[16];
static unsigned int g_InsertionCnt = 0;
static unsigned int g_AutoLBSwitchCnt[24];
static time_t g_timeStamp;
static bool g_readInsertionCnt = false;
static bool g_readSwitchCnt = false;

static const char SerialNumHeader[]    = "Board Serial Number:";
static const char CalDateHeader[]      = "Calibration Date:";
static const char CalDueDateHeader[]   = "Calibration Due Date:";
static const char TimeStampHeader[]    = "Last Insertion Timestamp:";
static const char InsertionCntHeader[] = "Insertion Count:";
static const char SwitchCntHeader[]    = "Switch actuation Count:";
static const char PowerSensor1Header[] = "Power_sensor_A1:";
static const char PowerSensor2Header[] = "Power_sensor_A2:";




// ------------- infrastructure independent of HID ------------------------------{
// ------------------------------------------------------------------------------
//
// RF32 cal fixture infrastructure independent of HID
//
// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------




// --------- Cal Fixture Classes ------------------------------------------------{




// returns 1 or 2 for sensor A1 or A2
int CalFixtureClass::GetRf32PowerSensorForPort(int port1to32)
{
    /*
        port  sensor
         1     1
         2     1
         3     2
         4     2
         5     1
         6     1
         7     2
         8     2
         9     1
        10     1
        11     2
        12     2
        13     1
        14     1
        15     2
        16     2
        17     1
        18     1
        19     2
        20     2
        21     1
        22     1
        23     2
        24     2
        25     1
        26     1
        27     2
        28     2
        29     1
        30     1
        31     2
        32     2
    */

    int ix;
    for (ix = 0; ix < 8; ++ix)
    {
        if ((port1to32 == ((ix * 4) + 1)) || (port1to32 == ((ix * 4) + 2)))
        {
            return 1;
        }
        if ((port1to32 == ((ix * 4) + 3)) || (port1to32 == ((ix * 4) + 4)))
        {
            return 2;
        }
    }
    return 1; // this should never happen
}




class Rf32CalFixtureClass : public CalFixtureClass
{

    DEVID m_vaunixDeviceID;

    DEVID FindVaunixSource(int serialNum);

    enum
    {
        m_maxSerialNumbers = 10
    };

    int m_numSerialNumbers;
    int m_serialNumbers[m_maxSerialNumbers];


    typedef enum
    {
        rf32CalFixtureOpen,
        rf32CalFixtureShort,
        rf32CalFixture50ohms,
        rf32CalFixture75ohms,
        rf32CalFixturePowerSensor,
        rf32CalFixtureExternalSource,
        rf32CalFixtureNoiseSource
    } Rf32CalFixtureTerminations;


    void ConnectToTermination(unsigned port1, Rf32CalFixtureTerminations term);


    void ConnectTwoPorts(unsigned port1, unsigned port2, bool use10db = false);


    bool ReadLBInfoFile(bool printFileInfo);


    void WriteLbInfoFile(bool printInfo);


public:


    // constructor
    Rf32CalFixtureClass(const char* name);


    bool IsStillPresent(void);


    void StartConnections(void);


    void EndConnections(void);


    bool IsValid(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0);
    void Connect(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0);


    void SetNoisePower(bool noisePowerOn);


    bool NoisePowerIsOn(void);


    bool ExternalSourceOn(bool powerOn, int serialNum);


    bool ExternalSourceSetFreqAndPower(double freq, double powerDbm, int serialNum);


    const int* GetExternalSourceSerialNumbers(int& numSerialNumbers)
    {
        numSerialNumbers = m_numSerialNumbers;
        return m_serialNumbers;
    }


    void WriteFiles(bool printFileInfo);


    int GetRelayTransitionCount(unsigned int relay);


    int GetNumRelayContacts(void);


}; // class Rf32CalFixtureClass




class ErrorCalFixtureClass : public CalFixtureClass
{
public:


   ~ErrorCalFixtureClass(void)
   {
   }


    // constructor
    ErrorCalFixtureClass(const char* name)
    : CalFixtureClass(name)
    {
    }


    bool IsValid(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0)
    {
        return false;
    }


    void Connect(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0)
    {
    }


    void SetNoisePower(bool)
    {
    }


    bool NoisePowerIsOn(void)
    {
        return false;
    }


    void WriteFiles(bool)
    {
    }


    bool ReadLBInfoFile(bool)
    {
        return false;
    }


    int GetRelayTransitionCount(unsigned int)
    {
        return 0;
    }


    int GetNumRelayContacts(void)
    {
        return 0;
    }

}; // class ErrorCalFixtureClass




// --------- Cal Fixture Classes ------------------------------------------------}




// ------------- globals independent of HID -------------------------------------{




int       CalFixtureClass::m_characterizationCount = 0;
HwgString CalFixtureClass::lbInfoFileName    = HwgString("LB_INFO.txt");
HwgString CalFixtureClass::lbInfoBakFileName = HwgString("LB_INFO_BAK.txt");




static Dio96Byte dio96FirstPortA   ("FirstPortA");
static Dio96Byte dio96FirstPortB   ("FirstPortB");
static Dio96Byte dio96FirstPortClo ("FirstPortC_lo");
static Dio96Byte dio96FirstPortChi ("FirstPortC_hi");
static Dio96Byte dio96SecondPortA  ("SecondPortA");
static Dio96Byte dio96SecondPortB  ("SecondPortB");
static Dio96Byte dio96SecondPortClo("SecondPortC_lo");
static Dio96Byte dio96SecondPortChi("SecondPortC_hi");
static Dio96Byte dio96ThirdPortA   ("ThirdPortA");
static Dio96Byte dio96ThirdPortB   ("ThirdPortB");
static Dio96Byte dio96ThirdPortClo ("ThirdPortC_lo");
static Dio96Byte dio96ThirdPortChi ("ThirdPortC_hi");
static Dio96Byte dio96FourthPortA   ("FourthPortA");
static Dio96Byte dio96FourthPortB   ("FourthPortB");
static Dio96Byte dio96FourthPortClo ("FourthPortC_lo");
static Dio96Byte dio96FourthPortChi ("FourthPortC_hi");
static Dio96Byte dummyByte;




static Dio96Byte* allBytes[NumDio96Ports] =
{
    &dio96FirstPortA,
    &dio96FirstPortB,
    &dio96FirstPortClo,
    &dio96FirstPortChi,
    &dio96SecondPortA,
    &dio96SecondPortB,
    &dio96SecondPortClo,
    &dio96SecondPortChi,
    &dio96ThirdPortA,
    &dio96ThirdPortB,
    &dio96ThirdPortClo,
    &dio96ThirdPortChi,
    &dio96FourthPortA,
    &dio96FourthPortB,
    &dio96FourthPortClo,
    &dio96FourthPortChi
};




static Rf32_1_2Switch   s1   ("S1",
                              &dio96FirstPortA, 0); // ----- first port A

static Rf32_1_6Switch   s2   ("S2",
                              &dio96FirstPortA, 1,
                              &dio96FirstPortA, 2,
                              &dio96FirstPortA, 3,
                              &dio96FirstPortA, 4,
                              &dio96FirstPortA, 5,
                              &dio96FirstPortA, 6);

static Rf32_1_6Switch   s3   ("S3",
                              &dio96FirstPortA, 7,
                              &dio96FirstPortB, 0, // ----- first port B
                              &dio96FirstPortB, 1,
                              &dio96FirstPortB, 2,
                              &dio96FirstPortB, 3,
                              &dio96FirstPortB, 4);

static Rf32_1_2Switch   s4   ("S4",
                              &dio96FirstPortB, 5);

static Rf32_A_BSwitch   s5   ("S5",
                              &dio96FirstPortB, 6);

static Rf32_A_BSwitch   s6   ("S6",
                              &dio96FirstPortB, 7);

static Rf32_1_6Switch   s78  ("S7and8",
                              &dio96FirstPortClo, 0, // ----- first port C
                              &dio96FirstPortClo, 1,
                              &dio96FirstPortClo, 2,
                              &dio96FirstPortClo, 3,
                              &dio96FirstPortChi, 0,
                              &dio96FirstPortChi, 1);

static Rf32_1_6Switch   s9   ("S9",
                              &dio96FirstPortChi, 2,
                              &dio96FirstPortChi, 3,
                              &dummyByte, 0,
                              &dio96SecondPortA, 0, // ----- second port A
                              &dio96SecondPortA, 1,
                              &dummyByte, 0);

static Rf32_1_6Switch   s10  ("S10",
                              &dio96SecondPortA, 2,
                              &dio96SecondPortA, 3,
                              &dummyByte, 0,
                              &dio96SecondPortA, 4,
                              &dio96SecondPortA, 5,
                              &dummyByte, 0);

static Rf32_1_2Switch   s11  ("S11",
                              &dio96SecondPortA, 6);

static Rf32_1_6Switch   s12  ("S12",
                              &dio96SecondPortA, 7,
                              &dio96SecondPortB, 0, // ----- second port B
                              &dio96SecondPortB, 1,
                              &dio96SecondPortB, 2,
                              &dio96SecondPortB, 3,
                              &dio96SecondPortB, 4);

static Rf32_1_6Switch   s13  ("S13",
                              &dio96SecondPortB, 5,
                              &dio96SecondPortB, 6,
                              &dio96SecondPortB, 7,
                              &dio96SecondPortClo, 0, // ----- second port C
                              &dio96SecondPortClo, 1,
                              &dio96SecondPortClo, 2);

static Rf32_1_2Switch   s14  ("S14",
                              &dio96SecondPortClo, 3);

static Rf32_A_BSwitch   s15  ("S15",
                              &dio96SecondPortChi, 0);

static Rf32_A_BSwitch   s16  ("S16",
                              &dio96SecondPortChi, 1);

// --------------------- notice ----------------------------------------
// -------- On 04Apr11 Synariotek changed the pin assignments from the
// -------- Dio96 to switches 17/18, 19, 20, 21, and noise power
// -------- They're random so be careful!
// --------------------- notice ----------------------------------------

static Rf32_1_6Switch s1718   ("S17and18",
                              &dio96SecondPortChi, 2,
                              &dio96SecondPortChi, 3,
                              &dio96ThirdPortB,    4,
                              &dio96ThirdPortB,    5,
                              &dio96ThirdPortB,    2,
                              &dio96ThirdPortB,    3);

static Rf32_1_6Switch   s19  ("S19",
                              &dio96ThirdPortA, 0,
                              &dio96ThirdPortA, 1,
                              &dummyByte, 0,
                              &dio96ThirdPortB, 6,
                              &dio96ThirdPortB, 7,
                              &dummyByte, 0);

static Rf32_1_6Switch   s20  ("S20",
                              &dio96ThirdPortChi, 0,
                              &dio96ThirdPortChi, 1,
                              &dummyByte, 0,
                              &dio96ThirdPortClo, 2,
                              &dio96ThirdPortClo, 3,
                              &dummyByte, 0);

static Rf32_1_2Switch   s21  ("S21",
                              &dio96ThirdPortB, 0);

static Rf32_1_2Switch   s22  ("S22",
                              &dio96ThirdPortB, 1);

static Rf32_NoiseSwitch n1   ("N1",
                              &dio96ThirdPortChi, 2);


// each port to its port switch

static Rf32SwitchSetting portSwitches[33] =
{
    Rf32SwitchSetting(0   , 0), // 0 NOT VALID
    Rf32SwitchSetting(&s1 , 1), // 1
    Rf32SwitchSetting(&s3 , 1), // 2
    Rf32SwitchSetting(&s11, 1), // 3
    Rf32SwitchSetting(&s13, 1), // 4
    Rf32SwitchSetting(&s2 , 3), // 5
    Rf32SwitchSetting(&s3 , 5), // 6
    Rf32SwitchSetting(&s12, 3), // 7
    Rf32SwitchSetting(&s13, 5), // 8
    Rf32SwitchSetting(&s1 , 2), // 9
    Rf32SwitchSetting(&s3 , 2), // 10
    Rf32SwitchSetting(&s11, 2), // 11
    Rf32SwitchSetting(&s13, 2), // 12
    Rf32SwitchSetting(&s2 , 4), // 13
    Rf32SwitchSetting(&s3 , 6), // 14
    Rf32SwitchSetting(&s12, 4), // 15
    Rf32SwitchSetting(&s13, 6), // 16
    Rf32SwitchSetting(&s2 , 1), // 17
    Rf32SwitchSetting(&s3 , 3), // 18
    Rf32SwitchSetting(&s12, 1), // 19
    Rf32SwitchSetting(&s13, 3), // 20
    Rf32SwitchSetting(&s2 , 5), // 21
    Rf32SwitchSetting(&s4 , 1), // 22
    Rf32SwitchSetting(&s12, 5), // 23
    Rf32SwitchSetting(&s14, 1), // 24
    Rf32SwitchSetting(&s2 , 2), // 25
    Rf32SwitchSetting(&s3 , 4), // 26
    Rf32SwitchSetting(&s12, 2), // 27
    Rf32SwitchSetting(&s13, 4), // 28
    Rf32SwitchSetting(&s2 , 6), // 29
    Rf32SwitchSetting(&s4 , 2), // 30
    Rf32SwitchSetting(&s12, 6), // 31
    Rf32SwitchSetting(&s14, 2)  // 32
};

// here are the switches that connect port switches to
// s78   and s10 on the left, and
// s1718 and s20 on the right

static SwitchesToSwitches switchesToSwitches;


// left side to vector standards or thrus

static ListOfRf32SwitchSettings s78To10db;
static ListOfRf32SwitchSettings s78ToThru;
static ListOfRf32SwitchSettings s78To50ohms;
static ListOfRf32SwitchSettings s78To75ohms;
static ListOfRf32SwitchSettings s78ToOpen;
static ListOfRf32SwitchSettings s78ToShort;

// S10 to devices

static ListOfRf32SwitchSettings s10ToPowerSensor;
static ListOfRf32SwitchSettings s10ToNoiseSource;
static ListOfRf32SwitchSettings s10ToExternalSource;

// S10 to S20

static ListOfRf32SwitchSettings s10ToS20via10db;
static ListOfRf32SwitchSettings s20ToS10via10db = s10ToS20via10db;
static ListOfRf32SwitchSettings s10ToS20viaThru;
static ListOfRf32SwitchSettings s20ToS10viaThru = s10ToS20viaThru;

// right side to vector standards or thrus

static ListOfRf32SwitchSettings s1718To10db;
static ListOfRf32SwitchSettings s1718ToThru;
static ListOfRf32SwitchSettings s1718To50ohms;
static ListOfRf32SwitchSettings s1718To75ohms;
static ListOfRf32SwitchSettings s1718ToOpen;
static ListOfRf32SwitchSettings s1718ToShort;

// S20 to devices

static ListOfRf32SwitchSettings s20ToPowerSensor;
static ListOfRf32SwitchSettings s20ToNoiseSource;
static ListOfRf32SwitchSettings s20ToExternalSource;
static ListOfRf32SwitchSettings ExternalSourceToPowerSensor1;
static ListOfRf32SwitchSettings ExternalSourceToPowerSensor2;




static SwitchList allSwitches;
static bool haveInitializedHidGlobals    = false;
static bool haveInitializedNonHidGlobals = false;



HwgListOf<Dio96IntClass> CalFixtureClass::rf32ConnectionModeToString;
HwgListOf<Dio96IntClass> CalFixtureClass::CharacterizationFileTypeToString;
HwgListOf<Dio96KeyedSimpleIntList> CalFixtureClass::ConnectModeToFileType;
HwgString                CalFixtureClass::m_usbPath;
HwgString CalFixtureClass::powerSensor1SerialNum;
HwgString CalFixtureClass::powerSensor2SerialNum;




static HwgString Rf32Dir("RF32AUTOLB");
static HwgString Rf16Dir("RF16AUTOLB");




// ------------- globals independent of HID -------------------------------------}




void CalFixtureClass::InitNonHidGlobals(void)
{
    // EnterExit exx("InitNonHidGlobals(void)", &eeeo, &eewf);

    if (haveInitializedNonHidGlobals)
    {
        // exx.Report("Already been here.  Exiting.");
        return;
    }
    haveInitializedNonHidGlobals = true;

    allSwitches +=  &s1;
    allSwitches +=  &s2;
    allSwitches +=  &s3;
    allSwitches +=  &s4;
    allSwitches +=  &s5;
    allSwitches +=  &s6;
    allSwitches +=  &s78;
    allSwitches +=  &s9;
    allSwitches +=  &s10;
    allSwitches +=  &s11;
    allSwitches +=  &s12;
    allSwitches +=  &s13;
    allSwitches +=  &s14;
    allSwitches +=  &s15;
    allSwitches +=  &s16;
    allSwitches +=  &s1718;
    allSwitches +=  &s19;
    allSwitches +=  &s20;
    allSwitches +=  &s21;
    allSwitches +=  &s22;
    allSwitches +=  &n1;


    // here are the switches that connect port switches to
    // s78   and s10 on the left, and
    // s1718 and s20 on the right

    switchesToSwitches += SwitchToSwitch
    (
        &s1,  Rf32SwitchSetting(&s5, 'b'), &s78
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s2,  Rf32SwitchSetting(&s5, 'a'), &s78
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s3,  Rf32SwitchSetting(&s6, 'a'), &s78
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s4,  Rf32SwitchSetting(&s6, 'b'), &s78
    );

    switchesToSwitches += SwitchToSwitch
    (
        &s1,  Rf32SwitchSetting(&s5, 'a') +
              Rf32SwitchSetting(&s9,  1 ), &s10
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s2,  Rf32SwitchSetting(&s5, 'b') +
              Rf32SwitchSetting(&s9,  1 ), &s10
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s3,  Rf32SwitchSetting(&s6, 'b') +
              Rf32SwitchSetting(&s9,  2 ), &s10
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s4,  Rf32SwitchSetting(&s6, 'a') +
              Rf32SwitchSetting(&s9,  2 ), &s10
    );

    switchesToSwitches += SwitchToSwitch
    (
        &s11, Rf32SwitchSetting(&s15, 'b'), &s1718
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s12, Rf32SwitchSetting(&s15, 'a'), &s1718
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s13, Rf32SwitchSetting(&s16, 'a'), &s1718
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s14, Rf32SwitchSetting(&s16, 'b'), &s1718
    );

    switchesToSwitches += SwitchToSwitch
    (
        &s11, Rf32SwitchSetting(&s15, 'a') +
              Rf32SwitchSetting(&s19,  1 ), &s20
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s12, Rf32SwitchSetting(&s15, 'b') +
              Rf32SwitchSetting(&s19,  1 ), &s20
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s13, Rf32SwitchSetting(&s16, 'b') +
              Rf32SwitchSetting(&s19,  2 ), &s20
    );
    switchesToSwitches += SwitchToSwitch
    (
        &s14, Rf32SwitchSetting(&s16, 'a') +
              Rf32SwitchSetting(&s19,  2 ), &s20
    );


    // left side to vector standards or thrus

    s78To10db += Rf32SwitchSetting(&s78, 1);

    s78ToThru += Rf32SwitchSetting(&s78, 2);

    s78To50ohms += Rf32SwitchSetting(&s78, 3);

    s78To75ohms += Rf32SwitchSetting(&s78, 4);

    s78ToOpen += Rf32SwitchSetting(&s78, 5);

    s78ToShort += Rf32SwitchSetting(&s78, 6);

    // S10 to devices

    s10ToPowerSensor += Rf32SwitchSetting(&s10, 1);

    s10ToNoiseSource += Rf32SwitchSetting(&s10, 5);
    s10ToNoiseSource += Rf32SwitchSetting(&s21, 1);

    s10ToExternalSource += Rf32SwitchSetting(&s10, 2);
    s10ToExternalSource += Rf32SwitchSetting(&s20, 2);
    s10ToExternalSource += Rf32SwitchSetting(&s19, 4);
    s10ToExternalSource += Rf32SwitchSetting(&s22, 2);

    // S10 to S20

    s10ToS20via10db += Rf32SwitchSetting(&s10, 4);
    s10ToS20via10db += Rf32SwitchSetting(&s20, 4);

    s10ToS20viaThru += Rf32SwitchSetting(&s10, 2);
    s10ToS20viaThru += Rf32SwitchSetting(&s20, 2);

    // right side to vector standards or thrus

    s1718To10db += Rf32SwitchSetting(&s1718, 1);

    s1718ToThru += Rf32SwitchSetting(&s1718, 2);

    s1718To50ohms += Rf32SwitchSetting(&s1718, 3);

    s1718To75ohms += Rf32SwitchSetting(&s1718, 4);

    s1718ToOpen += Rf32SwitchSetting(&s1718, 5);

    s1718ToShort += Rf32SwitchSetting(&s1718, 6);

    // S20 to devices

    s20ToPowerSensor += Rf32SwitchSetting(&s20, 1);

    s20ToNoiseSource += Rf32SwitchSetting(&s20, 5);
    s20ToNoiseSource += Rf32SwitchSetting(&s21, 2);

    s20ToExternalSource += Rf32SwitchSetting(&s20, 2);
    s20ToExternalSource += Rf32SwitchSetting(&s10, 2);
    s20ToExternalSource += Rf32SwitchSetting(&s9,  4);
    s20ToExternalSource += Rf32SwitchSetting(&s22, 1);

    ExternalSourceToPowerSensor1 += Rf32SwitchSetting(&s22, 1);
    ExternalSourceToPowerSensor1 += Rf32SwitchSetting(&s9,  4);
    ExternalSourceToPowerSensor1 += Rf32SwitchSetting(&s10, 1);

    ExternalSourceToPowerSensor2 += Rf32SwitchSetting(&s22, 2);
    ExternalSourceToPowerSensor2 += Rf32SwitchSetting(&s19, 4);
    ExternalSourceToPowerSensor2 += Rf32SwitchSetting(&s20, 1);

    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_DISCONNECTED",
                   RF_AUTOCAL_DISCONNECTED);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_OPEN",
                   RF_AUTOCAL_OPEN);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_SHORT",
                   RF_AUTOCAL_SHORT);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_50OHM",
                   RF_AUTOCAL_50OHM);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_75OHM",
                   RF_AUTOCAL_75OHM);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_THRU",
                   RF_AUTOCAL_THRU);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_THRU_10DB",
                   RF_AUTOCAL_THRU_10DB);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_POWER_SENSOR",
                   RF_AUTOCAL_POWER_SENSOR);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_NOISE_SOURCE",
                   RF_AUTOCAL_NOISE_SOURCE);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_EXTERNAL_SOURCE",
                   RF_AUTOCAL_EXTERNAL_SOURCE);
    rf32ConnectionModeToString +=
    Dio96IntClass("RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR",
                   RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
	rf32ConnectionModeToString +=
	Dio96IntClass("RF_AUTOCAL_CLOCK_TO_POWER_SENSOR",
				   RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);


    CharacterizationFileTypeToString += Dio96IntClass("portToOpen",
                                           CLoadBoard::portToOpen);
    CharacterizationFileTypeToString += Dio96IntClass("portToShort",
                                           CLoadBoard::portToShort);
    CharacterizationFileTypeToString += Dio96IntClass("portTo50ohms",
                                           CLoadBoard::portTo50ohms);
    CharacterizationFileTypeToString += Dio96IntClass("portTo75ohms",
                                           CLoadBoard::portTo75ohms);
    CharacterizationFileTypeToString += Dio96IntClass("portToPort",
                                           CLoadBoard::portToPort);
    CharacterizationFileTypeToString += Dio96IntClass("portToPort10db",
                                           CLoadBoard::portToPort10db);
    CharacterizationFileTypeToString += Dio96IntClass("noiseSourceS11",
                                           CLoadBoard::noiseSourceS11);
    CharacterizationFileTypeToString += Dio96IntClass("portToNoiseSource",
                                           CLoadBoard::portToNoiseSource);
    CharacterizationFileTypeToString += Dio96IntClass("portToPowerSensor",
                                           CLoadBoard::portToPowerSensor);
    CharacterizationFileTypeToString += Dio96IntClass("portToExternalSource",
                                           CLoadBoard::portToExternalSource);
    CharacterizationFileTypeToString += Dio96IntClass("externalSourceToPowerSensor",
                                           CLoadBoard::externalSourceToPowerSensor);
    CharacterizationFileTypeToString += Dio96IntClass("characterizationError",
                                           CLoadBoard::characterizationError);


    /*
        This is list of entries, each with three integers:
        - a key (rf32 RF_AUTOCAL_CONNECT_MODE)
        - a CharacterizationFileType
        - a number of S parameters we read from the flash drive for that connection mode
    */
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        // special key for noise source impedance (there's no conn mode for that)
        FakeModeForNoiseSourceZ,
        Dio96SimpleIntList(CLoadBoard::noiseSourceS11) +=
        Dio96SimpleInt(2)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_OPEN,
        Dio96SimpleIntList(CLoadBoard::portToOpen) +=
        Dio96SimpleInt(1)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_SHORT,
        Dio96SimpleIntList(CLoadBoard::portToShort) +=
        Dio96SimpleInt(1)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_50OHM,
        Dio96SimpleIntList(CLoadBoard::portTo50ohms) +=
        Dio96SimpleInt(1)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_75OHM,
        Dio96SimpleIntList(CLoadBoard::portTo75ohms) +=
        Dio96SimpleInt(1)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_THRU,
        Dio96SimpleIntList(CLoadBoard::portToPort) +=
        Dio96SimpleInt(4)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_THRU_10DB,
        Dio96SimpleIntList(CLoadBoard::portToPort10db) +=
        Dio96SimpleInt(4)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_POWER_SENSOR,
        Dio96SimpleIntList(CLoadBoard::portToPowerSensor) +=
        Dio96SimpleInt(4)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_NOISE_SOURCE,
        Dio96SimpleIntList(CLoadBoard::portToNoiseSource) +=
        Dio96SimpleInt(4)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_EXTERNAL_SOURCE,
        Dio96SimpleIntList(CLoadBoard::portToExternalSource) +=
        Dio96SimpleInt(4)
    );
    ConnectModeToFileType += Dio96KeyedSimpleIntList
    (
        RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR,
        Dio96SimpleIntList(CLoadBoard::externalSourceToPowerSensor) +=
        Dio96SimpleInt(4)
    );

} // InitNonHidGlobals




static void TerminateS9andS19(void)
{
    if (!s9.WasTouched())
    {
        s9 = 5;
    }
    if (!s19.WasTouched())
    {
        s19 = 5;
    }
}




void Rf32CalFixtureClass::ConnectTwoPorts(unsigned port1, unsigned port2, bool use10db)
{
    char tempStr[256];
    sprintf
    (
        tempStr,
        "ConnectTwoPorts(port %u, port %u, %s)",
        port1,
        port2,
        use10db ? "10db" : "thru"
    );
    if (DEBUG_MESSAGES) printf("%s\n", tempStr); 
    // EnterExit ex(tempStr, &eeeo, &eewf);

    if ((!port1) || (port1 > 32) || (!port2) || (port2 > 32))
    {
        return;
    }
    portSwitches[port1].Connect();
    portSwitches[port2].Connect();
    if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s78))
    {
        if (switchesToSwitches.CanConnect(portSwitches[port2].Switch(), &s78))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s78);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s78);
            if (use10db)
            {
                s78To10db.Connect();
            }
            else
            {
                s78ToThru.Connect();
            }
        }
        else
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s10);
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s20);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s10);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s20);
            if (use10db)
            {
                s10ToS20via10db.Connect();
            }
            else
            {
                s10ToS20viaThru.Connect();
            }
        }
    }
    else if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s1718))
    {
        if (switchesToSwitches.CanConnect(portSwitches[port2].Switch(), &s1718))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s1718);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s1718);
            if (use10db)
            {
                s1718To10db.Connect();
            }
            else
            {
                s1718ToThru.Connect();
            }
        }
        else
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s10);
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s20);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s10);
            switchesToSwitches.Connect(portSwitches[port2].Switch(), &s20);
            if (use10db)
            {
                s10ToS20via10db.Connect();
            }
            else
            {
                s10ToS20viaThru.Connect();
            }
        }
    }
} // ConnectTwoPorts




void Rf32CalFixtureClass::ConnectToTermination(unsigned port1, Rf32CalFixtureTerminations term)
{
    if ((!port1) || (port1 > 32))
    {
        return;
    }
    portSwitches[port1].Connect();

    if ((term == rf32CalFixtureOpen  ) ||
        (term == rf32CalFixtureShort ) ||
        (term == rf32CalFixture50ohms) ||
        (term == rf32CalFixture75ohms))
    {
        if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s78))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s78);
            switch(term)
            {
            case rf32CalFixtureOpen:
                s78ToOpen.Connect();
                break;
            case rf32CalFixtureShort:
                s78ToShort.Connect();
                break;
            case rf32CalFixture50ohms:
                s78To50ohms.Connect();
                break;
            case rf32CalFixture75ohms:
                s78To75ohms.Connect();
                break;
            default:
                break;
            }
        }
        else if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s1718))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s1718);
            switch(term)
            {
            case rf32CalFixtureOpen:
                s1718ToOpen.Connect();
                break;
            case rf32CalFixtureShort:
                s1718ToShort.Connect();
                break;
            case rf32CalFixture50ohms:
                s1718To50ohms.Connect();
                break;
            case rf32CalFixture75ohms:
                s1718To75ohms.Connect();
                break;
            default:
                break;
            }
        }
    }
    else // power sensor, noise, or external source
    {
        if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s10))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s10);
            switch(term)
            {
            case rf32CalFixturePowerSensor:
                s10ToPowerSensor.Connect();
                break;
            case rf32CalFixtureExternalSource:
                s10ToExternalSource.Connect();
                break;
            case rf32CalFixtureNoiseSource:
                s10ToNoiseSource.Connect();
                break;
            default:
                break;
            }
        }
        else if (switchesToSwitches.CanConnect(portSwitches[port1].Switch(), &s20))
        {
            switchesToSwitches.Connect(portSwitches[port1].Switch(), &s20);
            switch(term)
            {
            case rf32CalFixturePowerSensor:
                s20ToPowerSensor.Connect();
                break;
            case rf32CalFixtureExternalSource:
                s20ToExternalSource.Connect();
                break;
            case rf32CalFixtureNoiseSource:
                s20ToNoiseSource.Connect();
                break;
            default:
                break;
            }
        }
    } // power sensor, noise, or external source
} // Connect




// ------------- infrastructure independent of HID ------------------------------}




// ------------- infrastructure depending on HID --------------------------------{
//
// ------------- North Carolina -------------------------------------------------{
// ------------------------------------------------------------------------------
//
// Dio96 from University of North Carolina
//
// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------




#define MAX_HIDDEV 128
#define LS_DELAY 20000

#define VID     0x09DB
#define PID24   0x0093


#define USB1096HFS_PID   (0x0083)
#define USBDIO96H_PID    (0x0092)
#define USBDIO96H_50_PID (0x0095)

#define DIO_PORT0A     (0x0)
#define DIO_PORT0B     (0x1)
#define DIO_PORT0C_LOW (0x2)
#define DIO_PORT0C_HI  (0x3)
#define DIO_PORT1A     (0x4)
#define DIO_PORT1B     (0x5)
#define DIO_PORT1C_LOW (0x6)
#define DIO_PORT1C_HI  (0x7)
#define DIO_PORT2A     (0x8)
#define DIO_PORT2B     (0x9)
#define DIO_PORT2C_LOW (0xa)
#define DIO_PORT2C_HI  (0xb)
#define DIO_PORT3A     (0xc)
#define DIO_PORT3B     (0xd)
#define DIO_PORT3C_LOW (0xe)
#define DIO_PORT3C_HI  (0xf)

#define DIO_DIR_OUT (0x00)
#define DIO_DIR_IN (0x01)


/* Commands and Codes for USB 1096-HFS HID reports */
#define DCONFIG          (0x01) // Configure digital port
#define DIN              (0x03) // Read digital port
#define DOUT             (0x04) // Write digital port
#define DBIT_IN          (0x05) // Read Digital port bit
#define DBIT_OUT         (0x06) // Write Digital port bit

#define CINIT            (0x20) // Initialize counter
#define CIN              (0x21) // Read Counter

#define MEM_READ         (0x30) // Read Memory
#define MEM_WRITE        (0x31) // Write Memory

#define BLINK_LED        (0x40) // Causes LED to blink
#define RESET            (0x41) // Reset USB interface
#define GET_STATUS       (0x44) // Retrieve device status
#define GET_ALL          (0x46) // Retrieve all digital input values

#define PREPARE_DOWNLOAD (0x50) // Prepare for program memory download
#define WRITE_CODE       (0x51) // Write program memory
#define WRITE_SERIAL     (0x53) // Write new serial number to device
#define READ_CODE        (0x55) // Read program memory




// Driver Functions




static int PMD_Find(int vendor, int product)
{
    int ix;
    int fd_temp;
    char devname[256];
    struct hiddev_devinfo device_info;

    for (ix = 0; ix < MAX_HIDDEV; ix++)
    {
        sprintf(devname, "/dev/usb/hiddev%d", ix);     // for centos 6, loop for it under /dev/usb
        if ((fd_temp = open(devname, O_RDONLY)) < 0)
        {
            continue; // not there
        }

        // get device information

        if (ioctl(fd_temp, HIDIOCGDEVINFO, &device_info) >= 0)
        {
            /* check vendor and product */
            if (vendor  == device_info.vendor &&
                product == device_info.product)
            {
                /* this is us */
                return fd_temp;
          }
        }
        close(fd_temp);
    }

    return -1; // never found it
}





#if 0 // {
static char * PMD_GetSerialNumber(int fd)
{
    static struct hiddev_string_descriptor string_descriptor;
    string_descriptor.index = 3;  // The third string is the serial number.

    if (ioctl(fd, HIDIOCGSTRING, &string_descriptor) >= 0) {
      return (string_descriptor.value);
    } else {
      return 0;
    }
}
#endif // #if 0 // }




static int PMD_SendOutputReport(int fd, __u8 reportID, __u8* vals, int num_vals, int delay)
{
    int ret = 0, ix;
    __s32 sval;

#if 0 // used during CentOS6 work - this works as well
    struct hiddev_usage_ref uref;
    /* get usage code */
    uref.report_type = HID_REPORT_TYPE_OUTPUT;
    uref.report_id   = reportID;
    uref.usage_code  = 0;
    if (ioctl(fd, HIDIOCGUSAGE, &uref) < 0)
    {
	return ret;
    }

    struct hiddev_field_info finfo;
    /* retrieve field info */
    finfo.report_type = uref.report_type;
    finfo.report_id   = uref.report_id;
    finfo.field_index = uref.field_index;
    if (ioctl(fd, HIDIOCGFIELDINFO, &finfo) < 0)
    {
	return ret;
    }

    /* set value */
    for (ix = 0; (ix < num_vals) && vals; ix++)
    {
        uref.usage_index = ix;
        sval = vals[ix];
        uref.value = sval;
        if (ioctl(fd, HIDIOCSUSAGE, &uref) < 0)
        {
            return ret;
        }
    }
    
    struct hiddev_report_info rinfo;
    rinfo.report_type = uref.report_type;
    rinfo.report_id   = uref.report_id;
    if (ioctl(fd, HIDIOCSREPORT, &rinfo) < 0)
    {
	return ret;
    }
#else
    struct hiddev_report_info out_report;
    struct hiddev_usage_ref uref;

    uref.report_type = HID_REPORT_TYPE_OUTPUT;
    uref.report_id   = reportID;
    uref.field_index = 0;
    uref.usage_index = 0;
    uref.usage_code  = 0;    
    uref.value       = 0;

    // get the usage code for this for this usage
    ret = ioctl(fd, HIDIOCGUCODE, &uref);
    if (0 > ret)
    {
        return ret;
    }

    // fill in usage values
    for (ix = 0; (ix < num_vals) && vals; ix++)
    {
        uref.usage_index = ix;
        sval = vals[ix];
        uref.value = sval;
        ioctl(fd, HIDIOCSUSAGE, &uref);
        if (0 > ret)
        {
            return ret;
        }
    }

    // tell the driver about the usage values
    out_report.report_type = HID_REPORT_TYPE_OUTPUT;
    out_report.report_id   = reportID;
    out_report.num_fields    = 0;
    
    ret = ioctl(fd, HIDIOCGREPORTINFO, &out_report);
    if (0 > ret)
    {
        return ret;
    }

    // this ioctl puts the report on the wire
    ret = ioctl(fd, HIDIOCSREPORT, &out_report);
    if (0 > ret)
    {
        return ret;
    }

    usleep(delay);
    return ret;
#endif

} // PMD_SendOutputReport




#if 0 // {
static int PMD_GetInputReport(int fd, __u8 reportID, __u8 *vals, int num_vals, int delay)
{
    int ret = 0, ix;
    struct hiddev_usage_ref uref;

    uref.report_type = HID_REPORT_TYPE_INPUT;
    uref.report_id = reportID;
    uref.field_index = 0;
    uref.usage_index = 0;

    // get the usage code from the driver
    ioctl(fd, HIDIOCGUCODE, &uref);
    if (0 > ret)
    {
        return ret;
    }

    for (ix = 0; ix < num_vals; ix++)
    {
        uref.usage_index = ix;
        usleep(delay);
        ioctl(fd, HIDIOCGUSAGE, &uref);
        if (0 > ret)
        {
            return ret;
        }
        vals[ix] = (__u8)(uref.value & 0xFF);
    }
    return ret;
} // PMD_GetInputReport
#endif // #if 0 // }




#define FS_DELAY (500)




/* configures digital port */
static void usbDConfigPort_USB1096HFS(int fd, __u8 port, __u8 direction)
{
    __u8 cmd[2];

    cmd[0] = port;
    cmd[1] = direction;
    PMD_SendOutputReport(fd, DCONFIG, cmd, sizeof(cmd), FS_DELAY);
}




#if 0 // {
/* reads digital port  */
static __u8 usbDIn_USB1096HFS(int fd, __u8 port)
{
    __u8 value;

    PMD_SendOutputReport(fd, DIN, &port, 1, FS_DELAY);
    PMD_GetInputReport(fd, DIN, &value, sizeof(value), FS_DELAY);
    return value;
}
#endif // #if 0 // }




/* writes digital port */
static void usbDOut_USB1096HFS(int fd, __u8 port, __u8 value)
{
    __u8 cmd[2];

    cmd[0] = port;
    cmd[1] = value;

    PMD_SendOutputReport(fd, DOUT, cmd, sizeof(cmd), FS_DELAY);
}




#if 0 // {
/* reads digital port bit */
static __u8 usbDBitIn_USB1096HFS(int fd, __u8 port, __u8 bit)
{
    __u8 cmd[2];
    __u8 value;

    cmd[0] = port;
    cmd[1] = bit;

    PMD_SendOutputReport(fd, DBIT_IN, cmd, sizeof(cmd), FS_DELAY);
    PMD_GetInputReport(fd, DBIT_IN, &value, sizeof(value), FS_DELAY);

    return value;
}




/* writes digital port bit */
static void usbDBitOut_USB1096HFS(int fd, __u8 port, __u8 bit, __u8 value)
{
    __u8 cmd[3];

    cmd[0] = port;
    cmd[1] = bit;
    cmd[2] = value;

    PMD_SendOutputReport(fd, DBIT_OUT, cmd, sizeof(cmd), FS_DELAY);
}




/* resets the USB device */
static int usbReset_USB1096HFS(int fd)
{
    return PMD_SendOutputReport(fd, RESET, 0, 0, FS_DELAY);
}




static void usbGetAll_USB1096HFS(int fd, __u8 data[])
{
    PMD_SendOutputReport(fd, GET_ALL, 0, 0, FS_DELAY);
    PMD_GetInputReport(fd, GET_ALL,  data, 16, FS_DELAY);
}
#endif // #if 0 // }




#undef FS_DELAY




// ------------- North Carolina -------------------------------------------------}




// ------------- HID dependent globals ------------------------------------------{




static __u8 dio96Ports[NumDio96Ports] =
{
    DIO_PORT0A,
    DIO_PORT0B,
    DIO_PORT0C_LOW,
    DIO_PORT0C_HI,
    DIO_PORT1A,
    DIO_PORT1B,
    DIO_PORT1C_LOW,
    DIO_PORT1C_HI,
    DIO_PORT2A,
    DIO_PORT2B,
    DIO_PORT2C_LOW,
    DIO_PORT2C_HI,
    DIO_PORT3A,
    DIO_PORT3B,
    DIO_PORT3C_LOW,
    DIO_PORT3C_HI
};




#if 0 // {
#define NumDio96P1Ports 8
static __u8 dio96P1Ports[NumDio96P1Ports] =
{
    DIO_PORT0A,
    DIO_PORT0B,
    DIO_PORT0C_LOW,
    DIO_PORT0C_HI,
    DIO_PORT1A,
    DIO_PORT1B,
    DIO_PORT1C_LOW,
    DIO_PORT1C_HI
};




#define NumDio96P2Ports 8
static __u8 dio96P2Ports[NumDio96P2Ports] =
{
    DIO_PORT2A,
    DIO_PORT2B,
    DIO_PORT2C_LOW,
    DIO_PORT2C_HI,
    DIO_PORT3A,
    DIO_PORT3B,
    DIO_PORT3C_LOW,
    DIO_PORT3C_HI
};
#endif // #if 0 // }




static HwgListOf<Dio96IntClass> reportList;
static HwgListOf<Dio96IntClass> portList;
static HwgListOf<Dio96KeyedSimpleIntList> illegalRf32PortCombinations;




static void InitHidGlobals(void)
{
    // EnterExit ex("InitHidGlobals(void)", &eeeo, &eewf);

    if (haveInitializedHidGlobals)
    {
        // ex.Report("Already been here.  Exiting.");
        return;
    }
    haveInitializedHidGlobals = true;

    reportList += Dio96IntClass("DCONFIG", DCONFIG);
    reportList += Dio96IntClass("DIN", DIN);
    reportList += Dio96IntClass("DOUT", DOUT);
    reportList += Dio96IntClass("DBIT_IN", DBIT_IN);
    reportList += Dio96IntClass("DBIT_OUT", DBIT_OUT);
    reportList += Dio96IntClass("CINIT", CINIT);
    reportList += Dio96IntClass("CIN", CIN);
    reportList += Dio96IntClass("MEM_READ", MEM_READ);
    reportList += Dio96IntClass("MEM_WRITE", MEM_WRITE);
    reportList += Dio96IntClass("BLINK_LED", BLINK_LED);
    reportList += Dio96IntClass("RESET", RESET);
    reportList += Dio96IntClass("GET_STATUS", GET_STATUS);
    reportList += Dio96IntClass("GET_ALL", GET_ALL);
    reportList += Dio96IntClass("PREPARE_DOWNLOAD", PREPARE_DOWNLOAD);
    reportList += Dio96IntClass("WRITE_CODE", WRITE_CODE);
    reportList += Dio96IntClass("WRITE_SERIAL", WRITE_SERIAL);
    reportList += Dio96IntClass("READ_CODE", READ_CODE);


    portList += Dio96IntClass("DIO_PORT0A    ", DIO_PORT0A);
    portList += Dio96IntClass("DIO_PORT0B    ", DIO_PORT0B);
    portList += Dio96IntClass("DIO_PORT0C_LOW", DIO_PORT0C_LOW);
    portList += Dio96IntClass("DIO_PORT0C_HI ", DIO_PORT0C_HI);
    portList += Dio96IntClass("DIO_PORT1A    ", DIO_PORT1A);
    portList += Dio96IntClass("DIO_PORT1B    ", DIO_PORT1B);
    portList += Dio96IntClass("DIO_PORT1C_LOW", DIO_PORT1C_LOW);
    portList += Dio96IntClass("DIO_PORT1C_HI ", DIO_PORT1C_HI);
    portList += Dio96IntClass("DIO_PORT2A    ", DIO_PORT2A);
    portList += Dio96IntClass("DIO_PORT2B    ", DIO_PORT2B);
    portList += Dio96IntClass("DIO_PORT2C_LOW", DIO_PORT2C_LOW);
    portList += Dio96IntClass("DIO_PORT2C_HI ", DIO_PORT2C_HI);
    portList += Dio96IntClass("DIO_PORT3A    ", DIO_PORT3A);
    portList += Dio96IntClass("DIO_PORT3B    ", DIO_PORT3B);
    portList += Dio96IntClass("DIO_PORT3C_LOW", DIO_PORT3C_LOW);
    portList += Dio96IntClass("DIO_PORT3C_HI ", DIO_PORT3C_HI);


    // Following are the ILLEGAL combinations for a system using an RF32 cal fixture

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        1,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt( 9)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 5)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(13)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(17)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(21)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(25)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(29))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        9,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt( 1)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 5)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(13)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(17)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(21)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(25)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(29))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        22,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt(30)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 2)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt( 6)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(10)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(14)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(18)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(26))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        30,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt(22)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 2)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt( 6)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(10)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(14)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(18)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(26))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        3,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt(11)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 7)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(15)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(19)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(23)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(27)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(31))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        11,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt( 3)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 7)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(15)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(19)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(23)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(27)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(31))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        24,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt(32)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 4)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt( 8)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(12)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(16)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(20)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(28))     // or this port
    );

    illegalRf32PortCombinations += Dio96KeyedSimpleIntList
    (
        32,                          // this port is paired with
        Dio96SimpleIntList(Dio96SimpleInt(24)) +   //    this port
        Dio96SimpleIntList(Dio96SimpleInt( 4)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt( 8)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(12)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(16)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(20)) +   // or this port
        Dio96SimpleIntList(Dio96SimpleInt(28))     // or this port
    );

} // InitHidGlobals




#if 0 // {
static void PrintThemAll(int fd)
{
    int status;
    unsigned ix, tx;
    struct hiddev_report_info rinfo;
    struct hiddev_field_info finfo;
    struct hiddev_usage_ref uref, tempUref;
    long int intlogical_minimum;
    long int intlogical_maximum;
    long int intphysical_minimum;
    long int intphysical_maximum;

    printf("\nDevice Reports:\n\n");
    for (tx = 0; tx < 2; ++tx)
    {
        rinfo.report_type = tx ? HID_REPORT_TYPE_OUTPUT : HID_REPORT_TYPE_INPUT;
        rinfo.report_id = HID_REPORT_ID_FIRST;
        while (ioctl(fd, HIDIOCGREPORTINFO, &rinfo) >= 0)
        {
            printf
            (
                "---------------- report_id %s, type %s, num_fields %u\n",
                Dio96IntClass::Find(reportList, rinfo.report_id),
                rinfo.report_type == HID_REPORT_TYPE_INPUT ?
                "HID_REPORT_TYPE_INPUT" :
                rinfo.report_type == HID_REPORT_TYPE_OUTPUT ?
                "HID_REPORT_TYPE_OUTPUT" : "UNKNOWN",
                rinfo.num_fields
            );

            for (ix = 0; ix < rinfo.num_fields; ix++)
            {
                finfo.report_type = rinfo.report_type;
                finfo.report_id   = rinfo.report_id;
                finfo.field_index = ix;
                status = ioctl(fd, HIDIOCGFIELDINFO, &finfo);

                intlogical_minimum  = finfo.logical_minimum;
                intlogical_maximum  = finfo.logical_maximum;
                intphysical_minimum = finfo.physical_minimum;
                intphysical_maximum = finfo.physical_maximum;

                printf
                (
                    "status 0x%02x, report_type %s\n"
                    "report_id %s maxusage 0x%02x, flags       0x%x\n",
                    status,
                    finfo.report_type == HID_REPORT_TYPE_INPUT ?
                    "HID_REPORT_TYPE_INPUT" :
                    finfo.report_type == HID_REPORT_TYPE_OUTPUT ?
                    "HID_REPORT_TYPE_OUTPUT" : "UNKNOWN",
                    Dio96IntClass::Find(reportList, finfo.report_id),
                    finfo.maxusage,
                    finfo.flags
                );

                uref.report_type = finfo.report_type;
                uref.report_id   = finfo.report_id;

                for (unsigned jx = 0; jx < finfo.maxusage; jx++)
                {
                    unsigned tempValue;

                    /*
                    struct hiddev_usage_ref
                    {
                        unsigned report_type;
                        unsigned report_id;
                        unsigned field_index;
                        unsigned usage_index;
                        unsigned usage_code;
                        __s32 value;
                    };
                    */

                    uref.field_index = ix;
                    uref.usage_index = jx;

                    status = ioctl(fd, HIDIOCGUCODE, &uref);
                    tempValue = uref.value & 0xff;
                    tempValue &= 0xff;

                    printf
                    (
                        "after GUCODE status 0x%02x\n"
                        "report_type %s report_id %s field_index 0x%02x\n"
                        "usage_index 0x%02x, usage_code 0x%02x, value 0x%02x\n",
                        status,
                        uref.report_type == HID_REPORT_TYPE_INPUT ?
                        "HID_REPORT_TYPE_INPUT" :
                        uref.report_type == HID_REPORT_TYPE_OUTPUT ?
                        "HID_REPORT_TYPE_OUTPUT" : "UNKNOWN",
                        Dio96IntClass::Find(reportList, uref.report_id),
                        uref.field_index,
                        uref.usage_index,
                        uref.usage_code,
                        tempValue
                    );

                    tempUref.report_type = uref.report_type;
                    tempUref.report_id   = uref.report_id;
                    tempUref.field_index = uref.field_index;
                    tempUref.usage_index = uref.usage_index;
                    tempUref.usage_code  = uref.usage_code;
                    tempUref.value       = uref.value;

                    status = ioctl(fd, HIDIOCGUSAGE, &uref);
                    tempValue = uref.value & 0xff;
                    tempValue &= 0xff;

                    if ((tempUref.report_type == uref.report_type) &&
                        (tempUref.report_id   == uref.report_id) &&
                        (tempUref.field_index == uref.field_index) &&
                        (tempUref.usage_index == uref.usage_index) &&
                        (tempUref.usage_code  == uref.usage_code) &&
                        ((tempUref.value & 0xff) == (uref.value & 0xff)))
                    {
                        printf("GUCODE == GUSAGE\n");
                    }
                    else
                    {
                        printf
                        (
                            "after GUSAGE status 0x%02x\n"
                            "report_type %s report_id %s field_index 0x%02x\n"
                            "usage_index 0x%02x, usage_code 0x%02x, value 0x%02x\n",
                            status,
                            uref.report_type == HID_REPORT_TYPE_INPUT ?
                            "HID_REPORT_TYPE_INPUT" :
                            uref.report_type == HID_REPORT_TYPE_OUTPUT ?
                            "HID_REPORT_TYPE_OUTPUT" : "UNKNOWN",
                            Dio96IntClass::Find(reportList, uref.report_id),
                            uref.field_index,
                            uref.usage_index,
                            uref.usage_code,
                            tempValue
                        );
                    }
                }
            }
            rinfo.report_id |= HID_REPORT_ID_NEXT;
        }
    } // for type input, output
} // PrintThemAll
#endif // #if 0 // }




// ------------- HID dependent globals ------------------------------------------}

// ------------- infrastructure depending on HID --------------------------------}




// ------------- tied to both HID and non-HID infrastructure --------------------{




#if 0 // {
static void ReadAllDio96BytesFromHardware(int fd)
{
    int ix = 0;
    __u8 input;

    usbDIn_USB1096HFS(fd, dio96Ports[0]); // <<< throw away first read

    for (ix = 0; ix < NumDio96Ports; ++ix)
    {
        input = usbDIn_USB1096HFS(fd, dio96Ports[ix]);
        allBytes[ix]->SetReadback((unsigned)input);
    }
}
#endif // #if 0 // }




static void WriteAllChangedDio96Bytes(int fd)
{
    // EnterExit ex("WriteAllChangedDio96Bytes()", &eeeo, &eewf);

    bool anyChanged = false;
    int ix;
    for (ix = 0; ix < NumDio96Ports; ++ix)
    {
        if (allBytes[ix]->HasChanged())
        {
            anyChanged = true;
            unsigned value = allBytes[ix]->GetAndClearPrev();

            if (0)
            {
                char tempStr[512];
                sprintf
                (
                    tempStr,
                    "writing DIO96 port %s (%s) with 0x%02x",
                    allBytes[ix]->GetChars(),
                    Dio96IntClass::Find(portList, dio96Ports[ix]),
                    value
                );
                // ex.Report(tempStr);
            }

            usbDOut_USB1096HFS(fd, dio96Ports[ix], value);
        }
    }
    if (anyChanged)
    {
        // tell the system that we won't be settled for 100 milliseconds
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(100e-3);
        // ex.Report("100 millisecond delay registered");
    }
}




// ------------- tied to both HID and non-HID infrastructure --------------------}




// --------- RF32 versions of RF16 functions ------------------------------------{




bool CalFixtureClass::FindUsbPath(void)
{
    char tempStr[512];
    HwgString targetDir;
    bool success = false;
    DIR *usbpathp = 0;
    struct dirent *entry = 0;
    HwgString basePath;
    const char *directoryName;

    basePath = "/media/";
    if (m_calFixtureIsRf32)
    {
        directoryName = (const char *)Rf32Dir;
    }
    else
    {
        directoryName = (const char *)Rf16Dir;
    }

    sprintf
    (
        tempStr,
        "FindUsbPath(%s%s)",
        (const char *)basePath,
        directoryName
    );
    // EnterExit exx(tempStr, &eeeo, &eewf);

    struct utsname unameStruct;
    int unameResult;

    unameResult = uname(&unameStruct);

    sprintf(tempStr, "uname returned %d", unameResult);
    // exx.Report(tempStr);
    if (unameResult >= 0)
    {
        // EnterExit exx("uname call success", &eeeo, &eewf);
        sprintf
        (
            tempStr,
            "sysname(%s), release (%s), version (%s)",
            unameStruct.sysname,
            unameStruct.release,
            unameStruct.version
        );
        // exx.Report(tempStr);

        if ((unameStruct.release[0] == '2') &&
            (unameStruct.release[1] == '.') &&
            (unameStruct.release[2] == '6') &&
            (unameStruct.release[3] == '.') &&
            (unameStruct.release[4] == '9'))
        {
            // exx.Report("uname release is 2.6.9 (Centos 4.x)");

            sprintf
            (
                tempStr,
                "mount %s%s",
                (const char *)basePath,
                directoryName
            );
            // exx.Report(tempStr);
            system(tempStr); // mount the file system
        }
    }
    else // uname call failed
    {
        // exx.Report("uname() failed");
    }

    time_t timeNow, startTime;
    timeNow = startTime = time(0);
    bool printed = false;

    while (difftime(timeNow, startTime) < 120)
    {
        // half way there (we have the DIO card identified).
        // Now look for the file system on the flash memory stick.

        bool foundIt;

        foundIt = (usbpathp = opendir((const char *)basePath));

        if (foundIt)
        {
            sprintf
            (
                tempStr,
                "Found AutoRfLoadBoard USB file system at %s.\n",
                (const char *)basePath
            );
            tester->DLogTestMessage(1, tempStr);
            // exx.Report(tempStr);
            break; // life's been good to me so far...
        }

        if (!printed)
        {
            printed = true;

            sprintf
            (
                tempStr,
                "Searching for AutoRfLoadBoard USB file system at %s.\n"
                "  This may take up to two minutes.\n",
                (const char *)basePath
            );
            tester->DLogTestMessage(1, tempStr);
            // exx.Report(tempStr);
        }
        timeNow = time(0);
    }

    if (!usbpathp)
    {
        sprintf
        (
            tempStr,
            "unable to open directory %s\n",
            (const char *)basePath
        );
        tester->DLogTestMessage
        (
            1,
            tempStr
        );
        // exx.Report(tempStr);
        return false;
    }

    while (true)
    {
        errno = 0;
        entry = readdir(usbpathp);
        if (entry == NULL || errno != 0)
            break;
        // Properly mounted path begins with directoryName and can be opened for reading

        if (strncmp(entry->d_name, directoryName, strlen(directoryName)) == 0)
        {
            DIR *rfPathp;

            // Check if it can be opened for reading - if yes, we have the path

            targetDir = basePath + HwgString(entry->d_name);

            if ((rfPathp = opendir((const char *)targetDir)) != NULL)
            {
                // Check if the directory has files in it
                // If it's empty, that's not the right path

                if (entry->d_ino == 0)
                    continue;

                if ((!strcmp(entry->d_name, ".")) || (!strcmp(entry->d_name, "..")))
                    continue;

                // Found it, let's get the name and exit
                CalFixtureClass::m_usbPath = targetDir + HwgString("/");
                success = true;
                closedir(rfPathp);
                break;
            }
        }
    }
/*	if (errno != 0)
	{
		char szError[1024];
		strerror_r(errno, szError, 1024);
		fprintf(stderr, "CalFixtureClass::FindUsbPath() : readdir_r error: errno #%d, %s\n", errno, szError);
	}
*/

    if (closedir(usbpathp))
    {
        HwgString tempStr = HwgString("Error attempting to close ") + basePath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        // exx.Report((const char *)tempStr);
        return false;
    }

    return success;

} // CalFixtureClass::FindUsbPath(void)




// This function reads 'LB_INFO.txt' file from USB memory stick.
// It also logs LoadBoard info such as the SN#, CalDate, CalDueDate, Insertion Time-Stamp
// and Insertion Counts to the dataviewer.

bool Rf32CalFixtureClass::ReadLBInfoFile(bool printFileInfo)
{
    // EnterExit ex("Rf32CalFixtureClass::ReadLBInfoFile()", &eeeo, &eewf);
    int BitIndex;
    HwgString tempStr;
    HwgString lbInfoPath;
    HwgString MountPath("/dev/nrpz0");
    char timeStamp[512];
    char buf[1024];
    char SrNum[16],
         CalDate[16],
         CalDueDate[16];

    bool readSerialNum = false;
    bool readCalDate = false;
    bool readCalDueDate = false;
    bool readTimeStamp = false;
    bool updatedPortMap = false;
    struct stat sbuf;

    if (getenv("RF32_DEBUG_AUTOCAL")) DEBUG_MESSAGES = true; 
    

    stat((const char *)MountPath, &sbuf);
    g_timeStamp = sbuf.st_ctime;

    lbInfoPath = CalFixtureClass::m_usbPath + lbInfoFileName;

    // ex.Report("full path is");
    // ex.Report((const char *)lbInfoPath);

    FILE *f = fopen( (const char *)lbInfoPath, "r" );
    if ( !f )
    {
        tempStr = HwgString("Cannot open ") + lbInfoPath + HwgString(" for reading.");
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }

    assert( f );
    rewind( f );

    g_readInsertionCnt = false;
    g_readSwitchCnt = false;

    while ( !feof( f ) )
    {
        char *position;
        fgets(buf, sizeof(buf), f);

        // Skip lines until it find a title: "Switch actuation Count:"
        position = strstr(buf, SerialNumHeader);
        if (position)
        {
            // Read "Board Serial Number:"
            position += strlen(SerialNumHeader);
            if (sscanf(position, "%15s", SrNum))
            {
                readSerialNum = true;
                strncpy(SerialNumber, SrNum, sizeof(SerialNumber));

                if (printFileInfo)
                {
                    tempStr = "AutoCal ";
                    tempStr += buf;
                    tester->DLogInfo ((const char *)tempStr);
                }
            }
        } // end if(SerialNumHeader)

        position = strstr(buf, CalDateHeader);
        if (position)
        {
            // Read "Calibration Date:"
            position += strlen(CalDateHeader);
            if (sscanf(position, "%15s", CalDate))
            {
                readCalDate = true;

                if (printFileInfo)
                {
                    tempStr = "AutoCal ";
                    tempStr += buf;
                    tester->DLogInfo ((const char *)tempStr);
                }
            }
        } // end if(CalDateHeader)

        position = strstr(buf, CalDueDateHeader);
        if (position)
        {
            // Read "Calibration Due Date:"
            position += strlen(CalDueDateHeader);
            if (sscanf(position, "%15s", CalDueDate))
            {
                readCalDueDate = true;

                if (printFileInfo)
                {
                    tempStr = "AutoCal ";
                    tempStr += buf;
                    tester->DLogInfo ((const char *)tempStr);
                }
            }
        } // end if(CalDueDateHeader)

        position = strstr(buf, TimeStampHeader);
        if (position)
        {
            // Read "Last Insertion Timestamp:"
            fgets(timeStamp, sizeof(timeStamp), f); // read the time-stamp of the last mount.
            readTimeStamp = true;
        }

        position = strstr(buf, InsertionCntHeader);
        if (position)
        {
            // Read "Insertion Count:"
            g_readInsertionCnt = true;
            fgets(buf, sizeof(buf), f); // read insertion counts from file.
            if (!(sscanf(buf, "%u", &g_InsertionCnt)==1))
            {
                g_readInsertionCnt = false;
            }
        } // end if(InsertionCntHeader)

        position = strstr(buf, SwitchCntHeader);
        if (position)
        {
           // ex.Report("Switch actuation Count");
            // Read "Switch actuation Count:"
            g_readSwitchCnt = true;
        } // end if(SwitchCntHeader)

        // search for switch actuation counts for each switch

        HwgLinked<Rf32CalFixtureSwitchPointer> *item;
        for (item = allSwitches.First(); item; item = item->Next())
        {
            char tempStr[128];
            HwgString theString;
            if ((item->Switch()) && (item->Switch() != &n1))
            {
                theString = item->Switch()->GetChars();
                for (int ix = 1; ix <= item->Switch()->NumContacts(); ++ix)
                {
                    sprintf
                    (
                        tempStr,
                        "_%d:",
                        int(ix)
                    );
                    theString += tempStr;

                    position = strstr(buf, theString.GetChars());
                    if (position)
                    {
                        // EnterExit ex(theString.GetChars(), &eeeo, &eewf);

                        int temp;
                        position += strlen(theString.GetChars());
                        if (sscanf(position, "%d", &temp))
                        {
                            sprintf(tempStr, "read %d", temp);
                           // ex.Report(tempStr);
                            item->Switch()->ContactCounts(ix, temp);
                        }
                        else
                        {
                           // ex.Report("couldn't read a count");
                        }
                    } // found the string

                } // for all contacts

            } // legal switch to report

        } // for all switches

/* {
        position = strstr(buf, SwitchCntHeader);
        if (position)
        {
            // Read "Switch actuation Count:"
            g_readSwitchCnt = true;
            for (BitIndex=0; BitIndex<=23; BitIndex++)
            {
                fgets(buf, sizeof(buf), f);
                if (!(sscanf(buf, "%s %d", Str1, &g_AutoLBSwitchCnt[BitIndex])==2))
                {
                    g_readSwitchCnt = false;
                }
            } // end For (bitIndex = 0 to 23)
        } // end if(SwitchCntHeader)
} */

        if (m_calFixtureIsRf32)
        {
            char sensorSerial[128];

            position = strstr(buf, PowerSensor1Header);
            if (position)
            {
                position += strlen(PowerSensor1Header);
                if (sscanf(position, "%127s", sensorSerial))
                {
                    CalFixtureClass::powerSensor1SerialNum = HwgString(sensorSerial);
                   // ex.Report("power sensor A1 serial number");
                   // ex.Report((const char *)CalFixtureClass::powerSensor1SerialNum);
                }
            }
            position = strstr(buf, PowerSensor2Header);
            if (position)
            {
                position += strlen(PowerSensor2Header);
                if (sscanf(position, "%127s", sensorSerial))
                {
                    CalFixtureClass::powerSensor2SerialNum = HwgString(sensorSerial);
                   // ex.Report("power sensor A2 serial number");
                   // ex.Report((const char *)CalFixtureClass::powerSensor2SerialNum);
                }
            }

            if (strlen((const char *)CalFixtureClass::powerSensor1SerialNum) &&
                strlen((const char *)CalFixtureClass::powerSensor2SerialNum) &&
               !updatedPortMap)
            {
                updatedPortMap = true;
            }
        } // rf32 fixture
    } // end while

    fclose( f );

    char tb[32];
    char tb1[32];
    if (strncmp(timeStamp, ctime_r(&g_timeStamp, tb), strlen(ctime_r(&g_timeStamp, tb1)))!=0)
    {
        // increment insertion count if two time-stamp are different.
        ++g_InsertionCnt;
    }

    if (m_calFixtureIsRf32 && !updatedPortMap)
    {
        tempStr  = "Cannot to read power sensor serial numbers in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }

    if(!readSerialNum)
    {
        tempStr  = "Cannot to read 'Board Serial Number: SN' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }
    if(!readCalDate)
    {
        tempStr  = "Cannot to read 'Calibration Date: DATE' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }
    if(!readCalDueDate)
    {
        tempStr  = "Cannot to read 'Calibration Due Date: DATE' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }
    if(!readTimeStamp)
    {
        tempStr  = "Cannot to read 'Last Insertion Timestamp:' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }

    if (printFileInfo)
    {
        tempStr = "AutoCal Insertion Time-Stamp: ";
        tempStr += ctime_r(&g_timeStamp, tb);
        tester->DLogInfo ((const char *)tempStr);
    }

    if(!g_readInsertionCnt)
    {
        tempStr  = "Cannot to read 'Insertion Count:' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);
        return false;
    }

    if (printFileInfo)
    {
        tempStr = "AutoCal Insertion Counts: ";
        tempStr += g_InsertionCnt;
        tester->DLogInfo ((const char *)tempStr);
    }

    if (!g_readSwitchCnt)
    {
        tempStr  = "Cannot to read 'Switch actuation Count:' in ";
        tempStr += lbInfoPath;
        tester->DLogTestMessage(1, (const char *)tempStr);

        for (BitIndex=0; BitIndex<=23; BitIndex++)
        {
            g_AutoLBSwitchCnt[BitIndex] = 0;
        }
        return false;
    }

    return true;

} // ReadLBInfoFile




const char* CalFixtureClass::GetSerialNumber(void)
{
    return SerialNumber;
}




// Synchronize USB memory stick directory to save.
void CalFixtureClass::SyncUsbMemStkDir(void)
{
    HwgString SysCmd("sync ");
    SysCmd += CalFixtureClass::m_usbPath;

    // Synchronize directory to save files to USB memory stick.
    system((const char *)SysCmd);
}




// Create a copy of LB_INFO.txt file, called LB_INFO_BAK.txt and
// save it to the USB memory stick.
void CalFixtureClass::MakeBackupLbInfoFile(void)
{
    // EnterExit ex("MakeBackupLbInfoFile(void)", &eeeo, &eewf);
    HwgString tempStr;
    HwgString path1, path2, path3;

    path1 = CalFixtureClass::m_usbPath + lbInfoFileName;
    FILE* f1 = fopen((const char *)path1, "r");
    if (!f1)
    {
        tempStr = HwgString("Cannot open ") + path1 + HwgString(" for reading.\n");
        tester->DLogTestMessage(1, (const char *)tempStr);
        return;
    }

    path2 = CalFixtureClass::m_usbPath + lbInfoBakFileName;
    FILE* f2 = fopen( (const char *)path2, "w" );
    if (!f2)
    {
        tempStr = HwgString("Cannot open ") + path2 + HwgString(" for writing.\n");
        tester->DLogTestMessage(1, (const char *)tempStr);
    }

    path3 = HwgString("/tmp/") + lbInfoBakFileName;
    FILE* f3 = fopen( (const char *)path3, "w" );
    if (!f3)
    {
        tempStr = HwgString("Cannot open ") + path3 + HwgString(" for writing.\n");
        tester->DLogTestMessage(1, (const char *)tempStr);
    }

    // This loop also performs dos2unix conversion on each line.
    // Copy LB_INFO file to LB_INFO_BAK file.

    int cx;
    while (EOF != (cx = fgetc(f1)))
    {
        if (f2)
        {
            fputc(cx, f2);
        }
        if (f3)
        {
            fputc(cx, f3);
        }
    }

    if (f2)
    {
        fflush(f2);
        fclose(f2);
    }
    if (f3)
    {
        fflush(f3);
        fclose(f3);
    }
    fclose(f1);

} // CalFixtureClass::MakeBackupLbInfoFile(void)




// Rewrite LB_INFO.txt file and save it to the USB memory stick.
void Rf32CalFixtureClass::WriteLbInfoFile(bool printInfo)
{
    // EnterExit ex("WriteLbInfoFile()", &eeeo, &eewf);
    HwgString tempStr;
    HwgString path1, path2, path3, path4;
    char buf[1024];
    std::string buffer, SysCmd, SyncDir;
    bool writeTimeStamp    = false;
    bool writeInsertionCnt = false;
    bool writeSwitchCnt    = false;

    // Dlog Switch counts....
    if (printInfo)
    {
        tester->DLogTestMessage(1,"Switch Actuation Count:\n");

        HwgLinked<Rf32CalFixtureSwitchPointer> *item;
        for (item = allSwitches.First(); item; item = item->Next())
        {
            HwgString theString;
            if ((item->Switch()) && (item->Switch() != &n1))
            {
                for (int ix = 1; ix <= item->Switch()->NumContacts(); ++ix)
                {
                    char tempStr[128];
                    sprintf
                    (
                        tempStr,
                        "_%d: %d\n",
                        int(ix),
                        int(item->Switch()->ContactCounts(ix))
                    );
                    theString = item->Switch()->GetChars();
                    theString += tempStr;
                    tester->DLogTestMessage(1, theString.GetChars());

                } // for all contacts

            } // legal switch to report

        } // for all switches

    } // printInfo

    path1 = CalFixtureClass::m_usbPath + lbInfoBakFileName;
    std::ifstream infile ((const char *)path1);
    if (!infile.is_open())
    {
        tempStr = HwgString("Cannot open ") + path1 + HwgString(" for reading.\n");
        tester->DLogTestMessage(1, (const char *)tempStr);
        return;
    }

    path2 = CalFixtureClass::m_usbPath + lbInfoFileName;
    FILE *f = fopen((const char *)path2, "w" );
    if ( !f )
    {
        tempStr = HwgString("Cannot open ") + path2 + HwgString(" for writing.\n");
        tester->DLogTestMessage(1, (const char *)tempStr);
        return;
    }

    path3 = HwgString("/tmp/") + lbInfoFileName;
    FILE *f3 = fopen((const char *)path3, "w" );

    assert( f );
    rewind( f );

    // Copy and update LB_INFO_TEMP file.

    while (!infile.eof())
    {
        std::getline(infile, buffer, '\n');
        snprintf(buf, sizeof(buf), "%s\n", buffer.c_str());
        fwrite(buf, 1, strlen(buf), f);
        if (f3)
        {
            fwrite(buf, 1, strlen(buf), f3);
        }

        if (strncmp(buf, TimeStampHeader, strlen(TimeStampHeader))==0)
        {
            char tb[32];
            std::getline(infile, buffer, '\n');
            snprintf(buf, sizeof(buf), "%s", ctime_r(&g_timeStamp, tb)); // Update Insertion Time-Stamp.
            fwrite(buf, 1, strlen(buf), f);
            if (f3)
            {
                fwrite(buf, 1, strlen(buf), f3);
            }
            writeTimeStamp = true;
        }

        if (strncmp(buf, InsertionCntHeader, strlen(InsertionCntHeader))==0)
        {
            if(g_readInsertionCnt){
                std::getline(infile, buffer, '\n');
                snprintf (buf, sizeof(buf), "%d\n", g_InsertionCnt); // Update insertion count number.
                fwrite(buf, 1, strlen(buf), f);
                if (f3)
                {
                    fwrite(buf, 1, strlen(buf), f3);
                }
                writeInsertionCnt = true;
            }
        }

        if (strncmp(buf, SwitchCntHeader, strlen(SwitchCntHeader))==0)
        {
            HwgString theString;
            HwgLinked<Rf32CalFixtureSwitchPointer> *item;

            for (item = allSwitches.First(); item; item = item->Next())
            {
                if ((item->Switch()) && (item->Switch() != &n1))
                {
                    for (int ix = 1; ix <= item->Switch()->NumContacts(); ++ix)
                    {
                        char tempStr[128];
                        sprintf
                        (
                            tempStr,
                            "_%d: %d\n",
                            int(ix),
                            int(item->Switch()->ContactCounts(ix))
                        );
                        theString = item->Switch()->GetChars();
                        theString += tempStr;
                        fprintf(f, "%s", theString.GetChars());
                        if (f3)
                        {
                            fprintf(f3, "%s", theString.GetChars());
                        }

                    } // for all contacts

                } // legal switch to report

            } // for all switches

            fflush(f);

            theString = PowerSensor1Header;
            theString += " ";
            theString += powerSensor1SerialNum;
            theString += "\n";
            fprintf(f, "%s", theString.GetChars());
            if (f3)
            {
                fprintf(f3, "%s", theString.GetChars());
            }

            theString = PowerSensor2Header;
            theString += " ";
            theString += powerSensor2SerialNum;
            theString += "\n";
            fprintf(f, "%s", theString.GetChars());
            if (f3)
            {
                fprintf(f3, "%s", theString.GetChars());
            }

            writeSwitchCnt = true;

            break; // the switch counts are the last things in the file

        } // end if (SwitchCntHeader)

    } // while (!eof)

    fclose( f );
    infile.close();

    if (f3)
    {
        fflush(f3);
        fclose(f3);
    }

    if (!writeTimeStamp)
    {
        tempStr  = "Cannot write '";
        tempStr += TimeStampHeader;
        tempStr += "' in file ";
        tempStr += path2;
        tester->DLogTestMessage(1, (const char *)tempStr);
    }
    if (!writeInsertionCnt)
    {
        tempStr  = "Cannot write '";
        tempStr += InsertionCntHeader;
        tempStr += "' in file ";
        tempStr += path2;
        tester->DLogTestMessage(1, (const char *)tempStr);
    }
    if (!writeSwitchCnt)
    {
        tempStr  = "Cannot write '";
        tempStr += SwitchCntHeader;
        tempStr += "' in file ";
        tempStr += path2;
        tester->DLogTestMessage(1, (const char *)tempStr);
    }
} // Rf32CalFixtureClass::WriteLbInfoFile()




int Rf32CalFixtureClass::GetRelayTransitionCount (unsigned int relay)
{
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    return 0;
}




int Rf32CalFixtureClass::GetNumRelayContacts(void)
{
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    // dbm dbm dave dave todo todo
    return 0;
}




// --------- RF32 versions of RF16 functions ------------------------------------}



//--------------------------------------------------------------------------------
//
// End of Rf32 Cal fixture
//
// ------------------------------------------------------------------------------}




// --------- Cal Fixture Classes ------------------------------------------------{




CalFixtureClass*      CalFixtureClass::m_fixture = 0;
bool                  CalFixtureClass::m_calFixtureIsRf32;
bool                  CalFixtureClass::m_isOpen = false;
int                   CalFixtureClass::m_fd = -1;
Rf32CalFixtureClass*  CalFixtureClass::m_rf32CalFixture = 0;
Rf16CalFixtureClass*  CalFixtureClass::m_rf16CalFixture = 0;
ErrorCalFixtureClass* CalFixtureClass::m_errorCalFixture = 0;
CalFixtureClass::
StartupErrorStruct    CalFixtureClass::m_startupErrorStruct;




bool CalFixtureClass::UsbIsStillHealthy(void)
{
    // EnterExit exx("CalFixtureClass::UsbIsStillHealthy()", &eeeo, &eewf);

    struct hiddev_devinfo device_info;

    if (m_fd > 0)
    {
        // exx.Report("have file descriptor");

        // we think we have a good file descriptor.
        // make sure the m_fd is still good (the fixture hasn't been disconnected)

        if (0 > ioctl(m_fd, HIDIOCGDEVINFO, &device_info))
        {
            // ioctl failed, meaning the m_fd is no longer valid

            // exx.Report("ioctl() returned error");

            tester->DLogTestMessage
            (
                1,
                "AutoRfLoadBoard USB has been disconnected.\n"
            );

            close(m_fd);
            m_fd = -1;
            return false;
        }
        else
        {
            // looks like the m_fd is still valid, but be sure

            if ((VID     == device_info.vendor) &&
                (PID24   == device_info.product))
            {
                // exx.Report("PID is DIO24");

                if (m_calFixtureIsRf32)
                {
                    // we have an rf16 but think we have an rf32
                    return false;
                }
                return true; // all is good -- we've seen this guy before
            }
            else if ((VID              == device_info.vendor) &&
                     (USBDIO96H_50_PID == device_info.product))
            {
                // exx.Report("PID is DIO96");

                if (!m_calFixtureIsRf32)
                {
                    // we have an rf32 but think we have an rf16
                    return false;
                }
                return true; // all is good -- we've seen this guy before
            }
            else
            {
                // exx.Report("PID is unknown");

                tester->DLogTestMessage
                (
                    1,
                    "AutoRfLoadBoard USB connection went bad.\n"
                );

                close(m_fd);
                m_fd = -1;
                return false;
            }
        }
    }

    return false;

} // CalFixtureClass::UsbIsStillHealthy(void)




bool CalFixtureClass::GetUsbGoing(void)
{
    // EnterExit exx("CalFixtureClass::GetUsbGoing()", &eeeo, &eewf);

    // m_fd is bad at this point in the code

    time_t timeNow, startTime;
    timeNow = startTime = time(0);
    bool printed = false;

    while (difftime(timeNow, startTime) < 120)
    {
        m_fd = PMD_Find(VID, PID24);

        if (m_fd > 0)
        {
            // exx.Report("Found PID24");
            tester->DLogTestMessage
            (
                1,
                "Found RF16 Calibration Fixture via USB\n"
            );
            if (m_calFixtureIsRf32)
            {
                tester->DLogTestMessage
                (
                    1,
                    "But found RF32 Calibration Fixture via eeprom\n"
                );
                return false;
            }
            return true;
        }

        m_fd = PMD_Find(VID, USBDIO96H_50_PID);

        if (m_fd > 0)
        {
            // exx.Report("Found PID96");
            tester->DLogTestMessage
            (
                1,
                "Found RF32 Calibration Fixture via USB\n"
            );
            if (!m_calFixtureIsRf32)
            {
                tester->DLogTestMessage
                (
                    1,
                    "But found RF16 Calibration Fixture via eeprom\n"
                );
                return false;
            }
            return true;
        }

        if (!printed)
        {
            printed = true;

            tester->DLogTestMessage
            (
                1,
                "Searching for AutoRfLoadBoard DIO card."
                "  This may take up to two minutes.\n"
            );
        }
        timeNow = time(0);
    }

    // unable to find a cal fixture DIO card

    tester->DLogTestMessage
    (
        1,
        "Timeout waiting for AutoRfLoadBoard USB connection."
    );
    tester->DLogTestMessage
    (
        1,
        "Please verify that the AutoRfLoadBoard is installed and "
        "connected to the computer via the USB cable."
    );
    tester->DLogTestMessage
    (
        1,
        "If the AutoRfLoadBard is already installed and "
        "connected to the computer via the USB cable, "
        "please re-insert the USB cable to the computer."
    );

    // exx.Report("timed out");
    return false;

} // CalFixtureClass::GetUsbGoing(void)




CalFixtureClass* CalFixtureClass::GetCalFixture(CalFixtureType defType)
{
    // EnterExit exx("CalFixtureClass::GetCalFixture()", &eeeo, &eewf);

    if (!m_errorCalFixture)
    {
        // exx.Report("first time ever");
        // this is the first time we've ever been in here
        InitHidGlobals();
        InitNonHidGlobals();
        m_errorCalFixture = new ErrorCalFixtureClass("ErrorCalFixture");
    }

    if (m_fixture)
    {
        // EnterExit exx("m_fixture valid", &eeeo, &eewf);
        return m_fixture;
    }
    else // (!m_fixture)
    {
        // EnterExit exx("no m_fixture yet", &eeeo, &eewf);

        int variation;
        if (calFixtureNone == ReadEepromFixtureType(defType, &variation))
        {
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = unableFixtureEeprom;
            // exx.Report("eeprom read failed to find cal fixture");
            return m_errorCalFixture;
        }

        if (!GetUsbGoing())
        {
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = unablePidOverUsb;
            // exx.Report("could not GetUsbGoing()");
            return m_errorCalFixture;
        }

        if (m_calFixtureIsRf32) // set by ReadEepromFixtureType()
        {
            // EnterExit exx("Starting up Rf32 Cal Fixture", &eeeo, &eewf);
            if (!m_rf32CalFixture)
            {
                m_rf32CalFixture = new Rf32CalFixtureClass("RF32 Calibration Fixture");
                if (CalFixtureClass::m_startupErrorStruct.m_startupError)
                {
                    // exx.Report("Vaunix startup failed");
                    m_fixture = m_errorCalFixture;
                    return m_fixture;
                }
            }
            else
            {
                // exx.Report("Skipping rf32calfixture class init");
            }
            m_fixture = m_rf32CalFixture;
        }
        else
        {
            // EnterExit exx("Starting up Rf16 Cal Fixture", &eeeo, &eewf);
            //m_rf16CalFixture = new Rf16CalFixtureClass("RF16 Calibration Fixture");
            //m_fixture = m_rf16CalFixture;
        }

        bool itWorked = false;

        itWorked = FindUsbPath();
        if (!itWorked)
        {
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = unableUsbFileSystem;
            // exx.Report("FindUsbPath() failed");
            m_fixture = m_errorCalFixture;
            return m_fixture;
        }

        itWorked = m_fixture->ReadLBInfoFile(m_printFileInfo);
        if (!itWorked)
        {
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = unableLbInfoRead;
            // exx.Report("ReadLBInfoFile() failed");
            m_fixture = m_errorCalFixture;
            return m_fixture;
        }

        itWorked = ReadCharacterizationFiles(variation);
        if (!itWorked)
        {
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum =
                unableCharacterizationFiles;
            // exx.Report("ReadCharacterizationFiles() failed");
            m_fixture = m_errorCalFixture;
            return m_fixture;
        }
    }

    // exx.Report("success");
    return m_fixture;

} // CalFixtureClass::GetCalFixture(void)




bool CalFixtureClass::CalFixtureIsRf32(void)
{
    return m_rf32CalFixture && m_calFixtureIsRf32;
}




const char* CalFixtureClass::GetUsbPath(void)
{
    return m_usbPath;
}




// constructor

Rf32CalFixtureClass::Rf32CalFixtureClass(const char* name)
: CalFixtureClass(name)
{
    char tempStr[256];
    // EnterExit exx("Rf32CalFixtureClass::Rf32CalFixtureClass()", &eeeo, &eewf);

    // set a default position for every switch until it is set by the user
    s1    = 1; // port 1
    s2    = 1; // port 17
    s3    = 1; // port 2
    s4    = 1; // port 22
    s5    = 'A';
    s6    = 'A';
    s78   = 3; // 50 ohm load
    s9    = 1; // to power sensor
    s10   = 1; // to power sensor
    s11   = 1; // port 3
    s12   = 1; // port 19
    s13   = 1; // port 4
    s14   = 1; // port 24
    s15   = 'A';
    s16   = 'A';
    s1718 = 3; // 50 ohm load
    s19   = 1; // to power sensor
    s20   = 1; // to power sensor
    s21   = 1; // noise to left side
    s22   = 1; // external source to left side
    n1    = false; // noise source off

    // Configure ports to output

    int ix;
    for (ix = 0; ix < NumDio96Ports; ++ix)
    {
        usbDConfigPort_USB1096HFS(m_fd, dio96Ports[ix], DIO_DIR_OUT);
    }

    // --------------------- Vaunix Lab Brick Source ----------------------

    m_numSerialNumbers = 0;

    int nDevices, nActive;
    char cModelName[32];
    DEVID activeDevices[MAXDEVICES];
    LVSTATUS status;

    fnLMS_Init();
    fnLMS_SetTestMode(false);
    nDevices = fnLMS_GetNumDevices();
    if (nDevices)
    {
        // exx.Report("Vaunix lab brick found!");
        printf("Found calibration fixture synthesizer(s)\n");
    }
    else
    {
        // exx.Report("No Vaunix lab brick found");
        m_vaunixDeviceID = INVALID_DEVID;
        CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
        CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = noVaunix;
        return;
    }

    for (ix = 1; ix <= nDevices; ix++)
    {
        fnLMS_GetModelName(ix, cModelName);
        sprintf
        (
            tempStr,
            "Calibration fixture synthesizer %d is model %s",
            ix,
            cModelName
        );
        // exx.Report(tempStr);
        printf("%s\n", tempStr);
    }
    
    nActive = fnLMS_GetDevInfo(activeDevices);
    sprintf(tempStr, "Found %d active calibration fixture synthesizer(s)", nActive);
    // exx.Report(tempStr);
    printf("%s\n", tempStr);

    m_vaunixDeviceID = activeDevices[0];
    for (ix = 0; ix < nActive; ++ix)
    {
        status = fnLMS_InitDevice(activeDevices[ix]);
        sprintf
        (
            tempStr,
            "Opened device %u. Return status=0x%08x (%s)",
            (unsigned)activeDevices[ix],
            (unsigned)status,
            fnLMS_perror(status)
        );
        // exx.Report(tempStr);

        // this seems to fail after the device has been closed.
        // So we'll ignore the return status of this command.

        if ((STATUS_OK != status) && !CalFixtureClass::m_startupErrorStruct.m_startupError)
        {
            // exx.Report("ignoring error returned from init()");
     //     // this is the first error so report it
     //     CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
     //     CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = vaunixInit;
        }

        status = fnLMS_SetUseInternalRef(activeDevices[ix], false); // external reference
        sprintf
        (
            tempStr,
            "Set to external reference. Return status=0x%08x (%s)",
            (unsigned)status,
            fnLMS_perror(status)
        );
        // exx.Report(tempStr);

        if ((STATUS_OK != status) && !CalFixtureClass::m_startupErrorStruct.m_startupError)
        {
            // this is the first error so report it
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = vaunixExternal;
        }

        if (m_numSerialNumbers < m_maxSerialNumbers)
        {
            m_serialNumbers[m_numSerialNumbers] = fnLMS_GetSerialNumber(activeDevices[ix]);
            ++m_numSerialNumbers;
        }

        sprintf
        (
            tempStr,
            "Serial number of calibration fixture source %d is %d",
            ix,
            m_serialNumbers[m_numSerialNumbers-1]
        );
        // exx.Report(tempStr);
        printf("%s\n", tempStr);

        status = fnLMS_SetRFOn(activeDevices[ix], false); // off

        if ((STATUS_OK != status) && !CalFixtureClass::m_startupErrorStruct.m_startupError)
        {
            // this is the first error so report it
            CalFixtureClass::m_startupErrorStruct.m_startupError       = true;
            CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum = vaunixOnOff;
        }

    } // for all Vaunix sources

} // Rf32CalFixtureClass::Rf32CalFixtureClass()




DEVID Rf32CalFixtureClass::FindVaunixSource(int serialNum)
{
    char tempStr[256];
    sprintf
    (
        tempStr,
        "Rf32CalFixtureClass::FindVaunixSource(serialNum %d)",
        serialNum
    );
    // EnterExit exx(tempStr, &eeeo, &eewf);

    if (serialNum <= 0)
    {
        // exx.Report("using default source");
        return m_vaunixDeviceID; // use our default (first) source
    }

    LVSTATUS status;
    int nActive, ix;
    DEVID activeDevices[MAXDEVICES];

    nActive = fnLMS_GetDevInfo(activeDevices);

    for (ix = 0; ix < nActive; ++ix)
    {
        status = fnLMS_GetSerialNumber(activeDevices[ix]);
        sprintf
        (
            tempStr,
            "Candidate Vaunix source %d has serial number %d",
            ix,
            status
        );
        // exx.Report(tempStr);

        if (status == serialNum)
        {
            sprintf
            (
                tempStr,
                "Found Vaunix source %d with matching serial number %d",
                ix,
                status
            );
            // exx.Report(tempStr);

            return activeDevices[ix];
        }
    }

    return INVALID_DEVID;
} // Rf32CalFixtureClass::FindVaunixSource




bool Rf32CalFixtureClass::ExternalSourceOn(bool powerOn, int serialNum)
{
    char tempStr[256];
    sprintf
    (
        tempStr,
        "Rf32CalFixtureClass::ExternalSourceOn(powerOn = %s, serialNum %d)",
        powerOn ? "on" : "off",
        serialNum
    );
    // EnterExit exx(tempStr, &eeeo, &eewf);

    LVSTATUS status;
    DEVID vaunixDeviceID = FindVaunixSource(serialNum);

    if (vaunixDeviceID == INVALID_DEVID)
    {
        // exx.Report("Never found valid Vaunix source");
        return false;
    }

    status = fnLMS_SetRFOn(vaunixDeviceID, powerOn);

    sprintf
    (
        tempStr,
        "Vaunix source fnLMS_SetRFOn() reports Status=0x%08x (%s)",
        (unsigned)status,
        fnLMS_perror(status)
    );
    // exx.Report(tempStr);

    UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(20e-3);
    // exx.Report("20 millisecond delay registered");

    return (status == STATUS_OK);

} // Rf32CalFixtureClass::ExternalSourceOn




bool Rf32CalFixtureClass::ExternalSourceSetFreqAndPower
(
    double freq,
    double powerDbm,
    int serialNum
)
{
    char tempStr[256];
    sprintf
    (
        tempStr,
        "ExternalSourceSetFreqAndPower(%6.1f MHz, %7.4f dBm, serial %d)",
        double(freq/1e6),
        double(powerDbm),
        serialNum
    );
    // EnterExit exx(tempStr, &eeeo, &eewf);

    LVSTATUS status = STATUS_OK;
    DEVID vaunixDeviceID = FindVaunixSource(serialNum);

    if (vaunixDeviceID == INVALID_DEVID)
    {
        // exx.Report("Never found valid Vaunix source");
        fprintf(stderr, "Never found valid Vaunix source \n");
       fflush( stderr );
        return false;
    }

    int result;
    unsigned freqCode = (int)(freq / 10);
    int powerLevelCode = (int)(4 * powerDbm);
    
    if (status != STATUS_OK)
    {
      fprintf(stderr, "Never found valid Vaunix source \n");
             fflush( stderr );
        return false;
    }
 
    status = fnLMS_SetFrequency(vaunixDeviceID, freqCode);
    if (status != STATUS_OK)
    {
       fprintf(stderr, "Vaunix (%d) failure setting the frequency to %12.12f MHz on the vaunix  error code = %s \n",serialNum, freq*1e-6, fnLMS_perror(status) );
       fflush( stderr );
       return false;
    }
    sprintf
    (
        tempStr,
        "Set frequency to %f Hz, code = [%d],  Status=0x%08x (%s)",
        freq,
        freqCode,
        status,
        fnLMS_perror(status)
    );    
    // exx.Report(tempStr);
    status = fnLMS_SetPowerLevel(vaunixDeviceID, powerLevelCode);
    if (status != STATUS_OK)
    {
       fprintf(stderr, "Vaunix (%d) failure setting the level to %f on the vaunix  error code = %s  \n",serialNum, powerDbm, fnLMS_perror(status) );
       fflush( stderr );
       return false;
    }
    sprintf
    (
        tempStr,
        "Set power level to %f db, code = [%d], Status=0x%08x (%s)",
        powerDbm,
        powerLevelCode,
        status,
        fnLMS_perror(status)
    );
    // exx.Report(tempStr);

 // debug read back the power level and frequency
  if (getenv("RF32_VAUNIX_READ_BACK"))
  { 
    result = fnLMS_GetPowerLevel(vaunixDeviceID);
    sprintf(tempStr, "Read power level back and got %d", result);
    // exx.Report(tempStr);     
 
    if( (result) != (40-powerLevelCode))
    {
      printf("GetPowerLevel %d does not match what was set %d\n", result, (40-powerLevelCode) );  //SPR 161389
      int maxPwr = fnLMS_GetMaxPwr(vaunixDeviceID);
      int minPwr = fnLMS_GetMinPwr(vaunixDeviceID); 
      printf("Max power = %d min power = %d\n", maxPwr, minPwr );        
    }
   

    result = fnLMS_GetFrequency(vaunixDeviceID);
    sprintf(tempStr, "Read frequency back and got %d", result);
    // exx.Report(tempStr);    
    
    if( result != ((int)freqCode))
      printf("GetFrequency %d does not match what was set %d \n", result, (int)freqCode ); 
  }


    return (status == STATUS_OK);

} // Rf32CalFixtureClass::ExternalSourceSetFreqAndPower




bool Rf32CalFixtureClass::IsStillPresent(void)
{
    return (m_fd > 0);
}




void Rf32CalFixtureClass::StartConnections(void)
{
    allSwitches.ClearAllUsedFlags();
}




bool Rf32CalFixtureClass::IsValid(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB)
{
    char tempStr[1024];
    sprintf
    (
        tempStr,
        "Rf32CalFixtureClass::IsValid(mode %s (%u), portA %u, portB %u)",
        Dio96IntClass::Find(CalFixtureClass::rf32ConnectionModeToString, int(mode)),
        unsigned(mode),
        portA,
        portB
    );
    // EnterExit ex(tempStr, &eeeo, &eewf);

    if ((mode != RF_AUTOCAL_THRU) && (mode != RF_AUTOCAL_THRU_10DB))
    {
        return true;
    }
    return !Dio96KeyedSimpleIntList::Find(illegalRf32PortCombinations, portA, portB);
}




void Rf32CalFixtureClass::Connect(RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB)
{
    char tempStr[1024];
    sprintf
    (
       tempStr,
       "Rf32CalFixtureClass::Connect(%s (%u) port %u, port %u)",
       Dio96IntClass::Find(CalFixtureClass::rf32ConnectionModeToString, mode),
       unsigned(mode),
       portA,
       portB
    ); 
    if (DEBUG_MESSAGES) printf("%s\n", tempStr);
    // EnterExit ex(tempStr, &eeeo, &eewf);

    switch (mode)
    {
    case RF_AUTOCAL_OPEN:
        ConnectToTermination(portA, rf32CalFixtureOpen);
        break;
    case RF_AUTOCAL_SHORT:
        ConnectToTermination(portA, rf32CalFixtureShort);
        break;
    case RF_AUTOCAL_50OHM:
        ConnectToTermination(portA, rf32CalFixture50ohms);
        break;
    case RF_AUTOCAL_75OHM:
        ConnectToTermination(portA, rf32CalFixture75ohms);
        break;
    case RF_AUTOCAL_THRU:
        ConnectTwoPorts(portA, portB, false);
        break;
    case RF_AUTOCAL_THRU_10DB:
        ConnectTwoPorts(portA, portB, true);
        break;
    case RF_AUTOCAL_POWER_SENSOR:
        ConnectToTermination(portA, rf32CalFixturePowerSensor);
        break;
    case RF_AUTOCAL_NOISE_SOURCE:
        ConnectToTermination(portA, rf32CalFixtureNoiseSource);
        break;
    case RF_AUTOCAL_EXTERNAL_SOURCE:
        ConnectToTermination(portA, rf32CalFixtureExternalSource);
        break;
    case RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR:
    {
        // look up the power sensor for the port specified

        unsigned ix;
        for (ix = 0; ix < 8; ++ix)
        {
            if ((portA == ((ix * 4) + 1)) ||
                (portA == ((ix * 4) + 2)))
            {
                ExternalSourceToPowerSensor1.Connect();
                break;
            }
            else
            if ((portA == ((ix * 4) + 3)) ||
                (portA == ((ix * 4) + 4)))
            {
                ExternalSourceToPowerSensor2.Connect();
                break;
            }
        }
        break;
    }
    case RF_AUTOCAL_DISCONNECTED:
        // We need to do nothing here and that will do it.
        // Since neither S9 nor S19 has been touched since we
        // called allSwitches.ClearAllUsedFlags() above,
        // the upcoming call to TerminateS9andS19() will put both
        // S9 and S19 to the unused terminal (5).
        break;
    };

} // Rf32CalFixtureClass::Connect




void Rf32CalFixtureClass::EndConnections(void)
{
    // EnterExit exx("Rf32CalFixtureClass::EndConnections()", &eeeo, &eewf);

    TerminateS9andS19();
    allSwitches.UpdateSwitchCounts();
    WriteAllChangedDio96Bytes(m_fd);
    allSwitches.WrittenToHardware();
} // EndConnections




void Rf32CalFixtureClass::SetNoisePower(bool noisePowerOn)
{
    // EnterExit exx("Rf32CalFixtureClass::SetNoisePower()", &eeeo, &eewf);

    allSwitches.ClearAllUsedFlags();

    n1 = noisePowerOn;

    allSwitches.UpdateSwitchCounts();
    WriteAllChangedDio96Bytes(m_fd);
    allSwitches.WrittenToHardware();
    UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(20e-3);
    // exx.Report("20 millisecond delay registered");
}




bool Rf32CalFixtureClass::NoisePowerIsOn(void)
{
//  ReadAllDio96BytesFromHardware(m_fd);
    return n1.GetReadback();
}




void Rf32CalFixtureClass::WriteFiles(bool printFileInfo)
{
    // EnterExit ex("Rf32CalFixtureClass::WriteFiles()", &eeeo, &eewf);
    if (!UsbIsStillHealthy())
    {
        return;
    }
    MakeBackupLbInfoFile(); // Make LB_INF_BAK.txt
    WriteLbInfoFile(printFileInfo); // Write LB_INFO.txt
    SyncUsbMemStkDir(); // Synchronize USBMemStick directory to save files.
}




CalFixtureClass::CalFixtureType CalFixtureClass::ReadEepromFixtureType(CalFixtureType defType, int* variation)
{
    // EnterExit exx("CalFixtureClass::ReadEepromFixtureType()", &eeeo, &eewf);

	BoardInfoStruct boardInfo;
	DUTBoardIDPromS IDProm(DUT_BOARD_MAIN);
	UTL_PROPERTY_MANAGER* SystemPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("system");
	SystemPropertyManager->WriteProperty(UTL::SYSTEM_PR_DB_IDPROM, IDProm);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_PREFIX, boardInfo.Prefix);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_PART_NUMBER, boardInfo.PartNumber);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_VARIATION, boardInfo.Variation);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_REVISION, boardInfo.Revision);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_SERIAL_NUMBER, boardInfo.SerialNumber);
	SystemPropertyManager->GetProperty(UTL::SYSTEM_PR_DB_DATE, boardInfo.Date);
  if (variation)
    *variation = boardInfo.Variation;

	#if 0
	sprintf
    (
        tempStr,
        "DUT_BOARD_MAIN Prefix = %d, PartNumber = %d, Variation = 0x%x, Revision [%s] "
        "SerialNumber = [%s], Date = [%s]",
        (unsigned)boardInfo.Prefix,
        (unsigned)boardInfo.PartNumber,
        (unsigned)boardInfo.Variation,
        (const char *)boardInfo.Revision,
        (const char *)boardInfo.SerialNumber,
        (const char *)boardInfo.Date
    );
    exx.Report(tempStr);
	#endif

    if (1173 == unsigned(boardInfo.PartNumber) || defType == calFixture16)
    {
        // exx.Report("Found rf16 cal fixture using eeprom");
        m_calFixtureIsRf32 = false;
        return calFixture16;
    }

    if (1311 == unsigned(boardInfo.PartNumber) || defType == calFixture32)
    {
        // exx.Report("Found rf32 cal fixture using eeprom");
        m_calFixtureIsRf32 = true;
        return calFixture32;
    }

    if (1365 == unsigned(boardInfo.PartNumber) || defType == calFixture32)
    {
        // exx.Report("Found rf32 cal fixture using eeprom on Diamondx");
        m_calFixtureIsRf32 = true;
        return calFixture32;
    }

    // exx.Report("unable to find cal fixture using eeprom");

	return calFixtureNone;

} // ReadEepromFixtureType




bool CalFixtureClass::ReadCharacterizationFiles(int variation)
{
    char tempStr[256];
    // EnterExit exx("CalFixtureClass::ReadCharacterizationFiles()", &eeeo, &eewf);

    // count up how many characterizations we have and allocate memory

    HwgLinked<Dio96KeyedSimpleIntList> *item;
    for
    (
        item = CalFixtureClass::ConnectModeToFileType.First(), m_characterizationCount = 0;
        item;
        item = item->Next()
    )
    {
        ++m_characterizationCount;
    }

    sprintf(tempStr, "found %d modes to allocate", m_characterizationCount);
    // exx.Report(tempStr);

    CharacterizationArrays = new CLoadBoard* [m_characterizationCount];

    // create calfactor objects

        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173
        // dbm dbm dbm todo todo todo get rid of 974-1173

    int tempIndex = 0;
    for
    (
        item = CalFixtureClass::ConnectModeToFileType.First(), tempIndex = 0;
        item;
        item = item->Next(), ++tempIndex
    )
    {
        if (!m_calFixtureIsRf32)
        {
            if ((item->Key() == RF_AUTOCAL_EXTERNAL_SOURCE) ||
                (item->Key() == RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR))
            {
                CharacterizationArrays[tempIndex] = 0;
                sprintf
                (
                    tempStr,
                    "skipping %s",
                    Dio96IntClass::Find(rf32ConnectionModeToString, item->Key())
                );
                // exx.Report(tempStr);

                continue; // rf16 fixture doesn't have these connection modes
            }
        }
        CharacterizationArrays[tempIndex] = new CLoadBoard
        (
            LB_RF_AUTO,
            "974-1173",
            "",
            LB_EX_RF_AUTO,
            variation
        );

        CLoadBoard::CharacterizationFileTypes fileType;
        fileType = (CLoadBoard::CharacterizationFileTypes)item->List().First()->Int();

        sprintf
        (
            tempStr,
            "reading %s %s array index %d from %s",
            m_calFixtureIsRf32 ? "RF32" : "RF16",
            Dio96IntClass::Find(CharacterizationFileTypeToString, fileType),
            tempIndex,
            (const char *)CalFixtureClass::m_usbPath
        );
        // EnterExit exx(tempStr, &eeeo, &eewf);

        CharacterizationArrays[tempIndex]->Rf32SetCharacterizationFileType
        (
            fileType,
            GetCalFixture()->GetUsbPath(),
            32
        );

        if (!CharacterizationArrays[tempIndex]->LoadCalData(false))
        {
            delete CharacterizationArrays[tempIndex];
            CharacterizationArrays[tempIndex] = 0;
            // report error
            // exx.Report("failed");
            return false;
        }
    }

    enrTablePointer = new CENRTable();
    if (!enrTablePointer)
    {
        return false;
    }
    if (!enrTablePointer->LoadAutoCal(GetCalFixture()->GetUsbPath(), false))
    {
        delete enrTablePointer;
        enrTablePointer = 0;
        // exx.Report("Could not load ENR from NoiseDiode.cal.txt");
        return false;
    }

    return true;

} // CalFixtureClass::ReadCharacterizationFiles(void)




const CSpFarr CalFixtureClass::GetCharacterization
(
    int      RF32AutoCalLoadBoardMode,
    int     *numCharFactors,
    unsigned porta1to32,
    unsigned portb1to32
)
{
    char tempStr[256];
    sprintf
    (
        tempStr,
        "GetCharacterization(mode %s port %u port %u)",
        Dio96IntClass::Find
        (
            rf32ConnectionModeToString,
            RF32AutoCalLoadBoardMode
        ),
        porta1to32,
        portb1to32
    );
    // EnterExit exx(tempStr, &eeeo, &eewf);

    if (porta1to32 < 1)
    {
        return CSpFarr();
    }

    // see if calfactors were successfully loaded for this connection mode
    // Remember that noise source impedance is a special case

    HwgLinked<Dio96KeyedSimpleIntList> *item;

    bool found = false;
    int  LoadBoardIndex = 0;
    for
    (
        item = ConnectModeToFileType.First(),
        found = false,
        LoadBoardIndex = 0;
        item;
        item = item->Next(), ++LoadBoardIndex
    )
    {
        if (item->Key() == RF32AutoCalLoadBoardMode)
        {
            sprintf
            (
                tempStr,
                "Found entry for mode %s at index %d",
                Dio96IntClass::Find
                (
                    rf32ConnectionModeToString,
                    int(RF32AutoCalLoadBoardMode)
                ),
                LoadBoardIndex
            );
            // exx.Report(tempStr);

            found = true;
            break;
        }
    }
    if (!found)
    {
        // this mode has no characterization data (must be RF_AUTOCAL_DISCONNECTED)
        sprintf
        (
            tempStr,
            "Never found entry for mode %s",
            Dio96IntClass::Find(rf32ConnectionModeToString, int(RF32AutoCalLoadBoardMode))
        );
        // exx.Report(tempStr);
        return CSpFarr();
    }

    /*
        item points to an entry that has
        - a key (the connection mode) which we just matched
        - and two integers in a list located at item->m_list

        m_list.First()->        m_int is the FileType that corresponds to our key
        m_list.First()->m_next->m_int is the number of characterization factors
    */

    if (numCharFactors)
    {
        *numCharFactors = item->List().First()->Next()->Int();
    }
    sprintf(tempStr, "numCharFactors = %d", *numCharFactors);
    // exx.Report(tempStr);

    if (CharacterizationArrays && CharacterizationArrays[LoadBoardIndex])
    {
        // get calfactors for port
        if ((RF32AutoCalLoadBoardMode == RF_AUTOCAL_THRU) ||
            (RF32AutoCalLoadBoardMode == RF_AUTOCAL_THRU_10DB))
        {
            // exx.Report("Returning result for thru or thru 10db");
            try
            {
                return CharacterizationArrays[LoadBoardIndex]->
                       GetPortCalData(porta1to32 - 1, portb1to32 - 1);
            }
            catch (string sx)
            {
                // exx.Report(sx.c_str());
                // exx.Report("Returning bad result");
                return CSpFarr();
            }
        }
        else if (RF32AutoCalLoadBoardMode == RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR)
        {
            // need to look up which of the power sensors we use for the port of interest
            // exx.Report("Returning result for external source to power sensor");
            return CharacterizationArrays[LoadBoardIndex]->GetPortCalData
            (
                GetRf32PowerSensorForPort(porta1to32) - 1
            );
        }
        else
        {
            // exx.Report("Returning result for single port to destination");
            return CharacterizationArrays[LoadBoardIndex]->GetPortCalData(porta1to32 - 1);
        }
    }
    // exx.Report("Returning bad result");
    return CSpFarr();

} // CalFixtureClass::GetCharacterization




const CSpFarr CalFixtureClass::GetNoiseDiodeS11
(
    int* numNoiseZCharFactors
)
{
    // EnterExit exx("CalFixtureClass::GetNoiseDiodeS11()", &eeeo, &eewf);

    return GetCharacterization
    (
        FakeModeForNoiseSourceZ,
        numNoiseZCharFactors,
        1 // port1to32 which will end up an index of 0 (what we want)
    );
}




const CENRTable& CalFixtureClass::GetENR(void)
{
    // EnterExit exx("GetENR()", &eeeo, &eewf);
    if (enrTablePointer)
    {
        // exx.Report("we have a table");
        return *enrTablePointer;
    }
    // exx.Report("we don't have a table -- bad deal");
    return bogusEnrTable;
} // CalFixtureClass::GetENR




void CalFixtureClass::CloseCalFixture(void)
{
    // EnterExit exx("CloseCalFixture()", &eeeo, &eewf);
    if (!m_isOpen)
    {
        // exx.Report("cal fixture already closed");
        return;
    }

    // exx.Report("closing cal fixture and zeroing pointers");

    m_isOpen = false;

    if (m_errorCalFixture)
    {
        delete m_errorCalFixture;
        m_errorCalFixture = 0;
    }

    if (m_rf32CalFixture)
    {
        // note: we do NOT delete m_rf32CalFixture
        //       because we can't re-open Vaunix devices without
        //       incurring a memory leak of 32 MB
        // exx.Report("not deleting rf32calFixture");
    }

    if (m_rf16CalFixture)
    {
        //delete m_rf16CalFixture;
        m_rf16CalFixture = 0;
    }
    m_fixture = 0;

    while (m_characterizationCount) // warning:  this is a count, not an index!
    {
        --m_characterizationCount; // convert count to array index (and decrement count too)
        if (CharacterizationArrays && CharacterizationArrays[m_characterizationCount])
        {
            delete CharacterizationArrays[m_characterizationCount];
                   CharacterizationArrays[m_characterizationCount] = 0;
        }
    }

    if (CharacterizationArrays)
    {
        delete[] CharacterizationArrays;
    }

    if (enrTablePointer)
    {
        delete enrTablePointer;
        enrTablePointer = 0;
    }

} // CloseCalFixture


// --------- Cal Fixture Classes ------------------------------------------------}

