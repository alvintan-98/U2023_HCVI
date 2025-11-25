////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_install.cxx
// Created:     Mar 02, 1999
//
// Description: Process to install the dynamic-linked into Ev_exec.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/02/99  rst  Initial implementation by rajanee
//              02/25/99  rst  Adding DLLInfo - an temporary information for
//                             storing the necessary evso related-stuff, during
//                             recompilation from the methodTool.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#define RST_DBG "--RST--<" << __FILE__ << "@" << __LINE__ << ">"
#include <dlfcn.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdio.h>
// License OK demangle: __cxxabiv1::demangle, used just like abi::__cxa_demangle
#include "include/cxa_demangle.h"

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <DLL_Installation.hxx>
#include <dll_method.hxx>
#include <filestuff.h>
#include <TestProg.hxx>

#include <VirtNamePool.hxx>
#include <Profiler/Region_Timer.hxx>
#include <EVO_ExternalRef.hxx>
#include <UTL_BaseMid.h>
#include <UTL_ApplicationLibrary.h>
#include <SaveException.h>
#include <string>
#include <boost/filesystem.hpp>

#include "cosmlib/process/ProcessInfo.h"

#include "restricted_file_access/Fuse.h"
#include "restricted_file_access/Server.h"
#include "encryption/EncryptionInterface.h"

#include "BacktraceSupport.h"

using namespace std;
namespace bfs = boost::filesystem;

// GLOBAL VARIABLES ************************************************************
static EV_RefString UNLINKED("U: ");
static EV_RefString DYNAMIC("D: ");
static EV_RefString SPACES("      ");
static EV_RefString ASTERISK("    * ");
static EV_RefString EOL("\n");

// CLASS DESCRIPTION ***********************************************************
// DESCRIPTION: A temporary storage of the dynamic link information -- the full
//              name of the .evso, the path as shown in the .eva, and an integer
//              indicating whether to be saved into .eva
class DLLInfo
{
public:
    DLLInfo(const char* the_filename = 0, int the_save = 0,
            const char* the_path_in_eva = 0, BaseSymbol* the_extref = NULL); // DLLInfo::DLLInfo

    ~DLLInfo(void)
    {
        if (my_filename)
            free(my_filename);
        if (my_path_in_eva)
            free(my_path_in_eva);

        my_filename    = NULL;
        my_path_in_eva = NULL;
        my_saved       = 0;
        my_extref      = NULL;
    } // DLLInfo::~DLLInfo

    const char* get_filename(void) const
    {
        return (my_filename ? my_filename : "");
    } // DLLInfo::get_filename

    const char* get_path_in_eva(void) const
    {
        return (my_path_in_eva ? my_path_in_eva : "");
    } // DLLInfo::get_path_in_eva

    int to_be_saved(void) const
    {
        return (my_saved);
    } // DLLInfo::to_be_saved


    int is_empty(void) const
    {
        return ((my_filename == NULL) || (my_filename[0] == 0));
    } // DLLInfo::is_empty


    int same_filename(const char* the_filename) const
    {
        return ((the_filename && the_filename[0])
                    ? (strcmp(the_filename, get_filename()) == 0)
                    : 0);
    } // DLLInfo::same_filename

    void path_in_eva(int the_saved, const char* the_path_in_eva)
    {
        if (my_path_in_eva)
            free(my_path_in_eva);

        my_path_in_eva = NULL;
        my_saved       = the_saved;

        if (the_path_in_eva && the_path_in_eva[0])
            my_path_in_eva = strdup(the_path_in_eva);
    } // DLLInfo::path_in_eva

    void update_extref(EVSODescription* the_dscp)
    {
        if (my_extref && the_dscp)
            switch (my_extref->GetType())
            {
            case EV_EXTERNAL_REF:
                ((EVO_ExternalRef*)my_extref)->update_internal(the_dscp);
                break;
            case EV_APPL_LIB:
                the_dscp->SetExternalRef(my_extref);
                break;
            default:
                break;
            }
    }

private:
    char*       my_filename;    // the evso filename
    char*       my_path_in_eva; // the path as shown in the test program, .eva
    int         my_saved;       // indication to be saved in the test program
    BaseSymbol* my_extref;      // For OP, use EVO_ExternalRef to save
};                              // class DLLInfo */

DLLInfo::DLLInfo(const char* the_filename, int the_save,
                 const char* the_path_in_eva, BaseSymbol* the_extref)
    : my_filename(NULL)
    , my_path_in_eva(NULL)
    , my_saved(the_save)
    , my_extref(the_extref)
{
    if (the_filename && the_filename[0])
        my_filename = strdup(the_filename);
    if (my_extref)
        ((EVO_ExternalRef*)my_extref)->unlink_method();

    path_in_eva(the_save, the_path_in_eva);
} // DLLInfo::DLLInfo

// CONSTANT DECLARATION ********************************************************

const char* DLL_Installation::CLOSE_ALL_DLLS = "CLOSE_ALL_DLLS";

// GLOBAL VARIABLE DECLARATION *************************************************

// This is for compiling the method -- need to save before closing and reopening
static PointerKeeper<DLLInfo> unique_saved_for_compiling;
static int                    is_foreman_process = 0;
void                          ev_install_dlmid(void);
int                           is_foreman_running(void)
{
    return is_foreman_process;
} // is_foreman_running */

//------------------------------------------------------------------------------
// RETURNS: position in the keeper of the found evso fullname
// RECEIVE: the_keeper   - the list of all the evso information
//          the_fullname - the fullname of the evso file
static int found_in_dll_keeper(PointerKeeper<DLLInfo>& the_keeper,
                               const char*             the_fullname)
{
    for (int jj = 0; jj <= the_keeper.get_last(); jj++)
        if (the_keeper[jj] && !the_keeper[jj]->is_empty() && the_keeper[jj]->same_filename(the_fullname))
            return jj;

    return -1;
} // found_in_dll_keeper */

//------------------------------------------------------------------------------
static string getDlError(const char* filename)
{
    static const char* undefined = ": undefined symbol: ";
    static const char* undefMsg  = "Undefined symbol: ";

    char* err = dlerror();
    if (!err)
        return "";

    // demangle the undefined symbol name
    const char* found = strstr(err, undefined);
    if (found)
    {
        char        buf[1024];
        int         status;
        const char* symbol    = found + strlen(undefined);
        char*       demangled = __cxxabiv1::demangle(symbol, 0, 0, &status);

        if (status == 0)
        { // demangled successfully
            EV_RefString curVer, libVer;
            if (UTL_ApplicationLibrary::largerLibVersion(filename, curVer, libVer))
                // libVer > curVer
                sprintf(buf, "%s%s\n\n"
                             "   This may be due to the library using syntax not supported "
                             "by this release. To verify this, try recompiling your library "
                             "using MethodCompiler -force option or by forcing in TestTool. "
                             "You will get compilation errors if your library is using "
                             "unsupported syntax.\n"
                             "    Current Revision       = %s\n"
                             "    Library Built Revision = %s\n",
                        undefMsg, demangled, curVer.getSafeString(), libVer.getSafeString());
            else // libVer <= curVer
                sprintf(buf, "%s%s\n", undefMsg, demangled);
        }
        else
            sprintf(buf, "%s%s", undefMsg, symbol);

        free(demangled);
        return buf;
    }

    return err;
}

//------------------------------------------------------------------------------
// PURPOSE: create instance and install the dynamic-linked library file given.
// RECEIVE: the_name      - the name of the method to be installed.
//          the_filename  - the dynamic-linked library file.
//          the_link      - the link type LINK or UNLINK.
//          the_no_prompt - indicate whether to prompt the user for answer.
DLL_Installation::DLL_Installation(const char* the_name,
                                   const char* the_filename,
                                   link_type   the_link,
                                   short       the_no_prompt,
                                   short       the_no_resynch)
    : my_method(the_name)
    , my_filename(the_filename)
    , my_link(the_link)
    , my_no_prompt(the_no_prompt)
    , my_from_objmgr(0)
    , my_success(0)
    , my_resynch(the_no_resynch == 0)
    , my_copyTmpFile(true)
{
    if (my_method && my_method[0])
        my_from_objmgr = (strcmp(get_method(), FR_OBJ_MGR()) == 0);

    if (my_filename && my_filename[0])
        my_success = linking_N_unlinking();
    else if (strcmp(get_method(), LINK_FROM_CONFIG()) == 0)
        my_success = link_from_config();
    else if (strcmp(get_method(), UNLINK_FROM_CONFIG()) == 0)
        my_success = unlink_from_config();
} // DLL_Installation::DLL_Installation */

//------------------------------------------------------------------------------
// PURPOSE: create instance and install the dynamic-linked library file given.
// RECEIVE: the_filename  - the dynamic-linked library file.
//          the_link      - the link type LINK or UNLINK.
DLL_Installation::DLL_Installation(const char* the_filename,
                                   link_type   the_link,
                                   bool        copyTmpFile)
    : my_method(0)
    , my_filename(the_filename)
    , my_link(the_link)
    , my_no_prompt(0)
    , my_from_objmgr(0)
    , my_success(0)
    , my_resynch(true)
    , my_copyTmpFile(copyTmpFile)
{
    if (my_filename && my_filename[0])
        my_success = linking_N_unlinking();
} // DLL_Installation::DLL_Installation */

//------------------------------------------------------------------------------
DLL_Installation::~DLL_Installation(void)
{
    my_method      = 0;
    my_filename    = 0;
    my_link        = UNKNOWN;
    my_no_prompt   = 0;
    my_from_objmgr = 0,
    my_success     = 0;
    my_resynch     = true;
} // DLL_Installation::~DLL_Installation */


//------------------------------------------------------------------------------
EV_RefString DLL_Installation::createTempEVSOname(const char* the_fullname)
{
    if (TEMPDIR4EVSO().isEmpty() || (the_fullname == NULL))
        return "";

    return (TEMPDIR4EVSO() + file_part(the_fullname));
}

//------------------------------------------------------------------------------
int DLL_Installation::getAllMethodsFrFile(VNamePool&   the_pool,
                                          vector<int>& the_legacyPos,
                                          vector<int>& the_unisonPos) const
{
    const EVSODescription* evso = EV_CURTP->dll_description(get_filename());
    if (evso == 0)
        return 0;

    int  total_methods = evso->total_methods();
    int  legacyTotal   = evm_FundementalMid::total_mids();
    bool done          = false;
    int  all_mids      = 0;

    the_legacyPos.resize(total_methods, -1);
    the_unisonPos.resize(total_methods, -1);

    for (int ii = legacyTotal - 1;
         !done && (ii >= 0) && (all_mids < total_methods); --ii)
    {
        evm_BaseMidData* mid    = (evm_BaseMidData*)evm_FundementalMid::GetMid(ii);
        void*            handle = (mid ? mid->get_dll_handle() : 0);
        if (handle == 0)
            done = true;
        else if (handle == evso->get_handle_address())
        {
            int pos            = the_pool.AddName(mid->GetName());
            the_legacyPos[pos] = ii;
            ++all_mids;
        }
    } // for

    for (int ii = UTL_MidData::total_mids() - 1;
         (ii >= 0) && (all_mids < total_methods); --ii)
    {
        // the mid data table is never compressed therefore can have holes
        // so if mid data is null we still keep iterating

        UTL_MidData* mid = UTL_MidData::GetMid(ii);
        void*        hdl = (mid ? mid->get_dll_handle() : 0);

        // this code used to expect handles always be positive numbers but
        // in fact the dlopen man page says for error conditions it returns NULL
        // sometimes we are seeing negative numbers and we are assuming that's ok
        // because dlopen actually returns (void *)
        if (hdl != 0 && hdl == evso->get_handle_address())
        {
            int pos            = the_pool.AddName(mid->GetName());
            the_unisonPos[pos] = ii;
            ++all_mids;
        }
    }

    return the_pool.NumNames();
}


//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully install the dynamic-linked library file
// PURPOSE: To insure that all the methods in the the dynamic-linked library
//          file are currently installed in the shared memory.
int DLL_Installation::insure_install_correct_dll_mid(void)
{
    Region_Timer rt("DLL_Installation::insure_install_correct_dll_mid", __FILE__, __LINE__, 0);
    TR_DEBUG1(DYNAMIC_LINK_MID, BIT_11, FALSE, "insure_install_correct_dll_mid"
                                               "\n -- File: %s",
              get_filename());

    const EVSODescription* evso = EV_CURTP->dll_description(get_filename());
    if (evso) // found, so has alread installed -- make sure all of them are
        close_dll_file((void*)evso->get_handle_address());

    return open_N_install_mid();
} // DLL_Installation::insure_install_correct_dll_mid */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully install the dynamic-linked library file
// PURPOSE: To check any necessary precautions before opening the dynamic-linked
//          library file.
int DLL_Installation::linking_dll_mid(void)
{
    Region_Timer rt("DLL_Installation::linking_dll_mid", __FILE__, __LINE__, 0);

    if ((my_method == 0) || (my_method[0] == 0))
        return open_N_install_mid();

    SharedMemory::lock shmLock;
    const BaseSymbol*  symbol = TR_FindSymbol(get_method());
    if (symbol == 0)
        return open_N_install_mid();

    void* handle = 0;
    switch (symbol->GetType())
    {
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    {
        evm_BaseMidData* mid_ptr = ((EVO_BaseMid*)symbol)->GetMidPtr();
        if (mid_ptr == 0)
            return open_N_install_mid();
        handle = mid_ptr->get_dll_handle();
        break;
    }

    case EV_MID_TM_FAMILY:
    case EV_MID_FUNC_DESCRIPTOR:
    {
        UTL_MidData* mid_ptr = ((UTL_BaseMid*)symbol)->GetMidData();
        if (mid_ptr == 0)
            return open_N_install_mid();
        handle = mid_ptr->get_dll_handle();
        // need virtual pointer to see if the mid data is null.
        break;
    }
    }

    const char* dll_path = ((ShmBaseMid*)symbol)->get_dll_path();
    TR_DEBUG1(DYNAMIC_LINK_MID, BIT_25, FALSE, "linking_dll_mid\n -- Found "
                                               "in shmem with %s",
              EV_NS(dll_path));
    if (dll_path && dll_path[0]) // shmem mid is dynamic link
    {
        if (strcmp(dll_path, get_filename()) == 0)
            close_dll_file(handle);
        else
        {
            const EVSODescription* evso = EV_CURTP->dll_description(get_filename());
            if (evso)
                close_dll_file((void*)evso->get_handle_address());
        }
    } // if dll_path found and of current shmem mid

    return open_N_install_mid();
} // DLL_Installation::linking_dll_mid */

//------------------------------------------------------------------------------
// RETURNs: non-zero if successfully update the datalog in the EV_CURTP from the
//          mid given.
// PURPOSE: Because Datalog is different from other methods, after linking or
//          unlinking, the datalog in the EV_CURTP has to be updated to the new
//          virtual pointer of new evso.
int DLL_Installation::check_N_update_datalog_mid(evm_FundementalMid* the_mid) const
{
    Region_Timer rt("DLL_Installation::check_N_update_datalog_mid", __FILE__,
                    __LINE__, 0);
    if (the_mid == 0)
        return 0;

    if (the_mid->GetMethodType() != EV_DLOG_FORMATING)
        return 0;

    {
        SharedMemory::lock shmLock;
        EVO_DLMid1d*       immediate_dlog = EV_CURTP->GetImmediateArray();
        EVO_DLMid1d*       buffered_dlog  = EV_CURTP->GetBufferedArray();

        if ((immediate_dlog->LargestDefined() < 0) && (buffered_dlog->LargestDefined() < 0))
            return 0;
    }

    SharedMemory::lock shmLock;
    ev_install_dlmid();

    return 1;
} // DLL_Installation::check_N_update_datalog_mid */
//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully install the dynamic-linked library file
// PURPOSE: To save any necessary eim virtual pointer before installing the
//          dynamic-linked library file, and update datalog in EV_CURTP.
int DLL_Installation::link_dll_mid(void)
{
    Region_Timer rt("DLL_Installation::link_dll_mid", __FILE__, __LINE__, 0);
    int          success = 0;

    int*      pos_in_table = 0;
    VNamePool mid_names;
    //int               num_mids     = 0;

    vector<int> legacyPos;
    vector<int> unisonPos;
    /*num_mids =*/getAllMethodsFrFile(mid_names, legacyPos, unisonPos);
    int mid_before_open = evm_FundementalMid::total_mids();
    success             = (is_from_objmgr() ? insure_install_correct_dll_mid()
                                : linking_dll_mid());

    int found = 0;
    int ii    = 0;
    for (ii = mid_before_open;
         ((ii < evm_FundementalMid::total_mids()) && !found);
         ii++)
        found = check_N_update_datalog_mid(evm_FundementalMid::GetMid(ii));

    // SPR148615 - always call ev_install_dlmid to ensure datalog mids are up to date in case any were added during load
    // SPR 153867 - only call ev_install_dlmid if this is a datalog mid.
    // get the mids again because we just loaded some.
    bool        found_datalog_mid = false;
    VNamePool   more_mid_names;
    vector<int> legacyPos1;
    vector<int> unisonPos1;
    int         num_utl_mids = getAllMethodsFrFile(more_mid_names, legacyPos1, unisonPos1);
    for (int ii = 0; ((ii < num_utl_mids) && !found_datalog_mid); ii++)
    {
        UTL_MidData* mid_ptr = UTL_MidData::GetMid(unisonPos1[ii]);
        if (mid_ptr && (mid_ptr->GetMidType() == UTL_MidData::DATALOG_METHOD_MID_DATA))
            found_datalog_mid = true;
    } // for
    if (found_datalog_mid)
    {
        SharedMemory::lock shmLock;
        ev_install_dlmid();
    }

    return success;
} // DLL_Installation::link_dll_mid */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully unlinked the method or library file given.
// PURPOSE: If library file is given, unlinked without reinstalling the old
//          mid.  This is because, when only library file is given, most likely
//          it is from recompiling.  If method is given, unlinked with
//          reintalling the old mid.
int DLL_Installation::unlink_dll_mid(void)
{
    Region_Timer rt("DLL_Installation::unlink_dll_mid", __FILE__, __LINE__, 0);

    TR_DEBUG1(DYNAMIC_LINK_MID, BIT_30, FALSE, "unlink_dll_mid\n -- "
                                               "Name: %s",
              EV_NS(get_method()));

    const char* mid_name = get_method();
    if ((strcmp(mid_name, DLL_Installation::CLOSE_DLL_FILE()) == 0) || (strcmp(mid_name, DLL_Installation::CLOSE_ALL_DLLS) == 0))
        return unlinking_given_file();

    SharedMemory::lock shmLock;
    const BaseSymbol*  symbol = TR_FindSymbol(mid_name);
    if (symbol == 0)
    {
        if (is_prompting())
            tr_error_handler(ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                             "DLL_UNLINK_NO_IN_SHMEM", 0, __FILE__, __LINE__,
                             mid_name);
        return 0;
    } // no symbol found

    const char* dll_path = ((ShmBaseMid*)symbol)->get_dll_path();
    if ((dll_path == 0) || (dll_path[0] == 0))
    {
        if (is_prompting())
            tr_error_handler(ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                             "DLL_UNLINK_STATIC_MID", 0, __FILE__, __LINE__,
                             mid_name);
        return 0;
    } // not dynamic link

    if (get_filename() && strcmp(dll_path, get_filename()))
    {
        if (is_prompting())
            tr_error_handler(ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                             "DLL_UNLINK_FR_DIFF_FILE", 0, __FILE__, __LINE__,
                             mid_name, get_filename(), mid_name, dll_path,
                             mid_name);
        return 0;
    } // not same file

    void* evm_mid = NULL;
    switch (symbol->GetType())
    {
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
        evm_mid = (void*)(((EVO_BaseMid*)symbol)->GetMidPtr());
        break;

    case EV_MID_TM_FAMILY:
    case EV_MID_FUNC_DESCRIPTOR:
        evm_mid = (void*)(((UTL_BaseMid*)symbol)->GetMidData());
        break;
    }

    if (evm_mid == 0)
    {
        if (is_prompting())
            tr_error_handler(ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                             "DLL_UNLINK_UNLINK_ALREADY", 0, __FILE__, __LINE__,
                             mid_name);
        return 0;
    } // already unlinked
    return unlinking_given_mid();
} // DLL_Installation::unlink_dll_mid */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully open and install the dynamic-linked library
//          file.
int DLL_Installation::open_N_install_mid(void) const
{
    Region_Timer rt("DLL_Installation::open_N_install_mid", __FILE__, __LINE__, 0);

    TR_DEBUG1(DYNAMIC_LINK_MID, BIT_12, FALSE, "open_N_install_mid\n -- File: "
                                               "%s",
              EV_NS(get_filename()));

    int   utlMidBeforeOpen = UTL_MidData::total_mids();
    int   mid_before_open  = evm_FundementalMid::total_mids();
    int   totalBeforeOpen  = mid_before_open + utlMidBeforeOpen;
    void* handle           = open_dll_file();
    if (!handle)
        return 0;

    int mid_after_open  = evm_FundementalMid::total_mids();
    int utlMidAfterOpen = UTL_MidData::total_mids();
    int totalAfterOpen  = mid_after_open + utlMidAfterOpen;

    int mid_installed = 0;

    for (int i = mid_before_open; i < mid_after_open; i++)
    {
        evm_BaseMidData* mid
            = (evm_BaseMidData*)evm_FundementalMid::GetMid(i);
        if (install_into_shmem(i))
            mid_installed++;
    }

    int utlMidInstalled = UTL_MidData::InstallTableIntoSharedMemory(utlMidBeforeOpen);

    int totalInstalled = mid_installed + utlMidInstalled;

    TR_DEBUG3(DYNAMIC_LINK_MID, BIT_12, FALSE, "open_N_install_mid\n "
                                               "-- %d before open; %d after open; and %d installed",
              totalBeforeOpen, totalAfterOpen, totalInstalled);

    if ((totalInstalled > 0) || (totalBeforeOpen == totalAfterOpen))
        return 1; // installing mids or file has not been opened

    close_dll_file(handle);

    return 0;
} // DLL_Installation::open_N_install_mid */


namespace
{
    struct InitMount
    {
        bfs::path mountPath;       // mount point of the fuse file system /tmp/unison_${username}/mounts/${pid}/
        bfs::path loadLibraryPath; // path for loading libraries: ${mountPath}
        InitMount()
        {
            // Mount to env var
            const char * tmpPath = getenv("UNISON_UNSO_PATH");
            if (!tmpPath) {
                // If the env var was not set, we'll still use the same path
                // that would had been used, but libraries that need LD_LIBRARY_PATH set may fail
                std::stringstream strm;
                strm << "/tmp/unison_" << LTXC::Cosmos::ProcessInfo::getUserName() << "/mounts/" << getpid();
                setenv("UNISON_UNSO_PATH", strm.str().c_str(), 1);
                tmpPath = getenv("UNISON_UNSO_PATH");
            }
            // Enable utlrtmain to have access to the FUSE file system
            stgcore::Encryption::AllowPid(getpid());
            // Start the UIPC server that notifies the FUSE file system of library locations
            stgcore::RestrictedFileAccessServer::StartServer();
            loadLibraryPath = bfs::path(tmpPath);
            mountPath = bfs::path(tmpPath);
            // Start the FUSE file system
            stgcore::RestrictedFileAccessFuse::Mount(mountPath.native());
            // Notify encryption interface of the new mount point
            stgcore::Encryption::SetMountPoint(mountPath.native());
        }
    };

    InitMount & initMount()
    {
        static InitMount * instance = new InitMount();
        return *instance;
    }
}

// Used to force the init to happen from the main thread so that PR_SET_PDEATHSIG works as expected, ie.
// This causes ev_fmon to get a signal when the main() thread of utlrt exits, instead of the exec_thread, or some other thread
// This is important as we need ev_fmon around until libraries are unloaded etc.
namespace stgcore {
    void InitializeEvFmon()
    {
        initMount();
    }
}

//------------------------------------------------------------------------------
// RETURNS: true if able to open the file
// PURPOSE: To open the dynamic-linked library file given and added into
//          EVSO_Description.
void* DLL_Installation::open_dll_file(void) const
{
    Region_Timer rt("DLL_Installation::open_dll_file", __FILE__, __LINE__, 0);
    void*        handle = 0;

    if ((my_filename == 0) || (my_filename[0] == 0))
        return handle;
    if (access(my_filename, R_OK) == -1)
        return handle;

    int utlMidBeforeOpen = UTL_MidData::total_mids();
    int mid_before_open  = evm_FundementalMid::total_mids();
    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_6, FALSE, "open_dll_file\n -- %s with %d "
                                              "mids in the table before dlopen",
              get_filename(),
              mid_before_open + utlMidBeforeOpen);

    if (EV_CURTP->pos_dll_filename(get_filename()) >= 0) // if open already
    {
        TR_DEBUG1(DYNAMIC_LINK_MID, BIT_6, FALSE, "open_dll_file\n -- %s is "
                                                  "already opened",
                  get_filename());
        return handle;
    }

    EV_RefString tempName(get_filename()), fullName(get_filename());
    if (get_filename())
    {
        bfs::path filePath = get_filename();
        bfs::path mountPath = initMount().loadLibraryPath;
        stgcore::RestrictedFileAccessServer::AddFile(filePath.string());
        bfs::path mountedFilePath = mountPath / filePath.filename();

        tempName = mountedFilePath.c_str();

        // if there's any exception during dlopen and rethow it
        SaveException::clear();
        {
            // TODO: Use this once debugger support is enabled
            // stgcore::RestrictedFileAccessServer::AllowCurrentThreadContext ctx;
            handle = dlopen(mountedFilePath.c_str(), RTLD_NOW);
        }
        SaveException::checkAndThrow();
    }

    // We cache the results from addr2line for speed, but that cache breaks line lookup after a library reload
    // so clear the cache after a library reload
    LTXC::BacktraceSupport::ResetFileLineCache();

    if (handle == 0)
    {
        string err(getDlError(get_filename()));
        tr_error_handler(ERR_EVERROR, DYNAMIC_LINK_MID, ERR_TR,
                         "DLL_INSTALL_UNABLE_OPEN", 0, __FILE__, __LINE__,
                         get_filename(), EV_NS(err.c_str()));
        return handle;
    }

    // Able to open but no mids are installed, so checked if this has been added
    // to the table already.
    if ((mid_before_open >= evm_FundementalMid::total_mids()) && (utlMidBeforeOpen >= UTL_MidData::total_mids()) && (EV_CURTP->pos_dll_handle(handle) >= 0))
        return handle;

    int              pos  = EV_CURTP->adding_dll_filename(get_filename());
    EVSODescription* dscp = EV_CURTP->dll_description_position(pos);
    for (int i = mid_before_open; i < evm_FundementalMid::total_mids(); i++)
    {
        evm_BaseMidData* mid_ptr
            = (evm_BaseMidData*)evm_FundementalMid::GetMid(i);
        if (mid_ptr)
        {
            mid_ptr->set_dll_handle(handle);       // adding handle
            mid_ptr->set_dll_path(get_filename()); // adding DLL_EXT filename
            if (dscp)
                dscp->adding_method(mid_ptr->GetName(),
                                    mid_ptr->GetFile());
        }
    } // for all mid

    for (int ii = utlMidBeforeOpen; ii < UTL_MidData::total_mids(); ++ii)
    {
        UTL_MidData* mid_ptr = UTL_MidData::GetMid(ii);
        if (mid_ptr)
        {
            mid_ptr->set_dll_handle(handle);
            mid_ptr->set_dll_path(get_filename());
            if (dscp)
                dscp->adding_method(mid_ptr->GetName(),
                                    mid_ptr->GetFileName());
        }
    }

    if (dscp)
    {
        dscp->adding_handle_address(handle, tempName.getSafeString());
        int index = found_in_dll_keeper(unique_saved_for_compiling,
                                        get_filename());
        if (index >= 0)
        {
            DLLInfo* info = unique_saved_for_compiling[index];
            if (info && info->to_be_saved())
            {
                dscp->saved_dll_filename(1, info->get_path_in_eva());
                info->update_extref(dscp);
            }
            unique_saved_for_compiling.remove_pointer_address(index);
        }
    }

    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_6, FALSE, "open_dll_file\n -- %s with %d "
                                              "mids in the table after dlopen",
              get_filename(),
              evm_FundementalMid::total_mids());

    return handle;
} // DLL_Installation::open_dll_file */

//------------------------------------------------------------------------------
// PURPOSE: To close the handle given.
// RECEIVE: the_handle - the handle address of the dynamic-linked library file
//                       to be closed.
int DLL_Installation::close_dll_file(void* the_handle) const
{
    Region_Timer rt("DLL_Installation::close_dll_file", __FILE__, __LINE__, 0);
    EV_String    filename = get_filename();
    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_10, FALSE, "close_dll_file\n -- Handle: "
                                               "0x%x, File: %s",
              the_handle, filename.getSafeString());
    if (the_handle == 0)
        return 1;

    TR_DEBUG3(DYNAMIC_LINK_MID, BIT_10, FALSE, "close_dll_file\n -- Handle: 0x"
                                               "%x, File: %s with %d mids before closing",
              the_handle,
              filename.getSafeString(), evm_FundementalMid::total_mids());

    for (int i = 0; i < evm_FundementalMid::total_mids(); i++)
    {
        evm_BaseMidData* mid_ptr
            = (evm_BaseMidData*)evm_FundementalMid::GetMid(i);
        if (mid_ptr && (filename == mid_ptr->get_dll_path()))
            if (!is_foreman_running())
            {
                ((evm_FundementalMid*)mid_ptr)->ProcessEndWrapper();
            }
        if (mid_ptr && (mid_ptr->get_dll_handle() == the_handle))
            mid_ptr->destroy();
    } // for

    int pos = EV_CURTP->pos_dll_filename(filename.getSafeString());
    if (strcmp(get_method(), DLL_Installation::CLOSE_ALL_DLLS))
        unique_saved_for_compiling.add_pointer_address(
            new DLLInfo(filename, EV_CURTP->is_dll_filename_saved(pos),
                        EV_CURTP->dll_eva_pathname(pos),
                        EV_CURTP->GetExternalRef_4_dll(pos)));

    EV_RefString temp;
    bool         using_temp = EV_CURTP->dll_using_tempname(pos);
    if (using_temp)
        temp = EV_CURTP->dll_tempname(pos);

    bool  closed = true;
    char* err    = 0;
    char  errBuf[512];
    if (dlclose(the_handle) != 0)
    {
        closed = false;
        err    = dlerror();
    }
    else
    { // check if still loaded
        char buf[20];
        snprintf(buf, 20, "/proc/%d/maps", getpid());
        std::ifstream fstrm(buf);
        if (fstrm.good())
        {
            std::string maps((std::istreambuf_iterator<char>(fstrm)), std::istreambuf_iterator<char>());
            if (maps.find(temp) != maps.npos)
                closed = false;
        }
        else if (dlopen(temp, RTLD_NOLOAD))
            closed = false;

        if (!closed)
        {
            err = errBuf;
            snprintf(errBuf, 512, "Please check for any static variables in "
                                  "inlined functions and move them out so they are not inlined. "
                                  "The test program has to be unloaded and loaded back after changing it. "
                                  "Running 'readelf -Ws %s | grep UNIQUE | c++filt' will help "
                                  "to find what is causing the error.",
                     strrchr((const char*)temp, '/') + 1);
        }
    }

    if (closed)
        EV_CURTP->removing_dll_filename(pos);
    else
    {
        char buf[1024];
        snprintf(buf, 1024, "Uninstalling Dynamic-Link Method:\n\nFile: %s\n\n"
                            "   Unable to close the dynamic-linked library file\n     %s",
                 filename.getSafeString(), EV_NS(err));
        tr_error_handler(ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                         "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    }

    // Ovi C. 9/23 by reccommendation from Colm G. while( dlclose( the_handle ) == 0 )   ;        // make a definite dlclose
    // if (using_temp && (access(temp, F_OK) == 0))
    //     unlink(temp);

    // TODO: Add call to remove file from RestrictedFileAccess server

    evm_BaseMidData::squeeze();
    TR_DEBUG3(DYNAMIC_LINK_MID, BIT_10, FALSE, "close_dll_file\n -- Handle: 0x"
                                               "%x, File: %s with %d mids after closing",
              the_handle,
              filename.getSafeString(), evm_FundementalMid::total_mids());
    return (closed ? 1 : 0);
} // DLL_Installation::close_dll_file */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully install into shared memory.
// PURPOSE: Install the mid in the given into shmem.
// RECEIVE: the_mid   - the mid.
//          the_index - the position of the mid in the mid table.
int DLL_Installation::install_mid_into_shmem(evm_FundementalMid* the_mid,
                                             int                 FOR_DEBUG(the_index)) const
{
    Region_Timer rt("DLL_Installation::install_mid_into_shmem", __FILE__, __LINE__, 0);
    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_7, FALSE, "install_mid_into_shmem\n "
                                              "-- The mid is 0x%08x at %d in table",
              the_mid, the_index);

    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_7, FALSE, "install_mid_into_shmem\n "
                                              "-- The mid's name is %s at %d in table",
              EV_NS(the_mid->GetName()), the_index);

    if ((the_mid->CheckBuildInfomation() == FALSE) && !is_from_objmgr() && (tr_error_handler(ERR_YES_NO, DYNAMIC_LINK_MID, ERR_TR, "DLL_BUILD_INCONSISTENCY", 0, __FILE__, __LINE__, EV_NS(ev_GetBuildId()), EV_NS(the_mid->GetName()), EV_NS(::Name(the_mid->GetMethodType())), the_mid->CompileDate(), EV_NS(the_mid->GetBuildInfo()), EV_NS(the_mid->GetName()), ((evm_BaseMidData*)the_mid)->get_dll_path(), EV_NS(the_mid->GetName())) == 0))
        return 0;

    int total_mids = evm_FundementalMid::total_mids();
    if (the_mid->InstallIntoSharedMemory() == FALSE)
        EV_ASSERT4(FALSE, "Failure during installation of MID <0x%x,%s> into "
                          "shared memory, the index in MidTable = %d, with %d mids in "
                          "the table",
                   the_mid, EV_NS(the_mid->GetName()), the_index,
                   total_mids);

    if (the_mid->VerifySharedMemory() == FALSE)
        EV_ASSERT4(FALSE, "Failure during Verification of installation of MID "
                          "<0x%x,%s> into shared memory, the index in MidTable = %d, "
                          "with %d mids in the table",
                   the_mid,
                   EV_NS(the_mid->GetName()), the_index, total_mids);
    if (!is_foreman_running())
        the_mid->ProcessStartWrapper();

    return 1; // successfully installed or not
} // DLL_Installation::install_mid_into_shmem */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully install into shared memory.
// PURPOSE: Install the mid in the given position in the mid table into shmem.
// RECEIVE: the_index - the position of the mid in the mid table.
int DLL_Installation::install_into_shmem(int the_index) const
{
    Region_Timer rt("DLL_Installation::install_into_shmem", __FILE__, __LINE__, 0);
    TR_DEBUG1(DYNAMIC_LINK_MID, BIT_9, FALSE, "install_into_shmem\n "
                                              "-- dll mid at %d",
              the_index);
    int success = 0;

    if ((the_index < 0) || (the_index >= evm_FundementalMid::total_mids()))
        return 0;

    SharedMemory::lock  shmLock;
    evm_FundementalMid* mid_ptr = 0;
    mid_ptr                     = evm_FundementalMid::GetMid(the_index);
    if (mid_ptr == 0)
        return 0; // no mid from the index given

    const char*       mid_name = ((evm_BaseMidData*)mid_ptr)->GetName();
    const BaseSymbol* symbol   = TR_FindSymbol(mid_name);
    void*             evm_mid  = NULL;
    if (symbol)
    {
        evm_mid = (void*)(((EVO_BaseMid*)symbol)->GetMidPtr());

        // If the mid is static-linked, the pointer to evm_mid in the evo_mid must
        // already exist, because static-linked mid is created before any dynamic
        // one.  If no evm_mid pointer in the evo_mid, then the mid is no longer
        // compiled together with Ev_exec.
        const char* dll_path = ((ShmBaseMid*)symbol)->get_dll_path();
        if (((dll_path == 0) || (dll_path[0] == 0)) && evm_mid)
        {
            cerr << "The method, " << mid_name << ", currently is a static-linked "
                 << "method, so the " << mid_name << " from " << endl
                 << "  "
                 << get_filename() << " will not be installed." << endl
                 << endl;
            return 0;
        }
    } // if found evo_mid

    success   = install_mid_into_shmem(mid_ptr, the_index);
    int found = 0; // able to find mid in the table
    int done  = 0; // done search upto the static mid
    int total = evm_FundementalMid::total_mids();

    for (int ii = the_index - 1; (ii >= 0) && !found && !done; ii--)
    {
        evm_FundementalMid* mid  = evm_FundementalMid::GetMid(ii);
        const char*         name = ((evm_BaseMidData*)mid)->GetName();
        if (mid_name && name && (strcmp(mid_name, name) == 0)) // same name
        {
            found = 1;
            if (((evm_BaseMidData*)mid)->get_dll_handle() == 0) // static mid
                done = 1;
            else if (ii != the_index) // another dynamic link mid
            {
                if (success) // success, so old one don't need to point to evo_mid
                    ((evm_BaseMidData*)mid)->zap_SMMidPtr();
                else
                    install_mid_into_shmem(mid, ii);
            }

            TR_DEBUG4(DYNAMIC_LINK_MID, BIT_9, FALSE,
                      "install_dll_mid_into_shmem\n -- Mid installed %s is found"
                      "in the table at %d\n -- Mid %s is a %s mid.",
                      mid_name,
                      ii, mid_name, (done ? "static" : "dynamic"));

        } // if able to find another mid with same name
    }

    return ((success == FALSE) ? 0 : 1);
} // DLL_Installation::install_into_shmem */

//------------------------------------------------------------------------------
// PURPOSE: to unlinked the given dynamic-linked library file without reinstall
//          the old mid.
// NOTES:   If CLOSE_ALL_DLLS and in EIMProc (my_foreman), then the default EIM
//          methods will not be closed -- this is from CUSTOMER_DIR/test_methods.
int DLL_Installation::unlinking_given_file(void)
{
    Region_Timer rt("DLL_Installation::unlinking_given_file", __FILE__, __LINE__, 0);

    VNamePool   mid_names;
    vector<int> legacyPos;
    vector<int> unisonPos;
    int         num_mids = getAllMethodsFrFile(mid_names, legacyPos, unisonPos);

    bool found_datalog_mid = false;
    for (int ii = 0; ((ii < num_mids) && !found_datalog_mid); ii++)
    {
        UTL_MidData* mid_ptr = UTL_MidData::GetMid(unisonPos[ii]);
        if (mid_ptr && (mid_ptr->GetMidType() == UTL_MidData::DATALOG_METHOD_MID_DATA))
            found_datalog_mid = true;
    } // for

    int ret = 1;

    // include 0 case which can happen when a library is set as DependsOnLibrary
    if (num_mids >= 0)
    {
        const EVSODescription* evso = EV_CURTP->dll_description(get_filename());
        if (evso)
            ret = close_dll_file((void*)evso->get_handle_address());
    }

    // SPR148615 - update datalog mids to ensure any custom datalog removed from the dlclose gets uninstalled
    // SPR 153867 - only call ev_install_dlmid if this is a datalog mid.
    if (found_datalog_mid)
    {
        SharedMemory::lock shmLock;
        ev_install_dlmid();
    }

    return ret;
} // DLL_Installation::unlinking_given_file */

//------------------------------------------------------------------------------
// PURPOSE: To link the .evso from the configuration (from EV_CURTP)
int DLL_Installation::link_from_config(void)
{
    Region_Timer rt("DLL_Installation::link_from_config", __FILE__, __LINE__, 0);

    return 1;
} // DLL_Installation::link_from_config */

//------------------------------------------------------------------------------
// PURPOSE: To unlink the .evso from the configuration
int DLL_Installation::unlink_from_config(void)
{
    Region_Timer rt("DLL_Installation::unlink_from_config", __FILE__, __LINE__, 0);
    int          success = 0;
    return success;
} // DLL_Installation::unlink_from_config */

//==============================================================================
const ShmptrNamePool* get_all_dll_path(void)
{
    return EV_CURTP->all_dll_filenames();
} // get_all_dll_path */


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class EVSOUnlinkData
{
public:
    EVSOUnlinkData(const char*      the_name    = NULL,
                   int              the_index   = -1,
                   evm_BaseMidData* the_mid     = NULL,
                   bool             the_link    = true,
                   int              the_replace = -1)
        : my_method(the_name)
        , my_index(the_index)
        , my_link(the_link)
        , my_replace(the_replace)
        , my_utl(NULL)
        , my_mid(the_mid)
    {
    }

    EVSOUnlinkData(const char*  the_name    = NULL,
                   int          the_index   = -1,
                   UTL_MidData* the_mid     = NULL,
                   bool         the_link    = true,
                   int          the_replace = -1)
        : my_method(the_name)
        , my_index(the_index)
        , my_link(the_link)
        , my_replace(the_replace)
        , my_utl(the_mid)
        , my_mid(NULL)
    {
    }

    ~EVSOUnlinkData(void)
    {
        my_mid = NULL;
        my_utl = NULL;
    }

    bool updateReplaceIndex(int the_index)
    {
        my_replace = the_index;
        return true;
    }

    evm_BaseMidData*   get_mid(void) const { return my_mid; }
    UTL_MidData*       get_utl(void) const { return my_utl; }
    bool               isLinked(void) const { return my_link; }
    bool               replacable(void) const { return bool(my_replace >= 0); }
    const EV_RefString name(void) const { return my_method; }

    int replaceIndex(void) const { return my_replace; }

private:
    EV_RefString     my_method;
    int              my_index;
    bool             my_link;
    int              my_replace;
    UTL_MidData*     my_utl;
    evm_BaseMidData* my_mid;
};
//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully unlinking the given method
// PORPOSE: To make sure that the user is aware about other methods within the
//          library file given (if any) will be unlinked if requested.  And
//          reinstall old mid (same name if found).
int DLL_Installation::unlinking_given_mid(void)
{
    Region_Timer rt("DLL_Installation::unlinking_given_mid", __FILE__, __LINE__, 0);
    TR_DEBUG2(DYNAMIC_LINK_MID, BIT_30, FALSE, "unlinking_dll_mid\n -- "
                                               "The mid %s is from %s",
              EV_NS(get_method()),
              EV_NS(get_filename()));

    const EVSODescription* evso = EV_CURTP->dll_description(get_filename());
    if (evso == 0)
        return 0;

    EV_RefString errHead("Dynamic Link Application Methods:\n"
                         "   Directory = ");
    EV_RefString pathname(get_filename());
    for (int ll = Source_Selection::get_subdirEVSOLevels(); ll > 0; ll--)
    {
        EV_RefString subdir = Source_Selection::get_justSubdir(ll);
        if (pathname.locate(subdir) >= 0)
            pathname.removeSection(pathname.locate(subdir), subdir.length());
    }

    EV_RefString filename(pathname);
    pathname.removeTail(pathname.length() - pathname.locate('/', 0, 1));
    filename.removeHead(filename.locate('/', 0, 1) + 1);

    errHead += pathname + EOL + "   Filename  = " + filename + EOL + EOL;
    EV_RefString err(errHead + "   These methods are part of the application library.  "
                               "During the unnlink of library, the methods with * "
                               "(asterisk) will not be able to execute."
                     + EOL + EOL);
    EV_RefString tmE;

    int                           total_methods = evso->total_methods();
    PointerKeeper<EVSOUnlinkData> keeper;
    bool                          done    = false;
    bool                          dlog    = false;
    bool                          replace = true;

    for (int ii = evm_FundementalMid::total_mids() - 1; !done && (ii >= 0); ii--)
    {
        evm_BaseMidData* mid = (evm_BaseMidData*)evm_FundementalMid::GetMid(ii);
        void*            hdl = mid ? mid->get_dll_handle() : 0;
        if (hdl && (hdl == evso->get_handle_address()))
        {
            int  pos   = keeper.add_pointer_address(new EVSOUnlinkData(mid->GetName(),
                                                                    ii,
                                                                    mid,
                                                                    mid->get_SMMidPtr()));
            bool found = false;
            if (mid->get_SMMidPtr()) // so installed currently
            {
                for (int jj = ii - 1; !found && (jj >= 0); jj--)
                {
                    evm_BaseMidData* midPtr
                        = (evm_BaseMidData*)evm_FundementalMid::GetMid(jj);
                    if (midPtr && keeper[pos] && (keeper[pos]->name() == midPtr->GetName()))
                        found = keeper[pos]->updateReplaceIndex(jj);
                }

                for (int jj = ii + 1; !found && (jj < evm_FundementalMid::total_mids()); jj++)
                {
                    evm_BaseMidData* midPtr
                        = (evm_BaseMidData*)evm_FundementalMid::GetMid(jj);
                    if (midPtr && keeper[pos] && (keeper[pos]->name() == midPtr->GetName()))
                        found = keeper[pos]->updateReplaceIndex(jj);
                }

                if (mid->GetMethodType() == EV_DLOG_FORMATING)
                    dlog = true;
                if (!found)
                    replace = false; // so unable to used old method
            }

            if (keeper[pos])
            {
                if (keeper[pos]->name() == get_method())
                    err += ((keeper[pos]->replacable() ? SPACES : ASTERISK) + UNLINKED + keeper[pos]->name() + EOL);
                else
                    tmE += ((keeper[pos]->replacable() || !keeper[pos]->isLinked()
                                 ? SPACES
                                 : ASTERISK)
                            + (keeper[pos]->isLinked() ? DYNAMIC : UNLINKED) + keeper[pos]->name() + EOL);
            }
        }
        else if (!hdl)
            done = true;
    }

    for (int ii = UTL_MidData::total_mids() - 1; !done && (ii >= 0); --ii)
    {
        UTL_MidData* mid = UTL_MidData::GetMid(ii);
        void*        hdl = mid ? mid->get_dll_handle() : 0;
        if (hdl && (hdl == evso->get_handle_address()))
        {
            bool currentInstalled = mid->get_SMMidPtr();
            int  pos              = keeper.add_pointer_address(new EVSOUnlinkData(mid->GetName(),
                                                                    ii,
                                                                    mid,
                                                                    mid->get_SMMidPtr()));

            bool found = false;
            if (currentInstalled)
            {
                for (int jj = ii - 1; !found && (jj >= 0); --jj)
                {
                    UTL_MidData* midPtr = UTL_MidData::GetMid(jj);
                    if (midPtr && keeper[pos] && (keeper[pos]->name() == midPtr->GetName()))
                        found = keeper[pos]->updateReplaceIndex(jj);
                }

                for (int jj = ii + 1; !found && (jj < UTL_MidData::total_mids()); ++jj)
                {
                    UTL_MidData* midPtr = UTL_MidData::GetMid(jj);
                    if (midPtr && keeper[pos] && (keeper[pos]->name() == midPtr->GetName()))
                        found = keeper[pos]->updateReplaceIndex(jj);
                }

                if (!found)
                    replace = false; // so unable to used old method
            }

            if (keeper[pos])
            {
                if (keeper[pos]->name() == get_method())
                    err += ((keeper[pos]->replacable() ? SPACES : ASTERISK) + UNLINKED + keeper[pos]->name() + EOL);
                else
                    tmE += ((keeper[pos]->replacable() || !keeper[pos]->isLinked()
                                 ? SPACES
                                 : ASTERISK)
                            + (keeper[pos]->isLinked() ? DYNAMIC : UNLINKED) + keeper[pos]->name() + EOL);
            }
        }
    }

    EV_RefString notes("Notes: D - dynamic; U - unlink" + EOL + "       * - unable to execute the method during the unlink of .evso");
    err += tmE + EOL + notes;

    if (is_prompting() || !replace)
        if (!tr_error_handler(ERR_YES_NO, DYNAMIC_LINK_MID, ERR_TR,
                              "DLL_DISPLAY_FILES_SELECTION", 0, __FILE__, __LINE__,
                              err.getSafeString()))
            keeper.remove_all_pointers();

    if ((keeper.total_pointer_address() >= total_methods) || !is_prompting())
    {
        evm_BaseMidData* evm_mid = NULL;
        UTL_MidData*     utl_mid = NULL;
        for (int kk = 0; kk <= keeper.get_last(); kk++)
            if (keeper[kk])
            {
                evm_BaseMidData* mdata = keeper[kk]->get_mid();
                if (mdata)
                {
                    EVO_BaseMid* mid = mdata->get_SMMidPtr();
                    if (mid)
                        mid->ZapMidPtr();
                    mdata->zap_SMMidPtr();
                    if (!evm_mid)
                        evm_mid = mdata;
                }

                UTL_MidData* udata = keeper[kk]->get_utl();
                if (udata)
                {
                    UTL_BaseMid* mid = udata->get_SMMidPtr();
                    if (mid)
                        mid->ZapMidData();
                    udata->zap_SMMidPtr();
                    if (!utl_mid)
                        utl_mid = udata;
                }
            }

        if (evm_mid)
            close_dll_file(evm_mid->get_dll_handle());
        else if (utl_mid)
            close_dll_file(utl_mid->get_dll_handle());
    }

    if (dlog)
    {
        SharedMemory::lock shmLock;
        ev_install_dlmid();
    }

    return 1;
} // DLL_Installation::unlinking_given_mid */

//------------------------------------------------------------------------------
