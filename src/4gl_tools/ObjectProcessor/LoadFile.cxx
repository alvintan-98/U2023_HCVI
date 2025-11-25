#include <dirent.h>
#include <errno.h>
#include <evxa/ProgramControl.hxx>
#include <boost/filesystem.hpp>

#include "4gl_tools/ObjectProcessor/BaseSymbolLoadVisitor.h"
#include "4gl_tools/ObjectProcessor/aio_base.h"
#include "UTLErrorHandler.hxx"
#include "ascii_io/AsciiIO.h"
#include "program_data/ExternalReference.h"
#include "converters/convertEvType.h"
#include <EVO_ExternalRef.hxx>
#include <EVSOExtRef.hxx>
#include <GhostExec.hxx>
#include <HPObj4Shm.hxx>
#include <PatSetup.hxx>
#include <PatternExtRef.hxx>
#include <TIPattern.hxx>
#include <UNO_TestGroup.hxx>
#include <UTL_ApplicationLibrary.h>
#include <UTL_UTest.h>
#include <memory>
#include <object_load.hxx>
#include <set>
#include "Source_Selection.hxx"
#include "test_program/utils/ExportManifest.h"
#include "test_program/utils/WatermarkFile.h"
#include "test_program/utils/EncryptContext.h"
#include <boost/filesystem.hpp>
#include "EncryptedFileFactory.h"
#include "encryption/IsEncryptedFile.h"
#include "encryption/EncryptionInterface.h"
#include "thread_exception.hxx"

namespace fs = boost::filesystem;

using namespace stgcore;
using namespace std;
class EVA_Object;
void StuffExternalRefObject(HP_ObjectNode *);
HP_ObjectList *
GetObjectListFromEvaObjects(const AsciiIO::UnisonProgramData &programDataNew);
HP_ObjectList *GetObjectListFromProgramDataObjects(
    const AsciiIO::UnisonProgramData &programData);
// void ParseAndLoadPreTranslation(BaseSymbol *, bool);
void DeleteUNAObject(const char *);
// HP_ObjectList*    LoadExternalRef(HP_ObjectList* the_list,
//                                   const char*    the_from_file,
//                                   BaseSymbol*    the_ext);

static const char *UNL = ".unl";

//------------------------------------------------------------------------------
static inline bool unlExtension(const char *filename) {
  const char *ext = (filename ? strstr(filename, UNL) : 0);
  return (ext && strlen(ext) == strlen(UNL));
}

//------------------------------------------------------------------------------
static bool unisonFileExtension(const char *filename, bool allowUNL) {
  if (ProgramControl::isUnisonFileExt(filename) ||
      allowUNL && unlExtension(filename))
    return true;

  ostringstream strm;
  strm << "Invalid Unison file name extension. Cannot load " << filename;
  tr_error_handler(EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__,
                   __LINE__, strm.str().c_str());
  return false;
}

//------------------------------------------------------------------------------
void ObjectProcess::addNewFlowNodeName(EVO_SharedFlowNode *shared,
                                       const std::string &newName) {
  if (!shared)
    return;

  int num = shared->NumFlowNodes();
  for (int idx = 0; idx < num; ++idx) {
    EVO_FlowNode *node = shared->GetFlowNode(idx);
    const char *old = node ? node->GetName() : 0;
    if (!old)
      continue;

    // change "__x" to "_x"
    // "__x" is the new rule for the flow node instance name
    std::string oldName = old;
    size_t pos = oldName.rfind("__");
    if (pos != std::string::npos) {
      oldName.erase(pos, 1);
      my_flowNodeNameMap[oldName] = newName;
    } else
      my_flowNodeNameMap[old] = newName;
  }
}

//------------------------------------------------------------------------------
const std::string &ObjectProcess::getNewFlowNodeName(const char *oldName) {
  static std::string emtpy;

  FlowNodeNameMap::iterator itr = my_flowNodeNameMap.find(oldName);
  if (itr != my_flowNodeNameMap.end())
    return itr->second;
  return emtpy;
}

//------------------------------------------------------------------------------
bool ObjectProcess::hasNewFlowNodeNames() {
  return !my_flowNodeNameMap.empty();
}

//------------------------------------------------------------------------------
static HP_ObjectList *parseUNLFiles(HP_ObjectList *objList, bool last = false) {
  if (!last && EV_CURTP->isUNLLoaded())
    return objList;

  UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath();
  if (!srchPath)
    return objList;

  extern int tr_sw_test_program;
  int numPaths = srchPath->getNumLoadedPaths();
  int idx = (last ? numPaths - 1 : 0);
  ProgramControl *progCtrl =
      (numPaths < 1 || LtxSoftwareUnitTest || tr_sw_test_program
           ? 0
           : EV_CURTP->GetProgramControlPtr());
  const char *dfltPath = EV_CURTP->GetAioDefaultPath();
  std::set<std::string> alreadyIncluded;

  for (; idx < numPaths; ++idx) { // for each search path
    const char *path = expanding_path(srchPath->getLoadedPath(idx), dfltPath);
    if (!path || *path == 0)
      continue;

    // directory processing is from DLLSearchNInstall::search()

    DIR *dir = opendir(path);
    if (!dir)
      continue;

    std::string pathStr = path;
    if (path[strlen(path) - 1] != '/')
      pathStr += "/";

    // compare each directory against a running list of canonicalized
    // directories to avoid duplication
    char buf[2048];
    char *temp_str = realpath(const_cast<char *>(pathStr.c_str()), buf);
    std::string canon_path(temp_str);

    if (alreadyIncluded.find(canon_path) == alreadyIncluded.end())
      alreadyIncluded.insert(canon_path);
    else {
      closedir(dir);
      continue;
    }

    while (1) {
      struct dirent *ent = readdir(dir);
      if (!ent && errno != EINTR)
        break;

      errno = 0;
      if (!ent)
        continue;

      const char *d_name = ent->d_name;
      if (!unlExtension(d_name)) // if not .unl
        continue;

      std::string name = pathStr + d_name;
      HP_ObjectList *list = ParseFile(name.c_str(), 0, true, true);
      HPObj4Shm *head = (HPObj4Shm *)(list ? list->GetHead() : 0);
      if (head) {
        // set the unl flag for all objects in the file
        bool err = false;
        for (BaseSymbol *obj = head->GetObjectPointer(); obj;
             obj = obj->GetNextEvaObject()) {
          obj->SetUNL(true);

          ev_type type = obj->GetType();
          if (!err && type != EV_ALIAS_MAP && type != EV_FORMAT_SET) {
            err = true;
            ostringstream strm;
            strm << "Invalid object(s) in " << name << ". "
                 << "Only AliasMap and FormatSet are supported in the Theme "
                    "Library.";
            tr_error_handler(EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, strm.str().c_str());
          }
        }

        // skip the file if there's any invalid object
        if (!err) {
          // output to data viewer
          std::ostringstream strm;
          strm << "UNL from SearchPath: " << name << std::endl;
          if (progCtrl)
            progCtrl->writeln(STDERR, strm.str().c_str());

          srchPath->addFoundUNL(name.c_str());

          if (objList) {
            objList->append(list); // append to objList
            delete list;
          } else
            objList = list;
        }
      }
    }
    closedir(dir);
  }

  EV_CURTP->setUNLLoaded();
  return objList;
}

//------------------------------------------------------------------------------
HP_ObjectList *ParseFile(const char *filename, const BaseSymbol *the_extref,
                         boolean the_make_object, bool allowUNL) {
  if (!unisonFileExtension(filename, allowUNL))
    return 0;

  ObjectProcess *op = ObjectProcess::instance();
  if (op == NULL)
    return NULL;

  // need to keep a copy of the current filename so that it can be restored.
  string old_name = op->get_fullname();
  const BaseSymbol *o_extref = op->get_extref();

  op->set_filename(filename, the_extref);
  HP_ObjectList *list = op->ParseFile(the_make_object, TRUE, allowUNL);
  op->set_filename(old_name.c_str(), o_extref);

  return list;
}

boolean ObjectProcess::LoadEnvisionFile(void) 
{
    const char *fullname = get_fullname();
    if (fullname)
    {
      try
      {
        if (stgcore::Encryption::IsEncryptedFile(fullname))
        {
          string manifestPath = TestProgram::UnaToManifest(fullname);
          if (manifestPath.empty() || !fs::exists(fs::path(manifestPath)))
          {
              ostringstream err;
              err << "Manifest file '" << manifestPath << "' could not be found. It is required to decrypt the program.";
              throw std::runtime_error(err.str());
          }

          TestProgram::SetEncryptContext({.toBase64     = &Encryption::ToBase64,
                                          .fromBase64   = &Encryption::FromBase64});

          TestProgram::ExportManifest manifest = TestProgram::ReadExportManifest(fullname);
          stgcore::Encryption::Import(manifest.programKey);
          if (stgcore::Encryption::IsProtectedProgram())
              EV_CURTP->SetProtectedProgram();

          // NOTE: WatermarkID is encrypted with the program key. It's decryption must wait
          // until after the program key is retrieved and set as the context.
          
          std::string unaDir(boost::filesystem::path(fullname).parent_path().c_str());
          TestProgram::WatermarkFile waterFile(unaDir.c_str());
          if (!waterFile.WatermarkIdMatches(manifest.watermarkId))
              throw std::runtime_error("The manifest data and/or the Watermark.txt file has been altered since export. Cannot load program.");          
          EV_CURTP->SetWatermarkFile(waterFile.GetFullpath().c_str());
        }
      }
      catch (std::exception& e)
      {
          ostringstream strm;
          strm << "Program load error: " << e.what();
          UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, strm.str().c_str());
          throw LTXC::Exception::ResetExecution(); // to abort loading
      }
    }
    HP_ObjectList *objects = ParseFile(TRUE, FALSE);
    return  processObjects(objects);
}

//------------------------------------------------------------------------------
HP_ObjectList *ObjectProcess::ParseFile(boolean the_make_object,
                                        boolean the_ext_ref,
                                        bool allowUNL) const {
  assert(the_make_object); // when is this ever false?
  HP_ObjectList *objectList = NULL;
  HP_ObjectList *objectListNew = NULL;
  const char *fullname = get_fullname();

  if (!unisonFileExtension(fullname, allowUNL) ||
      is_duplicate_file(fullname, my_extref))
    return NULL;

  const char *filename = PreProcessIfNecessary();

  if (filename) {
    try {
      AsciiIO::UnisonProgramData programDataNew = AsciiIO::ParseUnisonSyntax(filename, make_shared<EncryptedFileFactory>());

      objectList = GetObjectListFromEvaObjects(programDataNew);

      std::string errorSum;
      for (auto&& error : programDataNew.errors)
        errorSum += (!errorSum.empty() ? "\n" : "") + string("Error: ") + error.location + (error.location.empty() ? "" : "- ") + error.message;

    if (!errorSum.empty())
    {
    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR,
        "AIO_ERRORS", 0, 0, 0, "Parse Object Definition",
        errorSum.c_str(), programDataNew.errors.size());
    }

    } catch (std::exception &e) {
      my_parse_status = false;
      tr_error_handler(EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__,
                       __LINE__, e.what());
    }
  }

  // TODO: Iterate over the EVA object list and create a list of
  // BaseSymbol paired with the EVA Object

  // That can then be passed onto the load.

  // Scan through the loop and search for invalid objects
  // TODO: Move later
  if (objectList) {
    HP_ObjectNode *next = objectList->GetHead();
    while (next) {
      BaseSymbol *obj = ((HPObj4Shm *)next)->GetObjectPointer();
      if (get_obj_load() && // overlay
          obj && obj->IsRequestOverlay() && !obj->IsToOverlay()) {
        // if user doesn't want to overlay then delete the node not to process
        // it
        HP_ObjectNode *node = next;
        next = objectList->take_out(node);
        delete node;
      } else
        next = next->GetNext();
    }
  }
  if (strcmp(filename, get_fullname()))
    removing_a_file(filename);

  return objectList;
}

//------------------------------------------------------------------------------
boolean ObjectProcess::is_duplicate_file(const char *the_fullname,
                                         const BaseSymbol *the_extref) {
  if (my_files == NULL)
    return FALSE;
  if (the_fullname == NULL)
    return FALSE;

  int pos = my_files->FindName(the_fullname);
  if (pos < 0) {
    pos = my_files->AddName(the_fullname);
    if (my_ExtRefs)
      my_ExtRefs->insert_pointer_address(pos, (BaseSymbol *)the_extref);
    return FALSE;
  }

  int line_1 = -1;
  int line_2 = -1;
  const char *file_1 = "";
  const char *file_2 = "";

  if (my_ExtRefs) // the already parse
  {
    BaseSymbol *extref = (BaseSymbol *)my_ExtRefs->get_pointer_address(pos);
    if (extref) {
      line_1 = extref->GetEvaLineNumber();
      file_1 = EV_NS(extref->GetAioLoadFromFile());
    }
  }

  if (the_extref) // want to parse this one, but can't because duplicate
  {
    line_2 = the_extref->GetEvaLineNumber();
    file_2 = EV_NS(the_extref->GetAioLoadFromFile());
  }

  tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "EXTREF_CIRCULATION", 0,
                   __FILE__, __LINE__, the_fullname, line_1, file_1, line_2,
                   file_2);
  return TRUE;
} // ObjectProcess::check_duplicate_file */

//==============================================================================
BaseSymbol *ObjectProcess::SetObjectInEva(HP_ObjectList *the_list) {
  if (the_list == NULL)
    return NULL;
  BaseSymbol *extref = NULL;
  if (get_obj_load()) // overlaying...
  {
    int index = -1;
    EVO_ExternalRef *ext =
        EVO_ExternalRef::search_extref(get_fullname(), index);
    if (ext == NULL) // doesn't exist already
    {
      if (makeExtRef) // user want an external ref?
      {
        BaseSymbol *CreateExternalRef(HP_ObjectList * the_list,
                                      const char *the_filename);
        extref = CreateExternalRef(the_list, get_fullname());
      } else // nope, put it in the eva naked
      {
        // check to see if we already have this file as an external ref
        HP_ObjectNode *node = the_list->GetHead();
        if (node != NULL) {
          BaseSymbol *obj = ((HPObj4Shm *)node)->GetObjectPointer();
          if (obj != NULL)
            EV_CURTP->AppendObjectInEva(obj);
        }
      }
    } else // already exists, so must continue as external ref.
    {
      BaseSymbol *CreateExternalRef(HP_ObjectList * the_list,
                                    const char *the_filename);
      extref = CreateExternalRef(the_list, get_fullname());
      if (!makeExtRef) // if user requested a non-ext_ref then complain
        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "EXTREF_ALREADY_EXISTS",
                         0, __FILE__, __LINE__, EV_NS(get_fullname()));
    }
  } else {
    EV_CURTP->SetEvaVersionString(the_list->GetFirstLine().c_str());
    set_revision_number(the_list->GetRevision());
    HP_ObjectNode *topObjectNode = the_list->GetHead();
    if (topObjectNode) {
      BaseSymbol *topObject = ((HPObj4Shm *)topObjectNode)->GetObjectPointer();
      if (topObject)
        EV_CURTP->SetFirstObjectInEva(*topObject);
    }
  }
  return extref;
} // ObjectProcess::SetObjectInEva */

//------------------------------------------------------------------------------
boolean ObjectProcess::processObjects(HP_ObjectList *ObjectStorage) {
  if (my_job == LOAD_LAST_SEARCHPATH)
    ObjectStorage =
        parseUNLFiles(0, true); // parse .unl files in the last search path
  else if (my_job == LOAD_SEARCHPATHS) {
    // TODO: Defunct? There are no longer evso external references
    // EVSOExtRef::LoadDefaultUnso();    // load default unso files in search
    // paths
    ObjectStorage = parseUNLFiles(0); // parse .unl files in search paths
  } else {
    BaseSymbol *extref = SetObjectInEva(ObjectStorage);

    my_list = ObjectStorage;

    // TestProg partial load, this loads the AdapterBoard and sets up search
    // paths
    PreloadObjects(EV_TEST_PROG);

    EV_CURTP->updateLoadedPaths();

    // load default unso files in search paths to be used for dependsOn in appl
    // lib
    // TODO: Defunct? There are no longer evso external references
    // EVSOExtRef::LoadDefaultUnso();

    // parse .unl files in search paths
    if (ObjectStorage)
      ObjectStorage = parseUNLFiles(ObjectStorage);
  }

  my_list = NULL;

  boolean status = true;

  if (!isLibraryLoadingOnly()) {
    my_list = ObjectStorage;
    RemakeObject(); // Need to recheck which object is not created during
                    // handparse
    LoadObjects(EV_PATTERN_GROUP, TRUE);

    if (my_list)
      my_total_objects = my_list->total_objects();

    ev_type ObjectLoadOrder[] = {EV_PIN_TYPE, EV_LOADBOARD, EV_PIN_GROUP,
                                 EV_END_VALUES};

    status = LoadObjects(ObjectLoadOrder) && status;
    EV_CURTP->setObjectAccessInitDone(true);

    if (my_job != LOAD_LAST_SEARCHPATH && my_job != LOAD_SEARCHPATHS) {
      LoadObjects(EV_APPL_LIB);
      set_load_progression(-1, "Checking any application libraries...");
      UTL_ApplicationLibrary::unloadAllLibraries();
      UTL_ApplicationLibrary::loadLibraries(my_load);
      EVSOExtRef::LoadAllEVSO();
    }

    status = LoadObjectInList() && status;
    my_current_node = NULL; // All has been loaded
    my_list = NULL;
  }

  if (ObjectStorage) {
    ObjectStorage->destroy();
    delete ObjectStorage;
  }
  return status;
}

//------------------------------------------------------------------------------
boolean ObjectProcess::LoadObjectInList(void) {
  if (my_list == NULL)
    return TRUE;

  ev_type ObjectLoadOrder[] = {EV_TEST_OPTIONS, EV_PARAM, EV_SPEC,
                               EV_END_VALUES};

  boolean success = LoadObjects(ObjectLoadOrder);

  // Do partial load for EV_TEST_PROG -- just load the adapterboard
  // LoadObjects(EV_TEST_PROG, FALSE, TRUE);
  IntermediateRetryExpressions();

  ev_type Stage2LoadOrder[] = {EV_UWAVEFORM_TABLE, EV_LIMIT_TABLE,
                               EV_FORMAT_SET, EV_END_VALUES};

  success &= LoadObjects(Stage2LoadOrder);

  // load subflows & top level testgroups and translate utest ascii in them
  //   loadTestGroups();

  // load flows which can have flow nodes
  LoadObjects(EV_NEW_FLOW);

  // to convert to new flow node syntax for test group
  // rename or create flow nodes using named utest/ctest and load utests
//   processTestFlowNodeRename();

  // turn off pattern_group transaction count dirty bit updates
  EV_CURTP->Stage2()->DisablePGTransCountUpdate();

  // post load inherited WFTable objects LTXun24571
  success = PostLoadingInitialObj() && success;
  // Now get load everything else except in this table
  ev_type PostLoadObject[] = {EV_TEST_PROG, EV_TI_PATTERN, EV_PATTERN_DEBUG, EV_END_VALUES};

  success = LoadObjects(PostLoadObject, 0) && success;


  // check and bind the patterns in the pattern map that do not contains
  // expressions FALSE -> not the final bind call, do not recheck the errors the
  // next time
  //          CheckAndBindPatterns is called, do not try and bind entries with
  //          expressions
  EVO_PatSetup::PatSetupPostLoadConfigureInherited();
  EVO_PatSetup::CheckAndBindPatterns(FALSE);

  // don't update the pattern group dirty bits for the gwids while
  // compiling the patterns.
  EV_CURTP->Stage2()->DisablePGDirtyUpdate();

  success = LoadObjects(NULL) && success;

  EVO_PatSetup::PostLoadConfiguration(); // post-load setup of inherited
                                         // patterns and bursts

  // turn pattern_group transaction count dirty bit updates back on
  EV_CURTP->Stage2()->EnablePGTransCountUpdate();

  // turn pattern_group dirty bit updates back on
  EV_CURTP->Stage2()->EnablePGDirtyUpdate();

  success = (PostLoading() && success);
  return success;
} // ObjectProcess::LoadObjectInList */

void LoadProgramDataObjectToBaseSymbol (const std::shared_ptr<ProgramData::BaseObject>& programDataObject, BaseSymbol*& baseSymbol, bool preloadFlag)
{
    try
    {
        if (programDataObject && baseSymbol)
        {
            // Deal with overlay if requested
            boolean              request = FALSE;
            boolean              overlay = FALSE;
            InternalObjectValue* iov = ObjectProcess::RequestOverlay(baseSymbol, request, overlay);
            if (request && overlay)
            {
                ev_type type = EV_NOTHING;
                if (programDataObject->unisonType)
                    type = ProgramData::convertToEvType(*programDataObject->unisonType);

                if (type != EV_NOTHING)
                {
                    const char* name = programDataObject->name ? programDataObject->name->c_str() : nullptr;
                    // delete the old object
                    baseSymbol->Destruct(TRUE);
                    // make a new object
                    baseSymbol = ObjectProcess::MakingObject(name, 1, type);
                    // copy internal data that was read in from the old object
                    // into the new object
                    if (iov)
                        iov->set_internal_value(baseSymbol);
                }
            }
            delete iov;
            baseSymbol->ResetOverlay();

            // Now load the program data object to the BaseSymbol object
            ObjectProcessor::BaseSymbolLoadVisitor visitor(baseSymbol, preloadFlag);
            programDataObject->accept(visitor);

            static uint32_t totalLoaded = 0;
            ev_type type = baseSymbol->GetType();
            EV_RefString name = baseSymbol->GetName();
            if (type == EV_TEST_PROG)
            {
                name = EV_CURTP->GetProgName();
            }
            totalLoaded++;
            notify_load_progression(name, type, totalLoaded,
                ObjectProcess::get_total_objects());
        }
    }
    catch (std::exception& e)
    {
        UTL_ReportError(UTL_ERR_INTERNAL,
                        (string("Exception in LoadVisitor for ") + EV_NS(baseSymbol ? baseSymbol->GetName() : nullptr) + ": " + e.what())
                            .c_str(),
                        nullptr, __FILE__, __LINE__);
    }
}

//------------------------------------------------------------------------------
// TODO: What is the difference between this function and the next one?
boolean ObjectProcess::LoadObjects(const ev_type *the_types, int the_request) {
  // No more items to be loaded
  if (my_list == NULL)
    return TRUE;
  if (the_types == NULL)
    return LoadObjects();

  boolean success = TRUE;
  if (the_request) {
    for (int ii = 0; the_types[ii] != EV_END_VALUES; ii++)
      success = (boolean)(LoadObjects(the_types[ii]) && success);
    return success;
  } // if request

  HP_ObjectNode *node = my_list->GetHead();
  while (node) {
    BaseSymbol *object = ((HPObj4Shm *)node)->GetObjectPointer();

    if (object && !object->IsLoaded() &&
        !within(object->GetType(), the_types)) {
        LoadProgramDataObjectToBaseSymbol (node->GetProgramDataObject(), object, false);
    }
    object =
        ((HPObj4Shm *)node)->GetObjectPointer(); // May be change in the object
    if (object && object->IsLoaded()) {
      HP_ObjectNode *loaded = node;
      node = my_list->take_out(loaded);
      if (my_load)
        my_load->AddToTail(loaded);
      my_current_node = NULL;
    } else
      node = node->GetNext();
  } // while

  return success;
} // ObjectProcess::LoadObjects */

void ObjectProcess::PreloadObjects(ev_type the_type) {
  if (my_list == NULL)
    return;

  boolean stat = TRUE;
  HP_ObjectNode *next = my_list->GetHead();
  while (next) {
    BaseSymbol *object = ((HPObj4Shm *)next)->GetObjectPointer();

    if (object && object->GetType() == the_type && object->IsLoaded() == FALSE) {
        LoadProgramDataObjectToBaseSymbol (next->GetProgramDataObject(), object, true);
    }
    next = next->GetNext();
  }
}

//------------------------------------------------------------------------------
// To load the object in the list according to the type given if requested
// RECEIVE: the_type    - the type to be looking for
//          the_parse   - integer indicating to parse only
//          the_partial - request partially load

boolean ObjectProcess::LoadObjects(ev_type the_type, boolean the_parse,
                                   boolean the_partial) {
  if (my_list == NULL)
    return TRUE;

  boolean stat = TRUE;
  HP_ObjectNode *next = my_list->GetHead();
  while (next) {
    BaseSymbol *object = ((HPObj4Shm *)next)->GetObjectPointer();

    // First try the new loader
    if (object && (the_type == EV_NOTHING || the_type == object->GetType()) && object->IsLoaded() == FALSE) {
        LoadProgramDataObjectToBaseSymbol (next->GetProgramDataObject(), object, false);
    }

    object =
        ((HPObj4Shm *)next)->GetObjectPointer(); // May be change in the object

    if (object && object->IsLoaded()) {
      HP_ObjectNode *loaded = next;
      next = my_list->take_out(loaded);
      if (my_load)
        my_load->AddToTail(loaded);
      my_current_node = NULL;
    } else
      next = next->GetNext();
  }

  return stat;
} // ObjectProcess::LoadObjects */

//------------------------------------------------------------------------------
BaseSymbol *ObjectProcess::Lookup4Duplicate(const char *the_name,
                                            ev_type the_type, int the_line,
                                            int &the_overlay,
                                            const char *the_filename) {
  BaseSymbol *found = TR_FindSymbol(the_name);
  const char *file =
      ((the_filename && the_filename) ? the_filename : get_filename());
  ev_type ftype = (found ? found->GetType() : EV_NOTHING);
  ;

  TR_DEBUG6(EXTERNAL_REF, BIT_7, 0,
            "Lookup4Dup( %s, %s, %d, %s ) vs ( %x, %s )", EV_NS(the_name),
            EV_NS(ev_GetAsciiTypeStr(the_type)), the_line, EV_NS(file), found,
            EV_NS(ev_GetAsciiTypeStr(ftype)));

  the_overlay = 1;
  if (found == NULL)
    return NULL;
  found->ResetOverlay();

  the_overlay = 0; // Not an overlay
  if (ftype == EV_NULL_SYMBOL)
    ftype = ((EVO_NullSymbol *)found)->GetOldType();

  if ((ftype != EV_NOTHING) && (ftype != the_type)) {
    if (tr_error_handler(
            ERR_YES_NO, EV_OBJLOAD, TR, "AIO_OBJECT_TYPE_MISMATCH", 0, __FILE__,
            __LINE__, the_name, EV_NS(ev_GetAsciiTypeStr(found->GetType())),
            found->GetEvaLineNumber(), EV_NS(found->GetAioLoadFromFilename()),
            EV_NS(ev_GetAsciiTypeStr(the_type)), the_line, EV_NS(file)))
      return found; // continue loading

    tr_sp->load_mode_flag = EVx_LOAD_ABORT;
    tr_error_handler(ERR_SILENT_FATAL, EV_OBJLOAD, ERR_TR,
                     "AIO_USE_CORRUPTED_FILES", 0, __FILE__, __LINE__);
  } // not of same type

  if ((ftype != EV_NOTHING) &&
      (found->IsLoaded() == FALSE)) // not yet loaded, means duplicate syntax
  {
    if (my_ignoreDupeError == false) {
      tr_error_handler(
          ERR_CONTINUE, EV_OBJLOAD, TR, "AIO_OBJECT_DUPLICATE_NAMES", 0,
          __FILE__, __LINE__, EV_NS(the_name), found->GetEvaLineNumber(),
          EV_NS(found->GetAioLoadFromFilename()), the_line, EV_NS(file));
      return found;
    }
  }

  // Here, object is loaded, either from previous load, or user creates it
  the_overlay = 1;
  found->SetRequestOverlay();

  if (ftype == EV_NOTHING)
    ((EVO_NullSymbol *)found)->SetOldType(the_type);
  if (NotAllowToOverlay(found))
    return found;
  if ((my_ignoreDupeError == true) ||
      (EV_CURTP->GetSymbolTable().GetSymbolOverlay()) ||
      tr_error_handler(ERR_YES_NO, EV_OBJLOAD, TR, "AIO_OBJ_OVERLAY", 0,
                       __FILE__, __LINE__, EV_NS(the_name),
                       EV_NS(ev_GetAsciiTypeStr(the_type)))) {
    // remove from the object list only if user wants to overlay
    // it's to keep the current position of the object if user doesn't want to
    // overlay
    found = EVO_ExternalRef::removing_object(found);
    found->SetToOverlay();

    if (!unlExtension(file))
      found->SetUNL(false); // clear unl flag
  }

  return found;
} // ObjectProcess::Lookup4Duplicate */

//------------------------------------------------------------------------------
void ObjectProcess::setCurNodeObjectPointer(BaseSymbol *obj) {
  if (my_current_node)
    ((HPObj4Shm *)my_current_node)->SetObjectPointer(obj);
}

//------------------------------------------------------------------------------
HP_ObjectNode *ObjectProcess::search_node(BaseSymbol *the_object) {
  if (my_list == NULL)
    return NULL;
  for (HP_ObjectNode *obj = my_list->GetHead(); obj; obj = obj->GetNext()) {
    BaseSymbol *sym = ((HPObj4Shm *)obj)->GetObjectPointer();
    if (sym == the_object)
      return obj;
  }
  return NULL;
} // ObjectProcess::search_node */

//------------------------------------------------------------------------------
int ObjectProcess::within(ev_type the_type, const ev_type *the_list) const {
  if (the_list == NULL)
    return 0;
  for (int ii = 0; the_list[ii] != EV_END_VALUES; ii++)
    if (the_type == the_list[ii])
      return 1;
  return 0;
} // ObjectProcess::within */

//------------------------------------------------------------------------------
// RETURNS: iov object so after create a new one, the object can be set back.
// RECEIVE: the_object  - the object to be check if request an overlay.
//          the_overlay - TRUE means requesting, FALSE means no overlay
InternalObjectValue *ObjectProcess::RequestOverlay(BaseSymbol *the_object,
                                                   boolean &the_request,
                                                   boolean &the_overlay) {
  the_request = the_object->IsRequestOverlay();
  the_overlay = the_object->IsToOverlay();
  if (the_request && the_overlay)
    return (new InternalObjectValue(the_object,
                                    my_process->search_node(the_object),
                                    the_object->GetExternalRef()));

  return NULL;
} // ObjectProcess::RequestOverlay */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
InternalObjectValue::InternalObjectValue(void)
    : my_name(NULL), my_ev_type(EV_NOTHING), my_comment(NULL), my_syntax(NULL),
      my_line(0), my_saved(FALSE), my_prev(NULL), my_next(NULL),
      my_extref(NULL), my_extref_pos(-1), my_node(NULL), my_wn_list(NULL),
      my_total_wn_list(0), my_wn_port_list(NULL), my_total_wn_port_list(0),
      my_socket(NULL), my_total_socket(0) {
} // InternalObjectValue::InternalObjectValue */

//------------------------------------------------------------------------------
InternalObjectValue::InternalObjectValue(BaseSymbol *the_object,
                                         HP_ObjectNode *the_node,
                                         BaseSymbol *the_extref)
    : my_name(NULL), my_ev_type(EV_NOTHING), my_comment(NULL), my_syntax(NULL),
      my_loadfrom(NULL), my_line(0), my_saved(FALSE), my_prev(NULL),
      my_next(NULL), my_extref(NULL), my_extref_pos(-1), my_node(the_node),
      my_wn_list(NULL), my_total_wn_list(0), my_wn_port_list(NULL),
      my_total_wn_port_list(0), my_socket(NULL), my_total_socket(0) {
  if (the_object) {
    const char *str = the_object->GetName();
    if (str)
      my_name = strdup(str);
    my_ev_type = the_object->GetType();
    str = the_object->GetSyntaxComment();
    if (str)
      my_comment = strdup(str);
    str = the_object->GetSyntaxString();
    if (str)
      my_syntax = strdup(str);
    str = the_object->GetAioLoadFromFile();
    if (str)
      my_loadfrom = strdup(str);
    my_line = the_object->GetEvaLineNumber();
    my_saved = (boolean)the_object->Status_NeedSave();
    my_prev = the_object->GetPrevEvaObject();
    my_next = the_object->GetNextEvaObject();
    my_extref = the_object->GetExternalRef();

    if ((my_extref == NULL) && the_extref)
      my_extref = the_extref;
    const char *file = the_object->GetAioFileName();
    if (file && file[0] && my_extref)
      my_extref_pos = ((EVO_ExternalRef *)my_extref)->find_source_file(file);

    if (the_object->WN.total_WN_list()) {
      my_total_wn_list = the_object->WN.total_WN_list();
      my_wn_list = new signed int[my_total_wn_list];
      memset(my_wn_list, 0, sizeof(signed int) * my_total_wn_list);
      for (int ii = 0; ii < my_total_wn_list; ii++)
        my_wn_list[ii] = the_object->WN.get_WN_list(ii);
    }

    if (the_object->WN.total_WN_port_list()) {
      my_total_wn_port_list = the_object->WN.total_WN_port_list();
      my_wn_port_list = new WN_port_list_type[my_total_wn_port_list];
      for (int ii = 0; ii < my_total_wn_port_list; ii++)
        my_wn_port_list[ii] = the_object->WN.get_WN_port_list(ii);
    }

    if (the_object->WN.total_sockets()) {
      my_total_socket = the_object->WN.total_sockets();
      my_socket = new unsigned[my_total_socket];
      memset(my_socket, 0, sizeof(unsigned) * my_total_socket);
      for (int ii = 0; ii < my_total_socket; ii++)
        my_socket[ii] = the_object->WN.get_socket(ii);
    }

  } // if the_object

  if (my_node)
    ((HPObj4Shm *)my_node)->SetObjectPointer(NULL);

  if (TR_DEBUG0(EXTERNAL_REF, BIT_6, 0, ""))
    cerr << this;
} // InternalObjectValue::InternalObjectValue */

//------------------------------------------------------------------------------
InternalObjectValue::~InternalObjectValue(void) {
  if (my_name)
    free(my_name);
  if (my_comment)
    free(my_comment);
  if (my_syntax)
    free(my_syntax);
  if (my_loadfrom)
    free(my_loadfrom);

  if (my_wn_list)
    delete[] my_wn_list;
  if (my_wn_port_list)
    delete[] my_wn_port_list;
  if (my_socket)
    delete[] my_socket;

  my_name = NULL;
  my_ev_type = EV_NOTHING;
  my_comment = NULL;
  my_syntax = NULL;
  my_loadfrom = NULL;
  my_line = 0;
  my_saved = FALSE;
  my_prev = NULL;
  my_next = NULL;
  my_extref = NULL;
  my_extref_pos = -1;
  my_node = NULL;

  my_wn_list = NULL;
  my_total_wn_list = 0;
  my_wn_port_list = NULL;
  my_total_wn_port_list = 0;
  my_socket = NULL;
  my_total_socket = 0;
} // InternalObjectValue::~InternalObjectValue */

//------------------------------------------------------------------------------
void InternalObjectValue::set_internal_value(BaseSymbol *the_object) const {
  ev_type type = (the_object ? the_object->GetType() : EV_NOTHING);
  if (the_object &&
      (!((EV_BEGIN_TYPES < get_type()) && (get_type() < EV_END_TYPES)) ||
       !((EV_BEGIN_TYPES < type) && (type < EV_END_TYPES)) ||
       (get_type() == EV_NULL_SYMBOL) || (type == EV_NULL_SYMBOL) ||
       (get_type() == type))) {
    the_object->SetSyntaxInfo(get_comment(), get_comment_length(), get_syntax(),
                              get_syntax_length(), get_line());
    the_object->PutAioLoadFromFile(get_loadfrom());

    the_object->SetPrevEvaObject(my_prev);
    the_object->SetNextEvaObject(my_next);
    the_object->SetExternalRef(my_extref, get_extref_pos());

    if (get_saved())
      the_object->SetNeedsSave();

    if (my_next)
      my_next->SetPrevEvaObject(the_object);
    if (my_prev)
      my_prev->SetNextEvaObject(the_object);
    else if (my_extref) {
      if (get_extref_pos() >= 0)
        ((EVO_ExternalRef *)my_extref)
            ->set_first_object(get_extref_pos(), the_object);
    } else if (my_next == NULL)
      EV_CURTP->AppendObjectInEva(the_object);
    else
      EV_CURTP->SetFirstObjectInEva(*the_object);

    for (int ii = 0; ii < my_total_wn_list; ii++)
      if (my_wn_list[ii])
        the_object->Register(my_wn_list[ii]);

    for (int jj = 0; jj < my_total_wn_port_list; jj++)
      if (my_wn_port_list[jj].wn_id)
        the_object->Register(my_wn_port_list[jj].wn_id,
                             my_wn_port_list[jj].port);

    for (int ss = 0; ss < my_total_socket; ss++)
      if (my_socket[ss] >= 0)
        the_object->RegisterSocket(my_socket[ss]);
  }

  if (my_node)
    ((HPObj4Shm *)my_node)->SetObjectPointer(the_object);
} // InternalObjectValue::set_internal_value */

//------------------------------------------------------------------------------
const char *InternalObjectValue::get_type_str(void) const {
  const char *type = ev_GetAsciiTypeStr(my_ev_type);
  return (type ? type : "");
} // InternalObjectValue::get_type_str */

//------------------------------------------------------------------------------
int InternalObjectValue::get_comment_length(void) const {
  return (my_comment ? (strlen(my_comment) + 1) : 0);
} // InternalObjectValue::get_comment_length */

//------------------------------------------------------------------------------
int InternalObjectValue::get_syntax_length(void) const {
  return (my_syntax ? (strlen(my_syntax) + 1) : 0);
} // InternalObjectValue::get_syntax_length */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream &operator<<(ostream &os, const InternalObjectValue &the_object) {
  os << "Name   : " << the_object.get_name() << endl
     << "Type   : " << the_object.get_type_str() << endl
     << "Syntax : " << the_object.get_syntax() << endl
     << "Comment: " << the_object.get_comment() << endl
     << "LoadFr : " << the_object.get_loadfrom() << endl
     << "Line   : " << the_object.get_line() << endl
     << "Saved  : " << the_object.get_saved_str() << endl
     << "PrevObj: " << hex << reinterpret_cast<intptr_t>(the_object.get_prev())
     << dec << endl
     << "NextObj: " << hex << reinterpret_cast<intptr_t>(the_object.get_next())
     << dec << endl
     << "ExtRef : " << hex
     << reinterpret_cast<intptr_t>(the_object.get_extref()) << dec << endl
     << "Ext Pos: " << the_object.get_extref_pos() << endl
     << "Node   : " << hex << reinterpret_cast<intptr_t>(the_object.get_node())
     << dec << endl;
  return os;
} // overloaded operator<< for class InternalObjectValue */

//------------------------------------------------------------------------------
ostream &operator<<(ostream &os, const InternalObjectValue *the_object) {
  if (the_object == NULL)
    return os;
  return (operator<<(os, *the_object));
} // overloaded operator<< for class InternalObjectValue */

BaseSymbol *MakeObject(HP_ObjectNode *node);
class EVA_ExternalReference;
std::vector<std::string> GetResolvedFiles(EVA_Object *extref,
                                          const std::string &parentFile);

// Search input list for external reference objects and add their children to
// the returned list This is a bit more complex than necessary because I'm
// trying to generate objects in the same order as legacy code.
// TODO: Simplify when the ascci port is done
vector<shared_ptr<ProgramData::BaseObject>>
expandObjectList(vector<shared_ptr<ProgramData::BaseObject>> inputList) {
  vector<shared_ptr<ProgramData::BaseObject>> rval;
  vector<shared_ptr<ProgramData::BaseObject>> newList(inputList);
  vector<shared_ptr<ProgramData::BaseObject>> addList;
  while (!newList.empty()) {
    for (const shared_ptr<ProgramData::BaseObject> &object : newList) {
      if (object && object->unisonType &&
          (*object->unisonType == ProgramData::UnisonType::ExternalReference)) {
        shared_ptr<ProgramData::ExternalReference> extref =
            dynamic_pointer_cast<ProgramData::ExternalReference>(object);
        const vector<shared_ptr<ProgramData::BaseObject>> &extrefChildObjects =
            extref->childObjects;
        addList.insert(addList.end(), extrefChildObjects.begin(),
                       extrefChildObjects.end());
      }
    }
    rval.insert(rval.end(), newList.begin(), newList.end());
    newList = addList;
    addList.clear();
  }
  return rval;
}

HP_ObjectList *
GetObjectListFromEvaObjects(const AsciiIO::UnisonProgramData &programData) {
  std::map<std::string, BaseSymbol *> externalReferencePathToObject;
  HP_ObjectList *objectList = new HP_ObjectList();
  std::string previousFile;
  HP_ObjectNode *previousNode = nullptr;

  vector<shared_ptr<ProgramData::BaseObject>> programDataObjectList =
      expandObjectList(programData.objects);
  objectList->SetFirstLine(programData.firstLine);
  objectList->SetRevision(programData.revision);

  for (auto programDataObject : programDataObjectList) {
    HP_ObjectNode *node = (HP_ObjectNode *)new HPObj4Shm();
    std::string name(programDataObject->name.value_or(""));
    ev_type type(ProgramData::convertToEvType(*programDataObject->unisonType));

    node->SetProgramDataObject(programDataObject);
    node->StoreNames(name);
    node->StoreType("", -1, type);
    std::string sourceFile(programDataObject->sourceFile.value_or(""));
    node->StoreFilename(sourceFile.c_str());

    // if we changed files, break the chain
    if (sourceFile != previousFile)
      previousNode = nullptr;
    node->SetPrevious(previousNode);

    previousFile = sourceFile;
    previousNode = node;
    node->StoreComment("");
    BaseSymbol *obj = MakeObject(node);

    // Register the BaseSymbol as being associated with this program data object
    ObjectProcessor::AsciiIOObjectRegistry::instance().registerObject(
        programDataObject, obj);

    if(obj)
    {
        obj->SetParsed();
        if (programDataObject->errorCode)
          obj->SetParsedWithErrors();
    }
    objectList->AddToTail(node);
  }

  previousFile.clear();
  return objectList;
}
