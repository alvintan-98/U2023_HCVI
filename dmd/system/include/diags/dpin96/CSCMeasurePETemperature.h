//
//******************************************************************************
//
//    CSCMeasurePETemperature.h
//	Measures channel 6/7 Venus temperature sensor for vernier correction
//------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2006
//
//------------------------------------------------------------------------------


#if !defined( __CSC_MEASURE_PE_TEMPERATURE_H__ )
#define __CSC_MEASURE_PE_TEMPERATURE_H__

// #include "dcTaskBase.h"
#include "temp_datalog2.h"
#include "CSCDynamicFormatLogic.h"

namespace CSC {
	namespace Diag {

		class CSCMeasurePETemperature  : public CSCDynamicFormatLogic{
			public:
				CSCMeasurePETemperature();
				~CSCMeasurePETemperature();
				teDiagResult Test();
			private:
				teDiagResult readVenusSensors();
				int runTask();
				void registerTask();
		};
	} // name space Diag
} // namespace CSC

#endif // __CSC_MEASURE_PE_TEMPERATURE_H__
