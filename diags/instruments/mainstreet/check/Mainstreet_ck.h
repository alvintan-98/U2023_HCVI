#include "Unison.h"
#include "vector"
#include "string"
#include "UDSDiagSupportConstants.h"
#include "core/testerbus/hwaccess/HWContext.h"                  // for HWContext and Register
#include "DCVDatalog.h"
#include "DcvTypedefs.h"
#include "ExprEnums.0"
#include "diagRegistryClass.hxx"
#include "StiUnits.h"
#include "stdarg.h"
#include "string"
#include "SYSTEMDiag.h" 
#include <stdio.h>                              // for printf()

using namespace LTXC;
using namespace DCV;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;

const unsigned int SEG1 = 1;
const unsigned int SEG2 = 2;
const unsigned int SDU = 0;
const unsigned int THCTL = 30;
const unsigned int FINGER_ID = 0x18;

const double PM_VOLTAGE_LEVEL[12] = {15, 5, 5, 3.6, 3.3, -15, 15, -15, 5, -5, 3.6, 3.3};
const FloatS PM_UPPER_LIMIT[12] = {15.75, 5.25, 5.25, 3.78, 3.465, -14.25, 15.75,-14.25, 5.25, -4.75, 3.78, 3.465};
const FloatS PM_LOWER_LIMIT[12] = {14.25, 4.75, 4.75, 3.42, 3.135, -15.75, 14.25, -15.75,4.75, -5.25, 3.42, 3.135};
const FloatS PM_EXPECT_LIMIT[12] = {15.0, 5.0, 5.0, 3.6, 3.3, -15.0, 15.0, -15.0,5.0, -5.0, 3.6, 3.3};

const StringS PM_TEST_NAME[12] = 
    {"P15_FNGR", "P5_FNGR_0", "P5_FNGR_10", "P3V6_FNGR", "P3V3_FNGR", 
     "N15v_FNRG", "P15V", "N15V", "P5V", "N5V", "P3V6", "P3V3"};
     
unsigned int const PM_MUX_ADDRESS = 0x72;
unsigned int const PM_MUX_SELECT = 0x40;
unsigned int const PM_SLAVE_ID = 0x50;
unsigned int const PM_EEPROM_ON = 0x9A;
unsigned int const PM_EEPROM_OFF = 0x9B;
unsigned int const PM_EXTENDED_PAGE_ON = 0X98;
unsigned int const PM_EXTENDED_PAGE_OFF = 0x99;     
     
void onLoadVar();

IntS FingerBoardTest(IntS StartSlot, IntS EndSlot);
  
//ABUS_test.cpp
TMResultS ABUS_ck();
void closeABUSRelays(int abus); 
void openABUSRelays(int abus);


//MainStreet_Util.cpp
void dutPowerEnable();
void dutPowerDisable();
void fingerPowerEnable();
void fingerPowerDisable();
void I2CDutWrite(int slaveID,  int data);
void I2CDutWrite(int slaveID,  int data0, int data1);
int I2CDutRead(int slaveID);
int I2CByteRead(int slaveID);
void FingerI2CDeselectAll();
void FingerI2CSelect(int slot);
void PMreset();
bool isDxV();

void forceVoltage (IntS THCTL, FloatS voltage, FloatS vrange);
FloatS thctl_Vmsr(IntS THCTL, IntS Samples, BoolS debug);

void PMreset();

//MainStreetPower_ck.pp
TMResultS MainstreetPowerTest();
TMResultS PowerCycleTest();
void PMFaultRead();

//TCAL_ck.cpp

void selectRefClk(int fingerSlot);
void selectTCAL(int fingerSlot);
TMResultS TcalTest(IntS slotNumber);

//DAC_ck.cpp
void dacSetVoltage(bool outputSelect, float voltage);
TMResultS dacLevelTest();

//I2C_test.cpp
TMResultS FingerI2CTest(IntS slot);

//FingerPower
TMResultS FingerPowerTest(IntS slot);
