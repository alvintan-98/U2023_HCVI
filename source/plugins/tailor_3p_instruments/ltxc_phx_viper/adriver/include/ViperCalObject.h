#pragma once

#include "Unison.h"
#include "dev/UTLRFCalObject.h"

enum VIPER_CAL_FACTOR
{
	VIPER_COEFFICIENT_SRC_RF,
	VIPER_COEFFICIENT_SRC_IQ_IMBALANCE,
	VIPER_COEFFICIENT_SRC_DC_OFFSET,
	VIPER_COEFFICIENT_MSR_RF,
	VIPER_COEFFICIENT_MSR_IF,
	VIPER_COEFFICIENT_NUM
};


class VIPER_CAL_OBJECT : public UTL_CAL_OBJECT
{
	public:
		VIPER_CAL_OBJECT();
		~VIPER_CAL_OBJECT();

		BoolS SetupCalObject(RFCalibrationScopeS scope, PinML ports = UTL_VOID, BoolS use_service_fff = false, BoolS use_default_fff = false);
		RFCalPortFreqList* GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED, RFPortListRestrictionS FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP, 
																	 fffMap(*myFuncPtr)(fffMap myFFFMaps) = NULL);

	private:
		void createFFFMaps(BoolS use_service_fff, BoolS use_default_fff);
		bool AddToMap(int port, double frequency, int mode, int port2 = 0);
		void Debug(const char* format, ...);

		bool _debug;
		bool _debug_file;
};

