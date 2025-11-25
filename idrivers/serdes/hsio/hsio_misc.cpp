// *****************************************************************************
// hsio.cpp
// This is the physical driver of Miscellaneous syntax of the HSIO.
// *****************************************************************************
#include "HsioCtrl.h"


#include "dev/UTL_ModelSupport.h"


#include "hsio_misc.h"
#include "hsio_timing.h"
#include "hsio_utilities.h"


using namespace std;

// hsio misc PR_TIMEOUT object pointer initialized in misc
HSIO_PR_TIMEOUT *TimeoutPropertyPtr = NULL;
// hsio misc PR_SEQUENCE_EXECUTED object pointer initialized in misc
HSIO_PR_SEQUENCE_EXECUTED *SequenceExecutedPropertyPtr = NULL;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

// Initialization of static members of HsioModeSelect class
HsioModeSelect *HsioModeSelect::instancePtr = NULL;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Supported HSIO MCL timing parameters
enum hsio_mcl_param {
    HSIO_MCL_UNKNOWN_PARAM,
    HSIO_MCL_TIMING_REF_CLK_PARAM,
    HSIO_MCL_TIMING_M_N_SUBRATE_PARAM,
    HSIO_MCL_TIMING_CLK_START_PARAM,
    HSIO_MCL_PINTYPE_SYNCKEY_PARAM,
    HSIO_MCL_MAX_PARAM
}; // enum hsio_mcl_param

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HsioModeSelect *HsioModeSelect::
getInstance ()
{
    if (HsioModeSelect::instancePtr == NULL) {
        HsioModeSelect::instancePtr = new HsioModeSelect ();
    } // if (HsioModeSelect::instancePtr == NULL)
    return (HsioModeSelect::instancePtr);
} // HsioModeSelect::getInstance ()

// ---------------------------------------------------------------------------

const char *HsioModeSelect::
getHsioModeName (const HsioBoardMode mode)
{
    switch (mode) {
        case HSIO_BOARD_MODE_NONE:         return "No Mode";
        case HSIO_BOARD_MODE_PHY:          return "PHY Mode";
        case HSIO_BOARD_MODE_RCV:          return "RECEIVE Mode";
        case HSIO_BOARD_MODE_TRANS:        return "TRANSMIT Mode";
        case HSIO_BOARD_MODE_RCV_DUPLEX:   return "RECEIVE Duplex Mode";
        case HSIO_BOARD_MODE_TRANS_DUPLEX: return "TRANSMIT Duplex Mode";
    } // switch (mode)
    return "Invalid";
} // getHsioModeName ()

// ---------------------------------------------------------------------------

HsioModeSelect::
HsioModeSelect () :
    InstUsed (),
    ResourceUsageList()
{
    m_MaxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    m_MaxLapisPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_LAPIS_PER_SYSTEM");
    m_MaxResourcePerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM");
    InstUsed.reserve( m_MaxPhysicalInstrumentsPerSystem );
    InstUsed = 0;

    SdMode.reserve(m_MaxLapisPerSystem);
    computedSdMode.reserve(m_MaxLapisPerSystem);

    ResourcePinRecs.resize(m_MaxResourcePerSystem);
    ResourceDirection.resize(m_MaxResourcePerSystem, UTL::PINTYPE_NODIRECTION);
    BrdMode.resize(m_MaxPhysicalInstrumentsPerSystem, HSIO_BOARD_MODE_NONE);

    ResourceUsageList.reserve( m_MaxResourcePerSystem );
    ResourceUsageList = 0;
} // HsioModeSelect::HsioModeSelect ()

// ---------------------------------------------------------------------------

void HsioModeSelect::
init ()
{
    ResourcePinRecs.clear ();
    ResourcePinRecs.resize (m_MaxResourcePerSystem);
    InstUsed = 0;
    ResourceDirection.clear ();
    ResourceDirection.resize (m_MaxResourcePerSystem, UTL::PINTYPE_NODIRECTION);
    BrdMode.clear ();
    BrdMode.resize (m_MaxPhysicalInstrumentsPerSystem, HSIO_BOARD_MODE_NONE);
    SdMode.clear ();
    SdMode.resize (m_MaxLapisPerSystem, HSIO_SD_MODE_NONE);
    computedSdMode = SdMode;
} // HsioModeSelect::init ()

// ---------------------------------------------------------------------------

void HsioModeSelect::
addPins (const utl_IPinML &iPins, const UTL::PintypeDirectionS &direction)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_4, 0, "Enter HsioModeSelect::addPins (iPins = %d, direction = %d)", iPins.GetPgid (), (int)direction);
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop (iPins, HsioIterator::hsio_resource_grp_1);
    while ((resource = Loop.Next ()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *resPinSRec = Loop.GetPinSRec ();
        if (resPinSRec == NULL) continue;
        int normResInst = resPinSRec -> GetInstance ();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_5, 0, "Inside HsioModeSelect::addPins (...) - normResInst: %d", normResInst);
        if ((normResInst >= 0) && (normResInst < m_MaxResourcePerSystem)) {
            if ((direction == UTL::PINTYPE_INPUT) || (direction == UTL::PINTYPE_OUTPUT))  {
                bool isRxResInst = (normResInst & 0x2) ? true : false;
                if (((isRxResInst == true) && (direction == UTL::PINTYPE_INPUT)) || ((isRxResInst == false) && (direction == UTL::PINTYPE_OUTPUT))) {
                    EV_String errorStr;
                    errorStr.sprintf ("Mismatch detected between the PinType direction and HSIO resource used for Pin '%s', Site '%d'.", EV_NS((const char *)(resPinSRec -> GetPinName ())), resPinSRec -> GetSite ());
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                } // if (((isRxResInst == true) && ...))
                if (ResourcePinRecs[normResInst] == NULL) {
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_5, 0, "Inside HsioModeSelect::addPins (...) - Adding normResInst: %d", normResInst);
                    ResourcePinRecs[normResInst] = resPinSRec;
                    InstUsed += HSIOSupport::ConvertResourceToBoardIndex (normResInst, true); // set to true
                    ResourceDirection[normResInst] = direction;
                } // if (ResourcePinRecs[normResInst] == NULL)
                else {
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_5, 0, "Inside HsioModeSelect::addPins (...) - Duplicate normResInst: %d", normResInst);
                    // If the normResInst is already used, it better be the same pin (shared)
                    const utl_PinSRec *prevNormResInstPinSRec = ResourcePinRecs[normResInst];
                    if (prevNormResInstPinSRec -> GetPgid () != resPinSRec -> GetPgid ()) {
                        EV_String errorStr;
                        errorStr.sprintf ("Usage of same HSIO resource by multiple pins detected, which is result in incorrect programming. Pin '%s', Site '%d' is using the same HSIO resource as Pin '%s', Site '%d'.", EV_NS((const char *)(resPinSRec -> GetPinName ())), resPinSRec -> GetSite (), EV_NS((const char *)(prevNormResInstPinSRec -> GetPinName ())), prevNormResInstPinSRec -> GetSite ());
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    } // if (prevNormResInstPinSRec -> GetPgid () != resPinSRec -> GetPgid ())
                } // else part of if (ResourcePinRecs[normResInst] == NULL)
            } // if ((direction == UTL::PINTYPE_INPUT) || ...)
            else {
                // Error: Unsupported direction for the Hsio pins. Only Input and Output directions are supported.
                EV_String errorStr;
                errorStr.sprintf ("Unsupported PinType direction detected for HSIO resource used for Pin '%s', Site '%d'. Only Input and Output PinType is supported for HSIO resources.", EV_NS((const char *)(resPinSRec -> GetPinName ())), resPinSRec -> GetSite ());
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            } // else part of if ((direction == UTL::PINTYPE_INPUT) || ...)
        } // if ((normResInst >= 0) && ...)
    } // while ((resource = Loop.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_4, 0, "Exit  HsioModeSelect::addPins (...)");
} // HsioModeSelect::addPins ()

// ---------------------------------------------------------------------------

void HsioModeSelect::
resolveBoardModes ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_4, 0, "Enter HsioModeSelect::resolveBoardModes ()");
    // Step 1 : Go though all the HSIO instruments which have resources used and compute their operating mode
    for (int brdIndex = 0; brdIndex < m_MaxPhysicalInstrumentsPerSystem; brdIndex++) {
        if (InstUsed[brdIndex] == true) {
            int firstNormBoardResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (brdIndex, true);
            HsioBoardMode sd1_mode = HSIO_BOARD_MODE_NONE;
            HsioBoardMode sd2_mode = HSIO_BOARD_MODE_NONE;
            bool brdResolved = false;
            for (int instResIndex = 0; ((instResIndex < HSIO_NUM_RESOURCE_PER_INSTRUMENT) && (brdResolved == false)); instResIndex++) {
                int brdNormResource = firstNormBoardResource + instResIndex;
                if (ResourcePinRecs[brdNormResource] != NULL) {
                    HsioBoardMode &mode = (instResIndex < HSIO_NUM_RESOURCES_PER_LAPIS) ? sd1_mode : sd2_mode;
                    switch (ResourceDirection[brdNormResource]) {
                    case UTL::PINTYPE_OUTPUT:
                        if ((mode == HSIO_BOARD_MODE_NONE) || (mode == HSIO_BOARD_MODE_RCV))
                            mode = HSIO_BOARD_MODE_RCV;
                        else if ((mode == HSIO_BOARD_MODE_TRANS) || (mode == HSIO_BOARD_MODE_PHY)) {
                            mode = HSIO_BOARD_MODE_PHY;
                            brdResolved = true;
                        }
                        break;
                    case UTL::PINTYPE_INPUT:
                        if ((mode ==  HSIO_BOARD_MODE_NONE) || (mode == HSIO_BOARD_MODE_TRANS))
                            mode = HSIO_BOARD_MODE_TRANS;
                        else if ((mode == HSIO_BOARD_MODE_RCV) || (mode == HSIO_BOARD_MODE_PHY)) {
                            mode = HSIO_BOARD_MODE_PHY;
                            brdResolved = true;
                        }
                        break;
                    default:
                        break;
                    } // switch (ResourceDirection[brdNormResource])
                } // if (ResourcePinRecs[brdNormResource] != NULL)
            } // for (int instResIndex = 0; ...)
            // determine the mode of the brd based on the 2 lapis modes.
            if ((sd1_mode == HSIO_BOARD_MODE_PHY) || (sd2_mode == HSIO_BOARD_MODE_PHY)) {
                BrdMode[brdIndex] = HSIO_BOARD_MODE_PHY;
            } // if ((sd1_mode == HSIO_BOARD_MODE_PHY) || ...)
            else {
                switch (sd1_mode) {
                case HSIO_BOARD_MODE_NONE:
                    BrdMode[brdIndex] = sd2_mode;
                    break;
                case HSIO_BOARD_MODE_RCV:
                    switch (sd2_mode) {
                    case HSIO_BOARD_MODE_NONE:
                    case HSIO_BOARD_MODE_RCV:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_RCV;
                        break;
                    case HSIO_BOARD_MODE_TRANS:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_RCV_DUPLEX;
                        break;
                    default:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_RCV;
                        break;
                    } // switch (sd2_mode)
                    break;
                case HSIO_BOARD_MODE_TRANS:
                    switch (sd2_mode) {
                    case HSIO_BOARD_MODE_NONE:
                    case HSIO_BOARD_MODE_TRANS:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_TRANS;
                        break;
                    case HSIO_BOARD_MODE_RCV:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_TRANS_DUPLEX;
                        break;
                    default:
                        BrdMode[brdIndex] = HSIO_BOARD_MODE_TRANS;
                        break;
                    } // switch (sd2_mode)
                    break;
                default:
                    break;
                } // switch (sd1_mode)
            } // else part of if ((sd1_mode == HSIO_BOARD_MODE_PHY) || ...)
            TR_DEBUG4 (EV_HSIO_DEBUG, BIT_5, 0, "Inside HsioModeSelect::resolveBoardModes (...) - brdIndex: %d, sd1_mode: %d, sd2_mode: %d, BrdMode: %d", brdIndex, sd1_mode, sd2_mode, (int)(BrdMode[brdIndex]));
        } // if (InstUsed[brdIndex] == true)
    } // for (int brdIndex = 0; ...)

    // Step 2 : Check that pins have matching board modes across sites.
    for (int fromResourceIndex = 0; fromResourceIndex < m_MaxResourcePerSystem; fromResourceIndex++) {
        const utl_PinSRec *fromResPinSRec = ResourcePinRecs[fromResourceIndex];
        if (fromResPinSRec != NULL) {
            int fromResourcePgid = fromResPinSRec -> GetPgid ();
            for (int toResourceIndex = fromResourceIndex + 1; toResourceIndex < m_MaxResourcePerSystem; toResourceIndex++) {
                const utl_PinSRec *toResPinSRec = ResourcePinRecs[toResourceIndex];
                if ((toResPinSRec != NULL) && (toResPinSRec -> GetPgid () == fromResourcePgid)) {
                    int fromResourceBoardIndex = HSIOSupport::ConvertResourceToBoardIndex (fromResourceIndex, true);
                    int toResourceBoardIndex   = HSIOSupport::ConvertResourceToBoardIndex (toResourceIndex, true);
                    if (BrdMode[fromResourceBoardIndex] != BrdMode[toResourceBoardIndex]) {
                        TR_DEBUG6 (EV_HSIO_DEBUG, BIT_5, 0, "Inside HsioModeSelect::resolveBoardModes (...) - fromResource: %d (brdIndex: %d), fromBrdMode: %d, toResource: %d (brdIndex: %d), fromBrdMode: %d", fromResourceIndex, fromResourceBoardIndex, (int)(BrdMode[fromResourceBoardIndex]), toResourceIndex, toResourceBoardIndex, (int)(BrdMode[toResourceBoardIndex]));
                        bool hasError = false;
                        // if any board is HSIO_BOARD_MODE_PHY, since from and to does not match its error
                        if ((BrdMode[fromResourceBoardIndex] == HSIO_BOARD_MODE_PHY) || (BrdMode[toResourceBoardIndex] == HSIO_BOARD_MODE_PHY)) {
                            hasError = true;
                        }
                        // if from is RCV and to is TRANS, its error
                        else if ((BrdMode[fromResourceBoardIndex] == HSIO_BOARD_MODE_RCV) && (BrdMode[toResourceBoardIndex] == HSIO_BOARD_MODE_TRANS)) {
                            hasError = true;
                        }
                        // if from is TRANS and to is RCV, its error
                        else if ((BrdMode[fromResourceBoardIndex] == HSIO_BOARD_MODE_TRANS) && (BrdMode[toResourceBoardIndex] == HSIO_BOARD_MODE_RCV)) {
                            hasError = true;
                        }
                        // if any error condition, display error message
                        if (hasError == true) {
                            EV_String errorStr;
                            errorStr.sprintf ("HSIO insturment operating mode is identified by looking at all the resource usage per instrument. HSIO instrument operating mode must be same across all sites. HSIO instrument for Pin '%s' for Site '%d' is configured in '%s', where as HSIO instrument for Site '%d' is configured in '%s'.", EV_NS((const char *)(fromResPinSRec -> GetPinName ())), (int)(fromResPinSRec -> GetSite ()), EV_NS(getHsioModeName (BrdMode[fromResourceBoardIndex])), toResPinSRec -> GetSite (), EV_NS(getHsioModeName (BrdMode[toResourceBoardIndex])));
                            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        } // if (hasError == true)
                    } // if (BrdMode[fromResourceBoardIndex] != BrdMode[toResourceBoardIndex])
                } // if ((toResPinSRec != NULL) && ...)
            } // for (int toResourceIndex = fromResourceIndex + 1; ...)
        } // if (fromResPinSRec != NULL)
    } // for (int fromResourceIndex = 0; ...)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_4, 0, "Exit  HsioModeSelect::resolveBoardModes ()");
} // HsioModeSelect::resolveBoardModes ()

// ---------------------------------------------------------------------------

HsioSdMode HsioModeSelect::
getHsioSdMode (int sdIndex) const
{
    HsioSdMode sdMode = HSIO_SD_MODE_NONE;
    if ((sdIndex >= 0) && (sdIndex < SdMode.size ())) {
        sdMode = SdMode[sdIndex];
    } // if ((brdIndex >= 0) && ...)
    return (sdMode);
} // HsioModeSelect::getHsioSdMode ()

// ---------------------------------------------------------------------------

void HsioModeSelect::
setHsioSdMode (int sdIndex, HsioSdMode sdMode)
{
    if ((sdIndex >= 0) && (sdIndex < SdMode.size ())) {
       computedSdMode[sdIndex] = sdMode;
    }
} // HsioModeSelect::setHsioSdMode ()

// ---------------------------------------------------------------------------
// Returns true, if either the resource or its P/N pair resource is used.
// ---------------------------------------------------------------------------
bool HsioModeSelect::
getResourceUsage(const int resInstance) const
{
    return (ResourceUsageList[(resInstance & ~0x1)] | ResourceUsageList[(resInstance | 0x1)]);
}  // getResourceUsage ()

void HsioModeSelect::computeSdMode()
{
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    hsioTimingPtr->CopyLapisUsageArray( ResourceUsageList );
    for (int brdIndex = 0; brdIndex < m_MaxPhysicalInstrumentsPerSystem; brdIndex++) {
        // Step 1 : Clear the previous SD mode usage before refilling it
        for (int i = 0; i < HSIO_NUM_SD_PER_INSTRUMENT; i++) {
            int sdIndex = brdIndex * HSIO_NUM_SD_PER_INSTRUMENT + i;
            setHsioSdMode(sdIndex, HSIO_SD_MODE_NONE);
        }
        // Step 2 : Update the SD mode usage based on timing setup definition
        if (InstUsed[brdIndex] == true) {
            for (int i = 0; i < HSIO_NUM_SD_PER_INSTRUMENT; i++) {
                int sdIndex = brdIndex * HSIO_NUM_SD_PER_INSTRUMENT + i;
                int sdUsage = hsioTimingPtr->GetLapisChannelUsage(sdIndex);
                if ((sdUsage & 0xAA) && (sdUsage & 0x55)) {
                    setHsioSdMode(sdIndex, HSIO_SD_MODE_PHY);
                }
                else if (sdUsage & 0xAA) {
                    setHsioSdMode(sdIndex, HSIO_SD_MODE_RCV);
                }
                else if (sdUsage & 0x55) {
                    setHsioSdMode(sdIndex, HSIO_SD_MODE_TRANS);
                }
            }
        }
    }
}

void HsioModeSelect::
HsioUpdateSdMode ()
{
    SdMode = computedSdMode; // update current sd mode
}

bool HsioModeSelect::isSdModeModified(int sdIndex) const
{
    return computedSdMode[sdIndex] != SdMode[sdIndex];
}

void HsioModeSelect::
print () const
{
    std::cout << "HsioModeSelect::print ()" << std::endl;
    for (int brdIndex = 0; brdIndex < m_MaxPhysicalInstrumentsPerSystem; brdIndex++) {
        if (InstUsed[brdIndex] == true) {
            std::cout << "[" << brdIndex << "]: Mode = " << BrdMode[brdIndex] << endl;
            int firstNormBoardResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (brdIndex, true);
            for (int instResIndex = 0; instResIndex < HSIO_NUM_RESOURCE_PER_INSTRUMENT; instResIndex++) {
                int brdNormResource = firstNormBoardResource + instResIndex;
                if (ResourcePinRecs[brdNormResource] != NULL) {
                    std::cout << "    [" << brdNormResource << "] : Direction = " << ResourceDirection[brdNormResource] << endl;
                } // if (ResourcePinRecs[brdNormResource] != NULL)
            } // for (int instResIndex = 0; ...)
        } // if (InstUsed[brdIndex] == true)
    } // for (int brdIndex = 0; ...)
} // HsioModeSelect::print ()

// ---------------------------------------------------------------------------

// *****************************************************************************
// Properties classes
// I. Structure properties

//-------------------------------------------------------------------------------
// HSIO_PINTYPE_INTERPRETER()
class HSIO_PINTYPE_INTERPRETER : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PINTYPE_INTERPRETER ();
    virtual ~HSIO_PINTYPE_INTERPRETER ();
    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
}; // class HSIO_PINTYPE_INTERPRETER


HSIO_PINTYPE_INTERPRETER::HSIO_PINTYPE_INTERPRETER () :
    UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_PT_INTR,
                               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE |
                                                           UTL_PROPERTY_WITHOUT_VALIDATE |
                                                           UTL_PROPERTY_WITHOUT_READ |
                                                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                           UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
    // Intentionally kept blank
} // HSIO_PINTYPE_INTERPRETER::HSIO_PINTYPE_INTERPRETER ()


HSIO_PINTYPE_INTERPRETER::~HSIO_PINTYPE_INTERPRETER ()
{
    // Intentionally kept blank
} // HSIO_PINTYPE_INTERPRETER::~HSIO_PINTYPE_INTERPRETER ()

void
HSIO_PINTYPE_INTERPRETER::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
    UTLPinType PT (pt_struct.PinTypeObjID);
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance ();
    HsioModeSelect *HsioModeSelectPtr = HsioModeSelect::getInstance ();

    if (PT.Valid () && (PT.GetBasicType () == UTL::PINTYPE_SERDES_PIN) && (HsioCtrl != NULL) && (HsioModeSelectPtr != NULL)) {
        static bool SerdesPinTypeInitDone = false;
        static int NumSerdesPinTypes = 0;
        static int CurrrentSerdesPinTypeCounter = 0;

        // Step 1 : Number of Property comes down for for clearing all defined serdes pin_types
        //          Count the number of serdes pintype properties, since we want to compute mode only once at the end
        if (pt_struct.DoReset) {
            if (SerdesPinTypeInitDone == false) {
                SerdesPinTypeInitDone = true;
                NumSerdesPinTypes = 0;
                CurrrentSerdesPinTypeCounter = 0;
                HsioCtrl -> StateMachine.InitHSIOCoupling ();
                HsioModeSelectPtr -> init ();
            } // if (SerdesPinTypeInitDone == false)
            NumSerdesPinTypes++;
            return;
        } // if (pt_struct.DoReset)

        if (SerdesPinTypeInitDone == true) {
            int HwTypeTx = -1, HwTypeRx = -1;
            HSIO_DRIVER::GetHSIOHWType (HwTypeTx, HwTypeRx);
            intptr_t driver_id = HSIO_DRIVER::GetInstance()->GetDriverID();
            UTLSerdesPinType SPT = PT.GetSerdesPinType ();
            SPT.AddCellToPTOneTime (HwTypeTx, UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HSIO_MCL_PINTYPE_SYNCKEY_PARAM, SPT.GetPinGroupExpr (), SPT.GetFieldExpression (UTLSerdesPinType::SyncKey), 0);
            // Also update the couping information for the iPins
            bool dcCoupled = (SPT.GetCoupingType () == UTLSerdesPinType::DC_Coupling) ? true : false;
            // Send notification to update coupling cache
            HsioCtrl -> StateMachine.SetHsioCoupling (iPins, dcCoupled);
            UTL::PinType pinType = SPT.GetPinTypeObject ();
            UTL::PintypeDirectionS direction = pinType.GetDirection ();
            // Add pintype pins to the HsioModeSelect for resolve
            HsioModeSelectPtr -> addPins (iPins, direction);
            CurrrentSerdesPinTypeCounter++;
            // If we are on the last serdes pin_type property, compute mode
            if (CurrrentSerdesPinTypeCounter >= NumSerdesPinTypes) {
                SerdesPinTypeInitDone = false;
                // Resolve the HsioMode setting for each board
                HsioModeSelectPtr -> resolveBoardModes ();
                if (TR_DEBUG (EV_HSIO_DEBUG, BIT_29, FALSE)) {
                    HsioModeSelectPtr -> print ();
                } // if (TR_DEBUG (EV_HSIO_DEBUG, BIT_29, FALSE))
            } // if (CurrrentSerdesPinTypeCounter >= NumSerdesPinTypes)
        } // if (SerdesPinTypeInitDone == true)
    } // if ((PT.Valid ()) && ...)
} // HSIO_PINTYPE_INTERPRETER::Write ()

// ---------------------------------------------------------------------------

class HSIO_PR_LVL_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_LVL_MCL_EXEC () :
        UTL_PROPERTY_STRUCT_PINML (UTL::UTL_SERDES_PR_LVL_MCL_EXEC,
                                   UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE))
    { /* Intentionally left blank */ };
    virtual ~HSIO_PR_LVL_MCL_EXEC () { /* Intentionally left blank */ };
    void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
}; // class HSIO_PR_LVL_MCL_EXEC

typedef enum {V_NONE = 0, V_L, V_H, V_LH} V_FLAGS;

void HSIO_PR_LVL_MCL_EXEC::
Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
    FloatM1D floatValue(pins.GetNumPins(), mclStruct.Value);

    switch (PARAMS_ENUM(mclStruct.Id)) {
        case SERDES_VIL:    // SERDES_VIL always get called before VIH
            if ( V_FLAGS(mclStruct.Modifier) == V_L ) {
                UTL_SERDES_LEVELS_STRUCT  levelsSetup (UTL_SERDES_VIL_TASK, UTL_VOID, floatValue);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0,"SERDES_VIL : V_L -- WriteProperty(UTL_SERDES_PR_LEVELS_SETUP)\n" );
                propMgr->WriteProperty(UTL_SERDES_PR_LEVELS_SETUP, pins, levelsSetup);
            }
            else if ( V_FLAGS(mclStruct.Modifier) == V_LH ) {
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0,"SERDES_VIL : V_LH -- WriteProperty(update VIL cache)" );
                propMgr->WriteProperty(UTL_SERDES_PR_VIL, pins, floatValue); // Just update cache
            }
            else {
                UTL_ReportError(UTL_ERR_INTERNAL, "internal logic error in setting HSIO Vil but V_FLAGS is VIH only", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            break;
        case SERDES_VIH:
            if (( V_FLAGS(mclStruct.Modifier) == V_H ) || ( V_FLAGS(mclStruct.Modifier) == V_LH )) {
                UTL_SERDES_LEVELS_STRUCT  levelsSetup (UTL_SERDES_VIH_TASK, floatValue, UTL_VOID);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0,"SERDES_VIH : V_H/V_LH -- WriteProperty(UTL_SERDES_PR_LEVELS_SETUP");
                propMgr->WriteProperty(UTL_SERDES_PR_LEVELS_SETUP, pins, levelsSetup);
            }
            else {
                UTL_ReportError(UTL_ERR_INTERNAL, "internal logic error in setting HSIO Vih but vlhUsage is VIL only", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            break;
        case SERDES_VOB:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - vob");
            propMgr->WriteProperty(UTL_SERDES_PR_VOB, pins, floatValue );
            break;
        case SERDES_VCOM:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - vcom");
            propMgr->WriteProperty(UTL_SERDES_PR_VCOM, pins, floatValue );
            break;
        case SERDES_EMPHASIS:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - emphasis");
            propMgr->WriteProperty(UTL_SERDES_PR_EMPHASIS, pins, floatValue );
            break;
        case SERDES_VOD:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - vod");
            propMgr->WriteProperty(UTL_SERDES_PR_VOD, pins, floatValue );
            break;
        case SERDES_VREF:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - vref");
            propMgr->WriteProperty(UTL_SERDES_PR_VREF, pins, floatValue );
            break;
        case SERDES_EQUALIZATION:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_9, 0, "mci - equalization");
            propMgr->WriteProperty(UTL_SERDES_PR_EQUALIZATION, pins, floatValue );
            break;
        default:
            break;
    } // switch (PARAMS_ENUM(mclStruct.Id))
} // HSIO_PR_LVL_MCL_EXEC::Write ()

// ---------------------------------------------------------------------------


// *****************************************************************************
// II.  Individual Properties
//
//-----------------------------------------------------------------------------------------------------
// HSIO_PR_INITIALIZE()
class HSIO_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
   public:
      HSIO_PR_INITIALIZE (int /* maxResourcesPerModule */)
         : UTL_PROPERTY_INT_PINML (UTL_SERDES_PR_INITIALIZE,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ))
    {
        // Intentionally left blank
    }

      void Write (const utl_IPinML& iPins, const int& value);
};

void HSIO_PR_INITIALIZE::Write (const utl_IPinML& iPins, const int& value)
{
    const ConnectStateM1D ConnectState(iPins.GetNumPins(), CONNECT_OFF);
    UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DUT_TASK, ConnectState);
    propMgr->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, iPins, connectStruct);
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
#define RX_RESOURCE 0x01

void HSIO_PR_RD_STATUS_CODE::Read (const utl_IPinML& iPins, SerdesStatusM1D& value)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_RD_STATUS_CODE::Read ()");

    LTXC::Cosmos::BitMask resourceRead;
    // Each resource, P and N, is the same hardware.  So we will only read back one resource and copy the
    //   value to the 'mate' if it's in the pin list.
    int MaxResourcePerSystem = (HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM")) / 2;
    resourceRead.reserve( MaxResourcePerSystem );
    resourceRead = 0;
    std::vector<int> resourceStatusValues (MaxResourcePerSystem, 0 );
    // Iterate thru all the pins
    int resource = NO_MORE_RESOURCES;
    HsioIterator HsioIter (iPins, HsioIterator::hsio_resource_grp_1,ACTIVE_SITES);
    while ((resource = HsioIter.Next ()) != NO_MORE_RESOURCES) {
        int pinIndex = HsioIter.GetPinSRec() -> GetPinIndex();
        int resInstance = HsioIter.GetInstance ();
        const SITE site = HsioIter.GetSite ();
        int resPair = resInstance >> 1;
        if ((resPair >= 0) && (resPair < MaxResourcePerSystem)) {
            if (resourceRead[resPair] == false) {
                if ((resPair & RX_RESOURCE) == RX_RESOURCE) {
                    // Read back the Rx status.
                    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_RD_STATUS_CODE::Read() - Rx resource = %d, resInstance = %d, site = %d, pinIndex = %d", resource, resInstance, site, pinIndex);
                    resourceStatusValues[resPair] = (int) (HsioUtilities::getRxHardwareStatusCode (resource, resInstance));
                } // if ((resPair & 0x01) == RX_RESOURCE)
                else {
                    // Read back the Tx status.
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_RD_STATUS_CODE::Read() - TX resource = %d, site = %d, pinIndex = %d", resource, site, pinIndex);
                    resourceStatusValues[resPair] = (int) (HsioUtilities::getTxHardwareStatusCode (resource));
                } // else
                resourceRead += resPair; //set to 1;
            } // if (resourceRead[resPair] == false)
            SERDES_STATUS_CODE hwStatus = (SERDES_STATUS_CODE) resourceStatusValues[resPair];
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "        hwStatus = %d", (int)hwStatus);
            value[site][pinIndex] = hwStatus;
        } // if ((resPair >= 0) && (resPair < MaxResourcePerSystem))
    } // while ((resource = HsioIter.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_RD_STATUS_CODE::Read ()");
}// HSIO_PR_RD_STATUS_CODE::Read()

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HSIO_PR_RD_ALARMS::
Read (const utl_IPinML& iPins, SerdesAlarmsM1D& value)
{
    LTXC::Cosmos::BitMask brdRead;
    int maxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");

    brdRead.reserve( maxPhysicalInstrumentsPerSystem );
    brdRead = 0;

    std::vector<int> brdBFAULTvalues (maxPhysicalInstrumentsPerSystem, 0 );

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int resource = (*piter).GetResource();
        int brdIndex = HSIOSupport::ConvertResourceToBoardIndex(resource);
        if ((brdIndex >= 0) && (brdIndex < maxPhysicalInstrumentsPerSystem)) {
            if (brdRead[brdIndex] == false) {
                brdBFAULTvalues[brdIndex] = evReg.Read(BFAULT, resource);
                brdRead += brdIndex; //set to 1;
            } // if (brdRead[brdIndex] == false)
            int brd_BFAULT_value = brdBFAULTvalues[brdIndex];
            SerdesAlarmsS alarms = SERDES_ALARM_NONE;
            int brdChannel = (*piter).GetBoardChannel();
            // Identify whether the given resource has OVER_VOLTAGE_DETECT alarm
            if (brd_BFAULT_value & (0x1 << ((brdChannel & 0x1F) >> 2))) {
                alarms |= SERDES_ALARM_OVER_VOLTAGE_DETECT;
            } // if (brd_BFAULT_value & ...)
            // Identify whether the given resource has PWR_FAULT alarm
            if (brd_BFAULT_value & EVr_BFAULT_PWR_FAULT) {
                alarms |= SERDES_ALARM_POWER_FAULT;
            } // if (brd_BFAULT_value & EVr_BFAULT_PWR_FAULT)
            // value[1st index = site][2nd index = pin index]
            value[(*piter).GetSite()][(*piter).GetPinIndex()] = alarms;
        } // if ((brdIndex >= 0) ...)
    } // for (utl_IPinMLIter piter = iPins.Begin (); ...)
} // HSIO_PR_RD_ALARMS::Read()

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HSIO_PR_RD_FAIL_COUNTER::
Read (const utl_IPinML& iPins, UnsignedM1D& value)
{
    CHsioCtrl * hsioCtrl = CHsioCtrl::GetInstance();
    int tch = NO_MORE_RESOURCES;
    HsioIterator HsioIter (iPins, HsioIterator::hsio_resource_grp_1, ACTIVE_SITES);
    unsigned int count;
    while ((tch = HsioIter.Next ()) != NO_MORE_RESOURCES) {
        int pinIndex = HsioIter.GetPinSRec() -> GetPinIndex();
        const SITE site = HsioIter.GetSite ();
        hsioCtrl->HsioRead(SFLCOUNT, tch, count);
        value[site][pinIndex] = count;
    }// while ((resource = HsioIter.Next ()) != NO_MORE_RESOURCES)
 } // HSIO_PR_RD_FAIL_COUNTER::Read()
// ---------------------------------------------------------------------------
// MCL drivers for HSIO
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

static int
HsioMclExecFuncNoAction (const int param, const utl_IPinML &iPins, const double dValue, const int modifier)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncNoAction (%d, %d, %g, %d)", param, iPins.GetPgid (), dValue, modifier);
    int status = 0;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncNoAction (...) complete: status = 0x%x", status);
    return (status);
} // HsioMclExecFuncNoAction ()

// ---------------------------------------------------------------------------

static int
HsioMclExecFuncRefClkSetup (const int param, const utl_IPinML &iPins, const double period, const int modifier)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncRefClkSetup (%d, %d, %g, %d)", param, iPins.GetPgid (), period, modifier);
    int status = 0;
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    if ((period != TR_NO_FLOAT) && (period != 0) && (hsioTimingPtr != NULL)) {
        // Instead of writing the RefClk to hardware directly, it simply caches it
        // It gets written to hardware along with M/N/SubRate setting by HsioMclExecFuncClockStart ()
        int resource = NO_MORE_RESOURCES;
        HsioIterator Loop (iPins, HsioIterator::hsio_resource_grp_32);  // fmt032, one write per HSIO
        while ((resource = Loop.Next ()) != NO_MORE_RESOURCES) {
            hsioTimingPtr -> SetHsioRefClkPeriod (resource, period);
        } // while ((resource = Loop.Next ()) != NO_MORE_RESOURCES)
    } // if ((period != TR_NO_FLOAT) && (...)
    else {
        status = -1;
    } // else part of if ((value != TR_NO_FLOAT) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncRefClkSetup () complete: status=0x%x", status);
    return (status);
} // HsioMclExecFuncRefClkSetup ()

// ---------------------------------------------------------------------------

static int
HsioMclExecFuncMNSubrateSetup (const int param, const utl_IPinML &iPins, const double dValue, const int modifier)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncMNSubrateSetup (%d, %d, %g, %d)", param, iPins.GetPgid (), dValue, modifier);
    int status = 0;
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    if ((dValue != TR_NO_FLOAT) && (dValue != 0) && (hsioTimingPtr != NULL)) {
        // Instead of writing the M/N/SubRate to hardware directly, it simply caches it
        // It gets written to hardware along with RefClk setting by HsioMclExecFuncClockStart ()
        int hsio_m_n_subrate = (int)dValue;
        int resource = NO_MORE_RESOURCES;
        HsioIterator Loop (iPins, HsioIterator::hsio_resource_grp_16);  // fmt016, one write per HSIO Lapis
        while ((resource = Loop.Next ()) != NO_MORE_RESOURCES) {
            hsioTimingPtr -> SetHsioMNSubRateValue (resource, hsio_m_n_subrate);
        } // while ((resource = Loop.Next ()) != NO_MORE_RESOURCES)
        // Update the HsioResourceList usage information
        hsioTimingPtr -> UpdateHsioResourceListUsage (iPins);
    } // if ((dValue != TR_NO_FLOAT) && ...)
    else {
        status = -1;
    } // else part of if ((dValue != TR_NO_FLOAT) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncMNSubrateSetup() complete: status=0x%x", status);
    return (status);
} // HsioMclExecFuncMNSubrateSetup ()

// ---------------------------------------------------------------------------

static int
HsioMclExecFuncClockStart (int param, const utl_IPinML &iPins, double dValue, int modifier)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HsioMclExecFuncClockStart (%d, %d, %g, %d)", param, iPins.GetPgid (), dValue, modifier);
    int status = 0;
    // This driver gets called after all the RefClk and M/N/SubRate have been downloaded.
    // We already have RefClk and M/N/SubRate information in cache for programming.
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    if (hsioTimingPtr == NULL)
        return (status);
    hsioTimingPtr -> ClearFirstError ();
    bool anyRefClockChanged = false;

    // Update SD mode usage (and mode changed flags) with list of active lapis from hsioTiming
    HsioModeSelect *HsioModeSelectPtr = HsioModeSelect::getInstance ();
    HsioModeSelectPtr->computeSdMode();

    int maxPhysicalInstrumentsPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM");
    // Step 1: Program all the HSIO instrument's RefClk
    for (int boardIndex = 0; boardIndex < maxPhysicalInstrumentsPerSystem; boardIndex++) {
        int boardFirstResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex);
        if (hsioTimingPtr -> HasHsioRefClkChanged (boardFirstResource)) {
            anyRefClockChanged = true;
            double boardRefClkPeriod = hsioTimingPtr -> GetHsioRefClkPeriod (boardFirstResource);
            TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "hsioTimingPtr -> SetBasePeriod (boardFirstResource = %d [boardIndex = %d], boardRefClkPeriod = %g, wait_to_lock = false)", boardFirstResource, boardIndex, boardRefClkPeriod);
            hsioTimingPtr -> SetBasePeriod (boardFirstResource, boardRefClkPeriod, false);
        } // if (hsioTimingPtr -> HasHsioRefClkChanged (boardFirstResource))
    } // for (int boardIndex = 0; ...)
    // Step 2: Common wait for all the HSIO instrument to relock
    if (anyRefClockChanged) {
        double endtime = ev_GetTime () + 0.01; // Wait the PLL relock time (10ms)
        while (ev_GetTime () < endtime) { /* Intentionally kept blank */; }
    } // if (anyRefClockChanged)

    bool anyLapisChanged = false;
    // Step 3: Now that RefClk have been programmed and stable, program the Lapis period
    for (int boardIndex = 0; boardIndex < maxPhysicalInstrumentsPerSystem; boardIndex++) {
        int boardFirstResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex);
        double boardRefClkPeriod = hsioTimingPtr -> GetHsioRefClkPeriod (boardFirstResource);
        bool boardRefClockChanged = hsioTimingPtr -> HasHsioRefClkChanged (boardFirstResource);
        for (int boardLapisIndex = 0; boardLapisIndex < HSIO_NUM_LAPIS_PER_INSTRUMENT; boardLapisIndex++) {
            int lapisIndex = (boardIndex * HSIO_NUM_LAPIS_PER_INSTRUMENT) + boardLapisIndex;
            int lapisFirstResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex);
            if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource)) {
                if (boardRefClockChanged || hsioTimingPtr -> HasHsioRatioChanged (lapisFirstResource) || HsioModeSelectPtr->isSdModeModified(lapisIndex)) {
                    anyLapisChanged = true;
                    int LapisMNSubRateValue = hsioTimingPtr -> GetHsioMNSubRateValue (lapisFirstResource);
                    int fbDiv  = (LapisMNSubRateValue >> 16) & 0xFF;
                    int inDiv  = (LapisMNSubRateValue >>  8) & 0xFF;
                    int subDiv = (LapisMNSubRateValue >>  0) & 0xFF;
                    int subDivVal = (1 << subDiv);
                    double userPeriod = (boardRefClkPeriod * inDiv * subDivVal) / (2 * fbDiv);
                    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_24, 0, "hsioTimingPtr -> ProgramLapisClock (lapisFirstResource = %d [lapisIndex = %d], userPeriod = %g, inDiv = %d, fbDiv = %d, subDiv = %d)", lapisFirstResource, lapisIndex, userPeriod, inDiv, fbDiv, subDiv);
                    hsioTimingPtr -> ProgramLapisClock (lapisFirstResource, userPeriod, inDiv, fbDiv, subDiv);
                } // if ((boardRefClockChanged) || ...)
            } // if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource))
        } // for (int boardLapisIndex = 0; ...)
    } // for (int boardIndex = 0; ...)
    // Step 4: Now that all the instruments Lapis have been written, wait for PLL to lock
    if (anyLapisChanged) {
        // HELP, Niraj : Need to identify whether there is any common delay or not?
//      double endtime = ev_GetTime () + 0.01; // Wait the PLL relock time (10ms)
//      while (ev_GetTime () < endtime) { ;  }
    } // if (anyLapisChanged)

    bool anyLapisStarted = false;
    // Step 5: Loop through the Lapis and restart the clocks.
    for (int boardIndex = 0; boardIndex < maxPhysicalInstrumentsPerSystem; boardIndex++) {
        int boardFirstResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex);
        bool boardRefClockChanged = hsioTimingPtr -> HasHsioRefClkChanged (boardFirstResource);
        for (int boardLapisIndex = 0; boardLapisIndex < HSIO_NUM_LAPIS_PER_INSTRUMENT; boardLapisIndex++) {
            int lapisIndex = (boardIndex * HSIO_NUM_LAPIS_PER_INSTRUMENT) + boardLapisIndex;
            int lapisFirstResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex);
            if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource)) {
                if (boardRefClockChanged || hsioTimingPtr -> HasHsioRatioChanged (lapisFirstResource) || HsioModeSelectPtr->isSdModeModified(lapisIndex)) {
                    anyLapisStarted = true;
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "hsioTimingPtr -> StartLapisClock (lapisFirstResource = %d)", lapisFirstResource);
                    hsioTimingPtr -> StartLapisClock (lapisFirstResource);
                } // if ((boardRefClockChanged) || ...)
            } // if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource))
        } // for (int boardLapisIndex = 0; ...)
    } //  for (int boardIndex = 0; ...)
    // Step 6: Now that all the instruments Lapis have been written, wait for PLL to lock
    if (anyLapisStarted) {
        // HELP, Niraj : Need to identify whether there is any common delay or not?
//      double endtime = ev_GetTime () + 0.01; // Wait the PLL relock time (10ms)
//      while (ev_GetTime () < endtime) { ;  }
    } // if (anyLapisStarted)

    // Step 7: Start the Home Keep Alive (HKA) for changed HSIO tester channels
    for (int boardIndex = 0; boardIndex < maxPhysicalInstrumentsPerSystem; boardIndex++) {
        int boardFirstResource = HSIOSupport::ConvertBoardIndexToBoardFirstResource (boardIndex);
        bool boardRefClockChanged = hsioTimingPtr -> HasHsioRefClkChanged (boardFirstResource);
        for (int boardLapisIndex = 0; boardLapisIndex < HSIO_NUM_LAPIS_PER_INSTRUMENT; boardLapisIndex++) {
            int lapisIndex = (boardIndex * HSIO_NUM_LAPIS_PER_INSTRUMENT) + boardLapisIndex;
            int lapisFirstResource = HSIOSupport::ConvertSdIndexToSdFirstResource (lapisIndex);
            if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource)) {
                if ((boardRefClockChanged) || (hsioTimingPtr -> HasHsioRatioChanged (lapisFirstResource)) || hsioTimingPtr -> IsHsioLapisLaunchNeeded(lapisIndex)) {
                    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "hsioTimingPtr -> LaunchLapisHKA (lapisFirstResource = %d [lapisIndex = %d])", lapisFirstResource, lapisIndex);
                    hsioTimingPtr -> LaunchLapisHKA (lapisFirstResource);
                    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_30, 0)) {
                        double boardRefClkPeriod = hsioTimingPtr -> GetHsioRefClkPeriod (boardFirstResource);
                        hsioTimingPtr -> LapisDumpRegisters (lapisFirstResource, boardRefClkPeriod);
                        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_30, 0, "\nError status = %d for lapis %d", hsioTimingPtr -> GetFirstError (lapisFirstResource), lapisIndex);
                    } // if (TR_DEBUG (EV_HSIO_DEBUG, BIT_30, 0))
                } // if ((boardRefClockChanged) || ...)
            } // if (hsioTimingPtr -> HasHsioLapisUsed (lapisFirstResource))
        } // for (int boardLapisIndex = 0; ...)
    } //  for (int boardIndex = 0; ...)

    HsioModeSelectPtr->HsioUpdateSdMode();

    // Step 8: Clear the Lapis usage information, so as next load works correctly
    hsioTimingPtr -> ResetLapisUsageArray (false);
    if ((anyRefClockChanged) || (anyLapisChanged) || (anyLapisStarted)) {
        status = hsioTimingPtr -> GetFirstError ();
    } // if ((anyRefClockChanged) || ...)
    return (status);
} // HsioMclExecFuncClockStart ()

// ---------------------------------------------------------------------------

static int
HsioMclExecFuncSyncKeySetup (int param, const utl_IPinML &iPins, double dValue, int modifier)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioMclExecFuncSyncKeySetup (%d, %d, %g, %d)", param, iPins.GetPgid (), dValue, modifier);
    int status = 0;
    // Special handling for COMMA control symbols, for which program both +ve and
    // -ve disparity to SyncWord. For Non-COMMA symbols, only program the +ve
    // disparity to SyncWord.
    int sync_word = (int)dValue;
    int SyncKeyDataP = 0, SyncKeyDataN = 0, SyncKeyMaskP = 0, SyncKeyMaskN = 0;
    bool valid_synckey_p = false, valid_synckey_n = false;
    switch (sync_word) {
        case EV_HSIO_K28_5_VALUE_P:
        case EV_HSIO_K28_5_VALUE_N:
            SyncKeyDataP = EV_HSIO_K28_5_VALUE_P;
            SyncKeyDataN = EV_HSIO_K28_5_VALUE_N;
            SyncKeyMaskP = 0;
            SyncKeyMaskN = 0;
            valid_synckey_p = true;
            valid_synckey_n = true;
            break;
        case EV_HSIO_K28_1_VALUE_P:
        case EV_HSIO_K28_1_VALUE_N:
            SyncKeyDataP = EV_HSIO_K28_1_VALUE_P;
            SyncKeyDataN = EV_HSIO_K28_1_VALUE_N;
            SyncKeyMaskP = 0;
            SyncKeyMaskN = 0;
            valid_synckey_p = true;
            valid_synckey_n = true;
            break;
        case EV_HSIO_K28_7_VALUE_P:
        case EV_HSIO_K28_7_VALUE_N:
            SyncKeyDataP = EV_HSIO_K28_7_VALUE_P;
            SyncKeyDataN = EV_HSIO_K28_7_VALUE_N;
            SyncKeyMaskP = 0;
            SyncKeyMaskN = 0;
            valid_synckey_p = true;
            valid_synckey_n = true;
            break;
        default:
            // Use the only key given by the user
            SyncKeyDataP = sync_word & 0x3FF;
            SyncKeyDataN = 0;
            SyncKeyMaskP = (sync_word >> 16) & 0x3FF;
            SyncKeyMaskN = 0;
            valid_synckey_p = true;
            valid_synckey_n = false;
            break;
    } // switch (sync_word)
    int reg_SSYNCKEY_value = 0x02800000;  // set WE bit for positive and negative sync 
    int reg_SSYNCMSK_value = 0;
    if (valid_synckey_p == true) {
        reg_SSYNCKEY_value |= (0x00C00400 | SyncKeyDataP); // enable positive sync key
        reg_SSYNCMSK_value |= (0x00000400 | SyncKeyMaskP);
    } // if (valid_synckey_p == true)
    if (valid_synckey_n == true) {
        reg_SSYNCKEY_value |= (0x03200000 | (SyncKeyDataN << 11)); // enable negative sync key
        reg_SSYNCMSK_value |= (0x00200000 | (SyncKeyMaskN << 11));
    } // if (valid_synckey_n == true)
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop (iPins, HsioIterator::hsio_resource_grp_4);  // fmt004, one write per rx resource
    while ((resource = Loop.Next ()) != NO_MORE_RESOURCES) {
        evReg.Write (SSYNCKEY, resource, reg_SSYNCKEY_value);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "evR_hsio_syncword_driver - Write (SSYNCKEY, %d, 0x%08x)", resource, reg_SSYNCKEY_value);
        evReg.Write (SSYNCMSK, resource, reg_SSYNCMSK_value);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "evR_hsio_syncword_driver - Write (SSYNCMSK, %d, 0x%08x)", resource, reg_SSYNCMSK_value);
        // Note: At present SMCHSCHTO is programmed here. It could be moved to another place (if requried).
        //       Also programming of 64k is arbit. It needs to be set based on some user input, but do not know what?
        evReg.Write (SMCHSCHTO, resource, 0x00010000);  // defaults to 64k of match search timeout
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "evR_hsio_syncword_driver - Write (SMCHSCHTO, %d, 0x%08x)", resource, 0x00010000);
    } // while ((resource = Loop.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioMclExecFuncSyncKeySetup (...)) = %d", status);
    return (status);
} // HsioMclExecFuncSyncKeySetup ()

// ---------------------------------------------------------------------------

struct hsio_mcl_exec_struct {
    int hsio_param_id;    // parameter enumeration
    int (*mcl_exec_function)(const int param, const utl_IPinML &iPins, const double dValue, const int modifier);
} hsio_mcl_exec_callbacks[HSIO_MCL_MAX_PARAM] = {
    { HSIO_MCL_UNKNOWN_PARAM,            HsioMclExecFuncNoAction       },
    { HSIO_MCL_TIMING_REF_CLK_PARAM,     HsioMclExecFuncRefClkSetup    },
    { HSIO_MCL_TIMING_M_N_SUBRATE_PARAM, HsioMclExecFuncMNSubrateSetup },
    { HSIO_MCL_TIMING_CLK_START_PARAM,   HsioMclExecFuncClockStart     },
    { HSIO_MCL_PINTYPE_SYNCKEY_PARAM,    HsioMclExecFuncSyncKeySetup   }
}; // struct hsio_mcl_exec_struct hsio_mcl_exec_callbacks[]

static int
execute_mcl_function (const int param, const utl_IPinML &iPins, const double dValue, const int modifier)
{
    int status = 0;
    if ((param > HSIO_MCL_UNKNOWN_PARAM) && (param < HSIO_MCL_MAX_PARAM)) {
        // Call the parameter processing driver callback
        status = hsio_mcl_exec_callbacks[param].mcl_exec_function(param, iPins, dValue, modifier);
    } // if ((param > HSIO_MCL_UNKNOWN_PARAM) && ...)
    else {
        // Call the no-action driver callback
        status = hsio_mcl_exec_callbacks[HSIO_MCL_UNKNOWN_PARAM].mcl_exec_function(param, iPins, dValue, modifier);
    } // else part of if ((param > HSIO_MCL_UNKNOWN_PARAM) && ...)
    return (status);
} // execute_mcl_function ()

//-------------------------------------------------------------------------------
// III. Model Interface properties
//-------------------------------------------------------------------------------

class HSIO_PR_TIMING_INTR : public UTL_PROPERTY_STRUCT
{
public:
    HSIO_PR_TIMING_INTR ();
    virtual ~HSIO_PR_TIMING_INTR ();
    void Write (const UTL_GENERIC_STRUCT &value);
};

HSIO_PR_TIMING_INTR::
HSIO_PR_TIMING_INTR() :
    UTL_PROPERTY_STRUCT (UTL::UTL_SERDES_PR_TIMING_INTR,
                         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE |
                                                     UTL_PROPERTY_WITHOUT_READ |
                                                     UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                     UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
    // Intentionally left blank
} // HSIO_PR_TIMING_INTR::HSIO_PR_TIMING_INTR ()

HSIO_PR_TIMING_INTR::
~HSIO_PR_TIMING_INTR()
{
    // Intentionally left blank
} // HSIO_PR_TIMING_INTR::~HSIO_PR_TIMING_INTR ()

void HSIO_PR_TIMING_INTR::
Write (const UTL_GENERIC_STRUCT &value)
{
    bool status = true;
    UTL_PROCESS_INSTRUMENT_ROW_STRUCT &tr_struct = (UTL_PROCESS_INSTRUMENT_ROW_STRUCT &) value;
    // Process the insturment rows of 'tr_struct.Id' waveform compiler
    UTLWFCompilerSupport wfc_support (tr_struct.Id);
    UTL::Expression firstInstExpr = UTL_VOID, firstInstPinExpr = UTL_VOID;
    int HwTypeTx = -1, HwTypeRx = -1;
    HSIO_DRIVER::GetHSIOHWType (HwTypeTx, HwTypeRx);
    intptr_t driver_id = HSIO_DRIVER::GetInstance()->GetDriverID();
    // Get the mclHandle for current waveform compiler
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    int mclHandle = (hsioTimingPtr != NULL) ? hsioTimingPtr->GetMclHandle(tr_struct.Id) : -1;
    int num_instrument_rows = wfc_support.GetNumInstrumentRows ();
    for (int inst_index = 0; inst_index < num_instrument_rows; inst_index++) {
        UTL::Expression instPinExpr = UTL_VOID, instRefClkExpr = UTL_VOID, instRatioExpr = UTL_VOID;
        wfc_support.GetInstumentRowExpr (inst_index, UTLWFCompilerSupport::IR_PINS, instPinExpr);
        if (instPinExpr != UTL_VOID) {
            // If InstrumentRow contains Serdes, add its entries
            PinML inst_PinML = instPinExpr.GetPinValue ();
            utl_IPinML inst_ipins = UTL_GetInternalPinML (inst_PinML);
            HsioIterator HsioIter (inst_ipins, HsioIterator::hsio_resource_grp_32);
            if (HsioIter.NumResources () > 0) {
                wfc_support.GetInstumentRowExpr (inst_index, UTLWFCompilerSupport::IR_HSIO_REFCLK_PERIOD, instRefClkExpr);
                wfc_support.GetInstumentRowExpr (inst_index, UTLWFCompilerSupport::IR_HSIO_M_N_SUBRATE, instRatioExpr);
                if ((instRefClkExpr != UTL_VOID) && (instRatioExpr != UTL_VOID)) {
                    if (firstInstExpr == UTL_VOID) {
                        firstInstExpr = instRefClkExpr;
                        firstInstPinExpr = instPinExpr;
                        // Allocate the mclHandle (if needed)
                        if (mclHandle == -1) {
                            mclHandle = wfc_support.AllocateMclHandle();
                            // Save the mclHandle for current waveform compiler
                            if (hsioTimingPtr != NULL) {
                                hsioTimingPtr->SetMclHandle(tr_struct.Id, mclHandle);
                            }
                        }
                        else {
                            // Clear the mclHandle, before filling it
                            wfc_support.ResetMCL(mclHandle);
                        }
                    } // if (firstInstExpr == UTL_VOID)
                    wfc_support.AddMarkerHardwareCell (mclHandle, HwTypeTx, UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HSIO_MCL_TIMING_REF_CLK_PARAM, instPinExpr, instRefClkExpr, INT_MAX /* = ev_HWCELL_USE_DOUBLE */); // Use double precision in processing reference clock period.
                    wfc_support.AddMarkerHardwareCell (mclHandle, HwTypeTx, UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HSIO_MCL_TIMING_M_N_SUBRATE_PARAM, instPinExpr, instRatioExpr, 0);
                } // if ((instRefClkExpr != UTL_VOID) && ...)
                else {
                    status = false;
                    if (instRefClkExpr == UTL_VOID) {
                        // Error message : Invalid ReferenceClock expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.
                        EV_String errorStr;
                        errorStr.sprintf ("Invalid ReferenceClock expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.");
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    } // if (instRefClkExpr == UTL_VOID)
                    if (instRatioExpr == UTL_VOID) {
                        // Error message : Invalid M/N/SubRate ratio expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.
                        EV_String errorStr;
                        errorStr.sprintf ("Invalid M/N/SubRate ration expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.");
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    } // if (instRatioExpr == UTL_VOID)
                } // else part of if ((instRefClkExpr != UTL_VOID) && ...)
            } // if (HsioIter.NumResources () > 0)
        } // if (instPinExpr != UTL_VOID)
        else {
            status = false;
            // Error message : Invalid InstrumentPins expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.
            EV_String errorStr;
            errorStr.sprintf ("Invalid InstrumentPins expression detected during ProcessInstrumentPeriods () of the Waveform Compiler.");
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        } // if (instPinExpr == UTL_VOID)
    } // for (int inst_index = 0; ...)
    // If there were any instrument row MCL entries added above, add one last entry which will start all the HSIO instruments together
    if (firstInstExpr != UTL_VOID) {
        wfc_support.AddMarkerHardwareCell (mclHandle, HwTypeTx, UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HSIO_MCL_TIMING_CLK_START_PARAM, firstInstPinExpr, firstInstExpr, 0);
    } // if (firstInstExpr != UTL_VOID)
    // Update the return result for notifying the generic driver of status information
    tr_struct.Result &= status;
} // HSIO_PR_TIMING_INTR::Write ()

// ---------------------------------------------------------------------------

class HSIO_PR_TIMING_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_TIMING_MCL_EXEC () :
        UTL_PROPERTY_STRUCT_PINML (UTL::UTL_SERDES_PR_TIMING_MCL_EXEC,
                                   UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE))
    { /* Intentionally left blank */ };
    virtual ~HSIO_PR_TIMING_MCL_EXEC () { /* Intentionally left blank */ };
    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
}; // class HSIO_PR_TIMING_MCL_EXEC

void HSIO_PR_TIMING_MCL_EXEC::
Write (const utl_IPinML &ipins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &)value;
    if (mcl_struct.Value.GetDataConfig () == SV_SCALAR_S) {
        double fval =  mcl_struct.Value.GetScalarValue ();
        execute_mcl_function (mcl_struct.Id, ipins, fval, mcl_struct.Modifier);
    } // if (mcl_struct.Value.GetDataConfig () == SV_SCALAR_S)
    else {
        Sites saved_sites = ActiveSites;
        for (SiteIter iter = ActiveSites.Begin (); !iter.End (); ++iter) {
            RunTime.SetActiveSites (*iter);
            double fval =  mcl_struct.Value[*iter];
            execute_mcl_function (mcl_struct.Id, ipins, fval, mcl_struct.Modifier);
        } // for (SiteIter iter = ActiveSites.Begin (); ...)
        RunTime.SetActiveSites (saved_sites);
    } // else part of if (mcl_struct.Value.GetDataConfig () == SV_SCALAR_S)
} // HSIO_PR_TIMING_MCL_EXEC::Write ()

//-------------------------------------------------------------------------------
// HSIO_RD_PIN_STATUS()
class HSIO_RD_PIN_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_RD_PIN_STATUS ();
    virtual ~HSIO_RD_PIN_STATUS ();
    void Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value);
}; // class HSIO_RD_PIN_STATUS


HSIO_RD_PIN_STATUS::HSIO_RD_PIN_STATUS () :
    UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_RD_PIN_STATUS,
                               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                           UTL_PROPERTY_WITHOUT_VALIDATE |
                                                           UTL_PROPERTY_WITHOUT_CACHE |
                                                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                           UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
    // Intentionally kept blank
} // HSIO_RD_PIN_STATUS::HSIO_RD_PIN_STATUS ()


HSIO_RD_PIN_STATUS::~HSIO_RD_PIN_STATUS ()
{
    // Intentionally kept blank
} // HSIO_RD_PIN_STATUS::~HSIO_RD_PIN_STATUS ()

void
HSIO_RD_PIN_STATUS::Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value)
{
    UTL_SERDES_PIN_STATUS_STRUCT &pin_status_struct = (UTL_SERDES_PIN_STATUS_STRUCT &)value;
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance ();
    if (HsioCtrl == NULL) return;
    // Fill pin_status_struct.Coupling, .VComActive, .PpmuActive
    utl_IPinMLIter iPinIter;
    utl_IRWBoolM1DIter couplingStatusDataIter (pin_status_struct.Coupling, iPinIter);
    utl_IRWBoolM1DIter vcomStatusDataIter (pin_status_struct.VComActive, iPinIter);
    utl_IRWBoolM1DIter ppmuStatusDataIter (pin_status_struct.PpmuActive, iPinIter);
    for (iPinIter = iPins.Begin (); !iPinIter.End (); iPinIter++) {
        int normResource = (*iPinIter).GetInstance ();
        bool pin_coupling = HsioCtrl -> StateMachine.GetHsioDcRelayStatus (normResource);
        (*couplingStatusDataIter) = pin_coupling;
        bool pin_vcom_status = HsioCtrl -> StateMachine.HSIOVComActState (normResource);
        (*vcomStatusDataIter) = pin_vcom_status;
        bool pin_ppmu_status = HsioCtrl -> StateMachine.HSIOPPmuActState (normResource);
        (*ppmuStatusDataIter) = pin_ppmu_status;
        StringS name = SequenceExecutedPropertyPtr -> GetCache (normResource);
        pin_status_struct.SequenceExecuted[(*iPinIter).GetSite()][(*iPinIter).GetPinIndex()] = name;
    } // for (iPinIter = iPins.Begin (); ...)
} // HSIO_RD_PIN_STATUS::Read ()

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HSIO_PR_SEQUENCE_EXECUTED::SetExecutedSequenceCache (const utl_IPinML& iPins, const char* name)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_SEQUENCE_EXECUTED::SetExecutedSequenceCache ()");
    HsioIterator ResIter (iPins, HsioIterator::hsio_resource_grp_1);
    int resource = NO_MORE_RESOURCES;
    while ((resource = ResIter.Next()) != NO_MORE_RESOURCES) {
        int resInstance = ResIter.GetInstance();
        // Set the cache on the resource and it's mate
        SequenceExecutedPropertyPtr -> SetCache (resInstance, name);
        SequenceExecutedPropertyPtr -> SetCache ((resInstance ^ 0x01), name);
    } // while ((resource = ResIter.Next()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_PR_SEQUENCE_EXECUTED::SetExecutedSequenceCache ()");
}// HSIO_PR_SEQUENCE_EXECUTED::SetExecutedSequenceCache()

// ---------------------------------------------------------------------------

class HSIO_PR_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    HSIO_PR_SS_TASK () :
        UTL_PROPERTY_STRUCT (UTL::UTL_SERDES_PR_SS_TASK,
                                   UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    { /* Intentionally left blank */ };
    virtual ~HSIO_PR_SS_TASK () { /* Intentionally left blank */ };
    void Write(const UTL_GENERIC_STRUCT &value);
}; // class HSIO_PR_SS_TASK

void HSIO_PR_SS_TASK::
Write (const UTL_GENERIC_STRUCT &value)
{   // unconditionally returning true without processing stored state
    UTL_SS_TASK_STRUCT &st = (UTL_SS_TASK_STRUCT &)value;
    st.SetResult(true);
} // HSIO_PR_SS_TASK::Write ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void HSIO_DRIVER::InitializeMisc()
{
    propMgr = GetPropertyManager();

    // I.  Structure Proporties
    RegisterProperty(new HSIO_PINTYPE_INTERPRETER());
    RegisterProperty(new HSIO_PR_LVL_MCL_EXEC());
    // II.  Individual Properties.
    RegisterProperty (TimeoutPropertyPtr          = new HSIO_PR_TIMEOUT (maxResourcesPerModule));
    RegisterProperty (SequenceExecutedPropertyPtr = new HSIO_PR_SEQUENCE_EXECUTED(maxResourcesPerModule));
    RegisterProperty (                              new HSIO_PR_RD_STATUS_CODE (maxResourcesPerModule));
    RegisterProperty (                              new HSIO_PR_RD_ALARMS (maxResourcesPerModule));
    RegisterProperty (                              new HSIO_PR_RD_FAIL_COUNTER (maxResourcesPerModule));
    RegisterProperty (                              new HSIO_PR_INITIALIZE(maxResourcesPerModule));

    // III. Model Interface properties
    RegisterProperty (new HSIO_PR_TIMING_INTR ());
    RegisterProperty (new HSIO_PR_TIMING_MCL_EXEC ());
    RegisterProperty(new HSIO_RD_PIN_STATUS());
    RegisterProperty (new HSIO_PR_SS_TASK ());

    if (TimeoutPropertyPtr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Internal error : Invalid hsio timeout property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (TimeoutPropertyPtr == NULL)
    if (SequenceExecutedPropertyPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Internal error : Invalid hsio sequence executed property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (SequenceExecutedPropertyPtr == NULL)

} // HSIO_DRIVER::InitializeMisc()


//-----------------------------------------------------------------------------------------------------
//---------------------------                   Wait                       ----------------------------
//-----------------------------------------------------------------------------------------------------
//class UTL_HSIO_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
//{
//   public:
//      UTL_HSIO_PR_WAIT (UTL_SERDES_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
//         : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, 8 /*UTL_HSIO_MAX_CHANNELS_PER_BOARD*/, FALSE ) {}
//
//      void Read (const utl_IPinML& pins, BoolM1D& value);
//};
//}  //namespace
//
//void UTL_HSIO_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
//{
//}
//
//
//
//=========================================================================================================================//
// UNISON GDT CLASS
//=========================================================================================================================//
//
//-------------------------------------------------------------------------------------------------
// Class used to create the HSIO GDT panels and enumerations.
//-------------------------------------------------------------------------------------------------
//class HSIO_GDT_Instrument : public UTL_SERDES_GDT_Instrument
//{
//   public:
//      HSIO_GDT_Instrument( int hw_type ) : UTL_SERDES_GDT_Instrument( hw_type )
//      {
//         // printf( "\n *****     Created HSIO_GDT_Instrument : hardware type %d\n", hw_type );
//      }
//
//      ~HSIO_GDT_Instrument()
//      { }
//
//      virtual void InitializeSpecific( void );
//};
