#ifndef UTL_DMD_HELPERS_H
#define UTL_DMD_HELPERS_H
// This file contains helpers to convert DMD info to UTL info

#include <UnisonDriver.h> // include this instead of dev/UTLDriver.h for simplicity
#include <UTLDriverSupport.h>
#include "user/PinVars.h"
#include "core/testerbus/resource/ResourceManager.h"
#include "dev/PinSupport.h"
#include "CInstrumentType.h" // include here for simplicity
#include <cosmlib/bitmask/BitMask.h>
#include "CException.h"
#include <set>
#include "CSCRM_ResourceInfo.h"
#include "CSCGenericException.h"
#include "CSCAPGScramTopoOutMuxBase.h"
#include <vector>
#include "CscDmdApi.h"
#include "CInstrumentException.h"
#include "CErrorException.h"
#include <map>
#include "UTLDMDGlobals.h" // include here for simplicity
#include "UTLDMDSites.h" // include here for simplicity
#include "CSCInstrumentTypes.h"
#include <string>
#include "CSCBasicTypes.h"
#include "thread_exception.hxx"


// This macro should be used by all UTL idrivers for Diamond to
// handle exceptions thrown by called DMD services methods.
// It reports the exceptions to UTL_ReportError.
// inspired from $DMD/src/testexecutive/dmd_main.cpp
// It takes a variable number of arguments as input.
// The argument list and type depend on
// the signature of the overloaded functions UTL_ReportError
// in /vobs/src/include/UTLErrorhandler.hxx
//
// UTL_DMD_HANDLE_EXCEPTIONS() acceptable variable number of arguments are:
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
//   UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
//
// example2: PinML, SITE, 1 to 4 values
//   UTL_PROPERTY_MANAGER *propMgr = driverInstance->GetPropertyManager();
//   // use SignalID per pingroup for broadcasting
//   try {
//     // no sites, 1 value
//   }
//   UTL_DMD_HANDLE_EXCEPTIONS(
//     *propMgr->GetCurrentPins(), NO_SITES,
//     propMgr->GetPropertyName(CBIT_PR_OPEN_CLOSE), value)
//
//   try {
//     // no sites, 3 values
//   }
//   UTL_DMD_HANDLE_EXCEPTIONS(
//     *propMgr->GetCurrentPins(), NO_SITES,
//     propMgr->GetPropertyName(VI_PR_CONNECT_PATH),   val.Path,
//     propMgr->GetPropertyName(VI_PR_HSCONNECT_MODE), val.HSMode,
//     propMgr->GetPropertyName(VI_PR_LSCONNECT_MODE), val.LSMode)
//
// example3: utl_PinSRec, 1 to 4 values
//   UTL_PROPERTY_MANAGER *propMgr = driverInstance->GetPropertyManager();
//   // use SignalID per pin per site as we do not broadcast
//   {
//     UTL_DMDSites sites; //dmd active sites will be restored in ~UTL_DMDSites
//     // loop through active sites and set DMD HW sites
//     for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//       // iterate pins for a site
//       for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
//         try {
//           // 1 bool value
//         }
//         UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, BoolS(*valueItr))
//
//         try {
//           // 3 enum values
//         }
//         UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
//           propMgr->GetPropertyName(VI_PR_CONNECT_PATH),   VIConnectPathS(*pathItr),
//           propMgr->GetPropertyName(VI_PR_HSCONNECT_MODE), VIConnectModeS(*modehsItr),
//           propMgr->GetPropertyName(VI_PR_LSCONNECT_MODE), VIConnectModeS(*modelsItr))
//       }
//   } // active sites restored in ~UTL_DMDSites
//
// example4: int hwtype, 1 to 4 values
//   try {
//     // no value (use version with 1 value)
//   }
//   UTL_DMD_HANDLE_EXCEPTIONS(CBIT_DIBU_DRIVER::GetHardwareType(), UTL_VOID)
//
//   try {
//     // 2 float values
//   }
//   UTL_DMD_HANDLE_EXCEPTIONS(
//     MY_DMD_PHYSICAL_DRIVER::GetHardwareType(),
//     "float value1", FloatS(value1),
//     "float value2", FloatS(value2))

#define UTL_DMD_HANDLE_EXCEPTIONS(...)\
  catch (CSCFatalException &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.getMessage().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    return; /* bail out at first error */\
  }\
  catch (CSCErrorException &exc) {\
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, /* error code */\
                    exc.getMessage().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    return; /* bail out at first error */\
  }\
  catch (CSCException &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.getMessage().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    return; /* bail out at first error */\
  }\
  catch (LTXC::Exception::ResetExecution &exc) {\
    throw; \
  }\
  catch (std::exception &exc) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc.what(),               /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    return; /* bail out at first error */\
  }\
  catch (...) {\
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    "unknown DMD exception",  /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
    return; /* bail out at first error */\
  }

namespace LTXC {
	namespace DMD_COSMOS_REDIRECT {
		COSMOS_DEFINE_EXCEPTION(DmdExcp, Cosmos::BaseException)
		COSMOS_DEFINE_EXCEPTION(Fatal, DmdExcp)
		COSMOS_DEFINE_EXCEPTION(Error, DmdExcp)
		COSMOS_DEFINE_EXCEPTION(Genrc, DmdExcp)
		COSMOS_DEFINE_EXCEPTION(Reset, DmdExcp)
	}
}


#define UTL_REDIRECT_DMD_TO_COSMOS_EXCEPTIONS()\
  catch (CSCFatalException &exc) {\
    COSMOS_THROW(LTXC::DMD_COSMOS_REDIRECT::Fatal, /* Fatal Transfer type */\
				 exc.getMessage(), "");      /* message */\
  }\
  catch (CSCErrorException &exc) {\
    COSMOS_THROW(LTXC::DMD_COSMOS_REDIRECT::Error, /* Error Transfer type */\
				 exc.getMessage(), "");      /* message */\
  }\
  catch (CSCException &exc) {\
    COSMOS_THROW(LTXC::DMD_COSMOS_REDIRECT::Genrc, /* Generic Transfer type */\
				 exc.getMessage(), "");      /* message */\
  }\
  catch (LTXC::Exception::ResetExecution &exc) {\
    COSMOS_THROW(LTXC::DMD_COSMOS_REDIRECT::Reset, /* Reset Transfer type */\
				 "Reset detected", "");      /* message */\
  }


#define UTL_MAP_DMD_COSMOS_REDIRECTED_EXCEPTIONS(exc, ...)\
  { if (dynamic_cast<LTXC::DMD_COSMOS_REDIRECT::Fatal*>(exc)) { \
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc->getErrorData().getSummary().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
  }\
  else if (dynamic_cast<LTXC::DMD_COSMOS_REDIRECT::Error*>(exc)) { \
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, /* error code */\
                    exc->getErrorData().getSummary().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
  }\
  else if (dynamic_cast<LTXC::DMD_COSMOS_REDIRECT::Genrc*>(exc)) { \
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
                    exc->getErrorData().getSummary().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */\
  } \
  else if (dynamic_cast<LTXC::DMD_COSMOS_REDIRECT::Reset*>(exc)) { \
    throw LTXC::Exception::ResetExecution(); \
  } \
  else { \
    UTL_ReportError(UTL_ERR_INTERNAL,         /* error code */\
		            exc->getErrorData().getSummary().c_str(), /* message */\
                    __VA_ARGS__,              /* variable num of args */\
                    __FILE__, __LINE__);      /* file name , line number */ \
  } return; /* bail out at first error */ }


// hook functor to return UTL name of DMD boards
class UTL_DMDGetBoardNameBase
{
public:
  virtual char const *const operator()(unsigned short const PNnumber) const = 0;
};

class UTL_DMDGetBoardName : public UTL_DMDGetBoardNameBase
{
public:
  UTL_DMDGetBoardName(char const *const boardName) : boardName(boardName) {}
  char const *const operator()(unsigned short const PNnumber) const { return boardName; }

private:
  char const *const boardName;
};

// fill in UTL board info from DMD instrument info (see .cpp for details)
void UTL_DMDGetBoardIDs(csc::teInstrumentType boardType, UTL_DMDGetBoardNameBase const &getBoardName, UTL_DRIVER::UTL_BOARD_ENTRY_LIST &boards);

// retrieve boardInfo from eeprom and store in THConfig
void UTL_DMDGetBoardInfo();

// get DMD instrument type reference by DMD Instrument type
CSCInstrumentType *UTL_DMDGetInstrumentType(csc::teInstrumentType type);
// get DMD instrument type reference by DMD SignalID
CSCInstrumentType *UTL_DMDGetInstrumentType(csc::SignalID sigref);

// get DMD signalID associated to utl_IPinML
csc::SignalID UTL_DMDGetSignalID(utl_IPinML const &pins, int hwType);
// get DMD signalID associated to utl_PinSRec available in a UTL pin iteration
csc::SignalID UTL_DMDGetSignalID(utl_PinSRec const &pin);

// set UTL filtered pins
void UTL_DMDSetFilteredPins(utl_IPinML const &pins);
// remove last filtered pins (in stack)
void UTL_DMDUnfilterPins(bool unsetAll= true);

class UTL_DMDHelpers
{
public:
  static UTL_DMDHelpers *Instance();

  virtual ~UTL_DMDHelpers();

  void AddPgidToSignalIDMap(int Pgid, int hwType, csc::SignalID sigID);
  void ClearPgidToSigMap() ;
  void ClearInstrNameToTypeMap() { m_instrumentNameToType.clear(); }
  typedef std::map<std::string, csc::teInstrumentType> InstrTypeByNameMap;
  InstrTypeByNameMap const &GetInstrNameToTypeMap();
  csc::SignalID GetSignalIDbyPgid(int Pgid, int hwType);
  void printPgidToSigID(std::ostream &stream);

  // Isolation of CSCInstrumentManager interface.
  void unload();
  void startOfTest();
  void endOfTest();
  void loadResource();

  static const unsigned short DMDModuleToCrateDelta;
  static const unsigned short DMDSlotToSlotDelta;
  static const unsigned short DMDSlotsPerTesthead;

private:
  UTL_DMDHelpers(); // singleton: constructor is private
  UTL_DMDHelpers(UTL_DMDHelpers const &); // disallow copy constructor
  UTL_DMDHelpers &operator=(UTL_DMDHelpers const &); // disallow assignment operator

  class HWToSig {
  private:
    typedef std::map<int, csc::SignalID> SignalIDByHwTypeMap;

  public: 
    void add(int hwType, csc::SignalID sigID) {
      m_hwToSigMap.insert(std::make_pair(hwType, sigID));
    }
    csc::SignalID get(int hwType) const {
      SignalIDByHwTypeMap::const_iterator str(m_hwToSigMap.find(hwType));
      return (str == m_hwToSigMap.end()) ? 0 : str->second;
    }
    void clear() { m_hwToSigMap.clear(); }
    void print(std::ostream &stream) const {
      stream << "SignalID" << std::endl;
      for (SignalIDByHwTypeMap::const_iterator str(m_hwToSigMap.begin()), sEnd(m_hwToSigMap.end()); str != sEnd; ++str)
        stream << /*str->first <<": " <<*/ str->second << std::endl;
    }

  private:
    SignalIDByHwTypeMap m_hwToSigMap;
  };

  typedef std::map<int, HWToSig *> SignalIDByPgidMap;
  SignalIDByPgidMap m_PgidToSigID;
  InstrTypeByNameMap m_instrumentNameToType;
};

/// This object handles the serialization of parallel and serial pins and sites for Diamond instruments.
/** See the UTL_SERIALIZER documentation for details on the usage. */
class UTL_SERIALIZER_DMD_ITER: public UTL_SERIALIZER_ITER
{
    /// Optional instrument for improving the site enable/disable performance.
    CSCInstrumentType *Instrument;
    
    /// Indicates if the sites should be restored at the end of the life of the pin/site sub-iterator.
    bool RestoreSites;

public:
	/// Constructor
	/** The optional "instrument" argument could be used to scope the HW site
    	enable/disable messages down to the boards of the given instrument.
        The optional restore_sites argument indicates whether to resore the
        active sites or not at the end of the pin/site iteration or the end of
        the life of the serializer iterator object. That can improve the 
        performance in case another pin/site iteration needs
        to be done back-to-back. */
    UTL_SERIALIZER_DMD_ITER (UTL_SERIALIZER_BASE& serializer, 
    	CSCInstrumentType *instrument = NULL, bool restore_sites = true):
    	UTL_SERIALIZER_ITER (serializer), Instrument (instrument),
        RestoreSites (restore_sites) {}
         
    /// Starts the iterator.
    void Begin(); 

    /// Starts the iterator. Allows to select which groups to iterate and to disable the cache update.
    void Begin(UTL_SERIALIZER_ITER::MODE mode, bool update_cache = true) 
    {UTL_SERIALIZER_ITER::Begin(mode, update_cache);}

    /// Returns a Diamond signal ID.
    csc::SignalID GetSignalID(int hardware_type) const
	{
		return (CurrentMode == PARALLEL_GROUPS) ?
			UTL_DMDGetSignalID(CurrentIterator->GetIPinML(), hardware_type):
   			UTL_DMDGetSignalID(CurrentIterator->GetPinSRec());
	}

    /// Allows to disable the cache update.
    void CacheUpdate(bool update);
};

/// This is a Diamond serializer iterator for pin and site iteration.
/** It's used by the UTL_SERIALIZER_DMD_ITER object. 
    It goes through the original pins and skips those that are not part of the
    list for serialization by pin and site. It's done this way as opposed to
    iterating the latter list because the user data is tied positionally to
    the original pin list. */ 
class UTL_SERIALIZER_DMD_PIN_SITE_ITER: public UTL_SERIALIZER_PIN_SITE_ITER_BASE
{
	/// Pin iterator
	utl_IPinMLIter PinIterator;

    /// Sites object
    UTL_DMDSites Sites;

	/// Current site
    UTL::SITE Site;
    
    /// Obtains a valid instance for access to the property cache. 
    int GetInstance()
    {return (*PinIterator).GetInstance();}

    /// Obtains the current pin_index for access to non-scalar RTVs.
    int GetPinIndex()
    {return (*PinIterator).GetPinIndex();}

    /// Obtains the current site for access to non-scalar RTVs. 
    UTL::SITE GetSite()
    {return Site;}

    /// Skip any parallel pins and advance the iterator as many times as necessary:
    void SkipParallelPins()
    {
        while (!PinIterator.End() && 
        	   !(Serializer.GetPinsToSerialize() >= 
        		 Serializer.GetPins()[(*PinIterator).GetPinIndex()]))
    	    ++PinIterator;
    }

public:
    
	/// Constructor
	/** The optional "instrument" argument could be used to scope the HW site
    	enable/disable messages down to the boards of the given instrument.
        The optional restore_sites argument indicates whether to resore the
        active sites or not at the end of the life of the Sites object. */
    UTL_SERIALIZER_DMD_PIN_SITE_ITER (const UTL_SERIALIZER_BASE& serializer,
    	CSCInstrumentType *instrument, bool restore_sites):
    	UTL_SERIALIZER_PIN_SITE_ITER_BASE (serializer),
        Sites (instrument, restore_sites) {Begin();}

    /// Returns an IPinML for the current pin - probably not needed.
    utl_IPinML GetIPinML()
    {utl_IPinML ipins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((*PinIterator).GetPgid()));
    	ipins.SetFilter(Serializer.GetIPins().GetHWTypes()); return ipins;}
    
    /// Returns an PinSrec at every step of the iteration (for pin/site serialization).
    const utl_PinSRec& GetPinSRec()
    {return *PinIterator;}

    /// Starts the iterator.
    void Begin()
    {Site = Sites.begin(); 
     PinIterator = Serializer.GetIPins().Begin(Site); SkipParallelPins();}

    /// Returns true if the iterator has reached its end.
    bool End()
    {return Sites.atEnd();}
    
    /// Advances the iterator.
    void Next()
    {
    	++PinIterator;
        SkipParallelPins();
        if (PinIterator.End())
        {
        	Site = Sites.next();
            if (!Sites.atEnd())
            	PinIterator = Serializer.GetIPins().Begin(Site);
        }
    }
};

#endif
