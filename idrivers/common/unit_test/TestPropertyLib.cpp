//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestPropertyLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-07-30 jvf   SPR 112576 - created 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <EVO_GDT.hxx>

#include <unit_test/LtxUtso.h>
#include "g1.h"
#include "UTLErrorHandler.hxx"
#include <sys/time.h>

#include <dev/UTLDigitalSupport.h>

using namespace std;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_G1 G1;
extern int ev_i_am_utlrt;

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PREPARE FOR VALIDATION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ExtendedValidation)
{
  printf( "\n\t ###### ExtendedValidation ######\n" );

  int ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("P12");
  UTL_AddValidationTypes("pin12a", &ht, 1);
  UTL_AddValidationTypes("pin12b", &ht, 1);
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("g1")->GetPropertyManager()->SetExtendedValidation(true);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GDT PANEL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(GDTPanel)
{
  printf( "\n\t ###### GDTPanel ######\n" );

  if (isDumpDebug())
    cout << "\t Start of GDT tests" << endl;

  int saveMode = ev_i_am_utlrt;
  ev_i_am_utlrt = 1;
  EVO_GDT *gdt = new(BASE_SHMINFO)EVO_GDT("G1_GDT_Obj");
  CHECK(gdt != NULL);
  gdt -> AddPinGroup(-1,-1,"pin1+pin12");      //gdt -> ChangePinGroup("pin1+pin12");
  gdt -> set_execute_command(GDT_EXEC_APPLY_TO_PROPERTY,0,0);
  //CHECK(gdt -> Execute() != 0);
  ev_i_am_utlrt = saveMode;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT S
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatS FloatS11,FloatS12;

FloatS S (double v1)                                   
{ FloatS v = v1; return v; }

TEST(FloatS)
{
  printf( "\n\t ###### FloatS ######\n" );

  if (isDumpDebug())
    printf("***** FloatS\n");
  // NORMAL
  G1.PID(G1_PR_FS);
  FloatS11 = S(9.8);
  FloatS12 = S(7.6);
  // write
  G1.Write(S(3.7));
  CHECK(FloatS11 == S(3.7));
  CHECK(FloatS12 == S(3.7));
  // get
  CHECK(G1.GetS() == S(3.7));
  CHECK(FloatS11 == S(3.7));
  CHECK(FloatS12 == S(3.7));
  // read
  CHECK(G1.ReadS() == S(3.7));
  CHECK(FloatS11 == S(3.7));
  CHECK(FloatS12 == S(3.7));
  // validate
  G1.Validate(S(9.0));
  CHECK(G1.GetS() == S(3.7));
  // stored states
  CHECK_EQUAL(true, UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck());
  G1.Write(S(7.2));
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  CHECK(ssid != -1);
  ssm->OpenStoredState(ssid);
  CHECK_EQUAL(false, UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck());
  G1.Write(S(1.5));
  CHECK(G1.GetS() == S(1.5));
  G1.Write(S(3.9));
  CHECK(G1.GetS() == S(3.9));
  ssm->CloseStoredState();
  CHECK_EQUAL(true, UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck());
  CHECK(G1.GetS() == S(7.2));
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetS() == S(3.9));

  // Verify disabled redundancy check	
  G1.Write(S(7.2));
  ssm->OpenStoredState(ssid);
  G1.Write(S(7.2));
  CHECK(G1.GetS() == S(7.2));
  ssm->CloseStoredState();
  G1.Write(S(3.9));
  CHECK(G1.GetS() == S(3.9));
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetS() == S(7.2));

  // constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-10.0));
  CHECK(v2 == S(10.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT S1D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatS1D FloatS1D11,FloatS1D12;

FloatS1D S1D (double v0, double v1) 
{ FloatS1D v(2); v[0] = v0; v[1] = v1; return v; }

TEST(FloatS1D)
{
  printf( "\n\t ###### FloatS1D ######\n" );

  if (isDumpDebug())
    printf("***** FloatS1D\n");
  // NORMAL
  G1.PID(G1_PR_FS1D);
  FloatS1D11 = S1D(9.8, 5.4);
  FloatS1D12 = S1D(7.6, 3.2);
  // write
  G1.Write(S1D(3.7, 9.5));
  CHECK(FloatS1D11 == S1D(3.7, 9.5));
  CHECK(FloatS1D12 == S1D(3.7, 9.5));
  // get
  CHECK(G1.GetS1D() == S1D(3.7, 9.5));
  CHECK(FloatS1D11 == S1D(3.7, 9.5));
  CHECK(FloatS1D12 == S1D(3.7, 9.5));
  // read
  CHECK(G1.ReadS1D() == S1D(3.7, 9.5));
  CHECK(FloatS1D11 == S1D(3.7, 9.5));
  CHECK(FloatS1D12 == S1D(3.7, 9.5));
  // validate
  G1.Validate(S1D(9.0, 7.0));
  CHECK(G1.GetS1D() == S1D(3.7, 9.5));
  // constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-12.0));
  CHECK(v2 == S(12.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT S2D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatS2D FloatS2D11,FloatS2D12;

FloatS2D S2D (double v1, double v2, double v3, double v4)  
{ FloatS2D v(2,2); v[0][0] = v1; v[0][1] = v2; v[1][0] = v3; v[1][1] = v4; return v; }

TEST(FloatS2D)
{
  printf( "\n\t ###### FloatS2D ######\n" );

  if (isDumpDebug())
    printf("***** FloatS2D\n");
  // NORMAL
  G1.PID(G1_PR_FS2D);
  FloatS2D11 = S2D(9.8, 5.4, 3.2, 7.0);
  FloatS2D12 = S2D(7.6, 3.2, 2.9, 4.1);
  // write
  G1.Write(S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D11 == S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D12 == S2D(3.7, 9.5, 4.2, 5.2));
  // get
  CHECK(G1.GetS2D() == S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D11 == S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D12 == S2D(3.7, 9.5, 4.2, 5.2));
  // read
  CHECK(G1.ReadS2D() == S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D11 == S2D(3.7, 9.5, 4.2, 5.2));
  CHECK(FloatS2D12 == S2D(3.7, 9.5, 4.2, 5.2));
  // validate
  G1.Validate(S2D(9.0, 7.0, 2.2, 1.7));
  CHECK(G1.GetS2D() == S2D(3.7, 9.5, 4.2, 5.2));
  // constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-14.0));
  CHECK(v2 == S(14.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT M
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatM FloatM11,FloatM12;

FloatM M (double v1, double v2)                        
{ FloatM v; v[SITE_1] = v1; v[SITE_2] = v2; return v; }

TEST(FloatM)
{
  printf( "\n\t ###### FloatM ######\n" );

  if (isDumpDebug())
    printf("***** FloatM\n");
  // NORMAL
  G1.PID(G1_PR_FM);
  FloatM11 = M(9.8, 7.6);
  FloatM12 = M(5.4, 3.2);
  // write
  G1.Write(M(6.7, 7.8));
  CHECK(FloatM11 == M(6.7, 7.8));
  CHECK(FloatM12 == M(6.7, 7.8));
  CHECK(G1.GetM() == M(6.7, 7.8));
  // get
  CHECK(G1.GetM() == M(6.7, 7.8));
  if ( G1.GetM() != M(6.7, 7.8) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  CHECK(FloatM11 == M(6.7, 7.8));
  CHECK(FloatM12 == M(6.7, 7.8));
  // read
  CHECK(G1.ReadM() == M(6.7, 7.8));
  CHECK(FloatM11 == M(6.7, 7.8));
  CHECK(FloatM12 == M(6.7, 7.8));
  // validate
  G1.Validate(M(9.0, 11.0));
  // stored states
  G1.Write(M(7.2, 4.5));
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  CHECK(ssid != -1);
  ssm->OpenStoredState(ssid);
  G1.Write(M(2.4, 3.6));
  CHECK(G1.GetM() == M(2.4, 3.6));
  if ( G1.GetM() != M(2.4, 3.6) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  G1.Write(M(9.2, 5.0));
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  ssm->CloseStoredState();
  CHECK(G1.GetM() == M(7.2, 4.5));
  if ( G1.GetM() != M(7.2, 4.5) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }

  // Verify disabled redundancy check	
  G1.Write(M(2.4, 3.6));
  ssm->OpenStoredState(ssid);
  G1.Write(M(2.4, 3.6));
  CHECK(G1.GetM() == M(2.4, 3.6));
  if ( G1.GetM() != M(2.4, 3.6) ) {
    std::cout << " G1.GetM() = " << G1.GetM() << std::endl;
  }
  ssm->CloseStoredState();
  G1.Write(M(9.2, 5.0));
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0) ) {
    std::cout << " G1.GetM() = " << G1.GetM() << std::endl;
  }
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetM() == M(2.4, 3.6));
  if ( G1.GetM() != M(2.4, 3.6) ) {
    std::cout << " G1.GetM() = " << G1.GetM() << std::endl;
  }

  // Constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-10.0));
  CHECK(v2 == S(10.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT M1D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatM1D FloatM1D11,FloatM1D12;

FloatM1D M1D(double v1, double v2, double v3, double v4)    
{ FloatM1D v(2); v[SITE_1][0] = v1; v[SITE_1][1] = v2; v[SITE_2][0] = v3; v[SITE_2][1] = v4; return v; }

TEST(FloatM1D)
{
  printf( "\n\t ###### FloatM1D ######\n" );

  if (isDumpDebug())
    printf("***** FloatM1D\n");
  // NORMAL
  G1.PID(G1_PR_FM1D);
  FloatM1D11 = M1D(9.8, 7.6, 1.2, 3.4);
  FloatM1D12 = M1D(5.4, 3.2, 5.6, 7.8);
  // write
  G1.Write(M1D(6.7, 7.8, 0.8, 6.2));
  CHECK(FloatM1D11 == M1D(6.7, 7.8, 0.8, 6.2));
  CHECK(FloatM1D12 == M1D(6.7, 7.8, 0.8, 6.2));
  CHECK(G1.GetM1D() == M1D(6.7, 7.8, 0.8, 6.2));
  // get
  CHECK(G1.GetM1D() == M1D(6.7, 7.8, 0.8, 6.2));
  CHECK(FloatM1D11 == M1D(6.7, 7.8, 0.8, 6.2));
  CHECK(FloatM1D12 == M1D(6.7, 7.8, 0.8, 6.2));
  // read
  G1.Write(M1D(1.2, 5.1, 4.4, 1.9));
  CHECK(G1.ReadM1D() == M1D(1.2, 5.1, 4.4, 1.9));
  CHECK(FloatM1D11 == M1D(1.2, 5.1, 4.4, 1.9));
  CHECK(FloatM1D12 == M1D(1.2, 5.1, 4.4, 1.9));
  // validate
  G1.Validate(M1D(9.0, 11.0, 6.0, 12.0));
  // Constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-10.0));
  CHECK(v2 == S(10.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT M2D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern FloatM2D FloatM2D11,FloatM2D12;

FloatM2D M2D(double v1, double v2, double v3, double v4, double v5, double v6, double v7, double v8) 
{ FloatM2D v(2,2); v[SITE_1][0][0] = v1; v[SITE_1][0][1] = v2; v[SITE_1][1][0] = v3; v[SITE_1][1][1] = v4; v[SITE_2][0][0] = v5; v[SITE_2][0][1] = v6; v[SITE_2][1][0] = v7; v[SITE_2][1][1] = v8; return v; }

TEST(FloatM2D)
{
  printf( "\n\t ###### FloatM2d ######\n" );

  if (isDumpDebug())
    printf("***** FloatM2D\n");
  // NORMAL
  G1.PID(G1_PR_FM2D);
  FloatM2D11 = M2D(1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8);
  FloatM2D12 = M2D(8.1, 7.2, 6.3, 5.4, 4.5, 3.6, 2.7, 1.8);
  // write
  G1.Write(M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D11 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D12 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  // get
  CHECK(G1.GetM2D() == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D11 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D12 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  // read
  CHECK(G1.ReadM2D() == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D11 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatM2D12 == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  // validate
  G1.Validate(M2D(1.0, 5.0, 7.0, 3.0, 4.0, 8.0, 6.0, 2.0));
  // Constraints
  FloatS v1,v2;
  G1.GetConstraints(v1, v2);
  CHECK(v1 == S(-10.0));
  CHECK(v2 == S(10.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT PM1D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS1D S1D(double v1, double v2, double v3, double v4)
{ FloatS1D v(4); v[0] = v1; v[1] = v2; v[2] = v3; v[3] = v4; return v; }

TEST(FloatPM1D)
{
  printf( "\n\t ###### FloatPM1D ######\n" );

  if (isDumpDebug())
    printf("***** FloatPM1D\n");
  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // local definitions
  FloatM1D value(pin12.GetNumPins());
  CHECK(value.GetSize() == 2);

  // NORMAL
  G1.PID(G1_PR_FPM1D);
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  FloatS1D12 = S1D(5.5, 6.6, 7.7, 8.8);
  // write
  G1.Write(pin12, M1D(8.2, 5.4, 7.3, 0.1));
  CHECK(FloatS1D11 == S1D(8.2, 2.2, 3.3, 5.4));
  CHECK(FloatS1D12 == S1D(5.5, 7.3, 0.1, 8.8));
  // get
  CHECK(G1.GetPM1D(pin12) == M1D(8.2, 5.4, 7.3, 0.1));
  CHECK(FloatS1D11 == S1D(8.2, 2.2, 3.3, 5.4));
  CHECK(FloatS1D12 == S1D(5.5, 7.3, 0.1, 8.8));
  // read
  CHECK(G1.ReadPM1D(pin12) == M1D(8.2, 5.4, 7.3, 0.1));
  CHECK(FloatS1D11 == S1D(8.2, 2.2, 3.3, 5.4));
  CHECK(FloatS1D12 == S1D(5.5, 7.3, 0.1, 8.8));
  CHECK(G1.ReadPM1DSIM(pin12, M1D(8.2, 5.4, 7.3, 0.1)) == M1D(8.2, 5.4, 7.3, 0.1));
  CHECK(G1.ReadPM1DSIM(pin12, FloatM1D(1, 1.1)) == M1D(1.1, 1.1, 1.1, 1.1));
  // validate
  G1.Validate(pin12, M1D(6.0, 10.0, 8.0, 4.0));
  // write (M)
  G1.Write(pin12, M(7.2, 4.3));
  CHECK(FloatS1D11 == S1D(7.2, 2.2, 3.3, 7.2));
  CHECK(FloatS1D12 == S1D(5.5, 4.3, 4.3, 8.8));
  CHECK(G1.GetPM1D(pin12) == M1D(7.2, 7.2, 4.3, 4.3));
  // write (S)
  G1.Write(pin12, S(9.7));
  CHECK(FloatS1D11 == S1D(9.7, 2.2, 3.3, 9.7));
  CHECK(FloatS1D12 == S1D(5.5, 9.7, 9.7, 8.8));
  CHECK(G1.GetPM1D(pin12) == M1D(9.7, 9.7, 9.7, 9.7));
  // write (double)
  G1.Write(pin12, 2.9);
  CHECK(FloatS1D11 == S1D(2.9, 2.2, 3.3, 2.9));
  CHECK(FloatS1D12 == S1D(5.5, 2.9, 2.9, 8.8));
  CHECK(G1.GetPM1D(pin12) == M1D(2.9, 2.9, 2.9, 2.9));
  // stored states
  G1.Write(pin12, M1D(2.3, 1.8, 5.6, 3.9));
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  CHECK(ssid != -1);
  ssm->OpenStoredState(ssid);
  G1.Write(pin12, M1D(1.3, 9.7, 3.5, 7.2));
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));
  G1.Write(pin12, M1D(1.3, 9.7, 3.5, 7.2));
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));
  G1.Write(pin12, M1D(1.3, 9.7, 3.5, 7.2));
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));
  ssm->CloseStoredState();
  CHECK(G1.GetPM1D(pin12) == M1D(2.3, 1.8, 5.6, 3.9));
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));

  // Verify disabled redundancy check	
  G1.Write(pin12, M1D(1.3, 9.7, 3.5, 7.2));
  ssm->OpenStoredState(ssid);
  G1.Write(pin12, M1D(1.3, 9.7, 3.5, 7.2));
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));
  ssm->CloseStoredState();
  G1.Write(pin12, M1D(2.3, 1.8, 5.6, 3.9));
  CHECK(G1.GetPM1D(pin12) == M1D(2.3, 1.8, 5.6, 3.9));
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetPM1D(pin12) == M1D(1.3, 9.7, 3.5, 7.2));

  // sv constraints
  FloatS1D vmin(pin12.GetNumPins()), vmax(pin12.GetNumPins());
  G1.GetConstraints(pin12, vmin, vmax);
  CHECK(vmin == S1D(-10.0, -11.0));
  CHECK(vmax == S1D(10.0, 11.0));
  // hardware type constraints
  double dmin, dmax;
  G1.GetConstraints(UTL_RESOURCE_MANAGER::instance()->GetHardwareType("P11"), dmin, dmax);
  CHECK_EQUAL(dmin, -14.0);
  CHECK_EQUAL(dmax, 14.0);

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE TYPE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(HardwareType)
{
  printf( "\n\t ###### HardwareType ######\n" );

  UTL_DRIVER_MANAGER* dm = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_PROPERTY_MANAGER* pm = dm->GetPropertyManager("g1");
  int ht = dm->GetHardwareType("P12", "P12");
  const PinML pin12 = "pin12";
  G1.PID(G1_PR_FPM1D);
  FloatS1D11 = S1D(1.1, 2.2, 3.3, 4.4);
  FloatS1D12 = S1D(5.5, 6.6, 7.7, 8.8);
  G1.Write(pin12, M1D(8.2, 5.4, 7.3, 0.1));
  CHECK_EQUAL( S1D(8.2, 2.2, 3.3, 5.4), FloatS1D11 );
  CHECK_EQUAL( S1D(5.5, 7.3, 0.1, 8.8), FloatS1D12 );
  {
	UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE ps(pm, ht);
    G1.Write(pin12, M1D(8.22, 5.44, 7.33, 0.11));
    CHECK_EQUAL( S1D(8.2, 2.2, 3.3, 5.4), FloatS1D11 );
    CHECK_EQUAL( S1D(5.5, 7.3, 0.1, 8.8), FloatS1D12 );
  }
  G1.Write(pin12, M1D(8.2, 5.4, 7.3, 0.1));
  CHECK_EQUAL( S1D(8.2, 2.2, 3.3, 5.4), FloatS1D11 );
  CHECK_EQUAL( S1D(5.5, 7.3, 0.1, 8.8), FloatS1D12 );
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT PM2D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS2D S2D(double v1, double v2, double v3, double v4, double v5, double v6, double v7, double v8)
{ FloatS2D v(4,2); v[0][0] = v1; v[0][1] = v2; v[1][0] = v3; v[1][1] = v4; v[2][0] = v5; v[2][1] = v6; v[3][0] = v7; v[3][1] = v8; return v; }

TEST(FloatPM2D)
{
  printf( "\n\t ###### FloatPM2D ######\n" );

  if (isDumpDebug())
    printf("***** FloatPM2D\n");

  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // local definitions
  FloatM2D value(pin12.GetNumPins(), 2);
  CHECK(value.GetSize() == 4);
  CHECK(value.GetSize(1) == 2);
  CHECK(value.GetSize(2) == 2);

  // NORMAL
  G1.PID(G1_PR_FPM2D);
  FloatS2D11 = S2D(1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8);
  FloatS2D12 = S2D(8.1, 7.2, 6.3, 5.4, 4.5, 3.6, 2.7, 1.8);
  // write
  G1.Write(pin12, M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatS2D11 == S2D(1.2, 2.4, 3.3, 4.4, 5.5, 6.6, 3.6, 4.8));
  CHECK(FloatS2D12 == S2D(8.1, 7.2, 5.1, 6.3, 7.5, 8.7, 2.7, 1.8));
  // get
  CHECK(G1.GetPM2D(pin12) == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatS2D11 == S2D(1.2, 2.4, 3.3, 4.4, 5.5, 6.6, 3.6, 4.8));
  CHECK(FloatS2D12 == S2D(8.1, 7.2, 5.1, 6.3, 7.5, 8.7, 2.7, 1.8));
  // read
  CHECK(G1.ReadPM2D(pin12) == M2D(1.2, 2.4, 3.6, 4.8, 5.1, 6.3, 7.5, 8.7));
  CHECK(FloatS2D11 == S2D(1.2, 2.4, 3.3, 4.4, 5.5, 6.6, 3.6, 4.8));
  CHECK(FloatS2D12 == S2D(8.1, 7.2, 5.1, 6.3, 7.5, 8.7, 2.7, 1.8));
  // validate
  G1.Validate(pin12, M2D(1.0, 5.0, 7.0, 3.0, 4.0, 8.0, 6.0, 2.0));
  // Constraints
  FloatS1D vmin(pin12.GetNumPins()), vmax(pin12.GetNumPins());
  G1.GetConstraints(pin12, vmin, vmax);
  CHECK(vmin == S1D(-10.0, -10.0));
  CHECK(vmax == S1D(10.0, 10.0));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRING S
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern StringS StringS11, StringS12;

TEST(StringS)
{
  printf( "\n\t ###### StringS ######\n" );

  if (isDumpDebug())
    printf("***** StringS\n");
  // NORMAL
  G1.PID(G1_PR_SS);
  // write
  G1.Write(StringS("ALFA"));
  CHECK(StringS11 == "ALFA");
  // get
  CHECK(G1.GetSS() == "ALFA");
  CHECK(StringS11 == "ALFA");
  // read
  CHECK(G1.ReadSS() == "ALFA");
  CHECK(StringS11 == "ALFA");

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRING PM1D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern StringS1D StringS1D11, StringS1D12;

StringS1D SS1D(const char* v1, const char* v2, const char* v3, const char* v4)
{ StringS1D v(4); v[0] = v1; v[1] = v2; v[2] = v3; v[3] = v4; return v; }

StringM1D SM1D(const char* v1, const char* v2, const char* v3, const char* v4)
{ StringM1D v(2); v[SITE_1][0] = v1; v[SITE_1][1] = v2; v[SITE_2][0] = v3; v[SITE_2][1] = v4; return v; }

TEST(StringPM1D)
{
  printf( "\n\t ###### StringPM1D ######\n" );

  if (isDumpDebug())
    printf("***** StringPM1D\n");

  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // NORMAL
  G1.PID(G1_PR_SM1D);
  // write
  G1.Write(pin12, SM1D("ALFA", "ALFA", "GAMA", "BETA"));
  CHECK(StringS1D11 == SS1D("ALFA", "", "", "ALFA"));
  CHECK(StringS1D12 == SS1D("", "GAMA", "BETA", ""));
  // get
  CHECK(G1.GetSPM1D(pin12) == SM1D("ALFA", "ALFA", "GAMA", "BETA"));
  CHECK(StringS1D11 == SS1D("ALFA", "", "", "ALFA"));
  CHECK(StringS1D12 == SS1D("", "GAMA", "BETA", ""));
  // read
  CHECK(G1.ReadSPM1D(pin12) == SM1D("ALFA", "ALFA", "GAMA", "BETA"));
  CHECK(StringS1D11 == SS1D("ALFA", "", "", "ALFA"));
  CHECK(StringS1D12 == SS1D("", "GAMA", "BETA", ""));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUM PM1D
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern EnumS1D<ENUM_M1D> EnumS1D11, EnumS1D12;

EnumS1D<ENUM_M1D> ES1D(ENUM_M1D v1, ENUM_M1D v2, ENUM_M1D v3, ENUM_M1D v4)
{ EnumS1D<ENUM_M1D> v(4); v[0] = v1; v[1] = v2; v[2] = v3; v[3] = v4; return v; }

EnumM1D<ENUM_M1D> EM1D(ENUM_M1D v1, ENUM_M1D v2, ENUM_M1D v3, ENUM_M1D v4)
{ EnumM1D<ENUM_M1D> v(2); v[SITE_1][0] = v1; v[SITE_1][1] = v2; v[SITE_2][0] = v3; v[SITE_2][1] = v4; return v; }

EnumM1D<ENUM_M1D> EM1DS(ENUM_M1D v1)
{ EnumM1D<ENUM_M1D> v(2); v = v1; return v; }

TEST(EnumPM1D)
{
  printf( "\n\t ###### EnumPM1D ######\n" );

  if (isDumpDebug())
    printf("***** EnumPM1D\n");

  // pins
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // NORMAL
  G1.PID(G1_PR_EM1D);
  // write
  G1.Write(pin12, EM1D(ENUM1, ENUM2, ENUM3, ENUM4));
  CHECK(EnumS1D11 == ES1D(ENUM1, ENUM_VOID, ENUM_VOID, ENUM2));
  CHECK(EnumS1D12 == ES1D(ENUM_VOID, ENUM3, ENUM4, ENUM_VOID));
  // get
  CHECK(G1.GetEPM1D(pin12) == EM1D(ENUM1, ENUM2, ENUM3, ENUM4));
  CHECK(EnumS1D11 == ES1D(ENUM1, ENUM_VOID, ENUM_VOID, ENUM2));
  CHECK(EnumS1D12 == ES1D(ENUM_VOID, ENUM3, ENUM4, ENUM_VOID));
  // read
  CHECK(G1.ReadEPM1D(pin12) == EM1D(ENUM1, ENUM2, ENUM3, ENUM4));
  CHECK(EnumS1D11 == ES1D(ENUM1, ENUM_VOID, ENUM_VOID, ENUM2));
  CHECK(EnumS1D12 == ES1D(ENUM_VOID, ENUM3, ENUM4, ENUM_VOID));
  // validate
  G1.Validate(pin12, EM1D(ENUM1, ENUM2, ENUM3, ENUM4));
  // write scalar
  G1.Write(pin12, EM1DS(ENUM3));
  CHECK(G1.GetEPM1D(pin12) == EM1D(ENUM3, ENUM3, ENUM3, ENUM3));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINML
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(PinML)
{
  printf( "\n\t ###### PinML ######\n" );

  if (isDumpDebug())
    printf("***** PinML\n");
  // NORMAL
  G1.PID(G1_PR_PML);
  // pins
  const PinML pin = "pin12";
  CHECK(pin.Valid());
  // FIX write
  //G1.Write(pin);

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// BASICVAR S
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern BasicVar BasicVarS11, BasicVarS12;

TEST(BasicVarS)
{
  printf( "\n\t ###### BasicVarS ######\n" );

  if (isDumpDebug())
    printf("***** BasicVarS\n");
  // NORMAL
  G1.PID(G1_PR_BS);
  BasicVarS11 = BoolS(false);
  BasicVarS12 = FloatS(2.5);
  // write
  G1.Write(IntS(3));
  CHECK(BasicVarS11 == IntS(3));
  CHECK(BasicVarS12 == IntS(3));

  // read
  CHECK(G1.ReadBS() == IntS(3));

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRUCT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Struct)
{
  printf( "\n\t ###### Struct ######\n" );

  if (isDumpDebug())
    printf("***** Struct\n");
  // NORMAL
  G1.PID(G1_PR_ST);
  // write
  int i = 7; float f = 3.5; bool b = false;
  G1.Write(i, f, b);
  G1.ReadST(i, f, b);
  CHECK(i == 7);
  CHECK(f == 3.5);
  CHECK(b == false);

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRUCT PIN
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(StructPinML)
{
  printf( "\n\t ###### StructPinML ######\n" );

  if (isDumpDebug())
    printf("***** Struct PinML\n");
  // NORMAL
  G1.PID(G1_PR_STP);
  // pins
  const PinML pin = "pin12";
  CHECK(pin.Valid());
  // write
  int i = 7; float f = 3.5; bool b = false;
  G1.Write(pin, i, f, b);
  G1.ReadST(pin, i, f, b);
  CHECK(i == 7);
  CHECK(f == 3.5);
  CHECK(b == false);

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY MANAGER MESSAGES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(PropertyManagerMessages)
{
  printf( "\n\t ###### PropertyManagerMessages ######\n" );

  if (isDumpDebug())
    printf("***** Property Manager messages\n");

  // invalid property id
  if (isDumpDebug())
    printf("----- Invalid property ID\n");
  G1.PID(98);
  G1.Write(S(0.0));

  // no driverd loaded (?)

  // property not found
  if (isDumpDebug())
    printf("----- Property not found\n");
  G1.PID(G1_PR_FSE);
  G1.Write(S(0.0));

  // inconsistent property and data types
  if (isDumpDebug())
    printf("----- Inconsistent property and data types\n");
  G1.PID(G1_PR_FS);
  IntS v1;
  G1.Write(v1);

  // pin
  const PinML pin12 = "pin12";
  CHECK(pin12.Valid());

  // invalid property id
  if (isDumpDebug())
    printf("----- Invalid property ID\n");
  G1.PID(99);
  G1.Write(pin12, M1D(0.0, 0.0, 0.0, 0.0));

  // no driverd loaded (?)

  // property not found
  if (isDumpDebug())
    printf("----- Property not found\n");
  G1.PID(G1_PR_FSE);
  G1.Write(pin12, M1D(0.0, 0.0, 0.0, 0.0));

  // inconsistent property and data types
  if (isDumpDebug())
    printf("----- Inconsistent property and data types\n");
  G1.PID(G1_PR_FM1D);
  IntM1D v2(2);
  G1.Write(pin12, v2);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY S MESSAGES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(PropertyS)
{
  printf( "\n\t ###### PropertyManagerMessages ######\n" );

  if (isDumpDebug())
    printf("***** PropertyS messages\n");

  // out of range
  if (isDumpDebug())
    printf("----- Out of range\n");
  G1.PID(G1_PR_FS);
  G1.Validate(S(15.0));
  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY M MESSAGES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(PropertyM)
{
  printf( "\n\t ###### PropertyM ######\n" );

  if (isDumpDebug())
    printf("***** PropertyM messages\n");

  // out of range
  if (isDumpDebug())
    printf("----- Out of range\n");
  G1.PID(G1_PR_FM);
  G1.Validate(M(15.0, 15.0));
  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Concurrent support
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

TEST(Concurrent_M)
{
  printf( "\n\t ###### Concurrent_M ######\n" );

  int section;

  if (isDumpDebug())
    printf("***** Concurrent M\n");
  // NORMAL
  G1.PID(G1_PR_FM);
  // force cache to known value
  for (int section = -1; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS ; ++section ) {
    UTL_PROPERTY::SetSectionNum( section );
    G1.Write(M(9.8, 7.6));
    CHECK(G1.GetM() == M(9.8, 7.6));
    if ( G1.GetM() != M(9.8, 7.6) ) {
        std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
    }
  }

  // write
  UTL_PROPERTY::SetSectionNum(5);
  G1.Write(M(6.7, 7.8));
  // in the future we will have drivers assoc.on section #
  CHECK(FloatM11 == M(6.7, 7.8));
  CHECK(FloatM12 == M(6.7, 7.8));

  // check section value
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetM() == M(6.7, 7.8));
  for (int section = 0; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS ; ++section ) {
    if ( section == 5 ) continue;
    UTL_PROPERTY::SetSectionNum( section );
    CHECK(G1.GetM() == M(9.8, 7.6));
  }

  // get
  UTL_PROPERTY::SetSectionNum(5);
  CHECK(G1.GetM() == M(6.7, 7.8));
  if ( G1.GetM() != M(6.7, 7.8) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  CHECK(FloatM11 == M(6.7, 7.8));
  // read
  CHECK(G1.ReadM() == M(6.7, 7.8));
  CHECK(FloatM11 == M(6.7, 7.8));

  // stored states
  G1.Write(M(7.2, 4.5));
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  CHECK(ssid != -1);
  //note StoreState/ExecuteCachedUpdate are considered atomic
  // i.e., this must be part of the same section and cannot be nexted
  ssm->OpenStoredState(ssid);
  G1.Write(M(2.4, 3.6));
  CHECK(G1.GetM() == M(2.4, 3.6));
  if ( G1.GetM() != M(2.4, 3.6) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  G1.Write(M(9.2, 5.0));
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  ssm->CloseStoredState();
  CHECK(G1.GetM() == M(7.2, 4.5));
  if ( G1.GetM() != M(7.2, 4.5) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  // to check end of section default we switch sections to 0 and back w/o changing cache values
  UTL_PROPERTY::SetSectionNum(0);
  CHECK(G1.GetM() == M(9.8, 7.6));
  if ( G1.GetM() != M(9.8, 7.6) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetM() == M(7.2, 4.5));
  if ( G1.GetM() != M(7.2, 4.5) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  UTL_PROPERTY::SetSectionNum(5);

  ssm->ExecuteCacheUpdates(ssid);       // Will execute only in current section
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0) ) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetM() == M(9.2, 5.0));
  if ( G1.GetM() != M(9.2, 5.0)) {
    std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
  }
  // check other sections not affected
  for (int section = 1; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS; ++section ) {
    if ( section == 5 ) continue;
    UTL_PROPERTY::SetSectionNum( section );
    CHECK(G1.GetM() == M(9.8, 7.6));
    if ( G1.GetM() != M(9.8, 7.6) ) {
      std::cout << "\t  G1.GetM() = " << G1.GetM() << std::endl;
    }
  }

  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FLOAT S
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Concurrent_S)
{
  printf( "\n\t ###### Concurrent_S ######\n" );

  if (isDumpDebug())
    printf("***** Concurrent S\n");
  // NORMAL
  G1.PID(G1_PR_FS);
  FloatS11 = S(9.8);
  FloatS12 = S(7.6);
  // force cache to known value (9.8)
  for (int section = -1; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS ; ++section ) {
    UTL_PROPERTY::SetSectionNum( section );
    G1.Write(S(9.8));
    CHECK(G1.GetS() == S(9.8));
  }

  // write one section to 3.7
  UTL_PROPERTY::SetSectionNum(15);
  G1.Write(S(3.7));
  // check section (-1) value
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetS() == S(3.7));
  // check other sections not affected
  for (int section = 0; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS ; ++section ) {
    if ( section == 15 ) continue;
    UTL_PROPERTY::SetSectionNum( section );
    CHECK(G1.GetS() == S(9.8));
  }

  CHECK(FloatS11 == S(3.7));
  // get
  UTL_PROPERTY::SetSectionNum(15);
  CHECK(G1.GetS() == S(3.7));
  CHECK(FloatS12 == S(3.7));
  // read
  CHECK(G1.ReadS() == S(3.7));
  CHECK(FloatS12 == S(3.7));
  // stored states
  G1.Write(S(7.2));
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  CHECK(ssid != -1);
  ssm->OpenStoredState(ssid);
  G1.Write(S(1.5));
  CHECK(G1.GetS() == S(1.5));
  G1.Write(S(3.9));
  CHECK(G1.GetS() == S(3.9));
  ssm->CloseStoredState();
  CHECK(G1.GetS() == S(7.2));
  // to check end of section default we switch sections to 0 and back w/o changing cache values
  UTL_PROPERTY::SetSectionNum(0);
  CHECK(G1.GetS() == S(9.8));
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetS() == S(7.2));
  UTL_PROPERTY::SetSectionNum(15);
  ssm->ExecuteCacheUpdates(ssid);
  CHECK(G1.GetS() == S(3.9));
  UTL_PROPERTY::SetSectionNum(-1);
  CHECK(G1.GetS() == S(3.9));
  // check other sections not affected
  for (int section = 1; section < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS; ++section ) {
    if ( section == 15 ) continue;
    UTL_PROPERTY::SetSectionNum( section );
    CHECK(G1.GetS() == S(9.8));
  }
  UTL_ProcessErrorLog(UTL_ERR_PROCESS_CONTEXT_ALL);
}

const double DEF = 600.0;

class BSD_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    BSD_TIMEOUT () : UTL_PROPERTY_FLOAT_S(
                                          DIGITAL_PR_TIMEOUT,
                                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                      UTL_PROPERTY_CACHE_ONLY |
                                                                      UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS |
                                                                      UTL_PROPERTY_WITHOUT_LOCAL_SS |
                                                                      UTL_PROPERTY_WITH_CONCURRENT_CACHE),
                                          DEF)    // default value is 600 seconds
    {
    }
};

BSD_TIMEOUT pt;

TEST(ConcurrentProperties)
{
  printf( "\n\t ###### ConcurrentProperties ######\n" );

    BoolS cacheState;
    FloatS testValue;

    std::cout << "\t Start of concurrent property tests" << std::endl;
    std::cout << "\t Check SectionNumber errors" << std::endl;
    UTL_PROPERTY::SetSectionNum( - 2 );  // should cause an error
    UTL_PROPERTY::SetSectionNum( 16 );   // should cause an error

    // check defaults, set initial data
    std::cout << "\t Check defaults then set data" << std::endl;
    UTL_PROPERTY::SetSectionNum( -1 );   // should not cause an error
    CHECK( pt.GetCache() == DEF );  // check default set
    pt.Get( testValue );
    CHECK( testValue == DEF );  // check get accessor;

    pt.GetCacheDirty( cacheState );
    CHECK( cacheState == true );        // check cache is dirty


    testValue = 100.0;
    pt.RestoreCache( testValue );       // should set cache and not change dirty
    CHECK( pt.GetCache() == testValue ); //  check cache value set
    pt.GetCacheDirty( cacheState );
    CHECK( cacheState == true );        // check cache is dirty


    std::cout << "\t heck InitConcurrentPropertyCache" << std::endl;
    pt.InitConcurrentPropertyCache( ); // set up section data
    for ( int i = 0; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS; i++ ) 
    {
        UTL_PROPERTY::SetSectionNum( i );
        CHECK( pt.GetCache() == testValue ); // check cache value set
        if ( pt.GetCache() != testValue ) 
        {
            std::cout << "\t For sectionNumber = " << i << " Cache = " << pt.GetCache() << std::endl;
        }
        pt.RestoreCache( 50.0 + i );       // should set section cache and not change dirty
    }

    std::cout << "\t Check Cache[0] caching" << std::endl;
    UTL_PROPERTY::SetSectionNum( -1 );
    CHECK( pt.GetCache() == 65.0 );  // check cache[0] value set
    if ( pt.GetCache() != 65.0 ) 
    {
        std::cout << "\t For sectionNumber = " << -1 << " Cache = " << pt.GetCache() << std::endl;
    }
    CHECK( pt.IsRedundant( 65.0 ) == false );
    
    std::cout << "\t Check SectionNumber caching" << std::endl;
    for ( int i = 0; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS; i++ ) 
    {
        UTL_PROPERTY::SetSectionNum( i );
        CHECK( pt.GetCache() == (50.0 + i) ); // check cache value set
        if ( pt.GetCache() != (50.0 + i) ) 
        {
            std::cout << "\t For sectionNumber = " << i << " Cache = " << pt.GetCache() << std::endl;
        }
    }
    std::cout << "\t Check InitializeCache()" << std::endl;
    pt.InitializeCache();                   // reset cache to default valu
    for ( int i = 0; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS; i++ ) 
    {
        UTL_PROPERTY::SetSectionNum( i );
        CHECK( pt.GetCache() == DEF );  // check cache value set
        if ( pt.GetCache() != DEF ) 
        {
            std::cout << "\t For sectionNumber = " << i << " Cache = " << pt.GetCache() << std::endl;
        }
    }
    CHECK( pt.IsRedundant( DEF ) == false );

    std::cout << "\t End of ConcurrentProperties test" << std::endl;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read results per driver
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#if 1
TEST(ReadResultsPerDriver)
{
  printf( "\n\t ###### ReadResultsPerDriver ######\n" );

  UTL_PROPERTY_MANAGER* pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("g1")->GetPropertyManager();

  std::cout << "\t Check ReadResultsPerDriver()" << std::endl;
  // Pass down 1 and 2 and get 10 and 20 from driver P11 and 
  // 100 and 200 from driver P12. Driver P13 doesn't have this property:
  READ_RESULTS_STRUCT st (1, 2);
  pm->ReadPropertyPerDriver (G1_PR_RESULTS_PER_DRIVER, st);

  std::map<UTL_DRIVER*, RESULTS_STRUCT>& resmap = st.GetResultStructMap();
  int count = 0;
  for (std::map<UTL_DRIVER*, RESULTS_STRUCT>::iterator miter = resmap.begin(); miter != resmap.end(); ++miter, ++count)
  {
    switch (count)
    {
      case 0:
        CHECK_EQUAL(string(miter->first->GetDriverName()), "p11");
        CHECK_EQUAL(miter->second.Res1, 10);
        CHECK_EQUAL(miter->second.Res2, 20);
        break;
      case 1:
        CHECK_EQUAL(string(miter->first->GetDriverName()), "p12");
        CHECK_EQUAL(miter->second.Res1, 100);
        CHECK_EQUAL(miter->second.Res2, 200);
        break;
    }
  }
  CHECK_EQUAL (count, 2);
}
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Get drivers
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(GetDrivers)
{  
  printf( "\n\t ###### GetDrivers ######\n" );

  UTL_PROPERTY_MANAGER* pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("g1")->GetPropertyManager();

  std::cout << "\t Check GetDrivers(property)" << std::endl;
  std::vector<UTL_DRIVER*> drivers;
  pm->GetDrivers (G1_PR_RESULTS_PER_DRIVER, drivers);
  CHECK_EQUAL(drivers.size(), 2);
  CHECK_EQUAL(string(drivers[0]->GetDriverName()), "p11");
  CHECK_EQUAL(string(drivers[1]->GetDriverName()), "p12");

  std::cout << "\t Check GetDrivers(property, pins)" << std::endl;
  const PinML pins = "pin12";
  UTL_PIN2DRIVER_LIST driver_list;
  pm->GetDrivers (G1_PR_FPM1D, pins, driver_list);
  CHECK_EQUAL(driver_list.size(), 2);
  CHECK_EQUAL(string(driver_list[0].Driver->GetDriverName()), "p11");
  CHECK_EQUAL(string(driver_list[1].Driver->GetDriverName()), "p12");
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read results per driver list
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#if 1
TEST(ReadResultsPerDriverList)
{
  printf( "\n\t ###### ReadResultsPerDriverList ######\n" );

  UTL_PROPERTY_MANAGER* pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("g1")->GetPropertyManager();

  const PinML pins = "pin12";
  UTL_PIN2DRIVER_LIST driver_list;
  pm->GetDrivers (G1_PR_RESULTS_PER_DRIVER, pins, driver_list);
  CHECK_EQUAL(2, driver_list.size());
  CHECK_EQUAL("p11", string(driver_list[0].Driver->GetDriverName()));
  CHECK_EQUAL("p12", string(driver_list[1].Driver->GetDriverName()));

  std::cout << "\t Check ReadPropertyPerDriverList(1st driver)" << std::endl;
  // Pass down 5 and 6 and get 50 and 60 from driver P11. Driver P12 is not called.
  {
    READ_RESULTS_STRUCT st (5, 6);
    UTL_PIN2DRIVER_LIST single_driver_list;
    single_driver_list.push_back(driver_list[0]);
    pm->ReadPropertyPerDriverList (G1_PR_RESULTS_PER_DRIVER, st, single_driver_list);
    std::map<UTL_DRIVER*, RESULTS_STRUCT>& resmap = st.GetResultStructMap();
    CHECK_EQUAL(1, resmap.size());
    std::map<UTL_DRIVER*, RESULTS_STRUCT>::iterator miter = resmap.begin();
    CHECK_EQUAL("p11", string(miter->first->GetDriverName()));
    CHECK_EQUAL(50, miter->second.Res1);
    CHECK_EQUAL(60, miter->second.Res2);
  }

  std::cout << "\t Check ReadPropertyPerDriverList(2nd driver)" << std::endl;
  // Pass down 3 and 4 and get 300 and 400 from driver P12. Driver P11 is not called.
  {
    READ_RESULTS_STRUCT st (3, 4);
    UTL_PIN2DRIVER_LIST single_driver_list;
    single_driver_list.push_back(driver_list[1]);
    pm->ReadPropertyPerDriverList (G1_PR_RESULTS_PER_DRIVER, st, single_driver_list);
    std::map<UTL_DRIVER*, RESULTS_STRUCT>& resmap = st.GetResultStructMap();
    CHECK_EQUAL(1, resmap.size());
    std::map<UTL_DRIVER*, RESULTS_STRUCT>::iterator miter = resmap.begin();
    CHECK_EQUAL("p12", string(miter->first->GetDriverName()));
    CHECK_EQUAL(300, miter->second.Res1);
    CHECK_EQUAL(400, miter->second.Res2);
  }

  std::cout << "\t Check ReadPropertyPerDriverList(both drivers)" << std::endl;
  // Pass down 7 and 8 and get  70 and  80 from driver P11 and
  //                           700 and 800 from driver P12.
  {
    READ_RESULTS_STRUCT st (7, 8);
    UTL_PIN2DRIVER_LIST all_driver_list(driver_list);
    pm->ReadPropertyPerDriverList (G1_PR_RESULTS_PER_DRIVER, st, all_driver_list);
    std::map<UTL_DRIVER*, RESULTS_STRUCT>& resmap = st.GetResultStructMap();
    CHECK_EQUAL(2, resmap.size());
    std::map<UTL_DRIVER*, RESULTS_STRUCT>::iterator miter = resmap.begin();
    CHECK_EQUAL("p11", string(miter->first->GetDriverName()));
    CHECK_EQUAL(70, miter->second.Res1);
    CHECK_EQUAL(80, miter->second.Res2);
    ++miter;
    CHECK_EQUAL("p12", string(miter->first->GetDriverName()));
    CHECK_EQUAL(700, miter->second.Res1);
    CHECK_EQUAL(800, miter->second.Res2);
  }
}
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Broadcast message test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Message)
{
  printf( "\n\t ###### BroadcastMessage ######\n" );

  UTL_DRIVER_MESSAGE_VT_WAIT(1100000).Send();
  CHECK(FloatS11 == S(1.1));
  CHECK(FloatS12 == S(1.1));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Muxed property cache test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename Tm1d, typename Tm, typename Tfund> 
Tm1d TM1D(Tfund v1, Tfund v2, Tfund v3, Tfund v4)
{ 
  Tm1d v(2); 
  Tm m; 
  m[SITE_1] = v1; 
  m[SITE_2] = v2; 
  v.SetValue(0, m); 
  m[SITE_1] = v3; 
  m[SITE_2] = v4; 
  v.SetValue(1, m); 
  return v; 
}

TEST(MuxedPM1D)
{
  printf( "\n\t ###### MuxedPM1D ######\n" );

  // pins
  const PinML pin11 = "pin11";
  CHECK(pin11.Valid());

  // local definitions
  FloatM1D value(pin11.GetNumPins());
  CHECK(value.GetSize() == 2);

  // Float
  G1.PID(G1_PR_MUX_FPM1D);
  G1.Write(pin11, TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4));
  CHECK_EQUAL(G1.GetPM1D(pin11), (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 4.4, 4.4)));

  // Int
  G1.PID(G1_PR_MUX_IPM1D);
  G1.Write(pin11, TM1D<IntM1D, IntM, int>(1, 2, 3, 4));
  CHECK_EQUAL(G1.GetIPM1D(pin11), (TM1D<IntM1D, IntM, int>(2, 2, 4, 4)));

  // Enum
  G1.PID(G1_PR_MUX_EPM1D);
  G1.Write(pin11, TM1D<EnumM1D<ENUM_M1D>, EnumM<ENUM_M1D>, ENUM_M1D>(ENUM1, ENUM2, ENUM3, ENUM4));
  CHECK_EQUAL(G1.GetEPM1D(pin11), (TM1D<EnumM1D<ENUM_M1D>, EnumM<ENUM_M1D>, ENUM_M1D>(ENUM2, ENUM2, ENUM4, ENUM4)));

  // Unsigned
  G1.PID(G1_PR_MUX_UPM1D);
  G1.Write(pin11, TM1D<UnsignedM1D, UnsignedM, unsigned>(1, 2, 3, 4));
  CHECK_EQUAL(G1.GetUPM1D(pin11), (TM1D<UnsignedM1D, UnsignedM, unsigned>(2, 2, 4, 4)));

  // Bool
  G1.PID(G1_PR_MUX_BPM1D);
  G1.Write(pin11, TM1D<BoolM1D, BoolM, int>(true, false, false, true));
  CHECK_EQUAL(G1.GetBPM1D(pin11), (TM1D<BoolM1D, BoolM, int>(false, false, true, true)));

  // String
  G1.PID(G1_PR_MUX_SPM1D);
  G1.Write(pin11, TM1D<StringM1D, StringM, const char*>("1", "2", "3", "4"));
  CHECK_EQUAL(G1.GetSPM1D(pin11), (TM1D<StringM1D, StringM, const char*>("2", "2", "4", "4")));

  // The above code teste SetCache and Get methods
  // Test other methods of the UTL_PROPERTY_MUX_PM1D template
  UTL_PROPERTY_FLOAT_MUX_PM1D* prop = dynamic_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(
    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("p11")->GetProperty(G1_PR_MUX_FPM1D));
  utl_IPinML ipin11 = UTL_GetInternalPinML(pin11); 
  FloatM1D fm1d(2);
  BoolM1D  bm1d(2);

  // GetScalar
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  CHECK_EQUAL(false, prop->GetScalar(ipin11, fm1d));
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 4.4, 4.4)));

  // GetCache
  CHECK_EQUAL(2.2, prop->GetCache(1));

  // Set/GetCacheDirty
  prop->SetCacheDirty(ipin11);
  prop->GetCacheDirty(ipin11, bm1d);
  CHECK_EQUAL(true, bm1d);
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  prop->GetCacheDirty(ipin11, bm1d);
  CHECK_EQUAL(false, bm1d);
  prop->SetCacheDirty(1); 
  prop->GetCacheDirty(ipin11, bm1d);
  CHECK_EQUAL(true,  bm1d[0]);
  CHECK_EQUAL(false, bm1d[1]);

  // GetInitValue
  CHECK_EQUAL(0, prop->GetInitValue());
  
  // GetMuxPathsNum
  CHECK_EQUAL(2, prop->GetMuxPathsNum());
      
  // GetText
  CHECK_EQUAL("S1D[2] = 2.2,4.4, S1D[2] = 2.2,4.4", prop->GetText(ipin11));

  // InitializeCache
  prop->InitializeCache();
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(0, 0, 0, 0)));
  prop->GetCacheDirty(ipin11, bm1d);
  CHECK_EQUAL(true, bm1d);

  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  prop->InitializeCache(1);
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(0, 0, 4.4, 4.4)));

  // InitializeAllCache
  prop->InitializeAllCache(5);
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(5, 5, 5, 5)));
  prop->GetCacheDirty(ipin11, bm1d);
  CHECK_EQUAL(true, bm1d);

  // IsRedundant
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  CHECK_EQUAL(true,  prop->IsRedundant(0, 2.2));
  CHECK_EQUAL(false, prop->IsRedundant(0, 1.1));

  // Stored States  
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();

  // Global SS
  int sid = ssm->CreateStoredState(UTL_STORED_STATE_GLOBAL);
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  ssm->OpenStoredState(sid);
  prop->SetCache(1, 5.5); 
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(5.5, 5.5, 4.4, 4.4)));
  ssm->CloseStoredState();
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 4.4, 4.4)));
  ssm->ExecuteCacheUpdates(sid);
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(5.5, 5.5, 4.4, 4.4)));

  ssm->OpenStoredState(sid);
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 5.5))); 
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 5.5, 5.5)));
  ssm->CloseStoredState();
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(5.5, 5.5, 4.4, 4.4)));
  ssm->ExecuteCacheUpdates(sid);
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 5.5, 5.5)));

  // Only original SS
  sid = ssm->CreateStoredState(UTL_STORED_STATE_ORIGINAL);
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 4.4))); 
  ssm->OpenStoredState(sid);
  prop->SetCache(1, 5.5); 
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(5.5, 5.5, 4.4, 4.4)));
  ssm->CloseStoredState();
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 4.4, 4.4)));

  ssm->OpenStoredState(sid);
  prop->SetCache(ipin11, (TM1D<FloatM1D, FloatM, double>(1.1, 2.2, 3.3, 5.5))); 
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 5.5, 5.5)));
  ssm->CloseStoredState();
  prop->Get(ipin11, fm1d);
  CHECK_EQUAL(fm1d, (TM1D<FloatM1D, FloatM, double>(2.2, 2.2, 4.4, 4.4)));
}
