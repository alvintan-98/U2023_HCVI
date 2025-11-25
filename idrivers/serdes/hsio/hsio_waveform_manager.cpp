#include "hsio.h"
#include "include/primitives.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include <HsioIterator.h>
#include "hsio_utilities.h"
#include "hsio_waveform_manager.h"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ------------------------------------------------------------------------------
// Static pointers to manager instances
// ------------------------------------------------------------------------------
extern UTL_WAVEFORM_MANAGER *serdesWMPtr; // Defined / initialized in hsio_driver.cpp
extern HSIO_WAVEFORM_MANAGER *hsioWMPtr; // Defined / initialized in hsio_driver.cpp
extern HSIO_SEQUENCE_MANAGER *hsioSMPtr; // Defined / initialized in hsio_driver.cpp

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_WAVEFORM::HSIO_WAVEFORM(const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource) :
    _waveformName((const char *) waveformName),
    _dataSource(dataSource)
{
    // Intentionally kept blank
} // HSIO_WAVEFORM::HSIO_WAVEFORM ()

HSIO_WAVEFORM::HSIO_WAVEFORM(const StringS &waveformName) :
    _waveformName((const char *) waveformName),
    _dataSource(HSIO_DATA_SOURCE_UNDEFINED)
{
    // Intentionally kept blank
} // HSIO_WAVEFORM::HSIO_WAVEFORM ()

// ---------------------------------------------------------------------------

HSIO_WAVEFORM::~HSIO_WAVEFORM()
{
    // Intentionally kept blank
} // HSIO_WAVEFORM::~HSIO_WAVEFORM ()

// ---------------------------------------------------------------------------

const char *HSIO_WAVEFORM::getName() const
{
    return (_waveformName.c_str());
} // HSIO_WAVEFORM::getName ()

// ---------------------------------------------------------------------------

const UTL::PinML HSIO_WAVEFORM::getPins() const
{
    UTL::PinML emptyPins;
    UTL_WAVEFORM* waveform = serdesWMPtr -> FindWaveform (getName());
    if (waveform != NULL) {
        UTL_WAVEFORM_TYPE wfType = waveform -> GetType ();
        if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
            UTL_SERDES_DATASET *serdesDatasetPtr = getSerdesDataset();
            return (serdesDatasetPtr -> GetPins());
        }
        else {
            UTL_SERDES_WAVEFORM *serdesWaveformPtr = getSerdesWaveform();
            return (serdesWaveformPtr -> GetPins());
        } // if (serdesWaveform != NULL)
    } // if (waveform != NULL)
    return (emptyPins);
//    UTL_SERDES_WAVEFORM *serdesWaveformPtr = getSerdesWaveform();
//    return (serdesWaveformPtr -> GetPins());
} // HSIO_WAVEFORM::getPins ()

// ---------------------------------------------------------------------------

const unsigned int HSIO_WAVEFORM::getNumSymbols() const
{
    UTL_WAVEFORM* waveform = serdesWMPtr -> FindWaveform (getName());
    if (waveform != NULL) {
        UTL_WAVEFORM_TYPE wfType = waveform -> GetType ();
        if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
            UTL_SERDES_DATASET *serdesDatasetPtr = getSerdesDataset();
            return (serdesDatasetPtr -> GetNumSymbols());
        }
        else {
            UTL_SERDES_WAVEFORM *serdesWaveformPtr = getSerdesWaveform();
            return (serdesWaveformPtr -> GetNumSymbols());
        } // if (serdesWaveform != NULL)
    } // if (waveform != NULL)
    return (0);
} // HSIO_WAVEFORM::getNumSymbols ()

// ---------------------------------------------------------------------------

void HSIO_WAVEFORM::setWaveformDataPatId(int /* patId */)
{
    // Intentionally kept blank
    // Overwritten by derived class (if needed)
} // HSIO_WAVEFORM::setWaveformDataPatId ()

// ---------------------------------------------------------------------------

int HSIO_WAVEFORM::getWaveformDataPatId() const
{
    // Overwritten by derived class (if needed)
    return (-1);
} // HSIO_WAVEFORM::getWaveformDataPatId ()

// ---------------------------------------------------------------------------

void HSIO_WAVEFORM::setWaveformDataAddress(int /* addr */)
{
    // Intentionally kept blank
    // Overwritten by derived class (if needed)
} // HSIO_WAVEFORM::setWaveformDataAddress ()

// ---------------------------------------------------------------------------

int HSIO_WAVEFORM::getWaveformDataAddress() const
{
    // Overwritten by derived class (if needed)
    return (-1);
} // HSIO_WAVEFORM::getWaveformDataAddress ()

// ---------------------------------------------------------------------------

UTL_SERDES_WAVEFORM *HSIO_WAVEFORM::getSerdesWaveform(bool ReportError) const
{
    // Ensure waveform with given name exists, if not give error based on ReportError flag
    UTL_SERDES_WAVEFORM *serdesWaveformPtr = FindSerdesWaveform(serdesWMPtr, getName(), ReportError);
    return (serdesWaveformPtr);
} // HSIO_WAVEFORM::getSerdesWaveform ()

// ---------------------------------------------------------------------------

UTL_SERDES_DATASET *HSIO_WAVEFORM::getSerdesDataset(bool ReportError) const
{
    // Ensure waveform with given name exists, if not give error based on ReportError flag
    UTL_SERDES_DATASET *serdesDatasetPtr = FindSerdesDataset(serdesWMPtr, getName(), ReportError);
    return (serdesDatasetPtr);
} // HSIO_WAVEFORM::getSerdesDataset ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_SEND_WAVEFORM::HSIO_SEND_WAVEFORM(const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource) :
    HSIO_WAVEFORM(waveformName, dataSource), _waveformDataPatId(-1), _waveformDataAddr(-1)
{
    // Intentionally kept blank
} // HSIO_SEND_WAVEFORM::HSIO_SEND_WAVEFORM ()

HSIO_SEND_WAVEFORM::HSIO_SEND_WAVEFORM(const StringS &waveformName) :
    HSIO_WAVEFORM(waveformName), _waveformDataPatId(-1), _waveformDataAddr(-1)
{
    // Intentionally kept blank
} // HSIO_SEND_WAVEFORM::HSIO_SEND_WAVEFORM ()

// ---------------------------------------------------------------------------

HSIO_SEND_WAVEFORM::~HSIO_SEND_WAVEFORM()
{
    if (_waveformDataPatId > 0) {
        if (getDataSourceType() == HSIO_DATA_SOURCE_TYPE_SDRAM) {
            if (HSIOSupport::DeletePattern(HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, _waveformDataPatId) == true) {
                _waveformDataPatId = -1;
                _waveformDataAddr = -1;
            } // if (HSIOSupport::DeletePattern (...))
        } // if (_dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM)
        else if (getDataSourceType() == HSIO_DATA_SOURCE_TYPE_BRAM) {
            if (HSIOSupport::DeletePattern(HSIO_TX_BRAM_PIN_MEMORY_MANAGER, _waveformDataPatId) == true) {
                _waveformDataPatId = -1;
                _waveformDataAddr = -1;
            } // if (HSIOSupport::DeletePattern (...))
        } // if (_dataSource == HSIO_DATA_SOURCE_TYPE_BRAM)
    } // if (_waveformDataPatId > 0)
} // HSIO_SEND_WAVEFORM::~HSIO_SEND_WAVEFORM ()

// ---------------------------------------------------------------------------

void HSIO_SEND_WAVEFORM::setWaveformDataPatId(int patId)
{
    _waveformDataPatId = patId;
} // HSIO_SEND_WAVEFORM::setWaveformDataPatId ()

// ---------------------------------------------------------------------------

int HSIO_SEND_WAVEFORM::getWaveformDataPatId() const
{
    return (_waveformDataPatId);
} // HSIO_SEND_WAVEFORM::getWaveformDataPatId ()

// ---------------------------------------------------------------------------

void HSIO_SEND_WAVEFORM::setWaveformDataAddress(int addr)
{
    _waveformDataAddr = addr;
} // HSIO_SEND_WAVEFORM::setWaveformDataAddress ()

// ---------------------------------------------------------------------------

int HSIO_SEND_WAVEFORM::getWaveformDataAddress() const
{
    return (_waveformDataAddr);
} // HSIO_SEND_WAVEFORM::getWaveformDataAddress ()

// ---------------------------------------------------------------------------

void HSIO_SEND_WAVEFORM::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "Start of HSIO_SEND_WAVEFORM::debugDump ()\n");
    fprintf(fp, "    this = %p\n", this);
    fprintf(fp, "    _waveformDataPatId = %d\n", _waveformDataPatId);
    fprintf(fp, "    _waveformDataAddr = %d (0x%08x)\n", _waveformDataAddr, _waveformDataAddr);
    fprintf(fp, "End of HSIO_SEND_WAVEFORM::debugDump ()\n");
} // HSIO_SEND_WAVEFORM::debugDump ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_CAPTURE_WAVEFORM::HSIO_CAPTURE_WAVEFORM(const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource) :
    HSIO_WAVEFORM(waveformName, dataSource), _waveformDataPatId(-1), _waveformDataAddr(-1)
{
    // Intentionally kept blank
} // HSIO_SEND_WAVEFORM::HSIO_SEND_WAVEFORM ()
HSIO_CAPTURE_WAVEFORM::HSIO_CAPTURE_WAVEFORM(const StringS &waveformName) :
    HSIO_WAVEFORM(waveformName), _waveformDataPatId(-1), _waveformDataAddr(-1)
{
    // Intentionally kept blank
} // HSIO_CAPTURE_WAVEFORM::HSIO_CAPTURE_WAVEFORM ()

// ---------------------------------------------------------------------------

HSIO_CAPTURE_WAVEFORM::~HSIO_CAPTURE_WAVEFORM()
{
    if (_waveformDataPatId > 0) {
        if (getDataSourceType() == HSIO_DATA_SOURCE_TYPE_SDRAM) {
            if (HSIOSupport::DeletePattern(HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, _waveformDataPatId) == true) {
                _waveformDataPatId = -1;
                _waveformDataAddr = -1;
            } // if (HSIOSupport::DeletePattern (...))
        } // if (_dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM)
        else if (getDataSourceType() == HSIO_DATA_SOURCE_TYPE_BRAM) {
            if (HSIOSupport::DeletePattern(HSIO_RX_BRAM_PIN_MEMORY_MANAGER, _waveformDataPatId) == true) {
                _waveformDataPatId = -1;
                _waveformDataAddr = -1;
            } // if (HSIOSupport::DeletePattern (...))
        } // if (_dataSource == HSIO_DATA_SOURCE_TYPE_BRAM)
    } // if (_waveformDataPatId > 0)
} // HSIO_CAPTURE_WAVEFORM::~HSIO_CAPTURE_WAVEFORM ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_WAVEFORM::setWaveformDataPatId(int patId)
{
    _waveformDataPatId = patId;
} // HSIO_CAPTURE_WAVEFORM::setWaveformDataPatId ()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_WAVEFORM::getWaveformDataPatId() const
{
    return (_waveformDataPatId);
} // HSIO_CAPTURE_WAVEFORM::getWaveformDataPatId ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_WAVEFORM::setWaveformDataAddress(int addr)
{
    _waveformDataAddr = addr;
} // HSIO_CAPTURE_WAVEFORM::setWaveformDataAddress ()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_WAVEFORM::getWaveformDataAddress() const
{
    return (_waveformDataAddr);
} // HSIO_CAPTURE_WAVEFORM::getWaveformDataAddress ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_WAVEFORM::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "Start of HSIO_CAPTURE_WAVEFORM::debugDump ()\n");
    fprintf(fp, "    this = %p\n", this);
    fprintf(fp, "    _waveformDataPatId = %d\n", _waveformDataPatId);
    fprintf(fp, "    _waveformDataAddr = %d (0x%08x)\n", _waveformDataAddr, _waveformDataAddr);
    fprintf(fp, "End of HSIO_CAPTURE_WAVEFORM::debugDump ()\n");
} // HSIO_CAPTURE_WAVEFORM::debugDump ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_WAVEFORM_MANAGER *HSIO_WAVEFORM_MANAGER::_instance = NULL; // static singleton pointer

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_WAVEFORM_MANAGER::HSIO_WAVEFORM_MANAGER() :
    _waveforms()
{
    // Intentionally kept blank
} // HSIO_WAVEFORM_MANAGER::HSIO_WAVEFORM_MANAGER ()

// ---------------------------------------------------------------------------

HSIO_WAVEFORM_MANAGER::~HSIO_WAVEFORM_MANAGER()
{
    removeAllWaveforms();
} // HSIO_WAVEFORM_MANAGER::~HSIO_WAVEFORM_MANAGER ()

// ---------------------------------------------------------------------------

// static method to returns singleton instance
HSIO_WAVEFORM_MANAGER *HSIO_WAVEFORM_MANAGER::getInstance()
{
    if (HSIO_WAVEFORM_MANAGER::_instance == NULL) {
        HSIO_WAVEFORM_MANAGER::_instance = new HSIO_WAVEFORM_MANAGER();
    } // if (HSIO_WAVEFORM_MANAGER::_instance == NULL)
    return (HSIO_WAVEFORM_MANAGER::_instance);
} // HSIO_WAVEFORM_MANAGER::getInstance ()

// ---------------------------------------------------------------------------

void HSIO_WAVEFORM_MANAGER::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "Start of HSIO_WAVEFORM_MANAGER::debugDump ()\n");
    // dump all the waveforms submitted to the waveform manager
    for (HSIO_WAVEFORM_Map::const_iterator itr = _waveforms.begin(); itr != _waveforms.end(); ++itr) {
        (itr -> second) -> debugDump(fp, indent);
    } // for (HSIO_WAVEFORM_Map::const_iterator itr = _waveforms.begin (); ...)
    fprintf(fp, "End of HSIO_WAVEFORM_MANAGER::debugDump ()\n");
} // HSIO_WAVEFORM_MANAGER::debugDump ()

// ---------------------------------------------------------------------------

HSIO_WAVEFORM *HSIO_WAVEFORM_MANAGER::addSendWaveform(const StringS &waveformName, const UnsignedM2D &dataArray, HsioMemoryType memoryType)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::addSendWaveform (waveformName = %s, dataArray, memoryType = %d)", (const char *)(waveformName), memoryType);
    const char *name = (const char *) waveformName;
    if ((name == NULL) || (strlen(name) == 0))
        return (NULL);

    // if a waveform with this name already exists, delete it
    HSIO_WAVEFORM_Map::iterator itr = _waveforms.find(name);
    if (itr != _waveforms.end()) {
        delete (itr -> second);
        _waveforms.erase(itr);
    } // if (itr != _waveforms.end ())

    HSIO_DATA_SOURCE_TYPE dataSource;
    bool fromTop = true;  // This means start allocating from the Top (or end) of Memory to cache our waveform
    if (memoryType == HSIO_TX_SDRAM_PIN_MEMORY_MANAGER)
        dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
    else if (memoryType == HSIO_TX_BRAM_PIN_MEMORY_MANAGER) {
        dataSource = HSIO_DATA_SOURCE_TYPE_BRAM;
        fromTop = false;
    }
    // add new one
    HSIO_WAVEFORM *waveform = new HSIO_SEND_WAVEFORM(waveformName, dataSource);

    if (waveform == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addSendWaveform (...) : (waveform == NULL)");
        EV_String errorStr;
        errorStr.sprintf("Failed to create waveform %s.", name);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (waveform == NULL)

    const UTL::PinML pins = waveform -> getPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(utl_HWAttr(HSIO_DRIVER::GetHSIOHWTypes()));

    if (memoryType != HSIO_MAX_MEMORY_MANAGER) {
        // We have some memory to allocate
        int symbolCount = waveform -> getNumSymbols ();
        if (symbolCount > 0) {
            // allocate pattern memory
            int temp_waveformDataPatId = HSIOSupport::AllocatePattern (memoryType, pins, symbolCount >> 1, HSIO_PT_NO_PMID, fromTop, 4);
            if (temp_waveformDataPatId > 0) {
                waveform -> setWaveformDataPatId (temp_waveformDataPatId);
                int temp_waveformDataAddr = HSIOSupport::GetPidAddr (memoryType, temp_waveformDataPatId);
                waveform -> setWaveformDataAddress (temp_waveformDataAddr);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::addSendWaveform (...): waveform -> setWaveformDataPatId (patId = %d), waveform -> setWaveformDataAddress (addr = %d, 0x%08x)", temp_waveformDataPatId, temp_waveformDataAddr, temp_waveformDataAddr);
            } // if (temp_waveformDataPatId > 0)
            else {
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addSendWaveform (): AllocatePattern (HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, ...) = %d", temp_waveformDataPatId);
                delete waveform;
                EV_String errorStr;
                errorStr.sprintf ("Failed to allocate memory of size %d for waveform '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", symbolCount, name);
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (NULL);
            } // else part of if (temp_waveformDataPatId > 0)

            // load the dataArray in hardware
            UnsignedM2D data = dataArray;
            HsioIterator HsioChanIter (iPins, HsioIterator::hsio_resource_grp_2_tx, ACTIVE_SITES);
            int tChan = NO_MORE_RESOURCES;
            while ((tChan = HsioChanIter.Next ()) != NO_MORE_RESOURCES) {
              UTL::SITE siteIndex = HsioChanIter.GetSite ();
              const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec ();
              unsigned int *startDataPerSitePtr = NULL, *endDataPerSitePtr = NULL;
              int pinIndex = pinSRec->GetPinIndex ();
              data[siteIndex][pinIndex].GetPointers (startDataPerSitePtr, endDataPerSitePtr);
              TR_DEBUG5 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::addSendWaveform (...): HsioUtilities::loadMasterWaveform (pins, SDRAM, addr = %d (0x%08x), array = 0x%08x (for site %d), numDualSymbols = %d)",
                         waveform -> getWaveformDataAddress (), waveform -> getWaveformDataAddress (), startDataPerSitePtr, siteIndex, (symbolCount >> 1));
              // call hsio pattern loader to load master copy to HW
              HsioUtilities::loadMasterWaveform(tChan,                                // const int &resource,
                                                memoryType,                           // HsioMemoryType memType,
                                                waveform -> getWaveformDataAddress(), // const int memAddr,
                                                startDataPerSitePtr,                  // const unsigned int *dualSymbolsArray,
                                                (symbolCount >> 1));                   // const int numDualSymbols,
            } // while ((tChan = HsioChanIter.Next ()) != NO_MORE_RESOURCES)
        } // if (symbolCount > 0)
    } //     if (memoryType != HSIO_MAX_MEMORY_MANAGER)
    // Add the new waveform to the hash
    _waveforms[name] = waveform;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::addSendWaveform (...) = 0x%08x", waveform);
    return (waveform);
} // HSIO_WAVEFORM_MANAGER::addSendWaveform ()

// ---------------------------------------------------------------------------
//   Used for adding Mask waveforms
HSIO_WAVEFORM *HSIO_WAVEFORM_MANAGER::addCaptureWaveform(const StringS &waveformName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::addCaptureWaveform (name = %s)", (const char *)(waveformName));
    const char *name = (const char *) waveformName;
    if ((name == NULL) || (strlen(name) == 0))
        return (NULL);

    // if a waveform with this name already exists, delete it
    HSIO_WAVEFORM_Map::iterator itr = _waveforms.find((const char *) waveformName);
    if (itr != _waveforms.end()) {
        delete (itr -> second);
        _waveforms.erase(itr);
    } // if (itr != _waveforms.end ())

    // add new one
    HSIO_WAVEFORM *waveform = new HSIO_CAPTURE_WAVEFORM(name);
    if (waveform == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): (waveform == NULL)");
        EV_String errorStr;
        errorStr.sprintf("Failed to create waveform %s.", name);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (waveform == NULL)

    _waveforms[name] = waveform;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...) = 0x%08x", waveform);
    return (waveform);
} // HSIO_WAVEFORM_MANAGER::addCaptureWaveform ()

// ---------------------------------------------------------------------------
//   Used for adding Acquire waveforms
HSIO_WAVEFORM *HSIO_WAVEFORM_MANAGER::addCaptureWaveform(const StringS &waveformName, HsioMemoryType memoryType)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::addCaptureWaveform (name = %s, memoryType = %d)", (const char *)(waveformName), memoryType);
    const char *name = (const char *) waveformName;
    if ((name == NULL) || (strlen(name) == 0))
        return (NULL);

    // if a waveform with this name already exists, delete it
    HSIO_WAVEFORM_Map::iterator itr = _waveforms.find((const char *) waveformName);
    if (itr != _waveforms.end()) {
        delete (itr -> second);
        _waveforms.erase(itr);
    } // if (itr != _waveforms.end ())

    HSIO_DATA_SOURCE_TYPE dataSource;
    if (memoryType == HSIO_RX_SDRAM_PIN_MEMORY_MANAGER)
        dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
    else if (memoryType == HSIO_RX_BRAM_PIN_MEMORY_MANAGER)
        dataSource = HSIO_DATA_SOURCE_TYPE_BRAM;

    // add new one
    HSIO_WAVEFORM *waveform = new HSIO_CAPTURE_WAVEFORM(waveformName, dataSource);
    if (waveform == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): (waveform == NULL)");
        EV_String errorStr;
        errorStr.sprintf("Failed to create waveform %s.", name);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (waveform == NULL)

    if (memoryType == HSIO_RX_BRAM_PIN_MEMORY_MANAGER) {
        // We have some memory to allocate
        int symbolCount = waveform -> getNumSymbols ();
        if (symbolCount > 0) {
            // allocate pattern memory
            const UTL::PinML pins = waveform -> getPins();
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(utl_HWAttr(HSIO_DRIVER::GetHSIOHWTypes()));
            int temp_waveformDataPatId = HSIOSupport::AllocatePattern (memoryType, pins, symbolCount >> 1, HSIO_PT_NO_PMID, false, 4);
            if (temp_waveformDataPatId > 0) {
                waveform -> setWaveformDataPatId (temp_waveformDataPatId);
                int temp_waveformDataAddr = HSIOSupport::GetPidAddr (memoryType, temp_waveformDataPatId);
                waveform -> setWaveformDataAddress (temp_waveformDataAddr);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): waveform -> setWaveformDataPatId (patId = %d), waveform -> setWaveformDataAddress (addr = %d, 0x%08x)", temp_waveformDataPatId, temp_waveformDataAddr, temp_waveformDataAddr);
            } // if (temp_waveformDataPatId > 0)
            else {
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addCaptureWaveform (): AllocatePattern (...) = %d", temp_waveformDataPatId);
                delete waveform;
                EV_String errorStr;
                errorStr.sprintf ("Failed to allocate memory of size %d for waveform '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", symbolCount, name);
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (NULL);
            } // else part of if (temp_waveformDataPatId > 0)
        } // if (symbolCount > 0)
    } //     if (memoryType != HSIO_MAX_MEMORY_MANAGER)
    _waveforms[name] = waveform;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...) = 0x%08x", waveform);
    return (waveform);
} // HSIO_WAVEFORM_MANAGER::addCaptureWaveform ()

// ---------------------------------------------------------------------------
//   Used for adding Compare waveforms
HSIO_WAVEFORM *HSIO_WAVEFORM_MANAGER::addCaptureWaveform(const StringS &waveformName, const UnsignedM2D &expectArray, HsioMemoryType memoryType)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::addCaptureWaveform (name = %s, expectArray, memoryType = %d)", (const char *)(waveformName), memoryType);
    const char *name = (const char *) waveformName;
    if ((name == NULL) || (strlen(name) == 0))
        return (NULL);

    // if a waveform with this name already exists, delete it
    HSIO_WAVEFORM_Map::iterator itr = _waveforms.find((const char *) waveformName);
    if (itr != _waveforms.end()) {
        delete (itr -> second);
        _waveforms.erase(itr);
    } // if (itr != _waveforms.end ())

    HSIO_DATA_SOURCE_TYPE dataSource;
    bool fromTop = true;  // This means start allocating from the Top (or end) of Memory to cache our waveform
    if (memoryType == HSIO_RX_SDRAM_PIN_MEMORY_MANAGER)
        dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
    else if (memoryType == HSIO_RX_BRAM_PIN_MEMORY_MANAGER) {
        dataSource = HSIO_DATA_SOURCE_TYPE_BRAM;
        fromTop = false;
    }

    // add new one
    HSIO_WAVEFORM *waveform = new HSIO_CAPTURE_WAVEFORM(waveformName, dataSource);
    if (waveform == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): (waveform == NULL)");
        EV_String errorStr;
        errorStr.sprintf("Failed to create waveform %s.", name);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (waveform == NULL)

    if (memoryType != HSIO_MAX_MEMORY_MANAGER) {
        // We have some memory to allocate
        int symbolCount = waveform -> getNumSymbols ();
        if (symbolCount > 0) {
            // allocate pattern memory
            const UTL::PinML pins = waveform -> getPins();
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(utl_HWAttr(HSIO_DRIVER::GetHSIOHWTypes()));
            int temp_waveformDataPatId = HSIOSupport::AllocatePattern (memoryType, pins, symbolCount >> 1, HSIO_PT_NO_PMID, fromTop, 4);
            if (temp_waveformDataPatId > 0) {
                waveform -> setWaveformDataPatId (temp_waveformDataPatId);
                int temp_waveformDataAddr = HSIOSupport::GetPidAddr (memoryType, temp_waveformDataPatId);
                waveform -> setWaveformDataAddress (temp_waveformDataAddr);
                TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): waveform -> setWaveformDataPatId (patId = %d), waveform -> setWaveformDataAddress (addr = %d, 0x%08x)", temp_waveformDataPatId, temp_waveformDataAddr, temp_waveformDataAddr);
            } // if (temp_waveformDataPatId > 0)
            else {
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_WAVEFORM_MANAGER::addCaptureWaveform (): AllocatePattern (...) = %d", temp_waveformDataPatId);
                delete waveform;
                EV_String errorStr;
                errorStr.sprintf ("Failed to allocate memory of size %d for waveform '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", symbolCount, name);
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (NULL);
            } // else part of if (temp_waveformDataPatId > 0)

            // load the dataArray in hardware
            UnsignedM2D data = expectArray;
            HsioIterator HsioChanIter (iPins, HsioIterator::hsio_resource_grp_2_rx, ACTIVE_SITES);
            int tChan = NO_MORE_RESOURCES;
            while ((tChan = HsioChanIter.Next ()) != NO_MORE_RESOURCES) {
              UTL::SITE siteIndex = HsioChanIter.GetSite ();
              const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec ();
              unsigned int *startDataPerSitePtr = NULL, *endDataPerSitePtr = NULL;
              int pinIndex = pinSRec->GetPinIndex ();
              data[siteIndex][pinIndex].GetPointers (startDataPerSitePtr, endDataPerSitePtr);
              TR_DEBUG5 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...): HsioUtilities::loadMasterWaveform (pins, SDRAM, addr = %d (0x%08x), array = 0x%08x (for site %d), numDualSymbols = %d)",
                         waveform -> getWaveformDataAddress (), waveform -> getWaveformDataAddress (), startDataPerSitePtr, siteIndex, (symbolCount >> 1));
              // call hsio pattern loader to load master copy to HW
              HsioUtilities::loadMasterWaveform(tChan,                                // const int &resource,
                                                memoryType,                           // HsioMemoryType memType,
                                                waveform -> getWaveformDataAddress(), // const int memAddr,
                                                startDataPerSitePtr,                  // const unsigned int *dualSymbolsArray,
                                                (symbolCount >> 1));                  // const int numDualSymbols,
            } // while ((tChan = HsioChanIter.Next ()) != NO_MORE_RESOURCES)
        } // if (symbolCount > 0)
    } //     if (memoryType != HSIO_MAX_MEMORY_MANAGER)
    _waveforms[name] = waveform;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::addCaptureWaveform (...) = 0x%08x", waveform);
    return (waveform);
} // HSIO_WAVEFORM_MANAGER::addCaptureWaveform ()

// ---------------------------------------------------------------------------

HSIO_WAVEFORM *HSIO_WAVEFORM_MANAGER::findWaveform(const char *name) const
{
    HSIO_WAVEFORM_Map::const_iterator itr = _waveforms.find(name);
    if (itr != _waveforms.end()) {
        return (itr -> second);
    } // if (itr != _waveforms.end ())
    return (NULL);
} // HSIO_WAVEFORM_MANAGER::findWaveform ()

// ---------------------------------------------------------------------------

bool HSIO_WAVEFORM_MANAGER::removeWaveform(const char *name)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::removeWaveform (name = %s)", EV_NS(name));
    bool status = false;
    if (name != NULL) {
        HSIO_WAVEFORM_Map::iterator itr = _waveforms.find(name);
        if (itr != _waveforms.end()) {
            status = true;
            HSIO_WAVEFORM *wf = itr -> second;
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::removeWaveform (...), wf = 0x%08x (%s)", wf, wf -> getName ());
            // remove the waveform itself
            delete (wf);
            wf = NULL;
            _waveforms.erase(itr);
        } // if (itr != _waveforms.end ())
    } // if (name != NULL)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::removeWaveform (...) = %d", (int)status);
    return (status);
} // HSIO_WAVEFORM_MANAGER::removeWaveform ()

// ---------------------------------------------------------------------------

bool HSIO_WAVEFORM_MANAGER::removeAllWaveforms()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::removeAllWaveforms ()");
    bool status = true;
    int deleted_waveform_counter = 0;
    for (HSIO_WAVEFORM_Map::iterator itr = _waveforms.begin(); itr != _waveforms.end(); ++itr) {
        HSIO_WAVEFORM *wf = itr -> second;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_WAVEFORM_MANAGER::removeAllWaveforms (), wf = 0x%08x (%s)", wf, wf -> getName ());
        deleted_waveform_counter++;
        delete (wf);
        wf = NULL;
    } //  for (HSIO_WAVEFORM_Map::iterator itr = _waveforms.begin (); ...)
    _waveforms.clear();

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::removeAllWaveforms (deleted_waveform_counter = %d) = %d", deleted_waveform_counter, status);
    return (status);
} // HSIO_WAVEFORM_MANAGER::removeAllWaveforms ()

// ---------------------------------------------------------------------------

bool HSIO_WAVEFORM_MANAGER::collectWaveformData (const StringS &sequenceName, const StringS &waveformName, UnsignedM2D &data)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_WAVEFORM_MANAGER::collectWaveformData (sequenceName=%s, waveformName=%s)", (const char *)(sequenceName), (const char *)(waveformName));
    bool status = true;

    HSIO_SEQUENCE *hsioSeqPtr = hsioSMPtr -> findSequence (sequenceName);
    if (hsioSeqPtr == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Can not find HSIO sequence with the name: %s", (const char *) (sequenceName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    } // if (hsioSeqPtr == NULL)
    HSIO_WAVEFORM *waveform = hsioWMPtr -> findWaveform (waveformName);

    if (waveform == NULL) {
        EV_String errorStr;
        errorStr.sprintf("Can not find HSIO waveform with the name: %s", (const char *) (waveformName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    } // if (waveform == NULL)
    UTL::PinML pins = waveform -> getPins();

    // Step 1: Get the address to read from
    HSIO_DATA_SOURCE_TYPE dataSource = waveform->getDataSourceType();
    if (dataSource == HSIO_DATA_SOURCE_UNDEFINED) {
        EV_String errorStr;
        errorStr.sprintf("Waveform source is undefined: %s", (const char *) (waveformName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    // Get the addr
    int waveformRptCount = 1;
    int addr;
    if (dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
        addr = hsioSeqPtr -> getCaptureWaveformPatMemAddr (waveformName, waveformRptCount);
    }
    else if (dataSource == HSIO_DATA_SOURCE_TYPE_BRAM) {
        addr = waveform -> getWaveformDataAddress();
    }
    if (addr < 0)
        return false;
    // Step 2: Get the single site symbol count
    int symbolCount = waveform -> getNumSymbols();
    // Step 3: Read the capture waveform data.  Already pre-sized in the generic driver.
    utl_IPinML iPins = UTL_GetInternalPinML (pins);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_2_rx, ACTIVE_SITES);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        unsigned int *startDataPerSitePtr = NULL, *endDataPerSitePtr = NULL;
        int pinIndex = pinSRec->GetPinIndex();
        data[siteIndex][pinIndex].GetPointers (startDataPerSitePtr, endDataPerSitePtr);
        // read the memory
        TR_DEBUG5 (EV_HSIO_DEBUG, BIT_1, 0, "         HSIO_WAVEFORM_MANAGER::collectWaveformData (...) address=%x, tChan=%d, startDataPerSitePtr=0x%08x, symbolCount=%d * RPT %d)",
                        addr, tChan, startDataPerSitePtr, symbolCount, waveformRptCount);
        status = HsioUtilities::readCaptureWaveform (tChan, HsioChanIter.GetBoardSlot(), HsioChanIter.GetBoardChannel(), dataSource, addr, startDataPerSitePtr, symbolCount * waveformRptCount);
    }

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_WAVEFORM_MANAGER::collectWaveformData () = %d", status);
    return (status);
} // HSIO_WAVEFORM_MANAGER::collectWaveformData ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
