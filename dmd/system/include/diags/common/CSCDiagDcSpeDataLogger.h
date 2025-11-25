#if !defined(_CSCDIAGDCSPEDATALOGGER_H_)
#define _CSCDIAGDCSPEDATALOGGER_H_ 

#include <string>

#include "dcInterfaceDef.h"

namespace CSC {
    namespace Diag {
	    extern void dataLoggerSetTaskBase ( void* dcInterface ) ;
	    extern void LogMessage ( std::stringstream& logStream, int logLevel = keDCLOG_ALL, int flags = 0 );
	    extern void LogMessage ( const char* msg, int logLevel = keDCLOG_ALL, int flags = 0 );
	    extern teDcState reportMeasurementResultToSpeCtrler ( bool testPassed );
	    extern void traceMessage ( const char* msg, int traceLevel, int flags = 0);
	    extern void traceMessage(std::stringstream& sStream, int traceLevel, int flags = 0);
	    extern bool getDiagParameter(const std::string& parameterName, std::string& paramValue);
    }
}


#endif   // _CSCDIAGDCSPEDATALOGGER_H_
