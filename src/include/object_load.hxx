//////////////////////////////////////////////////////////////////////////////// 
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      object_load.hxx
// Created:     Aug 02, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/02/00  rst  Initial implementation by rajanee
//              05/13/04  rst  GCC compiler problem with ostream and FILE*
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/object_load/SaveFile.cxx
// Source: /vobs/src/4gl/object_load/LoadFile.cxx
// Source: /vobs/src/4gl/object_load/ImportExport.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(OBJECT_LOAD_HXX)
#define OBJECT_LOAD_HXX


// IMPORT -- STANDARD LIBRARIES ************************************************
#include <vector>
#include <string>
#include <map>
#include <mtplib/ev_iostream.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "mtplib/ev_type.h"
#include "mtplib/mtp_boolean.h"
#include <ptrKprTypeDefs.hxx>
#include "include/EV_String.hxx"
#include <TMBaseMid.hxx>
#include <memory>
namespace stgcore { namespace ProgramData { class BaseObject; } }

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class HP_ObjectNode;
class HP_ObjectList;
class HP_ErrorObject;
class BaseSymbol;
class VNamePool;
class InternalObjectValue;
class SaveOffsetIndex;
class GenerateStateNotification;

namespace stgcore { inline namespace Encryption { class EncryptedStream; }}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class ObjectProcess
{
   public:
      static const char*  SyntaxVersion;
      static const char*  SyntaxRevision;
      static const char*  EVA_HEADER;
      static const char*  EVO_HEADER;
      static const char*  EVA_SUFFIX;
      static const char*  EVO_SUFFIX;
      static const char*  DIAG_SUFFIX[];
      static const char*  TRANSFILE_PREFIX;
      static const char*  TRANSOUT_PREFIX;
      static const char*  DEBUG_OBJPROC;
      static std::string  DefaultAdapterboard; // override default adapterboard passed in from command line

      enum Job { NOJOB, LOAD, SAVE, CHECK, DEPTH_CHECK, DEPTH_PATTERN,
                 PARSE, DEPTH_PARSE, IMPORT_CSV, EXPORT_CSV,
                 LOAD_LAST_SEARCHPATH, LOAD_SEARCHPATHS };

      enum SaveFileResult { SUCCESS, FAILURE, CANCELLED };

      // Before loading or saving -- has to set the loading and saving so the
      // log file can be set up properly.
      static ObjectProcess* instance( void );

      // the_object implies loading/overlaying object file.
      static ObjectProcess* instance( Job         the_job,
                                      const char* the_filename = "",
                                      int         the_object   = 0,
                                      int         the_total    = 0,
                                      bool        the_libraryLoading = false,
                                      bool        the_ignoreDupeError = false,
                                      bool        the_overlayTestProg = false,
                                      bool        the_justSave = false);

      // the_object implies loading/overlaying object file.
      static ObjectProcess* instance( const char* the_filename,
                                      int         the_object   = 0);

      // the_object implies loading/overlaying object file.
      // Loading from environment variable, EVA_PROGRAM_LOAD
      static int StandAloneLoading( void );

      // the_object implies loading/overlaying object file.
      static int StandAloneLoading( const char* the_filename,
                                    int         the_object = 0 );

      static bool StandAloneSaving( const char* the_filename,
                                    BaseSymbol* the_list,
                                    bool        the_singleObjectSaved = false);

      // Close the log file, display object summary and cleanup
      // the_show_extref -- will display how many ExtRef objects as well
      static void done( int the_show_summary = 1, int the_show_extref = 0 );

      static void   set_revision_number( double the_revision );
      static double get_revision_number( void );
      static const char *getUnisonString();

      static const char* get_log_path( void );
      static const char* get_log_filename( void );
      static const char* JustProcessName( void );
      static const char* ProcessName( void );
      static const char* ProcessFullname( void );
      static std::ostream&    get_log_stream( void );
      static int         get_total_objects( void );
      static int         is_stand_alone( void );  // syntax check or virtual mem
      static int         is_syntax_checked( void );
      static int         is_syntaxNpattern_checked( void );
      static int         is_depth_syntax_checked( void );
      static int         is_parse_only( void );

      static void set_state_notifier(GenerateStateNotification *notifier) { my_notifier = notifier; }
      static GenerateStateNotification *get_state_notifier(void) { return my_notifier; }

      // Rename a full filename given to .bak.
      // If the_copy is given, copy a full filename given to .bak
      static const char* backup_a_file( const char* the_filename,
                                        int         the_copy = 0 );
      static void add_for_PostLoadProcess(BaseSymbol *obj, void *evaObj);
      static void add_for_PostLoadProcess(BaseSymbol *obj, void *evaObj, bool ctest);
      static void add_for_PostLoadProcess(BaseSymbol *obj, int index,
                                          const char *key, const char *val);
      static void erasePostLoadObjectMap(BaseSymbol *obj);

      static boolean is_duplicate_file( const char*       the_fullname,
                                        const BaseSymbol* the_extref );
      static InternalObjectValue* RequestOverlay( BaseSymbol* the_object,
                                                  boolean&    the_request,
                                                  boolean&    the_overlay );

      static boolean updateObjectSummary( ev_type     the_type,
                                          boolean     the_successfull_load,
                                          boolean     the_do_loading,
                                          const char* the_name,
                                          const char* the_file = NULL,
                                          int         the_line = -1 );

      static bool  is_dll_open( void ) { return my_dll_handle ? true : false; }
      static void* dll_handle( void )  { return my_dll_handle; }

      static BaseSymbol* creatingObject( const char* the_names,
                                         ev_type     the_type );

      static BaseSymbol* MakingObject( const char*    the_names,
                                int            the_num_names,
                                ev_type        the_type,
                                HP_ObjectNode* the_node   = NULL,
                                int            the_remake = 0 );

      // for breakpoint translation
      static void  addNewFlowNodeName(EVO_SharedFlowNode *shared, const std::string &newName);
      static const std::string &getNewFlowNodeName(const char *oldName);
      static bool  hasNewFlowNodeNames();

      ~ObjectProcess( void );

      // This will open a file one at a time, no two files will be open at the
      // same time.  All the object in the file will be loaded into a memory and
      // close the file after that.  This will eliminate the problem of too many
      // files opened
      boolean load_file( int the_autocompile, int auto_bins );
      SaveFileResult save_file( void );

      // save_selected_objects may be a bit misleading. It saves all symbols in the_list
      // HOWEVER, symbols with IsNeedsSaveSet()==true will save the ProgramData (Current BaseSymbol in memory)
      // Otherwise, the BaseObject (last registered/cached data from file read or last ProgramData save) 
      //            will be saved out. This means objects the user didn't want to save updated values for are
      //            saved in an old state.
      // Thus, the 'NeedsSave' flag is really more of a 'selected for save' flag, not a 'dirty' flag.
      boolean save_selected_objects(BaseSymbol* the_list);
      // save_all_objects will save all current ProgramData objects for the BaseSymbols passed in ignoring 
      // the NeedsSave flag
      boolean save_all_objects(BaseSymbol* the_list);
      boolean save_all_objects(const std::vector<BaseSymbol*> & objVec);

      void saveObjectArray(const char **objNames, int numNames);

      boolean import_object( const char* the_object );
      boolean export_object( const char* the_boejct );

      void SavingWhatIsWritten( FILE* the_file, boolean     the_save, int the_beg,
                                int   the_end,  BaseSymbol* the_object ) const;

      void set_filename( const char* the_filename,
                         const BaseSymbol* the_extref = NULL );
      void set_obj_load( int the_object );

      const char* get_fullname( void ) const;
      const char* get_filename( void ) const;
      const char* get_pathname( void ) const;
      const char* get_backup_fullname( void ) const;
      const char* get_backup_filename( void ) const;
      const char* get_prevpath( void ) const;
      const char* get_log_file( void ) const;
      int         get_obj_load( void ) const;
      int         get_total_object( void ) const;
      int         is_job( Job the_job ) const;

      void	setMakeExtRef( boolean what ) { makeExtRef = what; } // GUI accessor

      HP_ObjectList* ParseFile(boolean the_make_object, boolean the_ext_ref, bool allowUNL = false) const;


      // These methods are in /vobs/src/4gl/object_load/MakeObject.cxx
      BaseSymbol* chk_N_make_object(const char*    the_names, int the_num_names,
                                    ev_type        the_type,  int the_line,
                                    HP_ObjectNode* the_node,
                                    int&           the_overlay,
                                    const char*    the_filename = NULL );

      const BaseSymbol* get_extref( void ) const;
      void              set_extref( const BaseSymbol* the_extref ) const;

      boolean LoadEnvisionFile(void);

      static bool my_overlayTestProg; // if true only overlay Dlog and Active interface objects
      static bool isOverlayTestProg() { return my_overlayTestProg; };
      static void setOverlayTestProg(bool overlayTestProg) { my_overlayTestProg = overlayTestProg; };

      void setCurNodeObjectPointer(BaseSymbol *obj);

      typedef void (*FptrEalAddClient)( char*, int );
      static void set_EAL_addClient_ptr(FptrEalAddClient fptr) { EAL_addClient_ptr = fptr;};
      static FptrEalAddClient get_EAL_addClient_ptr() { return EAL_addClient_ptr;};

      typedef pid_t (*FptrEalSpawnTool)( EVX_Tool, long int, const char*, const char *, const char *);
      static void set_EAL_spawn_tool_ptr(FptrEalSpawnTool fptr) { EAL_spawn_tool_ptr = fptr;};
      static FptrEalSpawnTool get_EAL_spawn_tool_ptr() { return EAL_spawn_tool_ptr;};

      static bool translating() { return my_translating; }
      static BaseSymbol* ObjectCreation( const char* the_name,
                                         ev_type     the_type );

      std::unique_ptr<std::ostream> InitPatternUnoSave();

   protected:
      ObjectProcess( const char* the_filename = NULL, Job the_job   = NOJOB,
                     int         the_object   = 0,    int the_total = 0,
                     bool        the_libraryLoading = false,
                     bool        the_ignoreDupeError = false,
                     bool        the_justSave = false );

   private:
      const char* PreProcessIfNecessary( void ) const;
      const char* PostProcessIfNecessary( void ) const;

      // These methods are in /vobs/src/4gl/object_load/PostLoading.cxx
      boolean     IntermediateRetryExpressions( void );
      boolean     PostLoading( void );
      boolean     PostLoadingInitialObj(void );
  
      // These methods are in /vobs/src/4gl/object_load/LoadFile.cxx
      BaseSymbol* SetObjectInEva( HP_ObjectList* the_list );
      boolean     LoadObjectInList( void );
      void        PreloadObjects(ev_type the_type);
      boolean     LoadObjects( const ev_type* the_types, int the_request = 1 );
      boolean     LoadObjects( ev_type the_type    = EV_NOTHING,
                               boolean the_parse   = FALSE,
                               boolean the_partial = FALSE);
    //   boolean     LoadObject( BaseSymbol*          the_object,
    //                           boolean              the_wrapper,
    //                           ev_type              the_type     = EV_NOTHING,
    //                           boolean              the_parse    = FALSE,
    //                           const HP_ObjectNode* the_node     = NULL,
    //                           boolean              the_partial  = FALSE );
      boolean	   processObjects( HP_ObjectList *objs );
      BaseSymbol* Lookup4Duplicate( const char* the_name,
                                    ev_type     the_type,
                                    int         the_line,
                                    int&        the_overlay,
                                    const char* the_filename = NULL );
      BaseSymbol* Lookup4DupObject( const char* the_name,
                                    int         the_num_names,
                                    ev_type     the_type,
                                    int         the_line,
                                    int&        the_overlay,
                                    const char* the_filename = NULL );

      typedef std::vector<EVO_Test *> TestList;
    //   void loadTestGroups();
    //   void doUTestPartialLoad();
    //   void prepareNamedTests(TestList &utests, TestList &orphans, TestList &usedOnce);
    //   void createTestGroupNodes(TestList &tests, TestList &inherits, TestList &from);
    //   void renameTestGroupNodes(TestList &tests);
    //   void processTestsUsedOnce(TestList &tests);
    //   void processTestFlowNodeRename();
    //   void loadObjectsPreTranslation(ev_type type);

      HP_ObjectNode* search_node( BaseSymbol* the_object );
      int within( ev_type the_type, const ev_type* the_list ) const;
      void DebugListObjects( std::ostream&    os, HP_ObjectList* the_list,
                             const char* the_str = NULL ) const;

      const char* get_resolved_file( void ) const;
      const char* get_resolved_fullname( void ) const;

      BaseSymbol** search_patterns( int& the_total ) const;


      int get_match_count( const char* str1, int str1_len,
                           const char* str2, int str2_len) const;
    
      int update_pattern_map_paths( const char* prev_eva_path ) const;
    
      char* get_load_from_path( const char* prev_eva_path,
                                const char* new_eva_path,
                                const char* load_from_file ) const;
    
      char* get_new_aio_load_from_file( const char* load_from_file,
                                        char* new_load_from_path ) const;
    
    
      int save_pattern_files( const char*  prev_eva_path,
                              int num_patterns,
                              BaseSymbol** the_objects) const;

      bool updateAppLib(const char *prevPath, const char *prevFile) const;
      bool updateLimitTable(const char *prevPath) const;

      void SavingWhatIsWritten( int                    the_fd,
                                const SaveOffsetIndex* the_pos ) const;
      void SavingWhatIsWritten( const char*            the_source, 
                                int                    the_size,
                                const SaveOffsetIndex* the_pos ) const;

      SaveFileResult permissionToSaveFile( bool the_justSave = false ) const;

      bool isLibraryLoadingOnly( void ) const  { return my_libraryLoading; }

      static const char* getRcreate_log_filename( int the_save = 0 );
      static const char* ProcessName( int& the_old );
      static void        set_eva_revision( double the_revision );
      static void        displayObjectSummary( int the_show_extref = 0 );

      // helpers for save_(all/selected)_objects
      void writeSaveObjects();
      void updateSaveNotification(BaseSymbol* obj, const int saved);
      void countSaveTotalObjects(BaseSymbol* the_list);
      void pushProgDataOntoSaveObjects(BaseSymbol* obj);
      void pushBaseObjectOntoSaveObjects(BaseSymbol* obj);

      int            my_total_objects;
      HP_ObjectList* my_list;      
      HP_ObjectList* my_load;

      std::string       my_filename;  // name as given
      const BaseSymbol* my_extref;    // The external ref the filename is from
      EV_RefString      my_resolved;  // If link, actual filename
      char*             my_bak_file;  // Backup version of the filename
      char*             my_log_file;
      char*             my_prevpath;
      int               my_obj_load;  // Object load/save and not tp load/save
      Job               my_job;
      std::ofstream          my_log;
      boolean		makeExtRef;  // set by GUI for overlay
      bool              my_libraryLoading; // For exec version ObjProc.
      bool              my_ignoreDupeError;  // if true then don't error if duplicate object being loaded.
      bool              my_justSave;  // if true then don't prompt for overwriting an existing test program

      static ObjectProcess*       my_process;
      static double               my_eva_revision;
      static VNamePool*           my_files;
      static PointerKeeper<BaseSymbol>* my_ExtRefs; // 1-1 with my_files
      static boolean              my_parse_status;
      static void*                my_dll_handle;
      static GenerateStateNotification *my_notifier; // to use one socket in notifying optool
      static bool                 my_translating; // true if processing translation
      std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>> saveObjects; // List of programData objects to be saved

      struct EVTypeObjectSummary
      {
	    int my_total;   // Number of objects for a type within eva file
	    int my_loads;   // Number of objects loaded successfully
	    int my_no_load; // Number of objects not to be loaded

	    StringKeeper my_names;

	    EVTypeObjectSummary( void );
	    ~EVTypeObjectSummary( void );
      };

      static PointerKeeper<EVTypeObjectSummary>* my_ObjSum;

      // These methods are in /vobs/src/4gl/object_load/MakeObject.cxx
      struct NeedRemakeObject  // for objects cant be created during handparse
      {
            BaseSymbol*    my_object;
            ev_type        my_ev_type;
            HP_ObjectNode* my_node;
            int            my_num_names;
            char*          my_names;

            NeedRemakeObject( void );
            NeedRemakeObject( HP_ObjectNode* the_node, BaseSymbol* the_object,
                              ev_type        the_type, int         the_num_name,
                              const char*    the_names );
            ~NeedRemakeObject( void );
      }; // struct NeedRemakeObject */

      PointerKeeper<NeedRemakeObject> my_object_list;
      const HP_ObjectNode*            my_current_node;

      typedef std::map<std::string, std::string> FlowNodeNameMap;
      static FlowNodeNameMap my_flowNodeNameMap;

      void  RemakeObject( void );
      void  AddingForRemake( HP_ObjectNode* the_node, BaseSymbol* the_object,
                             ev_type        the_type, int         the_num_names,
                             const char*    the_names );

      static BaseSymbol* MakingSpecialObject( const char*    the_names,
                                       int            the_num_names,
                                       ev_type        the_type,
                                       HP_ObjectNode* the_node   = NULL,
                                       int            the_remake = 0 );

      boolean NotAllowToOverlay( BaseSymbol* the_object ) const;

      int install_evso_if_necessary( void );

      static FptrEalAddClient EAL_addClient_ptr;
      static FptrEalSpawnTool EAL_spawn_tool_ptr;
}; // ObjectProcess */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class InternalObjectValue
{
   public:
      InternalObjectValue( void );
      InternalObjectValue( BaseSymbol*    the_object,
                           HP_ObjectNode* the_node,
                           BaseSymbol*    the_extref = NULL );
      ~InternalObjectValue( void );

      void set_internal_value( BaseSymbol* the_object ) const;

      const char* get_name( void ) const;
      const char* get_type_str( void ) const;
      const char* get_comment( void ) const;
      const char* get_syntax( void ) const;
      const char* get_loadfrom( void ) const;
      const char* get_saved_str( void ) const;
      const char* get_cache_str( void ) const;

      int         get_comment_length( void ) const;
      int         get_syntax_length( void ) const;

      ev_type     get_type( void ) const;
      int         get_line( void ) const;
      boolean     get_saved( void ) const;
      boolean     get_cache( void ) const;
      int         get_extref_pos( void ) const;

      const BaseSymbol*    get_prev( void ) const;
      const BaseSymbol*    get_next( void ) const;
      const BaseSymbol*    get_extref( void ) const;
      const HP_ObjectNode* get_node( void ) const;

   private:
      char*          my_name;
      ev_type        my_ev_type;
      char*          my_comment;
      char*          my_syntax;
      char*          my_loadfrom;
      int            my_line;
      boolean        my_saved;
      BaseSymbol*    my_prev;
      BaseSymbol*    my_next;
      BaseSymbol*    my_extref;
      int            my_extref_pos;
      HP_ObjectNode* my_node;

      signed int*              my_wn_list;
      int                my_total_wn_list;
      WN_port_list_type* my_wn_port_list;
      int                my_total_wn_port_list;
      unsigned*          my_socket;
      int                my_total_socket;
}; // class InternalObjectValue */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

void ObjectProcessorLauncher( const char* args);
int ExecObjectProcessor(const char* cmd);
void WaitForObjectProcessorDone();

HP_ObjectList* ParseFile( const char* filename, const BaseSymbol* the_extref,
			  boolean     the_make_object, bool allowUNL = false );
void notify_load_progression( const char* the_name,   ev_type the_Type,
                              int         the_loaded, int the_total );
void set_load_progression( int the_percent_complete, const char* the_comment );
int is_syntax_checked( void );

extern "C" 
{
   boolean ParseAndLoad( BaseSymbol* the_symbol, boolean the_wrapper,
                         boolean     the_parse,  boolean the_partial );
   void ObjectProcessorCleanup( int the_tr_cleanup, int the_show_summary = 0,
                                int the_show_extref = 0, int the_crash = 0 );
}

inline const char* ObjectProcessProcessName_Args( int the_autocompile = 0, int auto_bins = 0, int makeExtRef = 0 )
{
    static char process[2048] = "";
    memset(process, 0, sizeof(char[2048]));
    sprintf(process, "%s%s%s%s", (the_autocompile ? "-compile " : ""),
          (auto_bins ? "-autobins " : ""), (makeExtRef ? "-makeExtRef " : ""),
          "-unison ");
    return process;
}

std::ostream& operator<<( std::ostream& os, const InternalObjectValue& the_obj );
std::ostream& operator<<( std::ostream& os, const InternalObjectValue* the_obj );

// INLINE DEFINITIONS **********************************************************
inline double ObjectProcess::get_revision_number( void )
{
   return my_eva_revision;
} // ObjectProcessor::get_revision_number */

//------------------------------------------------------------------------------
inline const char* ObjectProcess::get_fullname( void ) const
{
   return my_filename.c_str();
} // ObjectProcess::get_fullname */

//------------------------------------------------------------------------------
inline const char* ObjectProcess::get_backup_fullname( void ) const
{
   return( my_bak_file ? my_bak_file : "" );
} // ObjectProcess::get_backup_fullname */

//------------------------------------------------------------------------------
inline const char* ObjectProcess::get_prevpath( void ) const
{
   return( my_prevpath ? my_prevpath : "" );
} // ObjectProcess::get_prevpath */

//------------------------------------------------------------------------------
inline const char* ObjectProcess::get_log_file( void ) const
{
   return( my_log_file ? my_log_file : "" );
} // ObjectProcess::get_log_file */

//------------------------------------------------------------------------------
inline int ObjectProcess::get_obj_load( void ) const
{
   return my_obj_load;
} // ObjectProcess::get_obj_load */

//------------------------------------------------------------------------------
inline int ObjectProcess::get_total_object( void ) const
{
   return my_total_objects;
} // ObjectProcess::get_total_object */

//------------------------------------------------------------------------------
inline int ObjectProcess::get_total_objects( void )
{
   return ( my_process ? my_process->get_total_object() : 0 );
} // ObjectProcess::get_total_objects */

//------------------------------------------------------------------------------
inline int ObjectProcess::is_job( Job the_job ) const
{
   return( my_job == the_job );
} // ObjectProcess::is_job */

//------------------------------------------------------------------------------
inline const BaseSymbol* ObjectProcess::get_extref( void ) const
{
   return my_extref;
} // ObjectProcess::get_extref */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline ObjectProcess::EVTypeObjectSummary::EVTypeObjectSummary( void )
   : my_total( 0 ),
     my_loads( 0 ),
     my_no_load( 0 ),
     my_names( StringKeeper::USING_FREE )
{} // ObjectProcess::EVTypeObjectSummary::EVTypeObjectSummary */

//------------------------------------------------------------------------------
inline ObjectProcess::EVTypeObjectSummary::~EVTypeObjectSummary( void )
{} // ObjectProcess::EVTypeObjectSummary::~EVTypeObjectSummary */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
inline const char* InternalObjectValue::get_name( void ) const
{
   return( my_name ? my_name : "" );
} // InternalObjectValue::get_name */

//------------------------------------------------------------------------------
inline const char* InternalObjectValue::get_comment( void ) const
{
   return( my_comment ? my_comment : "" );
} // InternalObjectValue::get_comment */

//------------------------------------------------------------------------------
inline const char* InternalObjectValue::get_syntax( void ) const
{
   return( my_syntax ? my_syntax : "" );
} // InternalObjectValue::get_syntax */

//------------------------------------------------------------------------------
inline const char* InternalObjectValue::get_loadfrom( void ) const
{
   return( my_loadfrom ? my_loadfrom : "" );
} // InternalObjectValue::get_loadfrom */

//------------------------------------------------------------------------------
inline const char* InternalObjectValue::get_saved_str( void ) const
{
   return( my_saved ? "TRUE" : "FALSE" );
} // InternalObjectValue::get_saved_str */

//------------------------------------------------------------------------------
inline ev_type InternalObjectValue::get_type( void ) const
{
   return my_ev_type;
} // InternalObjectValue::get_type */

//------------------------------------------------------------------------------
inline int InternalObjectValue::get_line( void ) const
{
   return my_line;
} // InternalObjectValue::get_line */

//------------------------------------------------------------------------------
inline boolean InternalObjectValue::get_saved( void ) const
{
   return my_saved;
} // InternalObjectValue::get_saved */

//------------------------------------------------------------------------------
inline int InternalObjectValue::get_extref_pos( void ) const
{
   return my_extref_pos;
} // InternalObjectValue::get_external_pos */

//------------------------------------------------------------------------------
inline const BaseSymbol* InternalObjectValue::get_prev( void ) const
{
   return my_prev;
} // InternalObjectValue::get_prev */

//------------------------------------------------------------------------------
inline const BaseSymbol* InternalObjectValue::get_next( void ) const
{
   return my_next;
} // InternalObjectValue::get_next */

//------------------------------------------------------------------------------
inline const BaseSymbol* InternalObjectValue::get_extref( void ) const
{
   return my_extref;
} // InternalObjectValue::get_extref */

//------------------------------------------------------------------------------
inline const HP_ObjectNode* InternalObjectValue::get_node( void ) const
{
   return my_node;
} // InternalObjectValue::get_node */

//------------------------------------------------------------------------------

#endif // OBJECT_LOAD_HXX
