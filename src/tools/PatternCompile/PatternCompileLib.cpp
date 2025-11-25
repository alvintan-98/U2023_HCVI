/* Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternCompile.cxx
// Created: Apr 03, 1997
// Description: Contains code for library code for parsing enVision pattern files.
//              This is used by stand alone pattern compiler. 
*/


#include <yy_inpfi.h>
#include <yy_errst.h>

#include <ErrorMgmt.hxx>
#include <PatternCompile.hxx>
#include <pat_yy_err.tbl>
#include <strings.h>
#include <SourceInfo.hxx>
#include <filestuff.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <thread_exception.hxx>

#include "ascii_io/AsciiIO.h"
#include "program_data/Field.h"
#include "program_data/UnisonType.h"
#include "program_data/BaseObject.h"
#include "program_data/AdapterBoard.h"
#include "program_data/PinGroup.h"
#include "program_data/AliasMap.h"

using namespace stgcore;

// initialize the static variables
int                 PatCompile::FatalError = FALSE;
int                 PatCompile::NumParseErrors =0;
int                 PatCompile::NumTotalErrors =0;
char*               PatCompile::SourcePath = NULL;
char*               PatCompile::VectorBuffer = NULL;
int                 PatCompile::VectorBufferSize = 0;
char*               PatCompile::BinaryPath = NULL;
EVO_TIPattern*      PatCompile::TIPat = NULL;
PatternLV*          PatCompile::PatLV = NULL;
PatternErrorObject* PatCompile::ErrorObj = NULL;
UNO_AliasMap*       PatCompile::CurrentDefaultAliasMap = NULL;
std::vector<UNO_AliasMap*> PatCompile::PerPinAliasMapPtrArray;
VirtVPtrArray*      PatCompile::AliasMaps = NULL;
VirtVPtrArray*      PatCompile::ExtRefs = NULL;
VirtVPtrArray*      PatCompile::PatMaps = NULL;
ConstCharPtrArray*  PatCompile::Labels = NULL;
const char*         PatCompile::MicroInst = NULL;
ConstCharPtrArray*  PatCompile::PatComments = NULL;
VIntArray*          PatCompile::CommentTypes = NULL;
CharPtrArray*       PatCompile::PinNames = NULL;
int                 PatCompile::NumPins = 0;
int                 PatCompile::PinsCreated = FALSE;

std::vector<std::string> PatCompile::PinGroupNames;
std::vector<std::string> PatCompile::PinGroupContents;
std::vector<std::string> PatCompile::PinGroupLocation;

VIntArray*          PatCompile::PinGroupStatus = NULL;
VIntArray*          PatCompile::PinGroupIdToIndex = NULL;
int                 PatCompile::NumPinGroups = 0;
int                 PatCompile::PinGroupsCreated = FALSE;
VIntArray*          PatCompile::HeaderIds = NULL;
int                 PatCompile::NumHeaderIds = 0;
int                 PatCompile::NumLabels = 0;
int                 PatCompile::NumVecComments = 0;
char*               PatCompile::DefaultSignalHeader = NULL;
char*               PatCompile::DefaultWFTRef = NULL;
char*               PatCompile::DefaultVector = NULL;
char*               PatCompile::DefaultBackground = NULL;
char*               PatCompile::DefaultSubsetPins = NULL;
char*               PatCompile::PatternComment = NULL;
char*               PatCompile::FileName = NULL;
char*               PatCompile::ObjectName = NULL;
int                 PatCompile::VectorNum =-1;
int                 PatCompile::VerboseCheck = FALSE;
int                 PatCompile::SessionOpened = FALSE;
int                 PatCompile::ScanPattern = FALSE;

int                 PatCompile::IncrementVecNum = TRUE;
int                 PatCompile::VectorLineNum =-1;
int                 PatCompile::MicroInstLineNum =-1;
int                 PatCompile::AnonPGNum = 0;
yy_psr_dflt_ptr     PatCompile::psr_obj = NULL;
int                 PatCompile::SecondPass = FALSE;
int                 PatCompile::NumExtRefs = 0;
int                 PatCompile::CurrentExtRef = 0;
int                 PatCompile::NumPatMaps = 0;
int                 PatCompile::ProcessFinishVector = FALSE;
FILE*               PatCompile::DecompFile = NULL;

VIntArray*          PatCompile::HeaderIdsUsed = NULL;
int                 PatCompile::NumHeaderIdsUsed = 0;
int                 PatCompile::DefaultSignalHeaderChecked = FALSE;

SACTimer            PatCompile::SinglePatTimer;
SACTimer            PatCompile::ProgramTimer;
int                 PatCompile::CompilingPatternFile = FALSE;
EVf_FileArch        PatCompile::FileArch = EVf_Native;
int                 PatCompile::IgnorePatternCompileTime = FALSE;
char*               PatCompile::PinList = NULL;
EVP_ScanBinaryType  PatCompile::ScanBinaryType = EVP_BothBinaries;
boolean             PatCompile::UseUnisonPaths = FALSE;
int                 PatCompile::CurrentSubrDefIndex = -1;
boolean             PatCompile::SubrDefined = FALSE;
int                 PatCompile::WholeVectorCommentType = EV_COMMENT_BEFORE_VECTOR;
boolean             PatCompile::SubrSupported = FALSE;
char*               PatCompile::DigitalType = NULL;
int                 PatCompile::CurrentScanSignalHeaderIndex = -1;
bool                PatCompile::EnableGwids = false;
std::string         PatCompile::SiteConfigName;
int                 PatCompile::NumSearchPaths = 0;
std::vector<std::string>  PatCompile::SearchPaths;
int                 last_set_micro_instr_line_number = -1;
int                 last_set_trigger_instr_line_number = -1;
bool                PatCompile::EnablePSelIds = false;
std::map <std::string, SACDigital*> PatCompile::DigTypeNameToObj;
bool                PatCompile::EnableDirIds = false;
int                 PatCompile::CurrentDomainIndex = -1;
int                 PatCompile::NumDomainsCompiled = 0;
bool                PatCompile::TranslatePatterns = true;
int                 PatCompile::UnitTestRevCheckValue = -1;
bool                PatCompile::DelayedFatalError = false;
bool                PatCompile::SyncRefError = false;

std::vector<DomainGroupDefObj> PatCompile::DomainGroups;
std::vector<DomainDefObj>      PatCompile::DomainDefs;
std::map<std::string, int>     PatCompile::DomainLookup;
bool                           PatCompile::ProcessedPinUsage;
std::map<ProgramData::UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>> PatCompile::SupportObjects;

//map<string, SACDigitalMaker *, less<std::string> > SACDigRegistration;
//vector<SACDigital*> SACDigitals;

extern char decompress_path[80];

// base name of anonymous pin names
const char* AnonPGName = "__EVP_PG_";

char* SetPatCompileErr(const char *file_name);

//===============================================================================
//===============================================================================
// Misc stand alone functions
//===============================================================================
//===============================================================================

//-------------------------------------------------------
// Display the error message to the user
//-------------------------------------------------------
void DisplayError(const char* filename, int   line_number, int num_args, const char* msg, const char* msg1, const char* msg2, const char* msg3, const char* msg4)
{
  if (PatCompile::GetIgnorePatCompileTimeFlag() == FALSE) {
      printf ("\"");
      PatCompile::PrintPath(filename);
      printf (" \"");
      printf ("line %d:\n", line_number);
  }
  else {
      if (PatCompile::GetObjectName())
	  printf ("%s.uno:%d:\n", PatCompile::GetObjectName(), line_number);
      else
	  printf ("%s:%d: ", EV_NS(filename), line_number);
  }
      

  switch (num_args) {
    case 1: printf ("ERROR, %s\n", msg); break;
    case 2: printf ("ERROR, %s%s\n", msg, msg1); break;
    case 3: printf ("ERROR, %s%s%s\n", msg, msg1, msg2); break;
    case 4: printf ("ERROR, %s%s%s%s\n", msg, msg1, msg2, msg3); break;
    case 5: printf ("ERROR, %s%s%s%s%s\n", msg, msg1, msg2, msg3, msg4); break;
  }
  printf ("\n");
  PatCompile::IncNumParseErrors();
}

//-------------------------------------------------------
// Display the error message to the user
//-------------------------------------------------------
void DisplayError(const std::string& location, int num_args, const char* msg, const char* msg1, const char* msg2, const char* msg3, const char* msg4)
{
  int line_number = 0;
  if (PatCompile::GetIgnorePatCompileTimeFlag() == FALSE) {
      printf ("\"");
      printf ("%s", location.c_str());

      //      stringstream location; location << PatCompile::FileName << "[object near line " << line_number << "]";
      

      //      PatCompile::PrintPath(filename);
      printf (" \"");
      //      printf ("line %d:\n", line_number);
      printf("\n");
  }
  else {
      if (PatCompile::GetObjectName())
	  printf ("%s.uno:%d:\n", PatCompile::GetObjectName(), line_number);
      else
	  printf ("%s ", EV_NS(location.c_str()));
  }
      

  switch (num_args) {
    case 1: printf ("ERROR, %s\n", msg); break;
    case 2: printf ("ERROR, %s%s\n", msg, msg1); break;
    case 3: printf ("ERROR, %s%s%s\n", msg, msg1, msg2); break;
    case 4: printf ("ERROR, %s%s%s%s\n", msg, msg1, msg2, msg3); break;
    case 5: printf ("ERROR, %s%s%s%s%s\n", msg, msg1, msg2, msg3, msg4); break;
  }
  printf ("\n");
  PatCompile::IncNumParseErrors();
}



//-------------------------------------------------------
// Parse the specified file, fill in the data container
// as the parsing is done. full_file_nameReturns the number of errors
// found.
//-------------------------------------------------------
int ParseFile (FILE* pattern_file, const char* file_name)
{
    //int                 code;
    yy_inp_file_ptr     file_obj_ptr;
    yy_lex_dflt_ptr     lex_obj_ptr;
    yy_psr_dflt_ptr     psr_obj_ptr;
    yy_symtab_dflt_ptr  symtab_ptr;
    yy_err_dflt_ptr     yy_err_default_obj = NULL;

    // set error processing to process pattern compile parser errors
    char* source_info = NULL;
    source_info = SetPatCompileErr(file_name);

    // create the default error object.
    yy_err_default_obj = new yy_err_dflt_obj(pat_yy_err_tbl, pat_yy_err_tbl_max_);

    file_obj_ptr = new yy_inp_file_obj(yy_err_default_obj);
    assert(file_obj_ptr != NULL);
    int status = file_obj_ptr->yy_inp_use_file(pattern_file, file_name);

    // create a symbol table 
    symtab_ptr = new yy_symtab_dflt_obj();

    // create a lexer 
    lex_obj_ptr = new yy_lex_dflt_obj(file_obj_ptr, symtab_ptr, yy_lex_dflt_obj::yy_lex_class_PatternClass_);

    // create a parser 
    psr_obj_ptr = new yy_psr_dflt_obj(lex_obj_ptr, yy_psr_PatternClass_obj::yy_psr_class_PatternClass_, yy_psr_dflt_obj::yy_psr_dflt_start_);
    PatCompile::SetParserObj(psr_obj_ptr);

    // initialize error reporting info.
    ErrorMgmt errorMgmt("Parse of Unison Pattern file");
    // set error processing to process pattern compile parser errors
    SourceInfo info(source_info);

    // lex and parse the input file 
    /*code =*/ yy_psr(psr_obj_ptr);

    // if the pattern is compressed scan pattern finsh the decompression
    // before closing the file.
    if (PatCompile::GetDecompFilePtr() != NULL) {
        char buff[1024];
        while ((fgets(buff, 1024, pattern_file)) != NULL); 
    }

    yy_err_exit();
    
    // clean up the lexer/parser etc.
    delete psr_obj_ptr;
    delete lex_obj_ptr;

    // clean up the symbol table object
    delete (yy_symtab_dflt_ptr)symtab_ptr;

    file_obj_ptr->yy_inp_close(FALSE);
    delete file_obj_ptr;

    delete yy_err_default_obj;
    return errorMgmt.errorCount();

}



//-------------------------------------------------------------------------------
// Return the information to be passed in error processing process for the
// stand alone pattern compile parsing errors.
//-------------------------------------------------------------------------------

char* SetPatCompileErr(const char *full_file_name) 
{
  char file_name[PATH_MAX];
  static char source[356] = "Expression Processor";

  strcpy(file_name, EV_NS(full_file_name));
  clean_path(file_name);

  strcpy(source, "Unison Pattern Compiler");

  strcat(source,", File :");
  
  //if the full path name is exceeding the buffer limit, display only file name.
  if(strlen(file_name) > 255)
    strcat(source, file_part(file_name));
  else 
    strcat(source,file_name);

  return source;
}

//===========================================================
// Get the pgid for the specified pin name. If the pin does
// not exist yet, create it and return its pgid.
//===========================================================
SAC_Pgid GetPgid(const char* pin_name, const std::string& location, int create_pin)
{
    char separator[256];
    memset (separator, 0, sizeof(separator));
    separator['-'] = 1;
    separator['+'] = 1;
    separator[' '] = 1;
    separator['\t'] = 1;
    separator['\n'] = 1;

    // check to see if the pin_name is a single name or a group of pin
    // names. If it is a group of names create an anonymous pin group
    // name, and the create the pin group
    int name_len = strlen(pin_name);
    int pingroup = FALSE;
    for (int index = 0; index < name_len && pingroup == FALSE; index++) {
        if (separator[pin_name[index]] == TRUE)
            pingroup = TRUE;
    }
  
    SAC_Pgid pgid;
    if (pingroup) {
        char pgname[32];
        sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
        PatCompile::IncAnonPGNum();
        SAC_PinGroup* pin_group  = new SAC_PinGroup(pgname);
        pgid = PatCompile::CreatePinGroup(pin_group, pin_name, location, create_pin);      
        if (pgid.Valid() == FALSE) {
            if (PatCompile::PinGroupsParsed())
                DisplayError(location, 5,"Invalid pin group:", pgname, "(", pin_name, ") invalid separator or incomplete pingroup.");
        }
    }
    else {
        pgid  = SAC_Pgid::NameToPgid(pin_name);
        if (pgid.Valid() == TRUE) {
            // pgid exists, check to see if it is a pin group and the group contents
            // are valid or not.
            if (IS_PGID(pgid)) {
                // get the status of this pin group, if not PinGroupOK return invalid pgid
                int pin_group_index = PatCompile::GroupIDToGroupIndex(pgid);
                if ((PatCompile::GetPinGroupStatus()[pin_group_index] & ~PinGroupPGPinGroup) != PinGroupOK) {
                    if (PatCompile::PinGroupsParsed())
                        PatCompile::DisplayPinGroupErrors();
                    return SAC_Pgid();
                }
            }
        }
    }

    if (pgid.Valid() == FALSE && create_pin) {
        // the pin does not exist yet, create it
        SAC_Pin* ppin = new SAC_Pin(pin_name);
        pgid = ppin->GetPgid();
    }

    return pgid;
}

//=====================================================================================
//=====================================================================================
//  PatCompile Object
//=====================================================================================
//=====================================================================================

//==========================================================
// This class contains the objects needed by the lex/yacc
// parser to compile a pattern file.
//==========================================================

//-------------------------------------------------------
// Constructor for pattern compile object.
//-------------------------------------------------------
PatCompile::
PatCompile()
{
  Reset(TRUE);
}


//-------------------------------------------------------
// Resets compile parameters for next pattern. If parse_includes
// is TRUE, reset will clear the contents of all the objects that
// were parsed from the include files, to prepare for parsing
// new include files. If it is FALSE, Reset will prepare the
// PatCompile object to compile a new pattern using the same
// dependent objects.
//-------------------------------------------------------
void PatCompile::
Reset(int parse_includes)
{
    if (parse_includes) {
        ClearPins();
        ClearPinGroups();

	// destruct the ExtRef objects.
	if (ExtRefs != NULL) {
	    int num_extrefs = ExtRefs->LargestDefined()+1;
	    for (int index = 0; index < num_extrefs; index++) {
		ExtRef* extref = (ExtRef*)(*ExtRefs)[index].dref();
		if (extref != NULL) {
		    delete extref;
		    (*ExtRefs)[index] = NULL;
		}
	    }
	    delete ExtRefs;
	    ExtRefs = NULL;
	}
	NumExtRefs = 0;
	CurrentExtRef = 0;
	
	// destruct the PatMap objects.
	if (PatMaps != NULL) {
	    int num_patmaps = PatMaps->LargestDefined()+1;
	    for (int index = 0; index < num_patmaps; index++) {
		PatMap* extref = (PatMap*)(*PatMaps)[index].dref();
		if (extref != NULL) {
		    delete extref;
		    (*PatMaps)[index] = NULL;
		}
	    }
	    delete PatMaps;
	    PatMaps = NULL;
	}
	NumPatMaps = 0;
	
	if (PinNames != NULL) {
	    int numElements = PinNames->LargestDefined() +1;
	    for (int eindex = 0; eindex < numElements; eindex++) {
		const char* name = (*PinNames)[eindex];
		delete[] name;
	    }

	    delete PinNames;
	    PinNames = NULL;
	}

        PinGroupNames.clear();
        PinGroupContents.clear();
        PinGroupLocation.clear();

	if (PinGroupStatus != NULL) {
	    delete PinGroupStatus;
	    PinGroupStatus = NULL;
	}
	if (PinGroupIdToIndex != NULL) {
	    delete PinGroupIdToIndex;
	    PinGroupIdToIndex = NULL;
	}
	AnonPGNum = 0;
	
        if (DigitalType != NULL) {
            delete[] DigitalType;
            DigitalType = NULL;
        }
        // No need to delete the memory, as it points to identifier
        SiteConfigName.clear();
        SearchPaths.clear();
        NumSearchPaths = 0;
	CompilingPatternFile = FALSE;
    }
    
    
    if (DefaultSignalHeader != NULL) {
	delete[] DefaultSignalHeader;
	DefaultSignalHeader = NULL;
    }
    DefaultSignalHeaderChecked = FALSE;

    if (DefaultSubsetPins != NULL) {
	delete[] DefaultSubsetPins;
	DefaultSubsetPins = NULL;
    }
    
    if (DefaultWFTRef != NULL) {
	delete[] DefaultWFTRef;
	DefaultWFTRef = NULL;
    }
    
    if (DefaultVector != NULL) {
	delete[] DefaultVector;
	DefaultVector = NULL;
    }
    
    if (DefaultBackground != NULL) {
	delete[] DefaultBackground;
	DefaultBackground = NULL;
    }
    
    if (PatternComment != NULL) {
	delete[] PatternComment;
	PatternComment = NULL;
    }


    if (FileName != NULL) {
	delete[] FileName;
	FileName = NULL;
    }
    
    if (ObjectName != NULL) {
	delete[] ObjectName;
	ObjectName = NULL;
    }

    if (VectorBuffer != NULL) {
	delete[] VectorBuffer;
	VectorBuffer = NULL;
	VectorBufferSize = 0;
    }
    // This is a temporary buffer which is required in a particular case in which     
    // all the headers are removed from a  pattern file.This buffer will be eventually 
    // deleted in CreatePatternObj method.
    VectorBuffer = new char[0x2050];
    VectorBufferSize = 0x2050;
    
    if (PinList != NULL) {
	delete[] PinList;
	PinList = NULL;
    }
    
    if (Labels != NULL) {
	delete Labels;
	Labels = NULL;
    }
    NumLabels = 0;
    
    if (HeaderIds != NULL) {
	delete HeaderIds;
	HeaderIds = NULL;
    }
    NumHeaderIds = 0;
    
    if (PatComments != NULL) {
	int numElements = PatComments->LargestDefined() +1;
	for (int eindex = 0; eindex < numElements; eindex++) {
	    const char* name = (*PatComments)[eindex];
	    delete[] name;
	}

	delete PatComments;
	PatComments = NULL;
    }
    
    if (CommentTypes != NULL) {
	delete CommentTypes;
	CommentTypes = NULL;
    }
    
    if (HeaderIdsUsed != NULL) {
	delete HeaderIdsUsed;
	HeaderIdsUsed = NULL;
    }

    delete[] MicroInst;
    DomainGroups.clear();
    DomainDefs.clear();
    DomainLookup.clear();
    SupportObjects.clear();

    EnableGwids = false;
    EnablePSelIds = false;
    EnableDirIds = false;

    NumHeaderIdsUsed = 0;
    FatalError = FALSE;
    NumParseErrors = 0;
    TIPat = NULL;
    PatLV = NULL;
    ErrorObj = NULL;
    MicroInst = NULL;
    PinsCreated = FALSE;
    PinGroupsCreated = FALSE;
    NumVecComments = 0;
    VectorNum =-1;
    VerboseCheck = FALSE;
    SessionOpened = FALSE;
    ScanPattern = FALSE;
    IncrementVecNum = TRUE;
    VectorLineNum = -1;
    MicroInstLineNum = -1;
    psr_obj = NULL;
    ProcessFinishVector = FALSE;
    CurrentSubrDefIndex = -1;
    SubrDefined = FALSE;
    WholeVectorCommentType = EV_COMMENT_BEFORE_VECTOR;
    CurrentDefaultAliasMap = NULL;
    PerPinAliasMapPtrArray.clear();
    last_set_micro_instr_line_number = -1;
    last_set_trigger_instr_line_number = -1;
    CurrentDomainIndex = -1;
    CurrentScanSignalHeaderIndex = -1;
    NumDomainsCompiled = 0;
    ProcessedPinUsage = false;
    DelayedFatalError = false;
    SyncRefError = false;
}

  //-------------------------------------------------------
// Destructor for PatCompile object, cleanup all the
// static variables for the next exeuction of the compile.
//-------------------------------------------------------
PatCompile::
~PatCompile()
{
    Reset(TRUE);
    delete[] BinaryPath;
    BinaryPath = NULL;

    if (AliasMaps != NULL) {
	int numAliasMaps = AliasMaps->LargestDefined() +1;
	for (int ami = 0; ami < numAliasMaps; ami++) {
	    AliasMap* aliasmap = (AliasMap*)((*AliasMaps)[ami].dref());
	    delete aliasmap;
	}
	delete AliasMaps;
	AliasMaps = NULL;
    }

    if (VectorBuffer){
        delete[] VectorBuffer;
        VectorBuffer = NULL;
        VectorBufferSize = 0;
    }
}

//-------------------------------------------------------
// Clears the HeaderId list (deletes and resets to NULL);
//-------------------------------------------------------
void PatCompile::
RemoveHeaderIds()
{
    if (HeaderIds != NULL) {
  delete HeaderIds;
  HeaderIds = NULL;
        NumHeaderIds = 0;
    }
}

//-------------------------------------------------------
// Add a SignalHeader ID to the list of signal headers used
// by this pattern. This is the list of signal headers 
// actually used by this pattern.
//-------------------------------------------------------
void PatCompile::
AddHeaderIdUsed(int headerid)
{
    if (HeaderIdsUsed == NULL) {
    HeaderIdsUsed = new VIntArray(BASE_SHARED_SHMINFO, FALSE, 4, 0);
    }

  (*HeaderIdsUsed)[headerid] = TRUE;
  NumHeaderIdsUsed++;
}

//-------------------------------------------------------
// Clears the HeaderIdUsed list (deletes and resets to NULL);
//-------------------------------------------------------
void PatCompile::
RemoveHeaderIdsUsed()
{
    if (HeaderIdsUsed != NULL) {
  delete HeaderIdsUsed;
  HeaderIdsUsed = NULL;
        NumHeaderIdsUsed = 0;
    }
}

//-------------------------------------------------------
// Returns TRUE if the specified header id has been used
// in the compile, FALSE if not.
//-------------------------------------------------------
int PatCompile::
CheckHeaderIdUsed(int headerid)
{
    int used = FALSE;
    if ((HeaderIdsUsed != NULL) && (headerid < HeaderIdsUsed->GetSize())) {
        used = (*HeaderIdsUsed)[headerid];
    }
    return (used);
}

//-------------------------------------------------------
// Add a Reference for the specified DspControl.
//-------------------------------------------------------
int PatCompile::
AddPinReference (int line_number, UTL_ReferenceType dspref_type, const char* name, const char* pin_list)
{
    if (FatalError == TRUE) return -1;
    int status = 0;
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Pin references encountered before pattern Type is identified. Pin reference is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return -1;
    }
    if (PatLV->GetPatternType().GetPatternContent() != UTL_LOGIC_PAT && PatLV->GetPatternType().GetPatternContent() != UTL_USEQ_PAT) {
        DisplayError(FileName, line_number, 1, "Pin references are NOT supported in current pattern type. Pattern type supporting Pin references are Logic, USeq.");
        DelayedFatalError = true;
        return -1;
    }
    if ((name == NULL) || (name[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Pin Referen Name.");
        DelayedFatalError = true;
        return -1;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        DisplayError(FileName, line_number, 1, "Pin Reference encountered before PinList declaration. Pin Reference is allowed only after the PinList declaration.");
        DelayedFatalError = true;
        return -1;
    }

  int name_len = strlen(name)+1;
  char dsp_ref_pin_names[name_len + 10];
  sprintf (dsp_ref_pin_names, "%s_dsp_pins", name);

  SAC_PinGroup* pin_group  = new SAC_PinGroup(dsp_ref_pin_names);
  stringstream location; location << FileName << "[object near line " << line_number << "]";
  EV_Pgid dspref_pins = PatCompile::CreatePinGroup(pin_group, pin_list, location.str(), FALSE);
    if (dspref_pins.Valid()) {
        status = PatLV->AddPinReference(dspref_type, name, dspref_pins, pin_list);
        if (status != 0) {
            DisplayError(FileName, line_number, 5, "Failed to add Pin Reference '", name,"' for Pins : '", pin_list, "'.");
            DelayedFatalError = true;
            return -1;
        }
    }
    else {
        DisplayError(FileName, line_number, 3, "Invalid Pin Reference Pins : '", pin_list, "'.");
            DelayedFatalError = true;
        return -1;
    }

  return status;
}

//-------------------------------------------------------
// Adds the Specified sync reference to the list in the
// signal header (currently used for MixedSignal use model only)
//-------------------------------------------------------
int PatCompile::
AddSyncRef (int line_number, const char* refname)
{
    if (FatalError == TRUE || SyncRefError == true) return -1;
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Sync Reference encountered before pattern Type is identified. Sync Reference is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        SyncRefError = true;
        return -1;
    }
    if (PatLV->GetPatternType().GetPatternContent() != UTL_LOGIC_PAT) {
        DisplayError(FileName, line_number, 1, "Sync Reference are NOT supported in current pattern type. Pattern type supporting Sync Reference is Logic.");
        DelayedFatalError = true;
        SyncRefError = true;
        return -1;
    }
    if ((refname == NULL) || (refname[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Sync Reference name.");
        SyncRefError = true;
        return -1;
    }
    PatLV->AddTriggerRef(refname);
    return 0;
}

//-------------------------------------------------------
// Add a Pin to the list of pins used by this
// object.
//-------------------------------------------------------
void PatCompile::
AddPin(const std::string& location, const char* pin_name)
{
    if (PatternParseInProgress()) {
        // display error message and stop the parser. epc is compiling and
        // evo that has a PatternGroup definition in it.
        DisplayError(location, 1,"pattern file contains a Loadboard object");
        CleanupAfterError(TRUE);
        return;
    }

    if ((pin_name == NULL) || (pin_name[0] == '\0')) {
        DisplayError(location, 1, "Invalid (Null or Empty) Pin name.");
        CleanupAfterError(TRUE);
        return;
    }

    if (PinNames == NULL) {
        PinNames = new CharPtrArray(BASE_SHARED_SHMINFO);
    }

    for (int pin_index = 0; pin_index < NumPins; pin_index++) {
        if (strcmp(pin_name, (*PinNames)[pin_index]) == 0)
            return;      // Return if pin_name is a duplicate.
    }

    char* npin_name = new char[strlen(pin_name)+1];
    strcpy(npin_name, pin_name);

    (*PinNames)[NumPins] = npin_name;
    NumPins++;
}
//-------------------------------------------------------
// Add a PinGroup to the list of pin_groups used by this
// object.
//-------------------------------------------------------
void PatCompile::
AddPinGroup(const std::string& location, const std::string& group_name, const std::string& group_contents)
{
    if (PatternParseInProgress()) {
        // display error message and stop the parser. epc is compiling and
        // evo that has a PatternGroup definition in it.
        DisplayError(location, 1,"pattern file contains a PinGroup object");
        CleanupAfterError(TRUE);
        return;
    }
    
    if (group_name.empty()) {
        DisplayError(location, 1, "Invalid (Null or Empty) PinGroup name.");
        CleanupAfterError(TRUE);
        return;
    }
    
    if (PinGroupNames.size() == 0) {
        PinGroupIdToIndex = new VIntArray(BASE_SHARED_SHMINFO, -1, 10, 0);
        PinGroupStatus = new VIntArray(BASE_SHARED_SHMINFO, PinGroupOK, 10, 0);
    }
    
    if (FileName == NULL) {
        SetFileName("");
    }
    
    PinGroupNames.push_back(group_name);
    PinGroupContents.push_back(group_contents);
    PinGroupLocation.push_back(location);
    (*PinGroupStatus)[NumPinGroups] = PinGroupOK;
    NumPinGroups++;
}

//===========================================================
// Check to see if the pin group contents contains a function
// call or not. Return TRUE if it does contain a function, 
// FALSE if not
//===========================================================
int PatCompile::
PinGroupContainsFunction(const char* group_contents)
{
    char separator[256];
    memset (separator, 0, sizeof(separator));
    separator['-'] = 1;
    separator['+'] = 1;
    separator[' '] = 1;
    separator['\t'] = 1;
    separator['\n'] = 1;

    char* pren = (char *) index(group_contents,'(');
    if (pren != NULL) {
        // search back from the ( to determine if the previous text is
        // a name of not.

        ptrdiff_t pren_index = reinterpret_cast<uintptr_t>(pren) - reinterpret_cast<uintptr_t>(group_contents)-1;
        intptr_t indx = pren_index;
        for ( indx = pren_index; (group_contents[indx] == ' '|| group_contents[indx] == '\t') && indx > 0; indx--);
        if (indx >= 0 && separator[group_contents[indx]] == FALSE)
            return TRUE;
    }

    return FALSE;
}

//===========================================================
// Return a pgid which represents the specfied name. If the
// name is a pin_group, return the pin group pgid or create
// the pin group and return the groupid.
//===========================================================
SAC_Pgid PatCompile::
GetPinOrGroupPgid(const char* name, const std::string& location, int create_pin)
{
    // get the pgid for this name, if it is a pin group, check to see
    // if the group has been created. If it has not been created yet
    // create it.
    SAC_Pgid pgid = GetPgid(name, location, create_pin);
    if (IS_PGID(pgid)) {
        // name represents a pin group
        SAC_Pgid groupid;
        // check to see if this pin group has been created yet
        int numpins = pgid.NumPins();
        if (numpins == 0) {
            // get the pin group object and contents for this pin group name
            // and create the pin group object. The pin group index is the
            // index in the PinGroupNames, PinGroupContents arrays.
            int pin_group_index = PatCompile::GroupIDToGroupIndex(pgid);
            const char* group_contents = PinGroupContents[pin_group_index].c_str();
            std::string location = PinGroupLocation[pin_group_index];
            SAC_PinGroup* pin_group = pgid.GetPinGroup();

            // If this is a PatternGroup.Pins pin group, return the Pgid
            if (((*PinGroupStatus)[pin_group_index] & PinGroupPGPinGroup) == PinGroupPGPinGroup)
                groupid = pgid;
            else 
                groupid = CreatePinGroup(pin_group, group_contents, location, create_pin);
            if (groupid.Valid() == FALSE) {
                // cannot create a pin group for the specified object group name.
                if (PinGroupContainsFunction(group_contents) == FALSE) {
                    // pin group does not contain a function, it has some other type of 
                    // error condition
                    (*PinGroupStatus)[pin_group_index] |= PinGroupIncomplete;
                }
                else {
                    // pin group <name> is invalid because it contains a function
                    (*PinGroupStatus)[pin_group_index] |= PinGroupContainsFunc;
                }
                return SAC_Pgid();
            }
            pgid = groupid;
        }
    }
    return pgid;
}

//===========================================================
// Create a pin group from a string of pin names 
// separated by + signs.
//===========================================================
SAC_Pgid PatCompile::
CreatePinGroup(SAC_PinGroup* pin_group, const char* pgc, const std::string& location, int create_pin)
{
    if (pgc == NULL)
        return SAC_Pgid();

    const int plus_sign = 1;
    const int minus_sign = 2;
    char separator[256];
    memset (separator, 0, sizeof(separator));
    separator['-'] = 1;
    separator['+'] = 1;
    separator[' '] = 1;
    separator['\t'] = 1;
    separator['\n'] = 1;
    separator['('] = 1;
    separator[')'] = 1;

    char* token = NULL;
    int token_num = 0;
    int index = 0;
    int pgcontents_len = strlen(pgc);
    char* pgcontents = new char[pgcontents_len+1];
    strcpy(pgcontents, pgc);
    int sign_value = 0;
    int start_word = 0;

    // move the pointer (index) to point to the begining of the token
    for (index = 0; separator[pgcontents[index]] && index < pgcontents_len; index++);
    start_word = index;
    while (separator[pgcontents[index]] == FALSE && index < pgcontents_len) {
        // find the end of the token
        for (; separator[pgcontents[index]] == FALSE && index < pgcontents_len; index++);
      
        int end_word = index;
        char* sign = &pgcontents[index];
        int next_sign_value = 0;

        // find the sign for the next operation, and eat up all white space
        // after it.
        while (next_sign_value <= 2 && separator[*sign]) {
            if (*sign == '+') {
                next_sign_value += plus_sign;
                // increment to trap two plus signs (>2)
                if (next_sign_value == 2) next_sign_value++;
            }
            else if (*sign == '-')
                next_sign_value += minus_sign;
            sign++;
            index++;
        }

        // invalid pin group (more than one sign between tokens, or no sign between tokens)
        if (next_sign_value > 2 || (next_sign_value == 0 && *sign != '\0')) {
            // Set the pin group status for this group.
            // The pin group index is the index in the PinGroupNames, 
            // PinGroupContents, etc arrays.
            SAC_Pgid pgid = pin_group->GetPgid();
            int pin_group_index = PatCompile::GroupIDToGroupIndex(pgid);
            // skip setting status flag on alias map entries
            if (pin_group_index >= 0)
                (*PinGroupStatus)[pin_group_index] |= PinGroupContainsInvalidChars;
            delete[] pgcontents;
            return SAC_Pgid();
        }
      
        token = &pgcontents[start_word];
        if (end_word != pgcontents_len)
            pgcontents[end_word] = '\0';

        SAC_Pgid token_pgid = PatCompile::GetPinOrGroupPgid(token, location, create_pin);
        if (token_pgid.Valid() == FALSE) {
            // Error THIS pin group is incomplete because a valid pgid could not
            // be found/created for the token. Set the status for the pin group
            // to incomplete.
            SAC_Pgid pgid = pin_group->GetPgid();
            int pin_group_index = PatCompile::GroupIDToGroupIndex(pgid);
            // skip setting status flag on alias map entries
            if (pin_group_index >= 0) {
                (*PinGroupStatus)[pin_group_index] |= PinGroupIncomplete;
            }
          
            delete[] pgcontents;
            return SAC_Pgid();
        }
        else {
            // the first token is a pin name/group to add, for tokens after that
            // we need to get the sign
            if (token_num > 0) {
                if (sign_value == plus_sign)
                    pin_group->Add(token_pgid);
                else
                    pin_group->Remove(token_pgid);
            }
            else {
                pin_group->Add(token_pgid);
            }
        }

        sign_value = next_sign_value;
        start_word = index;
        token_num++;
    }
  
    delete[] pgcontents;
    return (pin_group->GetPgid());
}

//-------------------------------------------------------
// Creates the pin objects from the list of pin names
// stored in the PatCompile object.
//-------------------------------------------------------
void PatCompile::
ProcessPins()
{
    if (PinsCreated == TRUE) return;

    // create a SAC_PinGroup object for each pin group contained
    // in the PatCompile object. This will make is done so it is
    // possible to distigiush between pin names and pin groups.
    int pin_index = 0;
    for ( pin_index = 0; pin_index < NumPins; pin_index++) {
        const char* pin_name = (*PinNames)[pin_index];
        SAC_Pin* ppin = new SAC_Pin(pin_name);
    }

    PinsCreated = TRUE;
}

//-------------------------------------------------------
// Removes memory used for the pin names and info.
//-------------------------------------------------------
void PatCompile::
ClearPins()
{
    for (int pin_index = 0; pin_index < NumPins; pin_index++) {
        char* pin_name = (*PinNames)[pin_index];
        if (pin_name != NULL) {
            delete[] pin_name;
            (*PinNames)[pin_index] = NULL;
        }
    }

    NumPins = 0;
    PinsCreated = FALSE;
}


//-------------------------------------------------------
// Creates the pin group objects from the list of pin
// group names, and contents stored in the PatCompile object.
//-------------------------------------------------------
void PatCompile::
ProcessPinGroups()
{
    if (PinGroupsCreated == TRUE) return;

    // create a SAC_PinGroup object for each pin group contained
    // in the PatCompile object. This will make is done so it is
    // possible to distigiush between pin names and pin groups.
    int group_index = 0; 
    for ( group_index = 0; group_index < NumPinGroups; group_index++) {
        const char* pgname = PinGroupNames[group_index].c_str();
        SAC_PinGroup* pin_group  = new SAC_PinGroup(pgname);
        SAC_Pgid pgid = pin_group->GetPgid();
        int gindex = PGID_TO_INDEX(pgid);
        (*PinGroupIdToIndex)[gindex] = group_index;
    }

    // now create the pin groups by adding the group contents to
    // the groups
    for (group_index = 0; group_index < NumPinGroups; group_index++) {
        // get a pointer to the pin group object we want to create.
        const char* pgname = PinGroupNames[group_index].c_str();
        SAC_Pgid pgid = SAC_Pgid::NameToPgid(pgname);

        // check to see if this group has been created already
        if (pgid.NumPins() == 0) {
            SAC_PinGroup* pin_group = pgid.GetPinGroup();
          
            const char* group_contents = PinGroupContents[group_index].c_str();
            std::string& location = PinGroupLocation[group_index];
            SAC_Pgid groupid = CreatePinGroup(pin_group, group_contents, location, FALSE);
            if (groupid.Valid() == FALSE) {
                // create all the pin groups, only check status when the pin group is
                // used in an object.
            }
            //      groupid.DebugDump();
        }
    }
    PinGroupsCreated = TRUE;
}

//===========================================================
// Displays error messages for all the pin groups which have
// errors.
//===========================================================
void PatCompile::
DisplayPinGroupErrors()
{
    printf ("Error, the following PinGroups have errors:\n");
    for (int group_index = 0; group_index < NumPinGroups; group_index++) {
        if ((*PinGroupStatus)[group_index] != PinGroupOK) {
            const char* group_name = PinGroupNames[group_index].c_str();
            printf ("  %s -", group_name);
            int num_error_types = 0;
            if (((*PinGroupStatus)[group_index] & PinGroupContainsFunc)) {
                printf (" Contains a Function");
                num_error_types++;
            }
            if (((*PinGroupStatus)[group_index] & PinGroupIncomplete)) {
                if (num_error_types > 0)
                    printf (", ");
                printf (" Is incomplete");
                num_error_types++;
            }
            if (((*PinGroupStatus)[group_index] & PinGroupContainsInvalidChars)) {
                if (num_error_types > 0)
                    printf (", ");
                printf (" Contains invalid separators");
                num_error_types++;
            }
            printf ("\n");
        }
    }
  
    printf ("\n");
}


//-------------------------------------------------------
// Removes memory used for the pin_group name and contents.
//-------------------------------------------------------
void PatCompile::
ClearPinGroups()
{
    PinGroupNames.clear();
    PinGroupContents.clear();
    PinGroupLocation.clear();
    NumPinGroups = 0;
    PinGroupsCreated = FALSE;
}

//-------------------------------------------------------
// Store the file name of the file currenly being parsed.
// This name include the path and file name to the .uno
// file.
//-------------------------------------------------------
void PatCompile::
SetFileName(const char* filename)
{
    if (FileName != NULL) {
        delete[] FileName;
        FileName = NULL;
    }

    if (filename != NULL) {
  int filenamelen = strlen(filename);
  FileName = new char[filenamelen+1];
  strcpy(FileName, filename);
}
}

  //-------------------------------------------------------
// Return the file name of the file currently being parsed.
// This is used by error messages in the lex/parser.
//-------------------------------------------------------
const char* PatCompile::
GetFileName()
{
  return FileName;
}

//-------------------------------------------------------
// Store the object name of the pattern being parsed.
//-------------------------------------------------------
void PatCompile::
SetObjectName(const char* object_name)
{
    if (ObjectName != NULL) {
        delete[] ObjectName;
        ObjectName = NULL;
    }

    if (object_name != NULL) {
        int object_name_len = strlen(object_name);
        ObjectName = new char[object_name_len+1];
        strcpy(ObjectName, object_name);
    }
}

//-------------------------------------------------------
// Return the object name of the pattern currently being parsed.
//-------------------------------------------------------
const char* PatCompile::
GetObjectName()
{
    return ObjectName;
}

//-------------------------------------------------------
// Prints the path name passed in, removes excess slashes
// and ./.
//-------------------------------------------------------
void PatCompile::
PrintPath(const char* path)
{
    if (path != NULL) {
        int path_len = strlen(path);
        char* good_path  = new char [path_len+1];
        strcpy(good_path, path);
        clean_path(good_path);
        printf ("%s", good_path);
        delete[] good_path;
        good_path = NULL;
    }
}

//-------------------------------------------------------
// Sets the DefaultSignalHeader data member
//-------------------------------------------------------
void PatCompile::
SetDefaultHeader(int line_number, const char* default_sh)
{
    if (FatalError == TRUE) return;

    delete [] DefaultSignalHeader;
    int namelen = strlen(default_sh);
    DefaultSignalHeader = new char[namelen+1];
    strcpy(DefaultSignalHeader, default_sh);
    // Note: OpenWorkSpaceSession() puts the DefaultSignalHeader to PatternLV
}


//-------------------------------------------------------
// Sets the DefaultSubsetPins data member
//-------------------------------------------------------
void PatCompile::
SetDefaultSubsetPins(int line_number, const char* default_ss)
{
    if (FatalError == TRUE) return;

    delete [] DefaultSubsetPins;
    int namelen = strlen(default_ss);
    DefaultSubsetPins = new char[namelen+1];
    strcpy(DefaultSubsetPins, default_ss);
}

//-------------------------------------------------------
// Sets the DefaultWFTRef data member
//-------------------------------------------------------
void PatCompile::
SetDefaultWFTRef(int line_number, const char* default_wftref)
{
    if (FatalError == TRUE) return;

    int namelen = strlen(default_wftref);
    DefaultWFTRef = new char[namelen+1];
    strcpy(DefaultWFTRef, default_wftref);
    // Note: OpenWorkSpaceSession() puts the DefaultWFTRef to PatternLV
}

//-------------------------------------------------------
// Sets the DefaultVector data member
//-------------------------------------------------------
void PatCompile::
SetDefaultVector(int line_number, const char* default_vector)
{
    if (FatalError == TRUE) return;
    if (DefaultVector != NULL)
	delete[] DefaultVector;

    int namelen = strlen(default_vector);
    DefaultVector = new char[namelen+1];
    strcpy(DefaultVector, default_vector);
    // Note: OpenWorkSpaceSession() puts the DefaultVector to PatternLV
}

//-------------------------------------------------------
// Sets the DefaultBackground data member
//-------------------------------------------------------
void PatCompile::
SetDefaultBackground(int line_number, const char* default_background)
{
    if (FatalError == TRUE) return;
    if (DefaultBackground != NULL) {
        DisplayError(FileName, line_number, 1,"Only single Default Background Vector is allowed per pattern.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Default Background Vector is encountered before pattern Type is identified. Default Background Vector is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (PatLV->GetPatternType().GetPatternContent() != UTL_SCAN_PAT) {
        DisplayError(FileName, line_number, 1, "Default Background vector are NOT supported in current pattern type. Pattern type supporting Default Background vector is Scan.");
        DelayedFatalError = true;
        return;
    }
    int namelen = strlen(default_background);
    DefaultBackground = new char[namelen+1];
    strcpy(DefaultBackground, default_background);
    // Note: OpenWorkSpaceSession() puts the DefaultBackground to PatternLV
}

//-------------------------------------------------------
// Set the Background Vector String
//-------------------------------------------------------
void PatCompile::
SetBackgroundVector(int line_number, const char* vector_data, const char* background_id)  
{
    if (FatalError == TRUE) return;
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Background vector encountered before pattern Type is identified. Background vector is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (PatLV->GetPatternType().GetPatternContent() != UTL_SCAN_PAT) {
        DisplayError(FileName, line_number, 1, "Background vector are NOT supported in current pattern type. Pattern type supporting Background vector is Scan.");
        DelayedFatalError = true;
        return;
    }
    if ((background_id == NULL) || (background_id[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Background name.");
        DelayedFatalError = true;
        return;
    }

  int status = PatLV->SetBackgroundString(vector_data, background_id);
  if (status != 0) {
      int abort = ErrorObj->DisplayErrorMsg(0);
      delete PatLV;
      PatLV = NULL;
      DelayedFatalError = true;
      IncNumParseErrors();
      return;
  }
}

//-------------------------------------------------------
// Set the comment for the Whole pattern (the AddComment
// method below adds comments for individual vectors).
//-------------------------------------------------------
void PatCompile::
SetPatternComment (int line_number, char* patcomment)
{
    if (FatalError == TRUE) { delete[] patcomment; return; }
    // Only single pattern comment is allowed per pattern.

    if (PatternComment != NULL) {
        // PatternComment already exists, delete the old one to prevent memory leak
        // Last Comment found is used.
	delete[] PatternComment;
    }
    
    // Save the pattern comment. It get loaded to TIPattern as part of PatCompile::ClosePattern()
    PatCompile::PatternComment = patcomment;
}



//-------------------------------------------------------
// Sets the VerboseAlias check flag
//-------------------------------------------------------
void PatCompile::
SetVerboseCheckFlag(int verbose_check)
{
  VerboseCheck = verbose_check;
}

//-------------------------------------------------------
// Sets the pathname to the directory which contains the
// source files to be compilied. Returns -1 if the path
// does not exist, and 0 if it does.
//-------------------------------------------------------
int PatCompile::
SetSourcePath(const char* source_path)
{
    int status = 0;
    const char* resolved_source_path = source_path;

    // check to make sure the path exists;
    if (FileExists(source_path) == FALSE) {
        // try and resolve the path with ResolveObjectFile
        resolved_source_path = ResolveObjectFile("", source_path, FALSE, "./");

        if (resolved_source_path == NULL) {
            fprintf (stderr, "Error, cannot execute the compile, the source path specifed (");
            PrintPath(source_path);
            fprintf(stderr,") does not exist\n");
            return status;
        }
    }
  
    if (SourcePath) {
        delete[] SourcePath;
        SourcePath = NULL;
    }

    int source_pathname_len = strlen(resolved_source_path);
    SourcePath = new char[source_pathname_len+1];
    strcpy(SourcePath, resolved_source_path);
    return status;
}

//-------------------------------------------------------
// Returns the pathname to the directory which contains the
// source files to be compilied. 
//-------------------------------------------------------
const char* PatCompile::
GetSourcePath()
{
  return SourcePath;
}

//-------------------------------------------------------
// Create the directory for the cache files
//-------------------------------------------------------
void PatCompile::
CreateDirPath(const char* cache_path)
{
  const char* resolved_cache_path = ResolveObjectFile("", cache_path, FALSE, "./");
  int cache_path_len = strlen(resolved_cache_path);
  char* cmd = new char[cache_path_len + 10];
  sprintf(cmd,"mkdir -p %s", resolved_cache_path);
  system( cmd ); // run command
  delete[] cmd;
    cmd = NULL;
}

//-------------------------------------------------------
// Sets the pathname to the directory that the binary
// (.upf) files will be placed. Returns -1 if the path
// does not exist, and 0 if it does.
//-------------------------------------------------------
int PatCompile::
SetBinaryPath(const char* binary_path)
{
    int status = 0;

    // check to make sure the path exists;
    if (FileExists(binary_path) == FALSE) {
        if (binary_path != NULL) {
            CreateDirPath(binary_path);
        }
    }
  
    if (BinaryPath) {
        delete[] BinaryPath;
        BinaryPath = NULL;
    }

    int binary_pathname_len = strlen(binary_path);
    BinaryPath = new char[binary_pathname_len+1];
    strcpy(BinaryPath, binary_path);
    return status;
}

//-------------------------------------------------------
// Returns TRUE if the file is a compresed file. If it
// is a compressed file, the comptype parameter will contain
// the type of compression used.
//-------------------------------------------------------
int PatCompile::
CompressedFile(const char* filename, SAPCompressionType& comptype)
{
  FILE* file = fopen(filename, "r");
  if (file == NULL) return FALSE;
  char buffer[10];
  
  //read the first 2 bytes of the file to determine if the file
  // is compressed (see help magic) for file format info.
  int bytes_read = fread (buffer, 1, 2, file);
  fclose(file);

  comptype = SAPC_NotSupported;
    if (buffer[0] == '\037') {
      if (buffer[1] == '\235')
        comptype = SAPC_Compress;
      else if (buffer[1] == '\213')
        comptype = SAPC_GZip;
    }

  return (comptype != SAPC_NotSupported);
}

//-------------------------------------------------------
// Uncompresses the source file, and returns the path to the
// uncompressed file (the uncompressed file will be placed
// in the /tmp directory).
//-------------------------------------------------------
FILE* PatCompile::
UncompressFile(const char* source_file, SAPCompressionType comptype)
{
  char command[PATH_MAX];
  switch (comptype) {
  case SAPC_GZip:
    sprintf (command, "gzip -cd %s", source_file);
    break;
  case SAPC_Compress:
    sprintf (command, "uncompress -c %s", source_file);
    break;
  }

  FILE* uncompressed_file = popen(command, "r");
    if (uncompressed_file == NULL) {
      printf ("Unable to uncompress file ");
      PrintPath(source_file);
      printf ("\n");
      perror("Error");
    }

  return uncompressed_file;
}


//-------------------------------------------------------
// Returns true if the upf EVf_Revision evision is than the
// EVf_Revision of the upc binary.
//-------------------------------------------------------
bool PatCompile::
PatternRevLessThanBuild(const char* filename)
{
    if (filename == NULL) return false;

    bool different_revs = false;
    // get the PathName, the file name without the extension, filename contains
    // the complete resolved path to the epf file (ie.,  /net/genesis/tel/stuff/file.upf )

    int recompile = FALSE;
    std::string pathname(filename);
    
    char* pathname_str = (char*)pathname.c_str();
    char* slash_ptr = (char *) rindex (pathname_str,'/');
    char* dot_ptr = (char *) rindex(pathname_str, '.');
    if (slash_ptr == NULL || dot_ptr == NULL) return false;

    char* file_name = &slash_ptr[1];
    *slash_ptr = '\0';
    *dot_ptr = '\0';
    
    int file_execmode_bits = 0;
    int requested_execmode_bits = 0;
    
    // open the epf file and check to see which load variation are
    // contained in it.
    
    EVf_FlexFile* fileptr = new EVf_FlexFile(FileArch); 
    if (fileptr == NULL) return false;
    
    // set the path to the flex file
    fileptr->SetDirName(pathname_str); 
    
    // open the flex file
    EVf_FlexToc* file_toc = fileptr->OpenFile(EVf_ReadOnly, file_name, PatternLV::GetExtS()); 
    if (fileptr->GetFileMajorRevision() < fileptr->GetReleaseMajorRev())
	different_revs = true;
    if (file_toc == NULL) {
        delete fileptr;
        return different_revs;
    }

	
    fileptr->CloseFile();
    delete fileptr;

    return different_revs;
}


//-------------------------------------------------------
// Check the date/time stamps of the .uno and .upf files
// to see if a recompile is required. Returns TRUE if 
// time stamp of .uno is newer than time stamp of .upf.
//-------------------------------------------------------
int PatCompile::
RecompileRequired(const char* filename, int& epf_has_write_rights)
{
  char* epf_filename;
  char* filename_ptr;
  int recompile = FALSE;

  int filename_len = strlen(filename)+1;
  char* epfile = new char[filename_len+1];
  strcpy(epfile, filename);
  filename_ptr = epfile;

  // strip of the leading path if it exists;
  int sindex = 0;
  for (sindex = filename_len -1; sindex > 0 && epfile[sindex] != '/'; sindex--);
  if (epfile[sindex] == '/')
      filename_ptr = &epfile[sindex+1];

  // strip the file name extension(s) if there is one
  char* ext = index(filename_ptr, '.');
  if (ext != NULL)
      *ext = '\0';
      
  int epfile_len = strlen(filename_ptr);
    if (BinaryPath != NULL) {
      // create the full path to the epf file by concatinating the
      // binary path name and the file name of the .upf file.
      int pathname_len = strlen(BinaryPath) + 2;
      epf_filename = new char[pathname_len + epfile_len + 6];

      sprintf(epf_filename, "%s/%s%s", BinaryPath, filename_ptr, PatternLV::GetExtS());
    }
    else {
      // create the file name from the base file name with .upf extension
      epf_filename = new char[epfile_len + 5];
      strcpy(epf_filename, filename_ptr);
      strcat(epf_filename, PatternLV::GetExtS());
      filename_ptr = epf_filename;
    }
  delete[] epfile;

  // resolve the $TESTER environment variables in the path
  const char* resolved_epffile = ResolveObjectFile("", epf_filename, FALSE, "./");
  const char* resolved_filename = ResolveObjectFile("", filename, FALSE, "./");

  struct stat64 cache_buf, ascii_buf;
  time_t cache_time_stamp = 0;
  time_t ascii_time_stamp = 0;

  if (stat64(resolved_epffile, &cache_buf) != -1)
    cache_time_stamp = cache_buf.st_mtime;

   if (stat64(resolved_filename, &ascii_buf) != -1)
     ascii_time_stamp = ascii_buf.st_mtime;

   if (cache_time_stamp >= ascii_time_stamp)
     recompile = FALSE;
   else
     recompile = TRUE;

    if (recompile) {
        if (cache_time_stamp != 0) {
	     // if ascii and epf exist, check epf for right writes.
	     epf_has_write_rights = FileHasWriteRights(resolved_epffile);  
            if (epf_has_write_rights == FALSE) {
		 // abort recompile give permission error message
		 recompile = FALSE;
		 DisplayError(resolved_epffile, -1, 1, "unable to recompile, upf does not have write permissions");
	       }
	   }
     }

    if (recompile == false)
	// upf is older than uno, check to see if we need to recompile because
	// the upf file revision is  less than the build EVf_Revision
	recompile = PatternRevLessThanBuild(epf_filename);

  delete[] epf_filename;
  return recompile;
}


//-------------------------------------------------------
// Set the Alias map to be used for this pattern.
//-------------------------------------------------------
void PatCompile::
SetPatternDefaultAliasMap(int line_number, const char* aliasmap)
{

    if (FatalError == TRUE) return;

    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Default AliasMap encountered before pattern Type is identified. Default AliasMap is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (PatCompile::CurrentDefaultAliasMap != NULL) {
        // Error: Multiple Default AliasMap declaration found. Expecting single Default AliasMap.
        DisplayError(FileName, line_number, 1, "Multiple Default AliasMap declaration found. Expecting single Default AliasMap.");
        DelayedFatalError = true;
        return;
    }

    PatCompile::CurrentDefaultAliasMap = (UNO_AliasMap *) TR_FindSymbol (aliasmap, EV_ALIAS_MAP);
    if (PatCompile::CurrentDefaultAliasMap == NULL) {
        // Error: Default pattern AliasMap '<alias_map_name>' not found.
        DisplayError(FileName, line_number, 3, "Default pattern AliasMap '", aliasmap, "' not found.");
        DelayedFatalError = true;
        return;
    }
    // Update the default alias map into the PatternLV
    PatLV->SetDefaultAliasMapName(aliasmap);
}

//-------------------------------------------------------
// Set the Alias map to be used for given pins within this pattern.
//-------------------------------------------------------
void PatCompile::
SetPatternPinAliasMap(int line_number, const char* aliasmap, const char* pin_list)
{
    if (FatalError == TRUE) return;
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Pin specific AliasMap encountered before pattern Type is identified. Pin specific AliasMap is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    UNO_AliasMap* PinSpecificAliasMap = (UNO_AliasMap *) TR_FindSymbol (aliasmap, EV_ALIAS_MAP);
    if (PinSpecificAliasMap == NULL) {
        // Error: Pin specific AliasMap '<alias_map_name>' not found.
        DisplayError(FileName, line_number, 3, "Pin specific AliasMap '", aliasmap, "' not found.");
        DelayedFatalError = true;
        return;
    }
    char pgname[32];
    sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
    PatCompile::IncAnonPGNum();
    SAC_PinGroup* anon_pg = new SAC_PinGroup(pgname);
    stringstream location; location << FileName << "[object near line " << line_number << "]";
    EV_Pgid aliasmap_pins = PatCompile::CreatePinGroup (anon_pg, pin_list, location.str(), FALSE);
    if (aliasmap_pins.Valid() == false) {
        // Error: Invalid PinList '<pin_list>' usage detected for Pin specific AliasMap '<alias_map_name>'.
        DisplayError(FileName, line_number, 5, "Invalid PinList '", pin_list, "' usage detected for Pin specific AliasMap '", aliasmap, "'.");
        DelayedFatalError = true;
        return;
    }
    // Set the PinSpecificAliasMap in PerPinAliasMapPtrArray for aliasmap_pins.
    int num_pins = 0;
    int* pins = aliasmap_pins.GetPinList (num_pins);
    for (int pin_index = 0; pin_index < num_pins; pin_index++) {
        int ipin = pins[pin_index];
        if (PerPinAliasMapPtrArray.size () <= ipin) {
            PerPinAliasMapPtrArray.resize (ipin + 1, NULL);
        }
        if (PerPinAliasMapPtrArray[ipin] != NULL) {
            // Error: Redeclaration of Pin specific AliasMap detected for pin '<pin_name>'.
            DisplayError(FileName, line_number, 3, "Redeclaration of Pin specific AliasMap detected for pin '", EV_Pgid(ipin).GetName(), "'.");
            DelayedFatalError = true;
            return;
        }
        PerPinAliasMapPtrArray[ipin] = PinSpecificAliasMap;
    }
    // Update the pin alias map into the PatternLV
    int numPinAliasMapRecs = PatLV->GetNumPinAliasMapRecords();
    PatLV->SetPinAliasMapName (numPinAliasMapRecs, aliasmap);
    PatLV->SetPinAliasMapPins (numPinAliasMapRecs, pin_list);
    PatLV->SetPinAliasMapPgids (numPinAliasMapRecs, aliasmap_pins);
}

//-------------------------------------------------------
// This method creates a SignalHeader for the current pattern
// which is named <PatternName>__sh, and contains the specified
// pins. Each element will be created as a pin, with the default
// spacing no seperators. If there are errors the compile will
// be aborted.
//-------------------------------------------------------
void PatCompile::
CreateSignalHeader(int line_number, const char* pin_list)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) PinList. PinList must have one or more pins.");
        CleanupAfterError(TRUE);
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "PinList encountered before pattern Type is identified. PinList is allowed only after a pattern Type declaration.");
        CleanupAfterError(TRUE);
        return;
    }
  
    // get the file name without the extension
    int filename_len = strlen(FileName)+1;
    char* filename = new char[filename_len];
    strcpy(filename, FileName);
    char* filename_ptr = filename;

    // strip of the leading path if it exists;
    int sindex = filename_len -1;
    for ( sindex = filename_len -1; sindex > 0 && filename[sindex] != '/'; sindex--);

    if (filename[sindex] == '/')
        filename_ptr = &filename[sindex+1];

    // strip the file name extension if there is one
    char* ext = index(filename_ptr, '.');

    if (ext != NULL)
        *ext = '\0';

    const char* name = (ObjectName != NULL) ? ObjectName : filename_ptr;
    int name_len = strlen(name) + 1;
    char* header_name = GetFullSignalHeaderName("PinList");
    int header_name_len = (header_name != NULL) ? strlen(header_name) : 0;
    char* pin_list_pgid_name = new char [header_name_len + 4];
    sprintf (pin_list_pgid_name, "%s_pg", header_name);
    SAC_PinGroup* pin_group  = new SAC_PinGroup(pin_list_pgid_name);
    delete [] pin_list_pgid_name;
    delete [] filename;

    stringstream location; location << FileName << "[object near line " << line_number << "]";
    EV_Pgid pin_list_pgid = PatCompile::CreatePinGroup(pin_group, pin_list, location.str(), FALSE);

    if (!pin_list_pgid.Valid()) {
        DisplayError(FileName, line_number, 3, "Invalid PinList : '", pin_list, "'");
        CleanupAfterError(TRUE);
        return;
    }

    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();

    // Add PinList Info.

    if (pinSupDataPtr != NULL) {
        pinSupDataPtr->SetFileName(FileName);
        pinSupDataPtr->SetDefaultPinList(pin_list);
        pinSupDataPtr->SetDefaultPinListPgid(pin_list_pgid);
        pinSupDataPtr->SetDefaultPinListLineNumber(line_number);

        if (!pinSupDataPtr->ResyncPinListData(CurrentDomainIndex)) {
	    IncNumParseErrors();
            CleanupAfterError(TRUE);
            return;
        }

        // make this SignalHeader the default heade
        SetDefaultHeader(line_number, header_name);
    }

}


char* PatCompile::GetFullSignalHeaderName(const char* name) 
{
    static char headerName[1024];
    headerName[0] = '\0';
    const char *pat_name = TIPat->GetName();
    const char* domain_name = PatLV->GetDomainName();
    int domain_name_len = (domain_name != NULL) ? strlen(domain_name) : 0;
    int header_name_len = strlen(pat_name) + 1 + strlen(name) + domain_name_len+ 5;
    if (domain_name_len > 0)
        sprintf (headerName, "%s__%s_%s__sh", domain_name, pat_name, name);
    else
        sprintf (headerName, "%s_%s__sh", pat_name, name);
    return headerName;
}


//-------------------------------------------------------
// This method creates a SignalHeader for the current pattern
// which is named <pat_name>_<DefSubsetPins>__sh, and contains the specified
// pins. Each element will be created as a pin, with the default
// spacing no seperators. If there are errors the compile will
// be aborted.
//-------------------------------------------------------
void PatCompile::CreateDefaultSubsetPinsSignalHeader(int line_number, const char* pin_list)
{
    CreateSubsetPinsSignalHeader(line_number, DefSubsetPinsName, pin_list, true);
}


//-------------------------------------------------------
// This method creates a SignalHeader for the current pattern
// which is named <pat_name>_<subsetpins_name>__sh, and contains the specified
// pins. Each element will be created as a pin, with the default
// spacing no seperators. If there are errors the compile will
// be aborted.
//-------------------------------------------------------
void PatCompile::CreateSubsetPinsSignalHeader(int line_number, const char* subsetpins_name, const char* pin_list, bool defaultSS)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        if (defaultSS == false)
            DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) SubsetPins. SubsetPins must have one or more pins.");
        else
            DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Default SubsetPins. Default SubsetPins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        if (defaultSS == false)
            DisplayError(FileName, line_number, 1, "SubsetPins encountered before pattern Type is identified. SubsetPins is allowed only after a pattern Type declaration.");
        else
            DisplayError(FileName, line_number, 1, "Default SubsetPins encountered before pattern Type is identified. Default SubsetPins is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        if (defaultSS == false)
            DisplayError(FileName, line_number, 1, "SubsetPins encountered before PinList declaration. SubsetPins is allowed only after the PinList declaration.");
        else
            DisplayError(FileName, line_number, 1, "Default SubsetPins encountered before PinList declaration. Default SubsetPins is allowed only after the PinList declaration.");
        DelayedFatalError = true;
        return;
    }

    if (PatLV->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) {
        if (defaultSS == false)
            DisplayError(FileName, line_number, 1, "SubsetPins are NOT supported in USeq patterns.");
        else
            DisplayError(FileName, line_number, 1, "Default SubsetPins are NOT supported in USeq patterns.");
        DelayedFatalError = true;
        return;
    }


    char* header_name = GetFullSignalHeaderName(subsetpins_name);
    int header_name_len = (header_name != NULL) ? strlen(header_name) : 0;
    EVO_SignalHeader* duplicate_header = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER);
    if (duplicate_header != NULL) {
        if (defaultSS == false)
            DisplayError(FileName, line_number, 1, "Redeclaration of SubsetPins encountered. SubsetPins names needs to be unique.");
        else
            DisplayError(FileName, line_number, 1, "Redeclaration of Default SubsetPins encountered. Default SubsetPins can only be used once.");
        DelayedFatalError = true;
        return;
    }

    char* pin_list_pgid_name = new char [header_name_len + 4];
    sprintf (pin_list_pgid_name, "%s_pg", header_name);
    SAC_PinGroup* pin_group  = new SAC_PinGroup(pin_list_pgid_name);
    delete [] pin_list_pgid_name;

    stringstream location; location << FileName << "[object near line " << line_number << "]";
    EV_Pgid pin_list_pgid = PatCompile::CreatePinGroup(pin_group, pin_list, location.str(), FALSE);

    if (!pin_list_pgid.Valid()) {
        if (defaultSS == false)
            DisplayError(FileName, line_number, 3, "Invalid SubsetPins : '", EV_NS(pin_list), "'");
        else
            DisplayError(FileName, line_number, 3, "Invalid Default SubsetPins : '", EV_NS(pin_list), "'");
        DelayedFatalError = true;
        return;
    }

    // Use PinSupportData to create the SubsetPins Header

    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();

    if (pinSupDataPtr != NULL) {
        const char* default_pin_list = pinSupDataPtr->GetDefaultPinList();
        EV_Pgid default_pin_list_pgid = pinSupDataPtr->GetDefaultPinListPgid();

        if (!default_pin_list_pgid.Valid()) {
            // Note: DefaultSignalHeader is created by the PinList declaration
            if (defaultSS == false)
                DisplayError(FileName, line_number, 1, "SubsetPins encountered before PinList declaration. SubsetPins is allowed only after the PinList declaration.");
            else
                DisplayError(FileName, line_number, 1, "Default SubsetPins encountered before PinList declaration. Default SubsetPins is allowed only after the PinList declaration.");
            DelayedFatalError = true;
            return;
        }

        if (!(pin_list_pgid <= default_pin_list_pgid)) { //  Subset_pin_list must be an improper subset of pin_list
            if (defaultSS == false)
                DisplayError(FileName, line_number, 5, "Invalid SubsetPins: '", EV_NS(pin_list), "' is not a subset of PinList: '", EV_NS(default_pin_list), "'.");
            else
                DisplayError(FileName, line_number, 5, "Invalid Default SubsetPins: '", EV_NS(pin_list), "' is not a subset of PinList: '", EV_NS(default_pin_list), "'.");
            DelayedFatalError = true;
            return;
        }

        int index = pinSupDataPtr->GetNumSubsetPins();
        pinSupDataPtr->SetSubsetPinName(index, subsetpins_name);
        pinSupDataPtr->SetSubsetPinPins(index, pin_list);
        pinSupDataPtr->SetSubsetPinPgid(index, pin_list_pgid);
        pinSupDataPtr->SetSubsetPinLineNumber(index, line_number);

        if (!pinSupDataPtr->ResyncPinListData(CurrentDomainIndex)) {
	    IncNumParseErrors();
            CleanupAfterError(TRUE);
            return;
        }
        if (defaultSS) {
            SetDefaultSubsetPins(line_number,header_name);
        }
    }
}


//-------------------------------------------------------
// This method creates a SignalHeader for the current pattern
// which is named <pat_name>_<useqpins_name>__sh, and contains the specified
// pins. Each element will be created as a pin, with the default
// spacing no seperators. If there are errors the compile will
// be aborted.
//-------------------------------------------------------
void PatCompile::CreateUseqPinsSignalHeader(int line_number, const char* useqpins_name, const char* pin_list)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) USeqPins. UseqPins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "USeqPins encountered before pattern Type is identified. USeqPins is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        DisplayError(FileName, line_number, 1, "USeqPins encountered before PinList declaration. USeqPins is allowed only after the PinList declaration.");
        DelayedFatalError = true;
        return;
    }

    if (PatLV->GetPatternType().GetPatternContent() != UTL_USEQ_PAT) {
        DisplayError(FileName, line_number, 1, "USeqPins are NOT supported in current pattern type. USeqPins are only supported in pattern type USeq.");
        DelayedFatalError = true;
        return;
    }


    char* header_name = GetFullSignalHeaderName(useqpins_name);
    int header_name_len = (header_name != NULL) ? strlen(header_name) : 0;
    EVO_SignalHeader* duplicate_header = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER);
    if (duplicate_header != NULL) {
        DisplayError(FileName, line_number, 1, "Redeclaration of USeqPins encountered. USeqPins names needs to be unique.");
        DelayedFatalError = true;
        return;
    }

    char* pin_list_pgid_name = new char [header_name_len + 4];
    sprintf (pin_list_pgid_name, "%s_pg", header_name);
    SAC_PinGroup* pin_group  = new SAC_PinGroup(pin_list_pgid_name);
    delete [] pin_list_pgid_name;

    stringstream location; location << FileName << "[object near line " << line_number << "]";
    EV_Pgid pin_list_pgid = PatCompile::CreatePinGroup(pin_group, pin_list, location.str(), FALSE);

    if (!pin_list_pgid.Valid()) {
        DisplayError(FileName, line_number, 3, "Invalid USeqPins : '", EV_NS(pin_list), "'");
        DelayedFatalError = true;
        return;
    }

    // Use PinSupportData to create the UseqPins Header

    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();

    if (pinSupDataPtr != NULL) {
        const char* default_pin_list = pinSupDataPtr->GetDefaultPinList();
        EV_Pgid default_pin_list_pgid = pinSupDataPtr->GetDefaultPinListPgid();

        if (!default_pin_list_pgid.Valid()) {
            // Note: DefaultSignalHeader is created by the PinList declaration
            DisplayError(FileName, line_number, 1, "USeqPins encountered before PinList declaration. USeqPins is allowed only after the PinList declaration.");
            DelayedFatalError = true;
            return;
        }

        if (!(pin_list_pgid <= default_pin_list_pgid)) { //  Subset_pin_list must be an improper subset of pin_list
            DisplayError(FileName, line_number, 5, "Invalid USeqPins: '", EV_NS(pin_list), "' is not a subset of PinList: '", EV_NS(default_pin_list), "'.");
            DelayedFatalError = true;
            return;
        }

        int index = pinSupDataPtr->GetNumSubsetPins();
        pinSupDataPtr->SetSubsetPinName(index, useqpins_name);
        pinSupDataPtr->SetSubsetPinPins(index, pin_list);
        pinSupDataPtr->SetSubsetPinPgid(index, pin_list_pgid);
        pinSupDataPtr->SetSubsetPinLineNumber(index, line_number);

        if (!pinSupDataPtr->ResyncPinListData(CurrentDomainIndex)) {
	    IncNumParseErrors();
            DelayedFatalError = true;
            return;
        }
    }
}



//-------------------------------------------------------
// This method creates a SignalHeader for the current pattern which is named <pat_name>_<scan_name>__sh.
// Note: AddPinsToScanSubsetPinsSignalHeader() will be used for adding scan pins.
//       CloseScanSubsetPinsSignalHeader() will be used for final processing of this signal header.
//-------------------------------------------------------
void PatCompile::
OpenScanSubsetPinsSignalHeader(int line_number, const char* scan_name)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Scan name declaration encountered before pattern Type is identified. Scan name is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (PatLV->GetPatternType().GetPatternContent() != UTL_SCAN_PAT) {
        DisplayError(FileName, line_number, 1, "Scan name declaration is NOT supported in current pattern type. Pattern type supporting Scan name declaration is Scan.");
        DelayedFatalError = true;
        return;
    }

    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();
    if (pinSupDataPtr != NULL) {
        const char* default_pin_list = pinSupDataPtr->GetDefaultPinList();
        EV_Pgid default_pin_list_pgid = pinSupDataPtr->GetDefaultPinListPgid();

        if (!default_pin_list_pgid.Valid()) {
            // Note: DefaultSignalHeader is created by the PinList declaration
            DisplayError(FileName, line_number, 1, "Scan name declaration encountered before PinList declaration. Scan name is allowed only after the PinList declaration.");
            DelayedFatalError = true;
            return;
        }
    }

    char* header_name = GetFullSignalHeaderName(scan_name);
    EVO_SignalHeader* duplicate_header = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER);
    if (duplicate_header != NULL) {
        DisplayError(FileName, line_number, 1, "Redeclaration of Scan name encountered. Scan names needs to be unique.");
        DelayedFatalError = true;
        return;
    }


    // add the Scan SignalHeader name to Pattern for save/load
    EVP_ScanSupportData* scan_support = PatLV->AllocateScanSupportData();
    if (scan_support != NULL) {
        int scan_subset_record_index = scan_support->GetNumScanSubsetRecords();
        CurrentScanSignalHeaderIndex = scan_subset_record_index;
        // fprintf(stderr, "----SetScanSubsetRecordName(scan_subset_record_index= %d, scan_name= %s)----\n", scan_subset_record_index, scan_name);
        scan_support->SetScanSubsetRecordName(scan_subset_record_index, scan_name);
        scan_support->SetScanSubsetPinLineNumber(scan_subset_record_index, line_number);
    }
}

//-------------------------------------------------------
// This method adds pins to scan SignalHeader created by OpenScanSubsetPinsSignalHeader().
//-------------------------------------------------------
void PatCompile::
AddPinsToScanSubsetPinsSignalHeader(int line_number, const char* pin_list, int scan_chain_length, const char* fillalias, SignalHeaderScanFillMode fillmode)
{
    if (CurrentScanSignalHeaderIndex == -1) {
        DisplayError(FileName, line_number, 1, "Missing Scan name declaration. Scan name declaration is needed before adding Scan pins.");
        DelayedFatalError = true;
        return;
    }
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Scan pins. Scan pins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Scan pins encountered before pattern Type is identified. Scan pins is allowed only after a pattern Type declaration.");
        return;
    }

    char pgname[32];
    sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
    PatCompile::IncAnonPGNum();
    SAC_PinGroup* anon_pg  = new SAC_PinGroup(pgname);
    stringstream location; location << FileName << "[object near line " << line_number << "]";
    SAC_Pgid scan_pgid = PatCompile::CreatePinGroup(anon_pg, pin_list, location.str(), FALSE);

    if (scan_pgid.Valid()) {
        EVP_ScanSupportData* scan_support = PatLV->AllocateScanSupportData();
        if (scan_support != NULL) {
            int scan_subset_record_index = CurrentScanSignalHeaderIndex;
            int scan_subset_sub_record_index = scan_support->GetNumScanSubsetPinRecords(scan_subset_record_index);
            // fprintf(stderr, "----SetScanSubsetPinRecord...(scan_subset_record_index= %d, scan_subset_sub_record_index= %d, pin_list= %s, scan_chain_length= %d, fillmode= %d, fillalias= %s)----\n", scan_subset_record_index, scan_subset_sub_record_index, EV_NS(pin_list), scan_chain_length, fillmode, EV_NS(fillalias));
            scan_support->SetScanSubsetPinPgid(scan_subset_record_index, scan_subset_sub_record_index, scan_pgid);
            scan_support->SetScanSubsetPinRecordPins(scan_subset_record_index, scan_subset_sub_record_index, pin_list);
            scan_support->SetScanSubsetPinRecordLength(scan_subset_record_index, scan_subset_sub_record_index, scan_chain_length);
            scan_support->SetScanSubsetPinRecordFillMode(scan_subset_record_index, scan_subset_sub_record_index, fillmode);
            scan_support->SetScanSubsetPinRecordFillAlias(scan_subset_record_index, scan_subset_sub_record_index, fillalias);
        }
    }
    else {
        DisplayError(FileName, line_number, 3, "Invalid Scan Pins : '", pin_list, "'");
        DelayedFatalError = true;
        return;
    }
}

//-------------------------------------------------------
// This method closes the scan SignalHeader created by OpenScanSubsetPinsSignalHeader().
//-------------------------------------------------------
void PatCompile::
CloseScanSubsetPinsSignalHeader(int line_number)
{
    if (CurrentScanSignalHeaderIndex == -1) {
        DisplayError(FileName, line_number, 1, "Missing Scan name declaration. Scan name declaration is needed before adding Scan pins.");
        DelayedFatalError = true;
        return;
    }

    // add only the pattern scan subset signal header to the object.

    EVP_ScanSupportData* scanSupDataPtr = PatLV->AllocateScanSupportData();
    bool status = false;
    if (scanSupDataPtr != NULL) {
        int scan_subset_record_index = scanSupDataPtr->GetNumScanSubsetRecords();
        if (scanSupDataPtr->ResyncScanSignalHeaders(CurrentDomainIndex) == false) {
	    IncNumParseErrors();
            DelayedFatalError = true;
            return;
        }
    }

    CurrentScanSignalHeaderIndex = -1;
}

//-------------------------------------------------------
// This method sets the DataRatio for the given pins.
//-------------------------------------------------------
void PatCompile::
SetPinDataRatio(int line_number, int data_ratio, char* pin_list)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if (data_ratio <= 0) {
        DisplayError(FileName, line_number, 1, "DataRatio value is invalid. DataRatio value must be a positive counting integer.");
        DelayedFatalError = true;
        return;
    }
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) DataRatio pins. DataRatio pins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "DataRatio encountered before pattern Type is identified. DataRatio is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        DisplayError(FileName, line_number, 1, "DataRatio encountered before PinList declaration. DataRatio is allowed only after the PinList declaration.");
        DelayedFatalError = true;
        return;
    }

    char pgname[32];
    sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
    PatCompile::IncAnonPGNum();
    SAC_PinGroup* anon_pg  = new SAC_PinGroup(pgname);
    stringstream location; location << FileName << "[object near line " << line_number << "]";
    SAC_Pgid anon_groupid = PatCompile::CreatePinGroup(anon_pg, pin_list, location.str(), FALSE);
    if (anon_groupid.Valid()) {
        // add the DataRatio text string
        EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();
        if (pinSupDataPtr != NULL) {
	    EV_Pgid default_pin_list_pgid = pinSupDataPtr->GetDefaultPinListPgid();
	    if (default_pin_list_pgid.Valid() && !(anon_groupid <= default_pin_list_pgid)) { //  anon_groupid must be an improper subset of default_pin_list_pgid
		DisplayError(FileName, line_number, 5, "Invalid DataRatio pins: '", EV_NS(pin_list), "' is not a subset of PinList: '", EV_NS(pinSupDataPtr->GetDefaultPinList()), "'.");
                DelayedFatalError = true;
		return;
	    }

            int data_ratio_index = pinSupDataPtr->GetNumDataRatios();
            pinSupDataPtr->SetDataRatioValue(data_ratio_index, data_ratio);
            pinSupDataPtr->SetDataRatioPins(data_ratio_index, pin_list);
            pinSupDataPtr->SetDataRatioPgid(data_ratio_index, anon_groupid);
        }
    }
    else {
        DisplayError(FileName, line_number, 3, "Invalid DataRatio pins : '", pin_list, "'");
        DelayedFatalError = true;
    }
}

//-------------------------------------------------------
// This method sets the PinUsage information for the given pins.
//-------------------------------------------------------
void PatCompile::
SetPinUsage(int line_number, const char* pin_list, const char* digital_type)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) PinUsage pins. PinUsage pins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }

    bool invalid_digital_type = false;
    EVD_SymbolLookup* digtype_lookup = NULL;
    std::string dig_typenames_error;
    if ((digital_type == NULL) || (digital_type[0] == '\0')) {
        invalid_digital_type = true;
        dig_typenames_error = "Invalid (Null or Empty) DigitalType. Valid DigitalTypes are: ";
    }
    else {
        // check for a valid digital type 
        digtype_lookup = SAC_TestProg::GetDigitalIdLookup();
        if (digtype_lookup != NULL) {
            if (digtype_lookup->Find(digital_type).Valid() == false) {
                invalid_digital_type = true;
                std::string dig_typenames;
                dig_typenames_error = "Invalid DigitalType '";
                dig_typenames_error += digital_type;
                dig_typenames_error += "' Valid DigitalTypes are: ";
            }
        }

    }

    if (invalid_digital_type == true) {
        int num_digtypes = digtype_lookup->IndexAllocated();
        for (int index = 0; index < num_digtypes; index++) {
            const char* digtypename = digtype_lookup->GetName(index);
            dig_typenames_error += digtypename;
            if (index < num_digtypes-1)
                dig_typenames_error += ", ";
        }
        dig_typenames_error += ".";
        DisplayError(FileName, line_number, 1, dig_typenames_error.c_str());
        DelayedFatalError = true;
        return;
    }

    std::string dig_type_name = digital_type;
    SACDigital* digobj = PatCompile::GetDigitalObj(dig_type_name);
    if (digobj != NULL) {
        if (digobj->GwidsEnabled())
            PatCompile::SetGwidsFlag(TRUE);
        if (digobj->PSelIdsEnabled())
            PatCompile::SetPSelIdsFlag(TRUE);
        if (digobj->DirIdsEnabled())
            PatCompile::SetDirFlag(TRUE);
    }
    

    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "PinUsage encountered before pattern Type is identified. PinUsage is allowed only after a pattern Type declaration.");
        CleanupAfterError(TRUE);
        return;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        DisplayError(FileName, line_number, 1, "PinUsage encountered before PinList declaration. PinUsage is allowed only after the PinList declaration.");
        CleanupAfterError(TRUE);
        return;
    }

    char pgname[32];
    sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
    PatCompile::IncAnonPGNum();
    SAC_PinGroup* anon_pg  = new SAC_PinGroup(pgname);
    stringstream location; location << FileName << "[object near line " << line_number << "]";
    SAC_Pgid anon_groupid = PatCompile::CreatePinGroup(anon_pg, pin_list, location.str(), FALSE);
    if (anon_groupid.Valid()) {
        // add the PinUsage text string
        EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();
        if (pinSupDataPtr != NULL) {
	    EV_Pgid default_pin_list_pgid = pinSupDataPtr->GetDefaultPinListPgid();
	    if (default_pin_list_pgid.Valid() && !(anon_groupid <= default_pin_list_pgid)) { //  anon_groupid must be an improper subset of default_pin_list_pgid
		DisplayError(FileName, line_number, 5, "Invalid PinUsage: '", EV_NS(pin_list), "' is not a subset of PinList: '", EV_NS(pinSupDataPtr->GetDefaultPinList()), "'.");
                DelayedFatalError = true;
		return;
	    }

            int pin_usage_index = pinSupDataPtr->GetNumPinUsages();
            pinSupDataPtr->SetPinUsageDigitalType(pin_usage_index, digital_type);
            pinSupDataPtr->SetPinUsagePins(pin_usage_index, pin_list);
            pinSupDataPtr->SetPinUsagePgid(pin_usage_index, anon_groupid);
        }
    }
    else {
        DisplayError(FileName, line_number, 3, "Invalid PinUsage pins : '", pin_list, "'");
        CleanupAfterError(TRUE);
    }
    ProcessedPinUsage = true;
}

//-------------------------------------------------------
// This method sets the BusUsage information for the given pins.
//-------------------------------------------------------
void PatCompile::
SetBusUsage(int line_number, const char* bus_name, const char* pin_list, const int display_radix)
{
    if (FatalError == TRUE) return;
    int status = 0;
    if ((pin_list == NULL) || (pin_list[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Bus pins. Bus pins must have one or more pins.");
        DelayedFatalError = true;
        return;
    }
    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Bus encountered before pattern Type is identified. Bus is allowed only after a pattern Type declaration.");
        DelayedFatalError = true;
        return;
    }
    if (DefaultSignalHeader == NULL) {
        // Note: DefaultSignalHeader is created by the PinList declaration
        DisplayError(FileName, line_number, 1, "Bus encountered before PinList declaration. Bus is allowed only after the PinList declaration.");
        DelayedFatalError = true;
        return;
    }

    char pgname[32];
    sprintf (pgname, "%s%d", AnonPGName, PatCompile::GetAnonPGNum());
    PatCompile::IncAnonPGNum();
    SAC_PinGroup* anon_pg  = new SAC_PinGroup(pgname);
    stringstream location; location << FileName << "[object near line " << line_number << "]";
    SAC_Pgid anon_groupid = PatCompile::CreatePinGroup(anon_pg, pin_list, location.str(), FALSE);

    if (!anon_groupid.Valid()) {
        DisplayError(FileName, line_number, 3, "Invalid Bus pins : '", EV_NS(pin_list), "'");
        DelayedFatalError = true;
        return;
    }

    // add the BusUsage text string
    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();

    if (pinSupDataPtr != NULL) {
        int bus_usage_index = pinSupDataPtr->GetNumBuses();
        pinSupDataPtr->SetBusName(bus_usage_index, bus_name);
        pinSupDataPtr->SetBusPins(bus_usage_index, pin_list);
        pinSupDataPtr->SetBusPgid(bus_usage_index, anon_groupid);
        pinSupDataPtr->SetBusRadix(bus_usage_index, display_radix);

        if (!pinSupDataPtr->ValidateBus(bus_usage_index))
            DelayedFatalError = true;
    }
}

//-------------------------------------------------------
// Resizes the VectorBuffer and Returns pointer to the 
// the buffer.
//-------------------------------------------------------
char* PatCompile::
ResizeVectorBuffer(int new_size)
{
    if (VectorBuffer != NULL) {
        delete[] VectorBuffer;
        VectorBuffer = NULL;
        VectorBufferSize = 0;
    }
  VectorBufferSize = new_size*2;
  VectorBuffer = new char[VectorBufferSize];
  return VectorBuffer;
}

//-------------------------------------------------------
// Create the TIPattern object
//-------------------------------------------------------
void PatCompile::
CreatePatternObj(int line_number)
{
    char* filename = NULL;
    char* filename_ptr = NULL;
    char* pathname = NULL;

  int ScanVector = FALSE;
  int buffer_size = PatternLV::GetMaxVectorStringSize(ScanVector);
    VectorBuffer = PatCompile::ResizeVectorBuffer (buffer_size);

  // get the file name without the extension
  int filename_len = strlen(FileName)+1;
  filename = new char[filename_len];
  strcpy(filename, FileName);
  filename_ptr = filename;

  // strip of the leading path if it exists;
  int sindex = filename_len -1; 
  for ( sindex = filename_len -1; sindex > 0 && filename[sindex] != '/'; sindex--);
  if (filename[sindex] == '/')
      filename_ptr = &filename[sindex+1];

  // strip the file name extension if there is one
  char* ext = index(filename_ptr, '.');
  if (ext != NULL)
    *ext = '\0';

  // pathname defaults to "./"
  int pathname_len = 3;
  if (BinaryPath != NULL)
    pathname_len = strlen(BinaryPath) + 2;
  pathname = new char[pathname_len];

  if (BinaryPath != NULL)
    sprintf(pathname, "%s/", BinaryPath);
  else
    strcpy(pathname, "./");
  
  // create the label array obect
  Labels = new ConstCharPtrArray(BASE_SHARED_SHMINFO);

  // create the pattern comments array object
  PatComments = new ConstCharPtrArray(BASE_SHARED_SHMINFO);
  CommentTypes = new VIntArray(BASE_SHARED_SHMINFO, -1, 4, 0);

  printf ("Compiling ");
  if (PatCompile::IgnorePatternCompileTime == FALSE)
      PrintPath(FileName);
  else
      printf ("%s\n", filename_ptr);
  printf("\n");

  // file name is the name of the source file without the extension
  // pathname is the path to the binary file
  TIPat = new EVO_TIPattern ((ObjectName != NULL) ? ObjectName : filename_ptr); 
  TIPat->SetFileNames(filename_ptr, pathname);
  TIPat->EnableErrorLog();
  TIPat->SetFileArch(FileArch);
  TIPat->SetUnitTestRevCheckValue(UnitTestRevCheckValue);

  ErrorObj = (PatternErrorObject*)TIPat->GetErrorObject();
  delete[] pathname;
  
  int status = 0;
  
  TIPat->SetGenericPatternFlag(TRUE);
  delete[] filename;
}


//-------------------------------------------------------
// Add a Domain and Create the PatternLV object for the doamin
// with the specified pattern type.
//-------------------------------------------------------
void PatCompile::
AddDomainPatternLV(int line_number, EV_PatternType& pat_type)
{

    NumDomainsCompiled++;
    TIPat->EnableFlexFileSharing();
    if (pat_type.GetPatternContent() == UTL_SCAN_PAT) {
        PatCompile::SetScanFlag();
    }
    else {
        PatCompile::ResetScanFlag();
    }

    int num_domains = DomainDefs.size();
    if (PatLV != NULL && num_domains == 0 ) {
        DisplayError(FileName, line_number, 1, "Multiple declaration of pattern Type is identified. Only single pattern Type declaration is allowed.");
        DelayedFatalError = true;
        return;
    }



  int DomainId = TIPat->GetDomainId(CurrentDomainIndex);
  EVP_DigitalId dig_type(DigitalType);
  pat_type.SetDigitalType(dig_type);
  

  // Create new patternlv object and return pointer to it.
    PatLV = TIPat->AddLoadVariationI(EVf_Create, CurrentDomainIndex, pat_type, CurrentDomainIndex);
    if (PatLV == NULL) {
        DisplayError(FileName, line_number, 1, "Failed to create pattern load variation.");
        CleanupAfterError(TRUE);
        return;
  }

  // tell the pattern object the type of compression to use for writing pin data.
  PatLV->SetScanBinaryType(ScanBinaryType);
  PatLV->SetDomainId(DomainId);

  if (VerboseCheck)
    PatLV->Verbose();

  // initialize the EVO xref object
  PatLV->InitEVOXref();
}

//-------------------------------------------------------------
// Add a DomainGroup to the MTDPattern object.
//-------------------------------------------------------------
void PatCompile::
AddDomainGroup(int line_number, const char* domain_group_name)
{
    DomainGroupDefObj domain_group;
    domain_group.DomainGroupName = domain_group_name;
    DomainGroups.push_back(domain_group);
    int num_domain_group = DomainGroups.size();
    if (num_domain_group == 1) {
	// This is the first domain group of a MTD pattern, setup the Gwid, Psel, Dirid
	// flags based on the installed digital types.

	list<void *>::iterator itr;

	vector<SACDigital*>::iterator digIter;
	for (digIter = SACDigitals.begin(); digIter != SACDigitals.end(); digIter++) {
	    SACDigital* digobj = *digIter;
	    if (digobj->GwidsEnabled())
		PatCompile::SetGwidsFlag(TRUE);
	    if (digobj->PSelIdsEnabled())
		PatCompile::SetPSelIdsFlag(TRUE);
	    if (digobj->DirIdsEnabled())
		PatCompile::SetDirFlag(TRUE);
	}
    }
}

//-------------------------------------------------------------
// Sets the PeriodRatio for the current DomainGroup.
//-------------------------------------------------------------
void PatCompile::
SetPeriodRatio(int line_number, int period_ratio)
{
    // set the period_ratio into the domain group.
    int domain_group_index = DomainGroups.size() -1;
    if (domain_group_index >= 0) {
        DomainGroupDefObj& domain_group = DomainGroups[domain_group_index];
        domain_group.PeriodRatio =  period_ratio;
    }
}

//-------------------------------------------------------------
// Adds a new DomainGroup to the TIPattern object.
//-------------------------------------------------------------
void PatCompile::
UpdateDomainGroups()
{
    std::vector<DomainGroupDefObj>::iterator domain_group_iter;
    for (domain_group_iter = DomainGroups.begin(); domain_group_iter != DomainGroups.end(); domain_group_iter++) {
        DomainGroupDefObj& domain_group = *domain_group_iter;
        TIPat->AddDomainGroup(domain_group.DomainGroupName.c_str(), domain_group.PeriodRatio, domain_group.DomainIndexes);
    }
}


//-------------------------------------------------------------
// Adds a DomainDef for the specified domain.
//-------------------------------------------------------------
void PatCompile::
AddDomainDef(int line_number, const char* domain_name, int domain_ratio)
{
    DomainDefObj domain_def;
    domain_def.DomainName = domain_name;
    domain_def.DomainRatio = domain_ratio;
    DomainDefs.push_back(domain_def);
    int num_domains = DomainDefs.size();
    TIPat->AddDomain(domain_name, domain_ratio, num_domains);
    DomainLookup[domain_name] = num_domains;

    // add the domain index into the domain group.
    int domain_group_index = DomainGroups.size() -1;
    if (domain_group_index >= 0) {
        DomainGroupDefObj& domain_group = DomainGroups[domain_group_index];
        domain_group.DomainIndexes.push_back(num_domains-1);
    }

}


//-------------------------------------------------------
// Checks to see if the Domain name specified has been defined by the
// MTDPattern object.  If not defined, error is giveing and FatalError
// is set to true to prevent other errors while parsing the Domain.
//-------------------------------------------------------
void PatCompile::
CheckDomainName(const char* domain_name)
{
    if (domain_name == NULL) {
        // this is not a multi domain pattern just call AddDomain to update the
        // DomainId and DomainIndex
        TIPat->AddDomain("__DFSEG__", 1, 0);
        CurrentDomainIndex = 0;
    }
    else {
        // this is a multi time domain pattern, check Dmain name and make sure it has already
        // been defined.

        std::map<std::string, int>::iterator  domain_it = DomainLookup.find(domain_name);
        if (domain_it == DomainLookup.end()) {
            printf (" Domain %s is not defined in DomainGroups cannot compile the domain\n", domain_name);
            IncNumParseErrors();
	    CleanupAfterError(TRUE);
            FatalError = true;
        }
        else {
            int DomainId = domain_it->second;
            CurrentDomainIndex = TIPat->GetDomainIndex(DomainId);
            BeginDomainCompile();
            SAC_PatternGroup* group = SAC_TestProg::GetPatternGroup(CurrentDomainIndex);
            group->BeginDomainCompile(CurrentDomainIndex, DomainId);

            SAC_PatternGroup* domain_pins_pg = SAC_TestProg::GetPatternGroup(0);
            domain_pins_pg->AddDomain(CurrentDomainIndex, DomainId);
        }
    }
}


//---------------------------------------------------------------------------
// Resets all the variables needed to begin compiling a new domain. This 
// includes a partial reset of the TestProg, and any PatternLV related
// variables updated when compiling a domain. (Each domain is like its own
// patternlv, all data created is local to it (gwids, wftrefs, gcells, etc.
//---------------------------------------------------------------------------
void PatCompile::
BeginDomainCompile()
{
    
    int num_domains = DomainDefs.size();
    SAC_TestProg::StartDomainCompile(CurrentDomainIndex, num_domains);

    if (Labels != NULL) {
        delete Labels;
        Labels = NULL;
    }
    NumLabels = 0;
    MicroInst = NULL;

    if (PatComments != NULL) {
        delete PatComments;
        PatComments = NULL;
    }
    
    if (CommentTypes != NULL) {
        delete CommentTypes;
        CommentTypes = NULL;
    }

    PatCompile::RemoveHeaderIds();
    PatCompile::RemoveHeaderIdsUsed();


    if (DefaultSignalHeader != NULL) {
        delete[] DefaultSignalHeader;
        DefaultSignalHeader = NULL;
    }
    DefaultSignalHeaderChecked = FALSE;
    
    if (DefaultSubsetPins != NULL) {
	delete[] DefaultSubsetPins;
	DefaultSubsetPins = NULL;
    }


    if (DefaultWFTRef != NULL) {
        delete[] DefaultWFTRef;
        DefaultWFTRef = NULL;
    }
    
    if (DefaultVector != NULL) {
        delete[] DefaultVector;
        DefaultVector = NULL;
    }
    
    if (DefaultBackground != NULL) {
        delete[] DefaultBackground;
        DefaultBackground = NULL;
    }
    
    if (PatternComment != NULL) {
        delete[] PatternComment;
        PatternComment = NULL;
    }

    Labels = new ConstCharPtrArray(BASE_SHARED_SHMINFO);
    
    // create the pattern comments array object
    PatComments = new ConstCharPtrArray(BASE_SHARED_SHMINFO);
    CommentTypes = new VIntArray(BASE_SHARED_SHMINFO, -1, 4, 0);
    
    NumVecComments = 0;
    VectorNum =-1;

    IncrementVecNum = TRUE;
    VectorLineNum = -1;
    MicroInstLineNum = -1;
    ProcessFinishVector = FALSE;
    WholeVectorCommentType = EV_COMMENT_BEFORE_VECTOR;
    CurrentDefaultAliasMap = NULL;
    PerPinAliasMapPtrArray.clear();
    last_set_micro_instr_line_number = -1;
    last_set_trigger_instr_line_number = -1;
    ProcessedPinUsage = false;

}


//------------------------------------------------------------------------------
// Process labels, compile the labels for this vector
//------------------------------------------------------------------------------
void PatCompile::
ProcessLabels(int line_number)
{
    if ((PatLV != NULL) && (NumLabels > 0)) {
        for (int lnum = 0; lnum < NumLabels; lnum++) {
	    int status = PatLV -> AddLabel (VectorNum, (*Labels)[lnum]);
            if (status != 0) {
                ProcessError(status, line_number, FALSE);
            }
            // Do not delete the Labels as they are identifiers
            // delete (*Labels)[lnum];
            (*Labels)[lnum] = NULL;
        }
        NumLabels = 0;
    }
}

//-------------------------------------------------------
// Comile the specified micro instruction.
//-------------------------------------------------------
void PatCompile::
ProcessMicroInstr(int line_number)
{
    if (FatalError == TRUE) return;
    if (SessionOpened == FALSE) return;

    // save the line number that the micro-instruction was found on, this is used
    // to determine if a comment is on or after the current vector.
    MicroInstLineNum = line_number;
    int status = PatLV -> SetMicroInst (VectorNum, MicroInst);
    if (status != 0) {
	delete[] MicroInst;
	MicroInst = NULL;
        ProcessError(status, line_number, FALSE);
    }
}

//------------------------------------------------------------------------------
// Process pattern comments
//------------------------------------------------------------------------------
void PatCompile::
ProcessComments(int line_number)
{
    if (FatalError == TRUE) return;
    if (SessionOpened == FALSE) return;

    int status = PatLV->AddComments(VectorNum, PatComments, CommentTypes, NumVecComments);
    for (int cnum = 0; cnum < NumVecComments; cnum++) {
        delete[] (*PatComments)[cnum];
        (*PatComments)[cnum] = NULL;
    }
    NumVecComments = 0;

    if (status != 0) {
        ProcessError(status, line_number, FALSE);
    }
}

//-------------------------------------------------------
// Compile a pattern vector
//-------------------------------------------------------
void PatCompile::
SetVectorData(int line_number,  
              const char* vector_data,  
              const char* wftref,  
              const char* signal_header,
              const char* background_id)
{
    if (FatalError == FALSE && ProcessedPinUsage == false) {
        DisplayError(FileName, line_number, 1, "Pattern vector data encountered before PinUsage is defined. Pattern vector data is allowed only after a PinUsage is declared.");
        CleanupAfterError(TRUE);
	return;
    }
    if (FatalError == TRUE) return;

    int status = 0;

    if ((TIPat == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Pattern vector data encountered before pattern Type is defined. Pattern vector data is allowed only after a pattern Type is declared.");
        CleanupAfterError(TRUE);
        return;
    }

    // Validate that Default Signal Header has been created.
    if (SessionOpened == FALSE) {
        EVP_PinSupportData* pinSupDataPtr = PatLV->GetPinSupportData();
        EV_HeaderId headerId;

        if (pinSupDataPtr != NULL)
            headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();

        if (!headerId.Valid())
        {
            DisplayError(FileName, line_number, 3, "Pattern ", EV_NS(PatLV->GetName()), " does not contain a PinList");
            CleanupAfterError(TRUE);
            return;
        }
    }

    if (IncrementVecNum) {
        if (VectorNum >= 0 && SessionOpened)
            FinishVector(line_number);
        VectorNum++;
    }
    IncrementVecNum = TRUE;

    const char* vec_sigheader = signal_header;
    const char* vec_wftref = wftref;
    const char* vec_backgroundid = background_id;
    EVO_SignalHeader *sh = NULL;

    ProcessFinishVector = FALSE;

    // Uncoditionally call AddEVOXrefEntry to add evo xref entry.
    // AddEVOXrefEntry () method decides whether to add the entry or not.
    PatLV -> AddEVOXrefEntry (line_number, VectorNum);

    // save the line number that the vector data was found on, this is used
    // to determine if a comment is on or after the current vector.
    VectorLineNum = line_number;
  
    // in case there is no micro-instruction for this vector make the Vector and
    // MicroInstrLineNum the same so the check for comment on the line works.
    MicroInstLineNum = line_number;


    // get the signal_header information for this vector. If the vector does not contain
    // a signal_header, use the default signal_header unless the DefaultSubsetPins has
    // been defined.

    int check_header = FALSE;
    const char* header_name = NULL;
    if (vec_sigheader == NULL) {
        // check to see if the first argument is a signal header and the wftref
        // has been left off the vector.
        if (wftref != NULL) {
            header_name = GetFullSignalHeaderName(wftref);
            sh = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER);
        }
        if (sh != NULL) {
            // missing the wftref, the first arg is the signal header
            // use the default wftref.
            vec_wftref = DefaultWFTRef;
            vec_sigheader = header_name;
            vec_backgroundid = signal_header;
            check_header = TRUE;
        }
        else {
	    if (PatLV->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) {
		// check to make sure USeqPins have been defined
		EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();
		if (pinSupDataPtr != NULL) {
		    if ( pinSupDataPtr->GetNumSubsetPins() == 0) {
			DisplayError(FileName, line_number, 1, "USeqPins declaration was not defined and it is required for USeq patterns.");
			CleanupAfterError(TRUE);
			return;
		    }
		}

		// error USeq patterns require usage of USeqPins on every vector
		DisplayError(FileName, line_number, 1, "vector does not contain USeqPins reference which is required for all vectors in USeq patterns");
		return;
	    }
	    else {
		// missing the signal header, use the default signal header, or the default subsetPins if it has
                // been defined.
                if (DefaultSubsetPins != NULL) {
                    // using default subsetPins, make sure DefaultVector is defined
                    vec_sigheader = DefaultSubsetPins;
                    if (DefaultVector == NULL) {
                        DisplayError(FileName, line_number, 1,"Default SubsetPins requires the DefaultVector to be defined.");
                        return;
                    }
                }
                else
                    vec_sigheader = DefaultSignalHeader;
		if (vec_sigheader == NULL) {
		    IncNumParseErrors();
		    ErrorObj->SetErrorType(EVP_Error_VectorNoSignalHeader);
		    int abort = ErrorObj->DisplayErrorMsg(line_number);
		    return;
		}
		
		// check the default signal header on the first vector
		if (DefaultSignalHeaderChecked == 0) {
		    check_header = TRUE;
            if (DefaultSubsetPins == NULL)
		        DefaultSignalHeaderChecked = TRUE;
		}
	    }
        }
    }
    else {
        // This header was defined by the user on the vector, check to see
        // if it is valid for the pattern group.
        check_header = TRUE;
        header_name = GetFullSignalHeaderName(vec_sigheader);
        sh = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER);
        if (sh == NULL) {
            ErrorObj->SetErrorData(vec_sigheader);
            ErrorObj->SetErrorLocation(VectorNum);
            if (PatLV->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)
                ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_UseqNameInvalid);
            else
                ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
            ProcessError(-1, line_number, FALSE);
            return;            // can not find the signal header
        }
        vec_sigheader = header_name;
    }

    // get the signal header id
    if (sh == NULL) {
        sh = (EVO_SignalHeader *) TR_FindSymbol (vec_sigheader, EV_SIGNAL_HEADER);
        if (sh == NULL) {
            ErrorObj->SetErrorData(vec_sigheader);
            ErrorObj->SetErrorLocation(VectorNum);
            if (PatLV->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)
                ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_UseqNameInvalid);
            else
                ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
            ProcessError(-1, line_number, FALSE);
            return;            // can not find the signal header
        }
    }
  
    // get the waveform_reference for this vector. If the vector does not contain
    // a waveform_reference, use the default waveform_reference
    if (vec_wftref == NULL) {
        vec_wftref = DefaultWFTRef;
        if (vec_wftref == NULL) {
            IncNumParseErrors();
            ErrorObj->SetErrorType(EVP_Error_VectorNoWFTRef);
            int abort = ErrorObj->DisplayErrorMsg(line_number);        
            return;
        }
    }
  
    // check to see if this is the fisrt vector in the pattern. If it is the 
    // signal header needs to be used to define the pins for the pattern (or
    // the default signal header will be used)
    if (SessionOpened == FALSE) {
        // The first vector in the pattern defines the pin spacing
        sh->SetSaveToEVAFlag(FALSE);

        status = OpenWorkSpaceSession(line_number, vec_sigheader);
        if (status != 0) {
	    CleanupAfterError(TRUE);
            FatalError = TRUE;
	}
    }

    // only continue processing the vector if there was no erro in OpenWorkSpaceSession
    const EV_HeaderId &header_id = sh->GetHeaderId();
    if ((check_header) && (status == 0)) {
        // check to see if this header was used before in the compile and thus
        // has already been checked.
        if (CheckHeaderIdUsed(header_id) == FALSE) {
            sh->SetPinSpacing(vector_data);
            AddHeaderIdUsed(header_id);
            // tell the PatternLV object this header was used during the compile.
            status = PatLV->AddHeaderIdUsed(header_id);
            if (status != 0) {
                IncNumParseErrors();
                ErrorObj->DisplayErrorMsg(line_number);
                if (status < 0) {
		    CleanupAfterError(TRUE);
                    FatalError = TRUE;
		}
                return;
            }
        }
        else {
            // already checked it 
            check_header = FALSE;
        }
    }
  
    // only continue processing the vector if the workspace was opened,
    // SessionOpened will be FALSE if there was an error in OpenWorkSpaceSession
    if (SessionOpened && (status == 0)) {
        // compile the vector
        // Processed any new labels added since last processing of labels
        if (NumLabels > 0) {
            ProcessLabels(line_number);
        }
        // compile the alias characters for the vector.
        status = PatLV -> SetVectorData (VectorNum, vector_data, vec_wftref, header_id, check_header, vec_backgroundid);
        if (status != 0)
            ProcessError(status, line_number, FALSE);
        else {
            ProcessFinishVector = TRUE;
        }
    }
}
  
//-------------------------------------------------------
// Store the pattern labels
//-------------------------------------------------------
void PatCompile::
AddLabel(int line_number, const char* label)
{
    if (FatalError == TRUE) return;
    if ((label == NULL) || (label[0] == '\0')) {
        DisplayError(FileName, line_number, 1, "Invalid (Null or Empty) Label.");
        CleanupAfterError(TRUE);
        FatalError = TRUE;
        return;
    }
    if ((Labels == NULL) || (PatLV == NULL)) {
        DisplayError(FileName, line_number, 1, "Pattern label is encountered before pattern Type is identified. Pattern labels are only allowed after a pattern Type declaration.");
        CleanupAfterError(TRUE);
        return;
    }
  (*Labels)[NumLabels] = label;
  NumLabels++;
}
  
//-------------------------------------------------------
// Comile the specified micro instruction.
//-------------------------------------------------------
void PatCompile::
SetMicroInstr(int line_number,  const char* microinst)
{
    if (FatalError == TRUE) { delete[] microinst;  return; }
    if (last_set_micro_instr_line_number == line_number) {
	delete[] microinst;
	microinst = NULL;
        DisplayError(FileName, line_number, 1, "Unable to compile pattern. Multiple micro-instruction declaration detected on vector. Only single micro-instruction declaration allowed per vector.'");
    }
    last_set_micro_instr_line_number = line_number;
    MicroInst = microinst;
    ProcessMicroInstr(line_number);
    delete[] MicroInst;
    MicroInst = NULL;
}


//-------------------------------------------------------
// Compile the specified trigger instruction.
//-------------------------------------------------------
int PatCompile::
SetTriggerInstr(int line_number, const char* triggerinst)
{
    // save the line number that the micro-instruction was found on, this is used
    // to determine if a comment is on or after the current vector.
    if (FatalError == TRUE) return -1;
    if (last_set_trigger_instr_line_number == line_number) {
        DisplayError(FileName, line_number, 1, "Unable to compile pattern. Multiple trigger-instruction declaration detected on vector. Only single trigger-instruction declaration allowed per vector.'");
    }
    last_set_trigger_instr_line_number = line_number;
    MicroInstLineNum = line_number;

    int number = PatLV->GetNumTriggerRefs();
    if (number <= 0) {
        DisplayError(FileName, line_number, 3, "Unable to compile pattern. Missing SyncRef declaration, before use of Trigger '", triggerinst, "' instructions.");
        return -1;
    }
    // Validate the number of trigger instructions with number of SyncRef declaration
        int comma_count = 0;
    char *pch = (char *)strchr(triggerinst, ',');
        while (pch != NULL) {
           comma_count++; 
           pch=strchr(pch+1, ',');
        }
        if (number-1 != comma_count) {
        DisplayError(FileName, line_number, 3, "SyncRef declaration does not match Trigger '", triggerinst, "' micro-instruction.");
        return -1;
    }
    // Set the trigger instruction in PatternLV for compilation
        PatLV -> SetTriggerString(line_number, triggerinst);
    return 0;
}
  
//-------------------------------------------------------
// Add a vector comment to the pattern object.
//-------------------------------------------------------
void PatCompile::
AddComment(int line_number, const char *comment)
{
    if (FatalError == TRUE || (comment != NULL && comment[0] == '\0')) { 
	delete[] comment; 
	return;
    }
    if (comment != NULL) {
        EV_VectorCommentType com_type;
        (*PatComments)[NumVecComments] = comment;
        com_type = (line_number >= VectorLineNum &&  line_number <= MicroInstLineNum) ? EV_COMMENT_AT_VECTOR : (EV_VectorCommentType)WholeVectorCommentType;
        (*CommentTypes)[NumVecComments] = (int)com_type;
        NumVecComments++;
    }
}

  //-------------------------------------------------------
// Compile the vector compile, send compiled vector data
// to the workspace.
//-------------------------------------------------------
void PatCompile::
FinishVector(int line_number)
{
    if (FatalError == TRUE) return;
    if (ProcessFinishVector == FALSE) return;

    // Processed any new comments added since last processing of comments
    if (NumVecComments > 0) {
        ProcessComments(line_number);
    }
    WholeVectorCommentType = EV_COMMENT_AFTER_VECTOR;

    // finish the compile process for the vector data.
    int status = 0;
    status = PatLV -> EndVectorData (VectorNum);
    if (status != 0)
        ProcessError(status, line_number, FALSE);
}

//-------------------------------------------------------
// Increments the ErrorCount variable
//-------------------------------------------------------
void PatCompile::
IncNumParseErrors()
{
  NumParseErrors++;
  NumTotalErrors++;
}

//-------------------------------------------------------
// Returns the number of parse errors.
//-------------------------------------------------------
int PatCompile::
GetNumParseErrors()
{
  return NumParseErrors;
}

//-------------------------------------------------------
// Returns the number of total errors.
//-------------------------------------------------------
int PatCompile::
GetNumTotalErrors()
{
  return NumTotalErrors;
}

//-------------------w------------------------------------
// Open the WorkSpace to begin the pattern compile.
//-------------------------------------------------------
int PatCompile::
OpenWorkSpaceSession(int line_number, const char* sh)
{
  if (FatalError) return -1;

  if (DelayedFatalError) {
      PatCompile::CleanupAfterError(TRUE);
      return -1;
  }

  // Resync the pinAliasMapSupport Data

  EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = PatLV->AllocatePinAliasMapSupportData();

  if (pinAliasMapDataSupportPtr == NULL) {
      DisplayError(FileName, line_number, 1, "AliasMap declaration was not defined.");
      delete PatLV;
      PatLV = NULL;
      IncNumParseErrors();
      return -1;
  }

  bool alias_maps_ok = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
  if (alias_maps_ok == false) {
      // UDIG Help error message for this condition
      DisplayError(FileName, line_number, 1, "AliasMap declaration was not defined.");
      delete PatLV;
      PatLV = NULL;
      IncNumParseErrors();
      return -1;
  }

  int num_headers = 0;
  // the first vector in the pattern cannot be a scan vector if the
  // default signal header has not been defined.
    if (sh != NULL) {
      EVO_SignalHeader* vec_header = (EVO_SignalHeader *) TR_FindSymbol (sh, EV_SIGNAL_HEADER);
        if (vec_header == NULL) {
	  ErrorObj->SetErrorData(sh);
	  ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
	  int abort = ErrorObj->DisplayErrorMsg(line_number);
	  delete PatLV;
	  PatLV = NULL;
	  IncNumParseErrors();
	  return -1;
	}	
      if (vec_header->ContainsScanPins() == FALSE)
	num_headers = 1;
    }
      
    if (DefaultSignalHeader != NULL) {
      num_headers = 1;
      PatLV->SetDefaultHeaderId(DefaultSignalHeader);
    }
  
    if (DefaultWFTRef != NULL) {
    PatLV->SetDefaultWaveformRef(DefaultWFTRef);
    }

    PatLV->SetMicroCodeFirstFlag(FALSE);
  
  
  // no signal headers defined, 
    if (num_headers == 0) {
      if (sh != NULL)
	ErrorObj->SetErrorType(EVP_Error_VectorInvalidSignalHeaderScan);
      else
	ErrorObj->SetErrorType(EVP_Error_VectorNoSignalHeader);
      
      int abort = ErrorObj->DisplayErrorMsg(0);
      delete PatLV;
      PatLV = NULL;
      IncNumParseErrors();
      return -1;
    }
  
  // SignalHeaders were defined check to make sure they are valid. If the
  // DefaultSignal heder is defined use it to define the pins. 
  char* hdr = (char*)sh;
  if (hdr == NULL || DefaultSignalHeader != NULL)
    hdr = DefaultSignalHeader;
  
  EVO_SignalHeader *sheader = (EVO_SignalHeader *) TR_FindSymbol (hdr, EV_SIGNAL_HEADER);
    if (sheader == NULL) {
      ErrorObj->SetErrorData(hdr);
      if (PatLV->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)
          ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_UseqNameInvalid);
      else
          ErrorObj->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
      int abort = ErrorObj->DisplayErrorMsg(0);
      delete PatLV;
      PatLV = NULL;
      IncNumParseErrors();
      return -1;
    }	
  
    // check for PinUsage statement
    EVP_PinSupportData* pinSupDataPtr = PatLV->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return -1;

    int num_pin_usage = pinSupDataPtr->GetNumPinUsages();
    if (num_pin_usage == 0) {
        DisplayError(FileName, line_number, 1, "PinUsage declaration was not defined.");
        delete PatLV;
        PatLV = NULL;
        IncNumParseErrors();
        return -1;
    }
  
  EV_HeaderId HId =  sheader -> GetHeaderId ();	/* Indicate which headers are used */

  int num_signal_headers = PatLV->GetNumSignalHeadersDefined();
  IntArray signal_headers_defined(BASE_TYPED_SHMINFO, -1, 5, num_signal_headers);
  for (int signal_header_idx = 0; signal_header_idx < num_signal_headers; signal_header_idx++)  {
      signal_headers_defined[signal_header_idx] =  PatLV->GetSignalHeadersId(signal_header_idx);
  }


  TIPat->SetGwidFlag(EnableGwids);
  TIPat->SetPSelIdFlag(EnablePSelIds);
  TIPat->SetDirFlag(EnableDirIds);

  PatLV->SetGwidFlag(EnableGwids);
  PatLV->SetPSelIdFlag(EnablePSelIds);
  PatLV->SetDirFlag(EnableDirIds);
  
  int domainid = PatLV->GetDomainId();
  int domain_index = TIPat->GetDomainIndex(domainid);

  EV_HeaderId* headerids = (EV_HeaderId*)signal_headers_defined.GetArray();
  PatLV -> DefinePins (domain_index, headerids, num_signal_headers);

    bool data_ratio_ok = pinSupDataPtr->ResyncPerPinData();
    if (data_ratio_ok == false) {
        // UDIG Help error message for this condition
        delete PatLV;
        PatLV = NULL;
        IncNumParseErrors();
        return -1;
    }

    bool pin_lists_and_buses_ok = pinSupDataPtr->ResyncPinListData(CurrentDomainIndex);
    if (pin_lists_and_buses_ok == false) {
        // UDIG Help error message for this condition
        delete PatLV;
        PatLV = NULL;
        IncNumParseErrors();
        return -1;
    }

    int status = PatLV -> OpenSession (EV_WS_SEQUENTIAL);
    if (status != 0) {
        int abort = ErrorObj->DisplayErrorMsg(0);
        delete PatLV;
        PatLV = NULL;
        IncNumParseErrors();
        return -1;
    }
    if (DefaultSignalHeaderChecked == 0) {
	EV_HeaderId def_headerid = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
	AddHeaderIdUsed(def_headerid);
	// tell the PatternLV object this header was used during the compile.
	status = PatLV->AddHeaderIdUsed(def_headerid);
	DefaultSignalHeaderChecked = TRUE;
    }


  // Get the pattern group object, to initialize pattern compile.
  SAC_PatternGroup* group = SAC_TestProg::GetPatternGroup(CurrentDomainIndex);
  group->InitializePatternCompile();
  
  // Process the Default Vector is there is one defined, also check for possible
  // errors with the DefaultVector usage.
    {
        if (DefaultVector != NULL) {
            if (DefaultSignalHeader == NULL || DefaultWFTRef == NULL) {
	      ErrorObj->SetErrorType(EVP_Error_DefaultVectorSHWFT);
	      int abort = ErrorObj->DisplayErrorMsg(0);
	      delete PatLV;
	      PatLV = NULL;
	      IncNumParseErrors();
	      return -1;
	    }
	  
	    status = PatLV->SetDefaultVector(DefaultVector, DefaultWFTRef, DefaultSignalHeader);
            if (status != 0) {
	      int abort = ErrorObj->DisplayErrorMsg(0);
	      delete PatLV;
	      PatLV = NULL;
	      IncNumParseErrors();
	      return -1;
	    }
	}

        // Check DefaultBackground is only specified for Scan pattern
        if (PatCompile::DefaultBackground != NULL) {
            if (PatCompile::IsScanPattern() == FALSE) {
                // PENDING, HELP, Niraj, Gary : Need error message - Default Background only allowed for Scan type pattern.
                int abort = ErrorObj->DisplayErrorMsg(0);
                delete PatLV;
                PatLV = NULL;
                IncNumParseErrors();
                return -1;
            }
            status = PatLV->SetBackgroundString(PatCompile::DefaultBackground, DEFAULT_BACKGROUND_ID);
            if (status != 0) {
                int abort = ErrorObj->DisplayErrorMsg(0);
                delete PatLV;
                PatLV = NULL;
                IncNumParseErrors();
                return -1;
            }
        }

	if (PatCompile::IsScanPattern() == TRUE) {
	    EVP_ScanSupportData* scan_support =  PatLV->GetScanSupportData();
	    int num_background_vecs = 0;
	    if (scan_support != NULL)
		num_background_vecs = scan_support->GetNumBackgroundStrings();
	    if (num_background_vecs == 0) {
	      DisplayError(FileName, line_number, 1, "Scan Pattern needs to have at least one Background Vector defined.");
	      delete PatLV;
	      PatLV = NULL;
	      IncNumParseErrors();
	      return -1;
		
	    }
	}

    }
  
   SessionOpened = TRUE;
  return 0;
}


//-------------------------------------------------------
// return the time in Hours:Minutes:Seconds (s) format
//-------------------------------------------------------
const char* PatCompile::
GetTimeString(int32 itime)
{
  static char time_string[80];

  int hours = 0;
  int minutes = 0;
  int seconds = 0;
    if (itime >= 3600) {
      hours = itime/3600;
      int seconds_remaining = itime % 3600;
      minutes = seconds_remaining / 60;
      seconds = seconds_remaining % 60;
      sprintf (time_string, "%d:%d:%d (%d seconds)", hours, minutes, seconds, itime);
    }
    else if (itime >= 60) {
      minutes = itime / 60;
      seconds = itime % 60;
      sprintf (time_string, "0:%d:%d (%d seconds)", minutes, seconds, itime);
    }
    else {
      seconds = itime;
      sprintf (time_string, "0:0:%d (%d seconds)", seconds, seconds);
    }

  return time_string;
}

//-------------------------------------------------------
// finsh pattern compile on pattern that has errors.
//-------------------------------------------------------
void PatCompile::
ClosePatternWithErrors(int line_number)
{
    // check for loop with no endloop at the end of the pattern
    if (MicroInstParser::LoopCheckEmpty() == false) {
	int loopStartLoc = -1;
	int loopStartRefType = 0;
	std::string loopInstr;
	MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
	if (MicroInstParser::IsLoopRef(loopStartRefType)) {
	    loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
	    ErrorObj->SetErrorData(loopInstr.c_str());
	    ErrorObj->SetErrorLocation(loopStartLoc);
	    ErrorObj->SetErrorType(EVP_Error_MissingEndLoop);
	    ProcessError(-1, line_number, TRUE);
	}
    }
    
    PatCompile::CleanupAfterError();
}


//-------------------------------------------------------
// Finish processing the the pattern, close the session
// and cleanup errors if needed.
//-------------------------------------------------------
void PatCompile::
ClosePattern(int line_number, int abort)
{
  int status = 0;
  int old_session_opened = SessionOpened;
  EVP_ExecutionMode first_err_exec_mode;
  TIPat->PutComment(PatCompile::PatternComment);

    if (FatalError == FALSE) {
      // finish compiling the last vector of the pattern
      FinishVector(line_number);
      if (VectorNum == -1) {
	  // the pattern does not contain any vectors, call OpenSession to set the defaults
	  // etc. in the pattern object and to make CloseSession write the file.
	  OpenWorkSpaceSession(line_number, NULL);
      }

      if (MicroInstParser::LoopCheckEmpty() == false) {
	int loopStartLoc = -1;
	int loopStartRefType = 0;
	std::string loopInstr;
	MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
	if (MicroInstParser::IsLoopRef(loopStartRefType)) {
	    loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
	    ErrorObj->SetErrorData(loopInstr.c_str());
	    ErrorObj->SetErrorLocation(loopStartLoc);
	    ErrorObj->SetErrorType(EVP_Error_MissingEndLoop);
	    ProcessError(-1, line_number, TRUE);
	}
      }


      status = PatLV->CloseSession();
      SessionOpened = FALSE;
        if (status != 0) {
	  IncNumParseErrors();
	}
    }

    EVf_FlexFile* flexfile = TIPat->GetSharedFlexFile();
    if (flexfile != NULL) {
	flexfile->CloseFile();
	delete flexfile;
	TIPat->DisableFlexFileSharing();
    }
    
    if (abort == FALSE && status == 0) {
	status = PatLV->CheckInvalidAlias();
	if (status != 0) 
	    IncNumParseErrors();
    }


    EV_PatternType PatType = PatLV->GetPatternType();
    EVP_ExecutionMode pexecmode = EVP_ExecuteNormal;
    
    if (PatCompile::GetNumParseErrors() ==  0 && abort == FALSE)  {

	if (PatType.GetDataRatio() == EVP_ExecuteSource)  {
	  printf ("        PatternType = %s, %s = %d",
		  PatLV->GetPatternType().GetName(), "NumVecs",
		  PatLV->GetPatternSizeInternal());

	  if (PatLV->IsScanPattern())
	    printf (", NumScanVecs = %d", PatLV->GetNumScanVectors());
	  
	  printf ("\n");
	}
    }


    // Translate pattern only, if there are no errors under Generic Compile mode
    if ((status == 0 && FatalError == FALSE) && (old_session_opened) && TranslatePatterns)  {
	
	int translate_status = 0;
	translate_status = TIPat->Translate();
	if (translate_status)   {
	    IncNumParseErrors();
	    printf ("Pattern Translation has errors.\n"); 
	}
    }
    
    

  StopPatternTimer();
  if (status == 0 && FatalError == FALSE && PatCompile::IgnorePatternCompileTime == FALSE)
	printf ("Compile Time = %s\n",  GetTimeString(GetPatternTime()));
    printf ("\n");
    
    
    if (PatCompile::GetNumParseErrors() > 0) {
    PatCompile::CleanupAfterError();
    }

}

//-------------------------------------------------------
// Finish processing the the Domain, close the session
// for the current Domains PatternLV object, and prepare
// objects to compile the next Domain.
//-------------------------------------------------------
void PatCompile::
CloseDomain(int line_number, int abort)
{
  int status = 0;
  int old_session_opened = SessionOpened;
  EVP_ExecutionMode first_err_exec_mode;
  TIPat->PutComment(PatCompile::PatternComment);

    if (FatalError == FALSE) {
      // finish compiling the last vector of the pattern
      FinishVector(line_number);
      if (VectorNum == -1) {
	  // the pattern does not contain any vectors, call OpenSession to set the defaults
	  // etc. in the pattern object and to make CloseSession write the file.
	  OpenWorkSpaceSession(line_number, NULL);
      }

      if (MicroInstParser::LoopCheckEmpty() == false) {
	int loopStartLoc = -1;
	int loopStartRefType = 0;
	std::string loopInstr;
	MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
	if (MicroInstParser::IsLoopRef(loopStartRefType)) {
	    loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
	    ErrorObj->SetErrorData(loopInstr.c_str());
	    ErrorObj->SetErrorLocation(loopStartLoc);
	    ErrorObj->SetErrorType(EVP_Error_MissingEndLoop);
	    ProcessError(-1, line_number, TRUE);
	}
      }


      status = PatLV->CloseSession();
      SessionOpened = FALSE;
        if (status != 0) {
	  IncNumParseErrors();
	}
    }


    if (abort == FALSE && status == 0) {
	status = PatLV->CheckInvalidAlias();
	if (status != 0) 
	    IncNumParseErrors();
    }

    
    if (NumDomainsCompiled == DomainDefs.size()) {
	// this is the last domain, translate the domains
	
	EVf_FlexFile* flexfile = TIPat->GetSharedFlexFile();
	if (flexfile != NULL) {
	    flexfile->CloseFile();
	    delete flexfile;
	    TIPat->DisableFlexFileSharing();
	}
	
	
	//EV_PatternType PatType = PatLV->GetPatternType();
	EVP_ExecutionMode pexecmode = EVP_ExecuteNormal;
	if (PatCompile::GetNumParseErrors() ==  0 && abort == FALSE)  {
	    
	    for (int domain_index = 0; domain_index < DomainDefs.size(); domain_index++) {
		PatternLV* patlv = TIPat->GetGenericPatternLVI(domain_index);
		if (patlv != NULL) {
		    
		    printf ("	Domain = %s, PatternType = %s, %s = %d",
			    DomainDefs[domain_index].DomainName.c_str(), patlv->GetPatternType().GetName(), "NumVecs", patlv->GetPatternSizeInternal());
		    
		    if (PatLV->IsScanPattern())
			printf (", NumScanVecs = %d", PatLV->GetNumScanVectors());
		    
		    printf ("\n");
		}
	    }
	}
	
	
	// Translate pattern only, if there are no errors under Generic Compile mode
	if ((status == 0 && FatalError == FALSE) && (old_session_opened))  {
	    
	    int translate_status = 0;
	    translate_status = TIPat->Translate();
	    if (translate_status)   {
		IncNumParseErrors();
		printf ("Pattern Translation has errors.\n"); 
	    }
	}
	
	
	
	StopPatternTimer();
	if (status == 0 && FatalError == FALSE && PatCompile::IgnorePatternCompileTime == FALSE)
	    printf ("Compile Time = %s\n",  GetTimeString(GetPatternTime()));
	printf ("\n");
	
	
	if (PatCompile::GetNumParseErrors() > 0) {
	    PatCompile::CleanupAfterError();
	}
    }

}


//-------------------------------------------------------
// Remove the epf file for the pattern that is
// currently being compiled.
//-------------------------------------------------------
void PatCompile::
RemoveEpfFile()
{
  char* filename;
  char* filename_ptr;
  char* pathname;
  if (FileName == NULL) return;

  // get the file name without the extension
  int filename_len = strlen(FileName)+1;
  filename = new char[filename_len];
  strcpy(filename, FileName);
  filename_ptr = filename;

  // strip of the leading path if it exists;
  int sindex = filename_len -1; 
  for ( sindex = filename_len -1; sindex > 0 && filename[sindex] != '/'; sindex--);
  if (filename[sindex] == '/')
      filename_ptr = &filename[sindex+1];

  // strip the file name extension if there is one
  char* ext = index(filename_ptr, '.');
  if (ext != NULL)
    *ext = '\0';

  // pathname defaults to "./"
  int pathname_len = 3;
  if (BinaryPath != NULL)
    pathname_len = strlen(BinaryPath) + 2;
  pathname = new char[pathname_len];

  if (BinaryPath != NULL)
    sprintf(pathname, "%s/", BinaryPath);
  else
    strcpy(pathname, "./");
  
  char* rm_command = new char[sizeof("rm -f ") + strlen(filename) + strlen(pathname) + sizeof(PatternLV::GetExtS()) +5];
  sprintf(rm_command, "rm -f %s%s%s", pathname, filename_ptr, PatternLV::GetExtS()) ;

  system( rm_command ); // run command

  delete[] filename;
  delete[] pathname;
  delete[] rm_command;
}

//-------------------------------------------------------
// Remove .upf file after an error and set the FatalError
// flag so the compile ends.
//-------------------------------------------------------
void PatCompile::
CleanupAfterError(int abort)
{
  if (FatalError) return;

  FatalError = TRUE;   // prevent futher parsing for this pattern

  if (PatCompile::GetNumParseErrors() > 0)
      printf ("%d Errors(s) detected\n\n", PatCompile::GetNumParseErrors());

    if (PatLV) {
        EVf_FlexFile* flexfile = TIPat->GetSharedFlexFile();
        if (flexfile != NULL) {
	  flexfile->CloseFile();
	  delete flexfile;
	  TIPat->DisableFlexFileSharing();
	}
      else if (SessionOpened)
      {
        PatLV->CloseSession();
	PatLV->ClosePattern();
      }
	  // remove the.upf file
      PatLV->RemoveLoadVariation(PatternLV::GetExtS(), TRUE);
    }

  // try and remove the .upf file, this is being done because the RemoveLoadVariation
  // method uses readdir to find the file, and readdir sometimes fails. This will make
  // sure the .upf file is removed.
  RemoveEpfFile();

    if (abort) {
	RemoveSemaphore ();
	if (psr_obj != NULL)
	    psr_obj->yy_psr_abort();
    }
}


//-------------------------------------------------------
// Process errors, increment number of errors, display message,
// set FatalError flag based on the specified value.
//-------------------------------------------------------
void PatCompile::
ProcessError(int status, int line_number, int force_fatal_error)
{
  if (status < 0)
    IncNumParseErrors();

  // display the error message
  int abort = FALSE;
  try {
  abort = ErrorObj->DisplayErrorMsg(line_number);
  }
  catch (LTXC::Exception::ResetExecution &) {
    abort = TRUE;
  }

  if (abort || force_fatal_error) { CleanupAfterError(abort); FatalError = TRUE;}

  // status > 0 is a warning, need to remove one error count from the pattern
  // error object.
    if (status >0) {
      // this is not an error, decrement the error count by one
      int num_errors = ErrorObj->GetErrorCount();
      ErrorObj->SetErrorCount(num_errors-1);
    }
}

//-------------------------------------------------------
// create a AliasMap object and returns a pointer to it.patterns
// can contain multiple alias maps.
//-------------------------------------------------------
AliasMap* PatCompile::
AllocateAliasMap(const std::string& map_name, const std::string& location)
{
    if (AliasMaps == NULL) {
    AliasMaps = new VirtVPtrArray(BASE_SHARED_SHMINFO);
    }
  
    int num_alias_maps = AliasMaps->LargestDefined() + 1;
  AliasMap* alias_map = new AliasMap(map_name, location);
  (*AliasMaps)[num_alias_maps] = alias_map;
  return alias_map;
}

//-------------------------------------------------------
// Add an ExternalRef entry in the PatCompile object.
//-------------------------------------------------------
void PatCompile::
AddExtRef(ExtRef* new_ext_ref, const std::string& location)
{
    if (PatternParseInProgress()) {		  
      // display error message and stop the parser. epc is compiling and
      // evo that has a PatternGroup definition in it.
      DisplayError(location, 1,"pattern file contains a ExternalRef object");
      CleanupAfterError(TRUE);
      return;
    }

    if (ExtRefs == NULL) {
    ExtRefs = new VirtVPtrArray(BASE_SHARED_SHMINFO);
    }
  (*ExtRefs)[NumExtRefs] = new_ext_ref;
  NumExtRefs++;
}

//-------------------------------------------------------
// Add an PatternMap object in the PatCompile object.
//-------------------------------------------------------
void PatCompile::
AddPatMap(PatMap* new_pat_map, const std::string& location)
{
    if (PatternParseInProgress()) {               
      // display error message and stop the parser. epc is compiling and
      // evo that has a PatternGroup definition in it.
      DisplayError(location, 1,"pattern file contains a PatternMap object");
      CleanupAfterError(TRUE);
      return;
    }

    if (PatMaps == NULL) {
    PatMaps = new VirtVPtrArray(BASE_SHARED_SHMINFO);
    }
  (*PatMaps)[NumPatMaps] = new_pat_map;
  NumPatMaps++;
}

//-------------------------------------------------------
// Returns a pointer to the current ExtRef and increments
// the CurrentExtRef pointer. Returns NULL if the all the
// ExtRefs have been processed (i.e., CurrentExtRef ==
// NumExtRefs). 
//-------------------------------------------------------
ExtRef* PatCompile::
GetCurrentExtRef()
{
  ExtRef* current_ext_ref = NULL;
  int found = FALSE;
    for (; CurrentExtRef < NumExtRefs && found == FALSE; CurrentExtRef++) {
      current_ext_ref = (ExtRef*)(*ExtRefs)[CurrentExtRef].dref();
	if (current_ext_ref->GetType() == EXT_NONE) {
	    found = TRUE;
	}
    }

    if (found == FALSE) {
    current_ext_ref = NULL;
    }

    return (current_ext_ref);
}


//-------------------------------------------------------
// Loads all the Alias map objects parsed from the pattern and
// returns a pointer to the UNO_AliasMap.
//-------------------------------------------------------
void PatCompile::
LoadAliasMaps()
{
    if (AliasMaps == NULL) return;

    // Enable AliasGroupId cache before updates to AliasMap
    EVP_IDLookupTable* aliasgrpid_table = EVP_AliasGroupID::GetAliasGroupIDTable();
  aliasgrpid_table->EnableCache();

  int num_alias_maps = AliasMaps->LargestDefined() +1;
    for (int index = 0; index < num_alias_maps; index++) {
        AliasMap* alias_map = (AliasMap*)(*AliasMaps)[index].dref();
	const char* alias_map_name = alias_map->GetName();
       if (TR_FindSymbol(alias_map_name, EV_ALIAS_MAP) != NULL) {
           continue;
       }
        UNO_AliasMap* alias_map_ptr = new UNO_AliasMap(alias_map_name);
	int num_groups = alias_map->GetNumGroups();
	for (int group_index  = 0; group_index < num_groups; group_index++) {
	    const AliasMapGroup* AMG_ii_Ptr = alias_map->GetAliasGroup(group_index);
	    if (AMG_ii_Ptr != NULL) {
		// Add the group to AliasMap
		int group_index = alias_map_ptr->AddGroup();

		// Set the NumData
		if (alias_map_ptr->SetGroupNumData(group_index, AMG_ii_Ptr->GetNumData()) == false) {
		    IncNumParseErrors();
		}

		int num_alias_rows = AMG_ii_Ptr->GetNumAliasRows();
		for (int alias_row_index = 0; alias_row_index < num_alias_rows; alias_row_index++) {
		    const AliasMapGroupAliasRow* AMGAR_index_ptr = AMG_ii_Ptr->GetAliasRow(alias_row_index);
		    if (AMGAR_index_ptr != NULL) {
			char alias_char = AMGAR_index_ptr->GetAlias()[0];
			if (alias_map_ptr->AddAlias(group_index, alias_char) == false) {
			    IncNumParseErrors();
			}

			if (AMGAR_index_ptr->IsReferenceAliasRow() == false) {
			    if (alias_map_ptr->SetAliasData(alias_char, AMGAR_index_ptr->GetData()) == false) {
			        IncNumParseErrors();
			    }
			    if (alias_map_ptr->SetAliasDirection(alias_char, (UNAM_DIR)(AMGAR_index_ptr->GetDirection() + 1)) == false) {
			        IncNumParseErrors();
			    }
			}
			else {
			    if (alias_map_ptr->SetReferenceAlias(alias_char, AMGAR_index_ptr->GetRefAlias()[0]) == false) {
			        IncNumParseErrors();
			    }
			}
			if (alias_map_ptr->SetAliasSource(alias_char, (UNAM_SOURCE)(AMGAR_index_ptr->GetSource() + 1)) == false) {
			    IncNumParseErrors();
			}
		    }
		}
		// Add the ScanGroups
		int num_scan_groups = AMG_ii_Ptr->GetNumScanGroups();
		for (int scan_group_index = 0; scan_group_index < num_scan_groups; scan_group_index++) {
		    const AliasMapGroupScanGroup* AMGSC_index_ptr = AMG_ii_Ptr->GetScanGroup(scan_group_index);
		    if (AMGSC_index_ptr != NULL) {
			int num_scan_group_alias = AMGSC_index_ptr->GetNumScanGroupAlias();
			char ScanGroupAliases[128];
			for (int scan_group_alias_index = 0; scan_group_alias_index < num_scan_group_alias; scan_group_alias_index++) {
			    ScanGroupAliases[scan_group_alias_index] = AMGSC_index_ptr->GetScanGroupAlias(scan_group_alias_index)[0];
			}
			ScanGroupAliases[num_scan_group_alias] = '\0';
			if (alias_map_ptr->SetGroupScanGroup(group_index, (UNAM_SCAN_DIR)(AMGSC_index_ptr->GetDirection() + 1), ScanGroupAliases) == false) {
			    IncNumParseErrors();
			}
		    }
		}
	    }
	}
    }

    // Disable AliasGroupId cache after updates to AliasMap
    aliasgrpid_table->DisableCache();
}


void AddPinsFromAdapterboards()
{
    using namespace ProgramData;
    
    std::map<ProgramData::UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
    if (supportObjs.find(ProgramData::UnisonType::AdapterBoard) != supportObjs.end()) {
        std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[ProgramData::UnisonType::AdapterBoard];
        std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator adapterIter;
        for (adapterIter = objList.begin(); adapterIter != objList.end(); adapterIter++) {
            ProgramData::BaseObject& baseObj = *(*adapterIter);
            ProgramData::AdapterBoard& adapterBoard = (*dynamic_cast<ProgramData::AdapterBoard*>(&baseObj));
            std::string& location = *adapterBoard.sourceLocation;

            std::vector<Field<ProgramData::AdapterBoard_Pin>>::iterator pinIter;
            for (pinIter = adapterBoard.pins.begin(); pinIter != adapterBoard.pins.end(); pinIter++) {
                ProgramData::AdapterBoard_Pin& pinData = *(*pinIter);
                if (pinData.name)
                    PatCompile::AddPin(location, (*pinData.name).c_str());
            }
        }
    }
}

void AddPinGroups()
{
    using namespace ProgramData;
    
    std::map<ProgramData::UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
    if (supportObjs.find(ProgramData::UnisonType::PinGroup) != supportObjs.end()) {
        std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[ProgramData::UnisonType::PinGroup];
        std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator pgIter;
        for (pgIter = objList.begin(); pgIter != objList.end(); pgIter++) {
            ProgramData::BaseObject& baseObj = *(*pgIter);
            ProgramData::PinGroup& pinGroup = (*dynamic_cast<ProgramData::PinGroup*>(&baseObj));
            std::string& location = *pinGroup.sourceLocation;
            Expression pgExp = *pinGroup.group;
            if (pgExp.inputString) {
                std::string pinGroupSting = *pgExp.inputString;
                PatCompile::AddPinGroup(location, (*pinGroup.name).c_str(),pinGroupSting.c_str());
            }
        }
    }
}

void AddAliasMaps()
{
    std::map<std::string, int> StrToDirection;
    StrToDirection["Input"] = 0;
    StrToDirection["Output"] = 1;
    StrToDirection["Mask"] = 2;
    StrToDirection["Both"] = 3;

    std::map<std::string, int> StrToSource;
    StrToSource["Pat"] = 0;
    StrToSource["Apg"] = 1;
    StrToSource["RegSend"] = 2;
    StrToSource["RegSendI"] = 3;
    StrToSource["DspSend"] = 4;
    StrToSource["Prev"] = 5;
    
    std::map<ProgramData::UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
    if (supportObjs.find(ProgramData::UnisonType::AliasMap) != supportObjs.end()) {
        std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[ProgramData::UnisonType::AliasMap];
        std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator pgIter;
        for (pgIter = objList.begin(); pgIter != objList.end(); pgIter++) {
            ProgramData::BaseObject& baseObj = *(*pgIter);
            ProgramData::AliasMap& aliasMap = (*dynamic_cast<ProgramData::AliasMap*>(&baseObj));
            std::string& location = *aliasMap.sourceLocation;
         
            AliasMap* alias_map = PatCompile::AllocateAliasMap(*aliasMap.name,  location);
            std::vector<ProgramData::Field<ProgramData::AliasMap_Group>>::iterator groupsIter; 
            for(groupsIter = aliasMap.groups.begin(); groupsIter != aliasMap.groups.end(); groupsIter++) {
                ProgramData::AliasMap_Group group  = *(*groupsIter);
                AliasMapGroup* alias_map_group = alias_map->AddNewAliasGroup(location);
                int numData = 0;
                if (group.numData)
                {
                    alias_map_group->SetNumData(*group.numData);
                    numData = *group.numData;
                }

                std::vector<ProgramData::Field<ProgramData::AliasMap_Alias>>::iterator aliasRowIter;
                for (aliasRowIter = group.aliases.begin(); aliasRowIter != group.aliases.end(); aliasRowIter++) {
                    ProgramData::AliasMap_Alias& aliasRowData = *(*aliasRowIter);
                    int source = StrToSource[to_string(*aliasRowData.source)];
                    if (aliasRowData.refAlias) {
                        char alias = *aliasRowData.alias;
                        char aliasStr[2]; aliasStr[0] = alias; aliasStr[1] = '\0';
                        char refAlias = *aliasRowData.refAlias;
                        char refAliasStr[2]; refAliasStr[0] = refAlias; refAliasStr[1] = '\0';
                        alias_map_group->AddReferenceAliasRow(aliasStr, refAliasStr, source);
                    }
                    else {
                        int direction = StrToDirection[to_string(*aliasRowData.direction)];
                        char alias = *aliasRowData.alias;
                        char aliasStr[2]; aliasStr[0] = alias; aliasStr[1] = '\0';

                        int   data    = 0;
                        auto& dataArr = aliasRowData.data;
                        if (!dataArr.empty() && dataArr.front() && dataArr.front().value() == ProgramData::AliasMap_AliasData::Mask)
                            data = -1;
                        else
                        {
                            int num  = min((int)dataArr.size(), numData);
                            for (int idx = 0; idx < num; ++idx)
                            {
                                if (!dataArr[idx])
                                    continue;
                                switch (*dataArr[idx])
                                {
                                    case ProgramData::AliasMap_AliasData::Data1:
                                        data |= (1 << idx);
                                        break;
                                    case ProgramData::AliasMap_AliasData::DriveOn:
                                    case ProgramData::AliasMap_AliasData::MidBand:
                                        data |= (256 << idx);
                                        break;
                                    case ProgramData::AliasMap_AliasData::Valid:
                                        data |= (257 << idx);
                                        break;
                                    default:
                                        break;
                                }
                            }
                        }
                        alias_map_group->AddAliasRow(aliasStr, data, direction, source);
                    }
                }
                if (group.scanGroupInput) {
                    std::string aliases = *group.scanGroupInput;
                    int numAliases = aliases.size();
                    AliasMapGroupScanGroup* scan_group_ptr = alias_map_group->AddScanGroup(0, numAliases);
                    for (int aliasIndex = 0; aliasIndex < numAliases; aliasIndex++) {
                        char aliasStr[2]; aliasStr[0] = aliases[aliasIndex]; aliasStr[1] = '\0';
                        scan_group_ptr->SetScanGroupAlias(aliasIndex, aliasStr);

                    }
                }
                if (group.scanGroupOutput) {
                    std::string aliases = *group.scanGroupOutput;
                    int numAliases = aliases.size();
                    AliasMapGroupScanGroup* scan_group_ptr = alias_map_group->AddScanGroup(1, numAliases);
                    for (int aliasIndex = 0; aliasIndex < numAliases; aliasIndex++) {
                        char aliasStr[2]; aliasStr[0] = aliases[aliasIndex]; aliasStr[1] = '\0';
                        scan_group_ptr->SetScanGroupAlias(aliasIndex, aliasStr);

                    }
                }
            }
        }
    }
}



//-------------------------------------------------------
// This method loads all the objects that are required 
// before the pattern compile can happen. It returns a status
// for the loads. If the status is 0, all the dependent objects
// loaded correctly, otherwise there is an error.
//-------------------------------------------------------
int PatCompile::
LoadDependentObjects()
{
  int status = 0;
  int pg_status = 0;
  AddPinsFromAdapterboards();
  AddPinGroups();
  AddAliasMaps();

  // create the pins if they have not already been created.
  PatCompile::ProcessPins();

  // create the pin groups if they have not already been created.
  PatCompile::ProcessPinGroups();	

  // load the alias map object
    LoadAliasMaps();

    if (PatCompile::GetNumParseErrors() > 0) {
        printf ("%d Errors(s) detected\n\n", PatCompile::GetNumParseErrors());
    }

    return status;
}


//-------------------------------------------------------
// Returns a pointer to a ExtRefIterator object. It
// is the users responsiblity to delete it.
//-------------------------------------------------------
ExtRefIterator* PatCompile::
CreateExtRefIterator()
{
  ExtRefIterator* extref_iterator = NULL;
    if (ExtRefs) {
      extref_iterator = new ExtRefIterator(ExtRefs);
    }
  return extref_iterator;
}


//-------------------------------------------------------
// Returns a pointer to a PatMapIterator object. It
// is the users responsiblity to delete it.
//-------------------------------------------------------
PatMapIterator* PatCompile::
CreatePatMapIterator()
{
  PatMapIterator* patmap_iterator = new PatMapIterator(PatMaps);
  return patmap_iterator;
}

int PatCompile::
CheckForSemaphore ()
{
    if ((FileName != NULL) && (BinaryPath != NULL)) {
      int filename_len = strlen(FileName)+1;
      char filename[1024];
      strcpy(filename, FileName);
      char *filename_ptr = filename;
 
      // strip of the leading path if it exists;
      int sindex = filename_len -1;
      for ( sindex = filename_len -1; sindex > 0 && filename[sindex] != '/'; sindex--);
      if (filename[sindex] == '/')
          filename_ptr = &filename[sindex+1];
 
      // strip the file name extension if there is one
      char* ext = index(filename_ptr, '.');
      if (ext != NULL)
        *ext = '\0';

      char SemFileName[2048];

      sprintf (SemFileName, "%s/%s.LOCK", BinaryPath, filename_ptr);
      const char* resolved_semfile = ResolveObjectFile("", SemFileName, FALSE, "./");
      int fd = 0;
      if ((fd = open(resolved_semfile, O_RDONLY|O_CREAT|O_EXCL, S_IRWXU|S_IRGRP|S_IROTH)) < 0 ) {
	  // file exists 
	  bool dir_has_write_rights = FileHasWriteRights(BinaryPath);  
	  if (dir_has_write_rights == FALSE) {
	      DisplayError(FileName, 0, 3, "Unable to compile pattern \"", filename_ptr, "\", the binary directory does not have write permissions.");
	  }
	  return -1;
        }
      close (fd);
    }
  return 0;
}

void PatCompile::
RemoveSemaphore ()
{
    if ((FileName != NULL) && (BinaryPath != NULL)) {
      int filename_len = strlen(FileName)+1;
      char filename[1024];
      strcpy(filename, FileName);
      char *filename_ptr = filename;
 
      // strip of the leading path if it exists;
      int sindex = filename_len -1; 
      for ( sindex = filename_len -1; sindex > 0 && filename[sindex] != '/'; sindex--);
      if (filename[sindex] == '/')
          filename_ptr = &filename[sindex+1];
 
      // strip the file name extension if there is one
      char* ext = index(filename_ptr, '.');
      if (ext != NULL)
        *ext = '\0';

      char SemFileName[2048];
      sprintf (SemFileName, "%s/%s.LOCK", BinaryPath, filename_ptr);
      const char* resolved_semfile = ResolveObjectFile("", SemFileName, FALSE, "./");
      unlink(resolved_semfile);
    }
}


//-------------------------------------------------------
// Set the SiteConfiguration name for application library search
//-------------------------------------------------------
void PatCompile::
SetSiteConfigName(const std::string& location, const std::string& site_config_name)
{
    if (FatalError == TRUE) return;
    if (site_config_name.empty() == false) {
            if (SiteConfigName.empty() == true) {
            SiteConfigName = site_config_name;
        }
        else {
            // Error: Redeclaration of SiteConfig as '%s' detected.
            DisplayError(location, 3, "Redeclaration of SiteConfig as '", site_config_name.c_str(), "' detected.");
            CleanupAfterError(TRUE);
            return;
        }
    }
}

//-------------------------------------------------------
// Get the SiteConfiguration name for application library search
//-------------------------------------------------------
const char* PatCompile::
GetSiteConfigName()
{
    return (SiteConfigName.c_str());
}

//-------------------------------------------------------
// Add new SearchPath for application library search
//-------------------------------------------------------
void PatCompile::
AddSearchPath(const std::string& new_search_path)
{
    if (FatalError == TRUE) {
	return;
    }
    SearchPaths.push_back(new_search_path);
    ++NumSearchPaths;
}

//-------------------------------------------------------
// Get the number of search paths
//-------------------------------------------------------
int PatCompile::
GetNumSearchPaths()
{
    return (NumSearchPaths);
}

//-------------------------------------------------------
// Get the index SearchPath for application library search
//-------------------------------------------------------
const char* PatCompile::
GetSearchPath(int index)
{
    const char* search_path = NULL;
    if ((index >= 0) && (index < NumSearchPaths)) {
        search_path = (SearchPaths)[index].c_str();
    }
    return (search_path);
}
  
//=====================================================================================
//=====================================================================================
// AliasMap Object
//=====================================================================================
//=====================================================================================

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------
AliasMap::
AliasMap(const std::string& name, const std::string& loc): 
  alias_map_name(name),
  location(loc),
  AliasMapGroupPtrArray()
{
    if (PatCompile::PatternParseInProgress() && loc.empty() == false) {                 
      // display error message and stop the parser. epc is compiling and
      // evo that has a PatternGroup definition in it.
      DisplayError(loc, 1,"pattern file contains an AliasMap object");
      PatCompile::CleanupAfterError(TRUE);
      return;
    }
}

//-------------------------------------------------------
// Destruct all the rows
//-------------------------------------------------------
AliasMap::
~AliasMap()
{
    int num_alias_map_groups = AliasMapGroupPtrArray.size();
    for (int ii = 0; ii < num_alias_map_groups; ii++) {
	AliasMapGroup *alias_group_ptr = AliasMapGroupPtrArray[ii];
	if (alias_group_ptr != NULL) {
	    delete alias_group_ptr;
	    AliasMapGroupPtrArray[ii] = NULL;
	}
    }
}


//-------------------------------------------------------
// Add new AliasGroup to the AliasMap.
//-------------------------------------------------------
AliasMapGroup* AliasMap::
AddNewAliasGroup(const std::string& loc)
{
    AliasMapGroup* alias_group_ptr = new AliasMapGroup(loc);
    AliasMapGroupPtrArray.push_back(alias_group_ptr);
    return (alias_group_ptr);
}

//-------------------------------------------------------
// Return the number of AliasGroups in the alias map object.
//-------------------------------------------------------
int AliasMap::
GetNumGroups() const
{
    return (AliasMapGroupPtrArray.size());
}

//-------------------------------------------------------
// Get the index'th AliasGroup of the AliasMap.
//-------------------------------------------------------
const AliasMapGroup* AliasMap::
GetAliasGroup(const int index) const
{
    const AliasMapGroup* alias_group_ptr = NULL;
    if ((index >= 0) && (index < GetNumGroups())) {
        alias_group_ptr = AliasMapGroupPtrArray[index];
    }
    return (alias_group_ptr);
}


// ===========================================================================
// Class AliasMapGroup
// ===========================================================================

//-------------------------------------------------------
// Construct new alias map group
//-------------------------------------------------------
AliasMapGroup::
AliasMapGroup(const std::string& loc) :
    location(loc),
    m_num_data(1),
    AliasMapGroupScanGroupPtrArray(),
    AliasMapGroupAliasRowPtrArray()
{
    // Intentionally left blank
}

//-------------------------------------------------------
// Destruct the alias map group
//-------------------------------------------------------
AliasMapGroup::
~AliasMapGroup()
{
    m_num_data = 1;
    int num_scan_groups = GetNumScanGroups();
    for (int ii = 0; ii < num_scan_groups; ii++) {
        AliasMapGroupScanGroup* scan_group_ptr = AliasMapGroupScanGroupPtrArray[ii];
        if (scan_group_ptr != NULL) {
            delete scan_group_ptr;
            scan_group_ptr = NULL;
            AliasMapGroupScanGroupPtrArray[ii] = NULL;
        }
    }
    int num_alias = GetNumAliasRows();
    for (int ii = 0; ii < num_alias; ii++) {
        AliasMapGroupAliasRow* alias_ptr = AliasMapGroupAliasRowPtrArray[ii];
        if (alias_ptr != NULL) {
            delete alias_ptr;
            alias_ptr = NULL;
            AliasMapGroupAliasRowPtrArray[ii] = NULL;
        }
    }
}

//-------------------------------------------------------
// Set the number of data bits for the group
//-------------------------------------------------------
void AliasMapGroup::
SetNumData(int num_data)
{
    m_num_data = num_data;
}

//-------------------------------------------------------
// Get the number of data bits of the group
//-------------------------------------------------------
int AliasMapGroup::
GetNumData() const
{
    return (m_num_data);
}

//-------------------------------------------------------
// Add a new ScanGroup
//-------------------------------------------------------
AliasMapGroupScanGroup* AliasMapGroup::
AddScanGroup(const int direction, const int num_scan_group_alias)
{
    AliasMapGroupScanGroup* scan_group_ptr = new AliasMapGroupScanGroup(direction, num_scan_group_alias);
    AliasMapGroupScanGroupPtrArray.push_back(scan_group_ptr);
    return (scan_group_ptr);
}

//-------------------------------------------------------
// Get the number of ScanGroups
//-------------------------------------------------------
int AliasMapGroup::
GetNumScanGroups() const
{
    return (AliasMapGroupScanGroupPtrArray.size());
}

//-------------------------------------------------------
// Get the index'th ScanGroups (returns NULL, if invalid index)
//-------------------------------------------------------
const AliasMapGroupScanGroup* AliasMapGroup::
GetScanGroup(const int index) const
{
    const AliasMapGroupScanGroup* scan_group_ptr = NULL;
    if ((index >= 0) && (index < GetNumScanGroups())) {
        scan_group_ptr = AliasMapGroupScanGroupPtrArray[index];
    }
    return (scan_group_ptr);
}

//-------------------------------------------------------
// Get the number of AliasRow
//-------------------------------------------------------
int AliasMapGroup::
GetNumAliasRows() const
{
    return (AliasMapGroupAliasRowPtrArray.size());
}

//-------------------------------------------------------
// Get the index'th AliasRow (returns NULL, if invalid index)
//-------------------------------------------------------
const AliasMapGroupAliasRow* AliasMapGroup::
GetAliasRow(const int index) const
{
    const AliasMapGroupAliasRow* alias_row_ptr = NULL;
    if ((index >= 0) && (index < GetNumAliasRows())) {
        alias_row_ptr = AliasMapGroupAliasRowPtrArray[index];
    }
    return (alias_row_ptr);
}

//-------------------------------------------------------
// Add new AliasRow to the group
//-------------------------------------------------------
void AliasMapGroup::
AddAliasRow(const char* alias, const int data, const int direction, const int source)
{
    AliasMapGroupAliasRow* alias_row_ptr = new AliasMapGroupAliasRow(alias, data, direction, source);
    AliasMapGroupAliasRowPtrArray.push_back(alias_row_ptr);
}

//-------------------------------------------------------
// Add new reference AliasRow to the group
//-------------------------------------------------------
void AliasMapGroup::
AddReferenceAliasRow(const char* alias, const char* reg_alias, const int source)
{
    AliasMapGroupAliasRow* alias_row_ptr = new AliasMapGroupAliasRow(alias, reg_alias, source);
    AliasMapGroupAliasRowPtrArray.push_back(alias_row_ptr);
}

// ===========================================================================
// Class AliasMapGroupScanGroup
// ===========================================================================
//

AliasMapGroupScanGroup::
AliasMapGroupScanGroup(const int direction, const int num_scan_group_alias) :
    m_direction(direction),
    m_num_scan_group_alias(num_scan_group_alias),
    scan_group_alias(NULL)
{
    if (m_num_scan_group_alias > 0) {
        scan_group_alias = new char[m_num_scan_group_alias * 2];  // One for alias and another for '\0'
        memset((void *)scan_group_alias, '\0', sizeof(char)*(m_num_scan_group_alias * 2));
    }
}

AliasMapGroupScanGroup::
~AliasMapGroupScanGroup()
{
    m_direction = 0;
    m_num_scan_group_alias = 0;
    if (scan_group_alias != NULL) {
        delete[] scan_group_alias;
        scan_group_alias = NULL;
    }
}

bool AliasMapGroupScanGroup::
SetScanGroupAlias(const int index, const char* scan_alias)
{
    bool status = false;
    if ((index < m_num_scan_group_alias) && (scan_alias != NULL) && (strlen(scan_alias) == 1)) {
        status = true;
        // Only copy the alias character, next character is already preset to '\0'
        scan_group_alias[index * 2] = scan_alias[0];
    }
    return (status);
}

const int AliasMapGroupScanGroup::
GetDirection() const
{
    return (m_direction);
}

const int AliasMapGroupScanGroup::
GetNumScanGroupAlias() const
{
    return (m_num_scan_group_alias);
}

const char* AliasMapGroupScanGroup::
GetScanGroupAlias(const int index) const
{
    const char *return_alias = NULL;
    if (index < m_num_scan_group_alias) {
        return_alias = &(scan_group_alias[index * 2]);
    }
    return (return_alias);
}


// ===========================================================================
// Class AliasMapGroupAliasRow
// ===========================================================================

AliasMapGroupAliasRow::
AliasMapGroupAliasRow(const char *alias, int data, int direction, int source) :
    m_data(data),
    m_direction(direction),
    m_source(source),
    m_is_ref_alias(false)
{
    m_alias[0] = m_alias[1] = '\0';
    m_ref_alias[0] = m_ref_alias[1] = '\0';
    if ((alias != NULL) && (strlen(alias) == 1)) {
        // Only copy the alias character, next character is already preset to '\0'
        m_alias[0] = alias[0];
    }
}

// ---------------------------------------------------------------------------

AliasMapGroupAliasRow::
AliasMapGroupAliasRow(const char *alias, const char *ref_alias, int source) :
    m_data(-1),
    m_direction(-1),
    m_source(source),
    m_is_ref_alias(true)
{
    m_alias[0] = m_alias[1] = '\0';
    m_ref_alias[0] = m_ref_alias[1] = '\0';
    if ((alias != NULL) && (strlen(alias) == 1)) {
        // Only copy the alias character, next character is already preset to '\0'
        m_alias[0] = alias[0];
    }
    if ((ref_alias != NULL) && (strlen(ref_alias) == 1)) {
        // Only copy the alias character, next character is already preset to '\0'
        m_ref_alias[0] = ref_alias[0];
    }
}

// ---------------------------------------------------------------------------

AliasMapGroupAliasRow::
~AliasMapGroupAliasRow()
{
    m_alias[0] = m_alias[1] = '\0';
    m_ref_alias[0] = m_ref_alias[1] = '\0';
    m_data = -1;
    m_direction = -1;
    m_source = -1;
    m_is_ref_alias = false;
}

// ---------------------------------------------------------------------------

const char *AliasMapGroupAliasRow::
GetAlias() const
{
    return (m_alias);
}

// ---------------------------------------------------------------------------

const char *AliasMapGroupAliasRow::
GetRefAlias() const
{
    return (m_ref_alias);
}

// ---------------------------------------------------------------------------

const int AliasMapGroupAliasRow::
GetData() const
{
    return (m_data);
}

// ---------------------------------------------------------------------------

const int AliasMapGroupAliasRow::
GetDirection() const
{
    return (m_direction);
}

// ---------------------------------------------------------------------------

const int AliasMapGroupAliasRow::
GetSource() const
{
    return (m_source);
}

// ---------------------------------------------------------------------------

const bool AliasMapGroupAliasRow::
IsReferenceAliasRow() const
{
    return (m_is_ref_alias);
}


//=====================================================================================
//=====================================================================================
//  ExtRef Object
//=====================================================================================
//=====================================================================================

//-------------------------------------------------------
// Create an ExternalRef object
//-------------------------------------------------------
ExtRef::
ExtRef(const std::string& parent_file,
       const std::string& file_name,
       ExtRefType type, 
       const std::string& path_name,
       const std::string& cache_path,
       const std::string& cache,
       int compiled):
  ParentFileName(parent_file),
  FileName(file_name),
  Type (type),
  PathName(path_name),
  CachePath(cache_path),
  Cache(cache),
  Compiled(compiled)
{
}

//-------------------------------------------------------
// Destruct the object
//-------------------------------------------------------
ExtRef::
~ExtRef()
{
}



//=====================================================================================
//=====================================================================================
//  PatMap Object
//=====================================================================================
//=====================================================================================

//-------------------------------------------------------
// This class stores the pins, aliases and data values that
// are obtained when parsing a pattern group waveform table.
// The contents of the the object are used to create the 
// alias map object.
//-------------------------------------------------------

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------
PatMap::
PatMap(const std::string& pmap_name, const std::string&  parent_file, const std::string& loc): 
  parent_file_name(parent_file),
  pmapname(pmap_name),
  def_source_path(),
  def_cache_path(),
  name_space(pmap_name),
  pmaprows(BASE_SHARED_SHMINFO), 
  num_rows(0), 
  location(loc),
  compile_tester_type(),
  patListDefined(false)

{
}

//-------------------------------------------------------
// Destructor
//-------------------------------------------------------
PatMap::
~PatMap()
{
    for (int index = 0; index < num_rows; index++) {
        PatMapRow* pmaprow = (PatMapRow*)pmaprows[index].dref();
        if (pmaprow != NULL) {
            delete pmaprow;
            pmaprow = NULL;
            pmaprows[index] = NULL;
        }
    }
}


void PatMap::
CheckDuplicatePatternList(int line) const
{
    if (patListDefined) {
        DisplayError(parent_file_name.c_str(),line, 3, "the PatternList has already been defined for PatternSetup ", GetName(), ".");
	PatCompile::CleanupAfterError(TRUE);
    }
}

//-------------------------------------------------------
// Create a PatMapRow object, put it in the list, and return
// a pointer to the new object.
//-------------------------------------------------------
PatMapRow* PatMap::
InsertRow(const std::string& patname)
{
  PatMapRow* pmaprow = new PatMapRow(patname);
  pmaprows[num_rows] = pmaprow;
  num_rows++;
  return pmaprow;
}

//-------------------------------------------------------
//-------------------------------------------------------

//-------------------------------------------------------
// Convert the PatMap object to ExtRefs to use for -g and -c
// modes.
//-------------------------------------------------------
bool PatMap::
ConvertToExtRefs( tExtRefMap& erMap, tExtRefMap& erPat )
{
   bool result_code = true;
   
    for (int index = 0; index < num_rows; index++) {
        PatMapRow* pmaprow = (PatMapRow*)pmaprows[index].dref();
        if (pmaprow->ContainsExpr()) {
            // add a ExtRef object for each SubRows for this pattern
            int num_subrows = pmaprow->GetNumPatternListSubRow();
            for(int subrow_index = 0; subrow_index < num_subrows; subrow_index++) {
                PatternListSubRow* SubRowPtr = pmaprow->GetPatternListSubRow(subrow_index);
                if (SubRowPtr == NULL)
                    continue;

                const char* patname = pmaprow->GetPatternName();

                char pattern_name[strlen(patname) + 1];
                strcpy(pattern_name, patname);

                const char* spath = SubRowPtr->GetPath();
                if (spath == NULL || spath[0] == '\0') spath = pmaprow->GetSourcePath();
                if (spath == NULL || spath[0] == '\0') spath = def_source_path.c_str();
                const char* source_path = spath;

                const char* cpath = SubRowPtr->GetCachePath();
                if (cpath == NULL || cpath[0] == '\0') cpath = pmaprow->GetCachePath();
                if (cpath == NULL || cpath[0] == '\0') cpath = def_cache_path.c_str();
                const char* cache_path = NULL;
                if (cpath) {
                    cache_path = cpath;
                }

                const char* filename = SubRowPtr->GetFile();
                if (filename == NULL || filename[0] == '\0') filename = pmaprow->GetFileName();
                if (filename == NULL || filename[0] == '\0') filename = patname;

                std::string sourcefile = EV_NS(filename);
                if (rindex(filename, '.') == nullptr)
                    sourcefile += PatternLV::GetSrcExtS();  

                ExtRef* extref = new ExtRef(GetParentFileName(), sourcefile.c_str(), EXT_PATTERN, source_path, 
                                            cache_path, pattern_name);
                // reset DefaultPath                              
                // check for duplicate files
                const string file_name = sourcefile;
                string path = GetDefaultPath( GetParentFileName() );
                char * canonical_cache_path = GetCanonicalPath( cache_path );
                char * canonical_source_path = GetCanonicalPath( source_path );

                // check if source path exists
                const char* resolved_source_path = ResolveObjectFile("", canonical_source_path, TRUE, "./");
                if ( resolved_source_path == NULL ) {
                    printf ("Error, Cannot compile pattern %s,\n source directory" \
                            " %s not found\n\n", filename, source_path );
                    result_code = false;
                }
                string full_filename = canonical_source_path;
                full_filename += '/' + file_name;
                // check to see if the source file exists, if the .uno file
                // does not exist, try to see if a gzip or compressed version
                // of it exists.
                int file_exists = FileExists( full_filename.data() );
                if ( file_exists == FALSE ) {
                    // check to see if the file is gzip compressed
                    full_filename += ".gz";
                    file_exists = FileExists( full_filename.data() );
                    if ( file_exists == FALSE ) {
                        full_filename.replace( full_filename.find( ".gz"), 3, ".Z" );
                        file_exists = FileExists( full_filename.data() );
                        if ( file_exists == FALSE ) {
                            printf ("Error, Cannot compile pattern ");
                            PatCompile::PrintPath(source_path);
                            printf ("/%s, file does not exist\n\n", filename);  
                            result_code = false;
                        }
                    }
                }

                if (cache_path != NULL) {
                    // returns false if unable to access or create the cache path
                    // Creates the cache path if it does not already exist
                    path += '/';
                    path += cache_path;
                }
   
                // check to see if the file exists, TRUE read mode, returns NULL if file does not exist
                const char* resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, "./");
                if (resolved_cache_path == NULL) {
                    PatCompile::CreateDirPath(  path.data() );
                    resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, "./" );
                    if (resolved_cache_path == NULL) {
                        printf ("Error, Cannot compile pattern %s,\n Unable create binary directory: ", filename);
                        PatCompile::PrintPath(cache_path);
                        printf ("\n\n");
                        extref->SetCompiled(TRUE);
                        result_code = false;
                    }
                }
         
                // add a ExtRef object for this pattern
                delete[] canonical_cache_path;
                delete[] canonical_source_path;
                PatCompile::AddExtRef(extref, location);
            }
            // done processing PinModeRow with expression
            continue;
        }

        const char* pattern_name = pmaprow->GetPatternName();
        const char* filename = pmaprow->GetFileName();

        const char* spath = pmaprow->GetSourcePath();
        if (spath == NULL || spath[0] == '\0') spath = def_source_path.c_str();
        const char* source_path = NULL;
        if (spath) {
            source_path = spath;
        }
        else {
            printf ("Error, invalid PatternMap entry for pattern %s,\n the __Path is missing and the __DefaultSourcePath has not been defined \n", filename);
            result_code = false;
            continue;
        }

        const char* cpath = pmaprow->GetCachePath();
        if (cpath == NULL || cpath[0] == '\0') cpath = def_cache_path.c_str();
        const char* cache_path = NULL;
        if (cpath) {
            cache_path = cpath;
        }
        else {
            printf ("Error, invalid PatternMap entry for pattern %s,\n the _CachePath is missing and the __DefaultCachePath has not been defined \n", filename);
            result_code = false;
            continue;
        }

        std::string sourcefile = EV_NS(filename);
        if (rindex(filename, '.') == nullptr)
          sourcefile += PatternLV::GetSrcExtS();  

        ExtRef *extref =
            new ExtRef(GetParentFileName(), sourcefile.c_str(), EXT_PATTERN,
                       source_path, cache_path, pattern_name);
        // reset DefaultPath
        // check for duplicate files
        const string file_name = sourcefile;
        string path = GetDefaultPath(GetParentFileName());
        char *canonical_cache_path = GetCanonicalPath(cache_path);
        char *canonical_source_path = GetCanonicalPath(source_path);

        tExtRefMap::iterator p = erMap.find(file_name);

        if (p == erMap.end()) {      // is it there?
          erMap[file_name] = extref; // no, so insert it
	     }
            else {
	     char * p1 = GetCanonicalPath( p->second->GetCachePath() );
	     char * p3 = GetCanonicalPath( p->second->GetPathName() );
	     bool c = strcmp( p1, canonical_cache_path ) == 0;
	     bool s = strcmp(  p3, canonical_source_path ) == 0;
	     delete[] p1;
	     delete[] p3;
                if (  c  && !s  ) {
	        printf( "Error, Duplicate pattern file name (%s)" \
		   "\n with the same binary path but with different source " \
		   "paths\n\n", filename );
		result_code = false;
                }
                else if ( !c && s ) {
	        printf( "Error, Duplicate pattern file name (%s)" \
		   "\n with the same source path but with different binary " \
		   "paths\n\n", filename );
		result_code = false;
		}
	     }
	  // check if source path exists

	  const char* resolved_source_path = ResolveObjectFile("", canonical_source_path, TRUE, "./");
            if ( resolved_source_path == NULL ) {
	     printf ("Error, Cannot compile pattern %s,\n source directory" \
	       " %s not found\n\n", filename, source_path );
	     result_code = false;
	     }
          string full_filename = canonical_source_path;
	  full_filename += '/' + file_name;
	  // check to see if the source file exists, if the .uno file
	  // does not exist, try to see if a gzip or compressed version
	  // of it exists.
	  int file_exists = FileExists( full_filename.data() );
            if ( file_exists == FALSE ) {
                // check to see if the file is gzip compressed
                full_filename += ".gz";
                file_exists = FileExists( full_filename.data() );
                if ( file_exists == FALSE ) {
                    full_filename.replace( full_filename.find( ".gz"), 3, ".Z" );
                    file_exists = FileExists( full_filename.data() );
                    if ( file_exists == FALSE ) {
                        printf ("Error, Cannot compile pattern ");
                        PatCompile::PrintPath(source_path);
                        printf ("/%s, file does not exist\n\n", filename);  
                        result_code = false;
                    }
                }
            }

            if (cache_path != NULL) {
                // returns false if unable to access or create the cache path
                // Creates the cache path if it does not already exist
                path += '/';
                path += cache_path;
            }
   
           // check to see if the file exists, TRUE read mode, returns NULL if file does not exist
           const char* resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, "./");
           if (resolved_cache_path == NULL) {
               PatCompile::CreateDirPath(  path.data() );
               resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, "./" );
               if (resolved_cache_path == NULL) {
	        printf ("Error, Cannot compile pattern %s,\n Unable create binary directory: ", filename);
	        PatCompile::PrintPath(cache_path);
	        printf ("\n\n");
	        extref->SetCompiled(TRUE);
	        result_code = false;
	        }
             }
 	 // Now look for duplicate pattern names
	 // by using erPat and comparing pattern file
	 // names between this pattern name and the ones 
	 // already in erPat
             p = erPat.find(pattern_name);
             if (p != erPat.end()) {
               if ((p->second != extref) && (p->second->GetFileName() != sourcefile)) {
                 printf("Error, Duplicate pattern name \"%s\" in Namespace "
                        "\"%s\"\n with different source files \"%s\" vs. "
                        "\"%s\"\n\n",
                        pattern_name, name_space.c_str(),
                        p->second->GetFileName(), sourcefile.c_str());
                 result_code = false;
               }
             } else {
               erPat[pattern_name] = extref;
             }

         // add a ExtRef object for this pattern
	 delete[] canonical_cache_path;
	 delete[] canonical_source_path;
	 PatCompile::AddExtRef(extref, location);
    }

    return result_code;
}

//=====================================================================================
//=====================================================================================
//  PatternListSubRow Object
//=====================================================================================
//=====================================================================================

//-------------------------------------------------------
// Constructor (to define PatternListSubRow object)
//-------------------------------------------------------
PatternListSubRow::
PatternListSubRow () :
    file(),
    path(),
    cache_path()
{
    // Intentionally left blank
}

//-------------------------------------------------------
// Destructor, to get rid of the memory it used.
//-------------------------------------------------------
PatternListSubRow::
~PatternListSubRow ()
{
}

//-------------------------------------------------------
// Sets the filename for the PatternListSubRow
//-------------------------------------------------------
void PatternListSubRow::
PutFile (const std::string& file_arg)
{
    file = file_arg;
}

//-------------------------------------------------------
// Sets the source path for the PatternListSubRow
//-------------------------------------------------------
void PatternListSubRow::
PutPath (const std::string& path_arg)
{
    path =  path_arg;
}

//-------------------------------------------------------
// Sets the cache path for the PatternListSubRow
//-------------------------------------------------------
void PatternListSubRow::
PutCachePath (const std::string& cache_path_arg)
{
    cache_path = cache_path_arg;
}

//-------------------------------------------------------
// Returns the optional filename for the PatternListSubRow
//-------------------------------------------------------
const char* PatternListSubRow::
GetFile() const
{
    return (file.c_str());
}

//-------------------------------------------------------
// Returns the optional source path for the PatternListSubRow
//-------------------------------------------------------
const char* PatternListSubRow::
GetPath() const
{
    return (path.c_str());
}

//-------------------------------------------------------
// Returns the optional cache path for the PatternListSubRow
//-------------------------------------------------------
const char* PatternListSubRow::
GetCachePath() const
{
    return (cache_path.c_str());
}

//=====================================================================================
//=====================================================================================
//  PatMapRow Object
//=====================================================================================
//=====================================================================================

//-------------------------------------------------------
// Constructor (to defined a pattern map row)
//-------------------------------------------------------
PatMapRow::
PatMapRow(const std::string& pat_name):
  patname(pat_name),
  file(),
  path(),
  cache_path(),
  contains_alias_map(FALSE),
  contains_expression(FALSE),
  PatternListSubRows(BASE_SHARED_SHMINFO, 1, 1)
{
}


//-------------------------------------------------------
// Destructor, pins was created by the parser need to get
// rid of the memory it used.
//-------------------------------------------------------
PatMapRow::
~PatMapRow() 
{ 
    
    int num_subrows = PatternListSubRows.LargestDefined() + 1;
    for (int subrow_index = 0; subrow_index < num_subrows; ++subrow_index) {
        PatternListSubRow* SubRowPtr = (PatternListSubRow*)PatternListSubRows[subrow_index].dref();
        if (SubRowPtr != NULL) {
            delete SubRowPtr;
            SubRowPtr = NULL;
            PatternListSubRows[subrow_index] = NULL;
        }
    }
}

//-------------------------------------------------------
// Returns the filename for the specified segment_index
//-------------------------------------------------------
const char* PatMapRow::
GetFileName()
{
    return file.c_str();
}

//-------------------------------------------------------
// Returns the source path for the specified segment_index
//-------------------------------------------------------
const char* PatMapRow::
GetSourcePath()
{
    return path.c_str();
}

//-------------------------------------------------------
// Returns the cache path for the specified segment_index
//-------------------------------------------------------
const char* PatMapRow::
GetCachePath()
{
    return cache_path.c_str();
}

//-------------------------------------------------------
// Sets the filename for the specified segment_index
//-------------------------------------------------------
void PatMapRow::
SetFileName(const std::string& file_name)
{
    file  = file_name;
}

//-------------------------------------------------------
// Sets the source path for the specified segment_index
//-------------------------------------------------------
void PatMapRow::
SetSourcePath(const std::string& source_path)
{
    path = source_path;
}

//-------------------------------------------------------
// Sets the cache path for the specified segment_index
//-------------------------------------------------------
void PatMapRow::
SetCachePath(const std::string& binary_path)
{
    cache_path = binary_path;
}

//-------------------------------------------------------
// Add new PatternListSubRow at the end of exisitng SubRows and return its pointer.
//-------------------------------------------------------
PatternListSubRow* PatMapRow::
AddPatternListSubRow ()
{
    int num_rows = PatternListSubRows.LargestDefined () + 1;
    PatternListSubRow* rval = new PatternListSubRow ();
    PatternListSubRows[num_rows] = rval;
    return (rval);
}

//-------------------------------------------------------
// Return the idx'th PatternListSubRow (Valid idx: 0 <= idx < GetNumPatternListSubRow())
//-------------------------------------------------------
PatternListSubRow* PatMapRow::
GetPatternListSubRow (int idx)
{
    PatternListSubRow* rval = NULL;
    if ((idx >=0) && (idx < GetNumPatternListSubRow ())) {
        rval = ((PatternListSubRow *)PatternListSubRows[idx].dref ());
    }
    return (rval);
}

//-------------------------------------------------------
// Return the number of SubRows
//-------------------------------------------------------
int PatMapRow::
GetNumPatternListSubRow () const
{
    return (PatternListSubRows.LargestDefined () + 1);
}

//===========================================================================
//===========================================================================
// Iterator Objects, used to look through lists for ExtRefs
//===========================================================================
//===========================================================================

//-------------------------------------------------------
// Move to next item, returns TRUE if it exists, FALSE if end of list
//-------------------------------------------------------
int  ExtRefIterator::
Next()
{
  if (array == NULL || index == array->LargestDefined())
      return FALSE;

  index++;
  extref = (ExtRef*)(*array)[index].dref();
  return TRUE;
}

//-------------------------------------------------------
// Finds the next Pattern ExtRef which has not been 
// compliled.
//-------------------------------------------------------
int ExtRefIterator::
SearchForPatNotCompiled()
{
  int found = FALSE;
    while (found == FALSE && Next()) {
        ExtRefType exttype = extref->GetType();
        if (exttype == EXT_PATTERN) {
            if (extref-> GetCompiled() == FALSE) {
	      found = TRUE;
	    }
	}
    }

  return found;
}

//-------------------------------------------------------
// Move to next item, returns TRUE if it exists, FALSE if end of list
//-------------------------------------------------------
int  PatMapIterator::
Next()
{
  if (array == NULL || index == array->LargestDefined())
      return FALSE;

  index++;
  patmap = (PatMap*)(*array)[index].dref();
  return TRUE;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:




