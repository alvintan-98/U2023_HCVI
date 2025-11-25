#include <Unison.h>
#include <UnisonDiag.h>
#include <UnisonIncludeDiag.h>
#include <math.h>
#include "RF32.h"
#include <DiagCommonSupport.h>
#include "HmmGlobals.h"
#include "HMM_Registers.h"
#include "rf32_module.h"
#include "rf32_hmm_module.h"

using namespace std;
using namespace UTL;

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


TMResultM  HmmModuleDumpRegisters(UnsignedS Brick, UnsignedS Module, BoolS Debug)
{
    DumpModuleRegisters( Brick, Module, Debug);
  
    return TM_PASS;
}

TMResultM  HmmModuleTestRegisterTest(UnsignedS Brick, UnsignedS Module, BoolS Debug)
{
    UnsignedS AddressOffset=0;  //test register
    UnsignedS readback;
    UnsignedS writeData=0;
    printf("HMM Module %d Test Register Test\n", Module.GetScalarValue());
    
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Initial Test Register Value: 0x%x\n", readback.GetScalarValue());
    
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    writeData=0x5555;
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    writeData=0xAAAA;
    printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
    if(writeData != readback)
    {
        printf("Error: Readback Value: 0x%x\n does not match Write Data 0x%x ", readback.GetScalarValue(), writeData.GetScalarValue());
        return TM_FAIL;
    }
    
    return TM_PASS;
}

TMResultM  HmmModuleRegisterWrite(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, UnsignedS writeData, BoolS Debug)
{
    UnsignedS readback;
    printf("HMM Module %d Register 0x%x Write 0x%x \n", Module.GetScalarValue(), AddressOffset.GetScalarValue(),
               writeData.GetScalarValue());
    
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Initial Register Value: 0x%x\n", readback.GetScalarValue());
    
   // printf("Writing Value: 0x%x\n", writeData.GetScalarValue());
    HmmModuleWriteRegister( Brick, Module, AddressOffset, writeData, Debug);
    readback = HmmModuleReadRegister( Brick, Module, AddressOffset, Debug);
    printf("Readback Value: 0x%x\n", readback.GetScalarValue());
        
    return TM_PASS;
}

void ReadHmmMonitors(UnsignedS Brick, UnsignedS Module)
{
    //RFDIAG.ReadHmmMonitor
    FloatS    RegReadFloatValue;
    FloatS MonitorWait = 1.0e-3;
    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH1_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_7_0V_CH1_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_7_0V_CH2_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_7_0V_CH2_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH1, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_RF_VOUT_CH1 reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_RF_VOUT_CH2, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_RF_VOUT_CH2 reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_LO_MON_CH1 reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_LO_MON_CH2 reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_2_7V_CH2_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_2_7V_CH2_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_5_0V_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_5_0V_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_0V_CH1_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_3_0V_CH1_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_3_3V_CH1_PWR, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_3_3V_CH1_PWR reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH1_TEMP, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_CH1_TEMP reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_CH2_TEMP, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_CH2_TEMP reading: "); RegReadFloatValue.Print();

    RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LNA_TEMP, MonitorWait);
    printf("   Hmm Module Monitor RF_HMM_LNA_TEMP reading: "); RegReadFloatValue.Print();
}

/*void DumpCalFactor(UTL_CAL_OBJECT* pCalObj, RFFactorTypeS FactorType)
{
    std::string name = pCalObj->GetCalFactorName(FactorType);
    printf("Dumping Calfactor %s:\n", name.c_str());

    int numValues = pCalObj->GetCalFactorNumValues(FactorType);
    printf("   Number of Values: %d\n", numValues);
    
    int freqMult  = pCalObj->GetCalFrequencyMultiplier(FactorType);
    printf("   Frequency Multiplier: %d\n", freqMult);

    int numKeys   = pCalObj->GetNumOfKeys(FactorType);
    printf("   Number of Keys: %d\n", numKeys);

    int numElementsPerKey;
    for(int keyNum=0; keyNum < numKeys && numKeys>0 && keyNum<6; keyNum++)
    {
        numElementsPerKey = pCalObj->GetNumOfElementsPerKey(FactorType, keyNum);
        printf("   Number of Elements for Key %d: %d\n", keyNum, numElementsPerKey );
    }   
    printf("-------------------------------------\n\n");
    
}
*/

TMResultM  PowerUpModule(UnsignedS Brick, UnsignedS Module)
{
            printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, RF32_REG_MOD_PWR_ENA, 0xFF);
    return TM_PASS;
}

TMResultM  PowerDownModule(UnsignedS Brick, UnsignedS Module)
{
            printf("Powering Down Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, RF32_REG_MOD_PWR_ENA, 0xAA);
    return TM_PASS;
}

TMResultM  SetDigiPots(UnsignedS Brick, UnsignedS Module, UnsignedS PotValue)
{
    printf("Setting Digi-Pots to 0x%x\n", PotValue.GetScalarValue());
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, PotValue);        //RF Port 1, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x18, 0x200+PotValue);  //RF Port 1, digi-pot chan 1
            
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, PotValue);        //RF Port 2, digi-pot chan 0
    RFDIAG.WriteHmmRegister(Brick, Module, 0x19, 0x200+PotValue);  //RF Port 2, digi-pot chan 1

    return TM_PASS;
}

TMResultM  ReadModuleMonitors(UnsignedS Brick, UnsignedS Module)
{
    //RFDIAG.ReadHmmMonitor
    printf("\n\nReading Brick %d, Module %d Monitors:\n", Brick.GetScalarValue(),  Module.GetScalarValue());
    ReadHmmMonitors(Brick, Module);
    return TM_PASS;
}

TMResultM  SetIFFilter(UnsignedS Brick, UnsignedS Module, UnsignedS Filter)
{
    if(0 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to GND\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x3DE);  //RF Filter = GND
    }
    else if (1 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to 45MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x231);  //RF Filter = 45MHz
    }
    else if (2 == Filter)
    {
        printf("Setting Brick %d, Module %d Filters to 190MHz\n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x37B);  //RF Filter = 190MHz
    }
    else
    {
        printf("Setting Brick %d, Module %d Filters to Bypass \n", Brick.GetScalarValue(),  Module.GetScalarValue());
        RFDIAG.WriteHmmRegister(Brick, Module, 0x17, 0x294);  //RF Filter = Bypass
    }
    return TM_PASS;
}

/*
TMResultM  HmmAPITest(UnsignedS Brick)
{

    UnsignedS RegisterReadValue;
    UnsignedS RegisterWriteValue;
    UnsignedS ExpectedValue;
    FloatS    RegReadFloatValue;
    FloatS    MonitorWait = 1.0e-3;
    
    UnsignedS TestData[5] = {0x0000, 0x5555, 0xAAAA, 0x5A5A, 0xA5A5};
    printf("\n******************************************************\n");
    printf  ("***************  API TEST ****************************\n");
    printf  ("******************************************************\n");

	struct TEST_IF
	{
		RFHmmIFFilterS filter;
        unsigned filter_reg_value;
		FloatS dsa;
        unsigned dsa_reg_value;
		std::string title_filter;
		std::string title_dsa;
	} if_test_data[] = 
	{
	      // HMM IF filter            filter_reg_value   dsa    dsa_reg_value          title_filter             title_dsa
		{ RF_HMM_IF_FILTER_GND,       0x1CE,            0.0,    0,            "RF_HMM_IF_FILTER_GND",    "DSA 0.0"},
		{ RF_HMM_IF_FILTER_50MHz,     0x021,           10.0,    40,           "RF_HMM_IF_FILTER_50MHz",  "DSA 10.0"},
		{ RF_HMM_IF_FILTER_200MHz,    0x16B,           20.0,    80,           "RF_HMM_IF_FILTER_200MHz", "DSA 20.0"},
		{ RF_HMM_IF_FILTER_BYPASS,    0x088,           30.0,    120,          "RF_HMM_IF_FILTER_BYPASS", "DSA 30.0"},
		{ RF_HMM_IF_FILTER_BYPASS,    0x1CE,           31.75,   127,          "RF_HMM_IF_FILTER_GND",    "MAX DSA 31.75"},
	};
    
	struct TEST_DIGIPOT
	{
		RFHmmDigPotS DigiPot;
		UnsignedS setting;
        unsigned digipot_reg_value;
		std::string title;
	} digipot_test_data[] = 
	{
	      // HMM DigiPot            setting digipot_reg_value            title             
		{ RF_HMM_DIG_POT_1_CH_1,    0x00,        0x000,         "RF_HMM_DIG_POT_1_CH_1 zero scale"},
		{ RF_HMM_DIG_POT_1_CH_2,    0x00,        0x200,         "RF_HMM_DIG_POT_1_CH_2 zero scale"},
		{ RF_HMM_DIG_POT_2_CH_1,    0x00,        0x000,         "RF_HMM_DIG_POT_2_CH_1 zero scale"},
		{ RF_HMM_DIG_POT_2_CH_2,    0x00,        0x200,         "RF_HMM_DIG_POT_2_CH_2 zero scale"},

		{ RF_HMM_DIG_POT_1_CH_1,    0xD0,        0x0D0,         "RF_HMM_DIG_POT_1_CH_1 nominal"},
		{ RF_HMM_DIG_POT_1_CH_2,    0xD0,        0x2D0,         "RF_HMM_DIG_POT_1_CH_2 nominal"},
		{ RF_HMM_DIG_POT_2_CH_1,    0xD0,        0x0D0,         "RF_HMM_DIG_POT_2_CH_1 nominal"},
		{ RF_HMM_DIG_POT_2_CH_2,    0xD0,        0x2D0,         "RF_HMM_DIG_POT_2_CH_2 nominal"},

		{ RF_HMM_DIG_POT_1_CH_1,    0x55,        0x055,         "RF_HMM_DIG_POT_1_CH_1 0x55"},
		{ RF_HMM_DIG_POT_1_CH_2,    0xAA,        0x2AA,         "RF_HMM_DIG_POT_1_CH_2 0xAA"},
		{ RF_HMM_DIG_POT_2_CH_1,    0x55,        0x055,         "RF_HMM_DIG_POT_2_CH_1 0x55"},
		{ RF_HMM_DIG_POT_2_CH_2,    0xAA,        0x2AA,         "RF_HMM_DIG_POT_2_CH_2 0xAA"},

		{ RF_HMM_DIG_POT_1_CH_1,    0xA5,        0x0A5,         "RF_HMM_DIG_POT_1_CH_1 0xA5"},
		{ RF_HMM_DIG_POT_1_CH_2,    0x5A,        0x25A,         "RF_HMM_DIG_POT_1_CH_2 0x5A"},
		{ RF_HMM_DIG_POT_2_CH_1,    0xA5,        0x0A5,         "RF_HMM_DIG_POT_2_CH_1 0xA5"},
		{ RF_HMM_DIG_POT_2_CH_2,    0x5A,        0x25A,         "RF_HMM_DIG_POT_2_CH_2 0x5A"},

		{ RF_HMM_DIG_POT_1_CH_1,    0xFF,        0x0FF,         "RF_HMM_DIG_POT_1_CH_1 0xFF"},
		{ RF_HMM_DIG_POT_1_CH_2,    0xFF,        0x2FF,         "RF_HMM_DIG_POT_1_CH_2 0xFF"},
		{ RF_HMM_DIG_POT_2_CH_1,    0xFF,        0x0FF,         "RF_HMM_DIG_POT_2_CH_1 0xFF"},
		{ RF_HMM_DIG_POT_2_CH_2,    0xFF,        0x2FF,         "RF_HMM_DIG_POT_2_CH_2 0xFF"},

		{ RF_HMM_DIG_POT_1_CH_1,    0xD0,        0x0D0,         "RF_HMM_DIG_POT_1_CH_1 nominal"},
		{ RF_HMM_DIG_POT_1_CH_2,    0xD0,        0x2D0,         "RF_HMM_DIG_POT_1_CH_2 nominal"},
		{ RF_HMM_DIG_POT_2_CH_1,    0xD0,        0x0D0,         "RF_HMM_DIG_POT_2_CH_1 nominal"},
		{ RF_HMM_DIG_POT_2_CH_2,    0xD0,        0x2D0,         "RF_HMM_DIG_POT_2_CH_2 nominal"},
	};
    unsigned num_digipot_tests = sizeof(digipot_test_data)/sizeof(TEST_DIGIPOT);

    //Test Brick APIs
    printf("Testing Brick APIs:\n");

    //UTL_RFDIAG::GetFPGARevision(Brick)
    RegisterReadValue = RFDIAG.GetFPGARevision(Brick);
    printf("Reading Brick FPGA Revision: 0x%x\n",RegisterReadValue.GetScalarValue());
    if(0x8 == RegisterReadValue)
    {
        printf("  Test Passed!\n");
    }
    else
    {
        printf("  Test Failed! Expected Revision 0x08\n");
        return TM_FAIL;
    }
    
    //Test write/read to MSB test register 
    // WriteRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value)
    // ReadRegister (const UnsignedS& Brick, const UnsignedS& Address)
    printf("\nMSB Test register write/read test\n");
    for(int i=0; i<5;i++)
    {
        RegisterWriteValue = TestData[i];
        printf("   Pattern: 0x%x\n",RegisterWriteValue.GetScalarValue()); 
        RFDIAG.WriteRegister(Brick, 0x20, RegisterWriteValue);
        RegisterReadValue = RFDIAG.ReadRegister(Brick, 0x20, RegisterWriteValue);
        if(RegisterReadValue != RegisterWriteValue)
        {
            printf("  Test Failed! Wrote 0x%x, read 0x%x\n",  RegisterWriteValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
            return TM_FAIL;
        }
    }
    printf("   Test Passed!\n");
    
    //Read MSB temperature
    printf("\nMSB Read Temperature test\n");
    int slot = 227+Brick;
    RegReadFloatValue = SYSTEMDIAG.ReadTemperature(slot);
    printf("  MSB temperature Brick %d, slot %d: ", Brick.GetScalarValue() , slot); RegReadFloatValue.Print();
    
    //Test HMM Module APIs
    printf("\nTesting Module APIs:\n");
    
    for(UnsignedS Module = 1; Module <=4; ++Module)
    {
        BoolS hmmValid = false;
        
        hmmValid = RFDIAG.IsHmmValid(Brick, Module);
        printf("\n**** Hmm Module %d is %spresent *****\n",Module.GetScalarValue(), hmmValid?"":"not ");
        
        if(hmmValid)
        {
            printf("\nGetHmmCPLDRevision Test\n");
            RegisterReadValue = RFDIAG.GetHmmCPLDRevision(Brick, Module);
            printf("   CPLD revision 0x%x\n", RegisterReadValue.GetScalarValue());
            if(0x6 != RegisterReadValue)
            {
                printf("   Test Failed! Expected CPLD Rev 0x6\n");
                return TM_FAIL;
            }
            else
                printf("   Test Passed!\n");
                
            //WriteHmmTestRegister() & ReadHmmTestRegister()
            printf("\nWriteHmmTestRegister & ReadHmmTestRegister Tests\n");
            for(int i=0; i<5;i++)
            {
                RegisterWriteValue = TestData[i];
                printf("   Pattern: 0x%x\n",RegisterWriteValue.GetScalarValue()); 
                RFDIAG.WriteHmmTestRegister(Brick, Module, RegisterWriteValue);
                RegisterReadValue = RFDIAG.ReadHmmTestRegister(Brick, Module, RegisterWriteValue);
                if(RegisterReadValue != RegisterWriteValue)
                {
                    printf("    Test Failed! Wrote 0x%x, read 0x%x\n",  RegisterWriteValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }
            printf("   Test Passed!\n");

            //WriteHmmRegister() & ReadHmmRegister()
            printf("\nWriteHmmRegister & ReadHmmRegister Tests\n");
            for(int i=0; i<5;i++)
            {
                RegisterWriteValue = TestData[i];
                printf("   Pattern: 0x%x\n",RegisterWriteValue.GetScalarValue()); 
                RFDIAG.WriteHmmRegister(Brick, Module, RF32_REG_MOD_TEST, RegisterWriteValue);
                RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_TEST, RegisterWriteValue);
                if(RegisterReadValue != RegisterWriteValue)
                {
                    printf("    Test Failed! Wrote 0x%x, read 0x%x\n",  RegisterWriteValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }
            printf("   Test Passed!\n");

            //Power Enable
            printf("Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, RF32_REG_MOD_PWR_ENA, 0xFF);
            ExpectedValue = 0x55;
            RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_PWR_ENA, ExpectedValue);
            if(RegisterReadValue != ExpectedValue)
            {
                printf("    Power Enable Failed! Expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                return TM_FAIL;
            }

            //ReadHmmMonitor()
            printf("\nReadHmmMonitor Test:\n");
            ReadHmmMonitors(Brick, Module);
            
            //SetHmmIFDSA()
            printf("\nSetHmmIFDSA Test\n");
            for (int test_idx =0; test_idx<5; test_idx++)
            {
                printf("   %s\n", if_test_data[test_idx].title_dsa.c_str());
                RFDIAG.SetHmmIFDSA(Brick, Module, if_test_data[test_idx].dsa);

                //validate DSA Register
                ExpectedValue = if_test_data[test_idx].dsa_reg_value;
                RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_ATTEN, ExpectedValue);
                if(ExpectedValue != RegisterReadValue)
                {
                    printf("    Test Failed! DSA expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }
            
            //SetHmmIFFilter()
            printf("\nSetHmmIFFilter Test:\n");
            for (int test_idx =0; test_idx<4; test_idx++)
            {
                printf("   %s\n", if_test_data[test_idx].title_filter.c_str());
                RFDIAG.SetHmmIFFilter(Brick, Module, if_test_data[test_idx].filter);
                //validate
                ExpectedValue = if_test_data[test_idx].filter_reg_value;
                RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_IF_FILTER, ExpectedValue);
                if(ExpectedValue != RegisterReadValue)
                {
                    printf("    Test Failed! Expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }

            //SetHmmRcvIF
            printf("\nSetHmmRcvIF Test:\n");
            for (int test_idx =0; test_idx<5; test_idx++)
            {
                printf("   %s, %s\n", if_test_data[test_idx].title_filter.c_str(), if_test_data[test_idx].title_dsa.c_str());
                RFDIAG.SetHmmRcvIF(Brick, Module, if_test_data[test_idx].dsa, if_test_data[test_idx].filter);

                //validate DSA Register
                ExpectedValue = if_test_data[test_idx].dsa_reg_value;
                RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_ATTEN, ExpectedValue);
                if(ExpectedValue != RegisterReadValue)
                {
                    printf("    Test Failed! DSA expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }

                //validate IF Register
                ExpectedValue = if_test_data[test_idx].filter_reg_value;
                RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_IF_FILTER, ExpectedValue);
                if(ExpectedValue != RegisterReadValue)
                {
                    printf("    Test Failed! IF Filter expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }
            
            //SetHmmDigPot()
            printf("\nSetHmmDigPot Test:\n");
            for (int test_idx=0; test_idx<num_digipot_tests; test_idx++)
            {
                printf("   %s\n", digipot_test_data[test_idx].title.c_str());
                RFDIAG.SetHmmDigPot (Brick, Module, digipot_test_data[test_idx].DigiPot,digipot_test_data[test_idx].setting );
                //validate
                ExpectedValue = digipot_test_data[test_idx].digipot_reg_value;
                if(digipot_test_data[test_idx].DigiPot == RF_HMM_DIG_POT_1_CH_1 || digipot_test_data[test_idx].DigiPot == RF_HMM_DIG_POT_1_CH_2)
                    RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_DP1, ExpectedValue);
                else
                    RegisterReadValue = RFDIAG.ReadHmmRegister(Brick, Module, RF32_REG_MOD_DP2, ExpectedValue);
                
                if(ExpectedValue != RegisterReadValue)
                {
                    printf("    Test Failed! Expected 0x%x, read 0x%x\n",  ExpectedValue.GetScalarValue(), RegisterReadValue.GetScalarValue());
                    return TM_FAIL;
                }
            }

            //CalibrateHmmLO()
            printf("\nCalibrateHmmLO Test:\n");
            printf("   Powering On Brick %d, Module %d\n", Brick.GetScalarValue(),  Module.GetScalarValue());
            RFDIAG.WriteHmmRegister(Brick, Module, RF32_REG_MOD_PWR_ENA, 0xFF);
            RFDIAG.CalibrateHmmLO (Brick, Module);
            
            RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH1, MonitorWait);
            printf("   Hmm Module Monitor RF_HMM_LO_MON_CH1 reading: "); RegReadFloatValue.Print();
            if(RegReadFloatValue < 0.088 || RegReadFloatValue > 0.092)
            {
                printf("    HMM LO calibration failed CH1 ! Expected 90ma, read: "); RegReadFloatValue.Print();
                return TM_FAIL;
            }
            
            RegReadFloatValue = RFDIAG.ReadHmmMonitor(Brick, Module, UTL::RF_HMM_LO_MON_CH2, MonitorWait);
            printf("   Hmm Module Monitor RF_HMM_LO_MON_CH2 reading: "); RegReadFloatValue.Print();
            if(RegReadFloatValue < 0.088 || RegReadFloatValue > 0.092)
            {
                printf("    HMM LO calibration failed CH2 ! Expected 90ma, read: "); RegReadFloatValue.Print();
                return TM_FAIL;
            }

            //The Generic Module APIs take a physical module parameter as opposed to the logical module parameter used in the Hmm specific APIs
            //However, for HMM, since there should only be HMM modules present on an HMM Brick then Physical module and logical module should
            //be the same.
            
            
            //The generic module API functions operate on a Physical module # 
            // as opposed to a logical module number for the module specific APIs.
            // For HMM the modules map as follows:
            //    Logical #     Physical #
            //      1               2
            //      2               3
            //      3               5
            //      4               6

            UnsignedS physModule = Module+1;
            if(Module > 2) ++physModule;
     
            //DumpModule()
            printf("\nDumpModule Test\n");
            RFDIAG.DumpModule(Brick, physModule);
            
            
            //ResetModule()
            printf("\nResetModule Test\n");
            RFDIAG.ResetModule(Brick, physModule);
            
        } //end if HmmValid       

    }   //end module loop
    
    //HMM Cal Object
    printf("\nGetCalObject 'HMM' Test\n");
//    UTL_HMM_CAL_OBJECT* hmmCalObj = (UTL_HMM_CAL_OBJECT*)RFDIAG.GetCalObject("HMM");

    std::string serial("00000000");
    Core::Resource hmmRsrc("HMM");
    if (hmmRsrc.any()) {
        const Core::InstrumentId &instrId(hmmRsrc.getFirstResourceItem().getInstrInfo().getId());
        serial = instrId.serialNum();
    }
    std::string calObjectName = "HMM_" + serial;

    UTL_CAL_OBJECT* hmmCalObj = RFDIAG.GetCalObject(calObjectName);   // TODO:  Work with Wei Yu to update mod test
    if(NULL == hmmCalObj)
    {
        printf("    HMM Calibration object pointer is NULL\n"); 
        return TM_FAIL;
    }

    printf("\nGetPortList\n");
    RFCalPortFreqList* pCalPortFreqList;
    pCalPortFreqList = hmmCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_DISCONNECTED, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);
    
    printf("\nSetupCalObject: RF_CALIBRATION_FULL_CAL\n");
    PinML portList="RF32_9+RF32_11+RF32_13+RF32_15";
    BoolS calSetUpFlag = hmmCalObj->SetupCalObject(RF_CALIBRATION_FULL_CAL, portList, false, false);            

    DumpCalFactor(hmmCalObj, HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN);
    DumpCalFactor(hmmCalObj, HMM_HARMONIC_MEASURE_RF_PATH_GAIN);
    DumpCalFactor(hmmCalObj, HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN);
    DumpCalFactor(hmmCalObj, HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN);
    
    printf("Harmonic Measure Test\n");
    PinML msrPins="RF32_9";
    printf("Measure Pins are %svalid\n", msrPins.Valid()?"":"not ");

    if(msrPins.Valid())
    {
        FloatM1D digRdgsM1D(1);
        FloatM1D simsM1D;
        
	    RF.DefineSetup("harm_msr", msrPins, RF_MEASURE);
	    RF.ResolveSetup("harm_msr");
        RF.SelectSetup("harm_msr");
        
        printf("SetMeasureHarmonic 1.21GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 1.21e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureHarmonic 2.0GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 2.0e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureHarmonic 2.5GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 2.5e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureHarmonic 3.0GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 3.0e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureHarmonic 3.5GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 3.5e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureHarmonic 4.0GHz, 4th Harmonic\n");
        RF.SetMeasureHarmonic(msrPins, -7.0, 4.0e9, 4, 10e3, 64);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureUser -7.0 dB level, 4.0GHz fund freq, 10MHz LO Offset, LOW_PASS, 50MHz Filter, 4th Harmonic\n");
        RF.SetMeasureUser(msrPins, RF_REFLECTED, -7.0, 4.0e9, 10e6, RF_FILTER_LOW_PASS, 
                        50e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureUser -7.0 dB level, 4.0GHz fund freq, 10MHz LO Offset, LOW_PASS, 200MHz Filter, 4th Harmonic\n");
        RF.SetMeasureUser(msrPins, RF_REFLECTED, -7.0, 4.0e9, 10e6, RF_FILTER_LOW_PASS, 
                        200e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);

        printf("SetMeasureUser -7.0 dB level, 4.0GHz fund freq, 10MHz LO Offset, LOW_PASS, 800MHz Filter, 4th Harmonic\n");
        RF.SetMeasureUser(msrPins, RF_REFLECTED, -7.0, 4.0e9, 10e6, RF_FILTER_LOW_PASS, 
                        800e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	    RF.Prepare();
        RF.StartMeasure(msrPins);
        RF.ReadPower(msrPins, digRdgsM1D, simsM1D);
        
        RF.DeleteSetup("harm_msr");
    }

    return TM_PASS;
}
*/
