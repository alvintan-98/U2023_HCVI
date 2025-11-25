#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>
#include "rf/diag/RFDiag.h"

#define DIAG_TEST_PINS
#define DIAG_TEST_SET_SYSTEM
#define DIAG_TEST_FLASH
#define DIAG_TEST_TEMP
#define DIAG_TEST_DIG_POT
#define DIAG_TEST_DSA
#define DIAG_TEST_IFFILTER
#define DIAG_TEST_READ_MONITOR
#define DIAG_TEST_CALIBRATE_HMM_LO
#define DIAG_TEST_MODULE_SETUP
#define DIAG_TEST_REVISION
#define DIAG_TEST_CONFIGURATION
#define DIAG_TEST_MISC
#define DIAG_TEST_MEAS_INFO
#define DIAG_TEST_DEBUG

namespace {
        int hmmDebug() {
            static char * debugStr(::getenv("HMM_EUT_DEBUG"));
            int debug(0);
            if (debugStr != NULL)
                debug = std::atoi(debugStr);
            return debug;
        }

	PinML p1, p3, p5, p7;

        static const unsigned short SETUP_MODE_SOURCE(0x9);
        static const unsigned short SETUP_MODE_MEASURE(0x82);
        static const unsigned short SETUP_MODE_MEAS_EXTENDED(0x282);
        int setupNum(-1);
}

#ifdef DIAG_TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DiagPins)
{
	// display test
	printf("##### Pins ########################################################\n");
	
	// create pins
	p1 = "hmm1";
	CHECK(p1.Valid());
	p3 = "hmm3";
	CHECK(p3.Valid());
	p5 = "hmm5";
	CHECK(p5.Valid());
	p7 = "hmm7";
	CHECK(p7.Valid());
}
#endif

#ifdef DIAG_TEST_SET_SYSTEM
TEST(DiagSetSystem)
{
    // display test
	printf("##### SetSystem ########################################################\n");
    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);
}
#endif

#ifdef DIAG_TEST_FLASH
TEST(DiagFlash)
{
	printf("***************Flash Memory Testing*************\n");
    UnsignedS flashValue(0);
    RFDIAG.EraseFlash(RF_BRICK_3, RF_MODULE_1);
    RFDIAG.WriteFlash(RF_BRICK_3, RF_MODULE_1, 0x01, 0x00);
	if (hmmDebug()) std::cout<<"Wrote 0x00 to flash address 0x01 on brick 3, module 1"<<std::endl;

    flashValue = RFDIAG.ReadFlash(RF_BRICK_3, RF_MODULE_1, 0x01);
	if (hmmDebug()) std::cout<<"Read:"<<flashValue<<" from address 0x01 on brick 3 module 1"<<std::endl;

    CHECK_EQUAL(0, flashValue);
    RFDIAG.EraseFlash(RF_BRICK_3, RF_MODULE_1);
	if (hmmDebug()) std::cout<<"Erasing flash memory on brick 3 module 1"<<std::endl;
	
    CHECK_EQUAL(0, RFDIAG.ReadFlash(RF_BRICK_3, RF_MODULE_1, 0x01));

}
#endif // TEST_DIAG_FLASH

#ifdef DIAG_TEST_TEMP
TEST(DiagTemp)
{
    printf("##### MonitorTemp ########################################################\n");
    const FloatS temperatureOnePort(RFDIAG.ReadPortMonitor(RF_BRICK_3, RF_MODULE_2, RF_PORT_TEMP_1));
    if (hmmDebug()) std::cout << " temperatureOnePort: " << temperatureOnePort << std::endl;
    const FloatS temperatureTwoPort(RFDIAG.ReadPortMonitor(RF_BRICK_3, RF_MODULE_1, RF_PORT_TEMP_2));
    if (hmmDebug()) std::cout << " temperatureTwoPort: " << temperatureTwoPort << std::endl;
	const FloatS temperatureOneHmm(RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_CH1_TEMP));
	const FloatS temperatureTwoHmm(RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_CH2_TEMP));
}
#endif

#ifdef DIAG_TEST_DIG_POT
TEST(DiagDigPot)
{
	RFDIAG.SetPortDigPot(RF_BRICK_2, RF_MODULE_2, RF_PORT_DIG_POT_1_CH_1, 0.5);

	RFDIAG.SetPortDigPot(RF_BRICK_2, RF_MODULE_1, RF_PORT_DIG_POT_1_CH_2, 0.25);

	RFDIAG.SetPortDigPot(RF_BRICK_2, RF_MODULE_1, RF_PORT_DIG_POT_2_CH_1, 0.5);

	RFDIAG.SetPortDigPot(RF_BRICK_2, RF_MODULE_2, RF_PORT_DIG_POT_2_CH_2, -0.5);
}
#endif // TEST_DIAG_DIG_POT

#ifdef DIAG_TEST_DSA
TEST(DiagDSA)
{
    RFDIAG.SetIFDSA(RF_BRICK_3, 0, 1.5);
}
#endif

#ifdef DIAG_TEST_IFFILTER
TEST(DiagIFFilter)
{
	RFDIAG.SetHmmRcvIF(RF_BRICK_3, RF_MODULE_1, 0.5, RF_HMM_IF_FILTER_200MHz, 1);

	RFDIAG.SetHmmIFDSA(RF_BRICK_3, RF_MODULE_2, 0.5, 2);

	RFDIAG.SetHmmIFFilter(RF_BRICK_3, RF_MODULE_1, RF_HMM_IF_FILTER_BYPASS, 2);
}
#endif

#ifdef DIAG_TEST_READ_MONITOR
TEST(DiagReadMonitor)
{
	RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LO_MON_CH1, 0.1);
	if (hmmDebug()) std::cout << "RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LO_MON_CH1, 0.1): " << RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LO_MON_CH1, 0.1) << std::endl;

	RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_2, RF_HMM_CH1_TEMP, 0.5);
	if (hmmDebug()) std::cout << "RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_2, RF_HMM_CH1_TEMP, 0.5): " << RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_2, RF_HMM_CH1_TEMP, 0.5) << std::endl;

	RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_CH2_TEMP, 0.3);
	if (hmmDebug()) std::cout << "RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_CH2_TEMP, 0.3): " << RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_CH2_TEMP, 0.3) << std::endl;
  
	RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LNA_TEMP, 0.7);
	if (hmmDebug()) std::cout << "RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LNA_TEMP, 0.7): " << RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LNA_TEMP, 0.7) << std::endl;

	RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_3_0V_CH1_PWR, 1.5);
	if (hmmDebug()) std::cout << "RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_3_0V_CH1_PWR, 1.5): " << RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_3_0V_CH1_PWR, 1.5) << std::endl;


	FloatS monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_3, RF_HMM_RF_VOUT_CH2, 0.1);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 3 for VOUT_CH2"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_RF_VOUT_CH1, 0.0);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 1 for VOUT_CH1"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_2, RF_HMM_7_0V_CH1_PWR, 0.2);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 2 for 7V CH1 power"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_3, RF_HMM_7_0V_CH2_PWR, 0.15);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 3 for 7V CH2 power"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_5_0V_PWR, 0.11);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 1 for 5V"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_2, RF_HMM_3_3V_CH1_PWR, 0.17);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 2 for 3.3V CH1"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_3, RF_HMM_2_7V_CH2_PWR, 0.14);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 3 for 2.7V CH2"<<std::endl;

	monitorRead = RFDIAG.ReadHmmMonitor(RF_BRICK_3, RF_MODULE_1, RF_HMM_LO_MON_CH2, 0.04);
	if (hmmDebug()) std::cout<<"Read:"<<monitorRead<<" for brick 3 module 1 for LO CH2"<<std::endl;
}
#endif // DIAG_READ_MONITOR

#ifdef DIAG_TEST_CALIBRATE_HMM_LO
TEST(DiagCalHmmLo)
{
	RFDIAG.CalibrateHmmLO(RF_BRICK_3, RF_MODULE_1, 1);
	RFDIAG.CalibrateHmmLO(RF_BRICK_3, RF_MODULE_2, 2);

	RFDIAG.SetHmmDigPot(RF_BRICK_3, RF_MODULE_1, RF_HMM_DIG_POT_2_CH_1, 2);
}
#endif // DIAG_CALIBRATE_HMM_LO

#ifdef DIAG_TEST_MODULE_SETUP
TEST(DiagModuleSetup)
{
	RFDIAG.ResetModule(RF_BRICK_3, RF_MODULE_1);
	RFDIAG.ResetModule(RF_BRICK_3, RF_MODULE_2);

	RFDIAG.DumpModule(RF_BRICK_3, RF_MODULE_1);
	RFDIAG.DumpModule(RF_BRICK_3, RF_MODULE_2);
}
#endif // DIAG_TEST_MODULE_SETUP

#ifdef DIAG_TEST_REVISION
TEST(DiagTestRevision)
{
	printf("****************Revision Tests************\n");
	UnsignedS moduleCPLDRevision = RFDIAG.GetModuleCPLDRevision(RF_BRICK_3, RF_MODULE_1);
	if (hmmDebug()) std::cout<<"Module CPLD Revision for brick 3, module 1:"<<moduleCPLDRevision<<std::endl;

	UnsignedS module2CPLDRevision = RFDIAG.GetModuleCPLDRevision(RF_BRICK_3, RF_MODULE_2);
	if (hmmDebug()) std::cout<<"Module CPLD Revision for brick 3, module 2:"<<module2CPLDRevision<<std::endl;

	UnsignedS cpldRevision = RFDIAG.GetHmmCPLDRevision(RF_BRICK_3, RF_MODULE_1);
	if (hmmDebug()) std::cout<<"CPLD Revision for brick 3, module 1:"<<cpldRevision<<std::endl;

	UnsignedS cpldRevisionMod2 = RFDIAG.GetHmmCPLDRevision(RF_BRICK_3, RF_MODULE_2);
	if (hmmDebug()) std::cout<<"CPLD Revision for brick 3, module 2:"<<cpldRevisionMod2<<std::endl;


	UnsignedS fpgaRevision = RFDIAG.GetFPGARevision(RF_BRICK_3);
	if (hmmDebug()) std::cout<<"FPGA revision for brick 3:"<<fpgaRevision<<std::endl;

	RFDIAG.ProbeTestModule();

	RFDIAG.Dump(RF_BRICK_3);
}
#endif

TEST(DiagTestRegister)
{
	printf("********************Register Tests****************\n");
	RFDIAG.WriteModuleTestRegister(RF_BRICK_3, RF_MODULE_1, 0x5);
	if (hmmDebug()) std::cout<<"Wrote 0x5 to brick 3 module 1"<<std::endl;

	UnsignedS read05Result = RFDIAG.ReadModuleTestRegister(RF_BRICK_3, RF_MODULE_1, 0x5);
	if (hmmDebug()) std::cout<<"Read:"<<read05Result<<" from register 0x05"<<std::endl;

	UnsignedS read05TestReg = RFDIAG.ReadTestRegister(RF_BRICK_3, RF_MODULE_1, 0x5);
	if (hmmDebug()) std::cout<<"Read:"<<read05TestReg<<" from test register 0x05"<<std::endl;


	RFDIAG.WriteRegister(RF_BRICK_3, 0x2, 0x9);
	if (hmmDebug()) std::cout<<"Wrote 0x09 to register 0x02"<<std::endl;

	UnsignedS regRead05 = RFDIAG.ReadRegister(RF_BRICK_3, 0x2, 0x9);
	if (hmmDebug()) std::cout<<"Read:"<<regRead05<<"from register 0x02"<<std::endl;
	if (hmmDebug()) std::cout << "RFDIAG.ReadRegister(RF_BRICK_3, 0x2, 0x9): " << RFDIAG.ReadRegister(RF_BRICK_3, 0x2, 0x9) << std::endl;

	RFDIAG.WritePortTestRegister(RF_BRICK_3, RF_MODULE_2, 0xfe);
	if (hmmDebug()) std::cout<<"Wrote 0xfe to port test register on brick 3 module 2"<<std::endl;

	UnsignedS portTestRegRead = RFDIAG.ReadPortTestRegister(RF_BRICK_3, RF_MODULE_2);
	if (hmmDebug()) std::cout<<"Read:"<<portTestRegRead<<" from port test register on brick 3, module 2"<<std::endl;

	RFDIAG.WritePortRegister(RF_BRICK_3, RF_MODULE_1, 0x1, 0xff);
	if (hmmDebug()) std::cout<<"Wrote 0xff to port register 0x01 on brick 3 module 1"<<std::endl;

	UnsignedS portRegRead = RFDIAG.ReadPortRegister(RF_BRICK_3, RF_MODULE_2, 0x1);
	if (hmmDebug()) std::cout<<"Read:"<<portRegRead<<" from address 0x01 on brick 3 module 2"<<std::endl;

	RFDIAG.WriteHmmTestRegister(RF_BRICK_3, RF_MODULE_1, 0x7);
	if (hmmDebug()) std::cout<<"Wrote 0x07 to HMM test register on brick 3, module 1"<<std::endl;

	UnsignedS hmmTestRegRead = RFDIAG.ReadHmmTestRegister(RF_BRICK_3, RF_MODULE_2, 0x7);
	if (hmmDebug()) std::cout<<"Read:"<<hmmTestRegRead<<" from HMM test register on brick 3 module 2"<<std::endl;

	RFDIAG.WriteHmmRegister(RF_BRICK_3, RF_MODULE_1, 0x3, 0x7);
	if (hmmDebug()) std::cout<<"Wrote 0x07 to HMM register 0x03 on brick 3 module 1"<<std::endl;

	UnsignedS hmmRegRead = RFDIAG.ReadHmmRegister(RF_BRICK_3, RF_MODULE_2, 0x3, 0x7);
	if (hmmDebug()) std::cout<<"Read:"<<hmmRegRead<<" from address 0x03 on brick 3 module 2"<<std::endl;
}

#ifdef DIAG_TEST_CONFIGURATION
TEST(DiagConfig)
{
	printf("*****************************CONFIGURATION Properties****\n");
	BoolS isHb = RFDIAG.IsHummingbird();
	if (hmmDebug()) std::cout<<"IsHummingbird:"<<isHb.GetScalarValue()<<std::endl;

	int awgSlot = RFDIAG.GetAWGSlot(0);
	if (hmmDebug()) std::cout<<"First AWG Slot:"<<awgSlot<<std::endl;

	int numDigs = RFDIAG.GetNumDIGs();
	if (hmmDebug()) std::cout<<"Number of DIGs:"<<numDigs<<std::endl;

	int digSlot = RFDIAG.GetDIGSlot(0);
	if (hmmDebug()) std::cout<<"First DIG slot:"<<digSlot<<std::endl;

	int numBricks = RFDIAG.GetNumBricks();
	if (hmmDebug()) std::cout<<"Number of Bricks:"<<numBricks<<std::endl;

	int numGeneratorOptions = RFDIAG.GetNumGeneratorOptions();
	if (hmmDebug()) std::cout<<"Number of Generator options:"<<numGeneratorOptions<<std::endl;

	RFGeneratorM1D generatorIDs = RFDIAG.GetGeneratorID(p1);
	if (hmmDebug()) std::cout<<"Generator IDs for p1:"<<generatorIDs<<std::endl;

	double arr[2] = {1e6, 0};
	FloatS1D params = FloatS1D(arr);
	RFDIAG.SendGeneratorCommand(RF_GENERATOR_HMM, RF_GENERATOR_FREQUENCY_AND_LEVEL, params);
	if (hmmDebug()) std::cout<<"Sent 1e6 and 0 to generator for frequency and level, respectively"<<std::endl;

	StringS response = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_HMM);
	if (hmmDebug()) std::cout<<"Generator response is:\""<<response<<"\""<<std::endl;

	int brickSlot = RFDIAG.GetBrickSlot(RF_BRICK_3);
	if (hmmDebug()) std::cout<<"Slot for Brick 3:"<<brickSlot<<std::endl;

	int portCPLDRevision = RFDIAG.GetPortCPLDRevision(RF_BRICK_3, RF_MODULE_1);
	if (hmmDebug()) std::cout<<"CPLD Revision:"<<portCPLDRevision<<std::endl;

}
#endif // DIAG_TEST_CONFIGURATION

#ifdef DIAG_TEST_MEAS_INFO
TEST(DiagTestMeasInfo)
{
  RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_HMM_HARM, 8.0e6);
  if (hmmDebug()) std::cout << "RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_HMM_HARM, 8.0e6): " << RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_HMM_HARM, 8.0e6) << std::endl;
}
#endif

#ifdef DIAG_TEST_MISC
TEST(DiagTestMisc)
{
  RFDIAG.IsHmmValid(RF_BRICK_3, RF_MODULE_1);
  if (hmmDebug()) std::cout << "RFDIAG.IsHmmValid(RF_BRICK_3, RF_MODULE_1): " << RFDIAG.IsHmmValid(RF_BRICK_3, RF_MODULE_1) << std::endl;
  RFDIAG.GetSetupResolved();
  if (hmmDebug()) std::cout << "RFDIAG.GetSetupResolved(): " << RFDIAG.GetSetupResolved() << std::endl;

  RF.DefineSetup("setup", p1, RF_MEASURE_EXTENDED);
  RF.ResolveSetup("setup");
  RF.SelectSetup("setup");

  RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); 
  RFDIAG.UseNominalCalFactor(HMM_NOMINAL_CAL_FACTOR_ALL);
  
}
#endif

#ifdef DIAG_TEST_DEBUG
TEST(DiagTestDebug)
{
  RFDIAG.SetDebug( (UTL::RF_DEBUG)( RF_DEBUG_INFO | RF_DEBUG_TRACE ) );
  RFDIAG.SetDebug( UTL::RF_DEBUG_OFF );
}
#endif
