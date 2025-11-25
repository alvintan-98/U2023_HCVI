#ifndef HSIO_SUPPORT_H
#define HSIO_SUPPORT_H
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HsioSupport.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HSIO) instrument driver support functionalities.
// 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <vector>
#include <map>
#include "BasicVars.h"
#include "IterVars.h"
#include "typeinfo"

extern void UpdateHsioSupportLibHwType (int NewHsioHwTypeTx, int NewHsioHwTypeRx);  /* Defined in HsioIterator.cpp */
extern std::vector<int> GetHsioSupportLibHwTypes ();                                /* Defined in HsioIterator.cpp */

/* // forward declaration */
/* class PinML; */

#define HSIO_PT_NO_PMID -1 /* same as EVr_PT_NO_PMID */

// Public enumerations
enum HsioMemoryType {
    HSIO_TX_SDRAM_PIN_MEMORY_MANAGER,
    HSIO_RX_SDRAM_PIN_MEMORY_MANAGER,
    HSIO_TX_SEQUENCE_MEMORY_MANAGER,
    HSIO_RX_SEQUENCE_MEMORY_MANAGER,
    HSIO_TX_BRAM_PIN_MEMORY_MANAGER,
    HSIO_RX_BRAM_PIN_MEMORY_MANAGER,
    HSIO_MAX_MEMORY_MANAGER
}; // enum EV_HsioMemoryType

class HSIOSupport {
public:

    static bool DeletePattern (const HsioMemoryType memType, int memPatId);
    static int AllocatePattern (const HsioMemoryType memType, const UTL::PinML &iPins, int size, int pmid, bool fromTop, int modulo);
    static int GetPidAddr (const HsioMemoryType memType, int memPatId);

    // ---------------------------------------------------------------------------
    // Static method to set the first, last HSIO resources identified by the HSIO resource descriptor.
    // ---------------------------------------------------------------------------
    static void UpdateHsioResources (const int firstResource, const int numResource);

    // ---------------------------------------------------------------------------
    // Static method to get the first, last HSIO resources identified by the HSIO resource descriptor.
    // Returns the number of resources along with firstResource and lastResouce number.
    // ---------------------------------------------------------------------------
    static int GetHsioResources (int &firstResource, int &lastResource);

    // ---------------------------------------------------------------------------
    // Static method to convert resource to boardIndex.
    // Returns 0..HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM for valid resource, -1 otherwise.
    // ---------------------------------------------------------------------------
    static int ConvertResourceToBoardIndex (const int resource, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Static method to convert boardIndex to first resource on the board.
    // ---------------------------------------------------------------------------
    static int ConvertBoardIndexToBoardFirstResource (const int boardIndex, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Static method to convert resource to sdIndex (same as hsio_lapis_index)
    // Returns 0..HSIO_MAX_SD_PER_SYSTEM for valid resource, -1 otherwise.
    // ---------------------------------------------------------------------------
    static int ConvertResourceToSdIndex (const int resource, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Static method to convert sdIndex to first resource on the sd/lapis.
    // ---------------------------------------------------------------------------
    static int ConvertSdIndexToSdFirstResource (const int sdIndex, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Static method to identify whether the resource is for first sd/lapis.
    // Returns true if resource falls on first sd/lapis, false otherwise.
    // ---------------------------------------------------------------------------
    static bool IsFirstSdResource (const int resource, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Method to return standard calibration values for given resource
    // ---------------------------------------------------------------------------
    static void GetStandardHsioCalValues (const int resource, int &iCalVal, int &oCalVal, int &CenterDCM, const bool normalisedResource = false);

    // ---------------------------------------------------------------------------
    // Method to set the hardware constraint value for the indexed ConstraintName
    //    as described below.
    // ---------------------------------------------------------------------------
    // Upon loading of drivers, HSIO_DRIVER::Initialize will determine the type of system running ( X or Phoenix ), and will call the SetHardwareConstraint
    // to set the HSIO system resource values.  The following ConstraintName values are being used:
    // ***ContraintName******                           X-Value      Phoenix-Value
    // HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM          8              40
    // HSIO_MAX_SD_PER_SYSTEM                            16             80
    // HSIO_MAX_LAPIS_PER_SYSTEM                         16             80
    // HSIO_MAX_RESOURCE_PER_SYSTEM                      256            1280
    // HSIO_MAX_RESOURCE_PER_MODULE                      256            640
    static void SetHardwareConstraint (const char *ConstraintName, const int ConstraintValue);

    // ---------------------------------------------------------------------------
    // Method to return the hardware value indexed by the Constraint name as described below
    // ---------------------------------------------------------------------------
    static int GetHardwareConstraint (const char *ConstraintName);

    // ---------------------------------------------------------------------------
    // Method to Return slot number for a zero based board index.
    // Returns -1 for no slot.
    // ---------------------------------------------------------------------------
    static int ConvertHsioBoardIndexToPhysicalSlot (const int hsioBoardIndex);

private:
    static int firstHsioResource;
    static int lastHsioResource;
    static int numHsioResources;

    static HSIOSupport  *Instance;
    static std::map <std::string, int> HwConstraint;

}; // class HSIOSupport

#endif // #ifndef HSIO_SUPPORT_H
