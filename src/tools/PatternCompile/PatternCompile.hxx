
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternCompile.hxx
// Created: Nov 15, 2000
// Description:
//
//   Contains the definitions of the functions used by the PatternCompiler.
//

#ifndef PATTERNCOMPILE_HXX
#define PATTERNCOMPILE_HXX

#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef PATTERNGROUP_HXX
#include <PatternGroup.hxx>
#endif

#ifndef DNT_CELLTRANSITION_HXX
#include <DNT_CellTransition.hxx>
#endif

#ifndef EVO_ALIASMAP_HXX
#include <EVO_AliasMap.hxx>
#endif

#include <ctype.h>
#include <yy_mypsr.h>
#include <yy_mylex.h>
#include <time.h>
#include <SACDigital.h>
#include "program_data/BaseObject.h"


#define PinOk      0
#define PinGroupOK 0
#define PinGroupContainsFunc 0x1
#define PinGroupIncomplete 0x2
#define PinGroupContainsInvalidChars 0x4
#define PinGroupPGPinGroup 0x8

int FileExists(const char* filepath);
int FileHasWriteRights(const char* filepath);
signed int GetPid();

signed int GetUid();
signed int GetHostName(char *name, int len);

  //-------------------------------------------------------
  // GetDefaultPath()
  // returns the default path based on the program path
  // only computes path once per parent, otherwise returns 
  // previous results
  //-------------------------------------------------------
const char *GetDefaultPath( const char * parent = "" );
  //-------------------------------------------------------
  // GetCanonicalPath
  // Returns the canonical form of the path
  // caller is responsible for deleting the returned string 
  //-------------------------------------------------------
char *GetCanonicalPath( const char * path );

enum SAPCompressionType {
  SAPC_GZip,
  SAPC_Compress,
  SAPC_NotSupported
};

enum SAC_ExecMode {
  SAC_CompileFile,
  SAC_CompileEVA,
  SAC_EncryptUpfs,
  SAC_Generate
};

class AliasMap;
class ExtRef;
class PatMap;
class ExtRefIterator;
class PatMapIterator;
 
//namespace STL:
typedef map<string, ExtRef*> tExtRefMap;

struct DomainGroupDefObj {
    std::string      DomainGroupName;
    int              PeriodRatio;
    std::vector<int> DomainIndexes;
};

struct DomainDefObj {
    std::string  DomainName;
    int          DomainRatio;
};

//==========================================================
// Timer used to time pattern compiles.
//==========================================================
class SACTimer {
public:
  //-------------------------------------------------------
  //-------------------------------------------------------
  SACTimer() { reset(); }

  //-------------------------------------------------------
  //-------------------------------------------------------
  ~ SACTimer() {}

  //-------------------------------------------------------
  //-------------------------------------------------------
  void reset() { start_time = 0; stop_time = 0; }

  //-------------------------------------------------------
  // starts timer
  //-------------------------------------------------------
  void start() { start_time = time(&start_time); }

  //-------------------------------------------------------
  // stops timer
  //-------------------------------------------------------
  void stop() { stop_time = time(&stop_time); }

  //-------------------------------------------------------
  // Returns total time (between start and stop) in seconds.
  //-------------------------------------------------------
  int32 elapsedTime() { return stop_time - start_time; }

private:
  time_t start_time;
  time_t stop_time;
};


//==========================================================
// This class contains the objects needed by the lex/yacc
// parser to compile a pattern file.
//==========================================================
class PatCompile {
public:

  //-------------------------------------------------------
  // Constructor for pattern compile object.
  //-------------------------------------------------------
  PatCompile();

  //-------------------------------------------------------
  // Destructor for PatCompile object, cleanup all the
  // static variables for the next exeuction of the compile.
  //-------------------------------------------------------
  ~PatCompile();

  //-------------------------------------------------------
  // Resets compile parameters for next pattern. If parse_includes
  // is TRUE, reset will clear the contents of all the objects that
  // were parsed from the include files, to prepare for parsing
  // new include files. If it is FALSE, Reset will prepare the
  // PatCompile object to compile a new pattern using the same
  // dependent objects.
  //-------------------------------------------------------
  static void Reset(int parse_includes);

  //-------------------------------------------------------
  // Store the pattern object name of currenly being parsed.
  //-------------------------------------------------------
  static void SetObjectName(const char* objname);

  //-------------------------------------------------------
  // Store the file name of the file currenly being parsed.
  //-------------------------------------------------------
  static void SetFileName(const char* filename);

  //-------------------------------------------------------
  // Sets the pathname to the directory which contains the
  // source files to be compilied. Returns -1 if the path
  // does not exist, and 0 if it does.
  //-------------------------------------------------------
  static int SetSourcePath(const char* source_path);

  //-------------------------------------------------------
  // Returns the pathname to the directory which contains the
  // source files to be compilied. 
  //-------------------------------------------------------
  static const char* GetSourcePath();


  //-------------------------------------------------------
  // Returns true if the upf EVf_Revision evision is than the
  // EVf_Revision of the upc binary.
  //-------------------------------------------------------
  static bool PatternRevLessThanBuild(const char* filename);

  //-------------------------------------------------------
  // Check the date/time stamps of the .evo and .epf files
  // to see if a recompile is required. Returns TRUE if 
  // time stamp of .evo is newer than time stamp of .epf.
  //-------------------------------------------------------
  static int RecompileRequired(const char* filename, int& file_has_write_rights);

  //-------------------------------------------------------
  // Returns TRUE if the file is a compresed file. If it
  // is a compressed file, the comptype parameter will contain
  // the type of compression used.
  //-------------------------------------------------------
  static int CompressedFile(const char* filename, SAPCompressionType& comptype);

  //-------------------------------------------------------
  // Uncompresses the source file into a file stream and returns
  // the FILE*.
  //-------------------------------------------------------
  static FILE* UncompressFile(const char* source_file, SAPCompressionType comptype);

  //-------------------------------------------------------
  // Create the directory for the cache files
  //-------------------------------------------------------
  static void CreateDirPath(const char* cache_path);

  //-------------------------------------------------------
  // Sets the pathname to the directory that the binary
  // (.epf) files will be placed. Returns -1 if the path
  // does not exist, and 0 if it does.
  //-------------------------------------------------------
  static int SetBinaryPath(const char* binary_path);

  //-------------------------------------------------------
  // Return the file name of the file currently being parsed.
  // This is used by error messages in the lex/parser.
  //-------------------------------------------------------
  static const char* GetFileName();

  //-------------------------------------------------------
  // Return the object name of the pattern currently being parsed.
  //-------------------------------------------------------
  static const char* GetObjectName();

  //-------------------------------------------------------
  // Sets the DefaultSignalHeader data member
  //-------------------------------------------------------
  static void SetDefaultHeader(int line_number, const char* default_sh);

  //-------------------------------------------------------
  // Sets the DefaultWFTRef data member
  //-------------------------------------------------------
  static void SetDefaultWFTRef(int line_number, const char* default_wftref);

  //-------------------------------------------------------
  // Sets the DefaultVector data member
  //-------------------------------------------------------
  static void SetDefaultVector(int line_number, const char* default_vector);

  //-------------------------------------------------------
  // Sets the DefaultSubsetPins data member
  //-------------------------------------------------------
  static void SetDefaultSubsetPins(int line_number, const char* default_sspins);

  //-------------------------------------------------------
  // Sets the DefaultBackground data member
  //-------------------------------------------------------
  static void SetDefaultBackground(int line_number, const char* default_background);

  //-------------------------------------------------------
  // Set other background vectors
  //-------------------------------------------------------
  static void SetBackgroundVector(int line_number, 
				  const char* vector_data, 
				  const char* background_id); 

  //-------------------------------------------------------
  // Set the comment for the Whole pattern (the AddComment
  // method below adds comments for individual vectors).
  //-------------------------------------------------------
    static void SetPatternComment(int line_number, char* patcomment);

// UDIG   //-------------------------------------------------------
// UDIG   // Set the Alias map to be used for parsing this pattern.
// UDIG   //-------------------------------------------------------
// UDIG   static void SetAliasMap(AliasMap* aliasmap);

  //-------------------------------------------------------
  // Set the Alias map to be used for this pattern.
  //-------------------------------------------------------
  static void SetPatternDefaultAliasMap(int line_numbewr, const char* aliasmap);

  //-------------------------------------------------------
  // Set the Alias map to be used for given pins within this pattern.
  //-------------------------------------------------------
  static void SetPatternPinAliasMap(int line_number, const char* aliasmap, const char* pin_list);

  //------------------------------------------------------------------------------
  // Process labels, compile the labels for this vector
  //------------------------------------------------------------------------------
  static void ProcessLabels(int line_number);

  //------------------------------------------------------------------------------
  // Process micro-instructions, compile the micro-instruction for this vector
  //------------------------------------------------------------------------------
  static void ProcessMicroInstr(int line_number);

  //------------------------------------------------------------------------------
  // Process comments, add the comments to the pattern object.
  //------------------------------------------------------------------------------
  static void ProcessComments(int line_number);

  //-------------------------------------------------------
  // Create the TIPattern object
  //-------------------------------------------------------
  static void CreatePatternObj(int line_number);

  //-------------------------------------------------------
  // Add a Domain and Create the PatternLV object for the doamin
  // with the specified pattern type.
  //-------------------------------------------------------
  static void AddDomainPatternLV(int line_number, EV_PatternType& pat_type);

  //-------------------------------------------------------
  // Compile a pattern vectorx
  //-------------------------------------------------------
  static void SetVectorData(int line_number, 
			    const char* vector_data, 
			    const char* wftref, 
			    const char* signal_header,
			    const char* background_id);
  
  //-------------------------------------------------------
  // Compile a pattern label
  //-------------------------------------------------------
  static void AddLabel(int line_number, const char* label);
  
  //-------------------------------------------------------
  // Compile the specified micro instruction.
  //-------------------------------------------------------
  static void SetMicroInstr(int line_number, const char* microinst);
  
  //-------------------------------------------------------
  // Compile the specified trigger instruction.
  //-------------------------------------------------------
  static int SetTriggerInstr(int line_number, const char* triggerinst);
  
  //-------------------------------------------------------
  // Add a vector comment to the pattern object.
  //-------------------------------------------------------
  static void AddComment(int line_number, const char* comment);

  //-------------------------------------------------------
  // Add a pin_group to the pattern object.
  //-------------------------------------------------------
    static void AddPin(const std::string& location, const char* pin_name);

  //-------------------------------------------------------
  // Add a pin_group to the pattern object.
  //-------------------------------------------------------
  static void AddPinGroup(const std::string& locaton, const std::string& group_name, 
                          const std::string& group_contents);

  //-------------------------------------------------------
  // return number of pin groups 
  //-------------------------------------------------------
  static int GetNumPinGroups() { return NumPinGroups; }

  //-------------------------------------------------------
  // Return the pin group name for the specified index
  //-------------------------------------------------------
  static const int* GetPinGroupStatus() { return PinGroupStatus->GetArray(); }

  //===========================================================
  // Returns position in the PinGroup arrays for the specified
  // pin group pgid.
  //===========================================================
  static int GroupIDToGroupIndex(const SAC_Pgid& pgid) { return ((PinGroupIdToIndex != NULL) ? (*PinGroupIdToIndex)[PGID_TO_INDEX(pgid)] : -1); }

  //===========================================================
  // Return a pgid which represents the specfied name. If the
  // name is a pin_group, return the pin group pgid or create
  // the pin group and return the groupid.
  //===========================================================
    static SAC_Pgid GetPinOrGroupPgid(const char* name, const std::string& location, 
				    int create_pin = TRUE);

  //===========================================================
  // Create a pin group from a string of pin names 
  // separated by + signs. (Note: pin_group is an empty
  // pin group object, ie. no pins have been added yet).
  //===========================================================
  static SAC_Pgid CreatePinGroup(SAC_PinGroup* pin_group, const char* pgcontents, 
				 const std::string& location, int create_pin = TRUE);
  

  //===========================================================
  // Check to see if the pin group contents contains a function
  // call or not. Return TRUE if it does contain a function, 
  // FALSE if not
  //===========================================================
  static int PinGroupContainsFunction(const char* groupcontents);

  //===========================================================
  // Returns TRUE if the PinGroups have all be created by the
  // Process PinGroup method, returns FALSE if the Process
  // PinGroup method has not finished.
  //===========================================================
  static int PinsParsed() { return PinsCreated; }

  //-------------------------------------------------------
  // Creates the pin objects from the list of pin names
  // and info stored in the PatCompile object.
  //-------------------------------------------------------
  static void ProcessPins();

  //-------------------------------------------------------
  // Removes memory used for the pin names and info.
  //-------------------------------------------------------
  static void ClearPins();

  //===========================================================
  // Returns TRUE if the PinGroups have all be created by the
  // Process PinGroup method, returns FALSE if the Process
  // PinGroup method has not finished.
  //===========================================================
  static int PinGroupsParsed() { return PinGroupsCreated; }

  //===========================================================
  // Displays error messages for all the pin groups which have
  // errors.
  //===========================================================
  static void DisplayPinGroupErrors();

  //-------------------------------------------------------
  // Creates the pin group objects from the list of pin
  // group names, and contents stored in the PatCompile object.
  //-------------------------------------------------------
  static void ProcessPinGroups();

  //-------------------------------------------------------
  // Removes memory used for the pin_group name and contents.
  //-------------------------------------------------------
  static void ClearPinGroups();

  //-------------------------------------------------------
  // Compile the vector compile, send compiled vector data
  // to the workspace.
  //-------------------------------------------------------
  static void FinishVector(int line_number);

  //-------------------------------------------------------
  // Increments the ErrorCount variable
  //-------------------------------------------------------
  static void IncNumParseErrors();

  //-------------------------------------------------------
  // Initializes number of parse errors to 0.
  //-------------------------------------------------------
  static void ClearParseErrors();

  //-------------------------------------------------------
  // Returns the number parse errors.
  //-------------------------------------------------------
  static int GetNumParseErrors();

  //-------------------------------------------------------
  // Returns the number total errors.
  //-------------------------------------------------------
  static int GetNumTotalErrors();

  //-------------------------------------------------------
  // Process errors, increment number of errors, display message,
  // set FatalError flag based on the specified value.
  //-------------------------------------------------------
  static void ProcessError(int status, int line_number, int force_fatal_error);


  //-------------------------------------------------------
  // finsh pattern compile on pattern that has errors.
  //-------------------------------------------------------
  static void ClosePatternWithErrors(int line_number);

  //-------------------------------------------------------
  // Finish processing the the pattern, close the session
  // and cleanup errors if needed.
  //-------------------------------------------------------
  static void ClosePattern(int line_number, int abort = FALSE);

  //-------------------------------------------------------
  // Remove .epf file after an error and set the FatalError
  // flag so the compile ends. (abort is true, if called from
  // signal handler)
  //-------------------------------------------------------
  static void CleanupAfterError(int abort = FALSE);


  //-------------------------------------------------------
  // Remove the epf file for the pattern that is
  // currently being compiled.
  //-------------------------------------------------------
  static void RemoveEpfFile();

  //-------------------------------------------------------
  // Clears the HeaderId list (deletes and resets to NULL);
  //-------------------------------------------------------
  static void RemoveHeaderIds();

  //-------------------------------------------------------
  // Returns TRUE if the specified header id has been used
  // in the compile, FALSE if not.
  //-------------------------------------------------------
  static int CheckHeaderIdUsed(int headerid);

  //-------------------------------------------------------
  // Add a SignalHeader ID to the list of signal headers used
  // by this pattern. This is the list of signal headers 
  // actually used by this pattern.
  //-------------------------------------------------------
  static void AddHeaderIdUsed(int headerid);

  //-------------------------------------------------------
  // Clears the HeaderIdUsed list (deletes and resets to NULL);
  //-------------------------------------------------------
  static void RemoveHeaderIdsUsed();


  //-------------------------------------------------------
  // Sets Flag that tells the compiler this pattern is a
  // scan pattern therefore do not translate it.
  //-------------------------------------------------------
  static void SetScanFlag() { ScanPattern = TRUE; }

  //-------------------------------------------------------
  // Clears the scan pattern flag. 
  //-------------------------------------------------------
  static void ResetScanFlag() { ScanPattern = FALSE; }

  //-------------------------------------------------------
  // returns TRUE if the pattern is a scan pattern.
  //-------------------------------------------------------
  static int IsScanPattern() { return ScanPattern; }

  //-------------------------------------------------------
  // Sets the Verbose check flag, current used to give
  // verbose ValidateTranslation errors/warinings.
  //-------------------------------------------------------
  static void SetVerboseCheckFlag(int verbose_check);

  //-------------------------------------------------------
  // Returns pointer to the buffer to store a vector when
  // it is being parsed.
  //-------------------------------------------------------
  static char* GetVectorBuffer() { return VectorBuffer; }

  //-------------------------------------------------------
  // Resizes the VectorBuffer and Returns pointer to the 
  // the buffer.
  //-------------------------------------------------------
  static char* ResizeVectorBuffer(int new_size);

  //-------------------------------------------------------
  // Returns pointer to the buffer to store a vector when
  // it is being parsed.
  //-------------------------------------------------------
  static int GetVectorBufferSize() { return VectorBufferSize; }

  //-------------------------------------------------------
  // Returns the anonymous pin_group name number.
  //-------------------------------------------------------
  static int GetAnonPGNum() { return AnonPGNum; }
  
  //-------------------------------------------------------
  // Increments the anonymous pin_group name number.
  //-------------------------------------------------------
  static void IncAnonPGNum() { AnonPGNum++; }

  //-------------------------------------------------------
  // create a AliasMap object and returns a pointer to it. Patterns
  // can contain multiple alias maps.
  //-------------------------------------------------------
  static AliasMap* AllocateAliasMap(const std::string& name, const std::string& location);

  //-------------------------------------------------------
  // Add an ExternalRef entry in the PatCompile object.
  //-------------------------------------------------------
  static void AddExtRef(ExtRef* new_ext_ref, const std::string& location);

  //-------------------------------------------------------
  // Add an PatMap entry in the PatCompile object.
  //-------------------------------------------------------
  static void AddPatMap(PatMap* new_patmap, const std::string& location);

  //-------------------------------------------------------
  // Return the number of pattern map objects found
  //-------------------------------------------------------
  static int GetNumPatMaps() { return NumPatMaps; }

  //-------------------------------------------------------
  // Returns a pointer to the current ExtRef and increments
  // the CurrentExtRef pointer. Returns NULL if the all the
  // ExtRefs have been processed (i.e., CurrentExtRef ==
  // NumExtRefs). 
  //-------------------------------------------------------
  static ExtRef* GetCurrentExtRef();

  //-------------------------------------------------------
  // Loads the Alias map object parsed from the pattern and
  // returns a pointer to the UNO_AliasMap.
  //-------------------------------------------------------
  static void LoadAliasMaps();

  //-------------------------------------------------------
  // This method loads all the objects that are required for
  // before tha pattern compile can happen. It returns a status
  // for the loads. If the status is 0, all the dependent objects
  // loaded correctly, otherwise there is an error.
  //-------------------------------------------------------
  static int LoadDependentObjects();

  //-------------------------------------------------------
  // Sets the parser object ptr, this is used so the parser
  // can be stopped in the case of fatal errors.
  //-------------------------------------------------------
  static void SetParserObj(yy_psr_dflt_ptr psrobj) { psr_obj = psrobj; }

  //-------------------------------------------------------
  // Returns the Parser object ptr.
  //-------------------------------------------------------
  static yy_psr_dflt_ptr GetParserObj() { return psr_obj; }

  //-------------------------------------------------------
  // Sets of clears the data member which tell the object 
  // whether this is the second pass of the compile. This
  // is set for scan pattern that were originaly compiled
  // without the -svm option (the compiler automatically
  // enables the -svm option then compiles the pattern again.
  //-------------------------------------------------------
  static void SetSecondPassFlag(int flag) { SecondPass = flag; }

  //-------------------------------------------------------
  // Returns a pointer to a ExtRefIterator object. It
  // is the users responsiblity to delete it.
  //-------------------------------------------------------
  static ExtRefIterator* CreateExtRefIterator();

  //-------------------------------------------------------
  // Returns a pointer to a PatMapIterator object. It
  // is the users responsiblity to delete it.
  //-------------------------------------------------------
  static PatMapIterator* CreatePatMapIterator();

  //-------------------------------------------------------
  // Prints the path name passed in, removes excess slashes
  // and ./.
  //-------------------------------------------------------
  static void PrintPath(const char* path);

  //-------------------------------------------------------
  // Check to see if the .LOCK file exists, Returns -1 if 
  // semaphore file already exists,  if it does. If not creates 
  // the .LOCK file and returns 0.
  //-------------------------------------------------------
  static int CheckForSemaphore ();

  //-------------------------------------------------------
  // Remove the .LOCK file.
  //-------------------------------------------------------
  static void RemoveSemaphore ();

  //-------------------------------------------------------
  // Returns the pointer to the file that was opened with
  // popen to decompress the evo file.
  //-------------------------------------------------------
  static FILE* GetDecompFilePtr() { return DecompFile; }

  //-------------------------------------------------------
  // Sets the pointer to the file that was opened with
  // popen to decompress the evo file.
  //-------------------------------------------------------
  static void SetDecompFilePtr(FILE* decomp_file) {DecompFile = decomp_file; }

  //-------------------------------------------------------
  // Start the timer for compiling a single pattern.
  //-------------------------------------------------------
  static void StartPatternTimer ()  {  SinglePatTimer.reset(); SinglePatTimer.start(); };

  //-------------------------------------------------------
  // Stop the timer for compiling a single pattern.
  //-------------------------------------------------------
  static void StopPatternTimer () {  SinglePatTimer.stop(); };

  //-------------------------------------------------------
  // Get the time in seconds to compile a single pattern
  //-------------------------------------------------------
  static int32 GetPatternTime() { return SinglePatTimer.elapsedTime(); }

  //-------------------------------------------------------
  // Start the timer for compiling all the paterns in the eva.
  //-------------------------------------------------------
  static void StartProgramTimer () {  ProgramTimer.start(); };

  //-------------------------------------------------------
  // Stop the timer for compiling all the paterns in the eva.
  //-------------------------------------------------------
  static void StopProgramTimer () {  ProgramTimer.stop(); };

  //-------------------------------------------------------
  // Get the time in seconds to compile all the patterns
  // in the .eva file.
  //-------------------------------------------------------
  static int32 GetProgramTime() { return ProgramTimer.elapsedTime(); }

  //-------------------------------------------------------
  // return the time in Hours:Minutes:Seconds (s) format
  //-------------------------------------------------------
  static const char* GetTimeString(int32 time);

  //-------------------------------------------------------
  // Returns the BinaryPath for the PatternCompile.
  //-------------------------------------------------------
  static const char* GetBinaryPath() { return BinaryPath; }

  //-------------------------------------------------------
  // Returns TRUE if epc is done parsing the eva/evo files
  // which contain the dependent objects an is now compiling
  // the pattern evo files. This is used so epc can give an
  // error if the pattern evo contans objects other than the
  // pattern object.
  //-------------------------------------------------------
  static int PatternParseInProgress() { return CompilingPatternFile; }
   
  //-------------------------------------------------------
  // Sets flag that says epc is done parsing the eva/evo files
  // which contain the dependent objects an is now compiling
  // the pattern evo files.
  //-------------------------------------------------------
  static void SetPatternParseInProgress() { CompilingPatternFile = TRUE; }

  //-------------------------------------------------------
  // Resets the PatternParseInProgress flag
  //-------------------------------------------------------
  static void ResetPatternParseInProgress() { CompilingPatternFile = FALSE; }

  //-------------------------------------------------------
  // Set the file architechture for the file being created.
  //-------------------------------------------------------
  static void SetFileArch(EVf_FileArch filearc) { FileArch = filearc; }

  //-------------------------------------------------------
  // Set the flag to ignore pattern compile time (internal
  // use only). this is used for compare the pattern compile output file. 
  //-------------------------------------------------------
  static void IgnorePatCompileTime() { IgnorePatternCompileTime = TRUE; }

  static int GetIgnorePatCompileTimeFlag() { return IgnorePatternCompileTime; }

  //-------------------------------------------------------
  // This method creates a SignalHeader for the current pattern
  // which is named <PatternName>__sh, and contains the specified
  // pins. Each element will be created as a pin, with the default
  // spacing no seperators. If there are errors the compile will
  // be aborted.
  //-------------------------------------------------------
  static void CreateSignalHeader(int line_number, const char* pin_list);

  //-------------------------------------------------------
  // This method creates a SignalHeader for the current pattern
  // which is named <pat_name>_<subsetpins_name>__sh, and contains the specified
  // pins. Each element will be created as a pin, with the default
  // spacing no seperators. If there are errors the compile will
  // be aborted.
  //-------------------------------------------------------
  static void CreateSubsetPinsSignalHeader(int line_number, const char* subsetpins_name, const char* pin_list, bool defaultSS =false);

  //-------------------------------------------------------
  // This method creates a SignalHeader for the current pattern
  // which is named <pat_name>_<DefSubsetPins>__sh, and contains the specified
  // pins. Each element will be created as a pin, with the default
  // spacing no seperators. If there are errors the compile will
  // be aborted.
  //-------------------------------------------------------
  static void CreateDefaultSubsetPinsSignalHeader(int line_number, const char* pin_list);

  //-------------------------------------------------------
  // This method creates a SignalHeader for the current pattern
  // which is named <pat_name>_<useqpins_name>__sh, and contains the specified
  // pins. Each element will be created as a pin, with the default
  // spacing no seperators. If there are errors the compile will
  // be aborted.
  //-------------------------------------------------------
  static void CreateUseqPinsSignalHeader(int line_number, const char* useqpins_name, const char* pin_list);

  //-------------------------------------------------------
  // This method creates a SignalHeader for the current pattern which is named <pat_name>_<scan_name>__sh.
  // Note: AddPinsToScanSubsetPinsSignalHeader() will be used for adding scan pins.
  //       CloseScanSubsetPinsSignalHeader() will be used for final processing of this signal header.
  //-------------------------------------------------------
  static void OpenScanSubsetPinsSignalHeader(int line_number, const char* scan_name);

  //-------------------------------------------------------
  // This method adds pins to scan SignalHeader created by OpenScanSubsetPinsSignalHeader().
  //-------------------------------------------------------
  static void AddPinsToScanSubsetPinsSignalHeader(int line_number, const char* pin_list, int scan_chain_length, const char* fillalias, SignalHeaderScanFillMode fillmode);

  //-------------------------------------------------------
  // This method closes the scan SignalHeader created by OpenScanSubsetPinsSignalHeader().
  //-------------------------------------------------------
  static void CloseScanSubsetPinsSignalHeader(int line_number);

  //-------------------------------------------------------
  // This method sets the DataRatio for the given pins.
  //-------------------------------------------------------
  static void SetPinDataRatio(int line_number, int data_ratio, char* pin_list);

  //-------------------------------------------------------
  // This method sets the PinUsage information for the given pins.
  //-------------------------------------------------------
  static void SetPinUsage(int line_number, const char* pin_list, const char* digital_type);

  //-------------------------------------------------------
  // This method sets the BusUsage information for the given pins.
  //-------------------------------------------------------
  static void SetBusUsage(int line_number, const char* bus_name, const char* pin_list, const int display_radix);

  //-------------------------------------------------------
  // Add a Reference for the specified PinReference.
  //-------------------------------------------------------
  static int AddPinReference (int line_number, UTL_ReferenceType pinref_type, const char* name, const char* pins);

  //-------------------------------------------------------
  // Adds the Specified sync reference to the list in the
  // signal header (currently used for MixedSignal use model only)
  //-------------------------------------------------------
  static int AddSyncRef (int line_number, const char* refname);

  //-------------------------------------------------------
  // Set the type of scan binary data
  //-------------------------------------------------------
  static void SetScanBinaryType (EVP_ScanBinaryType scan_type) { ScanBinaryType = scan_type; }

  //-------------------------------------------------------
  // Return the type of scan binary data contained in the pattern.
  //-------------------------------------------------------
  static EVP_ScanBinaryType GetScanBinaryType() { return ScanBinaryType; }

  //-------------------------------------------------------
  // Sets the flag which tells epc to append the unson (diamond)
  // path to the users path when creating the binary file.
  //-------------------------------------------------------
  static void SetUseUnisonPaths(boolean use_unison_paths) {UseUnisonPaths = use_unison_paths; }

  //-------------------------------------------------------
  // Returns the UseUnisonPaths flag.
  //-------------------------------------------------------
  static boolean GetUseUnisonPathFlag() { return UseUnisonPaths; }

  //-------------------------------------------------------
  // Used for turning subr support on and off during compile
  //-------------------------------------------------------
  static void SetSubrSupported(int val) {  SubrSupported = val; };

  //-------------------------------------------------------
  // Get DigitalType name
  //-------------------------------------------------------
  static char* GetDigitalType() {  return DigitalType; }

  //-------------------------------------------------------
  // Set DigitalType name
  //-------------------------------------------------------
  static void SetDigitalType(char* digital_type) { DigitalType = digital_type; }

  //-------------------------------------------------------
  // Set the EnableGwids flag
  //-------------------------------------------------------
  static void SetGwidsFlag(bool gwids_enabled) { EnableGwids = gwids_enabled; }

  //-------------------------------------------------------
  // Get the EnableGwids flag
  //-------------------------------------------------------
  bool GetGwidsFlag() { return EnableGwids; }

  //-------------------------------------------------------
  // Set the EnablePSelIds flag
  //-------------------------------------------------------
  static void SetPSelIdsFlag(bool psids_enabled) { EnablePSelIds = psids_enabled; }

  //-------------------------------------------------------
  // Get the EnablePSelIds flag
  //-------------------------------------------------------
  bool GetPSelIdsFlag() { return EnablePSelIds; }

  //-------------------------------------------------------
  // Set the Enable Direction Id flag
  //-------------------------------------------------------
  static void SetDirFlag(bool dirids_enabled) { EnableDirIds = dirids_enabled; }

  //-------------------------------------------------------
  // Determine setting of the Direction Id flag
  //-------------------------------------------------------
  bool DirIdsEnabled() { return EnableDirIds; }

  //-------------------------------------------------------
  // Set the SiteConfiguration name for application library search
  //-------------------------------------------------------
  static void SetSiteConfigName(const std::string& location, const std::string& site_config_name);

  //-------------------------------------------------------
  // Get the SiteConfiguration name for application library search
  //-------------------------------------------------------
   static const char* GetSiteConfigName();

  //-------------------------------------------------------
  // Add new SearchPath for application library search
  //-------------------------------------------------------
  static void AddSearchPath(const std::string& new_search_path);

  //-------------------------------------------------------
  // Get the number of search paths
  //-------------------------------------------------------
  static int GetNumSearchPaths();

  //-------------------------------------------------------
  // Get the index SearchPath for application library search
  //-------------------------------------------------------
  static const char* GetSearchPath(int index);

  //-------------------------------------------------------
  // Returns the digital type object for the specified digital
  // type name. This should only be called with valid digital
  // type names.
  //-------------------------------------------------------
  static SACDigital* GetDigitalObj(const std::string digital_type_name) { return DigTypeNameToObj[digital_type_name]; }

  //-------------------------------------------------------
  // Add the entry to the DigTypeNameToObj map
  //-------------------------------------------------------
  static void SetDigitalObj(const std::string digital_type_name, SACDigital* digobj) { DigTypeNameToObj[digital_type_name] = digobj; }


  //-------------------------------------------------------------
  // Adds a new DomainGroup to the TIPattern object.
  //-------------------------------------------------------------
  static void UpdateDomainGroups();

  //-------------------------------------------------------------
  // Add a DomainGroup to the MTDPattern object.
  //-------------------------------------------------------------
  static void AddDomainGroup(int line_number, const char* domain_group_name);

  //-------------------------------------------------------------
  // Adds a DomainDef for the specified domain to the current 
  // DomainGroup.
  //-------------------------------------------------------------
  static void AddDomainDef(int line_number, const char* domain_name, int domain_ratio);

  //-------------------------------------------------------------
  // Sets the PeriodRatio for the current DomainGroup.
  //-------------------------------------------------------------
  static void SetPeriodRatio(int line_number, int period_ratio);

  //-------------------------------------------------------
  // Checks to see if the Domain name specified has been defined by the
  // MTDPattern object.  If not defined, error is giveing and FatalError
  // is set to true to prevent other errors while parsing the Domain.
  //-------------------------------------------------------
  static void CheckDomainName(const char* domain_name);

  //---------------------------------------------------------------------------
  // Resets all the variables needed to begin compiling a new domain. This 
  // includes a partial reset of the TestProg, and any PatternLV related
  // variables updated when compiling a domain. (Each domain is like its own
  // patternlv, all data created is local to it (gwids, wftrefs, gcells, etc.
  //---------------------------------------------------------------------------
  static void BeginDomainCompile();


  //-------------------------------------------------------
  // Finish processing the the Domain, close the session
  // for the current Domains PatternLV object, and prepare
  // objects to compile the next Domain.
  //-------------------------------------------------------
  static void CloseDomain(int line_number, int abort = FALSE);

  //-------------------------------------------------------
  // Returns the full name of the SignalHeader object in the form
  // of  <domain_name>__<pat_name>_<shname>__sh
  //-------------------------------------------------------
  static char* GetFullSignalHeaderName(const char* shname);

  static int GetVectorNum() { return VectorNum; }
    static EVO_TIPattern* GetTIPat() { return TIPat; }


    static void DoNotTranslatePatterns() { TranslatePatterns = false; }

    static void SetUnitTestRevCheckValue(int revCheckVal) { UnitTestRevCheckValue = revCheckVal; }

    static std::map<stgcore::ProgramData::UnisonType, std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>>>& GetSupportObjects() { return SupportObjects;}
private:

  //-------------------------------------------------------
  // Open the WorkSpace to begin the pattern compile.
  //-------------------------------------------------------
  static int OpenWorkSpaceSession(int line_number, const char* sh);



  static int                 FatalError;
  static int                 NumParseErrors;
  static int                 NumTotalErrors;
  static char*               BinaryPath;
  static char*               SourcePath;
  static char*               VectorBuffer;
  static int                 VectorBufferSize;
  static EVO_TIPattern*      TIPat;
  static PatternLV*          PatLV;
  static PatternErrorObject* ErrorObj;
  static UNO_AliasMap*       CurrentDefaultAliasMap;
  static std::vector<UNO_AliasMap*> PerPinAliasMapPtrArray;
  static VirtVPtrArray*      AliasMaps;
  static VirtVPtrArray*      ExtRefs;
  static VirtVPtrArray*      PatMaps;
  static ConstCharPtrArray*  Labels;
  static const char*         MicroInst;
  static ConstCharPtrArray*  PatComments;
  static VIntArray*          CommentTypes;
  static CharPtrArray*       PinNames;
  static int                 NumPins;
  static int                 PinsCreated;

  static std::vector<std::string> PinGroupNames;
  static std::vector<std::string> PinGroupContents;
  static std::vector<std::string> PinGroupLocation;

  static VIntArray*          PinGroupStatus;
  static VIntArray*          PinGroupIdToIndex;
  static int                 NumPinGroups;
  static int                 PinGroupsCreated;
  static VIntArray*          HeaderIds;
  static int                 NumHeaderIds;
  static int                 NumLabels;
  static int                 NumVecComments;
  static char*               DefaultSignalHeader;
  static char*               DefaultWFTRef;
  static char*               DefaultVector;
  static char*               DefaultBackground;
  static char*               DefaultSubsetPins;

  static char*               PatternComment;
  static char*               FileName;
  static char*               ObjectName;
  static int                 VectorNum;
  static int                 VerboseCheck;
  static int                 SessionOpened;
  static int                 ScanPattern;

  static int                 IncrementVecNum;
  static int                 VectorLineNum;
  static int                 MicroInstLineNum;
  static int                 AnonPGNum;
  static yy_psr_dflt_ptr     psr_obj;
  static int                 SecondPass;
  static int                 NumExtRefs;
  static int                 NumPatMaps;
  static int                 CurrentExtRef;
  static int                 ProcessFinishVector;

  static FILE*               DecompFile;

  static VIntArray*          HeaderIdsUsed;
  static int                 NumHeaderIdsUsed;
  static int                 DefaultSignalHeaderChecked;


  static SACTimer               SinglePatTimer;
  static SACTimer               ProgramTimer;
  static int                    CompilingPatternFile;
  static EVf_FileArch           FileArch;
  static int                    IgnorePatternCompileTime;
  static int                    PatStartOffset;
  static char*                  PinList;
  static EVP_ScanBinaryType     ScanBinaryType;
  static boolean                UseUnisonPaths;
  static int                    CurrentSubrDefIndex;
  static boolean                SubrDefined;
  static int                    WholeVectorCommentType;
  static boolean                SubrSupported;
  static char*                  DigitalType;
  static int                    CurrentScanSignalHeaderIndex;
  static bool                   EnableGwids;
  static bool                   EnableDirIds;
  static std::string            SiteConfigName;
  static int                    NumSearchPaths;
  static std::vector<std::string>  SearchPaths;
  static std::map <std::string, SACDigital*> DigTypeNameToObj;
  static bool                   EnablePSelIds;

  static std::vector<DomainGroupDefObj> DomainGroups;
  static std::vector<DomainDefObj>      DomainDefs;
  static std::map<std::string, int>     DomainLookup;

  static int                    CurrentDomainIndex;
  static int                    NumDomainsCompiled;
  static bool                   ProcessedPinUsage;
  static bool                   TranslatePatterns;
  static int                    UnitTestRevCheckValue;
  static bool                   DelayedFatalError;
  static bool                   SyncRefError;
  static std::map<stgcore::ProgramData::UnisonType, std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>>> SupportObjects;
};

// Forward declaration
class AliasMapRow;
class AliasMapGroup;

//===========================================================================
// This class stores the alias map object that was parsed 
// from reading the .evi file.
//===========================================================================
class AliasMap {
public:
  //-------------------------------------------------------
  // Constructor
  //-------------------------------------------------------
    AliasMap(const std::string& name, const std::string& location);

  //-------------------------------------------------------
  // Desturct all the rows
  //-------------------------------------------------------
  ~AliasMap();

  //-------------------------------------------------------
  // Returns the name of the AliasMap object.
  //-------------------------------------------------------
    const char* GetName() const { return alias_map_name.c_str(); }

  //-------------------------------------------------------
  // Returns the name of the file and line where this Alias map was
  // defined.
  //-------------------------------------------------------
    const char* GetLocation() const { return location.c_str(); }

  
// UDIG   //-------------------------------------------------------
// UDIG   // Save the ASCII for the Alias map to the sepcified file.
// UDIG   //-------------------------------------------------------
// UDIG   void SaveAscii(FILE* file);


  //-------------------------------------------------------
  // Add new AliasGroup to the AliasMap.
  //-------------------------------------------------------
  AliasMapGroup* AddNewAliasGroup(const std::string& loc);

  
  //-------------------------------------------------------
  // Return the number of AliasGroups in the alias map object.
  //-------------------------------------------------------
  int GetNumGroups() const;

  //-------------------------------------------------------
  // Get the index'th AliasGroup of the AliasMap.
  //-------------------------------------------------------
  const AliasMapGroup* GetAliasGroup(const int index) const;


private:

  std::string     alias_map_name;
  std::string     location;
  int             num_rows;
  VirtVPtrArray   alias_map_rows;
  vector<AliasMapGroup *> AliasMapGroupPtrArray;

};



// Forward declaration
class AliasMapGroupAliasRow;
class AliasMapGroupScanGroup;

//===========================================================================
// Stores one group of the alias map.
//===========================================================================
class AliasMapGroup {
public:
    //-------------------------------------------------------
    // Construct new alias map group
    //-------------------------------------------------------
    AliasMapGroup(const std::string& loc);

    //-------------------------------------------------------
    // Destruct the alias map group
    //-------------------------------------------------------
    ~AliasMapGroup();

    //-------------------------------------------------------
    // Set the number of data bits for the group
    //-------------------------------------------------------
    void SetNumData(int num_data);

    //-------------------------------------------------------
    // Get the number of data bits of the group
    //-------------------------------------------------------
    int GetNumData() const;

    //-------------------------------------------------------
    // Add a new ScanGroup
    //-------------------------------------------------------
    AliasMapGroupScanGroup* AddScanGroup(const int direction, const int num_scan_group_alias);

    //-------------------------------------------------------
    // Get the number of ScanGroups
    //-------------------------------------------------------
    int GetNumScanGroups() const;

    //-------------------------------------------------------
    // Get the index'th ScanGroups (returns NULL, if invalid index)
    //-------------------------------------------------------
    const AliasMapGroupScanGroup* GetScanGroup(const int index) const;

    //-------------------------------------------------------
    // Get the number of AliasRow
    //-------------------------------------------------------
    int GetNumAliasRows() const;

    //-------------------------------------------------------
    // Get the index'th AliasRow (returns NULL, if invalid index)
    //-------------------------------------------------------
    const AliasMapGroupAliasRow* GetAliasRow(const int index) const;

    //-------------------------------------------------------
    // Add new AliasRow to the group
    //-------------------------------------------------------
    void AddAliasRow(const char* alias, const int data, const int direction, const int source);

    //-------------------------------------------------------
    // Add new reference AliasRow to the group
    //-------------------------------------------------------
    void AddReferenceAliasRow(const char* alias, const char* reg_alias, const int source);

private:
    std::string location;
    int m_num_data;
    std::vector<AliasMapGroupScanGroup *> AliasMapGroupScanGroupPtrArray;
    std::vector<AliasMapGroupAliasRow *> AliasMapGroupAliasRowPtrArray;
};

//===========================================================================
// Stores one ScanGroup row of the AliasMapGroup.
//===========================================================================
//
class AliasMapGroupScanGroup {
public:
    AliasMapGroupScanGroup(const int direction, const int num_scan_group_alias);
    ~AliasMapGroupScanGroup();

    bool SetScanGroupAlias(const int index, const char* scan_alias);

    const int GetDirection() const;
    const int GetNumScanGroupAlias() const;
    const char* GetScanGroupAlias(const int index) const;


private:
    int m_direction;
    int m_num_scan_group_alias;
    char *scan_group_alias;
};

//===========================================================================
// Stores one group alias row of the alias map.
//===========================================================================
class AliasMapGroupAliasRow {
public:
    AliasMapGroupAliasRow(const char *alias, int data, int direction, int source);
    AliasMapGroupAliasRow(const char *alias, const char *ref_alias, int source);
    ~AliasMapGroupAliasRow();

    const char *GetAlias() const;
    const char *GetRefAlias() const;
    const int GetData() const;
    const int GetDirection() const;
    const int GetSource() const;
    const bool IsReferenceAliasRow() const;


private:
    char m_alias[2];
    char m_ref_alias[2];
    int m_data;
    int m_direction;
    int m_source;
    bool m_is_ref_alias;
};

class PatMapRow;
class PatMapSegment;
//===========================================================================
// This class stores the PatternMap object. This is a list
// of the patterns used by the test program.
//===========================================================================
class PatMap {
public:

  //-------------------------------------------------------
  // Constructor
  //-------------------------------------------------------
    PatMap(const std::string& pmap_name, const std::string& source_file, const std::string& loc);

  //-------------------------------------------------------
  // Destructor
  //-------------------------------------------------------
  ~PatMap();

  //-------------------------------------------------------
  // Create a PatMapRow object, put it in the list, and return
  // a pointer to the new object.
  //-------------------------------------------------------
  PatMapRow* InsertRow(const std::string & patname);

  //-------------------------------------------------------
  // Covert the PatMap object to ExtRefs to use for -g and -c
  // modes.
  //-------------------------------------------------------
  bool ConvertToExtRefs(tExtRefMap&, tExtRefMap&);

  //-------------------------------------------------------
  // returns the name of the waveform table object
  //-------------------------------------------------------
    const char* GetName() const { return pmapname.c_str(); }

  //-------------------------------------------------------
  // Returns the number of cells in the cell table
  //-------------------------------------------------------
  int GetNumRows() { return num_rows ; }

  //-------------------------------------------------------
  // Return PatMapRow for the specified index.
  //-------------------------------------------------------
  PatMapRow* GetRow(int index) { return (PatMapRow*)(pmaprows[index].dref()); }

  //-------------------------------------------------------
  //-------------------------------------------------------
    const char* GetParentFileName() { return parent_file_name.c_str(); }

  //-------------------------------------------------------
  //-------------------------------------------------------
  const char* GetDefaultSourcePath() { return def_source_path.c_str(); }

  //-------------------------------------------------------
  //-------------------------------------------------------
  const char* GetDefaultCachePath() { return  def_cache_path.c_str(); }

  //-------------------------------------------------------
  //-------------------------------------------------------
  void SetDefaultSourcePath(const std::string & dsp) { patListDefined =true; def_source_path = dsp; }

  //-------------------------------------------------------
  //-------------------------------------------------------
  void SetDefaultCachePath(const std::string& dcp) { patListDefined =true; def_cache_path = dcp; }

  //-------------------------------------------------------
  //-------------------------------------------------------
  void SetNameSpace(const std::string&  ns) { name_space = ns; }

  //-------------------------------------------------------
  //-------------------------------------------------------
  void SetPatListDefined() { patListDefined =true; }

  void CheckDuplicatePatternList(int line) const;


  //-------------------------------------------------------
  //-------------------------------------------------------
    char* GetCompileTesterType() { return (char*)compile_tester_type.c_str(); }

  friend class PatMapIterator;

private:

  std::string parent_file_name;
  std::string pmapname;
  std::string def_source_path;
  std::string def_cache_path;
  std::string name_space;
  std::string location;
  std::string compile_tester_type;
  VirtVPtrArray pmaprows;
  int num_rows;
  bool  patListDefined;
};

//===========================================================================
// Stores File, SourcePath and CachePath variation for the PatternList sub row.
//===========================================================================
class PatternListSubRow
{
public:
    //-------------------------------------------------------
    // Constructor (to define PatternListSubRow object)
    //-------------------------------------------------------
    PatternListSubRow ();

    //-------------------------------------------------------
    // Destructor, to get rid of the memory it used.
    //-------------------------------------------------------
    ~PatternListSubRow ();

    //-------------------------------------------------------
    // Sets the filename for the PatternListSubRow
    //-------------------------------------------------------
    void PutFile (const std::string& file_arg);

    //-------------------------------------------------------
    // Sets the source path for the PatternListSubRow
    //-------------------------------------------------------
    void PutPath (const std::string& path_arg);

    //-------------------------------------------------------
    // Sets the cache path for the PatternListSubRow
    //-------------------------------------------------------
    void PutCachePath (const std::string& cache_path_arg);

    //-------------------------------------------------------
    // Returns the optional filename for the PatternListSubRow
    //-------------------------------------------------------
    const char* GetFile() const;

    //-------------------------------------------------------
    // Returns the optional source path for the PatternListSubRow
    //-------------------------------------------------------
    const char* GetPath() const;

    //-------------------------------------------------------
    // Returns the optional cache path for the PatternListSubRow
    //-------------------------------------------------------
    const char* GetCachePath() const;

private:
    std::string file;
    std::string path;
    std::string cache_path;
};

//===========================================================================
// stores Pattern Name,  PatternGroup and list of 
// PatternMap segments for each row (pattern) in the PatMap
//===========================================================================
class PatMapRow {
public:
  //-------------------------------------------------------
  // Constructor (to define pattern obj)
  //-------------------------------------------------------
    PatMapRow(const std::string& patname);


  //-------------------------------------------------------
  // Destructor, pins was created by the parser need to get
  // rid of the memory it used.
  //-------------------------------------------------------
  ~PatMapRow();


  //-------------------------------------------------------
  // Returns the Cell Name
  //-------------------------------------------------------
  const char* GetPatternName() { return patname.c_str(); }

  //-------------------------------------------------------
  // Returns the filename for the specified segment_index
  //-------------------------------------------------------
  const char* GetFileName();

  //-------------------------------------------------------
  // Returns the source path for the specified segment_index
  //-------------------------------------------------------
  const char* GetSourcePath();

  //-------------------------------------------------------
  // Returns the cache path for the specified segment_index
  //-------------------------------------------------------
  const char* GetCachePath();

  //-------------------------------------------------------
  // Sets the PatMapRow contains an epxression flag.
  // This means epc needs to ignore this whole row
  //-------------------------------------------------------
  void SetContainsExpr() { contains_expression = TRUE; }


  //-------------------------------------------------------
  // Returns TRUE if the PatMapRow contains an epxression.
  // This means epc needs to ignore this whole row
  //-------------------------------------------------------
  int ContainsExpr() { return contains_expression; }

  //-------------------------------------------------------
  // Sets the filename for the specified segment_index
  //-------------------------------------------------------
  void SetFileName(const std::string& fil_name);

  //-------------------------------------------------------
  // Sets the source path for the specified segment_index
  //-------------------------------------------------------
  void SetSourcePath(const std::string& source_path);

  //-------------------------------------------------------
  // Sets the cache path for the specified segment_index
  //-------------------------------------------------------
  void SetCachePath(const std::string& cache_path);

  //-------------------------------------------------------
  // Add new PatternListSubRow at the end of exisitng SubRows and return its pointer.
  //-------------------------------------------------------
  PatternListSubRow* AddPatternListSubRow();

  //-------------------------------------------------------
  // Return the idx'th PatternListSubRow (Valid idx: 0 <= idx < GetNumPatternListSubRow())
  //-------------------------------------------------------
  PatternListSubRow* GetPatternListSubRow(int idx);

  //-------------------------------------------------------
  // Return the number of SubRows
  //-------------------------------------------------------
  int GetNumPatternListSubRow() const;

private:


  std::string patname;
  std::string file;
  std::string path;
  std::string cache_path;
  int   contains_alias_map;
  int  contains_expression;
  VirtVPtrArray PatternListSubRows;
};



//===========================================================================
// ExtRef: This class stores the contents of the external ref objects
//         the were parsed from the .eva (evo) files.
//===========================================================================

enum ExtRefType {
  EXT_PATTERN,
  EXT_CADENCE,
  EXT_DYNAMIC_LINK,
  EXT_UNIT_TEST_LIB,
  EXT_NONE
};

class ExtRef {
public:

  //-------------------------------------------------------
  // Create an ExternalRef object
  //-------------------------------------------------------
    ExtRef(const std::string& parent_file_name,
	 const std::string& file_name,
	 ExtRefType type = EXT_NONE, 
	 const std::string& path_name  = NULL,
	 const std::string& cache_path = NULL,
	 const std::string& cache = NULL,
	 int compiled = FALSE);

  //-------------------------------------------------------
  // Destruct the object
  //-------------------------------------------------------
  ~ExtRef();
    

    //-------------------------------------------------------
  // Get the type of this external ref
  //-------------------------------------------------------
  ExtRefType GetType () { return Type; }

  //-------------------------------------------------------
  // Get the file name for the external ref.
  //-------------------------------------------------------
  const char* GetFileName() { return FileName.c_str(); }

  //-------------------------------------------------------
  // Get the path name for the external ref.
  //-------------------------------------------------------
  const char* GetPathName() { return PathName.c_str(); }
  
  //-------------------------------------------------------
  // Get the cache path for the external ref.
  //-------------------------------------------------------
  const char* GetCachePath() { return CachePath.c_str(); }

  //-------------------------------------------------------
  // Get the Cache name of the external ref.
  //-------------------------------------------------------
  const char* GetCache() { return Cache.c_str(); }

  const char* GetParentFileName() { return ParentFileName.c_str(); }


  //-------------------------------------------------------
  // Access the compiled flag of the external ref.
  //-------------------------------------------------------
  void SetCompiled(int flag) { Compiled = flag; }
  int  GetCompiled() { return Compiled; }

  friend class ExtRefIterator;

private:
  ExtRefType  Type;
  int Compiled;
  std::string ParentFileName;
  std::string FileName;
  std::string PathName;
  std::string CachePath;
  std::string Cache;
};


//===========================================================================
// Iterator Objects, used to look through lists for PatGroups,
// WFTables, ExtRefs, SignalHeaders, PatternMaps
//===========================================================================


//---------------------------------------------------------------------------
// Iterate through list of ExtRef objects
//---------------------------------------------------------------------------
class ExtRefIterator {
public:

  //-------------------------------------------------------
  //-------------------------------------------------------
  ExtRefIterator(VirtVPtrArray* extref_array): array(extref_array), extref(NULL), index(-1) { }
  
  //-------------------------------------------------------
  //-------------------------------------------------------
  ~ExtRefIterator() {}

  //-------------------------------------------------------
  // Set the iterator to point to the beginning of the list
  //-------------------------------------------------------
  void Reset() { index = -1; extref = NULL;}

  //-------------------------------------------------------
  // Move to next item, returns TRUE if it exists, FALSE if end of list
  //-------------------------------------------------------
  int  Next();

  //-------------------------------------------------------
  // Finds the next Pattern ExtRef which has not been
  // compiled.
  //-------------------------------------------------------
  int SearchForPatNotCompiled();

  //-------------------------------------------------------
  // Return pointer to the current ExtRef
  //-------------------------------------------------------
  ExtRef* GetExtRef() { return extref; }

private:
  VirtVPtrArray* array;
  ExtRef* extref;
  int index;
}
;

//---------------------------------------------------------------------------
// Iterate through list of PatternMap objects
//---------------------------------------------------------------------------
class PatMapIterator {
public:

  //-------------------------------------------------------
  //-------------------------------------------------------
  PatMapIterator(VirtVPtrArray* patmap_array): array(patmap_array), patmap(NULL), index(-1) { }
  
  //-------------------------------------------------------
  //-------------------------------------------------------
  ~PatMapIterator() {}

  //-------------------------------------------------------
  // Set the iterator to point to the beginning of the list
  //-------------------------------------------------------
  void Reset() { index = -1; patmap = NULL;}

  //-------------------------------------------------------
  // Move to next item, returns TRUE if it exists, FALSE if end of list
  //-------------------------------------------------------
  int  Next();

  //-------------------------------------------------------
  // Return pointer to the current PatMap
  //-------------------------------------------------------
  PatMap* GetPatMap() { return patmap; }

private:
  VirtVPtrArray* array;
  PatMap* patmap;
  int index;
}
;


//-------------------------------------------------------
// Parse the specified file, fill in the data container
// as the parsing is done. Returns the number of errors
// found.
//-------------------------------------------------------
int ParseFile(FILE* pattern_file, const char*);


//-------------------------------------------------------
// Get the pgid for the specified pin name. If the pin does
// not exist yet and create_pin is TRUE, create it and return 
// its pgid.
//-------------------------------------------------------
SAC_Pgid GetPgid(const char*, const std::string& location, int create_pin = TRUE);


//-------------------------------------------------------
// Display the error message to the user
//-------------------------------------------------------
void DisplayError(const char* filename,
		  int   linenum,
		  int num_args, 
		  const char* msg,
		  const char* msg1 = NULL,
		  const char* msg2 = NULL,
		  const char* msg3 = NULL,
		  const char* msg4 = NULL);

//-------------------------------------------------------
// Display the error message to the user
//-------------------------------------------------------
void DisplayError(const std::string& location,
		  int num_args, 
		  const char* msg,
		  const char* msg1 = NULL,
		  const char* msg2 = NULL,
		  const char* msg3 = NULL,
		  const char* msg4 = NULL);


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

