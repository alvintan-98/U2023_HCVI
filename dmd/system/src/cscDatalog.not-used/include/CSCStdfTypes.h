#ifndef  _CSC_STDF_TYPES_H_

namespace CSC {
namespace STDF {

typedef char			C1;

typedef unsigned char	U1;
typedef unsigned short	U2;
typedef unsigned long	U4;

typedef char			I1;
typedef short			I2;
typedef long			I4;

typedef float			R4;
typedef double			R8;

static const U2 MissingU2 = static_cast<U2>(-1);
static const U4 MissingU4 = static_cast<U4>(-1);

static const I2 MissingI2 = -32768;

typedef enum {
	FileData = 0,
	LotData = 1,
	WaferData = 2,
	PartData = 5,
	CollectedData = 10,
	TestData = 15,
	SegmentData = 20,
	GenericData = 50
} RecordType;

typedef enum {
	// File Data
	FileAttributesRecord = 10,
	AuditTrailRecord = 20,

	// LotData
	MasterInformationRecord = 10,
	MasterResultsRecord = 20,
	PartCountRecord = 30,
	HardwareBinRecord = 40,
	SoftwareBinRecord = 50,
	PinMapRecord = 60,
	PinGroupRecord = 62,
	PinListRecord = 63,
	RetestDataRecord = 70,
	SiteDescriptionRecord = 80,

	// WaferData
	WaferInformationRecord = 10,
	WaferResultsRecord = 20,
	WaferConfigurationRecord = 30,

	// PartData
	PartInformationRecord = 10,
	PartResultsRecord = 20,

	// ColectedData
	TestSynopsisRecord = 30,

	// TestData
	ParametricTestRecord = 10,
	MultipleResultParametricRecord = 15,
	FunctionalTestRecord = 20,

	// SegmentData
	BeginProgramSegmentRecord = 10,
	EndProgramSegmenTRecord = 20,

	// GenericData
	GenericDataRecord = 10,
	DatalogTextRecord = 30

} RecordSubType;

} // namespace STDF
} // namespace CSC

#define  _CSC_STDF_TYPES_H_
#endif //_CSC_STDF_TYPES_H_
