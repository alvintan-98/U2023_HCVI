#include <Unison.h>

#define DIG_N 8192
#define DIG_TEST_MEM_SIZE 262144*2*2/4 //1mword
//#define DIG_TEST_MEM_SIZE 262144 //256k
//#define DIG_TEST_MEM_SIZE 4096*4 //256k

enum SbType{ USB, LSB, DSB , CW};

void WriteDacRegister(unsigned bank, unsigned reg, unsigned data);
void connectDIGDAC(void);
void WriteDac(unsigned data);
void DoBBcal(void);

void initArrays(void);
void defineLoadAWGWaveforms(void); 
void TestSynthAdc(void);
void TestRecvAdc(void);
void TestSrcAdc(void);
void TestAwgAdc(void);
void SetupDigWaveform(void);
void DigMemTest(bool plot=true);
void ReadWaveformTest(void);
void DumpDigRegisters(void);
unsigned ReadDigCpin(unsigned reg);
void WriteDigCpin(unsigned reg, unsigned value);
void DigConnTest(void);
void IOTest(void);
void AwgMemoryTest(void);
void AWGDacTest(void);
void RFMeasureTest(FloatS MsrFreq, FloatS MsrLevel, PinM MsrPin , PinM SrcPin);
void RFMeasureTest_PinList(FloatS MsrFreq, FloatS MsrLevel, PinML MsrPins);
TMResultM RFSourceTest (FloatS freq, FloatS maxLevel, PinM SrcPin , PinM MsrPin);
void AWGDacTest(void);
void AwgBBtoDigIFTest(void);
void TestSrcPath(void);
void TestRecvPath(void);
void TestDigAdcCalDac(void);
void SetAwgDcOutput(FloatS VoltsIn, FloatS &VoltsOutI, FloatS &VoltsOutQ);
TMResultM RfApiChecker ( PinM SrcPin, PinM MsrPin );
TMResultM RfModulationLoopback ( PinM SrcPin, PinM MsrPin );
TMResultM RfLevelSweep ( PinM SrcPin, PinM MsrPin, FloatS test_freq, FloatS test_level_start, FloatS test_level_stop, FloatS step_size );
TMResultM RfTriggers ( PinM SrcPin, PinM MsrPin, FloatS test_freq, FloatS test_level );
TMResultM RfDigFeaturesCheck ( PinM SrcPin, PinM MsrPin );
void AdapterChooser(Adapterboard DMDx_Adapterboard, Adapterboard DMD_Adapterboard, Adapterboard XSeries_Adapterboard );

void ReadSVCableDataAndAverage( void );

extern PinM port1, port2, port3, port4;
extern PinML port13;
extern FloatM1D Idata;
extern FloatM1D Qdata;
extern FloatM1D DigData;
extern FloatM1D DigSimData;
extern BoolS IsCPIn;

using namespace std ;
