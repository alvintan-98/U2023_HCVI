/****************************************************************************\
* (c) Copyright xxxx-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 * DatalogManager.cpp - Implements the static interface for the UTLDatalogMethod.
 *  This is the manager content for the UTLDatalogMethod.
 *
 *  This was split out of the DatalogMethod.cpp file to help separate the 
 *  per-stream datalog controls from the singleton management interface.

 *  This was done to identify the what items need locked for threading control.
 *  Both the Method and Manager data need locking but each in a separate manner.
 *
*/

#include "UtlInternalDatalog.h"
#include "UtlDatalogMethod.h"
#include "UtlDatalogData.h"
#include "UTL_BaseMid.h"

#include "RunTimeData.hxx"
#include "evxa/ProgramControl.hxx"
#include "mtplib/generate_notification.hxx"
#include "DlogFilterExpr.hxx"

#include "StdfServer.h"

#include "cosmlib/socket/Socket.h"
#include "cosmlib/thread_support/Mutex.h"

#include "/vobs/objects/include/user/UTL_OA_SitesContext.h"
#include "/vobs/objects/include/UTL_ModelInterface.h"

#include <boost/foreach.hpp> // For generic array iteration
#include <boost/container/flat_set.hpp>
#include <boost/filesystem.hpp>
#include <boost/xpressive/xpressive.hpp>
#include "ProgramEvents.h"

#include <linux/limits.h>

#include <ostream>
#include <atomic>

using namespace UTL;
using namespace LTXC;

extern bool LtxSoftwareUnitTest;
extern bool LtxUnitTestProgram;

namespace {
    bool IsBinary(UTL::DatalogMethod::OutputType type)
    {
        switch(type) {
        case UTL::DatalogMethod::OutputType::BINARY:
        case UTL::DatalogMethod::OutputType::RIT_DATABASE:
        case UTL::DatalogMethod::OutputType::RIT_STREAM:
            return true;
        default:
            return false;
        }
    }

    enum LCL_DLOG_DM_TYPE {
        DLOG_TYPE_NONE  = 0,
        DLOG_PRODUCTION = 1,
        DLOG_ILQA       = 2
    };

    struct lcl_DatalogData
    {
        lcl_DatalogData(int slot) : 
            _installedMethods(NULL), _lastIOS(NULL), _outputBuff(NULL),
            _formatType(UTL::DatalogMethod::UNKNOWN), _slot(slot), _streamCache(0),
            _dlogType(DLOG_TYPE_NONE), _enabled(false), _dlogEnabled(false), _failOnlyFlags(false),
             _immediateMode(false), _hasFails(false), _fileOpen(false), _isTempFile(false), _fileError(false), _waferStarted(false),
            _endOfLotDone(false), _startOfLotQueued(false), _startOfLotOutput(false), _hasData(false), 
            _loadMethod(false), _afterFileClosed(false)
        {
        }

        ~lcl_DatalogData() {
        }

        lcl_DatalogData(const lcl_DatalogData&) = delete;
        lcl_DatalogData &operator=(const lcl_DatalogData&) = delete;

        UTL::DatalogMethod *_installedMethods;
        FILE * _lastIOS;
        std::shared_ptr<LTXC::Cosmos::Socket> _socket;
        std::ostream * _outputBuff;
        std::string _openFileName;
        std::string _finalFileName;
        std::string _formatName;
        UTL::DatalogMethod::OutputType _formatType;
        const int _slot;
        unsigned int _streamCache;
        unsigned int _dlogType;
        bool _enabled;
        bool _dlogEnabled;
        bool _failOnlyFlags;
        bool _immediateMode;
        bool _hasFails;
        bool _fileOpen;
        bool _isTempFile;
        bool _fileError;
        bool _waferStarted;
        bool _endOfLotDone;
        bool _startOfLotQueued;
        bool _startOfLotOutput;
        // _hasData set to true if StartOfTest occured in an enabled datalog
        // meaning data has been written to this datalog.
        // set to false in DoSummary which closes the file.
        bool _hasData; 
        // _loadMethod is true when the method has been loaded/reloaded.
        // false if the datalogMethod has just been installed.
        bool _loadMethod;
        bool _afterFileClosed;   // protects the time between file close and start of next lot, wafer, etc.
    };

    //-----------------------------------------------------------------------------------------
    // ***************************************************************************** 
    // The following is the interface to the Unison run-time system. The system supports
    // an array of datalog instances which are configured at the beginning of execution.
    // Some of them are run as soon as the data arrives (Immediate mode) and some are 
    // executed after end of test (Buffered mode) based off a user definition.
    // 
    // DatalogTbl manager to provide thread-safe access to individual entries in the table.
    //  Only the table access is controlled.  The entry is assumed to only be accessed 
    //  sequentially from a given thread through the table.  The Datalog usage model is 
    //  expected to enforce this so the individual entries do not need locked.  
    // 
    //  Regarding the DatalogMethod that the an entry contains, this supports threading of 
    //  the collection and formatting of its data.  This is managed in the DatalogMethod.cpp
    class DatalogTbl {
        Cosmos::Mutex _mutex;
        std::vector<lcl_DatalogData*> _table;
        std::atomic<bool> _hasHandler;
        boost::container::flat_set<LTXC::Datalog::InternalHandler*> _iHandlers;

        DatalogTbl(): _hasHandler(false) {
        }
        ~DatalogTbl() {}
    public:
        static DatalogTbl &get() {
            static DatalogTbl *self(new DatalogTbl); //Compiler assures thread-safe onetime access.
            return *self;
        }
        lcl_DatalogData *activate(int slot) {
            Cosmos::Mutex::Lock lock(_mutex);
            if (slot < 0) return 0;
            while (slot >= _table.size()) 
                _table.push_back(new lcl_DatalogData(_table.size()));
            return _table[slot];
        }
        lcl_DatalogData *operator[](int slot) {
            Cosmos::Mutex::Lock lock(_mutex);
            if ((slot < 0) || (slot >= _table.size())) return 0;
            return _table[slot];
        }
        int size() {
            Cosmos::Mutex::Lock lock(_mutex);
            return _table.size();
        }

        bool hasInternalHandler() const { return _hasHandler; }

        void internalHandler_startOfTest() {
            Cosmos::Mutex::Lock lock(_mutex);
            for(auto & handler : _iHandlers) {
                lock.unlock(); // unlock executing handler.
                handler->startOfTest();
                lock.lock();
            }
        }
        void internalHandler_endOfTest() {
            Cosmos::Mutex::Lock lock(_mutex);
            for(auto & handler : _iHandlers) {
                lock.unlock(); // unlock executing handler.
                handler->endOfTest();
                lock.lock();
            }
        }
        void internalHandler_summary() {
            Cosmos::Mutex::Lock lock(_mutex);
            for(auto & handler : _iHandlers) {
                lock.unlock(); // unlock executing handler.
                handler->summary();
                lock.lock();
            }
        }
        void internalHandler_doAction(const char * method, UTL::DatalogBaseUserData const * data, bool hasFail) {
            Cosmos::Mutex::Lock lock(_mutex);
            for(auto & handler : _iHandlers) {
                lock.unlock(); // unlock executing handler.
                handler->doAction(method, data, hasFail);
                lock.lock();
            }
        }

        void insertHandler(LTXC::Datalog::InternalHandler *ptr) {
            if (!ptr) return;
            Cosmos::Mutex::Lock lock(_mutex);
            _iHandlers.insert(ptr);
            _hasHandler.store(true);
        }
        void eraseHandler(LTXC::Datalog::InternalHandler *ptr) {
            if (!ptr) return;
            Cosmos::Mutex::Lock lock(_mutex);
            _iHandlers.erase(ptr);
            if (_iHandlers.empty())
                _hasHandler.store(false);
        }
    };
}

//====================================================================
//=======================   INTERNAL SECTION   =======================
//====================================================================

// SPR148615 - uninstall this method from the array of datalogs when destructing
void UTLDatalogManager::mngrClearInstalledMethods(int slot)
{
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (data) data->_installedMethods = NULL;
}

// SPR144324 verify that EndOfWafer only occurs after StartOfWafer
// Called by InvokeCallback so that user-called EndOfWafer's also check when
// called from DoAction
bool UTLDatalogManager::dfltCheckForEndOfWafer(UTLDatalogMethod const & method)
{
    int slot = method.GetDatalogSlot();
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (!data) return false;
    if (IsBinary(data->_formatType)) {
        if (!data->_waferStarted) {
            std::stringstream strm;
            strm << "EndOfWafer event called before StartOfWafer in slot " << slot << std::endl
                 << "Verify that there was an active WaferMap and Wafer ID was set before the start of the wafer.";
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, strm.str().c_str());
            return false;
        }
    }
    data->_waferStarted = false;
    return true;
}

bool UTLDatalogManager::dfltCheckForEndOfLot(UTLDatalogMethod const & method)
{
    int slot = method.GetDatalogSlot();
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (!data) return false;
    if (IsBinary(data->_formatType)) {
        if (data->_waferStarted) {
            std::stringstream strm;
            strm << "EndOfLot event called before EndOfWafer in slot " << slot;
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, strm.str().c_str());
            return false;
        }
    }
    return true;
}

namespace {
    unsigned int _NumILQADlogs = 0;
    bool _disableAll = false;
    bool _stopCollection = false;
    bool _TSREnable = false;
    bool _UnloadFlag = false;
    bool _EOWFlag = false;
    int _EOTTransactionCount = 0;

    UTLDatalogMethod::CHARACTERIZATION_MODE _charMode = UTLDatalogMethod::CHARACTERIZATION_OFF;
    unsigned int _charCounter = 0;
    ShmooData *shmooData = NULL;      

    //------------------------------------------------------
    void lcl_DLDefaultSummary(bool is_partial);
    void lcl_EnableProdOrILQADatalog(lcl_DatalogData*);
    bool lcl_CheckForSummaryClose(lcl_DatalogData*, bool is_partial);

    // CheckForFile triggers a SHRMEM lock so these are slow.
    bool lcl_CheckForFileOpen(lcl_DatalogData*);
    bool lcl_CheckForFileClose(lcl_DatalogData*, bool is_partial, bool force_close = false);
    const char* get_datalog_type(boost::filesystem::path extPath);
}

void UTLDatalogMethod::SetOutputStream(int slot, std::ostream &strm)
{
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (!data) return;

    if (data->_formatType == UTL::DatalogMethod::BINARY)
        Datalog::StdfServer::ReportFileOpen(slot, strm);
    else
    {
        data->_lastIOS = stderr;
        data->_outputBuff = &strm;
        data->_installedMethods -> SetOutput(data->_formatName.c_str(), data->_outputBuff);
    }
}

void UTLDatalogMethod::ClearOutputStream(int slot)
{
    Datalog::StdfServer::ReportFileClose(slot);
}

void UTLDatalogMethod::UninstallMethods()
{
    for(int ii(0), tSize(DatalogTbl::get().size()); ii < tSize; ++ii)
        UninstallMethod(ii);
}

void UTLDatalogMethod::UninstallMethod(int slot)
{ 
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (!data) return;

    UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
    if (internalMethod) internalMethod->Disable();
    data->_installedMethods = NULL;
    lcl_CheckForFileClose(data, true, true);  // SPR 153867

    data->_lastIOS = NULL;
    data->_socket.reset(); // release the shared ptr.
    data->_outputBuff = NULL;
    data->_openFileName.clear();
    data->_formatName.clear();
    data->_formatType = UTL::DatalogMethod::UNKNOWN;
    data->_streamCache = 0;
    data->_hasFails = false;
    data->_enabled = false;
    data->_dlogEnabled = false;
    data->_failOnlyFlags = false;
    data->_immediateMode = false;
    data->_fileOpen = false;
    data->_isTempFile = false;
    data->_fileError = false;
    data->_waferStarted = false;
    data->_endOfLotDone = false;
    data->_startOfLotQueued = false;
    data->_startOfLotOutput = false;
    data->_hasData = false;
    data->_loadMethod = false;
    data->_afterFileClosed = false;
        
    if (data->_dlogType == DLOG_ILQA) {
        data->_dlogType = DLOG_TYPE_NONE;
        if (_NumILQADlogs > 0) _NumILQADlogs--;
    }
}

void UTLDatalogMethod::InstallDatalogMethod(int slot, const char *fmtname, DatalogMethod &method, bool immediate_mode, bool load_method, bool isILQA)
{
    lcl_DatalogData *data(DatalogTbl::get().activate(slot));
    if (data) Datalog::StdfServer::Activate(slot);
    if (data && (fmtname != NULL)) {
        data->_installedMethods = &method;
        data->_enabled = false;
        data->_dlogEnabled = false;
        data->_immediateMode = immediate_mode;
        data->_formatName = fmtname;
        data->_formatType = method.GetOutputType(fmtname);
        data->_hasData = false;
        if (method.utlMethod != NULL) {
            method.utlMethod -> Initialize(slot);
            method.utlMethod -> SetOutput(fmtname, &std::cout);     // Initial value
            data->_lastIOS = NULL; // force output to be reinitialized
            // only if loading or reloading the method 
            // need to close existing files.
            data->_loadMethod = ((load_method == true) ? true : false);
        }
        
        if (isILQA == true) {
            if (data->_dlogType != DLOG_ILQA) {
                _NumILQADlogs++;
                data->_dlogType = DLOG_ILQA;
            }
        }
        else {
            if (data->_dlogType != DLOG_PRODUCTION) {
                if (_NumILQADlogs > 0)  _NumILQADlogs--;
                data->_dlogType = DLOG_PRODUCTION;
            }
        }
    }
}

bool UTLDatalogMethod::DatalogMethodInstalled(int slot)
{
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    return data && data->_installedMethods != NULL;
}

bool UTLDatalogManager::GetTSREnable()
{
    return _TSREnable; // needs to be fast
}

void UTLDatalogMethod::UpdateTSREnable()
{
    _TSREnable = UTLTsrDatabase::GetTSR().GetTSREnable();
}

void UTLDatalogMethod::EnableDatalogMethod(int slot, bool is_enabled, bool is_fail_only)
{
    lcl_DatalogData *data(DatalogTbl::get()[slot]);
    if (data) {
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if (internalMethod) {
            data->_enabled = (data -> _installedMethods -> ValidateSetup(data -> _formatName.c_str())) ? is_enabled : false;
            data->_failOnlyFlags = is_fail_only;
            if (internalMethod) internalMethod->SetFormatMode(is_fail_only);
            lcl_EnableProdOrILQADatalog(data);
            Datalog::StdfServer::SetOpen(slot, is_enabled); // Insure STDF server is aware the the method is enabled
            
            // Reset the datalog flags stored in lcl_STDFV4Stream
            // make_private is set to false (unlocked) which can be overwritten later when the method
            // creates the stream object.
            switch(data->_formatType)
            {
                case UTL::DatalogMethod::OutputType::UNKNOWN:
                    LTXC::Datalog::SetDatalogFlags(slot, false, LTXC::Datalog::BinaryType::UNKNOWN, is_enabled);
                    break;
                case UTL::DatalogMethod::OutputType::ASCII:
                    LTXC::Datalog::SetDatalogFlags(slot, false, LTXC::Datalog::BinaryType::ASCII, is_enabled);
                    break;
                case UTL::DatalogMethod::OutputType::BINARY:
                    LTXC::Datalog::SetDatalogFlags(slot, false, LTXC::Datalog::BinaryType::STDF, is_enabled);
                    break;
                case UTL::DatalogMethod::OutputType::RIT_DATABASE:
                case UTL::DatalogMethod::OutputType::RIT_STREAM:
                    LTXC::Datalog::SetDatalogFlags(slot, false, LTXC::Datalog::BinaryType::RITdb, is_enabled);
                    break;
            }
            return;
        }
    }
    Datalog::StdfServer::SetOpen(slot, false); // Suppress the STDF server for this slot
}

void UTLDatalogMethod::DoStartOfTest()
{
    if (_disableAll)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());

    // Handle internal datalogs hidden from the user, used by Toolbox
    if (dlogTbl.hasInternalHandler()) 
        dlogTbl.internalHandler_startOfTest();

    StringS LSTime = TestProg.GetLotInfo("LotStartTime");
    if(LSTime.Length() == 0)
        TestProg.SetLotInfo("LotStartTime", TestProg.GetCurrentLocalTime());
    

    bool needAdapterBrd(true);
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((data->_enabled == true) && (internalMethod != NULL)) {
            data->_afterFileClosed = false;
            lcl_EnableProdOrILQADatalog(data);
            data->_hasFails = false;
            bool doSignal = (data->_immediateMode == true && data->_failOnlyFlags == false);
            if (doSignal)
                lcl_CheckForFileOpen(data);

            if (data->_dlogEnabled == true) {
                data->_hasData = true;
                if (!data->_startOfLotQueued) {
                    if (needAdapterBrd)
                        Datalog::AdapterBrdInfo::Get(true); // Collect AdapterBoard info.
                    needAdapterBrd = false; // Only do once for StartOfTest on any slot.

                    data->_startOfLotQueued = true;
                    internalMethod -> InvokeCallback("StartOfLot", NULL, doSignal);
                }

                if (!data->_waferStarted && 
                    EV_CURTP->GetActiveWaferMap() != NULL &&
                    EV_CURTP->GetWaferId() && EV_CURTP->GetWaferId()[0] != '\0') {
                    data->_waferStarted = true;
                    internalMethod -> InvokeCallback("StartOfWafer", NULL, doSignal);
                }

                internalMethod -> InvokeCallback("StartOfTest", NULL, doSignal);
            }
        }
    }
}

void UTLDatalogMethod::DoEndOfTest()
{
    if (_disableAll)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());

    // Handle internal datalogs hidden from the user, used by Toolbox
    if (dlogTbl.hasInternalHandler()) 
        dlogTbl.internalHandler_endOfTest();

    // Save sites to restore later
    ev_SiteInfo SaveEnabled = EV_CURTP->GetEnabledSites();
    ev_SiteInfo SaveActive = EV_CURTP->GetActiveSites();

    { //SitesContext scope
    UTL::SitesContext ctx { UTL::SELECTED_SITES_TYPE }; // Saves Unison's active site

    // Set Enabled and Active to Selected sites for both Envsion and Unison sites
    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites();
    EV_CURTP->GetActiveSites() = EV_CURTP->GetSelectedSites();
    UTL_ResyncUnisonSites();
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((data->_enabled == true) && (data->_dlogEnabled == true) && (internalMethod != NULL)) {
            if (data->_failOnlyFlags == true) {
                if (data->_hasFails == true) {
                // we've seen a fail - data will be written for ASCII, so we know that
                // any queued StartOfLot has occurred. Keep track of this for ASCII,
                // which can lot rely on _fileOpen like BINARY can
                data->_startOfLotOutput = data->_startOfLotQueued;
                if (lcl_CheckForFileOpen(data)) // insure file is open
                    internalMethod -> InvokeCallback("EndOfTest", NULL, data->_immediateMode);
                }
                else {
                    internalMethod -> ClearBuffer();
                    // BINARY: If the file has not been opened
                    // ASCII: If we haven't seen fails
                    // Then we'll need to queue up a new StartOfLot in the next StartOfTest
                    if (!data->_fileOpen && !data->_startOfLotOutput)
                        data->_startOfLotQueued = false;

                    // Wafer on the other hand can always be reset if no data was output for this test
                    data->_waferStarted = false;
                }
            }
            else if (lcl_CheckForFileOpen(data)) // insure file is open
                internalMethod -> InvokeCallback("EndOfTest", NULL, data->_immediateMode);
        }
    }
    } //End of SitesContext scope
    // Restore envision sites

    EV_CURTP->GetEnabledSites() = SaveEnabled;
    EV_CURTP->GetActiveSites() = SaveActive;

    FlushBuffers();
}

void UTLDatalogMethod::DoEndCTest()
{
    if (_disableAll)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if (data->_enabled && (data->_dlogEnabled == true) && (internalMethod != NULL) &&
            lcl_CheckForFileOpen(data))
            internalMethod->EndCTest();
    }
    FlushBuffers();
}

// DoStartOfWafer may not be called if we don not have a Wafer setup in the program.
// In that case DoStartOfTest will do the StartOfLot function.
void UTLDatalogMethod::DoStartOfWafer()
{
    if (_disableAll)
        return;
    
    StringS LSTime = TestProg.GetLotInfo("LotStartTime");
    if ((LSTime.Length() == 0)
        || (EV_CURTP->CheckUserControl(EVG_DisableLotStartTimeFix) == true)
    ) {
        TestProg.SetLotInfo("LotStartTime", TestProg.GetCurrentLocalTime());
    }

    bool needAdapterBrd(true);
    DatalogTbl &dlogTbl(DatalogTbl::get());
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((data->_enabled == true) && (internalMethod != NULL)) {
            lcl_EnableProdOrILQADatalog(data);
            data->_hasFails = false;
            data->_afterFileClosed = false;
            bool doSignal = (data->_immediateMode == true && data->_failOnlyFlags == false);
            if (doSignal)
                lcl_CheckForFileOpen(data);

            if (data->_dlogEnabled == true) {
                data->_hasData = true;
                if (!data->_startOfLotQueued) {
                    if (needAdapterBrd)
                        Datalog::AdapterBrdInfo::Get(true); // Collect AdapterBoard info.
                    needAdapterBrd = false; // Only do once for StartOfWafer on any slot.

                    data->_afterFileClosed = false;
                    data->_startOfLotQueued = true;
                    internalMethod -> InvokeCallback("StartOfLot", NULL, doSignal);
                }

                if (!data->_waferStarted && 
                    EV_CURTP->GetActiveWaferMap() != NULL &&
                    EV_CURTP->GetWaferId() && EV_CURTP->GetWaferId()[0] != '\0') {
                    data->_afterFileClosed = false;
                    data->_waferStarted = true;
                    internalMethod -> InvokeCallback("StartOfWafer", NULL, doSignal);
                }
            }
        }
    }
}

namespace
{
    struct ClearQARunningFlag {
        ~ClearQARunningFlag() {
            IsILQARunning = false;
        }
    };
    struct SummaryTypeContext {
        SummaryTypeContext() {
            type = EV_CURTP->getSummaryType();
        }
        ~SummaryTypeContext() {
        }
        EV_SummaryType type;
    };
    struct UseCombinedBinsContext {
        UseCombinedBinsContext() {
            EVO_Flow::SetUseCombinedBins(true);
        }
        ~UseCombinedBinsContext() {
            EVO_Flow::SetUseCombinedBins(false);
        }
    };
}

bool UTLDatalogMethod::DoSummary(bool is_partial, bool unload)
{
    // If any binary datalog is closing their file, return true
    bool fileClosingAfterSummary = false;
    if (_disableAll)
        return fileClosingAfterSummary;

    DatalogTbl &dlogTbl(DatalogTbl::get());

    // Handle internal datalogs hidden from the user, used by Toolbox
    if (dlogTbl.hasInternalHandler()) 
        dlogTbl.internalHandler_summary();

    // Skip the summary if the adapterboard has changed and not been resolved.
    if (EV_CURTP->TestChangeFlags(EVG_LOADED_SITE_CHANGE)) {
        std::cout << "Skipping Datalog summary due to unresolved loaded sites change." << endl;
        return fileClosingAfterSummary;
    }

    bool ASCIIDone = false;
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);

        // Check if the datalogger has been written to
        // and if no data in the datalogger and the enable filter isn't off then 
        // close the file if it's associated with a file.
        if (!data->_hasData) {
            if (EV_CURTP -> GetDLogFilterValue(ii) != EV_FILTER_OFF) {
                ClearQARunningFlag qaContext;
                if (data->_dlogType == DLOG_ILQA) {
                    IsILQARunning = true;
                }
                lcl_CheckForFileClose(data, is_partial);
            }
            continue;
        }

        ClearQARunningFlag qaContext;

        if (data->_dlogType == DLOG_ILQA)
            IsILQARunning = true;

        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((EV_CURTP -> GetDLogFilterValue(ii) != EV_FILTER_OFF) && (internalMethod != NULL)) {
            data->_hasFails = false;
            UTL::DatalogMethod::OutputType format_type = data->_formatType;
            bool isBinaryFormat = IsBinary(format_type);
            if (isBinaryFormat && (!LtxSoftwareUnitTest && data->_openFileName.empty() && data->_formatType != UTL::DatalogMethod::OutputType::RIT_STREAM))
                continue;
            bool checkClose = lcl_CheckForSummaryClose(data, is_partial);

            if (checkClose) {
                if (isBinaryFormat)
                    fileClosingAfterSummary = true;

                if (!data->_endOfLotDone) {
                    if (unload && data->_waferStarted)
                        UTLDatalogMethod::DoCollection("EndOfWafer");

                    internalMethod -> InvokeCallback("EndOfLot", NULL, true);
                }
                data->_startOfLotOutput = data->_startOfLotQueued = false;
                data->_hasData = false;
            }
            DatalogSummaryInfo SI(is_partial, _EOWFlag, checkClose);
            internalMethod -> InvokeCallback("Summary", &SI, true);
            lcl_CheckForFileClose(data, is_partial);
            if (format_type == UTL::DatalogMethod::ASCII)
                ASCIIDone = true;
        }
    }
    FlushBuffers();
    if ((ASCIIDone == false) && (LtxUnitTestProgram == false)) {    // need to generate a default Summary
        SummaryTypeContext summaryType;
        ClearQARunningFlag qaContext;
        if (summaryType.type == ILQA_TYPE) {
            IsILQARunning = true;
            lcl_DLDefaultSummary(is_partial);
        }
        else if (summaryType.type == COMBINED_TYPE) {
            UseCombinedBinsContext useCombined;
            lcl_DLDefaultSummary(is_partial);
        }
        else if (summaryType.type == PRODUCTION_TYPE) {
            lcl_DLDefaultSummary(is_partial);
        }
    }

    // Clear the Lot Start Time used by the Default Summary
    if ((is_partial == false) && (EV_CURTP->GetClearFinal()))
        TestProg.SetLotInfo("LotStartTime", "");

    return fileClosingAfterSummary;
}

void UTLDatalogMethod::DoCollection(const char *event_type, const DatalogBaseUserData *user_data, bool hasFail, bool skipLocked)
{
    if (!event_type)
        return;
    if (_disableAll || _stopCollection)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());

    // Handle internal datalogs hidden from the user, used by Toolbox
    if (dlogTbl.hasInternalHandler()) 
        dlogTbl.internalHandler_doAction(event_type, user_data, hasFail);

    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((data->_enabled == true) && (data->_dlogEnabled == true)  && (internalMethod != NULL)) {
            if (skipLocked && LTXC::Datalog::IsSlotLocked(data->_slot))
                continue;

            if (hasFail)
               data->_hasFails = true;

            // implementation of testIDFilter in the datalog setup.
            bool enabled = true; // default to datalog on
            Expr *testIDFilterExpr = EV_CURTP->GetTestIdFilter(ii);
            string testIdFilterStr = (testIDFilterExpr) ? testIDFilterExpr->GetValue(NATURAL_FORMAT) : "";
            // If the testIDFilter is not empty or "#" and the testID exists
            if ((testIdFilterStr.size() > 0) && (testIdFilterStr != "#") && user_data)
            {
                DlogFilterExpr testIdFilter(testIdFilterStr.c_str());
                unsigned int testID = (unsigned int)user_data->GetTestID();
                enabled = testIdFilter.Match(testID); // enable only if the testID is a match
            }
            // SPR155755 - if unloading the program do not collect from OnUnloadFlow.
            // SPR161293 - If we have data then we need to get in here.
            if (((data->_failOnlyFlags == false) || hasFail) && enabled && ((_UnloadFlag == false) ||  (data->_hasData == true))) {
                // SPR144324 - only open here if ASCII. Binary should open in DoStartOfTest
                bool ascii = data->_formatType == UTL::DatalogMethod::ASCII;
                if ((data->_failOnlyFlags == true && hasFail) || ascii) {
                    lcl_CheckForFileOpen(data);
                }

                // If ASCII or the file is open, or inside of an SUT/EUT:
                if (LtxSoftwareUnitTest || ascii || data->_startOfLotQueued)
                    internalMethod -> InvokeCallback(event_type, user_data, data->_immediateMode);
            }
        }
    }
}

void UTLDatalogMethod::FlushBuffers()
{
    if (_disableAll)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((data->_enabled == true) && (internalMethod != NULL))
            internalMethod -> ProcessQueue();
    }
}

void UTLDatalogMethod::SetupDatalogEnables()
{
    DatalogTbl &dlogTbl(DatalogTbl::get());
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        if (data->_installedMethods != NULL) {
            // gate datalog based on sample frequency
            int sampleFrequency = EV_CURTP->GetDlgSamplingSize(ii);
            bool enabled = ((GetEOTTransactionCount() % sampleFrequency) == 0);
            EV_FILTER_TYPE filter = EV_CURTP -> GetDLogFilterValue(ii);
            if (filter == EV_FILTER_ON)
                EnableDatalogMethod(ii, enabled, false);
            else if (filter == EV_FILTER_FAIL_ONLY)
                EnableDatalogMethod(ii, enabled, true);
            else
                EnableDatalogMethod(ii, false, false);
        }
        else
            Datalog::StdfServer::SetOpen(ii, false);
    }
    UTL_DLMethod1D &DLI = EV_CURTP -> GetUTLDlogImmediate();
    UTL_DLMethod1D &DLB = EV_CURTP -> GetUTLDlogBuffered();
    bool legacy_extended = (EV_CURTP -> GetExtendedDlog()) ? true : false;

    bool global_tsr_enable = (EV_CURTP -> GetCollectTestSummaryInfo() == TRUE);

    if (_disableAll) {
        UTLTsrDatabase::GetTSR().SetSystemEnable(global_tsr_enable);
        return;
    }

    bool tsr_en = false;
    bool funcPinEnable = false;
    bool scanEnable = false;
    bool enhancedCharEnable = false;
    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
        if ((internalMethod != NULL) && (data->_enabled == true)) {
            UTL_DatalogMethod *DL = (data->_immediateMode) ? DLI[ii].dref() : DLB[ii].dref();
            if (DL != NULL) {
                int nattr = DL -> GetNumAttributes();
                for (int zz = 0; zz < nattr; zz++) {
                    const char *attrn = DL -> GetAttributeName(zz);
                    if (attrn != NULL) {
                        bool avalue = EV_CURTP -> GetUTLDlogAttribute(ii, zz);
                        if (avalue && (strcmp(attrn, "CollectTSR") == 0))
                            tsr_en = true;

                        internalMethod -> SetAttribute(attrn, avalue);
                        //
                        // Set the funcPinEnable flag if any datalog has EnableVerbose set. This will flag
                        // the drivers to collect pin data.
                        if (!funcPinEnable && !strcmp (attrn, "EnableVerbose") && (avalue == true))
                            funcPinEnable = true;
                        // Set the scanEnable flag if any datalog has EnableScan2007 set. This will flag
                        // the drivers to collect scan data
                        if (!scanEnable && !strcmp (attrn, "EnableScan2007") && (avalue == true))
                            scanEnable = true;
                        // Set the enhancedCharEnable flag if any datalog has EnableScan2007 set. This will 
                        // flag the generic datalog driver to upgrade the functional characters
                        if (!enhancedCharEnable && !strcmp (attrn, "EnhancedFunctionalChars") && (avalue == true))
                            enhancedCharEnable = true;
                    }
                }
            }
        }
    }
    EV_CURTP->SetFuncDlogPinsEnable(funcPinEnable);
    EV_CURTP->SetScanDlogEnable(scanEnable);
    EV_CURTP->SetEnableEnhancedChars((enhancedCharEnable && funcPinEnable) ? true : false);     // no need for enhanced characters if we are not displaying pins

    UTLTsrDatabase::GetTSR().SetSystemEnable((tsr_en || global_tsr_enable) ? true : false);
}

void UTLDatalogMethod::GetDatalogEnable(bool &has_dlog_on, bool &has_dlog_failonly)
{
    has_dlog_on = false;
    has_dlog_failonly = false;

    if (_disableAll)
        return;

    DatalogTbl &dlogTbl(DatalogTbl::get());

    // If we have an internal datalog, we need to run datalog
    if (dlogTbl.hasInternalHandler()) {
        has_dlog_on = true;
        return;
    }

    for(int ii(0), tSize(dlogTbl.size()); ii < tSize; ++ii) {
        lcl_DatalogData *data(dlogTbl[ii]);
        if ((data->_installedMethods != NULL) && (data->_enabled == true)) {
            if (data->_failOnlyFlags == true)
                has_dlog_failonly = true;
            else
                has_dlog_on = true;
        }
    }
}

void UTLDatalogMethod::SetMasterControl(bool disable)
{
    _disableAll = disable;
}

bool UTLDatalogMethod::GetMasterControl()
{
    return _disableAll;
}

void UTLDatalogMethod::SetStopCollection(bool disable)
{
    _stopCollection = disable;
}

void UTLDatalogMethod::SetUnloadFlag(bool unload)
{
    _UnloadFlag = unload;
}

void UTLDatalogMethod::SetEndOfWaferFlag(bool eow)
{
    _EOWFlag = eow;
}

int UTLDatalogMethod::GetEOTTransactionCount()
{
    return _EOTTransactionCount;
}

void UTLDatalogMethod::IncEOTTransactionCount()
{
    ++ _EOTTransactionCount;
}

void UTLDatalogMethod::SetCharacterizationMode (UTLDatalogMethod::CHARACTERIZATION_MODE mode, UTL::ShmooData* shmoo_data)
{
    shmooData = shmoo_data;
    _charMode = mode;
    if (CHARACTERIZATION_OFF != mode)
        SetCharacterizationCounter(0); // reset the charCounter when char is enabled.  
}

UTLDatalogMethod::CHARACTERIZATION_MODE  UTLDatalogMethod::GetCharacterizationMode()
{
    return _charMode;
}

UTL::ShmooData *UTLDatalogMethod::GetShmooData()
{
    return shmooData;
}

void UTLDatalogMethod::SetCharacterizationCounter(unsigned int counter)
{
    _charCounter = counter;
}

unsigned int UTLDatalogMethod::GetCharacterizationCounter()
{
    return _charCounter++;
}

//***************************************************************************** 
namespace LTXC
{
    namespace Datalog
    {
        void InstallInternalHandler(InternalHandler * ptr) {
            DatalogTbl::get().insertHandler(ptr);
        }

        void UninstallInternalHandler(InternalHandler * ptr) {
            DatalogTbl::get().eraseHandler(ptr);
        }
    }
}

//***************************************************************************** 
namespace {
    boost::filesystem::path lcl_DatalogFilenameSubstitution(std::string const & filename, bool isILQA) {
        boost::filesystem::path ret;
        if (filename.empty()) return ret;

        if (filename.find("${IMAModule}") != std::string::npos)
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("${IMAModule} is not supported in datalog filename: " + filename).c_str());

        using namespace boost::xpressive;
        bool notValid(true);
        try {
            mark_tag tag(1);
            // Match ${[^}]+?}
            static sregex re = as_xpr("${") >> (tag = -+~as_xpr('}')) >> as_xpr('}');
            
            // Iterate the matches and replace them with values
            ret = regex_replace(filename, re, [&tag,isILQA](const smatch & match) {
                auto str = match[tag].str();

                // HEAD may not be set in the env in utlrt, return "1" for it always
                if (str == "HEAD")
                    return std::string("1");

                if (str == "ILQASuffix")
                    return std::string(isILQA ? "_ILQA" : "");

                // Reported error above, just remove it here - not supporting IMAModule in dlog filename
                if (str == "IMAModule")
                    return std::string("");

                // Lookup via Expr
                const Expr * expr = BaseSymbol::ExprLookup( str.c_str() );
                if (expr) {
                    std::string exprString = expr->DisplayCell(ev_ShowValue)?:"";
                    if (!exprString.empty())
                        return exprString;
                }
                
                // Lookup via Expr under TestProgData.
                std::string testProgExprName = "TestProgData." + str;
                expr = BaseSymbol::ExprLookup( testProgExprName.c_str() );
                if (expr) {
                    std::string exprString = expr->DisplayCell(ev_ShowValue)?:"";
                    if (!exprString.empty()) {
                        if (str == "LotStartTime") {
                            tm time_info = {0};
                            // Special handling for 'LotStartTime' since it is stored in a bad format for filenames
                            // LotStartTime is stored in human format that has month in text, spaces and colons. Need
                            // a filename format. So, to avoid locale issues with the Month name, just convert to numeric
                            char * ret = ::strptime(exprString.c_str(), "%a %b %d %H:%M:%S %Y", &time_info);
                            if (ret) { // convert to numeric string usable for filenames
                                enum { TIME_BUFF_LEN = 64 };
                                std::string dateStr;
                                dateStr.resize(TIME_BUFF_LEN);
                                int len = ::strftime(&dateStr[0], dateStr.size(), "%Y%m%d%H%M%S", &time_info);
                                dateStr.resize(len);
                                exprString = dateStr;
                            }
                        }
                        return exprString;
                    }
                }

                // Lookup via getenv
                return std::string(getenv(str.c_str())?:"");
            });

            // If we see an unmatched ${ after we've removed all ${}'s, let the user know
            if (ret.string().find("${") != std::string::npos)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("Found '${' but missing trailing '}' in datalog filename: " + filename).c_str());

            // If the filename was relative, make it absolute
            if (filename[0] == '.')
                ret = boost::filesystem::weakly_canonical(ret);

            notValid = false; // Got here, no issue.
        }
        // If we got an exception
        catch(...) {
            notValid = true; // cannot nest an exception. A double exception will terminate the process.
        }
        if (notValid) {
            try {
                // Try to get the absolute path
                ret = boost::filesystem::absolute(filename);
            }
            catch(...) {
                // Otherwise, just return the input string
                ret = filename;
            }
        }
        return ret;
    }
}

// Precondition: Input must not be nullptr
// Outputs final filename with all substitutions
// Does not add _open
boost::filesystem::path UTLDatalogManager::TranslateDatalogFilename(std::string const & input, bool isILQA)
{
    boost::filesystem::path ret;
    ret = lcl_DatalogFilenameSubstitution(input, isILQA);
    std::string str = ret.string();
    auto loc = str.find(" ");
    if (loc != std::string::npos) {
        while(loc != std::string::npos) {
            str.erase(loc, 1);
            loc = str.find(" ");
        }
        ret = str;
    }

    // We're done if we're not running instanced
    if (!tr_sp -> isInstanced())
        return ret;
        
    std::stringstream instance;
    instance << "_instance" << tr_sp -> getInstanceIndex();

    auto extension = ret.extension();
    auto stem = ret.stem();
    ret = ret.parent_path();
    ret /= stem;
    ret += instance.str();
    ret += extension;
    return ret;
}

//*********************************************************************************
//** Helper methods called within a SHRMem lock.

extern void ev_set_unit_test_exec_out(int, FILE *);	// defined in ghost_output.cxx
namespace {
    // ***************************************************************************** 
    // The following is here so we can run this system in an SUT or EUT.
    std::vector<std::pair<std::string, FILE *> > lcl_internal_unit_test_streams;

    void smlock_add_unit_test_io(int dlog_index, const char *client_name)
    {
        if ((dlog_index >= 0) && (client_name != NULL) && (*client_name != '\0')) {
            if (dlog_index >= lcl_internal_unit_test_streams.size())
                lcl_internal_unit_test_streams.resize(dlog_index + 1, std::pair<std::string, FILE *>(std::string(), NULL));
            if (lcl_internal_unit_test_streams[dlog_index].second == NULL) {
                lcl_internal_unit_test_streams[dlog_index].first = client_name;
                // This code was copied from FileOpen which is what is used under addClient below
                int fd = open64(client_name, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP | S_IROTH | S_IWOTH);
                if (fd > 0) {
                    close(fd);
                    FILE *fp = fopen64(client_name, "w");
                    lcl_internal_unit_test_streams[dlog_index].second = fp;
                    ev_set_unit_test_exec_out(dlog_index, fp);
                }
            }
        }
    }

    void smlock_close_unit_test_io(const char *the_client)
    {
        int dlog_index = -1;
        for (int ii = 0; ii < lcl_internal_unit_test_streams.size(); ii++) {
            if (lcl_internal_unit_test_streams[ii].first == the_client) {
                dlog_index = ii;
                break;
            }
        }
        if ((dlog_index >= 0) && (dlog_index < lcl_internal_unit_test_streams.size()) && 
            (lcl_internal_unit_test_streams[dlog_index].second != NULL)) {
            fclose(lcl_internal_unit_test_streams[dlog_index].second);
            lcl_internal_unit_test_streams[dlog_index].second = NULL;
            lcl_internal_unit_test_streams[dlog_index].first.clear();
            ev_set_unit_test_exec_out(dlog_index, NULL);
        }
    }

    ProgramControl *smlock_DLGetProgControlPtr()
    {
        static TestheadConnection *DLTHConnection = NULL;
        static ProgramControl *DLProgControlPtr = NULL;
        if (DLProgControlPtr == NULL) {
            if (DLTHConnection == NULL) {
                DLTHConnection = new TestheadConnection(tr_sp->tester_name, tr_sp->test_head+1);
                if (DLTHConnection == NULL)
                    return NULL;
                if (DLTHConnection -> getStatus() != EVXA::OK) {
                    delete DLTHConnection;
                    DLTHConnection = NULL;
                    return NULL;
                }
            }
            DLProgControlPtr = new ProgramControl(*DLTHConnection);
        }
        return DLProgControlPtr;
    }

    // local Methods only legal to call from within a SHRMem lock;
    enum LCL_DLOG_FILE_STATUS {
        DLOG_FILE_OK = 0,
        DLOG_BACKUP_OK,
        DLOG_BAD_NAME,
        DLOG_BACKUP_FAILED,
        DLOG_CLIENT_FAILED,
        DLOG_SAVE_FAILED
    };
    // Added addClient so utlrt doesn't send a command to unisonif to do the addClient.
    // Sending the command to unisonif caused issues in that unisonif did all commands in it's socket at that time.
    // Limited this function to only work with EV_IO_TYPE EV_IO_TYPE_FILE since that is all utlrt needs.
    LCL_DLOG_FILE_STATUS smlock_addClient(EV_IO_FLUSH the_flush_type,
                                          unsigned int the_stream_list,
                                          char* the_socket_path,
                                          const char the_display_name[],
                                          const char* client_name,
                                          bool create_backup,
                                          char* err_msg,
                                          bool skipEVXAStreams)
    {
        EV_IO_TYPE the_io_type = EV_IO_TYPE_FILE;
        LCL_DLOG_FILE_STATUS status = DLOG_FILE_OK;
        char backup_name[PATH_MAX+1];
        boolean backup_done = FALSE;
        sprintf(err_msg, "%s", "\0");

        if (*client_name == '\0') {   // translated string is empty
            sprintf(err_msg, "Invalid client name" );
            status = DLOG_BAD_NAME;
            return status;
        }
        else if (the_io_type == EV_IO_TYPE_FILE) {
            // This file checking and backup code should probably be moved to
            // evxio/fileio to avoid duplication (e.g. in optool/ss_streams.cxx).

            // if backup flag set, check to see if the file already exists and back 
            // it up, otherwise just go ahead and overwrite it...

            bool isPipe = false;
            struct stat l_stat;
        
            if (stat(client_name, &l_stat) == 0) { // file exists, check if it is a pipe.
                if (S_ISFIFO(l_stat.st_mode)) isPipe = true;
            }

            if (create_backup & !isPipe) {
                if (strlen(client_name) <= (PATH_MAX - 7)) {
                    if (access(client_name, F_OK) == 0) {
                        int count = 1;
    
                        do {
                            sprintf(backup_name, "%s.bak.%02d", client_name, count++);
                        }
                        while (access(backup_name, F_OK) == 0);

                        if (rename(client_name, backup_name) != 0) {
                            sprintf(err_msg, "Unable to create backup file: %s",
                                    strerror(errno));
                            status = DLOG_BACKUP_FAILED;
                        }
                        else
                            backup_done = TRUE;
                    }
                }
                else {
                    sprintf(err_msg, "Unable to create backup for file %s", client_name);
                    status = DLOG_BACKUP_FAILED;
                }
            }
        }

        // Return if failure
        if (status != DLOG_FILE_OK)
            return status;

        // call the original version of addClient with the new name...
        // add client to evxio -- if successful and need to spawn dv or apps, spawn.
        // If unable to spawn, delete the client from evxio.
        if (LtxUnitTestProgram) 
            smlock_add_unit_test_io(the_stream_list, client_name);	// the slot number is in the_stream_list from caller
        // Skip the EVXA bit below for some datalogs, like RITdb
        else if (!skipEVXAStreams) {
            TestheadConnection *d_cxn = smlock_DLGetProgControlPtr()->getTestheadConnection();
            d_cxn->clearStatus();
        
            // const chast client_name here because EVXA requires it
            // Even though EVXA doesn't need it to be non-const,
            // changing EVXA would break existing clients.
            if (d_cxn->addClient( const_cast<char*>(client_name), the_io_type,
                                  the_flush_type,
                                  the_stream_list,
                                  the_socket_path,
                                  the_display_name ) != EVXA::OK) {
                sprintf(err_msg, d_cxn->getStatusBuffer() );
                status = DLOG_CLIENT_FAILED;
            }
        }

        if (status == DLOG_FILE_OK && backup_done) {
            sprintf(err_msg, "Created backup file %s",backup_name);
            status = DLOG_BACKUP_OK;
        }

        return status;
    }

    // Added delClient so utlrt doesn't send a command to unisonif to do the delClient.
    // Sending the command to unisonif caused issues in that unisonif did all commands in it's socket at that time.
    // Limmited this function to only work with EV_IO_TYPE EV_IO_TYPE_FILE since that is all utlrt needs.
    LCL_DLOG_FILE_STATUS smlock_delClient(boost::filesystem::path const & openFilename,
                                          boost::filesystem::path const & finalFilename,
                                          std::stringstream & errStrm,
                                          bool skipEVXAStreams,
                                          int dlogSlot)
    {
        EV_IO_TYPE the_io_type = EV_IO_TYPE_FILE;
        LCL_DLOG_FILE_STATUS status = DLOG_FILE_OK;

        if (LtxUnitTestProgram)
            smlock_close_unit_test_io(openFilename.c_str());
        else if (!skipEVXAStreams) {
            TestheadConnection *d_cxn = smlock_DLGetProgControlPtr()->getTestheadConnection();
            d_cxn->clearStatus();
            if (d_cxn->deleteClient( const_cast<char*>(openFilename.c_str()), the_io_type ) != EVXA::OK) {
                errStrm << d_cxn->getStatusBuffer();
                status = DLOG_CLIENT_FAILED;
            }
        }

        // If this was an STDF dlog file opened with a temporary extension ("_open"), we need to
        // rename it.
        // Admittedly, handling special cases like this in a low-level library method is pretty
        // ugly, but that's the only way we can be sure that the file will be properly renamed
        // even if the client delete isn't the result of a dlog event (for example, if it's
        // deleted automatically on program unload).

        if (the_io_type != EV_IO_TYPE_FILE)
            return status;

        // If the open and final filenames match, no need to do anything
        if (openFilename == finalFilename)
            return status;

        if (boost::filesystem::exists(finalFilename))
        {
            try {
                boost::filesystem::path backupFilename = finalFilename;
                backupFilename += ".bak.01";
                // If the final file already exists, we need to try and back it up:
                size_t count = 1;
                while (boost::filesystem::exists(backupFilename)) {
                    std::stringstream num;
                    num << std::setfill('0') << std::setw(2) << count;
                    backupFilename.replace_extension(num.str());
                    ++count;
                }
                // Attempt to rename the existing file to the new backup filename
                boost::filesystem::rename(finalFilename, backupFilename);
                LTXC::Uxi::fileChangeEvent(LTXC::Uxi::FileChangeType::Renamed, -1, finalFilename.string(), backupFilename.string());
            }
            // Boost will throw exceptions for permission/other errors
            catch(std::exception & ex) {
                errStrm << "Unable to create backup file: " << ex.what();
                status = DLOG_BACKUP_FAILED;
            }
        }

        try {
            boost::filesystem::rename(openFilename, finalFilename);
            LTXC::Uxi::fileChangeEvent(LTXC::Uxi::FileChangeType::ClosedAndRenamed, dlogSlot, openFilename.string(), finalFilename.string());
        }
        catch(std::exception & ex) {
            errStrm << "Unable to save file " << openFilename.string() << ": " << ex.what();
            status = DLOG_SAVE_FAILED;
        }

        return status;
    }

    const char* get_datalog_type(boost::filesystem::path finalFilename)
    {
        using namespace boost::xpressive;
        auto extension = finalFilename.extension();
        static sregex rex = sregex::compile(R"(^\.std.*$)");
        if (regex_match(extension.string(), rex))
            return "STDF";
        else if (extension == ".txt")
            return "ASCII";
        else if (extension == ".ritdb")
            return "FILE";
        return "\0";
    }

    bool lcl_CheckForFileOpen(lcl_DatalogData *data)
    {
        if (!data) return false;
        if (data->_afterFileClosed)
            return false;
        const char *dtype = "";  // datalogType for StateNotification

        auto outputType = data->_formatType;
        UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));

        // If this slot already had an io stream and it doesn't match the EVXA stream
        FILE *ios = get_execfp(IO_D0 + data->_slot);
        if (data->_lastIOS != ios) {
            // something changed, close the current stream
            // We'll reopen down below
            if ((data->_fileOpen == true) && (data->_loadMethod == true))  // file changed
                lcl_CheckForFileClose(data, true, true);
        
            data->_outputBuff = NULL;
        }

        data->_loadMethod = false;  // set to false until Installed again.

        // If an _outputBuff is set or _fileOpen is set, the file is open
        // and we can return early
        if ((data->_outputBuff != NULL) || (data->_fileOpen == true)) {
            // if file didn't close then put lastIOS back to the descriptor.
            if (data->_fileOpen == true)
                data->_lastIOS = ios;
            return true;
        }

        // Get the filename set for this datalog slot
        const char* dlogFname = EV_CURTP->GetFileDestination(data->_slot);
        if (dlogFname) {
            SharedMemory::lock shmLock;

            ProgramControl *ProgCtrl = LtxUnitTestProgram ? nullptr : smlock_DLGetProgControlPtr();
            bool GoodFile = false;
            // Bypass the need for ProgramControl/EVXA if running in a unit test
            if (ProgCtrl || LtxUnitTestProgram) {
                // Set the dlog setup time expression in case it is used as part of
                // the destination filename string...
                EV_CURTP->SetDlogSetupTime(ev_GetTime(ev_GetTime(), "%Y%m%d%H%M%S"));
                if (!LtxUnitTestProgram)
                    ProgCtrl->clearStatus();

                // If we're in ILQA mode, 'ILQASuffix' needs to be replaced with _ILQA
                bool isILQA = (data->_dlogType == DLOG_ILQA);

                // Do the substitutions for the filename (Expr's, TestProg.*, getenv, ILQA, IMA)
                boost::filesystem::path finalFilename = UTLDatalogManager::TranslateDatalogFilename(dlogFname, isILQA);
                boost::filesystem::path openFilename = finalFilename;

                dtype = get_datalog_type(finalFilename);

                // If this is an STDF binary file, add "_open" to the file extension so other
                // processes will not attempt to read it while it is still open for writing.  The
                // original filename will be restored when deleteClient() is called to close the
                // file. (Do the same for '.txt' files and '.ritdb').
                if (dtype[0] != '\0') {
                    openFilename += "_open";
                    data->_isTempFile = true;
                }
                else
                    data->_isTempFile = false;

                internalMethod->setOpenFileName(openFilename.string());
                data->_finalFileName = finalFilename.string();

                unsigned int streams = DLUSER0 >> data->_slot;             // For this index, set the correct I/O stream mask.
                // Use previous stream settings while opening new client
                unsigned int prev_streams = data->_streamCache;
                streams |= prev_streams;

                char err_msg[BUFSIZ];
                sprintf(err_msg, "%s", "\0");

                bool skipEVXAStreams = false;
                switch(outputType) {
                case UTL::DatalogMethod::OutputType::RIT_DATABASE:
                case UTL::DatalogMethod::OutputType::RIT_STREAM:
                    skipEVXAStreams = true;
                default:
                    break;
                }
                LCL_DLOG_FILE_STATUS fstatus = smlock_addClient(EV_IO_FLUSH_TEST, LtxUnitTestProgram ? IO_D0 + data->_slot : streams, NULL, ":0.0", openFilename.c_str(), TRUE, err_msg, skipEVXAStreams);

                if (fstatus == DLOG_FILE_OK)
                    GoodFile = true;
                else if (fstatus == DLOG_BACKUP_OK) {
                    fprintf(stderr, "Datalog file %s already exists.\n", openFilename.c_str());
                    fprintf(stderr, "%s\n", err_msg);
                    GoodFile = true;
                }
                else if (fstatus == DLOG_BACKUP_FAILED) {
                    fprintf(stderr, "Datalog file %s already exists.\n", openFilename.c_str());
                    fprintf(stderr, "%s\n", err_msg);
                }
                else {
                    bool try_again = true;
                    while(try_again) {
                        try_again = false;
                        char temp_msg[4096];
                        snprintf(temp_msg, sizeof(temp_msg), "ERROR! Unable to open datalog file %s\n%s\nDo you want to try to open the file again?\nEntering No will continue without any datalog captured for this stream.",
                                 openFilename.c_str(), err_msg);
                        if (tr_error_handler(::ERR_YES_NO, TRIGGER, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, temp_msg)) {
                            fstatus = smlock_addClient(EV_IO_FLUSH_TEST, LtxUnitTestProgram ? IO_D0 + data->_slot : streams, NULL, ":0.0", openFilename.c_str(), TRUE, err_msg, skipEVXAStreams);
                            if ((fstatus != DLOG_FILE_OK) && (fstatus != DLOG_BACKUP_OK))
                                try_again = true;
                            else
                                GoodFile = true;
                        }
                    }
                }

                // Something went wrong:
                if (!GoodFile) {
                    char temp_msg[512] = "";
                    snprintf(temp_msg, 512, "Unable to open datalog file %s\n    %s\n", openFilename.c_str(), err_msg);
                    tr_error_handler(::ERR_SEVERE, TRIGGER, TR, "ERROR_1_STR", 0,  __FILE__, __LINE__, temp_msg);
                    data->_openFileName.clear();
                    data->_isTempFile = false;
                    data->_fileError = true;
                    return false;
                }

                data->_openFileName = openFilename.string();
                data->_fileOpen = true;

                // RITdb and RIT streams open on first use of the stream object itself
                // The RIT stream also does not open a file, so the message below would
                // be wrong.
                if (!skipEVXAStreams) {
                    // Client added, file opened
                    fprintf(stderr, "Opened datalog file %s\n", openFilename.c_str());
                    // Get the FILE* set by addClient
                    FILE *fp = get_execfp(IO_D0 + data->_slot);
                    if (fp) {
                        data->_lastIOS = fp;
                        data->_socket = std::make_shared<Cosmos::Socket>(fileno(fp));
                        data->_outputBuff = data->_socket.get();
                        if (data->_installedMethods) {
                            data->_installedMethods -> SetOutput(data->_formatName.c_str(), data->_outputBuff);
                            if (data->_formatType == UTL::DatalogMethod::BINARY)         // Might be STDF
                                Datalog::StdfServer::ReportFileOpen(data->_slot, fileno(fp));
                        }
                    }
                }

                // send the datalogChange StateNotificaiton &/or ProgramEvent
                // We don't want to send the notifications if it is an internal datalog like tssm for cgem.
                // We also don't want to send a StateNotification is running from a unit test as EVXA won't be set up then
                // but we do send the ProgramEvent
                if (dtype[0] != '\0') {
                    if (!LtxUnitTestProgram) {
                        STS sts;
                        EV_CURTP->GetStateNotificationPtr()->datalogChange(EVX_DATALOG_OPEN, dtype, finalFilename.c_str(), openFilename.c_str(), sts);
                    }
                    LTXC::Uxi::fileChangeEvent(LTXC::Uxi::FileChangeType::Opened, data->_slot, openFilename.string(), "");
                }
                return true;
            }
        }

        if (ios) {
            // process stream coming from IO itself
            if (ios == stderr)
                data->_outputBuff = &std::cerr;
            else if (ios == stdout)
                data->_outputBuff = &std::cout;
            else {
                data->_socket = std::make_shared<Cosmos::Socket>(fileno(ios));
                data->_outputBuff = data->_socket.get();
            }
            if (data->_installedMethods)
                data->_installedMethods -> SetOutput(data->_formatName.c_str(), data->_outputBuff);
            data->_lastIOS = ios;
            return true;
        }
        return false;
    }

    bool lcl_CheckForFileClose(lcl_DatalogData *data, bool is_partial, bool force_close) {
        if (!data) return false;

        bool retval = false;
        const char *dtype = "";  // datalogType for StateNotification
        if ((data->_fileOpen) && (force_close || lcl_CheckForSummaryClose(data, is_partial))) {
            auto outputType = data->_formatType;

            // For RITdb and MQTT, we will skip EVXA stream stuff
            // We also skip it for unit tests
            bool skipEVXAStreams = false;
            switch(outputType) {
            case UTL::DatalogMethod::OutputType::RIT_DATABASE:
            case UTL::DatalogMethod::OutputType::RIT_STREAM: {
                // Ensure RITdb outputs are closed
                UTLDatalogMethod *internalMethod(UTLDatalogMethod::accessUserUtlMethod(data->_installedMethods));
                if (internalMethod)
                    internalMethod->resetRITdbOutputs();
                
                skipEVXAStreams = true;
            }
            default:
                break;
            }

            std::string const & filename = data->_openFileName;

            // The EVXA APIs below require a non-const char* and correcting EVXA at this point is risky
            // Eventually, update this code to use UXI
            char *filenameNonConstCstr = const_cast<char*>(filename.c_str());

            SharedMemory::lock shmLock;
            std::stringstream errStrm;
            if (!filename.empty()) {
                // If we need to notify EVXA, do so:
                if (!skipEVXAStreams && !LtxUnitTestProgram) {
                    ProgramControl *ProgCtrl = smlock_DLGetProgControlPtr();
                    ProgCtrl->clearStatus();

                    // Store current streams. This will be used for opening same client next time.
                    unsigned int curr_streams = ProgCtrl->getTestheadConnection()->getStreams(filenameNonConstCstr, EV_IO_TYPE_FILE);
                    data->_streamCache = curr_streams;
                }

                boost::filesystem::path openFilename = filename;
                boost::filesystem::path finalFilename = data->_finalFileName;
                LCL_DLOG_FILE_STATUS fstatus = smlock_delClient(openFilename, finalFilename, errStrm, skipEVXAStreams, data->_slot);

                if (fstatus == DLOG_FILE_OK)
                    retval = true;

                if (retval == true) {
                    data->_isTempFile = false;

                    fprintf(stderr, "Closed datalog file %s\n", finalFilename.c_str());
                    data->_openFileName.clear();

                    // Find the suffix of the datalog to send the datalogChange StateNotification
                    dtype = get_datalog_type(finalFilename);

                    // send the datalogChange StateNotificaiton
                    // We don't want to send the notification if it is an internal datalog like tssm for cgem.
                    // Or if we're in a unit test which doesn't have EVXA
                    if (!LtxUnitTestProgram && dtype[0] != '\0') {
                        STS sts;
                        EV_CURTP->GetStateNotificationPtr()->datalogChange(EVX_DATALOG_CLOSE, dtype, finalFilename.c_str(), openFilename.c_str(), sts);
                    }
                }
                else {
                    std::stringstream errors;
                    errors << "Unable to close datalog file " << filename << "\n    " << errStrm.str() << '\n';
                    tr_error_handler(::ERR_ADVISORY, TRIGGER, TR, "ERROR_1_STR", 0,  __FILE__, __LINE__, errors.str().c_str());
                }
            }

            data->_openFileName.clear();
            data->_fileOpen = false;
            data->_afterFileClosed = true;
            data->_fileError = false;
            data->_socket.reset(); // release the shared ptr
            data->_outputBuff = NULL;
            data->_lastIOS = NULL;
            // SPR144324
            data->_waferStarted = false;
            data->_endOfLotDone = false;
            if (data->_installedMethods != NULL)
                data->_installedMethods -> SetOutput(data->_formatName.c_str(), &std::cerr);
            Datalog::StdfServer::ReportFileClose(data->_slot);
        }
        return retval;
    }

    bool lcl_CheckForSummaryClose(lcl_DatalogData *data, bool is_partial)
    {
        if (!data) return false;
        if (_UnloadFlag) return true;                            // force a summary on Unload of the program
        Expr *freqexp = EV_CURTP->GetDlgFileFreq(data->_slot);
        if (freqexp != NULL) {
            int filefreq = freqexp->GetIntValue();
            switch (filefreq) {
            case EV_FREQ_LOT:                   // Close file on Final Lot Summary
                if ((is_partial == false) && (EV_CURTP -> GetClearFinal()))
                    return true;
                break;
            case EV_FREQ_SUBLOT:                // Close file for any Final Summary
                if (((is_partial == false) && (EV_CURTP -> GetClearFinal())) || ((is_partial == false) && (EV_CURTP -> GetClearPartial())))
                    return true;
                break;
            case EV_FREQ_WAFER:
                if (_EOWFlag) {                 // Only close the file if this Sublot Summary was generated by an EndOfWafer event...
                    if (((is_partial == false) && (EV_CURTP -> GetClearFinal())) || ((is_partial == true) && (EV_CURTP -> GetClearPartial())))
                        return true;
                }
                break;
            default:
                break;
            }
        }
        return false;
    }

    void lcl_EnableProdOrILQADatalog(lcl_DatalogData *data)
    {
        if (!data || !data->_installedMethods) return;
        
        if (IsILQARunning) {
            if ((_NumILQADlogs == 0) || (data->_dlogType == DLOG_ILQA))
                data->_dlogEnabled = true;
            else
                data->_dlogEnabled = false;      
        }
        else {
            if (data->_dlogType == DLOG_PRODUCTION) 
                data->_dlogEnabled = true;
            else
                data->_dlogEnabled = false;
        }
    }

    // Helper local print methods:
    void lcl_DLOutputBorder(std::ostream &output, int len, int space) {
        char buff[1024];
        memset(buff, '-', len);
        buff[len] = '\0';
        output << buff;
        if (space > 0)
            output << setw(space) << " "; 
    }

    void lcl_DLOutputSummaryBinHeader(std::ostream &output) {
        output << left << setw(4+2) << "P/F" << setw(5+2) << "SWBin" << setw(5+2) << "HWBin" << setw(34+2) << "Bin Name" << setw(10+2) << "Count" << setw(10) << "Percent" << endl; 
        lcl_DLOutputBorder(output, 4, 2);
        lcl_DLOutputBorder(output, 5, 2);
        lcl_DLOutputBorder(output, 5, 2);
        lcl_DLOutputBorder(output, 34, 2);
        lcl_DLOutputBorder(output, 10, 2);
        lcl_DLOutputBorder(output, 10, 0);
        output << endl;
    }

    void lcl_DLDefaultSummary(bool is_partial) {
        std::ostream *outputp = &std::cout;
        FILE *sfile = get_execfp(IO_SUM);
        Cosmos::Socket *temp_sock = NULL;
        if (sfile != NULL) {
            temp_sock = new Cosmos::Socket(fileno(sfile));
            if (temp_sock != NULL)
                outputp = temp_sock;
        }
        std::ostream &output = *outputp;
        StringS FileName;
        StringS ProgName;
        StringS UserName;
        StringS DUTName;
        StringS LotID;
        StringS SublotID;
        StringS LotStat;
        StringS LotType;
        StringS LotDesc;
        StringS ProdID;
        StringS WaferID;
        StringS FabID;
        StringS LotStart;
        StringS Shift;
        StringS Operator;
        StringS TesterName;
        StringS FlowName;
        StringS DIBName;
        StringS LimitTableName;   
        StringS CurLocalTime;
        StringS CurGMTime;
        StringS PHName;
        StringS SumHdr;
        StringS TestMode;
        // Bin Info
        BinInfoArrayStruct BinInfo;
        // Pass/Fail totals
        BinCountStruct Passes;
        BinCountStruct Fails;
        TSRInfoStruct TSRInfo;

        if (RunTime.GetBinInfo(BinInfo, Passes, Fails)) {
            FileName = TestProg.GetLotInfo("TestProgFileName");
            ProgName = TestProg.GetLotInfo("ProgramName");
            UserName = TestProg.GetLotInfo("UserName");
            DUTName = TestProg.GetLotInfo("DeviceName");
            LotID = TestProg.GetLotInfo("LotID");
            SublotID = TestProg.GetLotInfo("SubLotID");
            LotStat = TestProg.GetLotInfo("LotStatus");
            LotType = TestProg.GetLotInfo("LotType");
            LotDesc = TestProg.GetLotInfo("LotDescription");
            ProdID = TestProg.GetLotInfo("ProductID");
            WaferID = TestProg.GetLotInfo("WaferID");
            FabID = TestProg.GetLotInfo("FabID");
            LotStart = TestProg.GetLotInfo("LotStartTime");
            Operator = TestProg.GetLotInfo("OperatorID");
            TesterName = TestProg.GetLotInfo("TesterName");
            FlowName = TestProg.GetLotInfo("ActiveFlow");
            DIBName = TestProg.GetLotInfo("ActiveLoadBoard");
            LimitTableName = TestProg.GetActiveLimitTable().GetName();
            PHName = TestProg.GetLotInfo("ProberHander");
            SumHdr = TestProg.GetLotInfo("SummaryHeader");
            CurLocalTime = TestProg.GetCurrentLocalTime();
            CurGMTime = TestProg.GetCurrentGMTime();
            bool TSRValid = RunTime.GetTSRInformation(TSRInfo);

            TestMode = TestProg.GetLotInfo("TestMode");
            if (TestMode.Length() == 0)
                TestMode = (IsILQARunning ? "QA" : "Production");
            
            output << endl << endl << "UNISON DEFAULT ASCII SUMMARY:";
            if (is_partial == false)
                output << right << setw(20) << "FINAL SUMMARY" << endl << endl;
            else
                output << right << setw(20) << "SUBLOT SUMMARY" << endl << endl;
            output << left << setw(18) << "FILE NAME" << ": " << FileName << endl;
            output << left << setw(18) << "PROGRAM NAME" << ": " << ProgName << endl;
            output << left << setw(18) << "USER NAME" << ": " << UserName << endl;
            output << left << setw(18) << "DEVICE NAME" << ": " << DUTName << endl;
            output << left << setw(18) << "LOT ID" << ": " << LotID << endl;
            output << left << setw(18) << "SUBLOT ID" << ": " << SublotID << endl;
            output << left << setw(18) << "LOT STATUS" << ": " << LotStat << endl;
            output << left << setw(18) << "LOT TYPE" << ": " << LotType << endl;
            output << left << setw(18) << "LOT DESCRIPTION" << ": " << LotDesc << endl;
            output << left << setw(18) << "PRODUCT ID" << ": " << ProdID << endl;
            output << left << setw(18) << "WAFER ID" << ": " << WaferID << endl;
            output << left << setw(18) << "FAB ID" << ": " << FabID << endl;
            output << left << setw(18) << "LOT START TIME" << ": " << LotStart << endl;
            output << left << setw(18) << "SHIFT" << ": " << Shift << endl;
            output << left << setw(18) << "OPERATOR ID" << ": " << Operator << endl;
            output << left << setw(18) << "TESTER NAME" << ": " << TesterName << endl;
            output << left << setw(18) << "ACTIVE FLOW" << ": " << FlowName << endl;
            output << left << setw(18) << "ACTIVE LOADBOARD" << ": " << DIBName << endl;
            output << left << setw(18) << "ACTIVE LIMITTABLE" << ": " << LimitTableName << endl;
            output << left << setw(18) << "LOCAL TIME" << ": " << CurLocalTime << endl;
            output << left << setw(18) << "GM TIME" << ": " << CurGMTime << endl;
            output << left << setw(18) << "PROBER/HANDLER" << ": " << PHName << endl;
            output << left << setw(18) << "HEADER" << ": " << SumHdr << endl;
            output << left << setw(18) << "MODE" << ": " << TestMode << endl;
            output << endl << endl;

            if (TSRValid) {
                int num_recs = TSRInfo.TestNum.GetSize();
                if (num_recs > 0) {
                                            // output the TSR header
                    output << "Test Result Summary:" << endl;
                    output << setw(8) << left << "Test_No." << "  Site  Type  Executions  Failures    % Passed  Test_Description" << endl;
                    lcl_DLOutputBorder(output, 8, 2);                // Test number
                    lcl_DLOutputBorder(output, 4, 2);                // Site
                    lcl_DLOutputBorder(output, 4, 2);                // Type
                    lcl_DLOutputBorder(output, 10, 2);               // Executions
                    lcl_DLOutputBorder(output, 10, 2);               // Failures
                    lcl_DLOutputBorder(output, 8, 2);                // % Passed
                    lcl_DLOutputBorder(output, 50, 0);               // Test Description
                    output << endl;
                    // output the TSR information
                    for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                        SITE site = *s1;
                        for (int ii = 0; ii < num_recs; ii++) {
                            output << setw(8) << right << dec << TSRInfo.TestNum[ii] << "  ";
                            output << setw(4) << right << site << "  ";
                            output << "  " << TSRInfo.TestType[ii][0] << "   ";
                            output << setw(10) << right << dec << TSRInfo.NumTested[site][ii] << "  ";
                            output << setw(10) << right << dec << TSRInfo.NumFails[site][ii] << "  ";
                            double PC = TSRInfo.PassPercent[site][ii] * 100.0;
                            output << setw(7) << fixed << setprecision(2) << PC << "%  ";
                            output << left << TSRInfo.TestText[ii] << endl;
                        }
                    }
                    output << endl;
                }
            }
                                                // output per site Bin counts
            for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
                SITE site = *s1;
                int site_total = (is_partial == false) ? (Passes.FinalSiteCount[site] + Fails.FinalSiteCount[site]) : (Passes.SiteCount[site] + Fails.SiteCount[site]);
                if (site_total > 0) {
                    output << "SITE : " << site << endl;
                    lcl_DLOutputSummaryBinHeader(output);
                    for (int ii = 0; ii < BinInfo.NumBins; ii++) {
                        unsigned int bcount = (is_partial == false) ? BinInfo.FinalSiteCount[site][ii] : BinInfo.SiteCount[site][ii];
                        if (bcount > 0) {
                            output << left << setw(4) << BinInfo.Description[ii] << "  ";
                            output << right << setw(5) << BinInfo.SWBinNumber[ii] << "  ";
                            output << right << setw(5) << BinInfo.HWBinNumber[ii] << "  ";
                            output << left << setw(34) << BinInfo.BinName[ii] << "  ";
                            output << right << setw(10) << bcount << "  ";
                            double PC = (double(bcount) / double(site_total)) * 100.0;
                            output << right << setw(9) << fixed << setprecision(3) << PC << "%" << endl;
                        }
                    }
                    lcl_DLOutputBorder(output, 78, 0);
                    output << endl << endl;
                }
            }
            // output total Bin counts
            int total = (is_partial == false) ? (Passes.FinalCount + Fails.FinalCount) : (Passes.Count + Fails.Count);
            output << "TOTALS :" << endl;
            lcl_DLOutputSummaryBinHeader(output);
            for (int ii = 0; ii < BinInfo.NumBins; ii++) {
                if (BinInfo.BinName[ii].Length() > 0) {
                    unsigned int bcount = (is_partial == false) ? BinInfo.FinalCount[ii] : BinInfo.Count[ii];
                    output << left << setw(4) << BinInfo.Description[ii] << "  ";
                    output << right << setw(5) << BinInfo.SWBinNumber[ii] << "  ";
                    output << right << setw(5) << BinInfo.HWBinNumber[ii] << "  ";
                    output << left << setw(34) << BinInfo.BinName[ii] << "  ";
                    output << right << setw(10) << bcount << "  ";
                    double PC = ((total > 0) && (bcount > 0)) ? (double(bcount) / double(total)) * 100.0 : 0.0;
                    output << right << setw(9) << fixed << setprecision(3) << PC << "%" << endl;
                }
            }
            lcl_DLOutputBorder(output, 78, 0);
            output << endl << endl;
            int npass = (is_partial == false) ? Passes.FinalCount : Passes.Count;
            double PP = ((total > 0) && (npass > 0)) ? (double(npass) / double(total)) * 100.0 : 0.0;
            int nfail = (is_partial == false) ? Fails.FinalCount : Fails.Count;
            double FP = ((total > 0) && (nfail > 0)) ? (double(nfail) / double(total)) * 100.0 : 0.0;
            output << setw(41) << " " << "Total Passed : " << right << setw(10) << npass << "  " << right << setw(9) << fixed << setprecision(3) << PP << "%" << endl;
            output << setw(41) << " " << "Total Failed : " << right << setw(10) << nfail << "  " << right << setw(9) << fixed << setprecision(3) << FP << "%" << endl;
            output << setw(41) << " " << "Total Tested : " << right << setw(10) << total << endl << endl;
        }
        if (temp_sock != NULL)
            delete temp_sock;
    }
}
