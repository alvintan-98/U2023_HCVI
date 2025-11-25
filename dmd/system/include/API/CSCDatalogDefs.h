#ifndef  _CSC_DATALOG_DEFS_H_

#if defined(_MSC_VER)
#pragma warning (disable : 4100) // Until classes fully defined
#endif

#include <limits>

namespace CSC {
namespace Datalog {

// Record types
typedef enum {
	NoRecordType = 0,
	BinMap,
	DeviceInformation,
	DeviceResult,
	DeviceSummary,
	EDAFeedback,
	EndGroup,
	Flush,
	FunctionalTest,
	HardBinSummary,
	LotInformation,
	LotResult,
	MapConfiguration,
	MapInformation,
	MapResult,
	ParametricTest,
	PinGroup,
	PinMap,
	Print,
	SiteInformation,
	SoftBinSummary,
	SortOrder,
	SublotInformation,
	SublotResult,
	TestSummary,
	Text,
} RecordType;

typedef enum {
	NoBinType = 0,
	PassBin,
	FailBin
} BinType;

typedef enum {
	NoMapOrientation = 0,
	Up,
	Down,
	Left,
	Right
} MapOrientation;

typedef enum {
	NoMapUnits = 0,
	Inches,
	Centimeters,
	Millimeters,
	Mils
} MapUnits;

typedef enum {
	NoMeasurementType = 0,
	DC,
	AC,
	Variable
} MeasurementType;

typedef enum {
	NoOrder = 0,
	BySiteNumber,
	ByTestNumber
} Order;
	
typedef enum {
	NoPinType = 0,
	In,
	Out,
	InOut,
	Supply,
	Psuedo,
	ScanIn,
	ScanOut,
	ScanMasterClock,
	ScanSlaveClock
} PinType;

typedef enum {
	NoTestMode = 0,
	Engineering,
	Maintenance,
	Production,
	Quality
} TestMode;

typedef enum {
	NoTestScale = 0,
	Femto,
	Pico,
	Nano,
	Micro,
	Milli,
	Kilo,
	Mega,
	Giga,
	Tera,
	Percent
} TestScale;

typedef enum {
	NoTestStatus = 0,
	Pass,
	Fail
} TestStatus;

typedef enum {
	NoTestType = 0,
	Functional,
	Parametric,
	PmuTest,
	DpsTest,
	VisTest,
	VariableTest,
} TestType;

typedef enum {
	NoVectorState = 0,
	High,
	Low,
	TriState,
	Valid,
	DontCare,
	FailState
} VectorState;

#ifdef max
#undef max
#endif

const unsigned int AllSites = std::numeric_limits<unsigned int>::max();

const int MissingInt = std::numeric_limits<int>::max();
const signed int MissingLong = std::numeric_limits<signed int>::max();
const unsigned int MissingUInt = std::numeric_limits<unsigned int>::max();
const unsigned int MissingULong = std::numeric_limits<unsigned int>::max();
const unsigned long long MissingULongLong = std::numeric_limits<unsigned long long>::max();
const double MissingDouble = std::numeric_limits<double>::max();

struct ProcessorHandle
{
	bool operator<(ProcessorHandle ot) const
	{
		return handle < ot.handle;
	}
	unsigned int handle;
};

const ProcessorHandle InvalidHandle = {0};
const ProcessorHandle RealTimeDatalogHandle = {1};
const ProcessorHandle RealTimeFileDatalogHandle = {2};
const ProcessorHandle RemoteHandle = {3};
const ProcessorHandle StdfDatalogHandle = {4};
const ProcessorHandle TetraMAXDatalogHandle = {5};
const ProcessorHandle XMLDatalogHandle = {6};
const ProcessorHandle MaxReserveHandle = {128};
const unsigned int HistRamSize=64;


} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_DEFS_H_
#endif //_CSC_DATALOG_DEFS_H_
