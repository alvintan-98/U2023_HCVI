#include "GOemTester.h"

typedef struct 
{
    char * boardId;
    TESTHEAD_SLOT_TYPE slotType;
}BoardDefinition;

typedef struct 
{
    char * checkId;
    VERIFY_TYPE checkType; // GOemTester
}CheckTypeDefinition;

static CheckTypeDefinition checkTable[16] =
{
    "cal", CCV_CALIBRATION,
    "verify", CCV_VERIFY,
	"check", CCV_CHECKER,
	"test", CCV_TEST,
	"none",	CCV_NC	//should be last one
};

static BoardDefinition boardsTable[16] =
{
    "sba", TH_SLOT_SBA,
    "sbb", TH_SLOT_SBB,
    "ovi", TH_SLOT_OVI,
    "dpc", TH_SLOT_DPC, 
	"dsq", TH_SLOT_DSQ,
//    "rf", TH_SLOT_RF,	// Rf uses a different scheme.
    "empty", TH_SLOT_EMPTY, //should be last one
};


