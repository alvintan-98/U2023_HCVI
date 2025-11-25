//This is source file for virtual test digital drivers

#include "UnisonDriver.h"
#include "vt_digital_drivers.h"
#include "target_name.h"

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;
}

VIRTUAL_TEST_DIGITAL_DRIVER * VIRTUAL_TEST_DIGITAL_DRIVER::Instance = NULL;


// VIRTUAL_TEST_DIGITAL_DRIVER class
// driver name is the unique driver directory name
VIRTUAL_TEST_DIGITAL_DRIVER::VIRTUAL_TEST_DIGITAL_DRIVER() : UTL_DRIVER("vt", "digital", BUILD_ID, UTL_DRIVER_TYPE_VIRTUAL_TEST)
{
  Instance = this;
}

void VIRTUAL_TEST_DIGITAL_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  maxChannels = 0;
  
  // Register properties here.
  InitializeVtProperties();
}

void VIRTUAL_TEST_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  //Unload VT drivers in case they have not been able to establish connection with TSSI tools
  OkayToUnload = false;
}

void VIRTUAL_TEST_DIGITAL_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    //start Verilog simulator
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    //stop Verilog simulator
    break;
  default:
    break;
  }
}

void VIRTUAL_TEST_DIGITAL_DRIVER::ReceiveMessage(const UTL_DRIVER_MESSAGE *message)
{
  //receive the calls from TestTool and cache VT settings(Verilog simulator enable/disable and other possible settings) for later use
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_vt_driver_instance()
{
  if (VIRTUAL_TEST_DIGITAL_DRIVER::GetInstance() == NULL) {
    new VIRTUAL_TEST_DIGITAL_DRIVER();
    propMgr = VIRTUAL_TEST_DIGITAL_DRIVER::GetInstance()->GetPropertyManager();
  }
  return VIRTUAL_TEST_DIGITAL_DRIVER::GetInstance();
}

// *****************************************************************************
// Properties classes
// *****************************************************************************

// VT VIH Property
class VT_DIGITAL_VIH : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
        VT_DIGITAL_VIH(int maxChannels, double init = 0.0) :
            UTL_PROPERTY_FLOAT_PM1D( DIGITAL_PR_VIH, UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE ), maxChannels, init)
        {
        }
        
        void Write(const utl_IPinML& pins, const FloatM1D& value);
};

void VT_DIGITAL_VIH::Write(const utl_IPinML& pins, const FloatM1D& value)
{
//here should be the call of models controling API's through the library provided by TSSI 
}

// VT VIL Property
class VT_DIGITAL_VIL : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
        VT_DIGITAL_VIL(int maxChannels, double init = 0.0) :
            UTL_PROPERTY_FLOAT_PM1D( DIGITAL_PR_VIL, UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE ), maxChannels, init)
        {
        }
        
        void Write(const utl_IPinML& pins, const FloatM1D& value);
};

void VT_DIGITAL_VIL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
//here should be the call of models controling API's through the library provided by TSSI 
}

void VIRTUAL_TEST_DIGITAL_DRIVER::InitializeVtProperties()
{
    RegisterProperty (new VT_DIGITAL_VIH (maxChannels));
    RegisterProperty (new VT_DIGITAL_VIL (maxChannels));
}
