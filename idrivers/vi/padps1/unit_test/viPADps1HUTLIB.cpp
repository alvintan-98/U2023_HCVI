////////////////////////////////////////////////////////////////////////////////
//
// LTX-Credence 2016, Anthony Thongkham
// HUT for the PADPS1 driver
//
////////////////////////////////////////////////////////////////////////////////

#include "RunTimeData.hxx"
#include "Chicklet.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Xseries/derived/registers/PADPS1.h"

using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;

#define         FVMVTesting
#define         FVMVITesting
#define         FIMVITesting
#define         DelaySampleTesting
#define         ConnectTesting
#define         TriggerTesting
#define         TimeoutTesting
#define         SerialTesting
#define         SequenceTesting
#define         DCTestTesting
#define         ABUSTesting
#define         VMTesting
#define         AlarmsTesting
#define         InitializeTesting
#define         InitializeMeasureTesting
#define         ReadMeasureGangedTesting
#define         ForceRailTesting

#ifdef  WORKING_ON_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint( str )
#endif


namespace {
  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }
  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PADPS1_DEBUG");
    return debug;
  }
  static unsigned int hut_debug_code = 0;
  
  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }
};


// This HUT uses the UILB with the corresponding chicklet. The chicklet is 
// applicable to PADPS1.
//
// Load for pins 1, 3, 5, and 7:
// serie resistors: 806 + 806 + 402 = 2114 Ohms
// pallel resistors: 2114 || 1000 || 4020 || 2 || 1 || 4020 = 288 Ohms
const double rload(288.0);

// when connect LOCAL, the expected measurement is 80% from the calculated value using 288 Ohms
double const pcent(0.80);

////////////////////////////////////////////////////////////////////////////////
//
static string resourceName(PinM pin, SITE siteNo)
{
    char text[1024];
    const utl_PinSRec srec = UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0);
    if (srec.Valid()) sprintf(text, "Slot%d_%d", srec.GetBoardSlot(), srec.GetBoardChannel());
    else sprintf(text, "Null");
    return text;

}

////////////////////////////////////////////////////////////////////////////////
bool checkRegisterValue(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expected)
{
    bool pass = true;
    bool printHeader = true;
    set<int> slots;

    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                int slotNo = pinSrec.GetBoardSlot();
                if (slots.find(slotNo) == slots.end())
                {
                    slots.insert(slotNo);
                    reg.setResource(pinSrec.GetTesterBusResourceItem());
                    uint32_t value = (reg.read(regNo) & mask) >> offset;
                    uint32_t expectedValue = expected[siteNo][pinSrec.GetPinIndex()];
                    if (!isSim()) pass = (value == expectedValue);

                    const char* passFail[] = { "*F*", " P " };

                    if (!pass)
                    {
                        if (printHeader)
                        {
                            printf("%4s %-20s %6s %8s %6s\n", "slot", "register", "actual", "expected", "P/F");
                            printf("%4s %-20s %6s %8s %6s\n", "----", "--------", "------", "--------", "----");
                            printHeader = false;
                        }
                        printf("%4d %-20s 0x%04x   0x%04x %6s\n", slotNo, regName, value, expectedValue, passFail[pass]);
                    }
                }
            }
        }
    }
    if (!printHeader)
        printf("\n");
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
bool checkRegisterValue(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
{
    return checkRegisterValue(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
}


////////////////////////////////////////////////////////////////////////////////
#define  CHECK_REGISTER_VALUE(pins,reg,mask,offset,expected) CHECK(checkRegisterValue(pins, #reg,reg, mask, offset, expected))

// The chicklet cannot handle voltage higher than 12 V (or 4.75 V force) when using REMOTE_HIZ.
// When conn == VI_MODE_REMOTE_HIZ, the vforce cannot exceed 4.75 V.
// Since the resistors on the chicklet are not calibrated, vforce is limitted to 3.5 V
// if the connect mode is REMOTE_HIZ
double getIexpect(double vforce, VI_CONNECT_MODE conn, VI_CONNECT_MODE connDz)
{
    double iExpect(0.0);
    if (conn == VI_MODE_LOCAL && connDz == VI_MODE_LOCAL) {
        double const i1(vforce / 572.0);
        double const i2(vforce / 572.0);
        iExpect = i1 + i2;
        //std::cout << "getIexpect: vforce=" << vforce << " i1=" << i1 << " i2=" << i2 << " iExpect=" << iExpect << std::endl;
    } else if (conn == VI_MODE_REMOTE && connDz == VI_MODE_REMOTE) {
        double i1(vforce / 1190.0);
        double const actualVforce(806.0 * i1 + vforce);
        i1 += actualVforce / 806.0;
        double const i2 = actualVforce / 571;
        iExpect = i1 + i2;
        //std::cout << "getIexpect: vforce=" << vforce << " actualVforce=" << actualVforce << " i1=" << i1 << " i2=" << i2 << " iExpect=" << iExpect << std::endl;
    } else if (conn == VI_MODE_REMOTE_HIZ && connDz == VI_MODE_REMOTE) {
        double i1(vforce / 806.0);
        double const vSenseBack(i1 * 401.0); // this really is ground sense
        double const actualVforce(806.0 * i1 + vforce + vSenseBack);
        i1 += actualVforce / 806.0;
        double const i2(actualVforce / 571.0);
        iExpect = i1 + i2;
        //std::cout << "getIexpect: vforce=" << vforce << " actualVforce=" << actualVforce << " i1=" << i1 << " i2=" << i2 << " iExpect=" << iExpect << std::endl;
    }
    return iExpect;
}

struct test_values
{
    double  force; 
    double  force_range; 
    double  high_clamp; 
    double  low_clamp;
    double  measv_range; 
    double  measi_range; 
    double  measv_exp; 
    double  measv_accuracy; 
    double  measi_exp; 
    double  measi_accuracy;

    VICompensationTypeS comp;        
};

UTL::UTL_TIME UTL::TIME;

double const PADPS1_RAILV_MAX_HI(20.0); // 16V range
double const PADPS1_RAILV_MIN_HI(-5.0);
double const PADPS1_RAILV_MAX_LO(12.0); // 8V and 4V range
double const PADPS1_RAILV_MIN_LO(-5.0);

// Various accuracies in percent:
const double ACC1 = 0.05;
const double ACC2 = 0.15;
const double ACC3 = 0.25;
const double ACC4 = 0.50;
const double ACC5 = 0.80;

test_values FVMVTestValues[] = 
{
    {  1.9,  4, 200e-3, -200e-3,  4, 100e-3,  1.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME}, // Compensation value ignored
    { -1.9,  4, 200e-3, -200e-3,  4, 100e-3, -1.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    {  3.9,  4, 200e-3, -200e-3,  4, 100e-3,  3.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    { -0.9,  4, 200e-3, -200e-3,  4, 100e-3, -0.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    {  7.9,  8, 200e-3, -200e-3,  8, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    {  3.9,  8, 200e-3, -200e-3,  8, 100e-3,  3.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    { -1.9,  8, 200e-3, -200e-3,  8, 100e-3, -1.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    {  7.9,  8, 200e-3, -200e-3,  8, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    { 15.9, 16,    1.0,    -1.0, 16, 100e-3, 15.9, ACC3, 0, 0, VI_COMP_MIN_SETTLING_TIME}, // ci trimmed to 0.5A
    {  7.9, 16, 200e-3, -200e-3, 16, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    { -1.9, 16,   5e-1,   -5e-1, 16, 100e-3, -1.9, ACC3, 0, 0, VI_COMP_MIN_SETTLING_TIME},
    { 15.9, 16,    1.0,    -1.0, 16, 100e-3, 15.9, ACC3, 0, 0, VI_COMP_MIN_SETTLING_TIME}, // ci trimmed to 0.5A
    {  7.9, 16, 200e-3, -200e-3, 16, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_SETTLING_TIME},

    {  1.9,  4, 200e-3, -200e-3,  4, 100e-3,  1.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT}, // Compensation value valid
    { -1.9,  4, 200e-3, -200e-3,  4, 100e-3, -1.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {  3.9,  4, 200e-3, -200e-3,  4, 100e-3,  3.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    { -0.9,  4, 200e-3, -200e-3,  4, 100e-3, -0.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {  7.9,  8, 200e-3, -200e-3,  8, 200e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {  3.9,  8, 200e-3, -200e-3,  8, 100e-3,  3.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    { -1.9,  8, 200e-3,  -20e-3,  8, 100e-3, -1.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    {  7.9,  8, 200e-3, -200e-3,  8, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    { 15.9, 16,    1.0,    -1.0, 16, 100e-3, 15.9, ACC3, 0, 0, VI_COMP_MIN_OVERSHOOT}, // ci trimmed to 0.5A
    {  7.9, 16, 200e-3, -200e-3, 16, 100e-3,  7.9, ACC2, 0, 0, VI_COMP_MIN_OVERSHOOT},
    { -1.9, 16,   5e-1,   -5e-1, 16, 100e-3, -1.9, ACC3, 0, 0, VI_COMP_MIN_OVERSHOOT},
    { 15.9, 16,    1.0,    -1.0, 16, 100e-3, 15.9, ACC3, 0, 0, VI_COMP_MIN_OVERSHOOT}, // ci trimmed to 0.5A
};
const int numFVMVTestValues(sizeof(FVMVTestValues) / sizeof(FVMVTestValues[0]));

test_values FVMVIPinsValues[] = 
{
    { 1.0250,  4,  5e-2, -5e-2,  4,  10e-3,  1.0250, ACC3, 0, ACC4, VI_COMP_MIN_SETTLING_TIME}, // Compensation value ignored
    { 2.2500,  4,  5e-2, -5e-2,  4, 100e-3,  2.2500, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 3.7500,  4, 50e-2,-50e-2,  4, 100e-3,  3.7500, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 3.9000,  8, 50e-2,-50e-2,  8, 100e-3,  3.9000, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 4.7500,  8, 50e-2,-50e-2,  8, 100e-3,  4.7500, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 7.9000, 16, 50e-2,-50e-2, 16,   1e-1,  7.9000, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 8.7500, 16, 50e-2,-50e-2, 16,   1e-1,  8.7500, ACC2, 0, ACC3, VI_COMP_MIN_SETTLING_TIME},
       
    { 1.0250,  4,  5e-2, -5e-2,  4,  10e-3,  1.0250, ACC3, 0, ACC4, VI_COMP_MIN_OVERSHOOT}, // Compensation value valid
    { 2.2500,  4,  5e-2, -5e-2,  4, 100e-3,  2.2500, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 3.7500,  4,  5e-2, -5e-2,  4, 100e-3,  3.7500, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 3.9000,  8,  5e-2, -5e-2,  8, 100e-3,  3.9000, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 4.7500,  8,  5e-1, -5e-1,  8, 100e-3,  4.7500, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 7.9000, 16, 50e-2,-50e-2, 16,   1e-1,  7.9000, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 8.7500, 16, 50e-2,-50e-2, 16,   1e-1,  8.7500, ACC3, 0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 3.7500,  4,  5e-2, -5e-2,  4, 100e-3,  3.7500, ACC2, 0, ACC3, VI_COMP_MIN_OVERSHOOT},

    {  1.0331, 4,  20e-3, -20e-3,  4,  10e-3,   1.0331, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME}, // Compensation value ignored
    {  1.3310, 4, 200e-3,-200e-3,  4,  10e-3,   1.3310, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {  4.3100, 8, 200e-3,-200e-3,  4, 100e-3,   4.3000, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {  6.6200, 8, 200e-3,-200e-3,  8, 100e-3,   6.6200, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {  7.9000, 16, 50e-2, -50e-2, 16,   1e-1,   7.9000, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {  8.7500, 16, 50e-2, -50e-2, 16,   1e-1,   8.7500, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -0.6200, 4,  20e-3, -20e-3,  4,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -1.0331, 4,  20e-3, -20e-3,  4,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -0.6200, 8,  20e-3, -20e-3,  8,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -1.0331, 8,  20e-3, -20e-3,  8,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -0.6200,16,  20e-3, -20e-3, 16,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -1.0331,16,  20e-3, -20e-3, 16,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_SETTLING_TIME},

    {  1.0331, 4,   5e-2,  -5e-2,  4,  10e-3,   1.0331, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT}, // Compensation value valid
    {  1.3310, 4,   6e-2,  -6e-2,  4,  10e-3,   1.3310, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    {  4.3100, 8,   5e-2,  -5e-2,  4, 100e-3,   4.3100, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    {  5.3100, 8,   5e-2,  -5e-2,  8, 200e-3,   5.3100, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    {  7.6200,16, 500e-3,-500e-3,  8,   1e-1,   7.6200, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    {  8.2400,16, 500e-3,-500e-3, 16,   1e-1,   8.2400, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -1.0331, 4,  20e-3, -20e-3,  4,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -0.6200, 4,  20e-3, -20e-3,  4,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -1.0331, 4,  20e-3, -20e-3,  4,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -0.6200, 8,  20e-3, -20e-3,  8,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -1.0331, 8,  20e-3, -20e-3,  8,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -0.6200,16,  20e-3, -20e-3, 16,  10e-3,  -0.6200, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -1.0331,16,  20e-3, -20e-3, 16,  10e-3,  -1.0331, ACC2,  0, ACC3, VI_COMP_MIN_OVERSHOOT},
};
const int numFVMVIPinsValues(sizeof(FVMVIPinsValues ) / sizeof( FVMVIPinsValues[0]));

#if 1
test_values FVMVITrigPinsValues[] = 
{
    { 5.4,  8,     0.10,   -0.10,  8, 0.10,  5.4, ACC2,  5.4/rload, ACC5, VI_COMP_MIN_SETTLING_TIME}, // Compensation value ignored
    { 5.4,  8,     0.10,   -0.10,  8, 0.10,  5.4, ACC2,  5.4/rload, ACC5, VI_COMP_MIN_OVERSHOOT}, // Compensation value valid

    { 6.4,  8,   0.0115, -0.0115,  8, 0.10,  6.4, ACC2,  6.4/rload, ACC2, VI_COMP_MIN_SETTLING_TIME},
    {-1.4,  8,   0.0115, -0.0115,  8, 0.10, -1.4, ACC2, -1.4/rload, ACC2, VI_COMP_MIN_SETTLING_TIME},
    { 6.4,  8,   0.0115, -0.0115,  8, 0.10,  6.4, ACC2,  6.4/rload, ACC2, VI_COMP_MIN_OVERSHOOT},
    {-1.4,  8,   0.0115, -0.0115,  8, 0.10, -1.4, ACC2, -1.4/rload, ACC2, VI_COMP_MIN_OVERSHOOT}
};
const int numFVMVITrigPinsValues(sizeof(FVMVITrigPinsValues) / sizeof(FVMVITrigPinsValues[0]));
#endif

test_values FIMVIPinsValues[] = 
{
    {   8e-5, 10e-5,     4,   -2.0,  4, 10e-5,   8e-5*pcent*rload, ACC3,   8e-5, ACC3, VI_COMP_MIN_SETTLING_TIME}, // Compensation value ignored
    {   8e-4, 10e-4,     4,   -2.0,  4, 10e-4,   8e-4*pcent*rload, ACC2,   8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
    {   2e-3, 10e-3,     8,   -2.0,  8, 10e-3,   2e-3*pcent*rload, ACC2,   2e-3, ACC2, VI_COMP_MIN_SETTLING_TIME},
    {   2e-2,100e-3,    12,   -2.0, 16,100e-3,   2e-2*pcent*rload, ACC3,   2e-2, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {   8e-4, 10e-4,     4,   -2.0,  4, 10e-4,   8e-4*pcent*rload, ACC2,   8e-4, ACC2, VI_COMP_MIN_SETTLING_TIME},
    {   8e-5, 10e-5,     4,   -2.0,  4, 10e-5,   8e-5*pcent*rload, ACC3,   8e-5, ACC3, VI_COMP_MIN_OVERSHOOT}, // Compensation value valid
    {   8e-4, 10e-4,     4,   -2.0,  4, 10e-4,   8e-4*pcent*rload, ACC2,   8e-4, ACC2, VI_COMP_MIN_OVERSHOOT},
    {   2e-3, 10e-3,     8,   -2.0,  8, 10e-3,   2e-3*pcent*rload, ACC2,   2e-3, ACC2, VI_COMP_MIN_OVERSHOOT},
    {   2e-2,100e-3,    12,   -2.0, 16,100e-3,   2e-2*pcent*rload, ACC3,   2e-2, ACC3, VI_COMP_MIN_OVERSHOOT},

    // Clamps V - very inaccurate at the 2V range:
    {  10e-5, 10e-5, 0.331, -0.331,  4, 10e-5,  10e-5*pcent*rload, ACC3,  10e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
    {  10e-4, 10e-4, 3.310, -1.700,  4, 10e-4,  10e-4*pcent*rload, ACC2,  10e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { 2.4e-3, 10e-3, 1.250, -1.700,  8, 10e-3, 2.4e-3*pcent*rload, ACC2, 2.4e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {   4e-3, 10e-3, 8.000, -1.700,  8, 10e-3,   4e-3*pcent*rload, ACC2,   4e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
    { -10e-5, 10e-5, 0.331, -0.331,  4, 10e-5, -10e-5*pcent*rload, ACC3, -10e-5, ACC4, VI_COMP_MIN_SETTLING_TIME},
    { -10e-4, 10e-4, 3.310, -1.700,  4, 10e-4, -10e-4*pcent*rload, ACC2, -10e-4, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {-2.2e-3, 10e-3, 6.620, -2.000,  8, 10e-3,-2.2e-3*pcent*rload, ACC2,-2.4e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},
    {  -4e-3, 10e-3, 8.000, -1.700,  8, 10e-3,  -4e-3*pcent*rload, ACC2,-4.0e-3, ACC3, VI_COMP_MIN_SETTLING_TIME},

    {  10e-5, 10e-5, 0.331, -0.331,  4, 10e-5,  10e-5*pcent*rload, ACC3,  10e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
    {  10e-4, 10e-4, 3.310, -1.700,  4, 10e-4,  10e-4*pcent*rload, ACC2,  10e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
    { 2.4e-3, 10e-3, 1.250, -1.700,  8, 10e-3, 2.4e-3*pcent*rload, ACC2, 2.4e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
    {   4e-3, 10e-3, 8.000, -1.700,  8, 10e-3,   4e-3*pcent*rload, ACC2, 4.0e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
    { -10e-5, 10e-5, 0.331, -0.331,  4, 10e-5, -10e-5*pcent*rload, ACC3, -10e-5, ACC4, VI_COMP_MIN_OVERSHOOT},
    { -10e-4, 10e-4, 3.310, -1.700,  4, 10e-4, -10e-4*pcent*rload, ACC2, -10e-4, ACC3, VI_COMP_MIN_OVERSHOOT},
    {-2.2e-3, 10e-3, 6.620, -2.000,  8, 10e-3,-2.2e-3*pcent*rload, ACC2,-2.4e-3, ACC3, VI_COMP_MIN_OVERSHOOT},
    {  -4e-3, 10e-3, 8.000, -1.700,  8, 10e-3,  -4e-3*pcent*rload, ACC2,  -4e-3, ACC3, VI_COMP_MIN_OVERSHOOT}
};
const int numFIMVIPinsValues(sizeof(FIMVIPinsValues) / sizeof(FIMVIPinsValues[0]));

// Test to see if need to run the test without lb on or not.  
// if no lb then run only test with no lb need and exit, else run 
// LoadboardCheck test first to make sure corrected lb is on, and continue
bool isLoadboardOn(true);
TEST(IsLoadBoardOn)
{
    OpVar op_var = OpVar::Find("En_Loadboard");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            isLoadboardOn = false;
        else
            isLoadboardOn = true;
        std::cout << " LoadboardOn = " << isLoadboardOn <<std::endl;
    }
}

TEST(SPR185306_NOLOADBOARD)
{
    if (isLoadboardOn) {
        cout << endl << "Skipping TEST(SPR185306_NOLOADBOARD)" << endl;
        return;
    }
    
    PinML pins("pin1+pin2");

    VI.Initialize(pins);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Force(pins, VI_FORCE_V, 0.0_V, 1_V, 500_mA); // Masking this line ensures correct operation
    VI.Force(pins, VI_FORCE_I, -100_uA, 500_uA, 2_V, -2_V);
    VI.SetMeasureVRange(pins, 16_V);
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(10_ms);
    FloatM1D padps_Meas;
    double expectedVal(-2.0);
    VI.MeasureVAverage(pins, padps_Meas, 0.111_V);
    CHECK_CLOSE(expectedVal, padps_Meas, 0.3);
    std::cout << "PADPS Clamp Set at -2V, Measured Voltage = " << padps_Meas << std::endl;
    VI.Gate(pins, VI_GATE_OFF_LOZ); 
}


//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if (!isLoadboardOn) return;
    
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 1, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

TEST(ChickletOn)
{
    if (!isLoadboardOn) return;

        // Initialize chicklets
        //
    Chicklet*  pchick;  
    for (int crate = 0; crate < 4; crate++)
    {
        for (int crate_slot = 1; crate_slot <= 21; crate_slot++)
        {       
            pchick = new Chicklet(crate * 32 + crate_slot); 
            pchick->WritePort (0xFF); 
            delete pchick;
        }
    }

        // Set up test chicklet
        //
    PinML paDps1Pins("allPaDps1Pins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(paDps1Pins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort (IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;

}

TEST(EnableExtendedMode) 
{
    if (!isLoadboardOn) return;
    PinML pins("allPaDps1Pins");
    VI.SetRailsV (pins, 44 V, -4 V);
}

#ifdef  FVMVTesting
#if 1
TEST(FVMVAverageAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV average atomic split API test...\n");
    LTXC::Core::Resource rsrc("PADPS1");
    LTXC::Core::RegisterBus &rbus(rsrc.getRegisterBus());
    rbus.tracerMark("Begin FVMVAverageAtomicSplit");
    int idx;
    PinML pins("allPaDps1Pins");
    FloatM1D measres(pins.GetNumPins());
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

    /////////////////////////////////////////////
    //
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    //
    /////////////////////////////////////////////

    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1);

    // testing the GATE_OFF
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    pvalues = FVMVTestValues;
    VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);
    VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV(pins, pvalues->force, pvalues->force_range);
    VI.SetMeasureVRange(pins, pvalues->measv_range);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);        
    VI.ReadMeasureAverage(pins, measres, FloatM1D(pins.GetNumPins(), pvalues->measv_exp));
    double expect(0.0);
    CHECK_CLOSE(expect, measres, fabs(pvalues->force_range) * 0.15); // 15% of the range
    if (isDebug())
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(expect), measres);

    // testing the GATE_ON 
    VI.Gate(pins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; ++idx)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV(pins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        
        // Need to serialize pins and sites that are on the same board:
        VI.ClearMeasurements(pins);  
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);        
        VI.ReadMeasureAverage(pins, measres, FloatM1D(pins.GetNumPins(), pvalues->measv_exp));
        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV average atomic split API test" );
    rbus.tracerMark("End FVMVAverageAtomicSplit");
}
#endif

//#ifdef DEBUG

#if 1
TEST(FVMVAverageAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV average atomic API test...\n");

    int idx;
    FloatM1D measres;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV(pins, pvalues->force, pvalues->force_range);
        TIME.Wait(2000 usec);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        
        VI.MeasureVAverage(pins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV average atomic API test...\n");
}
#endif

#if 1
TEST(FVMVAverageComposite) 
//
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV average composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM1D measres(pins.GetNumPins());
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.Force(pins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        VI.ClearMeasurements(pins);          
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        
        VI.ReadMeasureAverage(pins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV average composite API test...\n");
}
#endif

#if 1
TEST(FVMVSamplesAtomic) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV samples atomic API test...\n");

    int idx;
    FloatM2D measres;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV(pins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange(pins, pvalues->measv_range);

        VI.MeasureVSamples(pins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV samples atomic API test...\n");

}
#endif

#if 1
TEST(FVMVSamplesAtomicSplit) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV samples atomic split API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measres(pins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 10);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceV(pins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        
        VI.ClearMeasurements(pins);          
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        VI.ReadMeasureSamples(pins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV samples atomic split API test...\n");

}
#endif

#if 1
TEST(FVMVSamplesComposite) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV samples composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measres(pins.GetNumPins(), 10);
    UnsignedM1D meascount(pins.GetNumPins());
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);

    for (idx = 0; idx < numFVMVTestValues; idx++)
    {
        pvalues = FVMVTestValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);

        // The I range is needed here for the correct settling time calculation:
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.Force(pins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        VI.ClearMeasurements(pins);          
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        
        TIME.Wait(50.4 usec);
        VI.ReadMeasureCount(pins, meascount, 10);
        VI.ReadMeasureSamples(pins, measres, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measv_exp, measres, fabs(pvalues->measv_exp) * pvalues->measv_accuracy);
        CHECK_EQUAL(10, meascount);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "FVMV samples composite API test...\n");
}
#endif
//#endif // DEBUG
#endif // end of FVMVTesting

#ifdef  FVMVITesting
#if 1
TEST(FVMVIAverageComposite) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI average composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");

    FloatM1D measresi(pins.GetNumPins());
    FloatM1D measresv(pins.GetNumPins());
    test_values *pvalues;
    int const connSize(3);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_REMOTE_HIZ};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
        VI.Gate(pins, VI_GATE_ON);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;
            // The chicklet cannot handle voltage higher than 12 V (or 4.75 force) when using REMOTE_HIZ.
            // To avoid intermittent fail, skip this test when connect mode is REMOTE_HIZ and vforce is bigger than 3.5 v
            if (conn == VI_MODE_REMOTE_HIZ && pvalues->force > 3.5)
                continue;

            VI.SetBandwidthV(pins, pvalues->comp, 0 uF);

            // The I range is needed here for the correct settling time calculation:
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.Force(pins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            TIME.Wait( 8 msec );

            // Need to serialize pins and sites that are on the same board:
            VI.ClearMeasurements(pins);
            Breakpoint("BeforeMeasure");
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measi_range, 10, 5.04 usec);        
            TIME.Wait(8 msec);

            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 10, 5.04 usec);        

            VI.ReadMeasureAverage(pins, measresi, pvalues->measi_exp);
            VI.ReadMeasureAverage(pins, measresv, pvalues->measv_exp);

            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));
            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
    EV_BreakPoint( "FVMVI average composite API test parallel...\n");
}
#endif

//#ifdef DEBUG

#if 1
TEST(FVMVIAverageAtomicSplit) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI average atomic split API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM1D measresi(pins.GetNumPins());
    FloatM1D measresv(pins.GetNumPins());
    test_values *pvalues;
    int const connSize(2);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
 
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureDelay(pins, 5.04 usec);
        VI.SetMeasureSamples(pins, 1);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;

            VI.SetBandwidthV(pins, pvalues->comp, 1 uF);

            // The I range is needed here for the correct settling time calculation:
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.ForceV(pins, pvalues->force, pvalues->force_range);
            VI.SetMeasureVRange(pins, pvalues->measv_range);
            VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            TIME.Wait( 8 msec );

            VI.ClearMeasurements(pins);          
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);        

            TIME.Wait (8 msec);
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);        

            VI.ReadMeasureAverage(pins, measresi, pvalues->measi_exp);

            VI.ReadMeasureAverage(pins, measresv, pvalues->measv_exp);

            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));
            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }

    EV_BreakPoint( "FVMVI average atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVIAverageAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI average atomic API test...\n");

    int idx;
    FloatM1D measresv;
    FloatM1D measresi;
    IntM1D alarms;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;
    int const connSize(2);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureDelay(pins, 5.04 usec);
        VI.SetMeasureSamples(pins, 1);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;

            VI.SetBandwidthV(pins, pvalues->comp, 1 uF);

            // The I range is needed here for the correct settling time calculation:
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.ForceV(pins, pvalues->force, pvalues->force_range);

            VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
            VI.SetMeasureVRange(pins, pvalues->measv_range);

            TIME.Wait( 8 msec );

            // Clear alarms:
            VI.ReadAlarms(pins);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            //      TIME.Wait( 15 msec );

            VI.MeasureIAverage(pins, measresi, pvalues->measi_exp);
            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));

            VI.MeasureVAverage(pins, measresv, pvalues->measv_exp);
            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
    EV_BreakPoint( "FVMVI average atomic API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI samples atomic API test...\n");

    int idx;
    FloatM2D measresv;
    FloatM2D measresi;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;
    int const connSize(2);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureDelay(pins, 5.04 usec);
        VI.SetMeasureSamples(pins, 10);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;

            VI.SetBandwidthV(pins, pvalues->comp, 1 uF);

            // The I range is needed here for the correct settling time calculation:
            //
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.ForceV(pins, pvalues->force, pvalues->force_range);
            VI.SetMeasureVRange(pins, pvalues->measv_range);
            VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            //
            TIME.Wait(8 msec);

            // Clear alarms:
            //
            VI.ReadAlarms(pins);

            VI.MeasureISamples(pins, measresi, pvalues->measi_exp);
            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));

            VI.MeasureVSamples(pins, measresv, pvalues->measv_exp);
            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));

            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }

    EV_BreakPoint( "FVMVI samples atomic API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesAtomicSplit) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI samples atomic split API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measresi(pins.GetNumPins(), 10);
    FloatM2D measresv(pins.GetNumPins(), 10);
    test_values *pvalues;
    int const connSize(2);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureDelay(pins, 5.04 usec);
        VI.SetMeasureSamples(pins, 10);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;

            VI.SetBandwidthV(pins, pvalues->comp, 1 uF);

            // The I range is needed here for the correct settling time calculation:
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.ForceV(pins, pvalues->force, pvalues->force_range);
            VI.SetMeasureVRange(pins, pvalues->measv_range);
            VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            TIME.Wait (8 msec);

            VI.ClearMeasurements(pins);          
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        

            TIME.Wait(50.4 usec);
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        

            VI.ReadMeasureSamples(pins, measresi, pvalues->measi_exp);
            VI.ReadMeasureSamples(pins, measresv, pvalues->measv_exp);

            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));
            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));

            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }

    EV_BreakPoint( "FVMVI samples atomic split API test...\n");
}
#endif

#if 1
TEST(FVMVISamplesComposite) 
{
    if (!isLoadboardOn) return;
    printf ("\nFVMVI samples composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measresi(pins.GetNumPins(), 10);
    FloatM2D measresv(pins.GetNumPins(), 10);
    test_values *pvalues;
    int const connSize(2);
    VI_CONNECT_MODE const conns[connSize]   = {VI_MODE_LOCAL, VI_MODE_REMOTE};
    VI_CONNECT_MODE const connDzs[connSize] = {VI_MODE_LOCAL, VI_MODE_REMOTE};

    for (int connIdx(0); connIdx < connSize; ++connIdx)
    {
        VI_CONNECT_MODE const conn(conns[connIdx]);
        VI_CONNECT_MODE const connDz(connDzs[connIdx]);
        VI.ForceV(pins, 0 V);
        VI.Connect(pins, VI_TO_DUT, conn);
        VI.ConnectDZ(pins, connDz);
        VI.Gate(pins, VI_GATE_ON);

        for (idx = 0; idx < numFVMVIPinsValues; idx++)
        {
            pvalues = FVMVIPinsValues + idx;

            VI.SetBandwidthV(pins, pvalues->comp, 1 uF);

            // The I range is needed here for the correct settling time calculation:
            VI.SetMeasureIRange(pins, pvalues->measi_range);
            VI.Force(pins, VI_FORCE_V, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

            // The following delay is needed because the load current slows down 
            // the output stage capacitor charge and the queued delays cannot
            // account for the load current. This affects mostly the low ranges.
            TIME.Wait(8 msec);

            VI.ClearMeasurements(pins);
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        
            TIME.Wait(50.4 usec);

            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        
            VI.ReadMeasureSamples(pins, measresi, pvalues->measi_exp);
            VI.ReadMeasureSamples(pins, measresv, pvalues->measv_exp);

            double const iexpect(getIexpect(pvalues->force, conn, connDz));
            CHECK_CLOSE(iexpect, measresi, fabs(iexpect * pvalues->measi_accuracy));
            CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));

            if (isDebug()) {
                IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
                IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(iexpect), measresi);
            }
        }
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }

    EV_BreakPoint( "FVMVI samples composite API test...\n");
}
#endif
//#endif // DEBUG
#endif // end of FVMVITesting

#ifdef  FIMVITesting
#if 1
TEST(FIMVIAverageAtomicSplit) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI average atomic split API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");

    FloatM1D measres(pins.GetNumPins());
    FloatM1D measresi(pins.GetNumPins());
    FloatM1D measresv(pins.GetNumPins());
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.ForceI(pins, pvalues->force, pvalues->force_range);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.SetClampsV(pins, pvalues->high_clamp, pvalues->low_clamp);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        VI.ClearMeasurements(pins);          
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);        

        TIME.Wait(5.04 usec);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);        

        VI.ReadMeasureAverage(pins, measresi, pvalues->measi_exp);

        VI.ReadMeasureAverage(pins, measresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  ::  ", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI average atomic split API test...\n");
}
#endif

//#ifdef DEBUG

#if 1
TEST(FIMVIAverageComposite) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI average composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM1D measresi(pins.GetNumPins());
    FloatM1D measresv(pins.GetNumPins());
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);

        // The V range is needed for the clamps.
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.Force(pins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        VI.ClearMeasurements(pins);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, pvalues->measi_range, 1, 5.04 usec);        
        TIME.Wait(5.04 usec);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, pvalues->measv_range, 1, 5.04 usec);        
        VI.ReadMeasureAverage(pins, measresi, pvalues->measi_exp);

        VI.ReadMeasureAverage(pins, measresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  :: ", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI average composite API test...\n");
}
#endif

#if 1
TEST(FIMVIAverageAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI average atomic API test...\n");

    int idx;
    FloatM1D measresv;
    FloatM1D measresi;
    IntM1D alarms;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.Force(pins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        // Clear alarms:
        VI.ReadAlarms(pins);

        VI.MeasureIAverage(pins, measresi, pvalues->measi_exp);
        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

        VI.MeasureVAverage(pins, measresv, pvalues->measv_exp);
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA  :: ", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI average atomic API test...\n");
}
#endif

#if 1
TEST(FIMVISamplesAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI samples atomic API test...\n");

    int idx;
    FloatM2D measresi;
    FloatM2D measresv;
    PinML pins("allPaDps1Pins");
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 10);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);
        VI.SetMeasureIRange(pins, pvalues->measi_range);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.SetClampsV(pins, pvalues->high_clamp, pvalues->low_clamp);
        VI.ForceI(pins, pvalues->force, pvalues->force_range);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        VI.MeasureISamples(pins, measresi, pvalues->measi_exp);
        VI.MeasureVSamples (pins, measresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI samples atomic API test...\n");
}
#endif

#if 1
TEST(FIMVISamplesAtomicSplit) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI samples atomic split API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measresi(pins.GetNumPins(), 10);
    FloatM2D measresv(pins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 10);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.Force(pins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        VI.ClearMeasurements(pins);          
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        

        TIME.Wait(50.4 usec);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        

        VI.ReadMeasureSamples(pins, measresi, pvalues->measi_exp);
        VI.ReadMeasureSamples(pins, measresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI samples atomic split API test...\n");
        
}
#endif

#if 1
TEST(FIMVISamplesComposite) 
{
    if (!isLoadboardOn) return;
    printf ("\nFIMVI samples composite API test...\n");

    int idx;
    PinML pins("allPaDps1Pins");
    FloatM2D measresi(pins.GetNumPins(), 10);
    FloatM2D measresv(pins.GetNumPins(), 10);

    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    for (idx = 0; idx < numFIMVIPinsValues; idx++)
    {
        pvalues = FIMVIPinsValues + idx;

        VI.SetBandwidthV(pins, pvalues->comp, 11 uF);

        // The V range is needed for the clamps.
        VI.SetMeasureVRange(pins, pvalues->measv_range);
        VI.Force(pins, VI_FORCE_I, pvalues->force, pvalues->force_range, pvalues->high_clamp, pvalues->low_clamp);

        // The queued delays in drivers do not apply to FI, hence this wait.
        TIME.Wait(15 msec);

        VI.ClearMeasurements(pins);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        

        TIME.Wait(50.4 usec);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        

        VI.ReadMeasureSamples(pins, measresi, pvalues->measi_exp);

        VI.ReadMeasureSamples(pins, measresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measresv);
        }
    }
    
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint( "FIMVI samples composite API test...\n");
}
#endif
//#endif // DEBUG
#endif // end of FIMVITesting

#ifdef  ConnectTesting
TEST(ConnectMode) 
{
    if (!isLoadboardOn) return;
    printf ("\nConnect mode and gate off test...\n");

    int idx;
    FloatM1D measres1;
    FloatM1D measres2;
    FloatM1D measres3;
    FloatM1D measres4;
    FloatM1D measres5;
    FloatM1D measres6;
    FloatM1D measres7;
    PinML pins("allPaDps1Pins");

    test_values iforceValues = {2e-3, 10e-3, 4, -2.0, 4, 10e-3, 2e-3*rload, ACC2, 2e-3, ACC2, VI_COMP_MIN_SETTLING_TIME};
    test_values vforceValues = {2.25, 4, 5e-2,-5e-2, 4, 100e-3, 2.25, ACC2, 2.25/rload, ACC2, VI_COMP_MIN_SETTLING_TIME};
    test_values *ipvalues = &iforceValues;
    test_values *vpvalues = &vforceValues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    VI.SetMeasureSamples(pins, 10);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetBandwidthV(pins, ipvalues->comp, 0.1 uF);

    // The V range is needed for the clamps.
    VI.SetMeasureVRange(pins, ipvalues->measv_range);
    VI.Force(pins, VI_FORCE_I, ipvalues->force, ipvalues->force_range, ipvalues->high_clamp, ipvalues->low_clamp);
    TIME.Wait(10 msec);
    VI.MeasureVAverage(pins, measres1, ipvalues->measv_exp);

    VI_CONNECT_MODE connDz(VI_MODE_REMOTE);
    VI.ConnectDZ(pins, connDz);
    TIME.Wait(10 msec);
    VI.MeasureVAverage (pins, measres2, ipvalues->measv_exp*pcent);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    TIME.Wait(10 msec);
    VI.MeasureVAverage(pins, measres3, ipvalues->measv_exp*pcent);

    VI.Gate(pins, VI_GATE_OFF_HIZ);
    TIME.Wait(10 msec);
    VI.MeasureVAverage(pins, measres4, 0);

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    TIME.Wait(10 msec);
    VI.MeasureVAverage(pins, measres5, 0);

    VI.Force(pins, VI_FORCE_I, 0.0, ipvalues->force_range, ipvalues->high_clamp, ipvalues->low_clamp);

    VI_CONNECT_MODE conn6(VI_MODE_REMOTE);
    VI.Connect(pins, VI_TO_DUT, conn6);
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(10 msec);

    VI.Force(pins, VI_FORCE_V, vpvalues->force, vpvalues->force_range, vpvalues->high_clamp, vpvalues->low_clamp);
    VI.SetMeasureIRange(pins, vpvalues->measi_range);
    TIME.Wait(10 msec);
    VI.MeasureIAverage(pins, measres6, 0);

    VI_CONNECT_MODE conn7(VI_MODE_REMOTE_HIZ);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    TIME.Wait(10 msec);
    VI.MeasureIAverage(pins, measres7, 0);
    
    CHECK_CLOSE(ipvalues->measv_exp, measres1, fabs(ipvalues->measv_exp * ipvalues->measv_accuracy));
    CHECK_CLOSE(ipvalues->measv_exp*pcent, measres2, fabs(ipvalues->measv_exp * ipvalues->measv_accuracy));
    CHECK_CLOSE(ipvalues->measv_exp*pcent, measres3, fabs(ipvalues->measv_exp * ipvalues->measv_accuracy));
    CHECK_CLOSE(0.0, measres4, fabs(0.05 * ipvalues->measv_range * ipvalues->measv_accuracy));
    CHECK_CLOSE(0.0, measres5, fabs(0.05 * ipvalues->measv_range * ipvalues->measv_accuracy));
    double const iexpect6(getIexpect(vpvalues->force, conn6, connDz));
    CHECK_CLOSE(iexpect6, measres6, fabs(iexpect6 * vpvalues->measi_accuracy));
    double const iexpect7(getIexpect(vpvalues->force, conn7, connDz));
    CHECK_CLOSE(iexpect7, measres7, fabs(iexpect7 * vpvalues->measi_accuracy));
    if (isDebug()) {    
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(ipvalues->measv_exp), measres1);
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(ipvalues->measv_exp*pcent), measres2);
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(ipvalues->measv_exp*pcent), measres3);
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0.0), measres4);
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0.0), measres5);
        IO.Print(IO.Stdout, "I Exp: %8.3fA, Meas: %8.3fA\n", FloatS(iexpect6), measres6);
        IO.Print(IO.Stdout, "I Exp: %8.3fA, Meas: %8.3fA\n", FloatS(iexpect7), measres7);
    }

    VI.Force(pins, VI_FORCE_V, 0.0, vpvalues->force_range, vpvalues->high_clamp, vpvalues->low_clamp);

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    EV_BreakPoint("Connect mode and gate off test...\n");
}
#endif // end of ConnectTesting

#ifdef  DelaySampleTesting
TEST(DelayAndSamples) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nMeasure delay and samples test...\n");

    FloatM2D measres;
    PinML pins("pin1");
    double vforce(1 V);

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 4095);

    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 0.01 uF);
    VI.SetMeasureIRange(pins, 100 mA);
    VI.SetClampsI(pins, 500 mA, -500 mA);
    VI.ForceV (pins, vforce);

    // Test min delay, max samples.
    VI.SetMeasureVRange(pins, 4 V);
    double timeout(4095 * 5.04 usec);
    TIME.StartTimer();
    VI.MeasureVSamples(pins, measres, vforce);
    if (!isSim()) {
        double stopTime(TIME.StopTimer());
        CHECK(stopTime > timeout);
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(vforce), measres);
            IO.Print(IO.Stdout, "stopTime: %8.3fsec, timeout: %8.3fsec\n", FloatS(stopTime), FloatS(timeout));
        }
    }
    CHECK_CLOSE(vforce, measres, 200 mV);

    // Test max delay
    VI.SetMeasureDelay(pins, 30 msec);
    VI.SetMeasureSamples(pins, 100);
    double const timeoutOri(VI.GetTimeout()); // store original timeout value
    double adjustPercent(1.2); // add 20 % of the timeout for faster CPU
    timeout = (100 * 30 msec) * adjustPercent; 
    VI.SetTimeout(timeout);
    measres.Resize(pins.GetNumPins(), 100);
    TIME.StartTimer();
    VI.MeasureVSamples(pins, measres, vforce);
    if (!isSim()) {
        double stopTime(TIME.StopTimer() * adjustPercent);
        CHECK(stopTime > timeout);
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(vforce), measres);
            IO.Print(IO.Stdout, "stopTime: %8.3fsec, timeout: %8.3fsec\n", FloatS(stopTime), FloatS(timeout));
        }
    }
    CHECK_CLOSE(vforce, measres, 200 mV);

    // Test max delay
    VI.SetMeasureDelay(pins, 60 msec);
    VI.SetMeasureSamples(pins, 50);
    timeout = (50 * 60 msec) * adjustPercent;
    VI.SetTimeout(timeout);
    measres.Resize(pins.GetNumPins(), 50);
    TIME.StartTimer();
    VI.MeasureVSamples(pins, measres, vforce);
    if (!isSim()) {
        double stopTime(TIME.StopTimer() * adjustPercent);
        CHECK(stopTime > timeout);
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(vforce), measres);
            IO.Print(IO.Stdout, "stopTime: %8.3fsec, timeout: %8.3fsec\n", FloatS(stopTime), FloatS(timeout));
        }
    }
    CHECK_CLOSE(vforce, measres, 200 mV);

    VI.SetTimeout(timeoutOri); // restore original timeout value
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);

    EV_BreakPoint( "Measure delay and samples test...\n");
}
#endif // end of DelaySampleTesting

#ifdef  TriggerTesting
#if 1
TEST(TriggersAtomicSplit) 
{
    if (!isLoadboardOn) return;
    printf("\nTriggers atomic split API test...\n");

    PinML pins("pin2");
    PinM trigpin("trigpin");

    FloatM2D startmeasresi(pins.GetNumPins(), 1000);
    FloatM2D startmeasresv(pins.GetNumPins(), 1000);
    FloatM2D stepmeasresi(pins.GetNumPins(), 10);
    FloatM2D stepmeasresv(pins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVITrigPinsValues;

    VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(pins, pvalues->measi_range);
    VI.ForceV(pins, pvalues->force, pvalues->force_range);
    VI.SetMeasureVRange(pins, pvalues->measv_range);
    VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);

    // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
    TIME.Wait(25 msec);

    // Test start trigger:
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");

    UnsignedM1D meascountval;
    VI.ClearMeasurements(pins);             

    // ReadMeasureSamples will decrement the measure fifo and accumulated measure samples
    for (int i = 0; i < 2; ++i) {
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        
        VI.ReadMeasureCount(pins, meascountval, 0);
        CHECK_EQUAL(0, meascountval);

        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 1000);
        CHECK_EQUAL(1000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 2000);
        CHECK_EQUAL(2000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 3000);
        CHECK_EQUAL(3000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 4000);
        CHECK_EQUAL(4000, meascountval);

        VI.ReadMeasureSamples(pins, startmeasresi, pvalues->measi_exp);
        VI.ReadMeasureSamples(pins, startmeasresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, startmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, startmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), startmeasresv);
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), startmeasresi);
        }

        VI.ReadMeasureSamples(pins, startmeasresi, pvalues->measi_exp);
        VI.ReadMeasureSamples(pins, startmeasresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, startmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, startmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), startmeasresv);
            IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), startmeasresi);
        }
    }

    // ClearMeasurements will reset the measure fifo and accumulated measure samples
    for (int i = 0; i < 2; ++i) {
        VI.ClearMeasurements(pins);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        
        VI.ReadMeasureCount(pins, meascountval, 0);
        CHECK_EQUAL(0, meascountval);

        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 1000);
        CHECK_EQUAL(1000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 2000);
        CHECK_EQUAL(2000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 3000);
        CHECK_EQUAL(3000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 4000);
        CHECK_EQUAL(4000, meascountval);
    }

    // InitializeMeasure will reset the measure fifo and accumulated measure samples
    for (int i = 0; i < 2; ++i) {
        VI.InitializeMeasure(pins);

        VI.SetMeasureSamples(pins, 1000);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        
        VI.ReadMeasureCount(pins, meascountval, 0);
        CHECK_EQUAL(0, meascountval);

        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 1000);
        CHECK_EQUAL(1000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 2000);
        CHECK_EQUAL(2000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 3000);
        CHECK_EQUAL(3000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 4000);
        CHECK_EQUAL(4000, meascountval);
    }

    // Test step trigger:
    VI.SetMeasureSamples(pins, 10);
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "MySyncRef1");

    VI.ClearMeasurements(pins);             
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        
    for (int idx = 1; idx <= 10; idx++)
    {
        SYS.GenerateTrigger(trigpin);
        TIME.Wait (5.04 usec);
        VI.ReadMeasureCount(pins, meascountval, idx);
        CHECK_EQUAL(idx, meascountval);
    }    

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    for (int idx = 11; idx <= 20; idx++)
    {
        SYS.GenerateTrigger(trigpin);
        TIME.Wait(5.04 usec);
        VI.ReadMeasureCount(pins, meascountval, idx);
        CHECK_EQUAL(idx, meascountval);
    }    

    VI.ReadMeasureSamples(pins, stepmeasresi, pvalues->measi_exp);
    VI.ReadMeasureSamples(pins, stepmeasresv, pvalues->measv_exp);

    CHECK_CLOSE(pvalues->measi_exp, stepmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp, stepmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
    if (isDebug()) {
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), stepmeasresv);
        IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), stepmeasresi);
    }

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef(trigpin);

    EV_BreakPoint("Triggers atomic split API test...\n");
}
#endif

//#ifdef DEBUG

#if 1
TEST(TriggersCompositeSplit) 
{
    if (!isLoadboardOn) return;
    printf ("\nTriggers composite split API test...\n");

    PinML pins("pin2");
    PinM trigpin("trigpin");

    FloatM2D startmeasresi(pins.GetNumPins(), 1000);
    FloatM2D startmeasresv(pins.GetNumPins(), 1000);
    FloatM2D stepmeasresi(pins.GetNumPins(), 10);
    FloatM2D stepmeasresv(pins.GetNumPins(), 10);
    test_values *pvalues;

    VI.ForceV(pins, 0 V);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVITrigPinsValues;

    VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(pins, pvalues->measi_range);
    VI.ForceV(pins, pvalues->force, pvalues->force_range);
    VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);

    // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
    TIME.Wait(25 msec);

    // Test start trigger:
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");

    // Need to serialize pins and sites that are on the same board:
    UnsignedM1D meascountval;
    VI.ClearMeasurements(pins);             

    // ReadMeasureSamples will decrement the measure fifo and accumulated measure samples
    for (int i = 0; i < 2; ++i) {
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 1000, 5.04 usec);        
        VI.ReadMeasureCount(pins, meascountval, 0);
        CHECK_EQUAL(0, meascountval);

        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 1000);
        CHECK_EQUAL(1000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 2000);
        CHECK_EQUAL(2000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 1000, 5.04 usec);
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 3000);
        CHECK_EQUAL(3000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 4000);
        CHECK_EQUAL(4000, meascountval);

        VI.ReadMeasureSamples(pins, startmeasresi, pvalues->measi_exp);
        VI.ReadMeasureSamples(pins, startmeasresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, startmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, startmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));

        VI.ReadMeasureSamples(pins, startmeasresi, pvalues->measi_exp);
        VI.ReadMeasureSamples(pins, startmeasresv, pvalues->measv_exp);

        CHECK_CLOSE(pvalues->measi_exp, startmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
        CHECK_CLOSE(pvalues->measv_exp, startmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
    }

    // ClearMeasurements will reset the measure fifo and accumulated measure samples
    for (int i = 0; i < 2; ++i) {
        VI.ClearMeasurements(pins);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 1000, 5.04 usec);        
        VI.ReadMeasureCount(pins, meascountval, 0);
        CHECK_EQUAL(0, meascountval);

        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 1000);
        CHECK_EQUAL(1000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 2000);
        CHECK_EQUAL(2000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 1000, 5.04 usec);
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 3000);
        CHECK_EQUAL(3000, meascountval);

        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);        
        SYS.GenerateTrigger(trigpin);
        CHECK_EQUAL(false, VI.Wait(pins));
        VI.ReadMeasureCount(pins, meascountval, 4000);
        CHECK_EQUAL(4000, meascountval);
    }

    // Test step trigger:
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "MySyncRef1");

    VI.ClearMeasurements(pins);             
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, pvalues->measi_range, 10, 5.04 usec);        

    for (int idx = 1; idx <= 10; idx++)
    {
        SYS.GenerateTrigger(trigpin);
        TIME.Wait(5.04 usec);
        VI.ReadMeasureCount(pins, meascountval, idx);
        CHECK_EQUAL(idx, meascountval);
    }    

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 10, 5.04 usec);        
    for (int idx = 11; idx <= 20; idx++)
    {
        SYS.GenerateTrigger(trigpin);
        TIME.Wait(5.04 usec);
        VI.ReadMeasureCount(pins, meascountval, idx);
        CHECK_EQUAL(idx, meascountval);
    }    

    VI.ReadMeasureSamples(pins, stepmeasresi, pvalues->measi_exp);
    VI.ReadMeasureSamples(pins, stepmeasresv, pvalues->measv_exp);

    CHECK_CLOSE(pvalues->measi_exp, stepmeasresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    CHECK_CLOSE(pvalues->measv_exp, stepmeasresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);

    EV_BreakPoint("Triggers composite split API test...\n");
}
#endif
//#endif // DEBUG
#endif // end of TriggerTesting

#ifdef  TimeoutTesting
TEST(Timeout) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
//
{
    if (!isLoadboardOn) return;
    printf ("\nTimeout test...\n");

    PinML pins("allPaDps1Pins");
    PinM  trigpin("trigpin");
    FloatM2D measres(pins.GetNumPins(), 1000);
    test_values *pvalues;

    VI.ForceV(pins, 0 V);

/////////////////////////////////////////////
//
    VI.Disconnect(pins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
//
/////////////////////////////////////////////

    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04 usec);
    VI.SetMeasureSamples(pins, 1000);
    UnitTestSetupObjects setupObjects("MySyncTable");
    SYS.ConnectSyncRef(trigpin, "MySyncRef1");

    pvalues = FVMVTestValues;
        
    VI.SetBandwidthV(pins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(pins, pvalues->measi_range);
    VI.SetClampsI(pins, pvalues->high_clamp, pvalues->low_clamp);
    VI.ForceV(pins, pvalues->force, pvalues->force_range);
    double const timeoutOri(VI.GetTimeout()); // store original timeout value
    double timeout(500 msec);
    VI.SetTimeout(timeout);
    
    // Test start trigger:
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");

    VI.ClearMeasurements(pins);          
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, pvalues->measv_range, 1000, 5.04 usec);

    TIME.StartTimer();
    CHECK_EQUAL(!isSim(), VI.Wait(pins));
    if (isSim())
      CHECK(timeout > TIME.StopTimer());
    else
      CHECK_CLOSE(timeout, TIME.StopTimer(), timeout * 0.2);

    VI.ReadMeasureSamples(pins, measres, 0.0);
    CHECK_EQUAL(0.0, measres);

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.ForceV(pins, 0 V);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    VI.SetTimeout(timeoutOri); // restore original timeout value

    EV_BreakPoint( "Timeout test...\n");
}
#endif // end of TimeoutTesting

#ifdef  SerialTesting
#if 1
TEST(SerialAverageAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nSerial average atomic API test...\n");

    int idx;
    FloatM1D measresv;
    FloatM1D measresi;
    PinML highpins("pin2");

    test_values localValues = { 5.4,  8, 0.10,   -0.10,    8, 0.10,  5.4, ACC2, 5.4/rload, ACC4, VI_COMP_MIN_OVERSHOOT};
    test_values *pvalues = &localValues;

    VI.ForceV (highpins, 0 V);
    VI.Connect(highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(highpins, VI_GATE_ON);
    VI.SetMeasureDelay(highpins, 5.04 usec);
    VI.SetMeasureSamples(highpins, 10);
    VI.SetMeasureMethod(MEASURE_SERIAL);

    VI.SetBandwidthV(highpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(highpins, pvalues->measi_range);
    VI.ForceV(highpins, pvalues->force, pvalues->force_range);

    VI.SetMeasureVRange(highpins, pvalues->measv_range);
    VI.SetClampsI(highpins, pvalues->high_clamp, pvalues->low_clamp);

    // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
    TIME.Wait(25 msec);

    VI.MeasureIAverage(highpins, measresi, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measresi, fabs(pvalues->measi_exp * pvalues->measi_accuracy));

    VI.MeasureVAverage(highpins, measresv, pvalues->measv_exp);
    CHECK_CLOSE(pvalues->measv_exp, measresv, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
    if (isDebug()) {
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV  :: ", FloatS(pvalues->measv_exp), measresv);
        IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measresi);
    }

    VI.Gate(highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect(highpins);
    VI.SetMeasureMethod(MEASURE_PARALLEL);

    EV_BreakPoint("Serial average atomic API test...\n");
}
#endif

#if 1
TEST(SerialSamplesAtomic) 
{
    if (!isLoadboardOn) return;
    printf ("\nSerial samples atomic API test...\n");

    int idx;
    FloatM2D measres;
    PinML highpins("pin2");

    test_values *pvalues;

    VI.ForceV(highpins, 0 V);
    VI.Connect(highpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(highpins, VI_GATE_ON);
    VI.SetMeasureDelay(highpins, 5.04 usec);
    VI.SetMeasureSamples(highpins, 10);
    VI.SetMeasureMethod(MEASURE_SERIAL);

    pvalues = FVMVITrigPinsValues;

    VI.SetBandwidthV(highpins, pvalues->comp, 0.01 uF);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(highpins, pvalues->measi_range);
    VI.ForceV(highpins, pvalues->force, pvalues->force_range);
    VI.SetMeasureVRange(highpins, pvalues->measv_range);
    VI.SetClampsI(highpins, pvalues->high_clamp, pvalues->low_clamp);

    // The following delay is needed because the load current slows down 
    // the output stage capacitor charge and the queued delays cannot
    // account for the load current. This affects mostly the low ranges.
    TIME.Wait(25 msec);

    VI.MeasureISamples(highpins, measres, pvalues->measi_exp);
    CHECK_CLOSE(pvalues->measi_exp, measres, fabs(pvalues->measi_exp * pvalues->measi_accuracy));
    if (isDebug())
        IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(pvalues->measi_exp), measres);

    VI.MeasureVSamples(highpins, measres, pvalues->measv_exp);
    CHECK_CLOSE(pvalues->measv_exp, measres, fabs((pvalues->measv_exp) * pvalues->measv_accuracy));
    if (isDebug())
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(pvalues->measv_exp), measres);

        
    VI.Gate(highpins, VI_GATE_OFF_LOZ);
    VI.Disconnect(highpins);
    VI.SetMeasureMethod(MEASURE_PARALLEL);

    EV_BreakPoint("Serial samples atomic API test...\n");
}
#endif
#endif // end of SerialTesting

#ifdef ABUSTesting
TEST(ABUSConnection)
{
  if (!isLoadboardOn) return;
  printf("\nTesting ABUS connection...\n");
  LTXC::Core::Resource rsrc("PADPS1");
  LTXC::Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("Begin ABUSConnection");

  PinM pinDmm("pinDmm");
  PinM pin1("pin1");
  PinM pin2("pin2");
  PinML pin12("allPaDps1Pins");

  VI.Initialize(pin12); // should not need this if previous tests clean themselves up

  // Setup source:
rbus.tracerMark("Setup source");
  FloatM rangei(50 uA);
  rangei[SITE_2]= 5 mA;
  VI.SetMeasureIRange(pin1, rangei);
  VI.SetClampsI(pin1, rangei);
  VI.Gate(pin1, VI_GATE_ON);
  FloatM forcev(1.5 V);
  forcev[SITE_2]= 5 V;
  VI.ForceV(pin1, forcev);

  FloatM forcei(20 uA);
  forcei[SITE_2]= 1 mA;
  VI.ForceI(pin2, forcei);
  VI.SetClampsV(pin2, 6 V, -2 V);
  VI.Gate(pin2, VI_GATE_ON);

  // Setup dmm
  DMM.Initialize(pinDmm);
  DMM.SetMeasureMode(pinDmm, DMM_MODE_MEASURE_V);
  DMM.SetMeasureSamples(pinDmm, 10);
 
  // Connect cal bus - pin to DVM ---------------------------------- 
rbus.tracerMark("SYS.Connect pin1 - dmm MV");
  Sites sitesSaved = ActiveSites;
  for (SiteIter siter = sitesSaved.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites(*siter);
if (isDebug())
  std::cout<<"SITE_"<<(*siter)<<"\nSYS.Connect pin1 - dmm MV"<<std::endl;
    SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin1));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin12));

    // Do a DVM measure:
rbus.tracerMark(" dmm measure");
    FloatM res;
    double forcevExp(forcev[*siter]);
    DMM.Measure(pinDmm, 6.0 V, 0.0001 V, res, forcevExp);
    CHECK_CLOSE(forcevExp, res, forcevExp * ACC2);
    if (isDebug())
      IO.Print(IO.Stdout, "V Exp: %8.4fV,   Meas: %8.4fV\n", FloatS(forcevExp), res);
                
rbus.tracerMark(" SYS.Disconnect");
    SYS.Disconnect(pin1, pinDmm);
    CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pin1));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin12));

    // Measure disconnected:
//rbus.tracerMark(" dmm measure disconnected");
    //DMM.Measure(pinDmm, 1 V, 0.0001 V, res, 0 V);
    //CHECK_CLOSE(0 V, res, 0.2 V);
    //IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(0 V), res);
  }

    // Cal bus: pin to pin local ------------------------------------
rbus.tracerMark("SYS.Connect pin1 - calbus - pin2");
  VI.ForceV(pin1, 0 V);
  for (SiteIter siter = sitesSaved.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites(*siter);
if (isDebug())
  std::cout<<"SITE_"<<(*siter)<<"SYS.Connect pin1 - calbus - pin2"<<std::endl;
    SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin12));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin12));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin12));

    // Do a measure:
rbus.tracerMark(" measi");
    VI.StartMeasure(pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, rangei, 1, 5.04 usec);
    CHECK_EQUAL(false, VI.Wait(pin1));
    FloatM res;
    double forceiExp(forcei[*siter]);
    VI.ReadMeasureAverage(pin1, res, -forceiExp);
    CHECK_CLOSE(-forceiExp, res, forceiExp * ACC2);
    if (isDebug())
      IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(-forceiExp), res);

//rbus.tracerMark(" Gate off");
//    VI.Gate(pin12, VI_GATE_OFF_LOZ);
rbus.tracerMark(" SYS.Disconnect");
    SYS.Disconnect(pin1, pin2); 
    CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pin12));

    // Measure disconnected:
rbus.tracerMark(" measi disconnected");
    VI.StartMeasure(pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, rangei, 1, 5.04 usec);
    CHECK_EQUAL(false, VI.Wait(pin1));
    VI.ReadMeasureAverage(pin1, res, 0 mA);
    CHECK_CLOSE(0 mA, res, 0.2 mA);
    if (isDebug())
      IO.Print(IO.Stdout, "I Exp: %10.6fA, Meas: %10.6fA\n", FloatS(0 mA), res);
//rbus.tracerMark(" Gate on");
//    VI.Gate(pin12, VI_GATE_ON);
  }

  RunTime.SetActiveSites(*(sitesSaved.Begin()));

  // SITE_1: Connect pin1 to abus to ovi1 -------------------------- 
  // cannot connect pin to pin of same board via abus (pins must be on different boards connected to single abus)
if (isDebug())
  std::cout<<"SITE_1\nSYS.Connect pin1 - abus - ovi1"<<std::endl;
rbus.tracerMark("SITE_1 SYS.Connect pin1 - abus - ovi1");
  PinM ovi1("ovi1");
  VI.ForceV(pin1, forcev);
  VI.Gate(ovi1, VI_GATE_ON);
rbus.tracerMark("pin1 - ovi1");
  SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, ovi1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin1));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1));
  TIME.Wait(10 msec);
  // Do measure:
  FloatM res;
  double forceExp(forcev[*(sitesSaved.Begin())]);
rbus.tracerMark(" ovi measure");
  VI.MeasureVAverage(ovi1, res, forceExp);
  CHECK_CLOSE(forceExp, res, forceExp * ACC2);
  if (isDebug())
    IO.Print(IO.Stdout, "V Exp: %8.4fV,   Meas: %8.4fV\n", FloatS(forceExp), res);
  VI.Gate(ovi1, VI_GATE_OFF_LOZ);

rbus.tracerMark(" SYS.DisconnectAll");
  SYS.DisconnectAll();
  CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pin1));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin1));

  // Cal bus: pin to pin local 20V railV ------------------------------------
/* R16V tests:
pin1 (source) to pin2 (load) via calbus site 1 only
FV(pin2, 0V, 8V)
FV(pin1, 4V, 16V, +-0.6A)
MI(pin12) <- <0.5A

FI(pin1, 0.5, 2)
MI(pin12) <- 0.5A

FV(pin1, 4V, 8V)
MI(pin12) <- 0.6A

FV(pin12, 0V, 8V, +-2)
*/
if (isDebug())
  std::cout<<"SITE_1\nSYS.Connect pin1 - pin2 20V railV"<<std::endl;
rbus.tracerMark("SITE_1 SYS.Connect pin1 - pin2 20V railV");
  // Setup source:
  VI.ForceV(pin2, 0 V, 8 V);

  // connect
rbus.tracerMark(" SYS.Connect pin1 - calbus - pin2");
  SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
              pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin12));

  VI.Force(pin1, VI_FORCE_V, 4 V, 16 V, 0.6 A);
  TIME.Wait(10 msec);
  forceExp = 0.5;
rbus.tracerMark(" measi clamped");
  VI.MeasureIAverage(pin1, res, forceExp);
  CHECK(forceExp > res);

  VI.ForceI(pin1, 0.5 A);
  TIME.Wait(10 msec);
  VI.MeasureIAverage(pin1, res, forceExp);
  CHECK_CLOSE(forceExp, res, forceExp * ACC2);

  VI.ForceV(pin1, 4 V, 8 V);
  TIME.Wait(10 msec);
  forceExp = 0.7 A;
  VI.MeasureIAverage(pin1, res, forceExp);
  CHECK_CLOSE(forceExp, res, forceExp * ACC2);

rbus.tracerMark(" SYS.Disconnect");
  SYS.Disconnect(pin1, pin2); 
  CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pin12));

  // ABUS bus: pin to pin remote/vm ---------------------------------------
  {
    if (isDebug())
      printf("SITE_1\nTest SYS_VI_MODE_VM connection. ..\n");
    PinML oviPin("ovi1");
    PinML pins = oviPin + pin1;

    VI.Initialize(pins);

    SYS.Connect(oviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM);
    CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin1));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pin1));
    CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(oviPin));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(oviPin));

    VI.SetInvalidMeasureValue(pins, NAN);
    VI.Gate(oviPin, VI_GATE_ON);
    VI.SetMeasureSamples(pins, 8);
    VI.SetMeasureIRange(pins, 5 mA);
    VI.SetMeasureVRange(pins, 8.0);

    int numPins = pins.GetNumPins();
    for (double v = -1.5; v <= 4.00; v += 1.0)
    {
      IntM1D alarms;
      FloatM1D iAverage;
      FloatM1D vAverage;

      VI.ForceV(oviPin, v, 8.0);
      VI.ReadAlarms(pins);
      TIME.Wait(0.01);

      VI.ClearMeasurements(pins);
      VI.MeasureIAverage(pins, iAverage, 0.0001);
      VI.ClearMeasurements(pins);
      VI.MeasureVAverage(pins, vAverage, 0.0001);

      VI.ReadAlarms(pins);
      alarms = VI.ReadAlarms(pins);

      if (isDebug())
      {
        printf("\n %-12s%6s%14s%14s%14s%10s\n", "pin", "site", "vForce", "vAverage", "iAverage", "Alarms");
        printf(" %-12s%6s%14s%14s%14s%10s\n", "---", "----", "------", "--------", "--------", "------");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
          SITE siteNo = it.GetValue();

          for (int pinNo = 0; pinNo < numPins; pinNo++)
          {
            printf(" %-12s%6d%14.6g%14.6g%14.6g%10x\n", (const char*) pins[pinNo].GetName(), siteNo,
                   (double) v, (double) vAverage[siteNo][pinNo], (double) iAverage[siteNo][pinNo],
                   (int) alarms[siteNo][pinNo]);
          }
          printf("\n");
        }
      }
      CHECK_CLOSE(v, vAverage, fabs(v * 0.1));
      // check that current doesn't flow.
      CHECK_CLOSE(0, iAverage, 0.1 mA);
    }
    SYS.Disconnect(pin1, pin2);
    VI.Initialize(pins);
  }

  RunTime.SetActiveSites(sitesSaved);
  // cleanup
rbus.tracerMark(" cleanup");
  VI.Initialize(pin12);
  CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pin12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pin1));

rbus.tracerMark("End ABUSConnection");
  EV_BreakPoint("Testing ABUS connection...\n");
}
#endif // end of ABUSTesting

#ifdef  VMTesting
TEST(VM) 
{
    if (!isLoadboardOn) return;
    printf ("\nVM test...\n");

    PinM pin1("pin1");
    PinM ovi1("ovi1");
    PinML pins("pin1+ovi1");

    int const forceSize(2);
    double vranges[forceSize] = {4 V,   8 V};
    double vforces[forceSize] = {1.5 V, 5.5 V };

    Sites sitesSaved = ActiveSites;
    RunTime.SetActiveSites(*(sitesSaved.Begin()));
  
    VI.Initialize(pins);
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    VI.SetClampsV(pin1, 8 V, -2 V);
    VI.Gate(pin1, VI_GATE_ON);
    VI.ForceI(pin1, 5 uA);
    for (int idx(0); idx < forceSize; ++idx) {
        double vrange(vranges[idx]);
        double vforce(vforces[idx]);
        VI.SetMeasureVRange(pin1, vrange);

        // SITE_1: Connect ovi1 to abus to pin1 -------------------------- 
        // cannot connect pin to pin of same board via abus (pins must be on different boards connected to single abus)
        if (isDebug())
            std::cout<<"SITE_1: SYS.Connect ovi1 - abus - pin1"<<std::endl;
        VI.ForceV(ovi1, vforce);
        VI.Gate(ovi1, VI_GATE_ON);
        SYS.Connect(ovi1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE,
                    pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM);
        CHECK_EQUAL(VI_TO_ABUS, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_REMOTE, (VI.GetConnectMode(ovi1)));
        CHECK_EQUAL(VI_MODE_VM, (VI.GetConnectMode(pin1)));
        TIME.Wait(10 msec);
        // Do measure:
        FloatM res;
        double expect(vforce);
        VI.MeasureVAverage(pin1, res, expect);
        CHECK_CLOSE(expect, res, expect * ACC3);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.4fV,   Meas: %8.4fV\n", FloatS(expect), res);
        VI.Gate(ovi1, VI_GATE_OFF_LOZ);

        SYS.Disconnect(ovi1, pin1);
        CHECK_EQUAL(UTL::VI_DISCONNECTED, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_REMOTE, (VI.GetConnectDZMode(pins)));
        VI.Initialize(pins);
    }
    RunTime.SetActiveSites(ActiveSites);

    EV_BreakPoint("VM test...\n");
}
#endif // end of VMTesting

#ifdef  SequenceTesting
TEST(FVMVSequence) 
//
// This test should run DISCONNECTED, because it will otherwise blow up the 
// chicklet resistors.
// This test should have no settling delays, i.e should rely on the built-in
// delay. It varies the current ranges because the posted delays depend on that.  
//
{
    if (!isLoadboardOn) return;
    printf ("\nFVMV sequence test...\n");

    int idx;
    PinML lowpins("pin1");
    FloatM1D measres(lowpins.GetNumPins());
    test_values *pvalues;

    VI.SetBandwidthV(lowpins, VI_COMP_MIN_OVERSHOOT, 0.01 uF);
    VI.SetMeasureIRange(lowpins, 5 mA);
    VI.SetMeasureVRange(lowpins, 8 V);
    VI.SetMeasureDelay(lowpins, 5.04 usec);
    VI.SetMeasureSamples(lowpins, 1);
    VI.SetClampsI(lowpins, 5 mA);
    VI.ForceV(lowpins, 0 V);
    VI.Disconnect(lowpins);  
    VI.Gate(lowpins, VI_GATE_ON);

    VI.ClearMeasurements(lowpins); 
    Sites saved_sites = ActiveSites; 
    SEQ.BeginRecording("Ramp");
    double fv;
    for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
    {
        for (int piter = 0; piter < lowpins.GetNumPins(); ++piter)
        {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)       
            {
                RunTime.SetActiveSites(*siter);
                VI.ForceV(lowpins[piter], fv);
                TIME.Wait(10 msec);
                VI.StartMeasure(lowpins[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);        
                // Wait for the ADC:
                SEQ.Wait(5.04 usec);
            }
        }
    }
    SEQ.EndRecording();
    RunTime.SetActiveSites(saved_sites);  
    
    // Check the cache before the execution:
    FloatM1D force = VI.GetForceV(lowpins);
    CHECK_EQUAL(0 V, force);

    // Execute the sequence:
    SEQ.Start("Ramp");
    SEQ.Wait();
      
    // Check if the cache has been updated with the last value of the ramp:
    force = VI.GetForceV(lowpins);
    CHECK_CLOSE(7.750 V, force, 0.005 );

    // Read and test the measurements:    
    for (fv = -1.75 V; fv <= 7.75 V; fv += 0.25 V)
    {
        VI.ReadMeasureAverage(lowpins, measres, fv);
        // TBD: need to revisit for more accurate measurements around 0 V
        CHECK_CLOSE(fv, measres, fabs( fv == 0.0 ? ACC3 : fabs(fv) < 1.0 ? fv * ACC4 : fv * ACC3 ) + 0.05);
        if (isDebug())
            IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS(fv), measres);
    }    

    // Clean up:
    VI.Gate(lowpins, VI_GATE_OFF_LOZ);
    VI.ForceV(lowpins, 0 V);

    EV_BreakPoint("FVMV sequence test...\n");
}
#endif // end of SequenceTesting

#ifdef  DCTestTesting
TEST( FVMVDCtest ) 
{
    if (!isLoadboardOn) return;
    printf("\nFVMV DC test...\n" );

    PinML dcPins("pin1+pin2" );
    int num_pins = dcPins.GetNumPins();
    
    // Setup an initial condition
    VI.ConnectDZ(dcPins, VI_MODE_LOCAL);
    VI.SetMeasureIRange(dcPins, 100 mA);
    VI.ForceV(dcPins, 0 V);
    VI.Connect(dcPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(dcPins, VI_GATE_ON );

    DCTEST.Setup(dcPins, VI_FORCE_V, 5 V, 6 V, VI_MEASURE_V, 6 V, 100 mA, -100 mA, 5 V * (1 + ACC2), 5 V * (1 - ACC2));

    // Test parallel: 
    FloatM1D measurements;
    DCTEST.Measure(dcPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V);                  
        
    if (isDebug())
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS( 5 V ), measurements);
    CHECK( measurements > DCTEST.GetLowLimits(dcPins) && measurements < DCTEST.GetHighLimits(dcPins));

    // Test serial: 
    DCTEST.Measure(dcPins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 0 sec, UTL_VOID, 1, measurements, 5 V);                  
    if (isDebug())
        IO.Print(IO.Stdout, "V Exp: %8.3fV, Meas: %8.3fV\n", FloatS( 5 V ), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(dcPins) && measurements < DCTEST.GetHighLimits(dcPins));

    VI.ConnectDZ(dcPins, VI_MODE_REMOTE);

    VI.Gate(dcPins, VI_GATE_OFF_LOZ);

    VI.Disconnect(dcPins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo(dcPins);
    CHECK_EQUAL( VI_RESOURCE_LOCAL,     info.ResourceTypes );
    CHECK_EQUAL( VI_FORCE_V,            info.ForceTypes );
    CHECK_EQUAL( VI_MEASURE_V,          info.MeasureTypes );
    CHECK_EQUAL( VI_NO_BREAK,           info.Sequence );
    CHECK_CLOSE(  5 V,   info.ForceValues,    1 uV );
    CHECK_CLOSE(  6 V,   info.ForceRanges,    1 uV );
    CHECK_CLOSE(  6 V,   info.MeasureRanges,  1 uV );
    CHECK_CLOSE( -100 mA,info.ClampMinValues, 1 uA );
    CHECK_CLOSE(  100 mA,info.ClampMaxValues, 1 uA );
    CHECK_CLOSE(  0 sec, info.SettlingDelay,  1 usec );
    CHECK      ( info.MeasureDelays >= 0 );
    if (isDebug()) {
        cout << "\n    #### DCTest : " << endl;
        cout << "\tResource Types : " << info.ResourceTypes  << endl;
        cout << "\tForce Types    : " << info.ForceTypes     << endl;
        cout << "\tMeasure Types  : " << info.MeasureTypes   << endl;
        cout << "\tSequence       : " << info.Sequence       << endl;
        cout << "\tForce Values   : " << info.ForceValues    << endl;
        cout << "\tForce Ranges   : " << info.ForceRanges    << endl;
        cout << "\tMeasure Ranges : " << info.MeasureRanges  << endl;
        cout << "\tMin Clamp      : " << info.ClampMinValues << endl;
        cout << "\tMax Clamp      : " << info.ClampMaxValues << endl;
        cout << "\tSettling Delay : " << info.SettlingDelay  << endl;
        cout << "\tMeasure Delays : " << info.MeasureDelays  << endl;
    }
    EV_BreakPoint( "FVMV DC test...\n" );
}
#endif // end of DCTestTesting

#ifdef AlarmsTesting
#if 1
TEST(VClamps) 
{
    if (!isLoadboardOn) return;
    printf ("\nVClamps test...\n");

    PinML pins("pin1+pin2");

    int const forceSize(4);
    double vranges[forceSize]      = { 8 V,     4 V,    8 V,     4 V    };
    double iforces[forceSize]      = { 0.12 A, -0.1 A,  0.15 A, -0.11 A };
    double vclampMaxs[forceSize]   = { 5.5 V,   4 V,    6.5 V,   4 V    };  
    double vclampMins[forceSize]   = {-2 V,    -0.5 V, -2 V,    -1.5 V  };
    bool   isVclampMaxs[forceSize] = { true,    false,  true,    false  };

    VI.Initialize(pins);

    for (int idx(0); idx < forceSize; ++idx) {
        double const vrange(vranges[idx]);
        double const iforce(iforces[idx]);
        double const vclampMax(vclampMaxs[idx]);
        double const vclampMin(vclampMins[idx]);
        bool const isVclampMax(isVclampMaxs[idx]);

        CHECK(VI.ReadAlarms(pins) == 0);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.SetMeasureIRange(pins, 2 A);
        VI.SetMeasureVRange(pins, vrange);
        VI.Force(pins, VI_FORCE_I, iforce, 2 A, vclampMax, vclampMin);
        CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
        VI.Gate(pins, VI_GATE_ON);
        TIME.Wait(10 msec);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_LOCAL, (VI.GetConnectMode(pins)));
        TIME.Wait(10 msec);
        // Do measure:
        FloatM1D res;
        double measExp(isVclampMax ? vclampMax : vclampMin);
        IntM alarmExp((isVclampMax ? VI_ALARM_CLAMP_MAX : VI_ALARM_CLAMP_MIN) | VI_ALARM_CLAMP);

        VI.MeasureVAverage(pins, res, measExp);
        Breakpoint("AfterMeasure");
        CHECK_CLOSE(measExp, res, fabs(measExp) * ACC5);
        IntM1D alarms = VI.ReadAlarms(pins);
        CHECK(alarms >= alarmExp);
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.4fV,   Meas: %8.4fV\n", FloatS(measExp), res);
            IO.Print(IO.Stdout, "Alarms Exp: %d,  Alarms: %d\n", alarmExp, alarms);
        }
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ);

        CHECK_EQUAL(UTL::VI_DISCONNECTED, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_LOCAL, (VI.GetConnectDZMode(pins)));
        VI.Initialize(pins);
    }

    EV_BreakPoint("VClamps test...\n");
}
#endif

#if 1
TEST(IClamps) 
{
    if (!isLoadboardOn) return;
    printf ("\nIClamps test...\n");

    PinM pin1("pin1");
    PinM ovi1("ovi1");
    PinML pins("pin1+ovi1");

    int const forceSize(4);
    double iranges[forceSize]      = { 2 A,    2 A,    2 A,    2 A   };
    double vforces[forceSize]      = {-1 V,    1 A,   -0.8 V,  0.8 A };
    double iclampMaxs[forceSize]   = { 0.3 A,  0.3 A,  0.2 A,  0.2 A };  
    double iclampMins[forceSize]   = {-0.3 A, -0.3 A, -0.2 A, -0.2 A };
    bool   isIclampMaxs[forceSize] = { true,   false,  true,   false };

    VI.Initialize(pins);

    Sites sitesSaved = ActiveSites;
    RunTime.SetActiveSites(*(sitesSaved.Begin()));

    for (int idx(0); idx < forceSize; ++idx) {
        double const irange(iranges[idx]);
        double const vforce(vforces[idx]);
        double const iclampMax(iclampMaxs[idx]);
        double const iclampMin(iclampMins[idx]);
        bool const isIclampMax(isIclampMaxs[idx]);

        CHECK(VI.ReadAlarms(pin1) == 0);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.Gate(pin1, VI_GATE_ON);
        VI.SetMeasureIRange(pin1, irange);
        VI.SetMeasureIRange(ovi1, irange/2);
        VI.Force(pin1, VI_FORCE_V, -vforce, 8 V, iclampMax, iclampMin);
        CHECK_CLOSE(-vforce, VI.GetForceV(pin1), 1e-9);
        CHECK_CLOSE(iclampMax, VI.GetClampImax(pin1), 1e-9);
        CHECK_CLOSE(iclampMin, VI.GetClampImin(pin1), 1e-9);

        // SITE_1: Connect ovi1 to abus to pin1 -------------------------- 
        // cannot connect pin to pin of same board via abus (pins must be on different boards connected to single abus)
        if (isDebug())
            std::cout<<"SITE_1: SYS.Connect ovi1 - abus - pin1"<<std::endl;
        VI.Gate(ovi1, VI_GATE_ON);
        VI.Force(ovi1, VI_FORCE_V, vforce, 8 V, 1 A, -1 A);
        CHECK_CLOSE(vforce, VI.GetForceV(ovi1), 1e-9);
        TIME.Wait(10 msec);
        SYS.Connect(ovi1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                    pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_ABUS, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_LOCAL, (VI.GetConnectMode(pins)));
        TIME.Wait(10 msec);
        // Do measure:
        FloatM res;
        double measExp(isIclampMax ? iclampMax : iclampMin);
        IntM alarmExp((isIclampMax ? VI_ALARM_CLAMP_MAX : VI_ALARM_CLAMP_MIN) | VI_ALARM_CLAMP);

        VI.MeasureIAverage(pin1, res, measExp);
        Breakpoint("AfterMeasure");
        CHECK_CLOSE(measExp, res, fabs(measExp) * ACC5);
        IntM alarms = VI.ReadAlarms(pin1);
        CHECK(alarms >= alarmExp);
        if (isDebug()) {
            IO.Print(IO.Stdout, "V Exp: %8.4fA,   Meas: %8.4fA\n", FloatS(measExp), res);
            IO.Print(IO.Stdout, "Alarms Exp: %d,  Alarms: %d\n", alarmExp, alarms);
        }
        VI.Force(pin1, VI_FORCE_V, 0 V, 8 V, 1.9 A, -1.9 A);
        VI.Force(ovi1, VI_FORCE_V, 0 V, 8 V, 1 A, -1 A);
        VI.Gate(pins, VI_GATE_OFF_LOZ);

        SYS.Disconnect(ovi1, pin1);
        CHECK_EQUAL(UTL::VI_DISCONNECTED, (VI.GetConnectPath(pins)));
        CHECK_EQUAL(VI_MODE_LOCAL, (VI.GetConnectDZMode(pins)));
        VI.Initialize(pins);
    }
    RunTime.SetActiveSites(ActiveSites);

    EV_BreakPoint("IClamps test...\n");
}
#endif
#endif // AlarmsTesting

#ifdef InitializeTesting
TEST (Initialize)
{
    if (!isLoadboardOn) return;
    printf("\nInitialize Test...\n" );

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML allPins = pin1 + pin2;
    PinML pins = pin1;

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(allPins.Valid());
    CHECK(pins.Valid());

    int numPins = pins.GetNumPins();

    VI.Initialize(allPins);

    ///////////////////////////////////////////////////////////////////////
    //
    VI.ForceV(allPins, 0);
    VI.Disconnect(allPins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);  // test connect/disconnect
    VI.Disconnect(allPins);

    if (1)
    {
        VI.Initialize(allPins);
        TIME.Wait(0.01);

        CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, ALARM, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
        CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEOFF, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x0000);
        //        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x820e);
//        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0x820e);
        CHECK_REGISTER_VALUE(pins, MELTDOWN, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN, 0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, SE_RELAY, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    //mess the settings
    if (1)
    {
        VI.Gate(pin1, VI_GATE_OFF_LOZ);
        VI.Disconnect(pin1);
        VI.SetConfigIndependent(pin1);
        VI.SetConfig(pin1, 8.0, 4.0);

        VI.Gate(pins, VI_GATE_ON);
        VI.SetSwitchMode(pins,VI_SWITCH_HOT);
        VI.SetClampsI(pins, 1.6, -0.3);
        VI.SetClampsV(pins, 8.1, -1); // cv > 8V to choose 20V rail
        VI.ForceI (pins, 0.01);
        VI.SetBandwidthV (pins, VI_COMP_MIN_SETTLING_TIME, 20e-9);
        VI.SetBandwidthFactors (pins, 0, 1e-7, 0.625);
        VI.SetMeasureVRange (pins,12);
        VI.SetMeasureSamples(pins,7);
        VI.SetMeasureDelay(pins, 4.0e-6 * 2);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.Connect(pins,VI_TO_DUT,VI_MODE_REMOTE);
        TIME.Wait(0.01);
        VI.ReadAlarms(pins);

        CHECK_REGISTER_VALUE(pins, AB_RELAY,           0x000F, 0, 0x0000);
        //CHECK_REGISTER_VALUE(pins, ALARM,              0xFFFF, 0, 0x50FF);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR,          0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY,         0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, FO_RELAY,           0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEOFF,            0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEON,             0x000F, 0, 0x000F);
//        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x0000);
//        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL,    0xFFFF, 0, 0x820E);
        CHECK_REGISTER_VALUE(pins, MELTDOWN,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN,   0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, SE_RELAY,           0x000F, 0, 0x000F);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0118);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0007);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
    }

    if (1)
    {
        VI.Initialize(pins);

        CHECK_REGISTER_VALUE(pins, AB_RELAY,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, ALARM,              0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR,          0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY,         0x00FF, 0, 0x00FF);
        CHECK_REGISTER_VALUE(pins, FO_RELAY,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEOFF,            0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEON,             0x000F, 0, 0x0000);
//        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x820e);
//        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL,    0xFFFF, 0, 0x820e);
        CHECK_REGISTER_VALUE(pins, MELTDOWN,           0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN,   0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, SE_RELAY,           0x000F, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
    }

    // check if it forcing 0 A
    {
        FloatM1D MI;
        PinML viPin("ovi1");
        CHECK(viPin.Valid());

        VI.Initialize(pins);
        VI.Initialize(viPin);
        SYS.Connect(pin1,SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
        VI.ForceV(viPin, 0, 4.0);
        TIME.Wait(0.1);
        VI.ClearMeasurements(viPin);
        VI.MeasureIAverage(viPin, MI, 0.0001);
        CHECK_CLOSE(0, MI, 2e-3);
        SYS.Disconnect(pin1,viPin);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Initialize(allPins);
}
#endif // end of InitializeTesting

#ifdef InitializeMeasureTesting
TEST (InitializeMeasure)
{
    if (!isLoadboardOn) return;
    printf("\nInitializeMeasure Test...\n" );

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML allPins = pin1 + pin2;
    PinML pins = pin1;

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(allPins.Valid());
    CHECK(pins.Valid());

    int numPins = pins.GetNumPins();

    VI.Initialize(allPins);

    ///////////////////////////////////////////////////////////////////////
    //
    VI.ForceV(allPins, 0);
    VI.Disconnect(allPins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
    VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);  // test connect/disconnect
    VI.Disconnect(allPins);

    if (1)
    {
        VI.Initialize(allPins);
        TIME.Wait(0.01);

        CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, ALARM, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
        CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEOFF, 0x00FF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x0000);
//        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x820e);
//        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0x820e);
        CHECK_REGISTER_VALUE(pins, MELTDOWN, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN, 0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, SE_RELAY, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    //mess the settings
    if (1)
    {
        VI.Gate(pin1, VI_GATE_OFF_LOZ);
        VI.Disconnect(pin1);
        VI.SetConfigIndependent(pin1);
        VI.SetConfig(pin1, 8.0, 4.0);

        VI.Gate(pins, VI_GATE_ON);
        VI.SetSwitchMode(pins,VI_SWITCH_HOT);
        VI.SetClampsI(pins, 1.6, -0.3);
        VI.SetClampsV(pins, 8.1, -1); // cv > 8V to choose 20V rail
        VI.ForceI (pins, 0.01);
        VI.SetBandwidthV (pins, VI_COMP_MIN_SETTLING_TIME, 20e-9);
        VI.SetBandwidthFactors (pins, 0, 1e-7, 0.625);
        VI.SetMeasureVRange (pins,12);
        VI.SetMeasureSamples(pins,7);
        VI.SetMeasureDelay(pins, 4.0e-6 * 2);
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.Connect(pins,VI_TO_DUT,VI_MODE_REMOTE);
        TIME.Wait(0.01);
        VI.ReadAlarms(pins);

        CHECK_REGISTER_VALUE(pins, AB_RELAY,           0x000F, 0, 0x0000);
        //CHECK_REGISTER_VALUE(pins, ALARM,              0xFFFF, 0, 0x50FF);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR,          0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY,         0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, FO_RELAY,           0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEOFF,            0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEON,             0x000F, 0, 0x000F);
//        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x0000);
//        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL,    0xFFFF, 0, 0x820E);
        CHECK_REGISTER_VALUE(pins, MELTDOWN,           0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN,   0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, SE_RELAY,           0x000F, 0, 0x000F);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0118);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0007);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0007);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
    }

    if (1)
    {
        VI.InitializeMeasure(pins);

        CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
        //CHECK_REGISTER_VALUE(pins, ALARM,              0xFFFF, 0, 0x50FF);
        CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
        CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEOFF, 0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, GATEON, 0x000F, 0, 0x000F);
        //        CHECK_REGISTER_VALUE(pins, ISHARE_EXTERNAL,    0xFFFF, 0, 0x0000);
        //        CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL,    0xFFFF, 0, 0x820E);
        CHECK_REGISTER_VALUE(pins, MELTDOWN, 0x000F, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, P20V_POS_RAIL_EN, 0x000F, 0, 0x000F);
        CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x000F, 0, 0x000F);

        CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
        CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);

        CHECK_REGISTER_VALUE(pins, CH1_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH2_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH3_COMP, 0xFFFF, 0, 0x0118);
        CHECK_REGISTER_VALUE(pins, CH4_COMP, 0xFFFF, 0, 0x0118);

        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 0x0001);
        CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 0x0001);

        CHECK_REGISTER_VALUE(pins, PAR_SKIP_1, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_2, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_3, 0xFFFF, 0, 0x0000);
        CHECK_REGISTER_VALUE(pins, PAR_SKIP_4, 0xFFFF, 0, 0x0000);

        CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
        CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
    }

    // check if it forcing 0 A
    {
        FloatM1D MI;
        PinML viPin("ovi1");
        CHECK(viPin.Valid());

        VI.Initialize(pins);
        VI.Initialize(viPin);
        VI.SetConfigIndependent(pin1);
        SYS.Connect(pin1,SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);
        VI.ForceV(viPin, 0, 4.0);
        TIME.Wait(0.1);
        VI.ClearMeasurements(viPin);
        VI.MeasureIAverage(viPin, MI, 0.0001);
        CHECK_CLOSE(0, MI, 2e-3);
        SYS.Disconnect(pin1,viPin);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Initialize(allPins);
}
#endif // end of InitializeMeasureTesting

#ifdef ReadMeasureGangedTesting
TEST (ReadMeasureGanged)
{
    if (!isLoadboardOn) return;
    printf("\nReadMeasureGanged Test...\n" );

    PinML pin1("pin1");
    CHECK(pin1.Valid());
    PinML pin2("pin2");
    CHECK(pin2.Valid());

    PinML pins = pin1+pin2;
    CHECK(pins.Valid());


    int numPins = pins.GetNumPins();


    double vRange = 16.0;
    double iClamps = 100e-3;
    double iRange = iClamps;
    double vClamps = 5.0;
    double rLoad = 280;


    VI.Initialize(pin1 + pin2);
    VI.SetInvalidMeasureValue(pins, -NAN);

    VI.SetClampsV(pins, vClamps, max(-2.0, -vClamps));
    VI.ForceV(pin1, 0, vRange);
    VI.ForceV(pin2, 0, vRange);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    VI.SetMeasureSamples(pins, 8);
    VI.SetClampsI(pin1, iClamps, -iClamps);
    VI.SetClampsI(pin2, iClamps, -iClamps);

    VI.SetMeasureIRange(pins, iRange);
    VI.SetMeasureVRange(pins, vRange);


    ////////////////////////////////////////////////////////////////////////////
    //
    {
        double fi = 0.01;

        FloatM GMI;
        FloatM1D MI;
        FloatM1D MV;
        FloatM1D FI(numPins, 0);
        /////////////////////////////////////////////
        // VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 0.01e-6));

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            FI[siteNo][0] = fi * 1.5;
            FI[siteNo][1] = fi * 0.5;
        }

        VI.ForceI(pins, FI, FloatM1D(numPins, 1));
        TIME.Wait(0.01);

        VI.ClearMeasurements(pins);
        VI.SetMeasureSamples(pins, 100);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pins, MI, 0.0001);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        VI.ReadMeasureAverage(pins, MV, 0.0001);

        VI.ClearMeasurements(pins);
        VI.SetMeasureSamples(pins, 100);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        VI.ReadMeasureGanged(pins, GMI, fi*2);

        if (isDebug())
        {
            printf("%4s %-12s%-15s%6s%14s%14s%14s%14s%14s\n", "No", "pin", "resource", "site", "FI", "MV", "MI", "GMI", "MV/MI");
            printf("%4s %-12s%-15s%6s%14s%14s%14s%14s%14s\n", "--", "---", "--------", "----", "--", "--", "--", "---", "-----");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    printf("%4d %-12s%-15s%6d%14.6g%14.6g%14.6g%14.6g%14.6g\n",
                           pinNo,
                           (const char*) pins[pinNo].GetName(),
                           resourceName(pins[pinNo], siteNo).c_str(),
                           siteNo,
                           (double) (FI[siteNo][pinNo]),
                           (double) (MV[siteNo][pinNo]),
                           (double) (MI[siteNo][pinNo]),
                           (double) (GMI[siteNo]),
                           (double) (MV[siteNo][pinNo] / MI[siteNo][pinNo])
                           );
                }
                if (numPins > 1) printf("\n");
            }
        }
        CHECK_CLOSE(fi*2, GMI, fi*2*0.10);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Initialize(pin1 + pin2);

}
#endif // end of ReadMeasureGangedTesting

#ifdef ForceRailTesting
#if 1
TEST(ForceRailsMV) 
{
  if (!isLoadboardOn) return;
  printf ("\nForceRailsMV test...\n");
  PinML pins("allPaDps1Pins");
  FloatM1D measM1D(pins.GetNumPins());

  VI.ForceV(pins, 0 V);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 0.01 uF);
  VI.SetMeasureVRange(pins, 8.0);
  VI.SetMeasureDelay(pins, 5.04 usec);
  VI.SetMeasureSamples(pins, 1);
  VI.Gate(pins, VI_GATE_ON);

  double vforce(4.0);
  double vrange(8.0);
  double iclampMax(100e-3);
  double iclampMin(-100e-3);

  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  vforce = 10.0;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  vforce = 2.0;
  vrange = 4.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  vforce = 9.0;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  double iforce(0.8);
  double irange(2.0);
  double vclampMax(4.0);
  double vclampMin(-2.0);

  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vclampMax);
  CHECK_CLOSE(vclampMax, measM1D, vclampMax * ACC3);

  iforce = 0.5;
  vclampMax = 10.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vclampMax);
  CHECK_CLOSE(vclampMax, measM1D, vclampMax * ACC3);

  vclampMax = 6.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vclampMax);
  CHECK_CLOSE(vclampMax, measM1D, vclampMax * ACC3);

  iforce = 0.0;
  vclampMax = 8.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  vforce = 8.5;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  vforce = 0.0;
  vrange = 8.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
  VI.MeasureVAverage(pins, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, ACC2);

  VI.Gate(pins, VI_GATE_OFF_LOZ);
}
#endif

#if 1
TEST(ForceRailsMI)
{
  if (!isLoadboardOn) return;
  printf("\nForceRailsMI test...\n");

  PinM pin1("pin1");
  PinM pin2("pin2");
  PinML pins("pin1+pin2");

  VI.Initialize(pins); // should not need this if previous tests clean themselves up

  // Setup source:
  FloatM rangei(1000 mA);
  VI.SetMeasureIRange(pin1, rangei);
  VI.SetClampsI(pin1, rangei);
  VI.Gate(pin1, VI_GATE_ON);

  double vforce(4.0);
  double vrange(16.0);
  double iclampMax(1);
  double iclampMin(-1);
  FloatM1D measM1D;

  VI.Gate(pin2, VI_GATE_ON);
  VI.Force(pin2, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pin2), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pin2), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pin2), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pin2), 1.e-9);
  VI.MeasureVAverage(pin2, measM1D, vforce);
  CHECK_CLOSE(vforce, measM1D, vforce * ACC3);

  FloatM iforce(504 mA);
  double irange(1000 mA);
  double vclampMax(8.0);
  double vclampMin(-2.0);
  VI.Force(pin2, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pin2), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pin2), 1.e-9);

  Sites sitesSaved = ActiveSites;
  // Cal bus: pin to pin local ------------------------------------
  VI.ForceV(pin1, 0 V);
  for (SiteIter siter = sitesSaved.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites(*siter);

    SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    // Do a measure:
    VI.StartMeasure(pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, rangei, 1, 5.04 usec);
    CHECK_EQUAL(false, VI.Wait(pin1));
    FloatM res;
    double iforceExp(iforce[*siter]);
    VI.ReadMeasureAverage(pin1, res, -iforceExp);
    CHECK_CLOSE(-iforceExp, res, iforceExp * ACC2);

    SYS.Disconnect(pin1, pin2); 
    CHECK_EQUAL(UTL::VI_DISCONNECTED, VI.GetConnectPath(pins));
  }
  RunTime.SetActiveSites(*(sitesSaved.Begin()));

  iforce = 0 mA;
  irange = 100 mA;
  vclampMax = 6.0;
  VI.Force(pin2, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pin2), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pin2), 1.e-9);

  SYS.Disconnect(pin1, pin2);
  VI.ForceV(pins, 0 V);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Initialize(pins);
}
#endif
#endif // end of ForceRailTesting

TEST(ChickletOff)
{
    if (!isLoadboardOn) return;
    Chicklet*  pchick;  
    PinML paDps1Pins("allPaDps1Pins");
    utl_IPinMLIter piter;
    piter = UTL_GetInternalPinML(paDps1Pins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort(IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;

    printf( "\n" );
}
