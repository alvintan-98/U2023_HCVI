/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
// 
// TestDignhLibEUT.cpp 
// 
// EUT for DIGNH (doesn't require real hardware, can be used with simulated tester) 
// 
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
 
// Include Files 
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h" 
#include <unit_test/LtxUtso.h> 

#define CHECK_FAULTS    1 
#define EPSILON_LOW             1e-6 
#define EPSILON_HIGH    1e-3 
 
// File scope globals 
namespace {
  PinM     Pins12;      
  PinM     Pins34;
  PinM     Pins56;      
  PinM     Pins78;
 
// Define of a PinML for testing.  If adapterboard used for testing changes, just change which pins are added here.  Also, 
// assume that we have two boards each with four channels. 
  PinML    PinList1_4; 
  PinML    PinList5_8; 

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

 
    Pins12 = "pins12"; 
    CHECK_EQUAL(true, Pins12.Valid()); 
 
    Pins34 = "pins34"; 
    CHECK_EQUAL(true, Pins34.Valid()); 

    Pins56 = "pins56"; 
    CHECK_EQUAL(true, Pins56.Valid()); 
 
    Pins78 = "pins78"; 
    CHECK_EQUAL(true, Pins78.Valid()); 

    PinList1_4 =  Pins12 + Pins34;
    CHECK_EQUAL(true, PinList1_4.Valid());

    PinList5_8 = Pins56 + Pins78;
    CHECK_EQUAL(true, PinList5_8.Valid());
 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Test initialization of board.  At this point, we are assuming that the normal loopback mechanisms work.  We can verify 
// only pin oriented settings.  Any settings that are waveform oriented must be tested in the WAVEFORMS test. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(INITIALIZATION) 
{ 
    cout << "EUT => Begin INITIALIZATION test\n"; 
    // Initialize pins 
    DSP.Initialize(PinList1_4); 
    DSP.Initialize(PinList5_8); 
    
    // Check offset mode 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND), DSP.GetOffsetMode(PinList1_4)); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND), DSP.GetOffsetMode(PinList5_8)); 

    // Check Configuration property
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(PinList1_4)); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(PinList5_8)); 

    // Check Connect Mode DUT property
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(PinList1_4, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(PinList5_8, DSP_TO_DUT)); 

    // Check Connect State DUT property
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 

    // Check Decimation Ratio property
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetDecimationRatio(PinList1_4)); 
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetDecimationRatio(PinList5_8)); 

    // Check downconversion, carrier and IF 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetDownconversionMode(PinList1_4)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetCarrier(PinList1_4)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetIF(PinList1_4)); 
    
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetDownconversionMode(PinList5_8)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetCarrier(PinList5_8)); 
    CHECK_EQUAL(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetIF(PinList5_8)); 
    
    // Check DUT impedance 
    CHECK_EQUAL(M1D(50.0, 50.0, 50.0, 50.0), DSP.GetDUTImpedance(PinList1_4)); 
    CHECK_EQUAL(M1D(50.0, 50.0, 50.0, 50.0), DSP.GetDUTImpedance(PinList5_8)); 
    
    // Check invalid measure value 
    CHECK_EQUAL(M1D(2e33, 2e33, 2e33, 2e33), DSP.GetInvalidMeasureValue(PinList1_4)); 
    CHECK_EQUAL(M1D(2e33, 2e33, 2e33, 2e33), DSP.GetInvalidMeasureValue(PinList5_8)); 
    
    // Check low precision mode 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowPrecisionMode(PinList1_4)); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowPrecisionMode(PinList5_8)); 
    
    // Check low sampling mode 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(PinList1_4)); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(PinList5_8)); 
    
    // Check resolution 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(PinList1_4)); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(PinList5_8)); 
    
    // Check triggering 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(PinList1_4, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(PinList1_4, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(PinList1_4, DSP_TRIGGER_START)); 
    
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(PinList5_8, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(PinList5_8, DSP_TRIGGER_START)); 
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(PinList5_8, DSP_TRIGGER_START)); 
    
    // Check Common Mode Offset
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetCommonModeOffset(PinList1_4)); 
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetCommonModeOffset(PinList5_8)); 

    // Check overrange flag 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.ReadOverrangeFlag(PinList1_4)); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.ReadOverrangeFlag(PinList5_8)); 

    // Check timeout 
    CHECK_EQUAL(1.0, DSP.GetTimeout()); 
    
    //Check Trigger Delay
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetTriggerDelay(PinList1_4)); 
    CHECK_EQUAL(M1D(0.0,0.0,0.0,0.0), DSP.GetTriggerDelay(PinList5_8)); 
    
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of connect statements.  This is used to check all of the various combinations that are allowed for DIGNH. 
// 
// NOTE: The driver description indicates that connecting any new path intrinsically disconnects any existing 
//       path that was previously connected for that pin.  Therefore, we should verify this behavior as well whenever we test  
//       a new path for a connection. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(CONNECTION_STATEMENT_LOOPBACK) 
{ 
    cout << "EUT => Begin CONNECTION_STATEMENT_LOOPBACK test \n"; 
    // First check for initial disconnected state on pin 
    cout << "EUT =>     Check for initial disconnected state on all paths" << endl; 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 
    
    // Verify the DUT single ended mode states in legacy driver  
    //      DIGHSB_CONN_DUT_SE_N_A, DIGHSB_CONN_DUT_SE_P_A, DIGHSB_CONN_DUT_SE_N_B and DIGHSB_CONN_DUT_SE_P_B 
    cout << "EUT =>     Connect to DUT in single ended mode" << endl; 
    DSP.Connect(PinList1_4, DSP_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(PinList1_4, DSP_TO_DUT)); 
    
    DSP.Connect(PinList5_8, DSP_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(PinList5_8, DSP_TO_DUT)); 
    
    // Verify the disconnected state for DSP_TO_DUT 
    cout << "EUT =>     Disconnect path DSP_TO_DUT" << endl; 
    DSP.Disconnect(PinList1_4, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 
    
    DSP.Disconnect(PinList5_8, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 
    
    // Now try a connection on one individual pin to make sure that changing it's connection state doesn't affect the other pin. 
    cout << "EUT =>     Connect to DUT in single ended mode for just Pins12" << endl; 
    DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), DSP.GetConnectState(Pins12, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins34, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 
    
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(Pins12, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(Pins34, DSP_TO_DUT)); 
    
    DSP.Connect(Pins56, DSP_TO_DUT, DSP_MODE_SE); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), DSP.GetConnectState(Pins56, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins78, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 
    
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(Pins56, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE), DSP.GetConnectMode(Pins78, DSP_TO_DUT)); 
    
    // Verify the disconnected state 
    cout << "EUT =>     Disconnect from DUT for PinHF" << endl; 
    DSP.Disconnect(Pins12, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins12, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins34, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList1_4, DSP_TO_DUT)); 

    DSP.Disconnect(Pins56, DSP_TO_DUT); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins56, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(Pins78, DSP_TO_DUT)); 
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(PinList5_8, DSP_TO_DUT)); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of instrument resolution statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(RESOLUTION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin RESOLUTION_STATEMENTS_LOOPBACK test\n"; 

    // Resolution setting isn't supported by DIGNH.  It doesn't fault, but should always return what was originally set. 
    DSP.SetResolution(PinList1_4, DSP_RESOLUTION_HS); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(PinList1_4)); 
    
    DSP.SetResolution(PinList5_8, DSP_RESOLUTION_HS); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(PinList5_8)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetResolution(Pins12, DSP_RESOLUTION_HR); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR), DSP.GetResolution(Pins12)); 
    CHECK_EQUAL(EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR, DSP_RESOLUTION_HS, DSP_RESOLUTION_HS), DSP.GetResolution(PinList1_4)); 

} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the DUT impedance statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(DUT_IMPEDANCE_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin DUT_IMPEDANCE_STATEMENTS_LOOPBACK test\n"; 

    // Use helper function to create a structured variable that contains test values 
    FloatM1D    v = M1D(35.0, 40.0, 45.0, 50.0); 
    
    // DUT impedance setting  
    DSP.SetDUTImpedance(PinList1_4, v); 
    CHECK_CLOSE(v, DSP.GetDUTImpedance(PinList1_4), EPSILON_LOW); 
    
    DSP.SetDUTImpedance(PinList5_8, v); 
    CHECK_CLOSE(v, DSP.GetDUTImpedance(PinList5_8), EPSILON_LOW); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetDUTImpedance(Pins12, M1D(11.1, 22.2)); 
    CHECK_CLOSE(M1D(11.1, 22.2), DSP.GetDUTImpedance(Pins12), EPSILON_LOW); 
    CHECK_CLOSE(M1D(11.1, 22.2, 45.0, 50.0), DSP.GetDUTImpedance(PinList1_4), EPSILON_LOW); 
    
    DSP.SetDUTImpedance(Pins56, M1D(11.1, 22.2)); 
    CHECK_CLOSE(M1D(11.1, 22.2), DSP.GetDUTImpedance(Pins56), EPSILON_LOW); 
    CHECK_CLOSE(M1D(11.1, 22.2, 45.0, 50.0), DSP.GetDUTImpedance(PinList5_8), EPSILON_LOW); 
    
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetDUTImpedance(PinList1_4, 23.7); 
    CHECK_CLOSE(M1D(23.7, 23.7, 23.7, 23.7), DSP.GetDUTImpedance(PinList1_4), EPSILON_LOW); 

    DSP.SetDUTImpedance(PinList5_8, 23.7); 
    CHECK_CLOSE(M1D(23.7, 23.7, 23.7, 23.7), DSP.GetDUTImpedance(PinList5_8), EPSILON_LOW); 
} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the configuration statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(CONFIGURATION_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin CONFIGURATION_STATEMENTS_LOOPBACK test\n"; 

    // Configuration setting isn't supported by DIGNH.  It doesn't fault, but should always return value originally set. 
    DSP.SetConfiguration(PinList1_4, DSP_CONFIG_DIRECT); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(PinList1_4)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.SetConfiguration(Pins12, DSP_CONFIG_NULL); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL), DSP.GetConfiguration(Pins12)); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT), DSP.GetConfiguration(PinList1_4)); 
 
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetConfiguration(PinList1_4, DSP_CONFIG_NULL); 
    CHECK_EQUAL(EM1D<DSP_CONFIG>(DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_NULL, DSP_CONFIG_NULL), DSP.GetConfiguration(PinList1_4)); 

} 
 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the offset statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(OFFSET_STATEMENTS_LOOPBACK) 
{ 
    cout << "EUT => Begin OFFSET_STATEMENTS_LOOPBACK test\n"; 

    // Try setting mode of all pins 
    DSP.SetOffsetMode(PinList1_4, DSP_OFFSET_DUT); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_DUT, DSP_OFFSET_DUT, DSP_OFFSET_DUT, DSP_OFFSET_DUT), DSP.GetOffsetMode(PinList1_4)); 
    DSP.SetOffsetMode(PinList1_4, DSP_OFFSET_GROUND); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND), DSP.GetOffsetMode(PinList1_4)); 
    DSP.SetOffsetMode(PinList1_4, DSP_OFFSET_INTERNAL); 
    CHECK_EQUAL(EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(PinList1_4)); 
    
    // Use helper function to create a structured variable that contains test values 
    FloatM1D    offset = M1D(1.6, 1.2, 1.7, 1.5);        
    
    // Try setting offset of all pins 
    DSP.SetCommonModeOffset(PinList1_4, offset); 
    CHECK_CLOSE(offset, DSP.GetCommonModeOffset(PinList1_4), EPSILON_LOW); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D    offsetHF = M1D(1.8, 2.2);        
    DSP.SetCommonModeOffset(Pins12, offsetHF); 
    CHECK_CLOSE(M1D(1.8, 2.2), DSP.GetCommonModeOffset(Pins12), EPSILON_LOW); 
    CHECK_CLOSE(M1D(1.8, 2.2, 1.7, 1.5), DSP.GetCommonModeOffset(PinList1_4), EPSILON_LOW); 
    
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetCommonModeOffset(PinList1_4, 2.1); 
    CHECK_CLOSE(M1D(2.1, 2.1, 2.1, 2.1), DSP.GetCommonModeOffset(PinList1_4), EPSILON_LOW); 

} 

//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the sample clock statements 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(SAMPLE_CLOCK_STATEMENTS_LOOPBACK) 
{ 
#if TEST_UNSUPPORTED
    cout << "EUT => Begin SAMPLE_CLOCK_SOURCE_STATEMENTS_LOOPBACK test\n"; 

    // Try setting clock source for all pins 
    DSP.SetClockSource(PinList1_4, DSP_CLOCK_DUT); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_DUT, DSP_CLOCK_DUT, DSP_CLOCK_DUT, DSP_CLOCK_DUT), DSP.GetClockSource(PinList1_4)); 
    DSP.SetClockSource(PinList1_4, DSP_CLOCK_INTERNAL); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL), DSP.GetClockSource(PinList1_4)); 
    DSP.SetClockSource(PinList1_4, DSP_CLOCK_EXTERNAL); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_EXTERNAL, DSP_CLOCK_EXTERNAL, DSP_CLOCK_EXTERNAL, DSP_CLOCK_EXTERNAL), DSP.GetClockSource(PinList1_4)); 
    
    // Try setting clock reference for all pins (can't use any value for DIGHSB other than DSP_CLOCK_REF_AUTO) 
    DSP.SetClockReference(PinList1_4, DSP_CLOCK_REF_AUTO); 
    CHECK_EQUAL(EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(PinList1_4)); 
#else
    cout << "EUT => SAMPLE_CLOCK_SOURCE_STATEMENTS property is unsupported in DIGNH. Skipping test\n"; 
#endif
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
    DSP.EnableDownconversionMode(PinList1_4, carrier, IF); 
    CHECK_EQUAL(state, DSP.GetDownconversionMode(PinList1_4)); 
//    CHECK_CLOSE(carrier, DSP.GetCarrier(PinList1_4), EPSILON_HIGH); 
//    CHECK_CLOSE(IF, DSP.GetIF(PinList1_4), EPSILON_HIGH); 
//    CHECK_CLOSE(LO, DSP.GetLOFrequency(PinList1_4), EPSILON_HIGH); 
    
    // Try to disable downconversion on all pins 
    DSP.DisableDownconversionMode(PinList1_4); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetDownconversionMode(PinList1_4)); 
 
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D    carrierHF = M1D(31e6, 26.2e6);   
    FloatM1D    IFHF = M1D(2.5e6, 3.2e6);        
    FloatM1D    LOHF = M1D(28.5e6, 23.0e6);      
    DSP.EnableDownconversionMode(Pins12, carrierHF, IFHF); 
    CHECK_EQUAL(M1D(true, true), DSP.GetDownconversionMode(Pins12)); 
//    CHECK_CLOSE(M1D(31e6, 26.2e6), DSP.GetCarrier(Pins12), EPSILON_HIGH); 
//    CHECK_CLOSE(M1D(2.5e6, 3.2e6), DSP.GetIF(Pins12), EPSILON_HIGH); 
//    CHECK_CLOSE(M1D(28.5e6, 23.0e6), DSP.GetLOFrequency(Pins12), EPSILON_HIGH); 
//    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetDownconversionMode(PinList1_4)); 
//    CHECK_CLOSE(M1D(31e6, 26.2e6, 0.0, 0.0), DSP.GetCarrier(PinList1_4), EPSILON_HIGH); 
//    CHECK_CLOSE(M1D(2.5e6, 3.2e6, 0.0, 0.0), DSP.GetIF(PinList1_4), EPSILON_HIGH); 
//    CHECK_CLOSE(M1D(28.5e6, 23.0e6, 0.0, 0.0), DSP.GetLOFrequency(PinList1_4), EPSILON_HIGH); 
 
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.EnableDownconversionMode(PinList1_4, 29.9e6, 2.1e6); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetDownconversionMode(PinList1_4)); 
    CHECK_CLOSE(M1D(29.9e6, 29.9e6, 29.9e6, 29.9e6), DSP.GetCarrier(PinList1_4), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2.1e6, 2.1e6, 2.1e6, 2.1e6), DSP.GetIF(PinList1_4), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(27.8e6, 27.8e6, 27.8e6, 27.8e6), DSP.GetLOFrequency(PinList1_4), EPSILON_HIGH); 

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
    DSP.EnableLowPrecisionMode(PinList1_4); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetLowPrecisionMode(PinList1_4)); 
    
    // Try to disable for all pins       
    DSP.DisableLowPrecisionMode(PinList1_4); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowPrecisionMode(PinList1_4)); 
         
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.EnableLowPrecisionMode(Pins12); 
    CHECK_EQUAL(M1D(true, true), DSP.GetLowPrecisionMode(Pins12)); 
    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetLowPrecisionMode(PinList1_4)); 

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
    DSP.EnableLowSamplingMode(PinList1_4); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetLowSamplingMode(PinList1_4)); 
    
    // Try to disable for all pins       
    DSP.DisableLowSamplingMode(PinList1_4); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(PinList1_4)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    DSP.EnableLowSamplingMode(Pins12); 
    CHECK_EQUAL(M1D(true, true), DSP.GetLowSamplingMode(Pins12)); 
    CHECK_EQUAL(M1D(true, true, false, false), DSP.GetLowSamplingMode(PinList1_4)); 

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
    DSP.SetInvalidMeasureValue(PinList1_4, value); 
    CHECK_EQUAL(value, DSP.GetInvalidMeasureValue(PinList1_4)); 
    
    // Try setting just a single pin, verify that single pin's value and then make sure other pin remains unaffected 
    FloatM1D            valueHF = M1D(2e32, 1e32); 
    DSP.SetInvalidMeasureValue(Pins12, valueHF); 
    CHECK_CLOSE(M1D(2e32, 1e32), DSP.GetInvalidMeasureValue(Pins12), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(2e32, 1e32, 2.1e33, 1.1e33), DSP.GetInvalidMeasureValue(PinList1_4), EPSILON_HIGH); 
         
    // Try setting with a scalar value and verify that all pins return this value 
    DSP.SetInvalidMeasureValue(PinList1_4, 6e31); 
    CHECK_CLOSE(M1D(6e31, 6e31, 6e31, 6e31), DSP.GetInvalidMeasureValue(PinList1_4), EPSILON_HIGH);

} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the function statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(FUNCTION_STATEMENTS_LOOPBACK) 
{ 

#if TEST_UNSUPPORTED
    cout << "EUT => Begin FUNCTION_STATEMENTS_LOOPBACK test\n"; 

    // Function setting isn't supported by DIGHSB.  It doesn't fault, but should always simply return the initial value set. 
    DSP.SetFunction(PinList1_4, DSPFunctionS(DSP_FUNCTION_AC)); 
    CHECK_EQUAL(DSP_FUNCTION_AC, DSP.GetFunction(PinList1_4)); 
    DSP.SetFunction(PinList1_4, DSPFunctionS(DSP_FUNCTION_DC)); 
    CHECK_EQUAL(DSP_FUNCTION_DC, DSP.GetFunction(PinList1_4)); 
#else
    cout << "EUT => FUNCTION_STATEMENTS property is unsupported in DIGNH. Skipping test\n"; 
#endif

} 
 
//-------------------------------------------------------------------------------------------------------------------------- 
// Loopback testing of the marker statements. 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(MARKER_STATEMENTS_LOOPBACK) 
{ 

#if TEST_UNSUPPORTED
    cout << "EUT => Begin MARKER_STATEMENTS_LOOPBACK test\n"; 
 
    // Enable marker 1 and make sure that DSP_MARKER_ALL is accepted too. 
    DSP.EnableMarker(PinList1_4, DSP_MARKER_1); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetMarkerState(PinList1_4, DSP_MARKER_1)); 
 
    // Disable marker 1 
    DSP.DisableMarker(PinList1_4, DSP_MARKER_1); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetMarkerState(PinList1_4, DSP_MARKER_1)); 
 
    // Enable all markers, which should enable only DSP_MARKER_1 for DIGHSB 
    DSP.EnableMarker(PinList1_4, DSP_MARKER_ALL); 
    CHECK_EQUAL(M1D(true, true, true, true), DSP.GetMarkerState(PinList1_4, DSP_MARKER_1)); 
#else
    cout << "EUT => MARKER_STATEMENTS property is unsupported in DIGNH. Skipping test\n"; 
#endif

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
         
    DSP.GetConstraints (PinList1_4, DSP_CONSTR_RANGE, maxFloat, minFloat); 
    CHECK_CLOSE(0.6, maxFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(0.0, minFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(0.6, maxFloat[1], EPSILON_LOW); 
    CHECK_CLOSE(0.0, minFloat[1], EPSILON_LOW); 
 
    DSP.GetConstraints (PinList1_4, DSP_CONSTR_OFFSET, maxFloat, minFloat); 
    CHECK_CLOSE(5.0, maxFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[0], EPSILON_LOW); 
    CHECK_CLOSE(5.0, maxFloat[1], EPSILON_LOW); 
    CHECK_CLOSE(-5.0, minFloat[1], EPSILON_LOW); 
 
    DSP.GetConstraints (PinList1_4, DSP_CONSTR_POINTS, maxUnsigned, minUnsigned); 
    CHECK_EQUAL(16777216, maxUnsigned[0]); 
    CHECK_EQUAL(1, minUnsigned[0]); 
    CHECK_EQUAL(16777216, maxUnsigned[1]); 
    CHECK_EQUAL(1, minUnsigned[1]); 
 
    DSP.GetConstraints (PinList1_4, DSP_CONSTR_UTP_AVERAGES, maxUnsigned, minUnsigned); 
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
 
    DSP.Initialize(PinList1_4);

    const char* realWaveformName = "MyRealArbitraryWaveform"; 
    const char* complexWaveformName = "MyComplexArbitraryWaveform"; 
    int                 pin = 0; 
 
    DSP.DisableDownconversionMode(PinList1_4); 
    DSP.DefineWaveform(realWaveformName, PinList1_4); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_REAL), DSP.GetWaveformType(realWaveformName)); 
 
    DSP.DefineComplexWaveform(complexWaveformName, PinList1_4); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_COMPLEX), DSP.GetWaveformType(complexWaveformName)); 
 
    DSP.DefineWaveform("MyWaveform", PinList1_4); 
    CHECK_EQUAL(ES<DSP_WAVEFORM_TYPE>(DSP_WAVEFORM_REAL), DSP.GetWaveformType("MyWaveform")); 
 
    // Verify that there are three waveform names associated as expected (order is not guaranteed) 
    StringS1D   returnedNames = DSP.GetWaveformNames(Pins12); 
    CHECK_EQUAL(3, returnedNames.GetSize()); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyRealArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyComplexArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyWaveform")); 
 
    // Write out some waveform settings so that we can check them after a Prepare statement is invoked 
    DSP.SetSamplesPerPoint(realWaveformName, 8, DSP_MEASURE_SAMPLES); 
    DSP.SetUTPAveraging(realWaveformName, 3); 
    DSP.SetBandRejectFilter(realWaveformName, DSP_FILTER_BYPASS); 
    DSP.SetFilter(realWaveformName, DSP_FILTER_LOW_PASS, 20e6);     // Should resolve to 22MHz 
    DSP.SetRange(realWaveformName, 0.6);                           // Should resolve to 1.25 volts 
    DSP.SetPoints(realWaveformName, 100); 
    DSP.SetSampleRate(realWaveformName, 100e6); 
    DSP.DisableLowSamplingMode(PinList1_4); 
    DSP.SetLoopCount(realWaveformName, 10); 
 
    // Select and prepare waveform so we can read back pin oriented waveform settings and read simulated data. 
    DSP.Select(realWaveformName, PinList1_4); 
    DSP.Prepare(); 
 
    // Read back prepared settings 
    CHECK_EQUAL(M((unsigned)100, (unsigned)100), DSP.GetPoints(realWaveformName)); 
    CHECK_EQUAL(S((unsigned)8), DSP.GetSamplesPerPoint(realWaveformName)); 
    CHECK_EQUAL(ES<DSP_MEASURE_MODE>(DSP_MEASURE_SAMPLES), DSP.GetMeasureMode(realWaveformName)); 
    CHECK_EQUAL(S((unsigned)3), DSP.GetUTPAveraging(realWaveformName)); 
    CHECK_EQUAL(EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS), DSP.GetBandRejectFilter(realWaveformName, PinList1_4)); 
    CHECK_EQUAL(EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS, DSP_FILTER_BYPASS), DSP.GetFilter(realWaveformName, PinList1_4)); 
    CHECK_CLOSE(M1D(0.0, 0.0, 0.0, 0.0), DSP.GetFilterFrequency(realWaveformName, PinList1_4), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(100e6, 100e6, 100e6, 100e6), DSP.GetSampleRate(realWaveformName, PinList1_4), EPSILON_HIGH); 
    CHECK_CLOSE(M1D(0.611097, 0.611097, 0.611097, 0.611097), DSP.GetRange(realWaveformName, PinList1_4), EPSILON_LOW); 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.GetLowSamplingMode(PinList1_4)); 
    CHECK_EQUAL(M((unsigned)10, (unsigned)10), DSP.GetLoopCount(realWaveformName)); 
 
    // Start the digitizer and wait for capture to finish 
    DSP.Start(PinList1_4); 
    DSP.Wait(PinList1_4); 
 
    // Check reading of real captured data (which in this case is our simulated data passed in) 
    FloatM2D    simRealData(PinList1_4.GetNumPins(), 100); 
        for (pin=0; pin<PinList1_4.GetNumPins(); pin++) 
        { 
        for (int i=0; i<100; i++) 
        { 
                simRealData[SITE_1][pin][i] = 0.5 + i * 0.01; 
                simRealData[SITE_2][pin][i] = 1.0 + i * 0.01; 
                } 
    } 
    FloatM2D realData; 
    DSP.ReadWaveform(realWaveformName, PinList1_4, realData, simRealData); 
    CHECK(realData == simRealData); 
 
    // Read the overrange flag (DIGHSB driver should raise overrange in simulation if sim data > max range, which we set to 1.25V) 
    CHECK_EQUAL(M1D(false, false, false, false), DSP.ReadOverrangeFlag(PinList1_4)); 
 
    // Check reading of complex captured data (which in this case is our simulated data passed in) 
    DSP.SetPoints(complexWaveformName, 100); 
    DSP.SetSampleRate(complexWaveformName, 75e6); 
    DSP.SetFilter(complexWaveformName, DSP_FILTER_BYPASS, 0.0); 
    DSP.Select(complexWaveformName, PinList1_4); 
    DSP.Prepare(); 
    DSP.Start(PinList1_4); 
    DSP.Wait(PinList1_4); 
    FloatM2D    simComplexData(PinList1_4.GetNumPins(), 200); 
        for (pin=0; pin<PinList1_4.GetNumPins(); pin++) 
        { 
        for (int i=0; i<200; i++) 
        { 
                simComplexData[SITE_1][pin][i] = 0.5 + i * 0.01; 
                simComplexData[SITE_2][pin][i] = 1.0 + i * 0.01; 
                } 
    } 
    FloatM2D complexData; 
    DSP.ReadWaveform(complexWaveformName, PinList1_4, complexData, simComplexData); 
    CHECK(complexData == simComplexData); 
         
    // Delete a single waveform from PinHF 
    DSP.DeleteWaveform("MyWaveform"); 
    returnedNames = DSP.GetWaveformNames(Pins12); 
    CHECK_EQUAL(2, returnedNames.GetSize()); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyRealArbitraryWaveform")); 
    CHECK_EQUAL(true, returnedNames.AnyEqual("MyComplexArbitraryWaveform")); 

}


TEST(SAMPLE_RATES_DECIMATION_RATIO)
{
    cout << "EUT => Begin SAMPLE_RATES_AND_DECIMATION_RATIO test\n"; 

    UnsignedM1D ratio(PinList1_4.GetNumPins(), 0);

    DSP.Initialize(PinList1_4);

    // Setup Measure non-Complex Waveform
    DSP.DefineWaveform        ("MsrWave", PinList1_4);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 0.6);

    // Setup Digitizer
    DSP.DisableDownconversionMode  (PinList1_4);

    cout << "EUT =====> Begin DisableLowSamplingMode()\n";

    DSP.DisableLowSamplingMode    (PinList1_4);
    
    // Special Case Sample Rate = MIN Sample Rate WO Decimation => decimation ratio of 2
    DSP.SetSampleRate      ("MsrWave", 62.5e6);         
    DSP.Select             ("MsrWave", PinList1_4);                                                 
    DSP.Prepare            ();                                                                     
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),   2), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 63e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),   0), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 3.2e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),   32), DSP.GetDecimationRatio(PinList1_4)   ); 

    DSP.SetSampleRate      ("MsrWave", 12.4e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 25e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    4), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 50.01e6);
    DSP.Select             ("MsrWave", PinList1_4);           
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.SetSampleRate      ("MsrWave", 40e6);
    DSP.SetDecimationRatio ("MsrWave", 8);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio(PinList1_4)   );  

    DSP.DeleteAllWaveforms ();

    DSP.Initialize(PinList1_4);
    DSP.DefineWaveform        ("MsrWave", PinList1_4);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 0.6);

    // Setup Digitizer
    DSP.DisableDownconversionMode  (PinList1_4);

    cout << "EUT =====> Begin EnableLowSamplingMode()\n";
    DSP.EnableLowSamplingMode    (PinList1_4);

    DSP.SetSampleRate      ("MsrWave", 62.5e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();                                
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio(PinList1_4)   ); 

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio(PinList1_4)   );   

    DSP.SetSampleRate      ("MsrWave", 50e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 12.4e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 25e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    4), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 49.9e6);
    DSP.Select             ("MsrWave", PinList1_4);           
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 50.01e6);
    DSP.Select             ("MsrWave", PinList1_4); 
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    2), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 12.5e6);
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.SetSampleRate      ("MsrWave", 40e6);
    DSP.SetDecimationRatio ("MsrWave", 8);   
    DSP.Select             ("MsrWave", PinList1_4);
    DSP.Prepare            ();
    CHECK_EQUAL( UnsignedM1D(PinList1_4.GetNumPins(),    8), DSP.GetDecimationRatio (PinList1_4)  );   

    DSP.DeleteAllWaveforms ();
}

TEST(PREPARE)
{
    cout << "EUT => Begin PREPARE test\n"; 

//    PinML awghsbPin(Pins34);
    PinML dighsbPin(Pins12);
    PinML dighsbPinBL1(Pins34);

//    DSP.Initialize(awghsbPin+dighsbPin);
    DSP.Initialize(dighsbPinBL1+dighsbPin);

    // Setup Measure Complex Waveform
    DSP.DefineComplexWaveform ("MsrComplexWave", dighsbPin);
    DSP.SetLoopCount          ("MsrComplexWave", 4);
    DSP.SetSampleRate         ("MsrComplexWave", 3.2e6);
    DSP.SetPoints             ("MsrComplexWave", 16);
    DSP.SetFilter             ("MsrComplexWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrComplexWave", 0.6);

    // Setup Measure non-Complex Waveform
    DSP.DefineWaveform        ("MsrWave", dighsbPin + dighsbPinBL1);
    DSP.SetLoopCount          ("MsrWave", 4);
    DSP.SetSampleRate         ("MsrWave", 3.2e6);
    DSP.SetPoints             ("MsrWave", 16);
    DSP.SetFilter             ("MsrWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrWave", 0.6);
    DSP.SetUTPAveraging       ("MsrWave", 4); 

    // Setup Measure Ramp Waveform
    DSP.DefineRampWaveform    ("MsrRampWave", dighsbPin, 0.75, 0.75, 1000);
    DSP.SetLoopCount          ("MsrRampWave", 4);
    DSP.SetSampleRate         ("MsrRampWave", 3.2e6);
    DSP.SetFilter             ("MsrRampWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MsrRampWave", 0.6);

    // Setup Digitizer
    DSP.Connect                   (dighsbPin, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode    (dighsbPin);
    DSP.EnableDownconversionMode  (dighsbPin,  1.1e6, 0.0);
    DSP.SetOffsetMode             (dighsbPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (dighsbPin, 0.0);              


    // Setup Source Waveform
//    DSP.DefineRampWaveform("RampWave", awghsbPin, 0.75, 0.75, 1000);
//    DSP.SetFilter         ("RampWave", DSP_FILTER_BYPASS, 0.0);
//    DSP.SetSampleRate     ("RampWave", 100e6);
//    DSP.SetRange          ("RampWave", 1.0);
//    DSP.SetLoopCount      ("RampWave", 0);
//    DSP.LoadWaveform      ("RampWave");

    // Setup Awghsb
//    DSP.SetOffsetMode      (awghsbPin, DSP_OFFSET_GROUND);
//    DSP.SetCommonModeOffset(awghsbPin, 0.0);
//    DSP.SetGain            (awghsbPin, 1.0, DSP_DIGITAL_GAIN);
//    DSP.SetGain            (awghsbPin, 1.0, DSP_ANALOG_GAIN);

//    cout << "EUT =>     Preparing awghsb and dighsb \n"; 
//    DSP.Select             ("MsrComplexWave", dighsbPin);
//    DSP.Select             ("RampWave", awghsbPin);
//    DSP.Prepare            ();
    
    cout << "EUT =>     Preparing dignh \n"; 
    DSP.Select             ("MsrComplexWave", dighsbPin);
    DSP.Prepare            ();

//    cout << "EUT =>     Preparing awghsb \n"; 
//    DSP.Select             ("RampWave", awghsbPin);
//    DSP.Prepare            ();

    cout << "EUT =>     Preparing non-complex waveform with Downconversion Enabled- should fault \n"; 
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();

    DSP.DisableDownconversionMode  (dighsbPin);

    cout << "EUT =>     Preparing non-complex waveform for dignh with Downconversion Disabled\n"; 
    DSP.Select             ("MsrWave", dighsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing non-arbitrary  waveform for dignh - should fault \n"; 
    DSP.Select             ("MsrRampWave", dighsbPin);
    DSP.Prepare            ();

    cout << "EUT =>     Preparing waveform with UTP Averaging\n"; 
    DSP.Select             ("MsrWave", dighsbPinBL1);
    DSP.Prepare            ();

} 


//-------------------------------------------------------------------------------------------------------------------------- 
// Tests all statements which will produce a fault 
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(FAULTY_STATEMENTS) 
{ 
    cout << "EUT => Begin FAULTY_STATEMENTS test\n"; 
 
    // DSP_LOOPBACK path (with any mode) should fault for DIGNH 
    cout << "EUT =>     Use of DSP_LOOPBACK path (with any mode) should fault" << endl; 
    DSP.Connect(PinList1_4, DSP_LOOPBACK, DSP_MODE_SE); 
 
    // DSP_MODE_PSEUDO_DIFF mode (with any path) should fault for DIGNH 
    cout << "EUT =>     Use of DSP_MODE_PSEUDO_DIFF mode (with any path) should fault" << endl; 
    DSP.Connect(PinList1_4, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF); 
 
    // DSP_TO_DUT path doesn't support modes DSP_MODE_SE_SHORTED 
    cout << "EUT =>     Use of DSP_TO_DUT path with DSP_MODE_SE_SHORTED mode should fault" << endl; 
    DSP.Connect(PinList1_4, DSP_TO_DUT, DSP_MODE_SE_SHORTED); 
 
    // DSP_TO_DUT path doesn't support modes DSP_MODE_DIFF_SHORTED 
    cout << "EUT =>     Use of DSP_TO_DUT path with DSP_MODE_DIFF_SHORTED mode should fault" << endl; 
    DSP.Connect(PinList1_4, DSP_TO_DUT, DSP_MODE_DIFF_SHORTED); 
 
    // Use of SetGain or GetGain should fault for DIGNH 
    cout << "EUT =>     Use of SetGain statement should fault" << endl; 
    DSP.SetGain(PinList1_4, 0.2, DSP_ANALOG_GAIN);  
    DSP.SetGain(PinList1_4, 0.2, DSP_DIGITAL_GAIN);  
    cout << "EUT =>     Use of GetGain statement should fault" << endl; 
    FloatM1D gain = DSP.GetGain(PinList1_4, DSP_DIGITAL_GAIN);  
    CHECK(gain == UTL_VOID_VALUE);    
    gain = DSP.GetGain(PinList1_4, DSP_ANALOG_GAIN); 
    CHECK(gain == UTL_VOID_VALUE);    
 
    // Use of SetClockSource with argument of DSP_CLOCK_AWG should fault 
    cout << "EUT =>     Use of SetClockSource with argument of DSP_CLOCK_AWG should fault" << endl; 
    DSP.SetClockSource(PinList1_4, DSP_CLOCK_AWG); 
 
    // Use of SetClockReference with argument of DSP_CLOCK_REF_DDS1 or DSP_CLOCK_REF_DDS2 should fault 
    cout << "EUT =>     Use of SetClockReference with argument of DSP_CLOCK_REF_DDS1 should fault" << endl; 
    DSP.SetClockReference(PinList1_4, DSP_CLOCK_REF_DDS1); 
        cout << "EUT =>     Use of SetClockReference with argument of DSP_CLOCK_REF_DDS2 should fault" << endl; 
    DSP.SetClockReference(PinList1_4, DSP_CLOCK_REF_DDS2); 
     
    // Use of any statements relating to interpolation should fault for DIGNH 
    cout << "EUT =>     Use of SetInterpolationRatio statement should fault" << endl; 
//    DSP.SetInterpolationRatio(PinList1_4, 2); 
    UnsignedM1D rat = DSP.GetInterpolationRatio(PinList1_4); 
    CHECK(rat == (unsigned)UTL_VOID_VALUE);    
    cout << "EUT =>     Use of EnableInterpolationMode statement should fault" << endl; 
    DSP.EnableInterpolationMode(PinList1_4); 
    cout << "EUT =>     Use of DisableInterpolationMode statement should fault" << endl; 
    DSP.DisableInterpolationMode(PinList1_4); 
    BoolM1D imod = DSP.GetInterpolationMode(PinList1_4); 
    CHECK(imod == (int)UTL_VOID_VALUE);    
     
    // Use of any statements relating to upconversion should fault for DIGNH 
    cout << "EUT =>     Use of EnableUpconversionMode statement should fault" << endl; 
    DSP.EnableUpconversionMode(PinList1_4, 1e6, DSP_Q_NORMAL); 
    cout << "EUT =>     Use of DisableUpconversionMode statement should fault" << endl; 
    DSP.DisableUpconversionMode(PinList1_4); 
    BoolM1D ucmod = DSP.GetUpconversionMode(PinList1_4); 
    CHECK(ucmod == (int)UTL_VOID_VALUE);    
    DSPQInversionM1D qinv = DSP.GetQInversion(PinList1_4); 
    CHECK(qinv == (int)UTL_VOID_VALUE);    
    
    //CHECK(PrepSyncTable("SyncSetupA"));
    
    // Use of ConnectDUTTrigger should fault for DIGNH 
    cout << "EUT =>     Use of ConnectDUTTrigger should fault" << endl; 
    DSP.ConnectDUTTrigger(PinList1_4, DSP_TRIGGER_START, DSP_TRIGGER_RISING); 
 
    // Use of trigger types DSP_TRIGGER_STOP, DSP_TRIGGER_NEXT or DSP_TRIGGER_GATE should fault for DIGNH 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_STOP should fault" << endl; 
    DSP.DisconnectTrigger(PinList1_4, DSP_TRIGGER_STOP); 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_NEXT should fault" << endl; 
    DSP.DisconnectTrigger(PinList1_4, DSP_TRIGGER_NEXT); 
    cout << "EUT =>     Use of trigger types DSP_TRIGGER_GATE should fault" << endl; 
    DSP.DisconnectTrigger(PinList1_4, DSP_TRIGGER_GATE); 
 
    // Use of trigger events DSP_TRIGGER_HIGH, DSP_TRIGGER_LOW, DSP_TRIGGER_FALLING or DSP_TRIGGER_ANY_EDGE should fault for DIGNH 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_HIGH should fault" << endl; 
    DSP.ConnectTrigger(PinList1_4, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_HIGH); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_LOW should fault" << endl; 
    DSP.ConnectTrigger(PinList1_4, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_LOW); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_FALLING should fault" << endl; 
    DSP.ConnectTrigger(PinList1_4, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_FALLING); 
    cout << "EUT =>     Use of trigger event DSP_TRIGGER_FALLING should fault" << endl; 
    DSP.ConnectTrigger(PinList1_4, DSP_TRIGGER_START, "MyStartTriggerSyncRef", DSP_TRIGGER_ANY_EDGE);

    // Use of GenerateInternalTriggers should fault for DIGNH 
    //      cout << "Use of GenerateInternalTriggers statement should fault" << endl; 
    //      DSP.GenerateInternalTriggers(PinList1_4, 3, 0.005); 
 
    // Use of any statements relating to sequencing should fault for DIGNH 
    cout << "EUT =>     Use of SetSequencerFlag statement should fault" << endl; 
    DSP.SetSequencerFlag(PinList1_4, DSP_SEQUENCER_FLAG_1, M1D(true, true)); 
    cout << "EUT =>     Use of WaitForSequencerFlag statement should fault" << endl; 
    DSP.WaitForSequencerFlag(PinList1_4, DSP_SEQUENCER_FLAG_1, M1D(true, true)); 
    cout << "EUT =>     Use of ReadSequencerFlag statement should fault" << endl; 
    DSP.ReadSequencerFlag(PinList1_4, EnumM1D<DSP_SEQUENCER_FLAG>(DSP_SEQUENCER_FLAG_1, DSP_SEQUENCER_FLAG_1)); 
 
    // Use of SetStaticDCOutput should fault for DIGNH 
    cout << "EUT =>     Use of SetStaticDCOutput statement should fault" << endl; 
    DSP.SetStaticDCOutput(PinList1_4, FloatM1D(PinList1_4.GetNumPins(), 0.001)); 
 
    // Use of any statements relating to generated waveforms should fault for DIGNH 
    cout << "EUT =>     Use of DefineSineWaveform statement should fault" << endl; 
    DSP.DefineSineWaveform("MySineWaveform", PinList1_4, FloatM(0.0), FloatM(0.0), FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
    ////////////////////////////////////////////DSP.DefineNullSineWaveform("MyNullSineWaveform", PinList1_4, FloatM(0.0), 0); 
    cout << "EUT =>     Use of DefineRampWaveform statement should fault" << endl; 
    DSP.DefineRampWaveform("MyRampWaveform", PinList1_4, FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
    cout << "EUT =>     Use of DefineTriangleWaveform statement should fault" << endl; 
    DSP.DefineTriangleWaveform("MyTriangleWaveform", PinList1_4, FloatM(0.0), FloatM(0.0), UnsignedM(0)); 
 
    // Use of any statements relating to sequences should fault for DIGNH 
    DSPSequenceSetupStruct  settings; 
    settings.WaveformName = "MyRealArbitraryWaveform"; 
    cout << "EUT =>     Use of DefineSequence statement should fault" << endl; 
    DSP.DefineSequence("MySequence", PinList1_4);  
    cout << "EUT =>     Use of AddWavelet statement should fault" << endl; 
    DSP.AddWavelet("MySequence", settings); 
    cout << "EUT =>     Use of DeleteSequence statement should fault" << endl; 
    DSP.DeleteSequence("MySequence"); 
    cout << "EUT =>     Use of DeleteAllSequences statement should fault" << endl; 
    DSP.DeleteAllSequences(); 
    cout << "EUT =>     Use of GetWaveletSettings statement should fault" << endl; 
    DSP.GetWaveletSettings("MySequence", 0); 
    cout << "EUT =>     Use of GetSequenceNames statement should fault" << endl; 
    DSP.GetSequenceNames(Pins12); 
 
    // Any sine wave oriented statements should fault for DIGNH 
    cout << "EUT =>     Use of GetSineAmplitude statement should fault" << endl; 
    DSP.GetSineAmplitude("MySineWaveform"); 
    cout << "EUT =>     Use of GetSineOffset statement should fault" << endl; 
    DSP.GetSineOffset("MySineWaveform"); 
    cout << "EUT =>     Use of GetSineFrequency statement should fault" << endl; 
    DSP.GetSineFrequency("MySineWaveform"); 
    cout << "EUT =>     Use of GetSinePhase statement should fault" << endl; 
    DSP.GetSinePhase("MySineWaveform"); 
 
    // Any ramp wave oriented statements should fault for DIGNH 
    cout << "EUT =>     Use of GetRampStartLevel statement should fault" << endl; 
    DSP.GetRampStartLevel("MyRampWaveform"); 
    cout << "EUT =>     Use of GetRampStopLevel statement should fault" << endl; 
    DSP.GetRampStopLevel("MyRampWaveform"); 
 
    // Any triangle wave oriented statements should fault for DIGNH 
    cout << "EUT =>     Use of GetTriangleStartLevel statement should fault" << endl; 
    DSP.GetTriangleStartLevel("MyTriangleWaveform"); 
    cout << "EUT =>     Use of GetTrianglePeakLevel statement should fault" << endl; 
    DSP.GetTrianglePeakLevel("MyTriangleWaveform"); 
 
    // Any load waveform statements should fault for DIGNH 
    FloatM1D    data(10); 
    cout << "EUT =>     Use of any of the four variants of LoadWaveform  statement should fault" << endl; 
    DSP.LoadWaveform("MySineWaveform"); 
    DSP.LoadWaveform("MySineWaveform", 0.5); 
    DSP.LoadWaveform("MySineWaveform", data); 
    DSP.LoadWaveform("MySineWaveform", data, 0.5); 
 
    // Any load normalized waveform statements should fault for DIGNH 
    cout << "EUT =>     Use of any of the two variants of LoadNormalizedWaveform  statement should fault" << endl; 
    DSP.LoadNormalizedWaveform("MySineWaveform", data); 
    DSP.LoadNormalizedWaveform("MySineWaveform", data, 0.5); 
 
    // Any marker statements using DSP_MARKER_2 should fault for DIGNH 
    cout << "EUT =>     Use of EnableMarker statement with DSP_MARKER_2 should fault" << endl; 
    DSP.EnableMarker(PinList1_4, DSP_MARKER_2); 
    cout << "EUT =>     Use of DisableMarker statement with DSP_MARKER_2 should fault" << endl; 
    DSP.DisableMarker(PinList1_4, DSP_MARKER_2); 
    BoolM1D mst = DSP.GetMarkerState(PinList1_4, DSP_MARKER_2); 
    CHECK(mst == (int)UTL_VOID_VALUE);    
 
    // Loading of markers should fault for DIGNH 
    cout << "EUT =>     Use of LoadMarkers statement should fault" << endl; 
    UnsignedM2D markerData(10, 666); 
    DSP.LoadMarkers("MySineWaveform", PinList1_4, DSP_MARKER_1, markerData); 

	// Range and offset whould be within spec:
    DSP.DefineWaveform		("MyWave", PinList1_4); 
    DSP.SetRange			("MyWave", 1); 
    DSP.SetPoints			("MyWave", 100); 
    DSP.SetSampleRate		("MyWave", 100e6); 
    DSP.SetOffsetMode      	(PinList1_4, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset	(PinList1_4, -5);              
    DSP.Select             	("MyWave", PinList1_4);
    DSP.Prepare            	();

    cout << "EUT =>     Use of ReadWaveform statement for Sequence should fault" << endl; 
    DSP.DefineSequence("seq2", PinList1_4);
    FloatM2D data2(PinList1_4.GetNumPins(), 100, 1.23);
    FloatM2D sim_data2(PinList1_4.GetNumPins(), 100, 1.23);
    DSP.ReadWaveform("seq2", PinList1_4, data2, sim_data2);
} 

 
//-------------------------------------------------------------------------------------------------------------------------- 
// Testing of the ReadWaveform in simulation
//-------------------------------------------------------------------------------------------------------------------------- 
TEST(READWAVEFORM_STATEMENTS) 
{ 
    cout << "EUT => Begin READWAVEFORM_STATEMENTS\n"; 
    PinML dighsbPin(Pins12);
    DSP.Initialize(dighsbPin);

    const char* WaveformName = "chuck"; 

    DSP.DefineComplexWaveform (WaveformName, dighsbPin ); 
    DSP.SetSampleRate         (WaveformName, 10e6); 
    DSP.SetRange              (WaveformName, 0.6);					 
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

    //cout << "EUT =>     Checking for SPRxxxxx\n";   <--- next spr goes here
}


