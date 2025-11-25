#ifndef _UTL_COSMOS_EXCEPTIONS_H
#define _UTL_COSMOS_EXCEPTIONS_H
// This file contains helpers to convert Cosmos exceptions to UTL errors
#include "UTLErrorHandler.hxx" // UTL error handling; caller's Makefile CPPINCS must contain -I/vobs/src/include
#include "include/thread_exception.hxx" // for LTXC::Exception::ResetExecution

// This macro should be used by all UTL idrivers for Phoenix to
// handle exceptions thrown by called lc-comp Cosmos or Core methods.
// It reports the exceptions to UTL_ReportError.
// It takes a variable number of arguments as input.
// The argument list and type depend on
// the signature of the overloaded functions UTL_ReportError
// in /vobs/src/include/UTLErrorhandler.hxx
//
// UTL_COSMOS_HANDLE_EXCEPTIONS() acceptable variable number of arguments are:
//   SITE, BasicVar const&
//   SITE, UTL_ErrorValueList const&
//   PinML&, SITE, BasicVar const&
//   PinML&, SITE, char const*, BasicVar const&
//   PinML&, SITE, char const*, BasicVar const&, char const*, BasicVar const&
//   PinML&, SITE, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//   PinML&, SITE, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//   PinML&, SITE, UTL_ErrorValueList const&
//   utl_PinSRec&, BasicVar const&
//   utl_PinSRec&, char const*, BasicVar const&, char const*, BasicVar const&
//   utl_PinSRec&, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//   utl_PinSRec&, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//   utl_PinSRec&, UTL_ErrorValueList const&
//   int, BasicVar const&
//   int, UTL_ErrorValueList const&
//   int, char const*, BasicVar const&, char const*, BasicVar const&
//   int, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//   int, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&, char const*, BasicVar const&
//
// example1: no pin, no site info
//   try {
//   }
//   UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
//
// example2: PinML, SITE, 1 to 4 values
//   UTL_PROPERTY_MANAGER *propMgr = driverInstance->GetPropertyManager();
//   // use SignalID per pingroup for broadcasting
//   try {
//     // no sites, 1 value
//   }
//   UTL_COSMOS_HANDLE_EXCEPTIONS(
//     *propMgr->GetCurrentPins(), NO_SITES,
//     propMgr->GetPropertyName(CBIT_PR_OPEN_CLOSE), value)
//
//   try {
//     // no sites, 3 values
//   }
//   UTL_COSMOS_HANDLE_EXCEPTIONS(
//     *propMgr->GetCurrentPins(), NO_SITES,
//     propMgr->GetPropertyName(VI_PR_CONNECT_PATH),   val.Path,
//     propMgr->GetPropertyName(VI_PR_HSCONNECT_MODE), val.HSMode,
//     propMgr->GetPropertyName(VI_PR_LSCONNECT_MODE), val.LSMode)
//
// example3: utl_PinSRec, 1 to 4 values
//   UTL_PROPERTY_MANAGER *propMgr = driverInstance->GetPropertyManager();
//   // use SignalID per pin per site as we do not broadcast
//   {
//     UTL_PHXSites sites; //phx active sites will be restored in ~UTL_PHXSites
//     // loop through active sites and set PHX HW sites
//     for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//       // iterate pins for a site
//       for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
//         try {
//           // 1 bool value
//         }
//         UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, BoolS(*valueItr))
//
//         try {
//           // 3 enum values
//         }
//         UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr,
//           propMgr->GetPropertyName(VI_PR_CONNECT_PATH),   VIConnectPathS(*pathItr),
//           propMgr->GetPropertyName(VI_PR_HSCONNECT_MODE), VIConnectModeS(*modehsItr),
//           propMgr->GetPropertyName(VI_PR_LSCONNECT_MODE), VIConnectModeS(*modelsItr))
//       }
//   } // active sites restored in ~UTL_PHXSites
//
// example4: int hwtype, 1 to 4 values
//   try {
//     // no value (use version with 1 value)
//   }
//   UTL_COSMOS_HANDLE_EXCEPTIONS(CBIT_DIBU_DRIVER::GetHardwareType(), UTL_VOID)
//
//   try {
//     // 2 float values
//   }
//   UTL_COSMOS_HANDLE_EXCEPTIONS(
//     MY_PHYSICAL_DRIVER::GetHardwareType(),
//     "float value1", FloatS(value1),
//     "float value2", FloatS(value2))

#define UTL_COSMOS_HANDLE_EXCEPTIONS(...)\
  catch (LTXC::Exception::ResetExecution &exc) {\
    throw; \
  }\
  catch (LTXC::Cosmos::AbortException const &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::DpsAlarmException const &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::SysMonitorAlarmException const &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::OutOfBounds const &exc) {\
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::OutOfMemory const &exc) {\
    UTL_ReportError(UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::ValueSyntax const &exc) {\
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (LTXC::Cosmos::BaseException const &exc) {\
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (std::exception const &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }\
  catch (...) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    "unknown Cosmos exception", /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    /*return*/; /* bail out at first error */\
  }
#endif
