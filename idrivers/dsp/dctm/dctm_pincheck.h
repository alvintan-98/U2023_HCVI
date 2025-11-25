//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_pincheck.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceManager.h"
#include "dctm_driver.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INLINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline int CONVERT_INSTANCE(int &instance, const UTL::StringS &strResourceName)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return instance; // no tester type found (when no user_config)

	LTXC::Core::ResourceManager &tbusRMgr(LTXC::Core::ResourceManager::Reference());
	UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());

	if (!testerType.compare("PHX"))
	{
#if 0
			int origInstance = instance;
#endif

		int hwRsrcNum(tbusRMgr.getResourceId((const char*)strResourceName).getMask().first());
		if (hwRsrcNum >= 0)
			instance = tbusRMgr.getResourceItem(hwRsrcNum).getInstrRelativeId();

#if 0
			printf( "\t  #### CONVERT_INSTANCE : Resource %-20s :: origInst %4d ==> %4d\n", 
					((std::string)(strResourceName)).c_str(), origInstance, instance );
#endif
	}

	return instance;
}

inline int CONVERT_INSTANCE(const utl_PinSRec &spin)
{
	int instance = spin.GetInstance();
#if 0
	return CONVERT_INSTANCE(instance, spin.GetResourceName());
#else
	int hwType	 	 = spin.GetHardwareType();
	int origInstance = instance;
	int	sourceNum 	= 10;							//	sources per channel
	int	measureNum 	= 10;							//	measures per channel
	if ( DCTMDRV->HWTypeDCTM == hwType )
	{
		return instance;							//	already the final value
	}
	else if ( DCTMDRV->HWTypeDCTMACMTX == hwType )			//	only AC Msr has Alt-B connection
	{
		sourceNum 	= 10;							//	sources per channel
		measureNum 	= 12;							//	measures per channel
	}
	else if ( DCTMDRV->HWTypeDCTMDCMTX == hwType )
	{
		sourceNum 	= 10;							//	sources per channel
		measureNum 	= 10;							//	measures per channel
	}
	int channelNum 	= sourceNum + measureNum;

	int	groupNum	= instance / channelNum;		//	which channel basically
	int	chanResNum	= instance % channelNum;		//	which resource of that channel
				 
	if ( chanResNum < sourceNum ) 					//	this is a source type
	{
		instance = chanResNum % 2;					//	HF or LF results
	}
	else											//	this is a measure type
	{
		instance = 2 + (chanResNum - sourceNum) % 2;//	MH or ML results
	}
	instance += groupNum * 4;						//	four per channel - HF, LF, MH and ML

#if 0
	printf( "\t  #### CONVERT_INSTANCE( %10s ) hwType %3d : origInstance %4d ==> %4d\n", ((std::string)(spin.GetPinName())).c_str(), hwType, origInstance, instance );
#endif

	return instance;
#endif
}


