// *****************************************************************************
// mp1_digital_defaults.cpp
// This is the physical driver defaults syntax of the MP1 digital.
// *****************************************************************************

#include <dev/UTLDigitalSupport.h>
#include "mp1_digital.h"
#include "dev/UnisonDriver.h"


static UTL_PROPERTY_MANAGER* propMgr;
using namespace UTL;
// *****************************************************************************
// Properties classes
class MP1_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
  MP1_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE
      | UTL_PROPERTY_WITHOUT_READ
      | UTL_PROPERTY_WITHOUT_CACHE
      | UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
  {
  }

  void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
  {
    UTL_DigitalDefaultsStruct& defaults = (UTL_DigitalDefaultsStruct&) value;

    propMgr->WriteProperty(DIGITAL_PR_VIL, pins, defaults.levels);
    propMgr->WriteProperty(DIGITAL_PR_VIH, pins, defaults.levels);
    propMgr->WriteProperty(DIGITAL_PR_VOH, pins, defaults.levels);
    propMgr->WriteProperty(DIGITAL_PR_VREF, pins, defaults.levels);

    propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, defaults.loadMode);
    propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, defaults.drvMode);
    propMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, defaults.cmpMode);

    propMgr->WriteProperty(DIGITAL_PR_DIFFMODE, pins, DigitalDiffModeM1D(pins.GetNumPins(), DIGITAL_DIFF_NONE));
    propMgr->WriteProperty(DIGITAL_PR_DRVSTATE, pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF));

    propMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, defaults.connectStates);
  }
};


void MP1_DRIVER::InitializeDefaults()
{
  propMgr = GetPropertyManager();

  RegisterProperty(new MP1_DEFAULTS());
}
