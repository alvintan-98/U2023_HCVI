#include <unit_test/LtxUtso.h>
#include "g1.h"
#include "UTL_ModelInterface.h"
#include <sys/time.h>

#include <dev/UTLDigitalSupport.h>

using namespace std;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_G1 G1;

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }

  UTL_DRIVER_MANAGER* dm = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_PROPERTY_MANAGER* pm = dm->GetPropertyManager("g1");
  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("P11");
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read without pin argument
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatS FloatS11, VtFloatS1;

FloatS S (double v1)                                   
{ FloatS v = v1; return v; }

TEST(WriteRead)
{
  printf( "\n\t ###### WriteRead ######\n" );

  if (isDumpDebug())
    printf("***** WriteRead\n");
  
  // NORMAL
  G1.PID(G1_PR_FS);

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);
  
  FloatS11 = S(6.8);
  VtFloatS1 = S(7.5);
  
  G1.Write(S(3.7)); //FloatS11 will be defined in physical driver and VtFloatS1 in VT driver
  CHECK(FloatS11 == S(3.7));
  CHECK(VtFloatS1 == S(3.7));
  
  G1.Write(S(1.3)); 
  FloatS11 = S(6.8); //change the FloatS11
  CHECK(G1.ReadS() == S(1.3)); //ReadS returns the worth of VtFloatS1

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);
  
  FloatS11 = S(6.8);
  VtFloatS1 = S(7.5);

  G1.Write(S(3.7)); //VtFloatS1 will not be changed, as the VT is disabled
  CHECK(FloatS11 == S(3.7));
  CHECK(VtFloatS1 == S(7.5));
  CHECK(G1.ReadS() == S(3.7)); //ReadS returns the worth of FloatS11
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read PinML version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatS1D FloatS1D11, VtFloatS1D1;

FloatM1D M1D(double v1, double v2, double v3, double v4)
{ FloatM1D v(2); v[SITE_1][0] = v1; v[SITE_1][1] = v2; v[SITE_2][0] = v3; v[SITE_2][1] = v4; return v; }

FloatS1D S1D(double v1, double v2, double v3, double v4)
{ FloatS1D v(4); v[0] = v1; v[1] = v2; v[2] = v3; v[3] = v4; return v; }

TEST(WriteReadPinML)
{
  printf( "\n\t ###### WriteReadPinML ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadPinML\n");

  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // local definitions
  FloatM1D value(pin12.GetNumPins());
  CHECK(value.GetSize() == 2);

  // NORMAL
  G1.PID(G1_PR_FPM1D);
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  VtFloatS1D1 = S1D(5.5, 6.6, 7.7, 8.8);

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  G1.Write(pin12, M1D(8.2, 5.4, 7.3, 0.1)); //FloatS1D11 will be defined in physical driver and VtFloatS1D1 in VT driver
  CHECK(FloatS1D11 == S1D(8.2, 7.3, 5.4, 0.1));
  CHECK(VtFloatS1D1 == S1D(8.2, 7.3, 5.4, 0.1));

  G1.Write(pin12, M1D(4.8, 3.7, 6.5, 2.9));
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4); //change the FloatS1D11
  CHECK(G1.ReadPM1D(pin12) == M1D(4.8, 3.7, 6.5, 2.9)); //ReadPM1D returns the worth of VtFloatS1D1

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  VtFloatS1D1 = S1D(5.5, 6.6, 7.7, 8.8);

  G1.Write(pin12, M1D(8.2, 5.4, 7.3, 0.1)); //VtFloatS1D1 will not be changed, as the VT is disabled
  CHECK(FloatS1D11 == S1D(8.2, 7.3, 5.4, 0.1));
  CHECK(VtFloatS1D1 == S1D(5.5, 6.6, 7.7, 8.8));

  CHECK(G1.ReadPM1D(pin12) == M1D(8.2, 5.4, 7.3, 0.1)); //ReadPM1D returns the worth of FloatS1D11
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read utl_IPinML version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(WriteReadInternalPinML)
{
  printf( "\n\t ###### WriteReadInternalPinML ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadInternalPinML\n");

  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  FloatM1D result(pin12.GetNumPins());

  // local definitions
  FloatM1D value(pin12.GetNumPins());
  CHECK(value.GetSize() == 2);

  utl_IPinML utl_ipins = UTL_GetInternalPinML(pin12);

  // NORMAL
  G1.PID(G1_PR_FPM1D);
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  VtFloatS1D1 = S1D(5.5, 6.6, 7.7, 8.8);

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  UTL_PROPERTY_MANAGER::StuffContext stuffer(pm, G1_PR_FPM1D, hwType);

  pm->WriteProperty(G1_PR_FPM1D, utl_ipins, M1D(8.2, 5.4, 7.3, 0.1)); //Direct call of physical and VT driver write methods
  CHECK(FloatS1D11 == S1D(8.2, 7.3, 5.4, 0.1));
  CHECK(VtFloatS1D1 == S1D(8.2, 7.3, 5.4, 0.1));

  pm->WriteProperty(G1_PR_FPM1D, utl_ipins, M1D(4.8, 3.7, 6.5, 2.9));
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4); //change the FloatS1D11
  pm->ReadProperty(G1_PR_FPM1D, utl_ipins, result);
  CHECK(FloatS1D11 == S1D(1.1, 2.2, 3.3, 4.4));
  CHECK(VtFloatS1D1 == S1D(4.8, 6.5, 3.7, 2.9));
  CHECK(result == M1D(4.8, 3.7, 6.5, 2.9));

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  VtFloatS1D1 = S1D(5.5, 6.6, 7.7, 8.8);

  pm->WriteProperty(G1_PR_FPM1D, utl_ipins, M1D(8.2, 5.4, 7.3, 0.1)); //VtFloatS1D1 will not be changed, as the VT is disabled
  CHECK(FloatS1D11 == S1D(8.2, 7.3, 5.4, 0.1));
  CHECK(VtFloatS1D1 == S1D(5.5, 6.6, 7.7, 8.8));

  pm->ReadProperty(G1_PR_FPM1D, utl_ipins, result);
  CHECK(FloatS1D11 == S1D(8.2, 7.3, 5.4, 0.1));
  CHECK(VtFloatS1D1 == S1D(5.5, 6.6, 7.7, 8.8));
  CHECK(result == M1D(8.2, 5.4, 7.3, 0.1));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read Generic version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern STRUCT_S StructVt1;

TEST(WriteReadGeneric)
{
  printf( "\n\t ###### WriteReadGeneric ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadGeneric\n");

  // NORMAL
  G1.PID(G1_PR_ST);

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  int i = 7;
  float f = 3.5;
  bool b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  G1.Write(i, f, b); //StructVt1 will be changed in VT driver
  CHECK(StructVt1.i == 7);
  CHECK(StructVt1.f == 3.5);
  CHECK(StructVt1.b == false);

  i = 3;
  f = 5.2;
  b = true;
  G1.Write(i, f, b);

  i = 7;
  f = 3.5;
  b = false;
  G1.ReadST(i, f, b); //ReadST returns the worth of StructVt1

  CHECK(i == StructVt1.i);
  CHECK(f == StructVt1.f);
  CHECK(b == StructVt1.b);

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  i = 7;
  f = 3.5;
  b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  G1.Write(i, f, b); //StructVt1 will not be changed, as the VT is disabled
  CHECK(StructVt1.i == 2);
  CHECK(StructVt1.f == (float)4.7);
  CHECK(StructVt1.b == true);

  i = 3;
  f = 5.2;
  b = true;
  G1.ReadST(i, f, b); //ReadST returns the value from physical driver

  CHECK(i == 7);
  CHECK(f == 3.5);
  CHECK(b == false);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read Generic PinML version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(WriteReadGenericPinML)
{
  printf( "\n\t ###### WriteReadGenericPinML ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadGenericPinML\n");

  // NORMAL
  G1.PID(G1_PR_STP);

  const PinML pins = "pin12";
  CHECK(pins.Valid());

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  int i = 7;
  float f = 3.5;
  bool b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  G1.Write(pins, i, f, b); //StructVt1 will be changed in VT driver
  CHECK(StructVt1.i == 7);
  CHECK(StructVt1.f == 3.5);
  CHECK(StructVt1.b == false);

  i = 3;
  f = 5.2;
  b = true;
  G1.Write(pins, i, f, b);

  i = 7;
  f = 3.5;
  b = false;
  G1.ReadST(pins, i, f, b); //ReadST returns the worth of StructVt1

  CHECK(i == StructVt1.i);
  CHECK(f == StructVt1.f);
  CHECK(b == StructVt1.b);

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  i = 7;
  f = 3.5;
  b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  G1.Write(pins, i, f, b); //StructVt1 will not be changed, as the VT is disabled
  CHECK(StructVt1.i == 2);
  CHECK(StructVt1.f == (float)4.7);
  CHECK(StructVt1.b == true);

  i = 3;
  f = 5.2;
  b = true;
  G1.ReadST(pins, i, f, b); //ReadST returns the value from physical driver

  CHECK(i == 7);
  CHECK(f == 3.5);
  CHECK(b == false);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read Generic utl_IPinML version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(WriteReadGenericInternalPinML)
{
  printf( "\n\t ###### WriteReadGenericInternalPinML ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadGenericInternalPinML\n");

  // NORMAL
  G1.PID(G1_PR_STP);

  const PinML pins = "pin12";
  CHECK(pins.Valid());

  utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  UTL_PROPERTY_MANAGER::StuffContext stuffer(pm, G1_PR_STP, hwType);

  STRUCT_S tmpStruct;
  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  pm->WriteProperty(G1_PR_STP, utl_ipins, tmpStruct); //Direct call of physical and VT driver write methods
  CHECK(StructVt1.i == 7);
  CHECK(StructVt1.f == 3.5);
  CHECK(StructVt1.b == false);

  tmpStruct.i = 3;
  tmpStruct.f = 5.2;
  tmpStruct.b = true;
  pm->WriteProperty(G1_PR_STP, utl_ipins, tmpStruct);

  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;
  pm->ReadProperty(G1_PR_STP, utl_ipins, tmpStruct);

  CHECK(tmpStruct.i == StructVt1.i);
  CHECK(tmpStruct.f == StructVt1.f);
  CHECK(tmpStruct.b == StructVt1.b);

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  pm->WriteProperty(G1_PR_STP, utl_ipins, tmpStruct); //StructVt1 will not be changed, as the VT is disabled
  CHECK(StructVt1.i == 2);
  CHECK(StructVt1.f == (float)4.7);
  CHECK(StructVt1.b == true);

  tmpStruct.i = 3;
  tmpStruct.f = 5.2;
  tmpStruct.b = true;
  pm->ReadProperty(G1_PR_STP, utl_ipins, tmpStruct); //tmpStruct will be the value from physical driver

  CHECK(tmpStruct.i == 7);
  CHECK(tmpStruct.f == 3.5);
  CHECK(tmpStruct.b == false);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Write and Read Generic Per Driver List version
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(WriteReadGenericPerDriverList)
{
  printf( "\n\t ###### WriteReadGenericPerDriverList ######\n" );

  if (isDumpDebug())
    printf("***** WriteReadGenericPerDriverList\n");

  // NORMAL
  G1.PID(G1_PR_ST);

  const PinML pins = "pin12";
  CHECK(pins.Valid());

  //Enable Virtual Test Mode
  pm->SetVirtualTest(true);

  STRUCT_S tmpStruct;
  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  UTL_PIN2DRIVER_LIST drivers;
  pm->GetDrivers(G1_PR_ST, pins, drivers);

  pm->WritePropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);
  CHECK(StructVt1.i == 7);
  CHECK(StructVt1.f == 3.5);
  CHECK(StructVt1.b == false);

  tmpStruct.i = 3;
  tmpStruct.f = 5.2;
  tmpStruct.b = true;
  pm->WritePropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);

  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;
  pm->ReadPropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);

  CHECK(tmpStruct.i == StructVt1.i);
  CHECK(tmpStruct.f == StructVt1.f);
  CHECK(tmpStruct.b == StructVt1.b);

  //checking ReadPropertyPerDriver when VT is enabled
  tmpStruct.i = 4;
  tmpStruct.f = 1.8;
  tmpStruct.b = false;
  pm->WritePropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);
  CHECK(StructVt1.i == 4);
  CHECK(StructVt1.f == (float)1.8);
  CHECK(StructVt1.b == false);

  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = true;
  pm->ReadPropertyPerDriver(G1_PR_ST, tmpStruct);
  CHECK(tmpStruct.i == StructVt1.i);
  CHECK(tmpStruct.f == StructVt1.f);
  CHECK(tmpStruct.b == StructVt1.b);
  /////////////////////////////////////////////////////

  //Disable Virtual Test Mode
  pm->SetVirtualTest(false);

  tmpStruct.i = 7;
  tmpStruct.f = 3.5;
  tmpStruct.b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  pm->WritePropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);
  CHECK(StructVt1.i == 2);
  CHECK(StructVt1.f == (float)4.7);
  CHECK(StructVt1.b == true);

  tmpStruct = StructVt1;
  pm->ReadPropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);
  CHECK(tmpStruct.i != StructVt1.i);
  CHECK(tmpStruct.f != StructVt1.f);
  CHECK(tmpStruct.b != StructVt1.b);

  //checking ReadPropertyPerDriver when VT is disabled
  tmpStruct.i = 4;
  tmpStruct.f = 1.8;
  tmpStruct.b = false;

  //set StructVt1
  StructVt1.i = 2;
  StructVt1.f = 4.7;
  StructVt1.b = true;

  pm->WritePropertyPerDriverList(G1_PR_ST, tmpStruct, drivers);
  CHECK(StructVt1.i == 2);
  CHECK(StructVt1.f == (float)4.7);
  CHECK(StructVt1.b == true);

  tmpStruct = StructVt1;
  pm->ReadPropertyPerDriver(G1_PR_ST, tmpStruct);
  CHECK(tmpStruct.i != StructVt1.i);
  CHECK(tmpStruct.f != StructVt1.f);
  CHECK(tmpStruct.b != StructVt1.b);
  //////////////////////////////////////////////////////
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Virtual test suspend/resume
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(VTEnable)
{
  printf( "\n\t ###### VT Enable/Suspend/Resume ######\n" );

  dm->SetVirtualTestMode(false); // This is normally set through Launcher via envvar
  CHECK(dm->isVirtualTest() == false); // because it's disabled
  CHECK(dm->isVirtualTestActive() == false); // because it's disabled
  CHECK(TestProg.IsVirtualTestActive() == false); // because it's disabled

  dm->SetVirtualTestMode(true);
  CHECK(dm->isVirtualTest() == true); // because it's enabled
  TestProg.ResumeVirtualTest();
  CHECK(VtFloatS1 == S(2.0)); // resume event came through
  CHECK(dm->isVirtualTestActive() == true); // enabled and resumed
  CHECK(TestProg.IsVirtualTestActive() == true); // enabled and resumed

  TestProg.SuspendVirtualTest();
  CHECK(VtFloatS1 == S(1.0)); // suspend event came through
  CHECK(dm->isVirtualTest() == true); // because it's still enabled
  CHECK(dm->isVirtualTestActive() == false); // enabled, but suspended
  CHECK(TestProg.IsVirtualTestActive() == false); // enabled, but suspended

  UTL_ProcessEvent(UTL_RESET_TEST_EVENT);  
  CHECK(VtFloatS1 == S(3.0)); // reset event came through

  TestProg.ResumeVirtualTest();
  CHECK(VtFloatS1 == S(2.0)); // resume event came through
}
