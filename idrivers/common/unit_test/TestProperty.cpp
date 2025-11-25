//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestProperty.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-06-08 jvf   SPR 112576 - created 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <mtplib/evx_arch_name.hxx>
#include <unit_test/LtxEutMacros.h>
#include "g1.h"

using namespace UTL; 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS    FloatS11,FloatS12,VtFloatS1;
FloatS1D  FloatS1D11(4),FloatS1D12(4),VtFloatS1D1(4);
FloatS2D  FloatS2D11(4,2),FloatS2D12(4,2);
FloatM    FloatM11,FloatM12;
FloatM1D  FloatM1D11(2),FloatM1D12(2);
FloatM2D  FloatM2D11(2,2),FloatM2D12(2,2);
StringS   StringS11, StringS12;
StringM   StringM11, StringM12;
StringS1D StringS1D11(4), StringS1D12(4);
StringS2D StringS2D11(4,2), StringS2D12(4,2);
//enum ENUM_M1D { ENUM_VOID, ENUM1, ENUM2, ENUM3, ENUM4, ENUM5, ENUM6, ENUM7, ENUM8 };
EnumS1D<ENUM_M1D> EnumS1D11(4), EnumS1D12(4);
BasicVar  BasicVarS11, BasicVarS12;
STRUCT_S  StructVt1;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PreSetup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PreSetup(void)
{
  // environment
  struct stat st;
  static char path[1028] = "";

  sprintf(path, "/vobs/idrivers/common/unit_test/%s/", evx_arch_name());
  setenv("UNISON_ADDON_DEV", path, 1);

  return true;
}

bool PostSetup(void)
{
  UTL_DRIVER_MANAGER *UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DRIVER	*pDriver = UTLDriverManager->GetDriver( "p13" );		//	does not support this test
  UTLDriverManager->UnloadDriver( pDriver );

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestPropertyLib.utso", "TestProperty.uno", PreSetup, PostSetup);

