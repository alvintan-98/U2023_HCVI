#include "EVO_Msd.hxx"

void EVm_Context::SaveDigitalStates()
{
	EVO_MSD* msdObject = (EVO_MSD*) MSDObject;
	if (msdObject)
		msdObject->SaveDigitalStates();
}

