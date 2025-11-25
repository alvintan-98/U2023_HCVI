// *****************************************************************************
// gx1_digital_defaults.cpp
// This is the physical driver defaults syntax of the GX1 digital.
// *****************************************************************************

#include "gx1_digital.h"


static UTL_PROPERTY_MANAGER* propMgr;

// *****************************************************************************
// Properties classes
class GX1_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
   	GX1_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,
						UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ
						| UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
	{
	}

	void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
	{
		UTL_DigitalDefaultsStruct& defaults = (UTL_DigitalDefaultsStruct&) value;

        propMgr->WriteProperty(DIGITAL_PR_VIL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VIH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VOL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VCL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VCH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VREF, pins, defaults.levels);
        //propMgr->WriteProperty(DIGITAL_PR_RLV, pins, defaults.rlv);
        propMgr->WriteProperty(DIGITAL_PR_IOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_IOL, pins, defaults.levels);

        propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, defaults.drvMode);
		// this is commented because this calls sets DrverMode to OFF
        //propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, defaults.loadMode);
        propMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, defaults.cmpMode);

        propMgr->WriteProperty(DIGITAL_PR_DRVSTATE, pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF));

		//WriteProperty would have reset drive/load modes to OFF, so setCache only
		((UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>*)propMgr->GetPropertyInstance(DIGITAL_PR_DCL_PATH))->SetCache(pins, defaults.connectStates);

	}
};


void GX1_DRIVER::InitializeDefaults()
{
	propMgr = GetPropertyManager();

	RegisterProperty(new GX1_DEFAULTS());
}

