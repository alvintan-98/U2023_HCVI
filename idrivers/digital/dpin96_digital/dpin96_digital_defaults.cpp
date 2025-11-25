// ***************************************************************************** 
// dpin96_digital_defaults.cpp
// This is the physical driver defaults syntax of the DPIN96 digital. 
// ***************************************************************************** 
#ifndef DIGITAL_DPIN96_DRIVER_DEFAULTS_H
#define DIGITAL_DPIN96_DRIVER_DEFAULTS_H

#include "UTLDMDHelpers.h" 
#include "dpin96_digital.h"


static UTL_PROPERTY_MANAGER* propMgr;

// ***************************************************************************** 
// Properties classes
class DPIN96_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
        DPIN96_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,        
                                                      UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ |
                                                                                UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
        {
        }

	void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
	{
		UTL_DigitalDefaultsStruct& defaults = (UTL_DigitalDefaultsStruct&) value; 

        propMgr->WriteProperty(DIGITAL_PR_VIL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VIH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VIHVIL));
        
        propMgr->WriteProperty(DIGITAL_PR_VOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VOL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VCL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VCH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_VREF, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_RLV, pins, defaults.rlv);
        //propMgr->WriteProperty(DIGITAL_PR_IOH, pins, defaults.levels);
        //propMgr->WriteProperty(DIGITAL_PR_IOL, pins, defaults.levels);

        propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, defaults.drvMode);
        propMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, defaults.cmpMode);
        propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, defaults.loadMode);

        propMgr->WriteProperty(DIGITAL_PR_DRVSTATE, pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF));
        
		//WriteProperty would have reset drive/load modes to OFF, so setCache only 
		((UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>*)propMgr->GetPropertyInstance(DIGITAL_PR_DCL_PATH))->SetCache(pins, defaults.connectStates);

	}
};

class DPIN96_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
{
public:
        DPIN96_PR_CLEAR_INSTRUMENT_PTR() : UTL_PROPERTY_INT_PINML(
		DIGITAL_PR_CLEAR_INSTRUMENT_PTR,
		UTL_PROPERTY_DESCRIPTION(
			UTL_PROPERTY_WITHOUT_VALIDATE |
			UTL_PROPERTY_WITHOUT_READ |
			UTL_PROPERTY_WITHOUT_CACHE |
			UTL_PROPERTY_WITHOUT_GLOBAL_SS))
        {
        }
	void Write (const utl_IPinML& pins, const int& value)
  	{
		DPIN96_DRIVER::ClearInstrumentPtr();
	}
};

void DPIN96_DRIVER::InitializeDefaults()
{
	propMgr = GetPropertyManager();

	RegisterProperty(new DPIN96_DEFAULTS());
	RegisterProperty(new DPIN96_PR_CLEAR_INSTRUMENT_PTR());
}


#endif
