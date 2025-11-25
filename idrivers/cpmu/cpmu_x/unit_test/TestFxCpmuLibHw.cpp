#include <Unison.h>
#include <dev/PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include <time.h> // for nanosleep

// TODO: change this to a BIF once it becomes available
// using nanosleep for now to provide a delay
void msecDelay(int msecs){
    struct timespec ndelay;
    ndelay.tv_sec=msecs/1000;
    ndelay.tv_nsec=(msecs % 1000) *1000 *1000;
    nanosleep(&ndelay, NULL);
}

//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------

// Test the open and close routines
TEST(HwTest1) {
/*
    PinML pin="pin1";
    cout << endl << "-- cpmu test --" << endl;
    CPMU.Connect(pin);
    ConnectStateM1D conM1D = CPMU.GetConnectState(pin);
    cout << conM1D << endl;
    CPMU.Disconnect(pin);
    CPMU.ForceV(pin, 0.5);
    FloatM1D force = CPMU.GetForceV(pin);
    cout << force << endl;
    CPMU.Gate(pin, VI_GATE_ON);
    VIGateStateM1D gate = CPMU.GetGateState(pin);
    cout << gate << endl;
    CPMU.Gate(pin, VI_GATE_OFF_LOZ);
    VIGateStateM1D gate = CPMU.GetGateState(pin);
    cout << gate << endl;
 */
}
