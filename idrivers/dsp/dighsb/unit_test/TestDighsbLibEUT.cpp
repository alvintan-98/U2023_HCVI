/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
// 
// TestDighsbLibEUT.cpp 
// 
// EUT for DIGHSB (doesn't require real hardware, can be used with simulated tester) 
// 
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
 
// Include Files 
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h" 
#include <unit_test/LtxUtso.h> 

using namespace std;

#define CHECK_FAULTS    1 
#define EPSILON_LOW             1e-6 
#define EPSILON_HIGH    1e-3 
 
// File scope globals 
namespace {
  PinM     PinHF;      
  PinM     PinLF;      
 
// Define of a PinML for testing.  If adapterboard used for testing changes, just change which pins are added here.  Also, 
// assume that we have two boards each with two channels which allows for two pins and two sites (SITE_1 and SITE_2). 
  PinML    AllPins; 
  PinML    PinListHF; 
  PinML    PinListLF; 

  bool PrepSyncTable(const char *Name) {
    bool ret = false;
    BaseSymbol *symb = TR_FindSymbol(Name);
    if (symb)
      ret = ((EVO_SyncReference *) symb)->Execute();
    return ret;
  }

//-------------------------------------------------------------------------------------------------------------------------- 
// Helper methods that return an appropriately typed SV for non pin related values. 
//-------------------------------------------------------------------------------------------------------------------------- 
UnsignedS S(unsigned v1)                            { UnsignedS v;  v = v1;  return v; } 
template <typename E> EnumS<E> ES(E v1)             { EnumS<E>  v;  v = v1;  return v; } 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Helper methods that return an initialized SV for a single pin (index of zero) with two sites having distinct values per site. 
//-------------------------------------------------------------------------------------------------------------------------- 
UnsignedM M(unsigned v1, unsigned v2)               { UnsignedM   v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; } 
template <typename E> EnumM<E> EM(E v1, E v2)       { EnumM<E>    v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; } 
BoolM1D     M1D(bool v1, bool v2)                   { BoolM1D     v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; } 
FloatM1D    M1D(double v1, double v2)               { FloatM1D    v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; } 
template <typename E> EnumM1D<E>  EM1D(E v1, E v2)  { EnumM1D<E>  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; } 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Helper methods that return an appropriately typed SV for a two pins with two sites with all combinations having distinct values. 
//-------------------------------------------------------------------------------------------------------------------------- 
FloatM1D        M1D(double v1, double v2, double v3, double v4)                                  
        { FloatM1D      v(2);   v[SITE_1][0] = v1;      v[SITE_2][0] = v2;      v[SITE_1][1] = v3;      v[SITE_2][1] = v4;      return v; } 
BoolM1D         M1D(bool v1, bool v2, bool v3, bool v4)                                                  
        { BoolM1D               v(2);   v[SITE_1][0] = v1;              v[SITE_2][0] = v2;              v[SITE_1][1] = v3;              v[SITE_2][1] = v4;              return v; } 

template <typename E> EnumM1D<E> EM1D(E v1, E v2, E v3, E v4)                                    
        { EnumM1D<E>    v(2);   v[SITE_1][0] = v1;      v[SITE_2][0] = v2;      v[SITE_1][1] = v3;      v[SITE_2][1] = v4;      return v; } 
}

//-------------------------------------------------------------------------------------------------------------------------- 
// Test pins for validity. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(PINS) 
{ 
    cout << "EUT => Begin PINS test\n"; 
 
    PinHF = "HF"; 
    CHECK_EQUAL(true, PinHF.Valid()); 
 
    PinLF = "LF"; 
    CHECK_EQUAL(true, PinLF.Valid()); 
 
    AllPins += PinHF;   // Pin with index = 0 
    AllPins += PinLF;   // Pin with index = 1 
    CHECK_EQUAL(true, AllPins.Valid()); 
    
    PinListHF += PinHF; 
    CHECK_EQUAL(true, PinListHF.Valid()); 
    
    PinListLF += PinLF; 
    CHECK_EQUAL(true, PinListLF.Valid()); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Test initialization of board.  At this point, we are assuming that the normal loopback mechanisms work.  We can verify 
// only pin oriented settings.  Any settings that are waveform oriented must be tested in the WAVEFORMS test. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(INITIALIZATION) 
{ 
    cout << "EUT => Begin INITIALIZATION test\n"; 
 
    // Initialize pins 
    DSP.Initialize(AllPins); 
    
    // Check offset mode 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND), DSP.GetOffsetMode(AllPins)); 
    
    // Check sample clock source and reference 
    CHECK_EQUAL(EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL), DSP.GetClockSource(AllPins)); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(AllPins)); 
    
    // Check low precision mode 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowPrecisionMode(AllPins)); 
    
    // Check low sampling mode 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(AllPins)); 
    
    // Check invalid measure value 
    CHECK_EQUAL(M1D(UTL_FAIL_VALUE, UTL_FAIL_VALUE, UTL_FAIL_VALUE, UTL_FAIL_VALUE), DSP.GetInvalidMeasureValue(AllPins));
    
    // Check downconversion, carrier and IF 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetDownconversionMode(AllPins)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetCarrier(AllPins)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetIF(AllPins)); 
    
    // Check DUT impedance 
    CHECK_EQUAL(M1D(50.0, 50.0, 50.0, 50.0), DSP.GetDUTImpedance(AllPins)); 
    
    // Check resolution 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(AllPins)); 
    
    // Check connect states 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX1)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX3)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Check connect modes 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_COAX1)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_COAX2)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_COAX3)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Check triggering 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_STEP)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_LOOP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_STEP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_LOOP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(AllPins, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(AllPins, DSP_TRIGGER_STEP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(AllPins, DSP_TRIGGER_LOOP)); 
    
    // Check markers 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetMarkerState(AllPins, DSP_MARKER_1)); 

} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of connect statements.  This is used to check all of the various combinations that are allowed for DIGHSB. 
// 
// NOTE: The legacy DIGHSB driver description indicates that connecting any new path intrinsically disconnects any existing 
//       path that was previously connected for that pin.  Therefore, we should verify this behavior as well whenever we test  
//       a new path for a connection. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(CONNECTION_STATEMENT_LOOPBACK) 
{ 
    cout << "EUT => Begin CONNECTION_STATEMENT_LOOPBACK test \n"; 
  
    // First check for initial disconnected state on pin 
    cout << "EUT =>     Check for initial disconnected state on all paths" << endl; 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX1)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX3)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Verify the DUT single ended mode states in legacy driver  
    //      DIGHSB_CONN_DUT_SE_N_A, DIGHSB_CONN_DUT_SE_P_A, DIGHSB_CONN_DUT_SE_N_B and DIGHSB_CONN_DUT_SE_P_B 
    cout << "EUT =>     Connect to DUT in single ended mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_DUT)); 
    
    // Verify the DUT differential states in legacy driver  
    //      DIGHSB_CONN_DUT_DIFF_A and DIGHSB_CONN_DUT_DIFF_B 
    cout << "EUT =>     Connect to DUT in differential mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF), DSP.GetConnectMode(AllPins, DSP_TO_DUT)); 
    
    // Verify the DUT AC coupled differential states in legacy driver  
    //      DIGHSB_CONN_DUT_A_AC_COUPLED and DIGHSB_CONN_DUT_B_AC_COUPLED 
    cout << "EUT =>     Connect to DUT in differential, AC coupled mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_DIFF_AC); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC), DSP.GetConnectMode(AllPins, DSP_TO_DUT)); 
    
    // Verify the disconnected state for DSP_TO_DUT 
    cout << "EUT =>     Disconnect path DSP_TO_DUT" << endl; 
    DSP.Disconnect(AllPins, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    
#ifdef SKIP_THIS
    /* (GJW - 12-09-2009) 
    // COMMENTED OUT DUE TO ANALOG BUS SYNTAX CHANGES WHICH NO LONGER SUPPORT ABUS ACCESS VIA DSP SYNTAX 
    // Verify the ABUS single ended mode states in legacy driver (also verify that DUT connection is removed) 
    //      DIGHSB_CONN_ABUS_SE_N, DIGHSB_CONN_ABUS_SE_P 
    cout << "EUT =>     Connect to ABUS in single ended mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the ABUS differential state in legacy driver  
    //      DIGHSB_CONN_ABUS_DIFF 
    cout << "EUT =>     Connect to ABUS in differential mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the ABUS AC coupled differential state in legacy driver  
    //      DIGHSB_CONN_ABUS_AC_COUPLED 
    cout << "EUT =>     Connect to ABUS in differential, AC coupled mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_DIFF_AC); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC, DSP_MODE_DIFF_AC), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the ABUS single ended Kelvin mode states in legacy driver  
    //      DIGHSB_CONN_ABUS_SE_P_KELVIN, DIGHSB_CONN_ABUS_SE_N_KELVIN 
    cout << "EUT =>     Connect to ABUS in single ended Kelvin mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_SE_SHORTED); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the ABUS differential Kelvin state in legacy driver  
    //      DIGHSB_CONN_ABUS_DIFF_KELVIN 
    cout << "EUT =>     Connect to ABUS in differential Kelvin mode" << endl; 
    DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_DIFF_SHORTED); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the ABUS AC coupled differential Kelvin state in legacy driver  
    //      DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN 
    // NOTE: We don't have a DSP_MODE_DIFF_SHORTED_AC option.  Should we have this?  I don't think it's part of Cadence. 
    //cout << "EUT => Connect to ABUS in differential, AC coupled Kelvin mode" << endl; 
    //DSP.Connect(AllPins, DSP_TO_ABUS, DSP_MODE_KELVIN_DIFF_AC); 
    //CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    //CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_KELVIN_DIFF_AC, DSP_MODE_KELVIN_DIFF_AC), DSP.GetConnectMode(AllPins, DSP_TO_ABUS)); 
    
    // Verify the disconnected state for DSP_TO_ABUS 
    cout << "EUT =>     Disconnect path DSP_TO_ABUS" << endl; 
    DSP.Disconnect(AllPins, DSP_TO_ABUS); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    */ 
#endif
    
    // Verify the COAX1 state in legacy driver (and verify that ABUS connection is removed) 
    //      DIGHSB_CONN_COAX_SYS 
    // NOTE: The mode for COAX1 connection is a don't care condition so we don't check it 
    cout << "EUT =>     Connect to COAX1" << endl; 
    DSP.Connect(AllPins, DSP_TO_COAX1 , DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_ABUS)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_COAX1)); 
    
    // Verify the disconnected state for DSP_TO_COAX1 
    cout << "EUT =>     Disconnect path COAX1" << endl; 
    DSP.Disconnect(AllPins, DSP_TO_COAX1); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX1)); 
    
    // Verify the COAX2 state in legacy driver (and verify that COAX1 connection is removed) 
    //      DIGHSB_CONN_COAX_USER 
    // NOTE: The mode for COAX2 connection is a don't care condition so we don't check it 
    cout << "EUT =>     Connect to COAX2" << endl; 
    DSP.Connect(AllPins, DSP_TO_COAX2 , DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX1)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    
    // Verify the disconnected state for DSP_TO_COAX2 
    cout << "EUT =>     Disconnect path COAX2" << endl; 
    DSP.Disconnect(AllPins, DSP_TO_COAX2); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    
    // Verify the COAX3 state in legacy driver (and verify that COAX2 connection is removed) 
    //      DIGHSB_CONN_COAX_USER 
    // NOTE: The mode for COAX3 connection is a don't care condition so we don't check it 
    cout << "EUT =>     Connect to COAX3" << endl; 
    DSP.Connect(AllPins, DSP_TO_COAX3 , DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_TO_COAX3)); 
    
    // Verify the disconnected state for DSP_TO_COAX3
    cout << "EUT =>     Disconnect path COAX3" << endl; 
    DSP.Disconnect(AllPins, DSP_TO_COAX3); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX3)); 

#if 0
    // Verify the DUT to ABUS single ended mode states in legacy driver (verify that COAX2 connection is removed) 
    //      DIGHSB_CONN_DUT_SE_P_A_ABUS_1, DIGHSB_CONN_DUT_SE_N_A_ABUS_3, DIGHSB_CONN_DUT_SE_P_B_ABUS_1 and DIGHSB_CONN_DUT_SE_N_B_ABUS_3 
    
    // COMMENTED OUT DUE TO ANALOG BUS SYNTAX CHANGES WHICH NO LONGER SUPPORT ABUS ACCESS VIA DSP SYNTAX 
    cout << "EUT =>     Check DUT to ABUS connection in single ended mode" << endl; 
    DSP.Connect(AllPins, DSP_ABUS_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_COAX2)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Verify the DUT to ABUS differential states in legacy driver  
    //      DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3 and DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3 
    cout << "EUT =>     Check DUT to ABUS connection in differential mode" << endl; 
    DSP.Connect(AllPins, DSP_ABUS_TO_DUT, DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_DIFF), DSP.GetConnectMode(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Verify the DUT to ABUS single ended Kelvin mode states in legacy driver  
    //      DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN, DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN, DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN, DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN 
    cout << "EUT =>     Check DUT to ABUS connection in single ended Kelvin mode" << endl; 
    DSP.Connect(AllPins, DSP_ABUS_TO_DUT, DSP_MODE_SE_SHORTED); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED), DSP.GetConnectMode(AllPins, DSP_ABUS_TO_DUT)); 
 
    // Verify the DUT to ABUS differential Kelvin state in legacy driver  
    //      DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN, DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN 
    cout << "EUT =>     Check DUT to ABUS connection in differential Kelvin mode" << endl; 
    DSP.Connect(AllPins, DSP_ABUS_TO_DUT, DSP_MODE_DIFF_SHORTED); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_SHORTED), DSP.GetConnectMode(AllPins, DSP_ABUS_TO_DUT)); 
    
    // Verify the disconnected state for DSP_ABUS_TO_DUT 
    cout << "EUT =>     Disconnect path DSP_ABUS_TO_DUT" << endl; 
    DSP.Disconnect(AllPins, DSP_ABUS_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_ABUS_TO_DUT)); 
#endif
    
    // Now try a connection on one individual pin to make sure that changing it's connection state doesn't affect the other pin. 
    cout << "EUT =>     Connect to DUT in single ended mode for just PinHF" << endl; 
    DSP.Connect(PinListHF, DSP_TO_DUT, DSP_MODE_DIFF); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), DSP.GetConnectState(PinListHF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinListLF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 
    
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF), DSP.GetConnectMode(PinListHF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(PinListLF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(AllPins, DSP_TO_DUT)); 
    
    // Verify the disconnected state 
    cout << "EUT =>     Disconnect from DUT for PinHF" << endl; 
    DSP.Disconnect(PinListHF, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinListHF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinListLF, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(AllPins, DSP_TO_DUT)); 

    // Verify the trigger connect
    cout << "EUT =>     Connect trigger for AllPins" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_START );
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_START)); 

    // Verify the trigger disconnect
    cout << "EUT =>     Disconnect DSP_TRIGGER_START for AllPins" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_START );
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_START)); 

    // Verify the trigger disconnect
    cout << "EUT =>     Disconnect DSP_TRIGGER_STEP for AllPins" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_STEP );
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_STEP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_STEP)); 

    // Verify the trigger disconnect
    cout << "EUT =>     Disconnect DSP_TRIGGER_LOOP for AllPins" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_LOOP );
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_LOOP)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(AllPins, DSP_TRIGGER_LOOP)); 

} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of instrument resolution statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(RESOLUTION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin RESOLUTION_STATEMENTS_LOOPBACK test\n"; 
  
    // Resolution setting isn't supported by DIGHSB.  It doesn't fault, but should always return what was originally set. 
    DSP.SetResolution(AllPins, DSP_RESOLUTION_HS); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(AllPins)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetResolution(PinListHF, DSP_RESOLUTION_HR); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR), DSP.GetResolution(PinListHF)); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(AllPins)); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the DUT impedance statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(DUT_IMPEDANCE_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin DUT_IMPEDANCE_STATEMENTS_LOOPBACK test\n"; 
         
    // Use helper function to create a structured variable that contains test values 
    FloatM1D    v = M1D(35.0, 40.0, 45.0, 50.0); 
    
    // DUT impedance setting isn't supported by DIGHSB.  It doesn't fault, but should always return value originally set. 
    DSP.SetDUTImpedance(AllPins, v); 
    CHECK_CLOSE(v, DSP.GetDUTImpedance(AllPins), EPSILON_LOW); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetDUTImpedance(PinListHF, M1D(11.1, 22.2)); 
    CHECK_CLOSE(M1D(11.1, 22.2), DSP.GetDUTImpedance(PinListHF), EPSILON_LOW); 
    CHECK_CLOSE(M1D(11.1, 22.2, 45.0, 50.0), DSP.GetDUTImpedance(AllPins), EPSILON_LOW); 
    
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetDUTImpedance(AllPins, 23.7); 
    CHECK_CLOSE(M1D(23.7, 23.7, 23.7, 23.7), DSP.GetDUTImpedance(AllPins), EPSILON_LOW); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the configuration statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(CONFIGURATION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin CONFIGURATION_STATEMENTS_LOOPBACK test\n"; 
    
    // Configuration setting isn't supported by DIGHSB.  It doesn't fault, but should always return value originally set. 
    DSP.SetConfiguration(AllPins, DSP_CONFIG_DIRECT); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(AllPins)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetConfiguration(PinListHF, DSP_CONFIG_NULL); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL), DSP.GetConfiguration(PinListHF)); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(AllPins)); 
 
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetConfiguration(AllPins, DSP_CONFIG_NULL); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_NULL), DSP.GetConfiguration(AllPins)); 
} 
 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the offset statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(OFFSET_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin OFFSET_STATEMENTS_LOOPBACK test\n"; 
         
    // Try setting mode of all pins 
    DSP.SetOffsetMode(AllPins, DSP_OFFSET_DUT); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_DUT, DSP_OFFSET_DUT, DSP_OFFSET_DUT, DSP_OFFSET_DUT), DSP.GetOffsetMode(AllPins)); 
    DSP.SetOffsetMode(AllPins, DSP_OFFSET_GROUND); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND), DSP.GetOffsetMode(AllPins)); 
    DSP.SetOffsetMode(AllPins, DSP_OFFSET_INTERNAL); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(AllPins)); 
    
    // Use helper function to create a structured variable that contains test values 
    FloatM1D    offset = M1D(1.6, 1.2, 1.7, 1.5);        
    
    // Try setting offset of all pins 
    DSP.SetCommonModeOffset(AllPins, offset); 
    CHECK_CLOSE(offset, DSP.GetCommonModeOffset(AllPins), EPSILON_LOW); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D    offsetHF = M1D(1.8, 2.2);        
    DSP.SetCommonModeOffset(PinListHF, offsetHF); 
    CHECK_CLOSE(M1D(1.8, 2.2), DSP.GetCommonModeOffset(PinListHF), EPSILON_LOW); 
    CHECK_CLOSE(M1D(1.8, 2.2, 1.7, 1.5), DSP.GetCommonModeOffset(AllPins), EPSILON_LOW); 
    
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetCommonModeOffset(AllPins, 2.1); 
    CHECK_CLOSE(M1D(2.1, 2.1, 2.1, 2.1), DSP.GetCommonModeOffset(AllPins), EPSILON_LOW); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the sample clock statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(SAMPLE_CLOCK_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin SAMPLE_CLOCK_SOURCE_STATEMENTS_LOOPBACK test\n"; 
  
    // Try setting clock source for all pins 
    DSP.SetClockSource(AllPins, DSP_CLOCK_INTERNAL); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL), DSP.GetClockSource(AllPins)); 
    
    // Try setting clock reference for all pins (can't use any value for DIGHSB other than DSP_CLOCK_REF_AUTO) 
    DSP.SetClockReference(AllPins, DSP_CLOCK_REF_AUTO); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(AllPins)); 
    
    // These next two must be in HUT 
    //CHECK(PrepSyncTable("SyncSetupA"));
    // DSP.SetClockSourceSyncRef(AllPins, "MyClockSourceSyncRef"); 
    // CHECK_EQUAL(StringS("MyClockSourceSyncRef"), DSP.GetClockSourceSyncRef(AllPins)); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the downconversion statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(DOWNCONVERSION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin DOWNCONVERSION_STATEMENTS_LOOPBACK test\n"; 
  
    // Use helper function to create a structured variable that contains test values 
    BoolM1D             state = M1D(true, true, true, true);     
    FloatM1D    carrier = M1D(30e6, 27.5e6, 29.3e6, 21.2e6);     
    FloatM1D    IF = M1D(2.0e6, 2.5e6, 2.9e6, 2.1e6);    
    FloatM1D    LO = M1D(28.0e6, 25.0e6, 26.4e6, 19.1e6);        
    
    // Try to enable downconversion on all pins 
    DSP.EnableDownconversionMode(AllPins, carrier, IF); 
    CHECK_EQUAL(state, DSP.GetDownconversionMode(AllPins)); 
    CHECK_CLOSE(carrier, DSP.GetCarrier(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(IF, DSP.GetIF(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(LO, DSP.GetLOFrequency(AllPins), EPSILON_HIGH); 
    
    // Try to disable downconversion on all pins 
    DSP.DisableDownconversionMode(AllPins); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetDownconversionMode(AllPins)); 
 
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D    carrierHF = M1D(31e6, 26.2e6);   
    FloatM1D    IFHF = M1D(2.5e6, 3.2e6);        
    FloatM1D    LOHF = M1D(28.5e6, 23.0e6);      
    DSP.EnableDownconversionMode(PinListHF, carrierHF, IFHF); 
    CHECK_EQUAL(M1D(true, true), DSP.GetDownconversionMode(PinListHF)); 
    CHECK_CLOSE(M1D(31e6, 26.2e6), DSP.GetCarrier(PinListHF), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2.5e6, 3.2e6), DSP.GetIF(PinListHF), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(28.5e6, 23.0e6), DSP.GetLOFrequency(PinListHF), EPSILON_HIGH); 
    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetDownconversionMode(AllPins)); 
    CHECK_CLOSE(M1D(31e6, 26.2e6, 0.0, 0.0), DSP.GetCarrier(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2.5e6, 3.2e6, 0.0, 0.0), DSP.GetIF(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(28.5e6, 23.0e6, 0.0, 0.0), DSP.GetLOFrequency(AllPins), EPSILON_HIGH); 
 
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.EnableDownconversionMode(AllPins, 29.9e6, 2.1e6); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetDownconversionMode(AllPins)); 
    CHECK_CLOSE(M1D(29.9e6, 29.9e6, 29.9e6, 29.9e6), DSP.GetCarrier(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2.1e6, 2.1e6, 2.1e6, 2.1e6), DSP.GetIF(AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(27.8e6, 27.8e6, 27.8e6, 27.8e6), DSP.GetLOFrequency(AllPins), EPSILON_HIGH); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the low precision mode statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(PRECISION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin PRECISION_STATEMENTS_LOOPBACK test\n"; 
 
    // Use helper function to create a structured variable that contains test values 
    BoolM1D             state = M1D(true, true, true, true); 
    
    // Try to enable for all pins        
    DSP.EnableLowPrecisionMode(AllPins); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetLowPrecisionMode(AllPins)); 
    
    // Try to disable for all pins       
    DSP.DisableLowPrecisionMode(AllPins); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowPrecisionMode(AllPins)); 
         
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.EnableLowPrecisionMode(PinListHF); 
    CHECK_EQUAL(M1D(true, true), DSP.GetLowPrecisionMode(PinListHF)); 
    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetLowPrecisionMode(AllPins)); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the low sampling mode statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(SAMPLING_MODE_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin SAMPLING_MODE_STATEMENTS_LOOPBACK test\n"; 
 
    // Use helper function to create a structured variable that contains test values 
    BoolM1D             state = M1D(true, true, true, true); 
    
    // Try to enable for all pins        
    DSP.EnableLowSamplingMode(AllPins); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetLowSamplingMode(AllPins)); 
    
    // Try to disable for all pins       
    DSP.DisableLowSamplingMode(AllPins); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(AllPins)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.EnableLowSamplingMode(PinListHF); 
    CHECK_EQUAL(M1D(true, true), DSP.GetLowSamplingMode(PinListHF)); 
    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetLowSamplingMode(AllPins)); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the timeout statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(TIMEOUT_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin TIMEOUT_STATEMENTS_LOOPBACK test\n"; 
 
    DSP.SetTimeout(0.003); 
    CHECK_EQUAL(FloatS(0.003), DSP.GetTimeout()); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the invalid measure value statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(INVALID_MEASURE_VALUE_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin INVALID_MEASURE_VALUE_STATEMENTS_LOOPBACK test\n"; 
 
    // Use helper function to create a structured variable that contains test values 
    FloatM1D            value = M1D(2e33, 1e33, 2.1e33, 1.1e33);
        
    // Try to set for all pins   
    DSP.SetInvalidMeasureValue(AllPins, value); 
    CHECK_EQUAL(value, DSP.GetInvalidMeasureValue(AllPins)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D            valueHF = M1D(2e32, 1e32); 
    DSP.SetInvalidMeasureValue(PinListHF, valueHF); 
    CHECK_CLOSE(M1D(2e32, 1e32), DSP.GetInvalidMeasureValue(PinListHF), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2e32, 1e32, 2.1e33, 1.1e33), DSP.GetInvalidMeasureValue(AllPins), EPSILON_HIGH); 
         
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetInvalidMeasureValue(AllPins, 6e31); 
    CHECK_CLOSE(M1D(6e31, 6e31, 6e31, 6e31), DSP.GetInvalidMeasureValue(AllPins), EPSILON_HIGH); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the function statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(FUNCTION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin FUNCTION_STATEMENTS_LOOPBACK test\n"; 
 
    // Function setting isn't supported by DIGHSB.  It doesn't fault, but should always simply return the initial value set. 
    DSP.SetFunction(AllPins, DSPFunctionS(DSP_FUNCTION_AC)); 
    CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(AllPins)); 
    DSP.SetFunction(AllPins, DSPFunctionS(DSP_FUNCTION_DC)); 
    CHECK_EQUAL(DSP_FUNCTION_DC, DSP.GetFunction(AllPins)); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the marker statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(MARKER_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin MARKER_STATEMENTS_LOOPBACK test\n"; 
 
    // Enable marker 1 and make sure that DSP_MARKER_ALL is accepted too. 
    DSP.EnableMarker(AllPins, DSP_MARKER_1); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetMarkerState(AllPins, DSP_MARKER_1)); 
 
    // Disable marker 1 
    DSP.DisableMarker(AllPins, DSP_MARKER_1); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetMarkerState(AllPins, DSP_MARKER_1)); 
 
    // Enable all markers, which should enable only DSP_MARKER_1 for DIGHSB 
    DSP.EnableMarker(AllPins, DSP_MARKER_ALL); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetMarkerState(AllPins, DSP_MARKER_1)); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the constraint statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(CONSTRAINT_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin CONSTRAINT_STATEMENTS_LOOPBACK test\n"; 
 
    FloatS1D    minFloat, maxFloat; 
    UnsignedS1D minUnsigned, maxUnsigned; 
    IntS1D              minInt, maxInt; 
         
    DSP.GetConstraints (AllPins, DSP_CONSTR_RANGE, maxFloat, minFloat); 
    CHECK_CLOSE(5.0, maxFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(5.0, maxFloat[1], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[1], EPSILON_LOW); 
 
    DSP.GetConstraints (AllPins, DSP_CONSTR_FILTER_FREQUENCY, maxFloat, minFloat); 
    CHECK_CLOSE(1e9, maxFloat[0], EPSILON_HIGH);  
    CHECK_CLOSE(0.0, minFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(1e9, maxFloat[1], EPSILON_HIGH);  
    CHECK_CLOSE(0.0, minFloat[1], EPSILON_LOW); 
 
    DSP.GetConstraints (AllPins, DSP_CONSTR_OFFSET, maxFloat, minFloat); 
    CHECK_CLOSE(5.0, maxFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(5.0, maxFloat[1], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[1], EPSILON_LOW); 
 
    DSP.GetConstraints (AllPins, DSP_CONSTR_POINTS, maxUnsigned, minUnsigned); 
    CHECK_EQUAL(16777216, maxUnsigned[0]); 
    CHECK_EQUAL(1, minUnsigned[0]); 
    CHECK_EQUAL(16777216, maxUnsigned[1]); 
    CHECK_EQUAL(1, minUnsigned[1]); 
 
    DSP.GetConstraints (AllPins, DSP_CONSTR_UTP_AVERAGES, maxUnsigned, minUnsigned); 
    CHECK_EQUAL(1024, maxUnsigned[0]); 
    CHECK_EQUAL(1, minUnsigned[0]); 
    CHECK_EQUAL(1024, maxUnsigned[1]); 
    CHECK_EQUAL(1, minUnsigned[1]); 
} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the waveform statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(WAVEFORM_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin WAVEFORM_STATEMENTS_LOOPBACK test\n"; 
 
    DSP.Initialize(AllPins);

    const char* realWaveformName = "MyRealArbitraryWaveform"; 
    const char* complexWaveformName = "MyComplexArbitraryWaveform"; 
    int                 pin = 0; 
 
    DSP.DisableDownconversionMode(AllPins); 
    DSP.DefineWaveform(realWaveformName, AllPins); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_REAL), DSP.GetWaveformType(realWaveformName)); 
 
    DSP.DefineComplexWaveform(complexWaveformName, AllPins); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_COMPLEX), DSP.GetWaveformType(complexWaveformName)); 
 
    DSP.DefineWaveform("MyWaveform", AllPins); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_REAL), DSP.GetWaveformType("MyWaveform")); 
 
    // Verify that there are three waveform names associated as expected (order is not guaranteed) 
    StringS1D   returnedNames = DSP.GetWaveformNames(PinHF); 
    CHECK_EQUAL(3, returnedNames.GetSize()); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyRealArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyComplexArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyWaveform")); 
 
    // Write out some waveform settings so that we can check them after a Prepare statement is invoked 
    DSP.SetSamplesPerPoint(realWaveformName, 8, DSP_MEASURE_SAMPLES); 
    DSP.SetUTPAveraging(realWaveformName, 3); 
    DSP.SetBandRejectFilter(realWaveformName, DSP_FILTER_BYPASS); 
    DSP.SetFilter(realWaveformName, DSP_FILTER_LOW_PASS, 20e6);     // Should resolve to 22MHz 
    DSP.SetRange(realWaveformName, 1.15);                           // Should resolve to 1.25 volts 
    DSP.SetPoints(realWaveformName, 100); 
    DSP.SetSampleRate(realWaveformName, 100e6); 
    DSP.DisableLowSamplingMode(AllPins); 
    DSP.SetLoopCount(realWaveformName, 10); 
 
    // Select and prepare waveform so we can read back pin oriented waveform settings and read simulated data. 
    DSP.Select(realWaveformName, AllPins); 
    DSP.Prepare(); 
 
    // Read back prepared settings 
    CHECK_EQUAL(M((unsigned)100, (unsigned)100), DSP.GetPoints(realWaveformName)); 
    CHECK_EQUAL(S((unsigned)8), DSP.GetSamplesPerPoint(realWaveformName)); 
    CHECK_EQUAL(ES<DSP_MEASURE_MODE>(DSP_MEASURE_SAMPLES), DSP.GetMeasureMode(realWaveformName)); 
    CHECK_EQUAL(S((unsigned)3), DSP.GetUTPAveraging(realWaveformName)); 
    CHECK_EQUAL(EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS), DSP.GetBandRejectFilter(realWaveformName, AllPins)); 
    CHECK_EQUAL(EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS), DSP.GetFilter(realWaveformName, AllPins)); 
    CHECK_CLOSE(M1D(22e6, 22e6, 22e6, 22e6), DSP.GetFilterFrequency(realWaveformName, AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(100e6, 100e6, 100e6, 100e6), DSP.GetSampleRate(realWaveformName, AllPins), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(1.25, 1.25, 1.25, 1.25), DSP.GetRange(realWaveformName, AllPins), EPSILON_LOW); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(AllPins)); 
    CHECK_EQUAL(M((unsigned)10, (unsigned)10), DSP.GetLoopCount(realWaveformName)); 
 
    // Start the digitizer and wait for capture to finish 
    DSP.Start(AllPins); 
    DSP.Wait(AllPins); 
 
    // Check reading of real captured data (which in this case is our simulated data passed in) 
    FloatM2D    simRealData(AllPins.GetNumPins(), 100); 
        for (pin=0; pin<AllPins.GetNumPins(); pin++) 
        { 
        for (int i=0; i<100; i++) 
        { 
                simRealData[SITE_1][pin][i] = 0.5 + i * 0.01; 
                simRealData[SITE_2][pin][i] = 1.0 + i * 0.01; 
                } 
    } 
    FloatM2D realData; 
    DSP.ReadWaveform(realWaveformName, AllPins, realData, simRealData); 
    CHECK(realData == simRealData); 
 
    // Read the overrange flag (DIGHSB driver should raise overrange in simulation if sim data > max range, which we set to 1.25V) 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.ReadOverrangeFlag(AllPins)); 
 
    // Check reading of complex captured data (which in this case is our simulated data passed in) 
    DSP.SetPoints(complexWaveformName, 100); 
    DSP.SetSampleRate(complexWaveformName, 75e6); 
    DSP.SetFilter(complexWaveformName, DSP_FILTER_BYPASS, 0.0); 
    DSP.Select(complexWaveformName, AllPins); 
    DSP.Prepare(); 
    DSP.Start(AllPins); 
    DSP.Wait(AllPins); 
    FloatM2D    simComplexData(AllPins.GetNumPins(), 200); 
        for (pin=0; pin<AllPins.GetNumPins(); pin++) 
        { 
        for (int i=0; i<200; i++) 
        { 
                simComplexData[SITE_1][pin][i] = 0.5 + i * 0.01; 
                simComplexData[SITE_2][pin][i] = 1.0 + i * 0.01; 
                } 
    } 
    FloatM2D complexData; 
    DSP.ReadWaveform(complexWaveformName, AllPins, complexData, simComplexData); 
    CHECK(complexData == simComplexData); 
         
    // Loopback simulated data for marker 1 
    UnsignedM2D simData(AllPins.GetNumPins(), 10, 666); 
    UnsignedM2D data(AllPins.GetNumPins(), 10, 111); 
    DSP.ReadMarkers("MyWaveform", AllPins, DSP_MARKER_1, data, simData); 
    CHECK(data == simData); 
 
    // Delete a single waveform from PinHF 
    DSP.DeleteWaveform("MyWaveform"); 
    returnedNames = DSP.GetWaveformNames(PinHF); 
    CHECK_EQUAL(2, returnedNames.GetSize()); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyRealArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyComplexArbitraryWaveform")); 
}


TEST(SAMPLE_RATES_DECIMATION_RATIO)
{
    cout << "EUT => Begin SAMPLE_RATES_AND_DECIMATION_RATIO test\n"; 

    PinML dighsbPin("HF");
    UnsignedM1D ratio(dighsbPin.GetNumPins(), 0);

    DSP.Initialize(dighsbPin);

#if 0
    // Setup Measure Complex Waveform
    DSP.DefineComplexWaveform ("MsrComplexWave", dighsbPin);
    DSP.SetLoopCount          ("MsrComplexWave", 4);
    DSP.SetSampleRate         ("MsrComplexWave", 3.2e6);
    DSP.SetPoints             ("MsrComplexWave", 16);
    DSP.SetFilter             ("MsrComplexWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrComplexWave", 1.0);

    DSP.EnableDownconversionMode  (dighsbPin,  1.1e6, 0.0);
    DSP.Select             ("MsrComplexWave", dighsbPin);
    DSP.Prepare            ();
    UnsignedM1D ratio1 = DSP.GetDecimationRatio (dighsbPin);
    ratio1.Print();
#endif

    // Setup Measure non-Complex Waveform
    DSP.DefineWaveform        ("MsrWave", dighsbPin);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 1.0);

    // Setup Digitizer
    DSP.DisableDownconversionMode  (dighsbPin);

    cout << "EUT =====> Begin DisableLowSamplingMode()\n";

    DSP.DisableLowSamplingMode    (dighsbPin);
    
    DSP.SetSampleRate      ("MsrWave", 761);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();                                //should fault; below 763Hz
    ratio = DSP.GetDecimationRatio (dighsbPin);

    DSP.SetSampleRate      ("MsrWave", 763);
    DSP.Select             ("MsrWave", dighsbPin);                                                 //          low         effective
    DSP.Prepare            ();                                                                     //     dec  sampling    SR
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),   16), DSP.GetDecimationRatio(dighsbPin)   ); // 
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(), 4096), DSP.GetPointClockDivider(dighsbPin) ); // SR x 16 x 4096     = 50.003968MHz

    DSP.SetSampleRate      ("MsrWave", 3.1e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),   16), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    2), DSP.GetPointClockDivider(dighsbPin) );  // SR x 16 x 2       = 99.2 MHz

    DSP.SetSampleRate      ("MsrWave", 3.2e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),   16), DSP.GetDecimationRatio(dighsbPin)   ); 
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x 16 x 1       = 51.2 MHz

    DSP.SetSampleRate      ("MsrWave", 12.4e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  8 x 1       = 99.2 MHz

    DSP.SetSampleRate      ("MsrWave", 25e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    4), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  4 x 1       = 100. MHz

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    2), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  2 x 1       = 99.8 MHz

    DSP.SetSampleRate      ("MsrWave", 50.01e6);
    DSP.Select             ("MsrWave", dighsbPin);           
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x    x 1       = 50.01MHz

    DSP.SetSampleRate      ("MsrWave", 12.6e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    4), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  4 x 1       = 50.40MHz

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  8 x 1       = 50.00MHz

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.SetDecimationRatio ("MsrWave", 8);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );  // SR x  8 x 1       = 100.00MHz

    DSP.SetSampleRate      ("MsrWave", 763);
   //	 DSP.SetDecimationRatio ("MsrWave", 16);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),   16), DSP.GetDecimationRatio(dighsbPin)   );  
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(), 4096), DSP.GetPointClockDivider(dighsbPin) ); 

    DSP.DeleteAllWaveforms ();

    DSP.Initialize(dighsbPin);
    DSP.DefineWaveform        ("MsrWave", dighsbPin);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 1.0);

    // Setup Digitizer
    DSP.DisableDownconversionMode  (dighsbPin);

    cout << "EUT =====> Begin EnableLowSamplingMode()\n";
    DSP.EnableLowSamplingMode    (dighsbPin);

    DSP.SetSampleRate      ("MsrWave", 12.20e3);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();                                //should fault; below 763Hz
    ratio = DSP.GetDecimationRatio (dighsbPin);
    ratio.Print();

    DSP.SetSampleRate      ("MsrWave", 12.22e3);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio(dighsbPin)   ); 
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(), 4096), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 4096    = 50.053120MHz

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio(dighsbPin)   );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    2), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 2       = 99.8MHz

    DSP.SetSampleRate      ("MsrWave", 50e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 1       = 50.0 MHz

    DSP.SetSampleRate      ("MsrWave", 12.4e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 8       = 99.2 MHz

    DSP.SetSampleRate      ("MsrWave", 25e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    4), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 4       = 100.0 MHz

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", dighsbPin);           
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    2), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 2       = 100.0 MHz

    DSP.SetSampleRate      ("MsrWave", 50.01e6);
    DSP.Select             ("MsrWave", dighsbPin); 
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 1       = 50.01 MHz

    DSP.SetSampleRate      ("MsrWave", 12.6e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    4), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 4       = 50.40 MHz

    DSP.SetSampleRate      ("MsrWave", 12.6e6);
    DSP.SetDecimationRatio ("MsrWave", 8);   // no effect; if low sample clock mode is enabled - do not use decimation
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    4), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 4       = 50.40MHz

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 8       = 100.0 MHz

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.SetDecimationRatio ("MsrWave", 8);   // no effect; if low sample clock mode is enabled - do not use decimation
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    1), DSP.GetDecimationRatio (dighsbPin)  );   
    CHECK_EQUAL( UnsignedM1D(dighsbPin.GetNumPins(),    8), DSP.GetPointClockDivider(dighsbPin) );   // SR x    x 8       = 100.0 MHz

    DSP.DeleteAllWaveforms ();
}

TEST(PREPARE)
{
    cout << "EUT => Begin PREPARE test\n"; 

    PinML awghsbPin("AwghsbPin");
    PinML dighsbPin("HF");
    PinML dighsbPinBL1("DIGHSB_BL1");

    DSP.Initialize(awghsbPin+dighsbPin);

    // Setup Measure Complex Waveform
    DSP.DefineComplexWaveform ("MsrComplexWave", dighsbPin);
    DSP.SetLoopCount          ("MsrComplexWave", 4);
    DSP.SetSampleRate         ("MsrComplexWave", 3.2e6);
    DSP.SetPoints             ("MsrComplexWave", 16);
    DSP.SetFilter             ("MsrComplexWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrComplexWave", 1.0);

    // Setup Measure non-Complex Waveform
    DSP.DefineWaveform        ("MsrWave", dighsbPin + dighsbPinBL1);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetSampleRate         ("MsrWave", 3.2e6);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 1.0);
    DSP.SetUTPAveraging       ("MsrWave", 4); 

    // Setup Measure Ramp Waveform
    DSP.DefineRampWaveform    ("MsrRampWave", dighsbPin, 0.75, 0.75, 1000);
    DSP.SetLoopCount          ("MsrRampWave", 4);
    DSP.SetSampleRate         ("MsrRampWave", 3.2e6);
    DSP.SetPoints             ("MsrRampWave", 16);
    DSP.SetFilter             ("MsrRampWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrRampWave", 1.0);

    // Setup Digitizer
    DSP.Connect                   (dighsbPin, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode    (dighsbPin);
    DSP.EnableDownconversionMode  (dighsbPin,  1.1e6, 0.0);
    DSP.SetOffsetMode             (dighsbPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (dighsbPin, 0.0);              


    // Setup Source Waveform
    DSP.DefineRampWaveform("RampWave", awghsbPin, 0.75, 0.75, 1000);
    DSP.SetFilter         ("RampWave", DSP_FILTER_BYPASS, 0.0);
    DSP.SetSampleRate     ("RampWave", 100e6);
    DSP.SetRange          ("RampWave", 1.0);
    DSP.SetLoopCount      ("RampWave", 0);
    DSP.LoadWaveform      ("RampWave");

    // Setup Awghsb
    DSP.SetOffsetMode      (awghsbPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(awghsbPin, 0.0);
    DSP.SetGain            (awghsbPin, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain            (awghsbPin, 1.0, DSP_ANALOG_GAIN);

    cout << "EUT =>     Preparing awghsb and dighsb \n"; 
    DSP.Select             ("MsrComplexWave", dighsbPin);
    DSP.Select             ("RampWave", awghsbPin);
    DSP.Prepare            ();
    
    cout << "EUT =>     Preparing dighsb \n"; 
    DSP.Select             ("MsrComplexWave", dighsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing awghsb \n"; 
    DSP.Select             ("RampWave", awghsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing non-complex waveform for dighsb with Downconversion Enabled- should fault \n"; 
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();

    DSP.DisableDownconversionMode  (dighsbPin);

    cout << "EUT =>     Preparing non-complex waveform for dighsb with Downconversion Disabled\n"; 
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing non-arbitrary  waveform for dighsb - should fault \n"; 
    DSP.Select             ("MsrRampWave", dighsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing waveform with UTP Averaging on HW baseline less than 3 - should fault \n"; 
    DSP.Select             ("MsrWave", dighsbPinBL1);
    DSP.Prepare            ();
} 


//-------------------------------------------------------------------------------------------------------------------------- 
// Tests all statements which will produce a fault 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(FAULTY_STATEMENTS) 
{ 
    cout << "EUT => Begin FAULTY_STATEMENTS test\n"; 
 
    // DSP_LOOPBACK path (with any mode) should fault for DIGHSB 
    cout << "EUT =>     Use of DSP_LOOPBACK path (with any mode) should fault" << endl; 
    DSP.Connect(AllPins, DSP_LOOPBACK, DSP_MODE_SE); 
 
    // DSP_MODE_PSEUDO_DIFF mode (with any path) should fault for DIGHSB 
    cout << "EUT =>     Use of DSP_MODE_PSEUDO_DIFF mode (with any path) should fault" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF); 
 
    // DSP_TO_DUT path doesn't support modes DSP_MODE_SE_SHORTED 
    cout << "EUT =>     Use of DSP_TO_DUT path with DSP_MODE_SE_SHORTED mode should fault" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_SE_SHORTED); 
 
    // DSP_TO_DUT path doesn't support modes DSP_MODE_DIFF_SHORTED 
    cout << "EUT =>     Use of DSP_TO_DUT path with DSP_MODE_DIFF_SHORTED mode should fault" << endl; 
    DSP.Connect(AllPins, DSP_TO_DUT, DSP_MODE_DIFF_SHORTED); 
 
    // Use of SetGain or GetGain should fault for DIGHSB 
    cout << "EUT =>     Use of SetGain statement should fault" << endl; 
    DSP.SetGain(AllPins, 0.2, DSP_ANALOG_GAIN);  
    DSP.SetGain(AllPins, 0.2, DSP_DIGITAL_GAIN);  
    cout << "EUT =>     Use of GetGain statement should fault" << endl; 
    FloatM1D gain = DSP.GetGain(AllPins, DSP_DIGITAL_GAIN);  
    CHECK(gain == UTL_VOID_VALUE);
    gain = DSP.GetGain(AllPins, DSP_ANALOG_GAIN); 
    CHECK(gain == UTL_VOID_VALUE);
 
    // Use of SetClockSource with argument of DSP_CLOCK_AWG should fault 
    cout << "EUT =>     Use of SetClockSource with argument of DSP_CLOCK_AWG should fault" << endl; 
    DSP.SetClockSource(AllPins, DSP_CLOCK_AWG); 
 
    // Use of SetClockSource with argument of DSP_CLOCK_DUT should fault 
    cout << "EUT =>     Use of SetClockSource with argument of DSP_CLOCK_DUT should fault" << endl; 
    DSP.SetClockSource(AllPins, DSP_CLOCK_DUT); 
 
    // Use of SetClockSource with argument of DSP_CLOCK_EXTERNAL should fault 
    cout << "EUT =>     Use of SetClockSource with argument of DSP_CLOCK_EXTERNAL should fault" << endl; 
    DSP.SetClockSource(AllPins, DSP_CLOCK_EXTERNAL); 
 
    // Use of SetClockSource with argument of DSP_CLOCK_SYNCBUS should fault 
    cout << "EUT =>     Use of SetClockSource with argument of DSP_CLOCK_SYNCBUS should fault" << endl; 
    DSP.SetClockSource(AllPins, DSP_CLOCK_SYNCBUS); 
 
    // Use of SetClockReference with argument of DSP_CLOCK_REF_DDS1 or DSP_CLOCK_REF_DDS2 should fault 
    cout << "EUT =>     Use of SetClockReference with argument of DSP_CLOCK_REF_DDS1 should fault" << endl; 
    DSP.SetClockReference(AllPins, DSP_CLOCK_REF_DDS1); 
        cout << "EUT =>     Use of SetClockReference with argument of DSP_CLOCK_REF_DDS2 should fault" << endl; 
    DSP.SetClockReference(AllPins, DSP_CLOCK_REF_DDS2); 

//     This syntax no longer exists.  See CLOCK.Set etc.    
//
//     // Use of SetOutputClock, GetOutputClockMode or GetOutputClockFrequency should fault for DIGHSB 
//     cout << "EUT =>     Use of SetOutputClock statement should fault" << endl; 
//     DSP.SetOutputClock(AllPins, DSP_CLOCK_MODE_OFF, M1D(1e3, 1e3)); 
//     cout << "EUT =>     Use of GetOutputClockMode statement should fault" << endl; 
//     DSP.GetOutputClockMode(AllPins); 
//     cout << "EUT =>     Use of GetOutputClockFrequency statement should fault" << endl; 
//     DSP.GetOutputClockFrequency(AllPins); 
     
    // Use of any statements relating to interpolation should fault for DIGHSB 
    cout << "EUT =>     Use of SetInterpolationRatio statement should fault" << endl; 
//    DSP.SetInterpolationRatio(AllPins, 2); 
    UnsignedM1D ir = DSP.GetInterpolationRatio(AllPins); 
    CHECK(ir == UTL_VOID_VALUE);
    cout << "EUT =>     Use of EnableInterpolationMode statement should fault" << endl; 
    DSP.EnableInterpolationMode(AllPins); 
    cout << "EUT =>     Use of DisableInterpolationMode statement should fault" << endl; 
    DSP.DisableInterpolationMode(AllPins); 
    BoolM1D imod = DSP.GetInterpolationMode(AllPins); 
    CHECK(imod == (int)UTL_VOID_VALUE);
     
    // Use of any statements relating to upconversion should fault for DIGHSB 
    cout << "EUT =>     Use of EnableUpconversionMode statement should fault" << endl; 
    DSP.EnableUpconversionMode(AllPins, 1e6, DSP_Q_NORMAL); 
    cout << "EUT =>     Use of DisableUpconversionMode statement should fault" << endl; 
    DSP.DisableUpconversionMode(AllPins); 
    BoolM1D ucmod = DSP.GetUpconversionMode(AllPins); 
    CHECK(ucmod == (int)UTL_VOID_VALUE);
    DSPQInversionM1D qinv = DSP.GetQInversion(AllPins); 
    CHECK(qinv == (int)UTL_VOID_VALUE);
    
    CHECK(PrepSyncTable("SyncSetupA"));
    // Use of ConnectDUTTrigger should fault for DIGHSB 
    cout << "EUT =>     Use of ConnectDUTTrigger should fault" << endl; 
    //           DSP.ConnectDUTTrigger(AllPins, DSP_TRIGGER_START); 
    DSP.ConnectDUTTrigger(AllPins, DSP_TRIGGER_START, DSP_TRIGGER_RISING); 
 
    // Use of trigger types DSP_TRIGGER_STOP, DSP_TRIGGER_NEXT or DSP_TRIGGER_GATE should fault for DIGHSB 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_STOP should fault" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_STOP); 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_NEXT should fault" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_NEXT); 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_GATE should fault" << endl; 
    DSP.DisconnectTrigger(AllPins, DSP_TRIGGER_GATE); 
 
    // Use of trigger events DSP_TRIGGER_HIGH, DSP_TRIGGER_LOW, DSP_TRIGGER_FALLING or DSP_TRIGGER_ANY_EDGE should fault for DIGHSB 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_HIGH should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_HIGH); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_LOW should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_LOW); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_FALLING should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_FALLING); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_FALLING should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_ANY_EDGE);
    cout << "EUT =>     Use of ConnectTrigger with count, period and trigger event DSP_TRIGGER_STEP should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_STEP );
    cout << "EUT =>     Use of ConnectTrigger with count, period and trigger event DSP_TRIGGER_LOOP should fault" << endl; 
    DSP.ConnectTrigger(AllPins, DSP_TRIGGER_LOOP );

    // Use of GenerateInternalTriggers should fault for DIGHSB 
    //      cout << "Use of GenerateInternalTriggers statement should fault" << endl; 
    //      DSP.GenerateInternalTriggers(AllPins, 3, 0.005); 
 
    // Use of any statements relating to sequencing should fault for DIGHSB 
    cout << "EUT =>     Use of SetSequencerFlag statement should fault" << endl; 
    DSP.SetSequencerFlag(AllPins, DSP_SEQUENCER_FLAG_1, M1D(true, true)); 
    cout << "EUT =>     Use of WaitForSequencerFlag statement should fault" << endl; 
    DSP.WaitForSequencerFlag(AllPins, DSP_SEQUENCER_FLAG_1, M1D(true, true)); 
    cout << "EUT =>     Use of ReadSequencerFlag statement should fault" << endl; 
    DSP.ReadSequencerFlag(AllPins, EnumM1D<DSP_SEQUENCER_FLAG>(DSP_SEQUENCER_FLAG_1, DSP_SEQUENCER_FLAG_1)); 
 
    // Use of SetStaticDCOutput should fault for DIGHSB 
    cout << "EUT =>     Use of SetStaticDCOutput statement should fault" << endl; 
    DSP.SetStaticDCOutput(AllPins, FloatM1D(AllPins.GetNumPins(), 0.001)); 
 
    // Use of any statements relating to generated waveforms should fault for DIGHSB 
    cout << "EUT =>     Use of DefineSineWaveform statement should fault" << endl; 
    DSP.DefineSineWaveform("MySineWaveform", AllPins, FloatM(0.0), FloatM(0.0), FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
    ////////////////////////////////////////////DSP.DefineNullSineWaveform("MyNullSineWaveform", AllPins, FloatM(0.0), 0); 
    cout << "EUT =>     Use of DefineRampWaveform statement should fault" << endl; 
    DSP.DefineRampWaveform("MyRampWaveform", AllPins, FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
    cout << "EUT =>     Use of DefineTriangleWaveform statement should fault" << endl; 
    DSP.DefineTriangleWaveform("MyTriangleWaveform", AllPins, FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
 
    // Use of any statements relating to sequences should fault for DIGHSB 
    DSPSequenceSetupStruct  settings; 
    settings.WaveformName = "MyRealArbitraryWaveform"; 
    cout << "EUT =>     Use of DefineSequence statement should fault" << endl; 
    DSP.DefineSequence("MySequence", AllPins);  
    cout << "EUT =>     Use of AddWavelet statement should fault" << endl; 
    DSP.AddWavelet("MySequence", settings); 
    cout << "EUT =>     Use of DeleteSequence statement should fault" << endl; 
    DSP.DeleteSequence("MySequence"); 
    cout << "EUT =>     Use of DeleteAllSequences statement should fault" << endl; 
    DSP.DeleteAllSequences(); 
    cout << "EUT =>     Use of GetWaveletSettings statement should fault" << endl; 
    DSP.GetWaveletSettings("MySequence", 0); 
    cout << "EUT =>     Use of GetSequenceNames statement should fault" << endl; 
    DSP.GetSequenceNames(PinHF); 
 
    // Any sine wave oriented statements should fault for DIGHSB 
    cout << "EUT =>     Use of GetSineAmplitude statement should fault" << endl; 
    DSP.GetSineAmplitude("MySineWaveform"); 
    cout << "EUT =>     Use of GetSineOffset statement should fault" << endl; 
    DSP.GetSineOffset("MySineWaveform"); 
    cout << "EUT =>     Use of GetSineFrequency statement should fault" << endl; 
    DSP.GetSineFrequency("MySineWaveform"); 
    cout << "EUT =>     Use of GetSinePhase statement should fault" << endl; 
    DSP.GetSinePhase("MySineWaveform"); 
 
    // Any ramp wave oriented statements should fault for DIGHSB 
    cout << "EUT =>     Use of GetRampStartLevel statement should fault" << endl; 
    DSP.GetRampStartLevel("MyRampWaveform"); 
    cout << "EUT =>     Use of GetRampStopLevel statement should fault" << endl; 
    DSP.GetRampStopLevel("MyRampWaveform"); 
 
    // Any triangle wave oriented statements should fault for DIGHSB 
    cout << "EUT =>     Use of GetTriangleStartLevel statement should fault" << endl; 
    DSP.GetTriangleStartLevel("MyTriangleWaveform"); 
    cout << "EUT =>     Use of GetTrianglePeakLevel statement should fault" << endl; 
    DSP.GetTrianglePeakLevel("MyTriangleWaveform"); 
 
    // Any load waveform statements should fault for DIGHSB 
    FloatM1D    data(10); 
    cout << "EUT =>     Use of any of the four variants of LoadWaveform  statement should fault" << endl; 
    DSP.LoadWaveform("MySineWaveform"); 
    DSP.LoadWaveform("MySineWaveform", 0.5); 
    DSP.LoadWaveform("MySineWaveform", data); 
    DSP.LoadWaveform("MySineWaveform", data, 0.5); 
 
    // Any load normalized waveform statements should fault for DIGHSB 
    cout << "EUT =>     Use of any of the two variants of LoadNormalizedWaveform  statement should fault" << endl; 
    DSP.LoadNormalizedWaveform("MySineWaveform", data); 
    DSP.LoadNormalizedWaveform("MySineWaveform", data, 0.5); 
 
    // Any marker statements using DSP_MARKER_2 should fault for DIGHSB 
    cout << "EUT =>     Use of EnableMarker statement with DSP_MARKER_2 should fault" << endl; 
    DSP.EnableMarker(AllPins, DSP_MARKER_2); 
    cout << "EUT =>     Use of DisableMarker statement with DSP_MARKER_2 should fault" << endl; 
    DSP.DisableMarker(AllPins, DSP_MARKER_2); 
    cout << "EUT =>     Use of GetMarkerState statement with DSP_MARKER_2 should fault" << endl; 
    DSP.GetMarkerState(AllPins, DSP_MARKER_2); 
 
    // Loading of markers should fault for DIGHSB 
    cout << "EUT =>     Use of LoadMarkers statement should fault" << endl; 
    UnsignedM2D markerData(10, 666); 
    DSP.LoadMarkers("MySineWaveform", AllPins, DSP_MARKER_1, markerData); 

	// Range and offset whould be within spec:
    DSP.DefineWaveform		("MyWave", AllPins); 
    DSP.SetRange			("MyWave", 1); 
    DSP.SetPoints			("MyWave", 100); 
    DSP.SetSampleRate		("MyWave", 100e6); 
    DSP.SetOffsetMode      	(AllPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset	(AllPins, -5);              
    DSP.Select             	("MyWave", AllPins);
    DSP.Prepare            	();

    cout << "EUT =>     Use of ReadWaveform statement for Sequence should fault" << endl; 
    DSP.DefineSequence("seq2", AllPins);
    FloatM2D data2(AllPins.GetNumPins(), 100, 1.23);
    FloatM2D sim_data2(AllPins.GetNumPins(), 100, 1.23);
    DSP.ReadWaveform("seq2", AllPins, data2, sim_data2);
} 

 
//-------------------------------------------------------------------------------------------------------------------------- 
// Testing of the ReadWaveform in simulation
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(READWAVEFORM_STATEMENTS) 
{ 
    cout << "EUT => Begin READWAVEFORM_STATEMENTS\n"; 

    PinML dighsbPin("HF");
    DSP.Initialize(dighsbPin);

    const char* WaveformName = "chuck"; 

    DSP.DefineComplexWaveform (WaveformName, dighsbPin ); 
    DSP.SetSampleRate         (WaveformName, 10e6); 
    DSP.SetRange              (WaveformName, 1.0);					 
    DSP.SetPoints             (WaveformName, 4096); 
    DSP.SetFilter             (WaveformName, DSP_FILTER_LOW_PASS, 50e6); 
    DSP.Select                (WaveformName, dighsbPin);

    DSP.EnableDownconversionMode (dighsbPin, 1.01e6, 0.0); 
    DSP.SetOffsetMode            (dighsbPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset      (dighsbPin, 0.0);              

    DSP.Prepare();
	
    // Start the digitizer and wait for capture to finish
    DSP.Start(dighsbPin);
    DSP.Wait (dighsbPin);

    FloatM simData(0.2345);

    // Read back data using sized SV array
    FloatM2D waveData(dighsbPin.GetNumPins(), 8192);
    DSP.ReadWaveform(WaveformName, dighsbPin, waveData, FloatM(0.2345));
    CHECK_EQUAL( 8192, waveData.GetSize() );
    
    FloatM2D waveData1;
    DSP.ReadWaveform(WaveformName, dighsbPin, waveData1, simData);
    CHECK_EQUAL( 8192, waveData1.GetSize() );

    FloatM2D waveData2;
    DSP.ReadWaveform(WaveformName, dighsbPin, waveData2, FloatM2D(UTL_VOID));
    CHECK_EQUAL( 8192, waveData2.GetSize() );

    FloatM1D waveData3;
    DSP.ReadWaveform(WaveformName, dighsbPin[0], waveData3, FloatM1D(UTL_VOID));
    CHECK_EQUAL( 8192, waveData3.GetSize() );

    FloatM1D waveData4;
    DSP.ReadWaveform(WaveformName, dighsbPin[0], waveData4, FloatM(0.3333));
    CHECK_EQUAL( 8192, waveData4.GetSize() );
}

TEST(VerifySPR)
{
    cout << "EUT => SPR Verification\n"; 

    PinML dighsbPin("HF");
    DSP.Initialize(dighsbPin);

    cout << "EUT =>     Checking for SPR141027\n"; 

    DSP.DefineWaveform        ("SPR141027_wave", dighsbPin ); 
    DSP.SetSampleRate         ("SPR141027_wave", 10e6); 
    DSP.SetRange              ("SPR141027_wave", 1.0);					 
    DSP.SetPoints             ("SPR141027_wave", 4); 
    DSP.SetFilter             ("SPR141027_wave", DSP_FILTER_LOW_PASS, 50e6); 
    DSP.SetLoopCount          ("SPR141027_wave", 65536); 
    DSP.Select                ("SPR141027_wave", dighsbPin);
    DSP.Prepare();     // should fault

    DSP.SetLoopCount          ("SPR141027_wave", 65535); 
    DSP.Select                ("SPR141027_wave", dighsbPin);
    DSP.Prepare();     // should not fault fault

    DSP.DeleteWaveform("SPR141027_wave");

    cout << "EUT =>     Checking for SPR140192\n";
    DSP.ConnectDZ(dighsbPin, UTL::DSP_DZ_REMOTE);
    CHECK_EQUAL(DSPConnectDZModeM1D(dighsbPin.GetNumPins(), DSP_DZ_REMOTE), DSP.GetConnectDZMode(dighsbPin));
    DSP.ConnectDZ(dighsbPin, UTL::DSP_DZ_LOCAL);
    CHECK_EQUAL(DSPConnectDZModeM1D(dighsbPin.GetNumPins(), DSP_DZ_LOCAL),  DSP.GetConnectDZMode(dighsbPin));

    cout << "EUT =>     Checking for SPR137748" << endl; 

    PinML msrPins("HF+LF");
    DSP.DefineWaveform ("measure", msrPins);
    DSP.SetSampleRate  ("measure", 6.25e5); 
    DSP.SetRange       ("measure", 1);					 
    DSP.SetPoints      ("measure", 4096); 
    DSP.SetFilter      ("measure", DSP_FILTER_LOW_PASS, 50e6); 

    DSP.DisableDownconversionMode (msrPins); 
    DSP.DisableLowSamplingMode    (msrPins);
    DSP.SetOffsetMode             (msrPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (msrPins, 0.0);              

    // Select and prepare waveform
    DSP.Select("measure", msrPins);
    DSP.Prepare();
    DSP.Start(msrPins);


    cout << "EUT =>     Checking for SPR188048" << endl;


    DSP.DefineWaveform ("wave", msrPins);
    DSP.SetSampleRate  ("wave", 6.25e5);
    DSP.SetRange       ("wave", UTL_VOID);
    DSP.SetPoints      ("wave", 4096);
    DSP.SetFilter      ("wave", DSP_FILTER_LOW_PASS, 50e6);
    DSP.SetLoopCount   ("wave", 0);

    DSP.DisableDownconversionMode (msrPins);
    DSP.DisableLowSamplingMode    (msrPins);
    DSP.SetOffsetMode             (msrPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (msrPins, 0.0);

    CHECK_EQUAL(0, DSP.GetLoopCount("wave"));
    CHECK_EQUAL(4096, DSP.GetPoints("wave"));
    CHECK_EQUAL(UTL_VOID, DSP.GetRange("wave",msrPins));

    // Select and prepare waveform
    DSP.Select("wave", msrPins);
    Sites laodedSites = ActiveSites;

    RunTime.SetActiveSites(SITE_1);
    DSP.Prepare();
    DSP.Start(msrPins);
    RunTime.SetActiveSites(laodedSites);

    //check that DSP.Prepare() does not change waveform parameters.
    CHECK_EQUAL(0, DSP.GetLoopCount("wave"));
    CHECK_EQUAL(4096, DSP.GetPoints("wave"));
    CHECK_EQUAL(UTL_VOID, DSP.GetRange("wave",msrPins));

    //cout << "EUT =>     Checking for SPRxxxxx\n";   <--- next spr goes here
}


