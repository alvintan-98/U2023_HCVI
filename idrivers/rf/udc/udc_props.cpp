/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "udc_props.h" // First include to assure can compile standalone.
#include "udc_driver.h" 
#include "UTLSerMapIterSupport.h" 

using namespace UTL;
using namespace LTXC;
using namespace mmWave_UpDownConverter;

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_RFUpDown_PR_PREPARE::Write(const int& value)
{
	// Get setup from the system setupManager.
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_RF_SETUP *curSetup(setupMgr->GetSetupToResolve());
    if (!curSetup || (!curSetup->IsHWTypeValid(UDC_DRIVER::GetHardwareType())))
        return; // Invalid setup or setup does not have UDC channels, skip any further processing.

	UTL_RF_SETUP_PIN *pin= curSetup->FirstPin();
	std::cout<<" UDC_DoPrepare Got Here: val"<<value
			 <<" curSetupName="<<curSetup->GetSetupName()
			 <<" First OverlayPin="<<pin->GetOverlayPins()
			 <<" / BaseRFPin="<<pin->GetPins()
			 <<std::endl;

	// The RFBase does the Digitizer / Generator-AWG assignment.

	// UDC Prepare, do what is needed here.   UDC cannot depend on the Digitizer / Gen-Awg assignment 
	//  because we do not know what order the drivers will process the prepare.
}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_RFUpDown_PR_SETUP::Write(const StringS& value)
{
	// Get setup from the system setupManager.
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_RF_SETUP *curSetup(setupMgr->GetSetupToResolve());
    if (!curSetup || (!curSetup->IsHWTypeValid(UDC_DRIVER::GetHardwareType())))
        return; // Invalid setup or setup does not have UDC channels, skip any further processing.

	UTL_RF_SETUP_PIN *pin= curSetup->FirstPin();
	std::cout<<" UDC_DoSetup Got Here: name="<<value
			 <<" curSetupName="<<curSetup->GetSetupName()
			 <<" First OverlayPin="<<pin->GetOverlayPins()
			 <<" / BaseRFPin="<<pin->GetPins()
			 <<std::endl;

	// UDC Setup, do what is needed here.   Cannot depend on BaseRF being setup at this point
	//  because we do not know what order the drivers will process the prepare.
}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFUpDown_PR_SOURCE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	return false;
}

void UTL_RFUpDown_PR_SOURCE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_SOURCE, true) before executing this API.
	const PinML &srcPins(setupMgr->GetCurrentPin(RF_SETUP_SOURCE)); // Get the Base SourceRFPins.
	rfPM->WriteProperty(GetID(), srcPins, value); // and pass on the value.

}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFUpDown_PR_USER_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	return false;
}

void UTL_RFUpDown_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_MEASURE, true) before executing this API.
	const PinML &measRfPins(setupMgr->GetCurrentPin(RF_SETUP_MEASURE)); // Get the BaseRFPins.
	rfPM->WriteProperty(GetID(), measRfPins, value); // and pass on the value.


}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFUpDown_PR_DIG_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	return false;
}

void UTL_RFUpDown_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_MEASURE, true) before executing this API.
	const PinML &measRfPins(setupMgr->GetCurrentPin(RF_SETUP_MEASURE)); // Get the BaseRFPins.
	rfPM->WriteProperty(GetID(), measRfPins, value); // and pass on the value.



}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_RFUpDown_PR_MEASURE_START::Write(utl_IPinML const &pins, int const &value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_MEASURE, true) before executing this API.
	const PinML &measRfPins(setupMgr->GetCurrentPin(RF_SETUP_MEASURE)); // Get the BaseRFPins.
	rfPM->WriteProperty(GetID(), measRfPins, value); // and pass on the value.


}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_RFUpDown_PR_TIME_DOMAIN_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_MEASURE, true) before executing this API.
	const PinML &measRfPins(setupMgr->GetCurrentPin(RF_SETUP_MEASURE)); // Get the BaseRFPins.
	rfPM->WriteProperty(GetID(), measRfPins, value); // and pass on the value.


}

//----------------------------------------------------------------------------------------------------------------------------------
void UTL_RFUpDown_PR_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value)
{
	UTL_RF_SETUP_MANAGER *setupMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
	UTL_PROPERTY_MANAGER *rfPM(UDC_DRIVER::GetRFPropManager());

	// RF Api calls RFSetup->SelectPin(userPins, RF_SETUP_MEASURE, true) before executing this API.
	const PinML &measRfPins(setupMgr->GetCurrentPin(RF_SETUP_MEASURE)); // Get the BaseRFPins.
	rfPM->ReadProperty(GetID(), measRfPins, value, UTL_VOID); // and pass on the value.


}

//----------------------------------------------------------------------------------------------------------------------------------
