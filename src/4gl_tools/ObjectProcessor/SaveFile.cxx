////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SaveFile.cxx
// Created:     Jun 09, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/09/00  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


#include <sstream>
#include <sys/mman.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "4gl_tools/ObjectProcessor/ProgramDataObjectFactory.h"
#include "PatSetup.hxx"
#include "VirtNamePool.hxx"
#include "TIPattern.hxx"
#include "UTL_ImmediateMode.h"
#include "ascii_io/AsciiIO.h"
#include "include/UTLErrorHandler.hxx"
#include "include/util.h"
#include <EVO_ExternalRef.hxx>
#include <EVSOExtRef.hxx>
#include <HP_Object.hxx>
#include <PatternExtRef.hxx>
#include <UTL_ApplicationLibrary.h>
#include <UTL_LimitTable.h>
#include <filestuff.h>
#include <object_load.hxx>
#include "Source_Selection.hxx"
#include "encryption/EncryptionInterface.h"
#include "UnisonRelease.h"
#include "EncryptedFileFactory.h"
#include "ObjectProcessorUtils.h"
#include "BaseSymbolLoadVisitor.h"
#include "test_program/utils/ExportManifest.h"
#include "test_program/utils/ProgramFileList.h"

using namespace std;
using namespace stgcore;

// CONSTANT DECLARATION ********************************************************

#define MAKE_STR_(x) #x
#define MAKE_STR(x) MAKE_STR_(x)

#ifndef UNISON_REVISION
const char *ObjectProcess::SyntaxVersion = MAKE_STR(UTL_UNISON_VERSION);
#else
const char *ObjectProcess::SyntaxVersion = MAKE_STR(UNISON_REVISION);
#endif
const char *ObjectProcess::SyntaxRevision = "SyntaxRevision";

const char *ObjectProcess::EVA_HEADER = "enVision";
const char *ObjectProcess::EVO_HEADER = "enVisionObject";
const char *ObjectProcess::EVA_SUFFIX = ".eva";
const char *ObjectProcess::EVO_SUFFIX = ".evo";
const char *ObjectProcess::TRANSFILE_PREFIX = "EVATrans";
const char *ObjectProcess::TRANSOUT_PREFIX = "EVATransOut";
const char *ObjectProcess::DEBUG_OBJPROC = getenv("DEBUG_OBJPROC");
std::string ObjectProcess::DefaultAdapterboard;

ObjectProcess *ObjectProcess::my_process = NULL;
double ObjectProcess::my_eva_revision = 0.0;
VNamePool *ObjectProcess::my_files = NULL;
PointerKeeper<BaseSymbol> *ObjectProcess::my_ExtRefs = NULL;
boolean ObjectProcess::my_parse_status = TRUE;
GenerateStateNotification *ObjectProcess::my_notifier = NULL;
bool ObjectProcess::my_translating = false;

PointerKeeper<ObjectProcess::EVTypeObjectSummary> *ObjectProcess::my_ObjSum =
    NULL;
ObjectProcess::FlowNodeNameMap ObjectProcess::my_flowNodeNameMap;
bool ObjectProcess::my_overlayTestProg = false;

ObjectProcess::FptrEalAddClient ObjectProcess::EAL_addClient_ptr = NULL;
ObjectProcess::FptrEalSpawnTool ObjectProcess::EAL_spawn_tool_ptr = NULL;

// The extension of a diagnostic test program
const char *ObjectProcess::DIAG_SUFFIX[] = {".dcv", ".fdc", NULL};

// GLOBAL VARIABLE DECLARATION *************************************************

const char *EV_OBJECT_TRACE = "EV_OBJECT_TRACE";

// FORWARD REFERENCES **********************************************************
int to_locally_installed_dll_method(void);

// Local Functions

static const char *MapPageOfMemory(int the_fd, int &the_size);
static void UnMapPageOfMemory(char *the_source, int the_size);

// CLASS IMPLEMENTATION ********************************************************
void set_load_progression(int the_percent_complete, const char *the_comment) {
  // static int prev = 0;
  static int last_percent_complete = 0;
  // pass is -1 for the_percent_complete to just reuse the last percent_complete.
  // this is for functions that we don't know where they will be called from
  if (the_percent_complete < 0)
    the_percent_complete = last_percent_complete;
  else 
    last_percent_complete = the_percent_complete;
  int obj_load = ObjectProcess::instance()->get_obj_load();
  int percent = ((obj_load || ObjectProcess::is_stand_alone())
                     ? the_percent_complete
                     : (EVX_OBJMGR_START +
                        ((the_percent_complete *
                          (EVX_OBJMGR_END - EVX_OBJMGR_START) / 100))));

  // prev = percent;
  char stringComment[PATH_MAX] = "";
  sprintf(stringComment, "%d; %s", percent, EV_NS(the_comment));

  // send state notification
  if (ObjectProcess::is_syntax_checked()) {
#if defined(PHASE_EV_LIB)
    static int dot_count = 0;
    fprintf(stderr, "%s.", ((dot_count <= 0) ? "\n" : ""));
    dot_count++;
    if (dot_count >= 60)
      dot_count = 0;
#endif
  } else
    EV_CURTP->EVXStateNotification(
        (obj_load ? EVX_PROGRAM_OVERLAY_CONT : EVX_PROGRAM_LOAD_CONT),
        stringComment);
} // set_load_progession */

//------------------------------------------------------------------------------
void notify_load_progression(const char *the_name, ev_type the_type,
                             int the_loaded, int the_total) {
  if (the_total == 0)
    return;

  // send 50 max messages
  int mod = (the_total > 50) ? (the_total / 50) : 1;
  if ((the_loaded % mod) != 0)
    return;

  int objload_percentage =
      (ObjectProcess::instance()->get_obj_load() ? 95 : 100);
  int percent = (objload_percentage * the_loaded) / the_total;

  char comment[2048] = "";
  sprintf(comment, "Loading %d of %d objects - %s, '%s'", the_loaded, the_total,
          EV_NS(ev_GetTypeStr(the_type)), (the_name ? the_name : ""));
  set_load_progression(percent, comment);
} // notify_load_progression */

//------------------------------------------------------------------------------
int is_syntax_checked(void) {
  return ObjectProcess::is_stand_alone();
} // is_syntax_checked */

//------------------------------------------------------------------------------
static bool checkSaveErrors() {
  const char *errObjects = EV_CURTP->GetParseErrorObjects();
  if (errObjects) {
    std::ostringstream strm;
    strm << "The following object(s) had parse errors when the test program "
            "was loaded. Saving could lose data associated with these objects. "
            "Do you want to continue?\n\n"
         << errObjects << "\n ";
    if (!tr_error_handler(ERR_YES_NO, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, strm.str().c_str()))
      return true;

    EV_CURTP->ClearParseErrorObjects();
  }

  const char *failedFiles = EV_CURTP->GetLoadFailedAppLibFiles();
  if (failedFiles) {
    std::ostringstream strm;
    strm
        << "The following library file(s) failed to load when the test program "
           "was loaded. Saving could lose data, such as expressions and "
           "test block contents, that depended on the library. "
           "Do you want to continue?\n\n"
        << failedFiles << "\n ";
    if (!tr_error_handler(ERR_YES_NO, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, strm.str().c_str()))
      return true;

    EV_CURTP->ClearLoadFailedAppLibFiles();
  }

  return false;
}

bool checkSaveObject(const BaseSymbol *object) {
  tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

  if (object && object->GetType() == EV_IMM_MODE) {
    // TODO: Remove this special case by replacing the IsTemporary flag on
    // immediate mode with the Reserved keyword on BaseSymbol.
    const UTL_ImmediateMode *immediateMode =
        static_cast<const UTL_ImmediateMode *>(object);
    if (immediateMode->isTemporary())
      return false;
  }
  return (object && !object->Is_Reserved() && !object->GetUNL());
}

//==============================================================================
ObjectProcess::ObjectProcess(const char *the_filename, Job the_job,
                             int the_object, int the_total,
                             bool the_libraryLoading, bool the_ignoreDupeError,
                             bool the_justSave)
    : my_total_objects(the_total), my_list(NULL), my_load(new HP_ObjectList),
      my_filename(the_filename ? the_filename : ""), my_extref(NULL),
      my_resolved(), my_bak_file(NULL), my_prevpath(NULL), my_log_file(NULL),
      my_obj_load(the_object), my_job(the_job), my_log(), my_object_list(),
      makeExtRef(0), my_libraryLoading(the_libraryLoading),
      my_ignoreDupeError(the_ignoreDupeError), my_justSave(the_justSave) {
  if (GetAIODefaultPath())
    my_prevpath = strdup(expanding_path(GetAIODefaultPath()));
  set_filename(the_filename);
  my_log_file = strdup(getRcreate_log_filename(the_job == SAVE));
  my_log.open(my_log_file);
  if (!my_log)
    cerr << "Cant open the file, " << my_log_file << endl;

  my_log << endl
         << "__________________________________________________"
         << "______________________________" << endl
         << endl;
  chmod(my_log_file, 00666);
} // ObjectProcess::ObjectProcess */

//------------------------------------------------------------------------------
ObjectProcess::~ObjectProcess(void) {
  if (my_bak_file)
    free(my_bak_file);
  if (my_prevpath)
    free(my_prevpath);
  my_bak_file = NULL;
  my_obj_load = 0;
  my_job = NOJOB;

  if (my_load) {
    my_load->destroy();
    delete my_load;
  }
  my_total_objects = 0;
  my_list = NULL;
  my_load = NULL;

  if (my_log)
    my_log.close();
  if (my_log_file)
    free(my_log_file);
  my_log_file = NULL;
  my_libraryLoading = false;
} // ObjectProcess::~ObjectProcess */

//------------------------------------------------------------------------------
ObjectProcess *ObjectProcess::instance(void) {
  return my_process;
} // ObjectProcess::instance */

//------------------------------------------------------------------------------
ObjectProcess *ObjectProcess::instance(Job the_job, const char *the_filename,
                                       int the_object, int the_total,
                                       bool the_libraryLoading,
                                       bool the_ignoreDupeError,
                                       bool the_overlayTestProg,
                                       bool the_justSave) {
  if (my_process == NULL)
    my_process = new ObjectProcess(the_filename, the_job, the_object, the_total,
                                   the_libraryLoading, the_ignoreDupeError,
                                   the_justSave);
  setOverlayTestProg(the_overlayTestProg);
  return my_process;
} // ObjectProcess::instance */

//------------------------------------------------------------------------------
ObjectProcess *ObjectProcess::instance(const char *the_filename,
                                       int the_object) {
  if (my_process) {
    my_process->set_filename(the_filename);
    my_process->set_obj_load(the_object);
  }

  return my_process;
} // ObjectProcess::instance */

//------------------------------------------------------------------------------
int ObjectProcess::StandAloneLoading(void) {
  int using_VMemory(void);
  if (!using_VMemory())
    return 0;

  return StandAloneLoading((const char *)getenv("EVA_PROGRAM_LOAD"));
}

//------------------------------------------------------------------------------
int ObjectProcess::StandAloneLoading(const char *the_filename, int the_object) {
  EV_CURTP->setObjectAccessInitDone(false);
  // No filename given, or unable to load in the library
  if ((the_filename == NULL) || (the_filename[0] == 0))
    return 0;

  EV_CURTP->SetState(EV_TP_LOADING);

  ExprProcessType old_ProcessType = Expr::GetProcessType();
  Expr::SetProcessType(EXPR_PROC_LOADER);
  SetBlockNotify(TRUE); // block window notify during load

  ObjectProcess *op = instance(LOAD, the_filename, the_object, 0);
  boolean success = FALSE;
  if (op)
    success = op->LoadEnvisionFile() && op->my_parse_status;
  ObjectProcessorCleanup(0);

  SetBlockNotify(FALSE);
  Expr::SetProcessType(old_ProcessType);

  EV_CURTP->SetState(EV_TP_READY);
  EV_CURTP->setObjectAccessInitDone(true);

  // SPR 191649 - Breakpoint changes are disable during EV_TP_LOADING, so send one at the end
  EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
  EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");

  return success;
}

//------------------------------------------------------------------------------
bool ObjectProcess::StandAloneSaving(const char *the_filename,
                                     BaseSymbol *the_list,
                                     bool the_singleObjectSaved) {
  // No filename given, no object given, or unable to load in the library
  if ((the_filename == NULL) || (the_filename[0] == 0) || (the_list == NULL))
    return false;

  ExprProcessType old_ProcessType = Expr::GetProcessType();
  Expr::SetProcessType(EXPR_PROC_LOADER);
  SetBlockNotify(TRUE); // block window notify during load

  ObjectProcess *op = instance(SAVE, the_filename);
  bool success = true;
  if (op->permissionToSaveFile(true)==SaveFileResult::SUCCESS) {
    std::vector<std::shared_ptr<ProgramData::BaseObject>> standAloneSaveObjects;
    for (BaseSymbol *next = the_list; next;
         next = (the_singleObjectSaved ? NULL : next->GetNextEvaObject())) {
      try {
        if (checkSaveObject(next)) {
          std::shared_ptr<ProgramData::BaseObject> saveObject =
              ObjectProcessor::ProgramDataObjectFactory::instance()
                  .GetProgramDataObject(next);
          if (saveObject)
            standAloneSaveObjects.push_back(saveObject);
        }
      } catch (std::exception &e) {
        UTL_ReportError(
            UTL_ERR_INTERNAL,
            (string("Exception in save code: ") + e.what()).c_str());
      }
    }
    // Now save the new objects
    AsciiIO::WriteUnisonSyntaxResult saveResult = AsciiIO::WriteUnisonSyntax(the_filename, standAloneSaveObjects);
    if (!saveResult.errors.empty())
    {
      for (auto &err: saveResult.errors)
      {
        UTL_ReportError(UTL_ERR_INTERNAL, err.c_str());
      }
    }
  }

  ObjectProcessorCleanup(0);

  SetBlockNotify(FALSE);
  Expr::SetProcessType(old_ProcessType);
  return success;
}

//-----------------------------------------------------------------------------

//------------------------------------------------------------------------------
void ObjectProcess::done(int the_show_summary, int the_show_extref) {
  if (the_show_summary)
    displayObjectSummary(the_show_extref);

  if (my_process)
    delete my_process; // this will close the log file
  my_process = NULL;

  if (my_files)
    delete my_files;
  my_files = NULL;

  if (my_ExtRefs)
    delete my_ExtRefs;
  my_ExtRefs = NULL;

  if (my_ObjSum)
    delete my_ObjSum;
  my_ObjSum = NULL;

  EV_RefString trace_file(get_log_filename());
  const char *log_file = getRcreate_log_filename();
  if (trace_file != log_file) {
    if (access(trace_file, W_OK) == 0) // permitted to write
    {
      char log_backup[PATH_MAX] = "";
      sprintf(log_backup, "%s.bak", trace_file.getSafeString());
      rename(trace_file, log_backup);
      chmod(log_backup, 00666);
    }

    trace_file.sprintf("cp -pf %s %s", log_file, trace_file.getSafeString());

    system(trace_file.getSafeString()); // run command
  }
} // ObjectProcess::done */

//------------------------------------------------------------------------------
void ObjectProcess::set_revision_number(double the_revision) {
  // Do Only for .eva and not the overlay -- Assuming there is no overlay of
  // an .eva after -new.  This will break the rule.  Since, overlay .eva using
  // overlay option is consider overlay.  -load is the only option for this.
  ObjectProcess *op = ObjectProcess::instance();
  if (op && (op->get_obj_load() == 0) &&
      chk_extension(op->get_resolved_file(), ".una")) {
    EV_CURTP->set_eva_revision(the_revision);
    set_eva_revision(the_revision);
  }
} // ObjectProcess::set_revision_number */

//------------------------------------------------------------------------------
void ObjectProcess::set_eva_revision(double the_revision) {
  my_eva_revision = the_revision;
} // ObjectProcess::set_eva_revision */

//------------------------------------------------------------------------------
const char *ObjectProcess::getUnisonString() {
  static char version[80] = "";
  sprintf(version, "%s:%s%s;\n",
          (EV_CURTP->IsUDSProgram() ? "Unison-UDS" : "Unison"), SyntaxRevision,
          SyntaxVersion);

  return version;
}

//------------------------------------------------------------------------------
const char *ObjectProcess::get_log_path(void) {
  static char log_pathname[PATH_MAX] = "";
  if (log_pathname[0])
    return log_pathname;

  const char *ltxhome = getenv("LTXHOME");
  const char *tester_dir = "/testers/";
  const char *tester_name = tr_sp->tester_name;
  const char *log_directory = "/log";

  if ((ltxhome == 0) || (ltxhome[0] == 0)) // no LTXHOME
  {
    ltxhome = getenv("HOME");
    tester_dir = "/synchro_sim/";
  }

  if ((ltxhome == 0) || (ltxhome[0] == 0)) // no HOME
  {
    ltxhome = "";
    tester_dir = "";
    tester_name = "";
    log_directory = "/tmp";
  }
  snprintf(log_pathname, PATH_MAX, "%s%s%s%s", ltxhome, tester_dir, tester_name,
           log_directory);

  if (access(log_pathname, R_OK) == 0)
    return log_pathname;
  sprintf(log_pathname, "/tmp");
  return log_pathname;
} // ObjectProcess::get_log_path */

//------------------------------------------------------------------------------
ostream &ObjectProcess::get_log_stream(void) {
  ObjectProcess *op = ObjectProcess::instance();
  static ofstream to_log;
  return (op ? op->my_log : to_log);
} // ObjectProcess::get_log_stream */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
boolean ObjectProcess::load_file(int the_autocompile, int auto_bins) {
  if (my_job != LOAD_LAST_SEARCHPATH && my_job != LOAD_SEARCHPATHS &&
      (my_filename == "" || !is_file(my_filename.c_str()))) {
    tr_error_handler(EVERROR, EV_OBJLOAD, TR, "AIO_RESOLVE_FILE", 0, __FILE__,
                     __LINE__, get_pathname(), get_filename());
    return FALSE;
  } // if no resolved file

  EVX_SESSION_TYPE my_sessionType = EV_CURTP->getSessionType();

  int loging_event(const char *the_filename, int the_binary, int the_overlay);
  loging_event(get_fullname(), 0, get_obj_load());
  int installed = install_evso_if_necessary();

  TEXT string[20] = "";
  time_str(string);

  if (get_obj_load() == 0) // will set only if it is an .eva
  {
    SetAIODefaultPath(expanding_path(get_pathname()));
    SetAIODefaultFile(get_filename());
  } else
    set_eva_revision(EV_CURTP->get_eva_revision());

  if (get_obj_load()) // overlaying... 88214 9/22/04 VG
  {                   // tell all spawned tools using EV_Comm objects
    EV_Comm_Container *commholder1 = EV_CURTP->GetCommContainer();
    if (commholder1) {
      commholder1->set_load_time(); // tag when the load attemp occurs
      boolean status = GetBlockNotify();
      SetBlockNotify(FALSE); // unblock window notify during load
      commholder1->broadcast(EV_DISCONNECT, EV_BEGIN_ACTIONS, -1, -1);
      sleep(3);               // give the tools a chance to clear themselves
      SetBlockNotify(status); // reblock window notify during load
    }
  }

  // If the test program file extension is one of DIAG_SUFFIX (which signifies
  // a diagnostic), set the TestProg object diagnostic program flag.
  for (int ii = 0; DIAG_SUFFIX[ii]; ii++)
    if (chk_extension(get_resolved_fullname(), DIAG_SUFFIX[ii]))
      EV_CURTP->SetDiagProg(EV_DIAG_PROG);

  EVSOExtRef::set_auto_compilation(the_autocompile);
  char str_buf[2048] = "";
  sprintf(str_buf, "Loading Test Program... %s", get_fullname());

  EV_CURTP->EVXStateNotification(EVX_ENVISION_LOADING, str_buf);

  boolean success = FALSE;

  bool dllStatus = false;
  if (UTL_ApplicationLibrary::overlayLibrary(get_resolved_fullname(), dllStatus,
                                             get_obj_load())) {
    if (dllStatus)
      success = TRUE;
    // the overlayLibrary did all the works
  } else if (chk_extension(get_resolved_fullname(), ".utso")) {
    EV_CURTP->addUtso(get_resolved_fullname());
    success = TRUE;
  } else // envision
  {
    my_files = new VNamePool;
    my_ExtRefs =
        new PointerKeeper<BaseSymbol>(PointerKeeper<BaseSymbol>::NO_DELETE);

    set_load_progression(0, "ObjectProcessor starts...");
    switch (my_job) {
    case LOAD_LAST_SEARCHPATH:
    case LOAD_SEARCHPATHS:
      success = processObjects(0);
      break;
    default:
      success = LoadEnvisionFile();
      break;
    }
    success = success && my_parse_status;
  }

  sprintf(str_buf, "Done Loading Test Program... %s", get_fullname());
  EV_CURTP->EVXStateNotification(EVX_ENVISION_LOADED, str_buf);
  notify_nicif(get_fullname(), success);

  my_log << endl
         << "__________________________________________________"
            "______________________________"
         << endl
         << endl;

  if (!ObjectProcess::is_syntax_checked())
    set_load_progression(100, (char *)((get_obj_load() ? "OVERLAY LOAD DONE"
                                                       : "PROGRAM LOAD DONE")));

  if (get_obj_load()) // overlaying... 88214 9/22/04 VG
  {                   // tell all spawned tools
    EV_Comm_Container *commholder2 = EV_CURTP->GetCommContainer();
    if (commholder2) {
      boolean status1 = GetBlockNotify();
      SetBlockNotify(FALSE); // unblock window notify during load
      commholder2->broadcast(EV_DISCONNECT, EV_END_ACTIONS, (int16)success, -1);
      SetBlockNotify(status1); // reblock window notify during load
    }
  }

  // program load is complete, update the derived privacy settings.
  EV_CURTP->UpdateDerivedPrivacy(true);

  return success;
} // ObjectProcess::load_file */

//------------------------------------------------------------------------------
ObjectProcess::SaveFileResult ObjectProcess::permissionToSaveFile(bool the_justSave) const {
  if (access(get_fullname(), F_OK) == -1)
    return SaveFileResult::SUCCESS;

  // file is not writable, so give error message
  if (access(get_fullname(), W_OK) == -1) {
    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "AIO_NOT_WRITABLE", 0,
                     __FILE__, __LINE__, get_fullname());
    return SaveFileResult::FAILURE;
  }

  if (!the_justSave &&
      !tr_error_handler(ERR_YES_NO, EV_OBJLOAD, TR, "AIO_FILE_OVERLAY", 0,
                        __FILE__, __LINE__, get_fullname()))
    return SaveFileResult::CANCELLED; // not allow to overlay

  return SaveFileResult::SUCCESS;
}

namespace {
    bool EncryptedCheckAndWriteManifestFile(const std::string & unaFile)
    {
        // If protected program, go through the process of updating the manifest file
        // Else, for non encrypted program, don't worry about writing the manifest file and simply return true
        if (EV_CURTP->GetProtectedProgram())
        {
            AsciiIO::UnisonProgramData programDataNew = AsciiIO::ParseUnisonSyntax(unaFile, make_shared<EncryptedFileFactory>());

            std::string errorSum;
            for (auto&& error : programDataNew.errors)
                errorSum += (!errorSum.empty() ? "\n" : "") + std::string("Error: ") + error.location + (error.location.empty() ? "" : "- ") + error.message;

            // if error occurred, display them
            // else continue with writing of the manifest file
            if (!programDataNew.successful)
            {
                tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR,
                    "AIO_ERRORS", 0, 0, 0, "Parse Object Definition",
                    errorSum.c_str(), programDataNew.errors.size());
            }
            else
            {
                // for encrypted programs, we want to update the manifest in case there are additional files that need to be added
                TestProgram::ExportManifest currentManifest = TestProgram::ReadExportManifest(unaFile);

                if (!currentManifest.programKey.empty())
                {
                    auto files = stgcore::TestProgram::GetFileForProgramExport(programDataNew.objects, unaFile);
                    auto manifest = stgcore::TestProgram::MergeManifest(files);

                    // copy original program key to the newly written manifest
                    // since this special case doesn't create a new program key
                    manifest.programKey = currentManifest.programKey;

                    // always write newly saved program's manifest file
                    // There currently isn't a way to identify it is "dirty"
                    stgcore::TestProgram::WriteExportManifest(manifest);
                }
            }

            return programDataNew.successful;
        }
        else
          return true;
    }
}

//------------------------------------------------------------------------------
ObjectProcess::SaveFileResult ObjectProcess::save_file(void) {
  TEXT string[20] = "";
  time_str(string);
  char str_buf[2048] = "";
  sprintf(str_buf, "Saving Test Program... %s", get_fullname());
  char prevFile[512] = "";

  if (get_obj_load() == 0) // will set only if it is an .eva
  {
    strcpy(prevFile, GetAIODefaultFile());
    SetAIODefaultPath((char *)expanding_path(get_pathname()));
    SetAIODefaultFile((char *)get_filename());

    if (checkSaveErrors())
      return SaveFileResult::SUCCESS;
  }

  EVO_ExternalRef::check_N_make_path(GetAIODefaultPath());

  EV_CURTP->EVXStateNotification(EVX_ENVISION_SAVING, str_buf);
  auto permission = permissionToSaveFile(my_justSave);
  if (permission != SaveFileResult::SUCCESS)
    return permission;

  boolean success = FALSE;

  EV_Comm_Container *commholder1 = EV_CURTP->GetCommContainer();
  if (commholder1)
    commholder1->set_save_time(); // tag when the save attemp occurs

  // This is a temporary until the dirty bit is implemented
  // The global NeedsSave override in this case isn't needed so much since 
  // 'save_all_objects' below skips looking at that flag HOWEVER, the 
  // EVO_ExternalRef::saved_extref still looks at the flag for various 
  // reasons, so leave this alone until the EVO_ExternalRef and NeedsSave
  // is refactored
  EV_CURTP->GetSymbolTable().MarkLSymtabStatus(EVO_SymStatus::NeedsSave);
  int total = 0;
  BaseSymbol **not_in_eva = search_patterns(total);
  const char *orig_filename = get_fullname();
  std::string origFile(orig_filename ? orig_filename : "");
  success = ((boolean)save_pattern_files(get_prevpath(), total, not_in_eva));
  if (success) {
    instance(origFile.c_str());

    success &= save_all_objects(EV_CURTP->GetFirstObjectInEva());
    if (success)
      success &= ((boolean)EVO_ExternalRef::saved_extref());
    if (success)
      success &= ((boolean)update_pattern_map_paths(get_prevpath()));
    if (success)
      success &= updateAppLib(get_prevpath(), prevFile);
    if (success)
      success &= updateLimitTable(get_prevpath());
    // After saving all the files, this function will update the manifest file for encrypted program
    if (success)
        success &= EncryptedCheckAndWriteManifestFile(get_fullname());
  }
  if (not_in_eva)
    delete[] not_in_eva;

  time_str(string);
  return success ? SaveFileResult::SUCCESS : SaveFileResult::FAILURE;
} // ObjectProcess::save_file */

//------------------------------------------------------------------------------

void ObjectProcess::writeSaveObjects()
{
  if (!saveObjects.empty()) {
    AsciiIO::WriteUnisonSyntaxResult saveResult;
    // Now save the new objects
    if (EV_CURTP->GetProtectedProgram())
      saveResult = AsciiIO::WriteUnisonSyntax(my_filename, saveObjects, make_shared<EncryptedFileFactory>());
    else
      saveResult = AsciiIO::WriteUnisonSyntax(my_filename, saveObjects);
    if (!saveResult.errors.empty())
    {
      for (auto &err: saveResult.errors)
      {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, err.c_str());
      }
    }
    saveObjects.clear();
  }
}

void ObjectProcess::updateSaveNotification(BaseSymbol* obj, const int saved) 
{
  if (!obj) return;
  // Send save progress notification
  const char *name = obj->GetName();
  if (obj->GetType() == EV_EXTERNAL_REF)
    name = "ExternalRef";
  if (obj->GetType() == EV_TEST_PROG)
    name = EV_CURTP->GetProgName();
  const char *type_str = EV_NS(ev_GetTypeStr(obj->GetType()));

  int percent = (my_total_objects ? (100 * saved / my_total_objects) : 0);
  if (saved <= my_total_objects) {
    char comment[2048] = "";
    sprintf(comment, "%d; Saving %d of %d objects: %s, '%s'", percent, saved,
            my_total_objects, type_str, name);
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVE_CONT, comment);
  }
}

void ObjectProcess::countSaveTotalObjects(BaseSymbol* the_list)
{
  if (!the_list) return;
  BaseSymbol *next = the_list;
  for (; next; next = next->GetNextEvaObject()) {
    // not from extref but total is zero, then OP is saving evo without saving
    // eva.  Calculate the total objects to be saved.
    if (my_total_objects == 0) {
      // SPR129528: when object is marked as it was created by Object
      // Accessor, then do not count this object
      if (next->IsCreatedByObjectAccessor() == TRUE)
        continue;
      my_total_objects++;
      if (next->GetType() == EV_EXTERNAL_REF)
        my_total_objects =
            my_total_objects + ((EVO_ExternalRef *)next)->objects_in_total();
    }
  } // for
}

void ObjectProcess::pushProgDataOntoSaveObjects(BaseSymbol* obj)
{
  try {
    if (checkSaveObject(obj)) {
      std::shared_ptr<ProgramData::BaseObject> saveObject = 
                      ObjectProcessor::ProgramDataObjectFactory::instance()
                      .GetProgramDataObject(obj);
      // Need to update the BaseObject with the new saved data so that 
      // future saves where it isn't a chosen object gets the previously
      // saved data.
      ObjectProcessor::AsciiIOObjectRegistry::instance().registerObject(saveObject, obj);

      if (saveObject)
        saveObjects.push_back(saveObject);
    }
  } catch (std::exception &e) {
  }
}
void ObjectProcess::pushBaseObjectOntoSaveObjects(BaseSymbol* obj)
{
  try {
    if (checkSaveObject(obj)) {
      std::shared_ptr<ProgramData::BaseObject> saveObject = 
            stgcore::ObjectProcessor::GetBaseObjectForBaseSymbol(obj);

      if (saveObject)
        saveObjects.push_back(saveObject);
    }
  } catch (std::exception &e) {
  }
}

// save_all_objects will save all current ProgramData objects for the BaseSymbols passed in ignoring 
// the NeedsSave flag
boolean ObjectProcess::save_all_objects(BaseSymbol *the_list)
{
  if (my_filename == "")
    return FALSE;

  // Empty list, nothing to save, so it should be successfully saved
  if (!the_list)
    return TRUE;

  if (permissionToSaveFile(TRUE) != SaveFileResult::SUCCESS)
    return FALSE;

  // my_total_objects used in calculating save percentage
  countSaveTotalObjects(the_list);

  boolean success = TRUE;
  int saved = 0;
  BaseSymbol* next = 0;
  while (tr_sp->reset_flag != EVs_SOFT_RESET) {
    // get the next object to save
    next = (next ? next->GetNextEvaObject() : the_list);
    if (!next)
      break;
    // SPR129528: when object is marked as it was created by Object
    // Accessor, then do not save it to the file
    if (next->IsCreatedByObjectAccessor() == TRUE)
      continue;

    updateSaveNotification(next, saved);
    pushProgDataOntoSaveObjects(next);
    saved++;
  } // for
  writeSaveObjects();
  return success;
}

// save_all_objects will save all current ProgramData objects for the BaseSymbols passed in ignoring 
// the NeedsSave flag
boolean ObjectProcess::save_all_objects(const std::vector<BaseSymbol*> & objVec)
{
    if (my_filename == "")
    return FALSE;

  // Empty vector, nothing to save, so it should be successfully saved
  // Only save_selected_objects (old version 'from_extref' can create empty files)
  if (objVec.empty())
    return TRUE;

  if (permissionToSaveFile(FALSE) != SaveFileResult::SUCCESS)
    return FALSE;

  // my_total_objects used in calculating save percentage is set
  // before passing in objVec

  boolean success = TRUE;
  int saved = 0;
  auto vIter = objVec.begin();
  while (tr_sp->reset_flag != EVs_SOFT_RESET) {
    if (vIter == objVec.end())
      break;
    updateSaveNotification(*vIter, saved);
    pushProgDataOntoSaveObjects(*vIter);
    saved++;
    ++vIter;
  } // for
  writeSaveObjects();
  return success;
}

// save_selected_objects may be a bit misleading. It saves all symbols in the_list
// HOWEVER, symbols with IsNeedsSaveSet()==true will save the ProgramData (Current BaseSymbol in memory)
// Otherwise, the BaseObject (last registered/cached data from file read or last ProgramData save) 
//            will be saved out. This means objects the user didn't want to save updated values for are
//            saved in an old state.
// Thus, the 'NeedsSave' flag is really more of a 'selected for save' flag, not a 'dirty' flag.
boolean ObjectProcess::save_selected_objects(BaseSymbol *the_list)
{
  if (my_filename == "")
    return FALSE;

  // to create an empty file for external ref with no object but filename
  // it's to prevent errors when the external ref is loaded
  bool saveEmptyFile = (!the_list);

  if (permissionToSaveFile(TRUE) != SaveFileResult::SUCCESS)
    return FALSE;

  // my_total_objects used in calculating save percentage
  countSaveTotalObjects(the_list);

  boolean success = TRUE;
  int saved = 0;
  BaseSymbol* next = 0;
  while (tr_sp->reset_flag != EVs_SOFT_RESET && !saveEmptyFile) {
    // get the next object to save
    next = (next ? next->GetNextEvaObject() : the_list);
    if (!next)
      break;
    // SPR129528: when object is marked as it was created by Object
    // Accessor, then do not save it to the file
    if (next->IsCreatedByObjectAccessor() == TRUE)
      continue;

    updateSaveNotification(next, saved);

    // See function comments above on how NeedsSave is more of a 'selected for updated save' flag
    if (next->IsNeedsSaveSet())
    {
      pushProgDataOntoSaveObjects(next);
      next->ResetNeedsSave();
    }
    else
    {
      pushBaseObjectOntoSaveObjects(next);
    }
    saved++;
  } // for
  writeSaveObjects();
  return success;
}


//------------------------------------------------------------------------------
void ObjectProcess::saveObjectArray(const char **objNames, int numNames) {
  if (!objNames || numNames <= 0)
    return;

  // search given objects
  std::vector<BaseSymbol*> objVector;
  objVector.reserve(numNames);
  for (int num = 0; num < numNames; ++num) {
    if (objNames[num]) {
      BaseSymbol *obj = TR_FindSymbol(objNames[num]);
      if (obj && !obj->GetUNL() && !obj->IsCreatedByObjectAccessor()) {
        objVector.push_back(obj);
      }
    }
  }

  if (objVector.empty()) {
    tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_2_STR", 0, __FILE__,
                     __LINE__, "No object to save", get_filename());
    return;
  }

  // save the object array
  my_total_objects = objVector.size();
  save_all_objects(objVector);
}

//------------------------------------------------------------------------------
void ObjectProcess::set_filename(const char *the_filename,
                                 const BaseSymbol *the_extref) {
  if ((the_filename == 0) || (the_filename[0] == 0))
    return;
  my_resolved = NULL;

  // Need to be PATH_MAX, if less than that, there will be ABW, and might
  // crash ObjectProcessor
  char path[PATH_MAX + 1] = "";
  if (readlink(the_filename, path, PATH_MAX) > 0)
    my_resolved = expanding_path(NULL, the_filename, 1, 1);

  my_filename = the_filename;
  my_extref = the_extref;
} // ObjectProcess::set_filename */

//------------------------------------------------------------------------------
void ObjectProcess::set_obj_load(int the_object) {
  my_obj_load = the_object;
} // ObjectProcess::set_obj_load */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_filename(void) const {
  return ((my_filename != "") ? file_part(my_filename.c_str()) : "");
} // ObjectProcess::get_filename */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_pathname(void) const {
  return ((my_filename != "") ? dir_part(my_filename.c_str()) : "");
} // ObjectProcess::get_pathname */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_backup_filename(void) const {
  return ((my_bak_file && my_bak_file[0]) ? file_part(my_bak_file) : "");
} // ObjectProcess::get_filename */
//------------------------------------------------------------------------------
const char *ObjectProcess::JustProcessName(void) {
  int ObjMgr = 0;
  return ProcessName(ObjMgr);
} // ObjectProcess::JustProcessName */

//------------------------------------------------------------------------------
const char *ObjectProcess::ProcessName(void) {
  return get_pure_tool(JustProcessName());
} // ObjectProcess::ProcessName */

//------------------------------------------------------------------------------
const char *ObjectProcess::ProcessFullname(void) {
  return tr_find_file(getenv("PATH"), ProcessName());
} // ObjectProcess::ProcessFullname */

//------------------------------------------------------------------------------
const char *ObjectProcess::ProcessName(int &the_old) {
  static const char *ObjPro = "ObjectProcessor";
  static const char *process = ObjPro;
  static int old_process = -1;

  if (old_process < 0)
    old_process = 0; // ObjectProcessor

  the_old = old_process;
  return process;
} // ObjectProcess::ProcessName */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_log_filename(void) {
  static EV_RefString trace_file;
  if (!trace_file.isEmpty())
    return trace_file;

  const char *object_trace = getenv(EV_OBJECT_TRACE);
  trace_file = getRcreate_log_filename();
  if (object_trace && object_trace[0]) {
    EV_RefString trace_path(expanding_path(object_trace));
    if (access(trace_path, R_OK) != 0) {
      char buf[2048] = "";
      sprintf(buf, "mkdir -m 0777 -p %s", trace_path.getSafeString());

      system(buf); // run command
    }

    if (access(trace_path, W_OK) != 0) {
      tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_2_STR", 0, __FILE__,
                       __LINE__, "Unable to write ObjectProcessor's logfile",
                       trace_path.getSafeString());
      return trace_file;
    }

    trace_file.sprintf(
        "%s/%s", trace_path.getSafeString(),
        (trace_file.getSafeString() + strlen(get_log_path()) + 1));
  }

  return trace_file;
} // ObjectProcess::get_log_filename */

//------------------------------------------------------------------------------
const char *ObjectProcess::getRcreate_log_filename(int the_save) {
  static char log_filename[PATH_MAX] = "";
  if (log_filename[0])
    return log_filename;

  int old_process = 0;
  sprintf(log_filename, "%s/%s_%s.log", get_log_path(),
          EV_NS(ProcessName(old_process)), (the_save ? "SAVE" : "LOAD"));

  if (access(log_filename, W_OK) == 0) // permitted to write
  {
    char log_backup[PATH_MAX] = "";
    snprintf(log_backup, PATH_MAX, "%s.bak", log_filename);
    rename(log_filename, log_backup);
    chmod(log_backup, 00666);
  }

  return log_filename;
} // ObjectProcess::getRcreate_log_filename */

//------------------------------------------------------------------------------
const char *ObjectProcess::PreProcessIfNecessary(void) const {
  if (my_filename == "")
    return NULL;

  const char *file = get_filename();
  char *ext = (char *)strchr(file, '.');

  prepend_anypath_env_variable(get_pathname(), "PATH", GetAIODefaultPath());
  char *trans = strdup(change_extension(TRANSFILE_PREFIX, ext));
  const char *trans_program = tr_find_file(getenv("PATH"), trans);
  if (trans)
    free(trans);
  if ((trans_program == NULL) || (trans_program[0] == 0))
    return get_fullname();

  static char output[1024] = "";
  memset(output, 0, sizeof(output));
  sprintf(output, "/tmp/PreProcess_%s.%d", file, getpid());
  if (access(output, F_OK) == 0)
    unlink(output);

  char cmd[20000] = "";
  sprintf(cmd, "cat %s | %s %s %s > %s; chmod 777 %s", get_fullname(),
          trans_program, get_fullname(), trans_program, output, output);

  system(cmd); // run command

  while (access(output, F_OK) == -1)
    sleep(2);
  return output;
} // ObjectProcess::PreProcessIfNecessary */

//------------------------------------------------------------------------------
const char *ObjectProcess::PostProcessIfNecessary(void) const {
  if (my_filename == "")
    return NULL;

  const char *file = get_filename();
  char *ext = (char *)strchr(file, '.');

  const char *defaultpath = GetAIODefaultPath();
  prepend_anypath_env_variable(get_pathname(), "PATH", defaultpath);
  char *trans = strdup(change_extension(TRANSOUT_PREFIX, ext));
  const char *trans_outfile = tr_find_file(getenv("PATH"), trans);
  const char *loadpath = NULL;

  if ((trans_outfile == NULL) || (trans_outfile[0] == 0)) {
    prepend_anypath_env_variable(get_prevpath(), "PATH", defaultpath, 0);
    trans_outfile = tr_find_file(getenv("PATH"), trans);
  }

  if (trans_outfile && trans_outfile[0] && loadpath && loadpath[0] &&
      defaultpath && defaultpath[0] && strcmp(defaultpath, loadpath)) {
    tr_error_handler(
        ERR_CONTINUE, EV_OBJLOAD, TR, "AIO_DIFF_PATH_FOR_TRANS_OUT", 0,
        __FILE__, __LINE__, trans, defaultpath, loadpath,
        change_extension(TRANSFILE_PREFIX, ext), trans, defaultpath, trans);
    trans_outfile = NULL;
  }

  if (trans)
    free(trans);
  return trans_outfile;
} // ObjectProcess::PostProcessIfNecessary */

//------------------------------------------------------------------------------
const char *ObjectProcess::backup_a_file(const char *the_filename,
                                         int the_copy) {
  EV_RefString backup(DLLFileStatus::backupFile(the_filename, the_copy, true));
  if (backup.isEmpty())
    return 0;

  static char backup_file[2048] = "";
  strcpy(backup_file, backup);
  return backup_file;
} // ObjectProcess::backup_a_file */

//------------------------------------------------------------------------------
int ObjectProcess::install_evso_if_necessary(void) {
  int install_necessary_method_for_loading(void);
  if (is_stand_alone())
    return install_necessary_method_for_loading();
  return 0;
} // ObjectProcess::install_evso_if_necessary */

//------------------------------------------------------------------------------
int ObjectProcess::is_stand_alone(void) {
  int using_VMemory(void);
  return (ObjectProcess::is_syntax_checked() || using_VMemory());
} // ObjectProcess::is_stand_alone */

//------------------------------------------------------------------------------
int ObjectProcess::is_syntax_checked(void) {
  return (my_process
              ? (my_process->is_job(CHECK) || my_process->is_job(PARSE) ||
                 my_process->is_job(DEPTH_PARSE) ||
                 my_process->is_job(DEPTH_PATTERN) ||
                 my_process->is_job(DEPTH_CHECK))
              : 0);
} // ObjectProcess::is_syntax_checked */

//------------------------------------------------------------------------------
int ObjectProcess::is_syntaxNpattern_checked(void) {
  return (my_process ? my_process->is_job(DEPTH_PATTERN) : 0);
} // ObjectProcess::is_syntaxNpattern_checked */

//------------------------------------------------------------------------------
int ObjectProcess::is_depth_syntax_checked(void) {
  return (my_process ? (my_process->is_job(DEPTH_CHECK) ||
                        my_process->is_job(DEPTH_PATTERN) ||
                        my_process->is_job(DEPTH_PARSE))
                     : 0);
} // ObjectProcess::is_depth_syntax_check */

//------------------------------------------------------------------------------
int ObjectProcess::is_parse_only(void) {
  return (my_process
              ? (my_process->is_job(PARSE) || my_process->is_job(DEPTH_PARSE))
              : 0);
} // ObjectProcess::is_parse_only */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_resolved_file(void) const {
  return (!my_resolved.isEmpty() ? file_part(my_resolved.getSafeString())
                                 : get_filename());
} // ObjectProcess::get_resolved_file */

//------------------------------------------------------------------------------
const char *ObjectProcess::get_resolved_fullname(void) const {
  return (!my_resolved.isEmpty() ? my_resolved.getSafeString()
                                 : get_fullname());
} // ObjectProcess::get_resolved_fullname */

//------------------------------------------------------------------------------
BaseSymbol **ObjectProcess::search_patterns(int &the_total) const {
  the_total = 0;

  int num = TR_GetNumOfNames(EV_TI_PATTERN);
  if (num <= 0)
    return NULL;

  BaseSymbol **objs = new BaseSymbol *[num];
  memset(objs, 0, sizeof(BaseSymbol *) * num);

  the_total = EV_GetObjectPtrList(objs, num, EV_TI_PATTERN);
  return objs;
} // ObjectProcess::search_patterns */

//------------------------------------------------------------------------------
// Returns the number of elements that are identical in the specified strings
// starting a index 0.
//------------------------------------------------------------------------------
int ObjectProcess::get_match_count(const char *str1, int str1_len,
                                   const char *str2, int str2_len) const {
  int count = 0;
  int smallest_len = str1_len;
  if (str2_len < str1_len)
    smallest_len = str2_len;

  while (count < smallest_len && str1[count] == str2[count])
    count++;

  return count;
}

//-----------------------------------------------------------------------------------
// Pattern map paths need updation if 'Save As' is used and the path to save
// the program is different than the path, which was used to load the program
// originally. This function updates the pattern map paths.
//-----------------------------------------------------------------------------------
int ObjectProcess::update_pattern_map_paths(const char *prev_eva_path) const {
  int prev_eva_path_len = strlen(prev_eva_path);
  const char *new_eva_path = GetAIODefaultPath();
  int new_eva_path_len = strlen(new_eva_path);

  int path_changed = strcmp(new_eva_path, prev_eva_path);
  int success = 1;
  if (path_changed) {
    int total_patsetups = 0;

    int num = TR_GetNumOfNames(EV_PAT_SETUP);
    if (num <= 0)
      return success;

    BaseSymbol **objs = new BaseSymbol *[num];
    memset(objs, 0, sizeof(BaseSymbol *) * num);

    total_patsetups = EV_GetObjectPtrList(objs, num, EV_PAT_SETUP);
    for (int ii = 0; ii < total_patsetups; ii++)
      if (objs[ii]) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)objs[ii];
        const char *load_from_file = patsetup->GetAioLoadFromFile();
        char *new_load_from_path =
            get_load_from_path(prev_eva_path, new_eva_path, load_from_file);
        char *new_load_from_filename =
            get_new_aio_load_from_file(load_from_file, new_load_from_path);
        patsetup->PutAioLoadFromFile(new_load_from_filename);
        if (new_load_from_path)
          delete[] new_load_from_path;
        if (new_load_from_filename)
          delete[] new_load_from_filename;
      }

    if (objs)
      delete[] objs;
  }
  return success;
}

//---------------------------------------------------------------------------

char *ObjectProcess::get_load_from_path(const char *prev_eva_path,
                                        const char *new_eva_path,
                                        const char *load_from_file) const {

  int prev_eva_path_len = strlen(prev_eva_path);
  int new_eva_path_len = strlen(new_eva_path);

  // If the PatternMap object was created automatically and there are no
  // patterns the load_from_path of the PatternMap object will be NULL. In
  // this case the load_from_path should be the same as the eva path.
  const char *load_from_path = NULL;
  int load_from_path_len = 0;
  if (load_from_file != NULL) {
    load_from_path = dir_part(load_from_file);
    load_from_path_len = strlen(load_from_path);
  }

  // The paths for the PatternFiles are relative to the files that the
  // patternmap/externalref was contained in. We need to generate the new
  // path names to save the files with the same relative locations. The
  // following conditions can occur:
  //
  // 1. The load_from_path is the eva path, relative paths are applied
  // directly
  //    to the new_eva_path.
  //
  // 2. The load_from_path is one or more directories levels down from the
  //    eva path.  Need to get the path from the eva path and append it to
  //    the new_eva_path before applying the relative pattern paths.
  //
  //    For Example,
  //       orig_eva_path  = /net/genesis1/tel/test_programs/Projects/C8086Save
  //       load_from_path =
  //       /net/genesis1/tel/test_programs/Projects/C8086Save/evos/evos2/
  //       new_eva_path   =
  //       /net/genesis1/tel/test_programs/Projects/C8086RelPaths
  //
  //       apppend_path   = /evos/evos2/
  //       new_load_from_path =
  //       /net/genesis1/tel/test_programs/Projects/C8086RelPaths/evos/evos2/
  //
  // 3. The load_from_path is in a directory that is at the same level as
  //    the eva path. Need to get the common starting directory, and first
  //    remove the remaining eva directory from the new path, then append
  //    the remaining load_from_path directory, then apply the relative
  //    pattern paths.
  //
  //    For Example,
  //       orig_eva_path  =
  //       /net/genesis1/tel/test_programs/Projects/C8086Save/prog
  //       load_from_path =
  //       /net/genesis1/tel/test_programs/Projects/C8086Save/evos/evos2/
  //       new_eva_path   =
  //       /net/genesis1/tel/test_programs/Projects/C8086RelPaths/prog
  //
  //       strip_off_path     = /prog
  //       append_path        = /evos/evos2/
  //       new_load_from_path =
  //       /net/genesis1/tel/test_programs/Projects/C8086RelPaths/evos/evos2/
  //
  char *strip_path = NULL;
  int strip_path_len = 0;

  const char *append_path = NULL;
  int append_path_len = 0;
  int num_dirs_back = 0;

  int match_count = 0;
  if (load_from_path != NULL)
    match_count = get_match_count(prev_eva_path, prev_eva_path_len,
                                  load_from_path, load_from_path_len);

  if ((prev_eva_path_len != load_from_path_len ||
       match_count != prev_eva_path_len) &&
      load_from_path != NULL) {
    // get the path to strip off the new path, and the path to append to the
    // new_path to create the new_load_from_path

    if (match_count == prev_eva_path_len) {
      // need to get the path to append to the new path, the load_from_path is
      // a subdirectory of the eva_path
      append_path = &load_from_path[match_count];
      append_path_len = strlen(append_path);
    } else {
      // get the sub path that needs to be stripped of the eva_path
      strip_path = (char *)&(prev_eva_path[match_count]);
      strip_path_len = strlen(strip_path);

      if (strip_path_len > 0) {
        // get number of directory levels to back up
        for (int index = 0; index < strip_path_len; index++) {
          if (strip_path[index] == '/')
            num_dirs_back++;
        }

        num_dirs_back++;
      }

      // need to get the path to append to the new path, the load_from_path is
      // a subdirectory of the eva_path (back off the next slash)
      while (load_from_path[match_count - 1] != '/' && match_count > 0)
        match_count--;
      append_path = &load_from_path[match_count];
      append_path_len = strlen(append_path);
    }
  }

  char *new_load_from_path = new char[new_eva_path_len + append_path_len + 5];
  strcpy(new_load_from_path, new_eva_path);

  // backup num_dirs_back directory levels.
  if (num_dirs_back > 0) {
    int num_dirs = 0;
    int loc = new_eva_path_len - 1;
    while (loc >= 1 && num_dirs < num_dirs_back) {
      if (loc >= 1 && new_load_from_path[loc - 1] == '/')
        num_dirs++;

      if (num_dirs != num_dirs_back)
        loc--;
    }
    new_load_from_path[loc] = '\0';
  }

  // append the append_path to the end of the new path
  if (append_path_len > 0)
    strcat(new_load_from_path, append_path);
  return new_load_from_path;
}

//--------------------------------------------------------------------------
// Returns the new eva path.
//--------------------------------------------------------------------------
char *
ObjectProcess::get_new_aio_load_from_file(const char *load_from_file,
                                          char *new_load_from_path) const {
  // const char* load_from_path = NULL;
  // int load_from_path_len = 0;
  const char *load_from_filename = NULL;

  if (load_from_file != NULL) {
    // load_from_path = dir_part(load_from_file);
    // load_from_path_len = strlen(load_from_path);
    load_from_filename = file_part(load_from_file);
  }

  int new_load_from_path_len = strlen(new_load_from_path);

  int filelen = 0;
  const char *new_eva_file = GetAIODefaultFile();
  filelen = strlen(new_eva_file);
  int eva_file = TRUE;

  if (load_from_file != NULL) {
    char *ext = (char *)rindex(load_from_filename, '.');
    if (ext) {
      ext++;
      eva_file = strcmp(ext, "eva") == 0;
    } else
      eva_file = FALSE;

    if (eva_file == FALSE)
      filelen = strlen(load_from_filename);
  }

  char *new_load_from_filename = new char[new_load_from_path_len + filelen + 3];
  if (eva_file)
    sprintf(new_load_from_filename, "%s/%s", new_load_from_path, new_eva_file);
  else
    sprintf(new_load_from_filename, "%s/%s", new_load_from_path,
            load_from_filename);

  return new_load_from_filename;
}


std::unique_ptr<std::ostream> ObjectProcess::
InitPatternUnoSave()
{
    std::unique_ptr<std::ostream> ret;
    if(permissionToSaveFile(TRUE)!=SaveFileResult::SUCCESS) return ret;

    // ok so backup the current file
    const char* backup = backup_a_file( get_fullname(), 1 );
    if( backup && backup[0] ) {
        if( my_bak_file ) free( my_bak_file );
        my_bak_file = strdup( backup );
    }

    static char output[1024] = "";    memset( output, 0, sizeof( output ));
    strcpy( output, get_fullname() );

    try {
        if (EV_CURTP->GetProtectedProgram())
            ret = stgcore::Encryption::CreateOStream(output, stgcore::Encryption::StreamKey::Program);
        else
            ret.reset(new std::ofstream(output, std::ios::out | std::fstream::trunc));
    }
    catch (...)   {
    }

    if( !ret ) {
        tr_error_handler( EVERROR, EV_OBJLOAD, TR, "AIO_NOT_WRITABLE", 0,
                          __FILE__, __LINE__, output );
        return ret;
    } // if unable to open

    const char* version = getUnisonString();
    *ret << version;
    *ret << "\n";

    return ret;
}

int savePatternFile( const char* the_ascii_to,
                     const char* the_from_path,
                     int&        the_save,
                     EVO_TIPattern* patObj,
                     const char* the_cache_to,
                     const char* the_ascii_fr,
                     const char* the_cache_fr)
{

    int success            = 0;
    PatternExtRef* pattern = NULL;
    int saving_uvo         = 1;
    ObjectProcess* op      = ObjectProcess::instance( the_ascii_to );
    if (op == NULL) return FALSE;

    the_save = PatternExtRef::updating_required(patObj, the_save );
    if( the_save ) {
        static int ask_evo = -1;  // not yet asking the pattern evo saving
        if( ask_evo < 0 )
            ask_evo = tr_error_handler( ERR_YES_NO, EV_OBJLOAD, TR,
                                        "AIO_PATTERN_EXTFILE_OVERLAY", 0,
                                        __FILE__, __LINE__ );
        saving_uvo = ask_evo;
    }
    else saving_uvo = 0;
    PatternExtRef::check_compression( the_ascii_fr, patObj );
    pattern  = PatternExtRef::get_patterns( PatternExtRef::add_patterns( the_ascii_to,  the_cache_to, NULL));

    // copy the epf file to a new directory if it does not already exist in
    // that directory. This is used when SaveAs is done to copy the program
    // to a differnt directory.
    success = pattern->chk_N_copy_cache( the_from_path, patObj, the_cache_fr );

    if (success == FALSE) {
        EVO_TIPattern* tipat = (EVO_TIPattern*)patObj;
        int segment_id = tipat->GetSavedSegmentId();


        // The chk_N_copy_cache method will fail if the pattern object is a newly
        // created pattern. This occurs because its path is /tmp, but no epf exists
        // yet. This code will set status TRUE, if chk_N_copy_cache failed and
        // the pattern is a new pattern.
        const char* epfpath = tipat->GetEpfPathName(segment_id);
        if (epfpath != NULL && strcmp(epfpath,"/tmp") == 0)
            success = TRUE;
    }

    if (the_save) {

        if( EV_CURTP->TestChangeFlags( EVG_SAVE_TO_CACHE )) return FALSE;

        if( saving_uvo ) {
            auto fileStrm = op->InitPatternUnoSave();
            if (!fileStrm)
                return FALSE;
            patObj->SavePattern(fileStrm, 0);
        }
    }


    if( pattern )  {
        pattern->chk_N_copy_ascii( the_from_path, patObj, the_ascii_fr );
        pattern->set_filename( the_ascii_to, the_cache_to );
        pattern->postprocess_pattern( patObj );
        PatternExtRef::del_patterns( pattern );
        pattern = NULL;
    }

    return success;
} // savePatternFile


//------------------------------------------------------------------------------
// PURPOSE: To go thru each of the TIPattern objects and save all the segments
// that have been modified. If the path changed because of saving to a new
// directory this method will also copy the unos and upfs to the new
// directory.
//------------------------------------------------------------------------------
int ObjectProcess::save_pattern_files(const char *prev_eva_path, int the_total,
                                      BaseSymbol **the_objects) const {
  if ((the_total <= 0) || (the_objects == NULL))
    return 1;

  int prev_eva_path_len = strlen(prev_eva_path);
  const char *new_eva_path = GetAIODefaultPath();
  if (new_eva_path == NULL)
    new_eva_path = "";
  int new_eva_path_len = strlen(new_eva_path);

  int success = 1;
  for (int ii = 0; ii < the_total; ii++)
    if (the_objects[ii]) {
      char *ascii_fr = NULL;
      char *cache_fr = NULL;
      EVO_TIPattern *tipat = (EVO_TIPattern *)the_objects[ii];

      int num_segments = tipat->GetNumSegments();
      for (int segment_index = 0; segment_index < num_segments;
           segment_index++) {
        // tell the TIPattern object which segment we are saving
        tipat->SetSaveSegment(segment_index);

        // get the filename and relative paths for the epf and evo files.
        const char *filename = tipat->GetFileName();
        int filename_len = strlen(filename);

        const char *evo_path = tipat->GetEvoPathName();
        int evo_path_len = strlen(evo_path);

        const char *epf_path = tipat->GetEpfPathName(TRUE);
        int epf_path_len = strlen(epf_path);

        const char *current_epf_path = tipat->GetEpfPathName();
        int current_epf_path_len = strlen(current_epf_path);

        // get the path of the file that this pattern object was loaded from
        // (this is the file that the PatternMap or ExternalRef was is).
        const char *load_from_file = tipat->GetAioLoadFromFile();
        int load_from_file_len = strlen(load_from_file);

        const char *load_from_path = dir_part(load_from_file);

        char *new_load_from_path =
            get_load_from_path(prev_eva_path, new_eva_path, load_from_file);

        int new_load_from_path_len = strlen(new_load_from_path);

        // get resolved path for the new evo file
        const char *new_evo_path = expanding_path(evo_path, new_load_from_path);
        EVO_ExternalRef::check_N_make_path(new_evo_path);
        // get the full pathname to the new evo file.
        char *ascii_to = new char[strlen(new_evo_path) + filename_len + 10];
        sprintf(ascii_to, "%s/%s%s", new_evo_path, filename,
                PatternLV::GetSrcExtS());

        // get resolved path for the new epf file
        const char *new_epf_path = expanding_path(epf_path, new_load_from_path);
        EVO_ExternalRef::check_N_make_path(new_epf_path);
        // get the full pathname to the new epf file
        char *cache_to = new char[strlen(new_epf_path) + filename_len + 10];
        sprintf(cache_to, "%s/%s", new_epf_path, filename);

        PatternLV *patlv = tipat->GetGenericPatternLVI(
            segment_index); // get the generic patternlv

        // get the resolved path to the old evo path
        const char *old_evo_path = expanding_path(evo_path, load_from_path);
        ascii_fr = new char[strlen(old_evo_path) + filename_len + 10];
        // get the full pathname to the old evo file
        sprintf(ascii_fr, "%s/%s%s", old_evo_path, filename,
                PatternLV::GetSrcExtS());

        // get the resolved path to the old epf path
        const char *old_epf_path =
            expanding_path(current_epf_path, load_from_path);
        cache_fr = new char[strlen(old_epf_path) + filename_len + 10];
        // get the full pathname to the old evo file
        sprintf(cache_fr, "%s/%s", old_epf_path, filename);

        int path_changed = strcmp(new_eva_path, prev_eva_path);
        char *orig_load_from = NULL;
        if (path_changed) {
          char *new_load_from_filename =
              get_new_aio_load_from_file(load_from_file, new_load_from_path);

          // Make a copy of the original load from path, to restore it before
          // the next segment is saved.
          orig_load_from = new char[load_from_file_len + 1];
          strcpy(orig_load_from, load_from_file);

          // temporarily change the LoadFromPath so the epf file is stored in
          // the correct directory
          tipat->PutAioLoadFromFile(new_load_from_filename);
          if (new_load_from_filename)
            delete[] new_load_from_filename;
        }

        int save = PatternExtRef::pattern_dirty(tipat);
        if (save)
          tipat->SetNeedsSave();
        if (save || path_changed) {
            success = savePatternFile (ascii_to, prev_eva_path, save, tipat, cache_to, ascii_fr, cache_fr);

          // put the LoadFromPath back so the next segments files are copyed
          // from the correct directory.
          if (path_changed) {
            tipat->PutAioLoadFromFile(orig_load_from);
          }
        }

        if (orig_load_from)
          delete[] orig_load_from;
        orig_load_from = NULL;
        if (ascii_fr)
          delete[] ascii_fr;
        ascii_fr = NULL;
        if (cache_fr)
          delete[] cache_fr;
        cache_fr = NULL;
        if (ascii_to)
          delete[] ascii_to;
        ascii_to = NULL;
        if (cache_to)
          delete[] cache_to;
        cache_to = NULL;
        if (new_load_from_path)
          delete[] new_load_from_path;
        new_load_from_path = NULL;
      }
      tipat->ResetSaveSegment(); // reset back to original initialization value

    } // if

  return success;
} // save_pattern_files

//------------------------------------------------------------------------------
bool ObjectProcess::updateAppLib(const char *prevPath,
                                 const char *prevFile) const {
  if (!prevPath || !prevFile)
    return true;

  // this function is called after ascii files are saved and object's
  // AioPath/File info is updated. application libraries need path update.
  // if path is changed, copy source and binary files specified with
  // relative paths in the application library to the new directory
  // and load the new library file

  const char *newDfltFullFile = GetAIODefaultFullFilename();
  const char *newDfltPath = GetAIODefaultPath();
  const char *newDfltFile = GetAIODefaultFile();

  bool samePath = false;
  if (strcmp(prevPath, newDfltPath) == 0) {
    if (strcmp(prevFile, newDfltFile) == 0) // same una file
      return true;
    samePath = true;
  }

  // get all application library objects
  int maxObject = 1024;
  BaseSymbol *objects[maxObject];
  int numAppLib =
      EV_GetObjectPtrList(objects, maxObject, EV_APPL_LIB, NULL, TRUE);

  bool ret = true;

  // update load from path and copy files if necessary
  for (int idx = 0; idx < numAppLib; ++idx) {
    UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)objects[idx];
    if (!appl)
      continue;

    if (samePath) {
      // update load from file of the object contained in the top una
      if (!appl->GetExternalRef())
        appl->PutAioLoadFromFile(newDfltFullFile);
    } else if (appl->GetExternalRef())
      ret = (appl->processSaveAs(appl->GetAioPathName(), appl->GetAioFileName(),
                                 my_justSave) &&
             ret);
    else
      ret = (appl->processSaveAs(newDfltPath, newDfltFile, my_justSave) && ret);
  }

  // search if any library needs to be reloaded
  AppLibList appLibs;
  for (int idx = 0; idx < numAppLib; ++idx) {
    UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)objects[idx];
    if (appl && appl->getPrevLibName())
      appLibs.push_back(appl);
  }

  // reload libraries from the new directory
  return (
      UTL_ApplicationLibrary::reloadSaveAsLibs(appLibs, DEBUG_OBJPROC != 0) &&
      ret);
}

//------------------------------------------------------------------------------
bool ObjectProcess::updateLimitTable(const char *prevPath) const {
  if (!prevPath)
    return true;

  // this function is called after ascii files are saved and object's
  // AioPath/File info is updated. LimitTable needs to update the load from
  // file and then save the csv file to save to the right path.

  // get all limit table objects
  int maxObject = 1024;
  BaseSymbol *objects[maxObject];
  int numLimitTables =
      EV_GetObjectPtrList(objects, maxObject, EV_LIMIT_TABLE, NULL, TRUE);

  bool samePath = (strcmp(prevPath, GetAIODefaultPath()) == 0);
  const char *newDfltFullFile = GetAIODefaultFullFilename();

  // update load from file and save csv file if defined
  for (int idx = 0; idx < numLimitTables; ++idx) {
    UTL_LimitTable *limitTable = (UTL_LimitTable *)objects[idx];
    if (!limitTable)
      continue;

    if (!samePath && limitTable->GetExternalRef()) {
      char buf[1024];
      sprintf(buf, "%s/%s", limitTable->GetAioPathName(),
              limitTable->GetAioFileName());
      limitTable->PutAioLoadFromFile(buf);
    } else if (!limitTable->GetExternalRef()) {
      limitTable->PutAioLoadFromFile(newDfltFullFile);
    }

    // save csv file after path update only if the limit table is/was active
    if (limitTable->GetActiveState()) {
      limitTable->ExportCSVFile();
    }
  }

  return true;
}

class SaveOffsetIndex {
public:
  SaveOffsetIndex(boolean the_change = 0, int the_beg = -1,
                  BaseSymbol *the_object = 0, int the_end = -1)
      : my_chg(the_change), my_beg(the_beg), my_end(the_end),
        my_obj(the_object) {}
  ~SaveOffsetIndex(void) {
    my_chg = FALSE;
    my_beg = -1;
    my_end = -1;
    my_obj = NULL;
  }

  boolean SyntaxChanged(void) const { return my_chg; }
  int beg_position(void) const { return my_beg; }
  int end_position(void) const { return my_end; }
  BaseSymbol *get_object(void) const { return my_obj; }

private:
  boolean my_chg;
  int my_beg;
  int my_end;
  BaseSymbol *my_obj;

}; // struct SaveOffsetIndex

//------------------------------------------------------------------------------
void ObjectProcess::SavingWhatIsWritten(FILE *the_file, boolean the_save,
                                        int the_beg, int the_end,
                                        BaseSymbol *the_object) const {
  if ((the_file == NULL) || (the_object == NULL))
    return;
  if (the_object->GetType() == EV_TI_PATTERN)
    return;
  if ((the_object->GetNextEvaObject() == NULL) &&
      (the_object->GetPrevEvaObject() == NULL) &&
      (the_object->GetExternalRef() == NULL))
    return;

  SaveOffsetIndex soi(the_save, the_beg, the_object, the_end);

  if (fseek(the_file, the_beg, SEEK_SET) != 0)
    return;
  int fd = fileno(the_file);
  if (fd != -1)
    SavingWhatIsWritten(fd, &soi);
  fseek(the_file, the_end, SEEK_SET);
} // ObjectProcess::SavingWhatIsWritten */

//------------------------------------------------------------------------------
void ObjectProcess::SavingWhatIsWritten(int the_fd,
                                        const SaveOffsetIndex *the_pos) const {
  if ((the_pos == NULL) || !the_pos->SyntaxChanged())
    return;

  int size = 0;
  const char *source = MapPageOfMemory(the_fd, size);

  if (source)
    SavingWhatIsWritten(source, size, the_pos);

  UnMapPageOfMemory((char *)source, size);
} // ObjectProcess::SavingWhatIsWritten */

static const char *MapPageOfMemory(int the_fd, int &the_size) {
  if (the_fd == -1)
    return NULL;

  the_size = lseek(the_fd, 0, SEEK_END);
  char *source = (char *)mmap(0, the_size, PROT_READ, MAP_PRIVATE, the_fd, 0);

  if (source != MAP_FAILED)
    return source;
  return NULL;
} // MapPageOfMemory */

static void UnMapPageOfMemory(char *the_source, int the_size) {
  if (the_source)
    munmap(the_source, the_size);
  the_source = NULL;
} // UnMapPageOfMemory */

//------------------------------------------------------------------------------
void ObjectProcess::SavingWhatIsWritten(const char *the_source, int the_size,
                                        const SaveOffsetIndex *the_pos) const {
  if ((the_source == NULL) || (the_source[0] == 0))
    return;
  if ((the_pos == NULL) || !the_pos->SyntaxChanged())
    return;

  int pos = the_pos->beg_position();
  int end = the_pos->end_position();
  if ((end < 0) || (end > the_size))
    end = the_size;

  BaseSymbol *obj = the_pos->get_object();

  if (TR_DEBUG0(EXTERNAL_REF, BIT_10, 0, ""))
    ObjectProcess::get_log_stream()
        << "Size(" << the_size << "); "
        << "Pos(" << pos << "); "
        << "End(" << end << "); "
        << "Source(" << hex << reinterpret_cast<uintptr_t>(the_source) << dec
        << ")" << endl
        << "Object(" << hex << reinterpret_cast<uintptr_t>(obj) << dec << ","
        << EV_NS(obj ? obj->GetFullName() : "") << ","
        << EV_NS(obj ? ev_GetTypeStr(obj->GetType()) : "") << endl;

  string str(the_source + pos, end - pos);
  const char *val = str.c_str();
  if (TR_DEBUG0(EXTERNAL_REF, BIT_20, 0, ""))
    ObjectProcess::get_log_stream() << "<" << EV_NS(val) << ">" << endl;
  if (obj)
    obj->SetSyntaxString(val);
} // ObjectProcess::SavingWhatIsWritten */

//------------------------------------------------------------------------------
boolean ObjectProcess::updateObjectSummary(ev_type the_type,
                                           boolean the_successful_load,
                                           boolean the_do_loading,
                                           const char *the_name,
                                           const char *the_file, int the_line) {
  if (my_ObjSum == NULL)
    my_ObjSum = new PointerKeeper<EVTypeObjectSummary>;

  EVTypeObjectSummary *obj = my_ObjSum->get_pointer_address(the_type);
  if (obj == NULL) {
    obj = new EVTypeObjectSummary;
    if (obj)
      my_ObjSum->insert_pointer_address(the_type, obj);
  }

  if (obj == NULL)
    return FALSE;
  obj->my_total++;
  if (the_successful_load)
    obj->my_loads++;
  if (!the_do_loading)
    obj->my_no_load++;

  if (ObjectProcess::is_syntax_checked())
    if (the_do_loading && !the_successful_load && the_name && the_name[0]) {
      char buf[2048] = "";
      sprintf(buf, "%s (%s:%d)", the_name, (the_file ? the_file : ""),
              the_line);
      obj->my_names.add_pointer_address(strdup(buf));
    }

  return TRUE;
} // ObjectProcess::updateObjectSummary */

//------------------------------------------------------------------------------
void ObjectProcess::displayObjectSummary(int the_show_extref) {
  if ((my_ObjSum == NULL) || (my_ObjSum->get_last() < 0))
    return;

  EVSOExtRef::displayEVSOLoadingErrorMsg();

  // EV_String buf;  -doesn't have a ostream << operator so std ostreams won't
  // compile  -Brune 6/2004
  char buf[512];
  ostream &os =
      (ObjectProcess::is_syntax_checked() ? (ostream &)cout : get_log_stream());

  sprintf(buf, "  %23.23s  %6s %6s %6s %6s\n  %23.23s~ %6s %6s %6s %6s\n",
          "Type", "Total", "Loads", "NoLoad", "Error",
          "~~~~~~~~~~~~~~~~~~~~~~~~~", "~~~~~~", "~~~~~~", "~~~~~~", "~~~~~~");
  os << endl
     << "--------------------------------------------------------" << endl
     << buf;

  int total = 0;
  int loads = 0;
  int noLoad = 0;
  for (int ii = 0; ii <= my_ObjSum->get_last(); ii++) {
    EVTypeObjectSummary *obj = my_ObjSum->get_pointer_address(ii);
    if (!the_show_extref && ((ev_type)ii == EV_EXTERNAL_REF))
      obj = NULL;
    if (obj) {
      sprintf(buf, "  %23.23s: %5d  %5d  %5d  %5d\n",
              EV_NS(ev_GetTypeStr((ev_type)ii)), obj->my_total, obj->my_loads,
              obj->my_no_load,
              (obj->my_total - (obj->my_no_load + obj->my_loads)));
      os << buf;
      total += obj->my_total;
      loads += obj->my_loads;
      noLoad += obj->my_no_load;
    }
  }

  int total_errors = total - (noLoad + loads);
  sprintf(buf,
          "  %23.23s- %6s %6s %6s %6s\n"
          "  %23.23s: %5d  %5d  %5d  %5d\n",
          "-----------------------", "------", "------", "------", "------",
          "Total", total, loads, noLoad, total_errors);
  os << buf << "--------------------------------------------------------"
     << endl
     << endl;

  if ((total_errors > 0) && ObjectProcess::is_syntax_checked()) {
    os << "Object load unsuccessful:\n";
    for (int jj = 0; jj <= my_ObjSum->get_last(); jj++) {
      EVTypeObjectSummary *obj = my_ObjSum->get_pointer_address(jj);
      if (((ev_type)jj != EV_EXTERNAL_REF) && obj &&
          (obj->my_names.get_last() >= 0)) {
        sprintf(buf, "%23.23s: %s\n", EV_NS(ev_GetTypeStr((ev_type)jj)),
                obj->my_names[0]);
        os << buf;
        for (int kk = 1; kk <= obj->my_names.get_last(); kk++) {
          sprintf(buf, "%23.23s  %s\n", " ", obj->my_names[kk]);
          os << buf;
        }
        os << endl;
      }
    }
  }
} // displaySyntaxCheckResult */
