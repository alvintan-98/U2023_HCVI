#ifndef  _CSC_REMOTE_TYPES_H_

#include <limits>
#if defined(_MSC_VER)
#include <Winsock.h>
#endif

namespace CSC {
namespace Remote {

#if defined(_MSC_VER)
typedef SOCKET Socket;
static const Socket InvalidSocket = INVALID_SOCKET;

#else
typedef int Socket;
static const Socket InvalidSocket = -1;
#endif

#ifdef max
#undef max
#endif

static const unsigned int RunSingleStep = 0;
static const unsigned int RunContinuous =
  std::numeric_limits<unsigned int>::max();

typedef enum {
	Normal = 0,
	Warning,
	Error
} TextType;

typedef enum {
	NoExecState = 0,///< Unknown, default state.
	Initializing,	///< Test executive initializing.
	Init,			///< Test executive successfully initialized, no program loaeded.
	Loading,		///< Loading test program.
	Idle,			///< Test program successfully loaded. Ready to run.
	Running,		///< Test program running.
	Paused			///< Test program paused.
} TestExecState;

typedef enum {
	InitCompleted = 0,///< Test executive successfully initialized.
	InitError		///< Test executive initialization failed with fatal error.
} InitStatus;

typedef enum {
	LoadStarted = 0,///< Test program load started.
	LoadCompleted,	///< Test program load successfully completed.
	LoadAborted,	///< Test program load aborted.
	LoadError		///< Test program load terminated with error.
} LoadStatus;

typedef enum {
	RunStarted = 0,	///< Test program execution started.
	RunCompleted,	///< Test program execution successfully completed.
	RunStopping,	///< Request to stop recieved.
	RunStopped,		///< Test program execution stopped.
	RunPausing,		///< Request to pause received.
	RunPaused,		///< Test program execution paused.
	RunContinued,	///< Test program execution continued.
	RunError,		///< Test program execution terminated with error.
} RunStatus;

typedef enum {
	KeyFirst = 0,
	KeyLotID = KeyFirst,
	KeyStationNumber,
	KeyTestMode,
	KeyRetestCode,
	KeyProtectionCode,
	KeyBurninTime,
	KeyCommandModeCode,
	KeyPartType,
	KeyNodeName,
	KeyTesterType,
	KeyJobName,
	KeyJobRevision,
	KeySublotID,
	KeyOperatorName,
	KeyExecutiveType,
	KeyExecutiveVersion,
	KeyTestCode,
	KeyTemperature,
	KeyUserText,
	KeyAuxiliaryFile,
	KeyPackageType,
	KeyFamilyID,
	KeyDateCode,
	KeyTestFacilityID,
	KeyTestFloorID,
	KeyProcessID,
	KeyOperationFrequency,
	KeySpecificationName,
	KeySpecificationVersion,
	KeyTestFlowID,
	KeyTestSetupID,
	KeyDesignRevision,
	KeyEngineeringID,
	KeyROMCode,
	KeyTesterSerialNumber,
	KeySupervisorName,
	KeyHandlerType,
	KeyHandlerID,
	KeyProbeCardType,
	KeyProbeCardID,
	KeyLoadBoardType,
	KeyLoadBoardID,
	KeyDIBBoardType,
	KeyDIBBoardID,
	KeyCableType,
	KeyCableID,
	KeyContactorType,
	KeyContactorID,
	KeyLaserType,
	KeyLaserID,
	KeyExtraType,
	KeyExtraID,
	KeyMapSize,
	KeyMapDieHeight,
	KeyMapDieWidth,
	KeyMapUnits,
	KeyMapOrientation,
	KeyMapCenterX,
	KeyMapCenterY,
	KeyMapPositiveX,
	KeyMapPositiveY,
	KeyLast = KeyMapPositiveY
} DatalogKey;

typedef enum {
	TSEMLocal = 0,
	TSEMRemote
} TSEMControlMode;

} // namespace Remote
} // namespace CSC

#define  _CSC_REMOTE_TYPES_H_
#endif //_CSC_REMOTE_TYPES_H_
