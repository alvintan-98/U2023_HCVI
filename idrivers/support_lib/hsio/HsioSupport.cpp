#include <dev/PinSupport.h>
#include "HsioSupport.h"
#include "xseries_hsio/HSIOGlobals.h" // for UTL_HWTYPE_HSIO resided in /vobs/idrivers/config/
#include <HSIO_MemoryManager.hxx>
#include "standard_cal.h"

using namespace std;

// ---------------------------------------------------------------------------

// Extern / forward declarations
extern EV_HsioMemoryManager *GetHsioMemoryManagerPtr ();

// ---------------------------------------------------------------------------

static EV_HsioMemoryType ConvertMemoryType (HsioMemoryType memType)
{
    EV_HsioMemoryType legacy_hsio_memory_type = EV_HSIO_MAX_MEMORY_MANAGER;
    switch (memType) {
        case HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
            legacy_hsio_memory_type = EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER;
            break;
        case HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
            // **** NOTE ****
            // The HSIO SDRAM is shared between the Rx and Tx resources per lane.  We will
            //   use the TX memory manager to manage the shared Rx and Tx SDRAM.
            //   This is a hack to fool the Allocator in to sharing the SDRAM.  JH - 08/03/12
            legacy_hsio_memory_type = EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER;
            break;
        case HSIO_TX_SEQUENCE_MEMORY_MANAGER:
            legacy_hsio_memory_type = EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER;
            break;
        case HSIO_RX_SEQUENCE_MEMORY_MANAGER:
            legacy_hsio_memory_type = EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER;
            break;
        case HSIO_TX_BRAM_PIN_MEMORY_MANAGER: // Intentionally dropped to default
            legacy_hsio_memory_type = EV_HSIO_TX_BRAM_PIN_MEMORY_MANAGER;
            break;
        case HSIO_RX_BRAM_PIN_MEMORY_MANAGER: // Intentionally dropped to default
            legacy_hsio_memory_type = EV_HSIO_RX_BRAM_PIN_MEMORY_MANAGER;
            break;
        case HSIO_MAX_MEMORY_MANAGER:         // Intentionally dropped to default
        default:
            break;
    } // switch (memType)
    return (legacy_hsio_memory_type);
} // ConvertMemoryType ()

// ---------------------------------------------------------------------------

std::map <string, int> HSIOSupport::HwConstraint;

int HSIOSupport::GetHardwareConstraint (const char *ConstraintName)
{
    if(HwConstraint.find(ConstraintName) == HwConstraint.end()) {
        EV_String errorStr;
        errorStr.sprintf ("Fail to get HSIO hardware contraint value: %s.", ConstraintName);
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);

        return 0;
    }

    // *** for debugging
    //int dValue = HwConstraint[ConstraintName];

    return( HwConstraint[ConstraintName] );
}

void HSIOSupport::SetHardwareConstraint (const char *ConstraintName, int ConstraintValue)
{
    static bool bFirstTime = true;

    if( bFirstTime ) {
        HwConstraint.clear();
        bFirstTime = false;
    }

    HwConstraint[ ConstraintName ] = ConstraintValue;
}

bool HSIOSupport::DeletePattern (const HsioMemoryType memType, int memPatId)
{
    bool status = false;
    EV_HsioMemoryType legacyHsioMemType = ConvertMemoryType (memType);
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if ((HsioMemoryManagerPtr != NULL) && (legacyHsioMemType != EV_HSIO_MAX_MEMORY_MANAGER) && (memPatId > 0)) {
        status = HsioMemoryManagerPtr -> DeletePattern (legacyHsioMemType, memPatId);
    } // if ((HsioMemoryManagerPtr != NULL) && ...)
    return (status);
} // HSIOSupport::DeletePattern ()

// ---------------------------------------------------------------------------

int HSIOSupport::AllocatePattern (const HsioMemoryType memType, const UTL::PinML &pins, int size, int /* pmid */, bool fromTop, int modulo)
{
    int memPatId = -1;
    EV_HsioMemoryType legacyHsioMemType = ConvertMemoryType (memType);
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if ((HsioMemoryManagerPtr != NULL) && (legacyHsioMemType != EV_HSIO_MAX_MEMORY_MANAGER) && (size > 0)) {
        static int use_pgid = -1;
        if (use_pgid < 0) {
            const char *use_pgid_for_allocate_str = getenv("HSIO_USE_PGID_FOR_ALLOCATE");
            use_pgid = (use_pgid_for_allocate_str != NULL) ? 1 : 0;
        }
        if (use_pgid) {
            utl_IPinML iPins = UTL_GetInternalPinML (pins);
            int iPinsPgid = iPins.GetPgid ();
            memPatId = HsioMemoryManagerPtr -> AllocatePattern (legacyHsioMemType, iPinsPgid, size, EVr_PT_NO_PMID, fromTop, modulo);
        }
        else {
            memPatId = HsioMemoryManagerPtr -> AllocatePattern (legacyHsioMemType, pins, size, EVr_PT_NO_PMID, fromTop, modulo);
        }
    } // if ((HsioMemoryManagerPtr != NULL) && ...)
    if ((memPatId == EVe_PT_MEM_FULL) || (memPatId == EVe_PT_MEM_ERROR)) {
        memPatId = -1;   // The caller expects the -ve value as error code
    }
    return (memPatId);
} // HSIOSupport::AllocatePattern ()

// ---------------------------------------------------------------------------

int HSIOSupport::GetPidAddr (const HsioMemoryType memType, int memPatId)
{
    int patAddr = -1;
    EV_HsioMemoryType legacyHsioMemType = ConvertMemoryType (memType);
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if ((HsioMemoryManagerPtr != NULL) && (legacyHsioMemType != EV_HSIO_MAX_MEMORY_MANAGER) && (memPatId > 0)) {
        patAddr = HsioMemoryManagerPtr -> GetPidAddr (legacyHsioMemType, memPatId);
    } // if ((HsioMemoryManagerPtr != NULL) && ...)
    return (patAddr);
} // HSIOSupport::GetPidAddr ()

// ---------------------------------------------------------------------------

int HSIOSupport::firstHsioResource = -1;
int HSIOSupport::lastHsioResource = -1;
int HSIOSupport::numHsioResources = -1;

// ---------------------------------------------------------------------------
// Static method to set the first, last HSIO resources identified by the HSIO resource descriptor.
// ---------------------------------------------------------------------------
void HSIOSupport::
UpdateHsioResources (const int firstResource, const int numResource)
{
    firstHsioResource = firstResource;
    lastHsioResource = firstResource + numResource - 1;
    numHsioResources = numResource;
} // HSIOSupport::UpdateHsioResources ()

// ---------------------------------------------------------------------------
// Static method to get the first, last HSIO resources identified by the HSIO resource descriptor.
// Returns the number of resources along with firstResource and lastResouce number.
// ---------------------------------------------------------------------------
int HSIOSupport::
GetHsioResources (int &firstResource, int &lastResource)
{
    firstResource = firstHsioResource;
    lastResource = lastHsioResource;
    return (numHsioResources);
} // HSIOSupport::GetHsioResources ()

// ---------------------------------------------------------------------------
// Static method to convert resource to boardIndex
// Returns 0..HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM for valid resource, -1 otherwise.
// ---------------------------------------------------------------------------
int HSIOSupport::
ConvertResourceToBoardIndex (const int resource, const bool normalisedResource)
{
    int boardIndex = -1;
    if ( normalisedResource == true) {
        if ((resource >= 0) && (resource < HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM")) ) {
            boardIndex = resource / HSIO_NUM_RESOURCE_PER_INSTRUMENT;
        } // if ((resource >= 0) && ...)
    } // if (normalisedResource == true)
    else {
        if ((resource >= firstHsioResource) && (resource <= lastHsioResource)) {
            boardIndex = (resource - firstHsioResource) / HSIO_NUM_RESOURCE_PER_INSTRUMENT;
        } // if ((resource >= firstHsioResource) && ...)
    } // else part of if (normalisedResource == true)
    return (boardIndex);
} // HSIOSupport::ConvertResourceToBoardIndex ()

// ---------------------------------------------------------------------------
// Static method to convert boardIndex to first resource on the board.
// ---------------------------------------------------------------------------
int HSIOSupport::
ConvertBoardIndexToBoardFirstResource (const int boardIndex, const bool normalisedResource)
{
    int boardHsioTch = -1;
    if ((boardIndex >= 0) && (boardIndex < HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM")) ) {
        boardHsioTch = (boardIndex * HSIO_NUM_RESOURCE_PER_INSTRUMENT) + ((normalisedResource == true) ? 0 : firstHsioResource);
    } // if ((boardIndex >= 0) && ...)
    return (boardHsioTch);
} // HSIOSupport::ConvertBoardIndexToBoardFirstResource ()

// ---------------------------------------------------------------------------
// Static method to convert resource to sdIndex (same as hsio_lapis_index)
// Returns 0..HSIO_MAX_SD_PER_SYSTEM for valid resource, -1 otherwise.
// ---------------------------------------------------------------------------
int HSIOSupport::
ConvertResourceToSdIndex (const int resource, const bool normalisedResource)
{
    int sdIndex = -1;
    if ( normalisedResource == true) {
        if ((resource >= 0) && (resource < HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM")) ) {
            sdIndex = resource / HSIO_NUM_RESOURCES_PER_SD;
        } // if ((resource >= 0) && ...)
    } // if (normalisedResource == true)
    else {
        if ((resource >= firstHsioResource) && (resource <= lastHsioResource)) {
            sdIndex = (resource - firstHsioResource) / HSIO_NUM_RESOURCES_PER_SD;
        } // if ((resource >= firstHsioResource) && ...)
    } // else part of if (normalisedResource == true)
    return (sdIndex);
} // HSIOSupport::ConvertResourceToSdIndex ()

// ---------------------------------------------------------------------------
// Static method to convert sdIndex to first resource on the sd/lapis.
// ---------------------------------------------------------------------------
int HSIOSupport::
ConvertSdIndexToSdFirstResource (const int sdIndex, const bool normalisedResource)
{
    int sdHsioTch = -1;
    if ((sdIndex >= 0) && (sdIndex < HSIOSupport::GetHardwareConstraint( "HSIO_MAX_SD_PER_SYSTEM")) ) {
        sdHsioTch = (sdIndex * HSIO_NUM_RESOURCES_PER_SD) + ((normalisedResource == true) ? 0 : firstHsioResource);
    } // if ((sdIndex >= 0) && ...)
    return (sdHsioTch);
} // HSIOSupport::ConvertSdIndexToSdFirstResource ()

// ---------------------------------------------------------------------------
// Static method to identify whether the resource is for first sd/lapis.
// Returns true if resource falls on first sd/lapis, false otherwise.
// ---------------------------------------------------------------------------
bool HSIOSupport::
IsFirstSdResource (const int resource, const bool normalisedResource)
{
    bool firstSd = false;
    int sdIndex = HSIOSupport::ConvertResourceToSdIndex (resource, normalisedResource);
    if (sdIndex != -1) {
        firstSd = (sdIndex & 0x1) ? false : true;
    } // if (sdIndex != -1)
    return (firstSd);
} // HSIOSupport::IsFirstSdResource ()

// ---------------------------------------------------------------------------
// Method to return standard calibration values for given hsio resource
// ---------------------------------------------------------------------------
void HSIOSupport::
GetStandardHsioCalValues (const int resource, int &iCalVal, int &oCalVal, int &CenterDCM, const bool normalisedResource)
{
    int actualResource = resource;
    if (normalisedResource == true) {
        actualResource += firstHsioResource;
    } // if (normalisedResource == true)
    iCalVal = EV_StandardHsio::getLvds_i (actualResource);
    oCalVal = EV_StandardHsio::getLvds_o (actualResource);
    CenterDCM = EV_StandardHsio::CENTER_DCM;
} // HSIOSupport::GetStandardHsioCalValues ()

// ---------------------------------------------------------------------------
// Returns slot number for a zero based board index.
// Returns -1 for no slot.
// ---------------------------------------------------------------------------
int HSIOSupport::
ConvertHsioBoardIndexToPhysicalSlot (const int hsio_board_index)
{
    UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
    int HsioResType = UtlResourceManager -> GetResourceType (LTXC::UTL_HWTYPE_HSIO); // "HSIO"
    UTL_RESOURCE_DESCRIPTOR *HsioResDescPtr = UtlResourceManager -> GetDescriptorByResourceType (HsioResType);
    auto sItr(HsioResDescPtr->GetInstalledSlots().begin());
    sItr += hsio_board_index;
    return sItr.atEnd() ? -1 : *sItr;
} // HSIOSupport::ConvertHsioBoardIndexToPhysicalSlot ()

// ---------------------------------------------------------------------------
