//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternCompile.cxx
// Created: Nov 15, 2000
// Description:
//
//      This is the stand alone pattern compiler. It will parse a .evo file and
//      create a .epf file. It runs completely independently of envision.

#include <stdio.h>
#include "PatternCompile.hxx"
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <netdb.h>
#include <pwd.h>
#include <filestuff.h>
#include <signal.h>
#include <stdlib.h>
#include <mtplib/evx_arch_name.hxx>
#include <map>
#include <list>
#include <vector>
#include <string>
#include <dlfcn.h>

#include "DLLSearchPath.hxx"
#include "fileapi/CopyFile.h"
#include "ascii_io/AsciiIO.h"
#include "program_data/UnisonType.h"
#include "program_data/BaseObject.h"
#include "program_data/PatternSetup.h"
#include "program_data/Expression.h"
#include "program_data/TestProgram.h"
#include "program_data/ExternalReference.h"

#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"
#include <boost/filesystem.hpp>
#include "tpra/TpraDetails.h"
#include "file/FileUtil.h"
#include <sstream>


map<string, SACDigitalMaker *, less<std::string> > SACDigRegistration;
vector<SACDigital*> SACDigitals;

boolean force_compile = FALSE;
SAC_TestProg* test_prog = NULL;
CharPtrArray* include_files = NULL;


const int ErrorInDependents = -2;
const int ErrorInDecompress = -3;

void ev_set_cleanup(void *);
extern "C" void SigHandler(int sig);
using namespace stgcore;
using namespace stgcore::AsciiIO;
using namespace stgcore::ProgramData;


// Same as in /vobs/ltx_mtp/mtplib/mtbf_log.hxx, except that
// only signals this process handles are checked.
// Copied here because this process must be standalone.
const char* evx_signal_name (int sig)
{
    static char static_buff[40];

    switch (sig)
    {
        case SIGHUP:     return "SIGHUP";
        case SIGINT:     return "SIGINT";
        case SIGQUIT:    return "SIGQUIT";
        case SIGILL:     return "SIGILL";
        case SIGFPE:     return "SIGFPE";
        case SIGBUS:     return "SIGBUS";
        case SIGSEGV:    return "SIGSEGV";
        case SIGTERM:    return "SIGTERM";
    }

    sprintf (static_buff, "SIG%d", sig);
    return static_buff;
}
tExtRefMap ChkPat;
tExtRefMap ChkFile;

void tr_cleanup() {}

//-------------------------------------------------------
//-------------------------------------------------------
void DisplayUsage()
{
    printf ("\n");
    printf ("Usage upc [-h] [-f] ( (-g una_file | -c una_file | [-bp binary_path] [-sp source path] [-I include_file] <file_name>* ) \n");
    printf ("\n");
    printf ("where:\n");
    printf ("  -h display this message \n");
    printf ("  -f force compilation of the specified or all the patterns in una file \n");
    printf ("  -g create script files for compilation for all patterns in una_file\n");
    printf ("  -c compile all patterns in una_file \n");
    printf ("  -bp path for writing compiled binary files (.upf) \n");
    printf ("  -sp path for reading source pattern files \n");
    printf ("  -I specify include file containing pin groups, alias, waveformtables, etc.\n");
    printf ("Note: If using wildcard characters with -sp wrap the string with \"<string>\"\n");
    printf ("\n");

//  printf ("  -scan_compresison <LEGACY | HW | ALL) \n");
}
static int ignore_pattern_compile_time = FALSE;
//-------------------------------------------------------
// Check to make sure the arguments supplied are valid. The
// return value is the status, returns 0 if OK, non zero
// if bad arguments;
//-------------------------------------------------------
int CheckArguments(int argc, char** argv)
{
  if (argc < 3) return -1;
  char* generate = argv[0];

  int status = 0;
  SAC_ExecMode mode = SAC_CompileFile;
  //int verbose_errors = FALSE;
  int dvm_mode = TRUE;
  int dash_I_used = FALSE;
  int dash_sp_used = FALSE;
  int dash_bp_used = FALSE;
  int dash_cpu_used = FALSE;
  //int dash_scan_compression_used = FALSE;
  //int subr_supported = FALSE;
  //int translate = true;

  for (int arg = 1; arg < argc; arg++)
    {

      if (strcmp(argv[arg], "-h") == 0)
        {
	   return -1;
	}	
      else if (strcmp(argv[arg],"-ipct") == 0)
	{
	  ignore_pattern_compile_time = TRUE;
	}

      else if (strcmp(argv[arg],"-scan_compression")== 0)
	{
	  //dash_scan_compression_used = TRUE;

	  if(argv[arg+1][0] == '-')
	  {
	    printf("Error, the -scan_compression option requires a scan compression type [LEGACY  | HW | ALL] as the argument following the -scan_compression\n");
	    return -1;
	  }

	  if ((strcmp(argv[arg+1], "LEGACY") != 0) && (strcmp(argv[arg+1], "HW") != 0) && (strcmp(argv[arg+1], "ALL") != 0))
	    {
	      printf("Error, invalid scan_compression type speciifed, expected LEGACY, HW or ALL\n");
	    return -1;
	    }

	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg],"-g")== 0)
	{
	  if(mode == SAC_CompileEVA){
	      printf ("Error,the -g option cannot be used with a -c option \n"); 
	      status = -1;
	  }
	  mode = SAC_Generate; 
          if (argc <= arg+1)
	    {
		printf ("Error, the -g options requires an una file as the argument following the -g\n");
		status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg],"-c") == 0)
	{
	  if(mode == SAC_Generate){
	    printf ("Error,the -c option cannot be used with a -g option\n"); 
	    status = -1;
	  }
	  mode = SAC_CompileEVA; 
	  if (argc <= arg+1)
	    {
		printf ("Error, the -c options requires an una file as the argument following the -c\n");
		status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg],"-e") == 0)
	{
	  if(mode == SAC_Generate){
	    printf ("Error,the -e option cannot be used with a -g option\n"); 
	    status = -1;
	  }
	  mode = SAC_EncryptUpfs; 
	  if (argc <= arg+1)
	    {
		printf ("Error, the -e options requires an una file as the argument following the -e\n");
		status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}

      else if (strcmp(argv[arg],"-f") == 0)
	{
	  force_compile = TRUE;
	  if (arg +1 >= argc)
	    {
	      printf  ("Error, no parameters specified after the -f option\n");
	      status = -1;
	    }
	}
      else if (strcmp(argv[arg],"-fGWID") == 0)
	{
	  PatCompile::SetGwidsFlag(TRUE);
	}
      else if (strcmp(argv[arg],"-fPSELID") == 0)
	{
	  PatCompile::SetPSelIdsFlag(TRUE);
	}
      else if (strcmp(argv[arg],"-fDIRID") == 0)
	{
	  PatCompile::SetDirFlag(TRUE);
	}
      else if (strcmp(argv[arg],"-I")== 0)
	{
	  dash_I_used = TRUE;
          if (argc <= arg+2 || mode != SAC_CompileFile)
	    {
	      if (mode == SAC_CompileFile)
		printf ("Error, not enough arguments supplied\n");
	    status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg], "-v") == 0)
	{
	  // force recompile, this is for the case the epf exists because compile was
	  // done without -v and translation errors occured. Now when the recompile with
	  // -v we want to force the recompile.
	  //verbose_errors = TRUE;
	}
      else if (strcmp(argv[arg], "-nv") == 0)
	{
	  //verbose_errors = FALSE;
	}
      else if (strcmp(argv[arg], "-nt") == 0)
	{
	  //translate = FALSE;
	}
      else if (strcmp(argv[arg], "-bp") == 0)
	{
	  dash_bp_used = TRUE;
          if (argc <= arg+2 || mode != SAC_CompileFile)
	    {
	      if (mode == SAC_CompileFile)
		printf ("Error, not enough arguments supplied\n");
	    status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg], "-sp") == 0)
	{
	  dash_sp_used = TRUE;
          if (argc <= arg+2 || mode != SAC_CompileFile)
	    {
	      if (mode == SAC_CompileFile)
		printf ("Error, not enough arguments supplied\n");
	      status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}
      else if (strcmp(argv[arg],"-rc")== 0)
	{
          if (argc <= arg+1)
	    {
	      printf ("Error, missing argument for -rc option\n");
	      status = -1;
	    }
	  if (arg+1 < argc && argv[arg+1][0] != '-')
	    arg++;
	}

      else if (strcmp(argv[arg], "-subr") == 0)
	{
	  // Hidden option from user provided to support subroutines as we turn them 
	  // on.
	  //subr_supported = TRUE;
	}
      else
	{

	  // check for an invalid option
	  if (argv[arg][0] == '-')
	    {
	      status = -1;
	    }
	}
    }

  if (mode != SAC_CompileFile && dash_sp_used)
    {
      printf ("Error, the -sp option, can not be used with the -c options\n");
      status = -1;
    }
  
  if (mode != SAC_CompileFile && dash_bp_used)
    {
      printf ("Error, the -bp option, can not be used with the -c options\n");
      status = -1;
    }
  
  if (mode != SAC_CompileFile && dash_I_used)
    {
      printf ("Error, the -I option, can not be used with the -c options\n");
      status = -1;
    }

  if (mode == SAC_CompileFile && dash_I_used == FALSE)
    {
      printf ("Error, missing the -I or -c option before the file name\n");
      status = -1;
    }

  return status;
}
//-----------------------------------------------------------------
//-----------------------------------------------------------------
static  void log_epc_crash_detail(const char *executable, char *logname,int sig)
{
  if ( sig == 0 || sig == 2)
     return;
  if ( sig == SIGCONT )
     return;
  
  char cmd[128];
  sighandler_t saved_sig ;

  cmd[0]='\0';
  int header_needed = 0;
  char user_name[64]="unknown";
  char location[256]="unknown";
  FILE *upc_log_detail = NULL;

  char upc_log_detail_file[64];
  upc_log_detail_file[0]='\0';

  char tmp_file[64];
  tmp_file[0]='\0';

  char log_filename[64];
  log_filename[0] = '\0';

  strcpy(log_filename, "upc_log_detail");
  snprintf(upc_log_detail_file, sizeof(upc_log_detail_file), "./%s.xml", log_filename);


  upc_log_detail = fopen(upc_log_detail_file,"r");
  if (upc_log_detail == NULL)
    {
      //No. We will have to create a new one  
      header_needed = 1;
      //no need for additional tmp files
      strcpy(tmp_file,upc_log_detail_file);
    }
  else                                               
    {                                               
      //It is there already  
      header_needed = 0;
      //Close log file for now... We'll reopen it later  
      fclose(upc_log_detail);
      snprintf( tmp_file, sizeof(tmp_file), "/tmp/%s_XXXXXX.xml", log_filename );
      ev_mktemp_name( tmp_file );
      snprintf( cmd, sizeof(cmd), "/bin/grep -v \"</ltx_log_detail>\" %s >> %s",upc_log_detail_file,tmp_file);

      system( cmd ); // run command

    }
  upc_log_detail = fopen(tmp_file,"a");
  if (!upc_log_detail)
    {
      printf("Cannot open %s.xml file", log_filename);
      return;
    }
  if (header_needed)                             
    {
      fprintf(upc_log_detail, "<?xml version=\"1.0\"?>\n");
      fprintf(upc_log_detail, "<!DOCTYPE ltx_log_detail \n");
      fprintf(upc_log_detail, "[<!ELEMENT ltx_log_detail (log_detail)*>\n");
      fprintf(upc_log_detail, "<!ELEMENT log_detail (executable,date,File,user_name,trace_back,comment)>\n");
      fprintf(upc_log_detail, "<!ELEMENT executable (#PCDATA)>\n");
      fprintf(upc_log_detail, "<!ATTLIST date time CDATA #REQUIRED>\n");
      fprintf(upc_log_detail, "<!ELEMENT comment (#PCDATA)>]>\n");
      fprintf(upc_log_detail, "<!ELEMENT user_name (#PCDATA)>\n");
      fprintf(upc_log_detail, "<!ATTLIST user_name location CDATA #REQUIRED>\n");
      fprintf(upc_log_detail, "<!ELEMENT trace_back (CDATA)>\n");
      fprintf(upc_log_detail, "<!ELEMENT comment (#PCDATA)>]>\n");
      fprintf(upc_log_detail, "<ltx_log_detail>\n");
    }
  fprintf(upc_log_detail, "\n<log_detail>\n");
  
  fprintf(upc_log_detail, "\t<executable> ");
  fprintf(upc_log_detail, "%s",executable);
  fprintf(upc_log_detail, " </executable>\n");	 
  
  fprintf(upc_log_detail,"\t<date time = ");
  fflush(upc_log_detail);
  strcpy(cmd,"date \'+%H:%M:%S > %m/%d/%y </date>\' >> ");
  strcat(cmd,tmp_file);

  system( cmd ); // run command


  fprintf(upc_log_detail, "\t<comment> ");
  fprintf(upc_log_detail, "File = %s",PatCompile::GetFileName());
  fprintf(upc_log_detail, " </comment>\n");
  if (logname == NULL)
    {
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *passwd_info;

        rc = getpwuid_r(GetUid(), &password, buf_passw, 1024, &passwd_info);

        if (passwd_info == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
      if (passwd_info)
	strcpy(user_name, passwd_info->pw_name);
    }
  else
    {
      sprintf (user_name,"%s", logname);
    }
  
  GetHostName(location, sizeof(location) - 1);
  fprintf(upc_log_detail, "\t<user_name location=\"");
  fprintf(upc_log_detail,"%s\">  %s",location,user_name);
  fprintf(upc_log_detail," </user_name>\n");
  fprintf(upc_log_detail,"\t<trace_back>\n\t<![CDATA[\n");

#if defined(LINUX)
  const char* PSTACK_CMD = "/usr/bin/pstack";
#else
  const char* PSTACK_CMD = "/usr/proc/bin/pstack";
#endif

  if(FileExists("/opt/SUNWspro/bin/c++filt"))
     sprintf(cmd,"%s %d | /opt/SUNWspro/bin/c++filt", PSTACK_CMD, GetPid()); // 32_to_64_porting
  else 
     sprintf(cmd,"%s %d", PSTACK_CMD, GetPid()); // 32_to_64_porting
  char trace_back_local[100];
  trace_back_local[0]='\0';
  FILE *fp = popen(cmd,"r");
  if (fp == NULL)
    fprintf(upc_log_detail, "\tTrace Back Not Available\n");
  else
    {
      while (fgets(trace_back_local, 100, fp) != NULL)		
	fprintf(upc_log_detail, "\t\t%s",trace_back_local);
    }

  pclose(fp);
  fprintf(upc_log_detail,"\t]]>\n\t</trace_back>\n");
  fprintf(upc_log_detail, "\t<comment> ");
  fprintf(upc_log_detail, "epc abnormally exited due to %s",evx_signal_name(sig));
  fprintf(upc_log_detail, "</log_detail>\n");
  fprintf(upc_log_detail, "\n</ltx_log_detail>\n");
  fclose(upc_log_detail);
  if (!header_needed)
    {
      snprintf( cmd, sizeof(cmd), "/bin/mv %s %s",tmp_file,upc_log_detail_file);

      system( cmd ); // run command

    } 
}
//-------------------------------------------------------
//-------------------------------------------------------
void SigHandler(int sig)
{
  PatCompile::RemoveEpfFile();
  PatCompile::RemoveSemaphore ();

    //log crash to file (if this was a crash)
  log_epc_crash_detail("ts_epc",NULL,sig);
  PatCompile::CleanupAfterError(TRUE);
  PatCompile::Reset(TRUE);
  delete test_prog;
  delete include_files;
  
  switch (sig) {
  case SIGINT:
    break;
  case SIGILL:
    break;
  case SIGBUS:
    printf  ("Killed by SIGBUS. Please check the Crash LOG in ./upc_log_detail.xml\n");
    break;
  case SIGSEGV:
    printf  ("Killed by SIGSEGV. Please check the Crash LOG in ./upc_log_detail.xml\n");
    break;
  case SIGFPE:
    printf  ("Killed by SIGFPE. Please check the Crash LOG in ./upc_log_detail.xml\n");
    break;
  default:
     printf  ("Killed by signal %d. Please check the Crash LOG in ./upc_log_detail.xml\n", sig);
     break;
  }
    
  exit(-1);
}

//-------------------------------------------------------
//-------------------------------------------------------
void
CleanUpSetUp()
{
    ev_set_cleanup((void *) SigHandler);
    signal (SIGHUP,  SigHandler); // 1 hangup
    signal (SIGINT,  SigHandler); // 2 interrupt 
    signal (SIGQUIT, SigHandler); // 3 quit 
    signal (SIGILL,  SigHandler); // 4 illegal instruction (not reset when caught)
    signal (SIGTRAP, SigHandler); // 5 trace trap (not reset when caught) 
    signal (SIGABRT, SigHandler); // 6 used by abort, replace SIGIOT in the future 
#ifndef LINUX
    signal (SIGEMT,  SigHandler); // 7 EMT instruction 
#endif
    signal (SIGFPE,  SigHandler); // 8 floating point exception
    signal (SIGBUS,  SigHandler); // 10 bus error
    signal (SIGSEGV, SigHandler); // 11 segmentation violation
    signal (SIGSYS,  SigHandler); // 12 bad argument to system call
    signal (SIGPIPE, SigHandler);// 13 write on a pipe with no one to read it
    signal (SIGTERM, SigHandler); // 15 software termination signal from kill
#ifndef LINUX
    signal (SIGTSTP, SigHandler); // 24  user stop requested from tty
#endif

} /* CleanUpSetUp */



void GetSearchPaths()
{
    std::map<UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
    if (supportObjs.find(ProgramData::UnisonType::TestProgram) != supportObjs.end()) {
        std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[ProgramData::UnisonType::TestProgram];
        std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator testProgIter;
        for (testProgIter = objList.begin(); testProgIter != objList.end(); testProgIter++) {
            ProgramData::BaseObject& baseObj = *(*testProgIter);
            ProgramData::TestProgram& testProg = (*dynamic_cast<ProgramData::TestProgram*>(&baseObj));
            std::string siteConfigName;
            if (testProg.siteConfigurationName) {
                siteConfigName =  *testProg.siteConfigurationName;
                PatCompile::SetSiteConfigName(*testProg.sourceLocation, siteConfigName);
            }
            std::vector<Field<std::string>>::iterator searchIter;
            for (searchIter = testProg.searchPaths.begin(); searchIter != testProg.searchPaths.end(); searchIter++) {
                std::string spath = *(*searchIter);
                PatCompile::AddSearchPath(spath);
            }
        }
    } 
}


void GetSupportObjects(std::map<UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs, 
                       std::vector<std::shared_ptr<BaseObject>>&  objects)
{
  std::set<UnisonType> targetTypes;
  targetTypes.insert(ProgramData::UnisonType::AdapterBoard);
  targetTypes.insert(ProgramData::UnisonType::AliasMap);
  targetTypes.insert(ProgramData::UnisonType::PinGroup);
  targetTypes.insert(ProgramData::UnisonType::PatternSetup);
  targetTypes.insert(ProgramData::UnisonType::TestProgram);
  targetTypes.insert(ProgramData::UnisonType::ExternalReference);

  std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator objIter;
  for (objIter = objects.begin(); objIter != objects.end(); objIter++) {
      UnisonType objType = *((*objIter)->unisonType);
      if (targetTypes.find(objType) != targetTypes.end()) {
          if (supportObjs.find(objType) ==  supportObjs.end()) {
              std::vector<std::shared_ptr<ProgramData::BaseObject>> objPtrLoist;
              supportObjs[objType] = objPtrLoist;
          }
          if (objType == ProgramData::UnisonType::ExternalReference) {
              ProgramData::BaseObject& baseObj = *(*objIter);
              ProgramData::ExternalReference& externalRef = (*dynamic_cast<ProgramData::ExternalReference*>(&baseObj));
              GetSupportObjects(supportObjs, externalRef.childObjects);
          }
          else {
              std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[objType];
              objList.push_back(*objIter);
          }
      }
  }
  
}
                       

//---------------------------------------

int ParseExternalFiles(const char* eva_file)
{
  int status = 0;

  if (Encryption::IsEncryptedFile(eva_file))
  {
    status = -1;
    std::cout << "Error: File " << eva_file << " is encrypted. upc does not support encrypted programs." << std::endl;
    return status;
  }

  const char * def_pathname = NULL;
  int missing_file = FALSE;

  const char* epc_inc_file = eva_file;

  std::map<UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
  std::string  unaFile(eva_file);
  UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(unaFile);
  if (programData.errors.empty()) {
      std::vector<std::shared_ptr<BaseObject>>  objects = programData.objects;
      GetSupportObjects(supportObjs, objects);
  }
  else {
      status = -1;
      for (auto errIter = programData.errors.begin(); errIter != programData.errors.end(); errIter++) {
          std::cout << "Error: " << errIter->location << "- " << errIter->message << std::endl;
      }
  }


  GetSearchPaths();
  if (status == 0) {
    // Now load all the application library files found in SearchPath
    typedef DLLSearchPath<VMemArray, EV_RefString> DLLSrchPath;
    DLLSrchPath srchPath;
    // Load the SiteConfiguration and Search Path information
    if (PatCompile::GetSiteConfigName() != NULL) {
      srchPath.setSiteConfigName(PatCompile::GetSiteConfigName());
    }
    int numSeatchPaths = PatCompile::GetNumSearchPaths();
    for (int spIdx = 0; spIdx < numSeatchPaths; ++spIdx) {
      srchPath.addSearchPath(PatCompile::GetSearchPath(spIdx));
    }
    // Process the SiteConfiguration and Search Path to generate paths to search
    srchPath.generateLoadedPaths();
    // Get list of .unl files in the Search Path
    EV_RefStrAry unlFiles;
    srchPath.getAllUNLFiles(GetDefaultPath(eva_file), unlFiles); // defaultPath is where .una lives and used to resolve "." or ".." in the search path
    unsigned numUnlFiles = unlFiles.getTotal();
    for (int unlIdx = 0; unlIdx < numUnlFiles; ++unlIdx) {
      const char *unl_file = unlFiles[unlIdx];
      PatCompile::SetFileName(unl_file);
      UnisonProgramData unlProgramData = AsciiIO::ParseUnisonSyntax(unl_file);
      std::vector<std::shared_ptr<BaseObject>>  unlObjects = unlProgramData.objects;
      GetSupportObjects(supportObjs, unlObjects);
      if (status != 0) {
        return status;
      }
      if (PatCompile::GetNumParseErrors() > 0) return  -1;
    }
  }

  return status;
}



//-------------------------------------------------------
// Compile the pattern in the specified file.
//-------------------------------------------------------
int compile_pattern (const char* objname,
                     const char* filename, 
		     int& recreate_includes, 
		     int& parse_includes,
		     int dvm_mode)
{
  // check to see if this file needs to be recompiled.
  int status = 0;
  int epf_has_write_rights = TRUE;
  if (force_compile == TRUE || PatCompile:: RecompileRequired(filename, epf_has_write_rights))
    {
      int done = FALSE;
      int pass = 0;
      PatCompile::StartPatternTimer();

      PatCompile::SetSecondPassFlag(FALSE);

      while (done == FALSE && pass < 2)
	{
  
	  // this is the start of a new compile, delete the old test program
	  // object and create a new one.
	  if (test_prog != NULL)
	    {
	      delete test_prog;
	      PatCompile::Reset(parse_includes);
	    }
	  
	  // create the test program object, it will store all the alias map,
	  // pins, pin groups and signal headers used to compile the patterns.
	  // and 
	  test_prog = new SAC_TestProg; 
	  
	  // parse the include files if they  exist
	  if (include_files != NULL && parse_includes)
	    {
	      int num_includes = include_files->LargestDefined() +1;
	      for (int incindex = 0; incindex < num_includes; incindex++)
		{
		  // parse the include file
		  const char* include_file = (*include_files)[incindex];
		  if (FileExists(include_file) == FALSE)
		    {
		      printf ("Error, include file does not exist (-I %s)\n", include_file);
		      status = -1;
		      return status;
		    }
		  
		  // tell the pattern compile object the name and path of the 
		  // file currently being parsed
		  PatCompile::SetFileName(include_file);
		  status = ParseExternalFiles(include_file);
		  if (status != 0) {
		      printf ("Error, parsing include file\n");
		      return status;
		  }
  
		  if (PatCompile::GetNumParseErrors() > 0) return  -1;
		}
	    }
	  

	  // load all the objects needed to compile the pattern.
	  // (loads, pin_groups, signal_headers, waveform_table/alias_map)
	  status = PatCompile::LoadDependentObjects();
	  if (status != 0)
	    {
	      // error in loading dependent objects.
	      status = ErrorInDependents;
	      return status;
	    }
	  
	  // done parsing the dependent objects, starting to parse the pattern
	  // evo files. Abort compile if any objects but pattern objects are
	  // found in the evo file.
	  PatCompile::SetPatternParseInProgress();
	  
	  
	  // tell the pattern compile object the name and path of the 
	  // file currently being parsed
	  PatCompile::SetFileName(filename);
	  PatCompile::SetObjectName(objname);

          struct stat stat_attr;
          status = stat(filename, &stat_attr);
          if (status != -1) {
	      if ((stat_attr.st_mode & S_IFMT) == S_IFDIR) {
		  printf ("Error, cannot compile pattern %s, the source: ", objname);
		  PatCompile::PrintPath(filename);
		  printf (" is a directory and it should be a file\n");
		  status =-1;
		  return status;
	      }
	  }

	  int compressed_file = FALSE;
	  if (PatCompile::CheckForSemaphore () == 0)
	    {

	      SAPCompressionType compression_type;
	      FILE* fileptr_to_parse = NULL;
	      if (PatCompile::CompressedFile(filename, compression_type))
		{
		  compressed_file = TRUE;
		  fileptr_to_parse = PatCompile::UncompressFile(filename, compression_type);
		  if (fileptr_to_parse == NULL)
		    {
		      return ErrorInDecompress;
		    }
		  else 
		    PatCompile::SetDecompFilePtr(fileptr_to_parse);
		}
	      else
		{
		  fileptr_to_parse = fopen64(filename, "r");
		}
	      
	      // compile the pattern file.
	      try
	      {
		  status = ParseFile(fileptr_to_parse, filename);
		  if (compressed_file)
		      {
			  pclose(fileptr_to_parse);
			  PatCompile::SetDecompFilePtr(NULL);
		      }
		  else
		      if(fileptr_to_parse) fclose(fileptr_to_parse);
		  
		  PatCompile::RemoveSemaphore ();
                  if (status != 0) {
                      // A lex/Yacc error has happened. Make sure the error is processed and the upf file is removed.
                      PatCompile::ClosePatternWithErrors(0);
                      status = -1;
                  }
 		  if (PatCompile::GetTIPat() == NULL) {
 		      PatCompile::RemoveEpfFile();
 		      DisplayError(PatCompile::GetFileName(), 0, 1,"the file does not contain pattern object data.");
 		      status = -1;
 		  }
	      }
	      catch (...)
	      {
		  PatCompile::RemoveSemaphore ();
		  exit(1);	// The original code just called exit. I'm not certain that is the right thing to do.
	      }

	    }

          done = TRUE;
	  
	  // prepare for the next pattern to compile
	  PatCompile::RemoveHeaderIds();
	  PatCompile::RemoveHeaderIdsUsed();
	  recreate_includes = TRUE;

	  // if another pattern is to be compiled with the same includes (i.e. 
	  // epc -I inca pat1 pat2 pat3), do not reparse the includes, just 
	  // recreate the dependent objects for the data in the PatCompile
	  // object.
	  parse_includes = FALSE;

	}
      
    }

  if (epf_has_write_rights == FALSE)
    status = -1;

  return status;
}

//---------------------------------------
// returns the default path based on the program path
// only computes path once, otherwise returns previous results
const char *GetDefaultPath( const char * parent )
{
    static char* def_pathname = NULL;
  
    if ( strlen(parent) != 0 ) {
	// get the pathname to the parent file which contained this external
	// reference
	const string parent_file_name = parent;
	string pathname = parent_file_name;
	// strip of the file name if it exists;
	string::size_type pos = pathname.rfind('/');
	if ( pos <= pathname.length() ) {
	    pathname[pos] = '\0';       // remove filename
	}
	else {
	    pathname = "./";        // point to current directory
	}
	if (def_pathname != NULL ) {
	    delete[] def_pathname;
	}
	def_pathname = new char[pathname.length() + 1];
	strcpy( def_pathname, pathname.data() );
    }
    else if ( def_pathname == NULL ) {
	def_pathname = new char[3];
	strcpy(def_pathname, "./");
    } 
    return def_pathname;
}

// Returns the canonical form of the path
// caller is responcible for deleting the returned string 
char *GetCanonicalPath( const char * path )
{
   if ( path == NULL )
      {
      path = "";
      }
   const char* def_path = GetDefaultPath();
   char * extpath = NULL;
   if ( strlen(path) == 0 )
      {
      extpath = new char[strlen(def_path)+1];
      strcpy(extpath, def_path);
      }
   else
      {
      // check to see the the extpath is a complete pathname or a relative
      // pathname
      if (path[0] != '/' && path[0] != '~' && path[0] != '$')
         {
	 extpath = new char[strlen(path)+ strlen(def_path) + 2];
	 strcpy( extpath, def_path );
	 strcat( extpath, "/" );
	 strcat( extpath, path );
	 }
      else
         {
	 extpath = new char[ strlen(path)+1];
	 strcpy(extpath, path );
	 }
      }
      
   char* returned_path = new char[strlen(extpath)+1];
   strcpy( returned_path, extpath );
   clean_path( returned_path );
   delete [] extpath;
   return returned_path;
}

void CreatePatternMaps()
{
  // check to see if the eva file contained a pattern map object or not. If
  // it contained a pattern map, convert it to ExtRefs;
  
  std::map<UnisonType, std::vector<std::shared_ptr<ProgramData::BaseObject>>>& supportObjs = PatCompile::GetSupportObjects();
  if (supportObjs.find(ProgramData::UnisonType::PatternSetup) != supportObjs.end()) {
      std::vector<std::shared_ptr<ProgramData::BaseObject>>& objList = supportObjs[ProgramData::UnisonType::PatternSetup];
      std::vector<std::shared_ptr<ProgramData::BaseObject>>::iterator patSetupIter;
      for (patSetupIter = objList.begin(); patSetupIter != objList.end(); patSetupIter++) {
          ProgramData::BaseObject& baseObj = *(*patSetupIter);
          ProgramData::PatternSetup& patSetup = (*dynamic_cast<ProgramData::PatternSetup*>(&baseObj));
          std::string patSetupName = *patSetup.name;
          std::string nameSpaceName;
          std::string srcFile = *patSetup.sourceFile;
          std::string sourceLoc = *patSetup.sourceLocation;
          
          PatMap* PatternMap = new PatMap(patSetupName, srcFile, sourceLoc);

          //          if (patSetup.namespaceName) 
          //              PatternMAp->SetNameSpace(nameSpaceName);

          if (patSetup.defaultSourcePath)
              PatternMap->SetDefaultSourcePath(*patSetup.defaultSourcePath);
          if (patSetup.defaultBinaryPath)
              PatternMap->SetDefaultCachePath(*patSetup.defaultBinaryPath);
          

          std::vector<Field<PatternSetup_PatternListRow>>::iterator rowIter;
          for (rowIter = patSetup.patternListRows.begin(); rowIter != patSetup.patternListRows.end(); rowIter++) {

              PatternSetup_PatternListRow& row = *(*rowIter);
              if (row.inherit) continue;
                  
              std::string patName = *row.patternName;
              PatMapRow* PatternMapRow = PatternMap->InsertRow(*row.patternName);
              
                  
              Expression fileNameExp = *row.fileName;
              PatternMapRow->SetFileName(*(fileNameExp.inputString));
              if (row.sourcePath) {
                  Expression srcPath  = *row.sourcePath;
                  PatternMapRow->SetSourcePath(*srcPath.inputString);
              }
              if (row.binaryPath) {
                  Expression binPath  = *row.binaryPath;
                  PatternMapRow->SetCachePath(*binPath.inputString);
              }
              
              if ((row.subRows).size() > 0) {
                  // add an entries for each subRow
                  PatternMapRow->SetContainsExpr();
                  
                  std::vector<Field<PatternSetup_PatternListSubRow>>::iterator subRowIter;
                  for (subRowIter = row.subRows.begin(); subRowIter !=  row.subRows.end(); subRowIter++) {
                      
                      PatternListSubRow* patListSubRow = PatternMapRow->AddPatternListSubRow ();
                      
                      PatternSetup_PatternListSubRow& subRow = *(*subRowIter);
                      std::string fileName = *subRow.file;
                      patListSubRow->PutFile(fileName);
                      
                      if (subRow.path) {
                          std::string srcPath  = *subRow.path;
                          patListSubRow->PutPath(srcPath);
                      }
                      if (subRow.cachePath) {
                          std::string binPath  = *subRow.cachePath;
                          patListSubRow->PutCachePath(binPath);
                      }
                  }
              }
          }
          PatCompile::AddPatMap(PatternMap, sourceLoc);
      }
  }
}

//-------------------------------------------------------
// Compile all the patterns in the specified .eva file.
//-------------------------------------------------------
int CompileEVA(char* eva_file, int dvm_mode)
{
   // This map and typedef are used in checking for duplicate pattern files
   // that have different source or chache paths.
   // tpaths holds the resolved source and resolved cache paths
   // Filename is used for the key in the map

   const char* def_pathname = GetDefaultPath( eva_file );
   
  if (FileExists(eva_file) == FALSE)
    {
      printf ("Error, cannot compile pats in ");
      PatCompile::PrintPath(eva_file);
      printf(", File does not exist\n");
      return -1;
    }

  PatCompile::StartProgramTimer ();
  int status = 0;
  status = ParseExternalFiles(eva_file);
  CreatePatternMaps();
  

  if (PatCompile::GetNumPatMaps() > 0)  {
      PatMapIterator* pmap_iterator = PatCompile::CreatePatMapIterator();
      while ( pmap_iterator->Next() ) {
	  PatMap* pmap = pmap_iterator->GetPatMap();
	  if ( pmap->ConvertToExtRefs(ChkFile, ChkPat) == false )  {
              status = -1;
              printf ("Error, aborting Pattern Compile, no patterns were compiled. \n\n");
              
          }
      }
      
      delete pmap_iterator;
      
      if (status == 0)  {
          // Get the PatternGroup objects that exist in the program.
          // Create a enVision Pattern include (.epi) for each pattern group
          // and create an Compile script for each group.
          ExtRefIterator* extref_iterator = PatCompile::CreateExtRefIterator();
          if (!extref_iterator) {
              printf ("Error, no patterns in ");
              PatCompile::PrintPath(eva_file);
              printf ("\n");
              return -1;
          }
          
          // Found at least one pattern with the same PattenrGroup/AliasMap, now compile
          // each pattern that has a matching PatternGroup/AliasMap.
          extref_iterator->Reset();
          
          // now compile the patterns, find the extrefs which have the same PatternGroup/AliasMap
          // as the current one. 
          while (extref_iterator->SearchForPatNotCompiled() && status != ErrorInDependents)  {
              
              // get the source path, filename and binary path for the
              // pattern to be compiled.
              ExtRef* extref = extref_iterator->GetExtRef();
              def_pathname = GetDefaultPath( extref->GetParentFileName() );
              const char* sp = GetCanonicalPath( extref->GetPathName() );
              string spath = sp;
              if (sp == NULL || sp[0] == '\0') {
                  spath = "./"; 
              }
              const char* resolved_source_path = ResolveObjectFile("", spath.c_str(), TRUE, "");
              
              if (resolved_source_path == NULL) {
                  // should never get here as we prescreened
                  status = ErrorInDependents;
                  delete sp;
                  break;
              }
              
              // When the UOX/UOP changes are done, this code needs to be looped for each digital
              // type that is installed, this will create the destination directory for the upf files.
              // This is the start of the loop
              string path = extref->GetCachePath();
              if (path == "") {
                  path = "./";
              } 
              const char* resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, def_pathname);
              if (resolved_cache_path == NULL) {
                  // should never get here as we prescreened
                  status = ErrorInDependents;
                  delete sp;
                  break;
              }
              
              string full_filename = resolved_source_path;
              full_filename += '/';
              full_filename +=  extref->GetFileName();
              // check to see if the source file exists, if the .uno file
              // does not exist, try to see if a gzip or compressed version
              // of it exists.
              int file_exists = FileExists( full_filename.data() );
              if ( file_exists == FALSE )  {
                  // check to see if the file is gzip compressed
                  full_filename += ".gz";
                  file_exists = FileExists( full_filename.data() );
                  if ( file_exists == FALSE ) {
                      full_filename.replace( full_filename.find( ".gz"), 3, ".Z" );
                      file_exists = FileExists( full_filename.data() );
                      if ( file_exists == FALSE ) {
                          // should never get here as we prescreened
                          status = ErrorInDependents;
                          delete sp;
                          break;
                      }
                  }
              }
              
              // compile the pattern file
              int recreate_includes = FALSE;
              int parse_includes = FALSE;
              status = PatCompile::SetSourcePath(resolved_source_path);
              status |= PatCompile::SetBinaryPath(resolved_cache_path);
              
              if (status == 0 ) {
                  status = compile_pattern (extref->GetCache(), full_filename.data(), recreate_includes, parse_includes, dvm_mode);
              }
              if (status == 0)
                  extref->SetCompiled(TRUE);
              
              // if error in dependents try the next group
              if (status == ErrorInDependents)
                  break;
              delete[] sp;
          }
          
          if (status != ErrorInDependents)   {
              // start the pattern search from the beginning of the list
              extref_iterator->Reset();
              
              // check that all patterns have been compiled
              while (extref_iterator->Next())   {
                  ExtRef* extref = extref_iterator->GetExtRef();
                  if ( !extref->GetCompiled() && extref->GetType() == EXT_PATTERN ) {
                      printf ("Warning, Pattern file %s was not compiled.\n", extref->GetFileName());
                  }
              }
          }
          
          // cleanup the iterators
          delete extref_iterator;
      }
  }
  
  
  PatCompile::StopProgramTimer();
  if (ignore_pattern_compile_time == FALSE)
  	printf ("Total Compile Time = %s\n", PatCompile::GetTimeString(PatCompile::GetProgramTime()));
  
  return status;
}



//-------------------------------------------------------
// Enccypt the upf files used by this program. This copies existing upf files
// to the EncrypedUpf subdir and encrypts the files.
//-------------------------------------------------------
int EncryptUpfs(char* eva_file)
{
   // This map and typedef are used in checking for duplicate pattern files
   // that have different source or chache paths.
   // tpaths holds the resolved source and resolved cache paths
   // Filename is used for the key in the map

    using stgcore::FileAPI::CopyFile;
    using stgcore::FileAPI::Flags;

   const char* def_pathname = GetDefaultPath( eva_file );
   
  if (FileExists(eva_file) == FALSE)
    {
      printf ("Error, cannot compile pats in ");
      PatCompile::PrintPath(eva_file);
      printf(", File does not exist\n");
      return -1;
    }

  PatCompile::StartProgramTimer ();
  int status = 0;
  status = ParseExternalFiles(eva_file);
  CreatePatternMaps();
  
  // check to see if the eva file contained a pattern map object or not. If
  // it contained a pattern map, convert it to ExtRefs;
  if (PatCompile::GetNumPatMaps() > 0)
    {
      PatMapIterator* pmap_iterator = PatCompile::CreatePatMapIterator();
      while ( pmap_iterator->Next() )
	{
	  PatMap* pmap = pmap_iterator->GetPatMap();
	  if ( pmap->ConvertToExtRefs(ChkFile, ChkPat) == false )
	     {
	     status = -1;
	     printf ("Error, aborting Pattern Compile, no patterns were compiled. \n\n");

	     }
	}

      delete pmap_iterator;
    }

  if (status == 0)
    {
      // Get the PatternGroup objects that exist in the program.
      // Create a enVision Pattern include (.epi) for each pattern group
      // and create an Compile script for each group.
      ExtRefIterator* extref_iterator = PatCompile::CreateExtRefIterator();
      if (!extref_iterator) {
	  printf ("Error, no patterns in ");
	  PatCompile::PrintPath(eva_file);
	  printf ("\n");
	  return -1;
      }

	  // Found at least one pattern with the same PattenrGroup/AliasMap, now compile
	  // each pattern that has a matching PatternGroup/AliasMap.
	  extref_iterator->Reset();

	  // now compile the patterns, find the extrefs which have the same PatternGroup/AliasMap
	  // as the current one. 
	  while (extref_iterator->SearchForPatNotCompiled() && status != ErrorInDependents)
	    {

	    // get the source path, filename and binary path for the
	    // pattern to be compiled.
	    ExtRef* extref = extref_iterator->GetExtRef();
	    def_pathname = GetDefaultPath( extref->GetParentFileName() );
	    const char* sp = GetCanonicalPath( extref->GetPathName() );
            string spath = sp;
            if (sp == NULL || sp[0] == '\0') {
                spath = "./"; 
            }
	    const char* resolved_source_path = ResolveObjectFile("", spath.c_str(), TRUE, "");
        
            if (resolved_source_path == NULL) {
                // should never get here as we prescreened
                status = ErrorInDependents;
                delete sp;
                break;
            }
	    
            // When the UOX/UOP changes are done, this code needs to be looped for each digital
            // type that is installed, this will create the destination directory for the upf files.
            // This is the start of the loop
            string path = extref->GetCachePath();
            if (path == "") {
               path = "./";
            } 
            const char* resolved_cache_path = ResolveObjectFile("", path.data(), TRUE, def_pathname);
            if (resolved_cache_path == NULL) {
                // should never get here as we prescreened
                status = ErrorInDependents;
                delete sp;
                break;
            }
             
	    string full_filename = resolved_source_path;
	    full_filename += '/';
	    full_filename +=  extref->GetFileName();
	    // check to see if the source file exists, if the .uno file
	    // does not exist, try to see if a gzip or compressed version
	    // of it exists.
	    int file_exists = FileExists( full_filename.data() );
	    if ( file_exists == FALSE )
	       {
	       // check to see if the file is gzip compressed
	       full_filename += ".gz";
	       file_exists = FileExists( full_filename.data() );
	       if ( file_exists == FALSE )
		  {
		  full_filename.replace( full_filename.find( ".gz"), 3, ".Z" );
	          file_exists = FileExists( full_filename.data() );
		  if ( file_exists == FALSE )
		     {
		     // should never get here as we prescreened
		     status = ErrorInDependents;
		     delete sp;
                     break;
		     }
		  }
	        }
		
	      // encrypt the pattern file
	      int recreate_includes = FALSE;
	      int parse_includes = FALSE;
	      status = PatCompile::SetSourcePath(resolved_source_path);
	      status |= PatCompile::SetBinaryPath(resolved_cache_path);

	      if (status == 0 )
              {
                  boolean hasWrites = TRUE;
                  if (PatCompile:: RecompileRequired(full_filename.data(), hasWrites) == false) {
                      
                      // encrypt the existing upf file
                      std::string origFile(full_filename.data());
                      if (origFile.find(".gz") != std::string::npos)
                          origFile.resize(origFile.find(".gz"));
                      
                      origFile.replace(origFile.find("uno"), 3, "upf");
                      std::string origUpf(resolved_cache_path);
                      std::string encryptedFile(resolved_cache_path);
                      encryptedFile += "/./encryptedUpfs";

                      PatCompile::CreateDirPath(encryptedFile.c_str());

                      std::string patFileName = std::string(&origFile[origFile.rfind("/")]);
                      encryptedFile += patFileName;
                      origUpf += patFileName;
                      
                      std::cout << "encryping" << origUpf << std::endl;                    
                      CopyFile(origUpf, encryptedFile, stgcore::Encryption::StreamKey::Program, Flags::Default | Flags::Encrypt);
                  }
              }

	      if (status == 0)
		  extref->SetCompiled(TRUE);

	      // if error in dependents try the next group
	      if (status == ErrorInDependents)
		break;
            delete[] sp;
	    }

      if (status != ErrorInDependents)
	{
	  // start the pattern search from the beginning of the list
	  extref_iterator->Reset();
	  
	  // check that all patterns have been compiled
	  while (extref_iterator->Next())
	    {
	      ExtRef* extref = extref_iterator->GetExtRef();
	      if ( !extref->GetCompiled() && extref->GetType() == EXT_PATTERN ) {
		printf ("Warning, Pattern file %s was not compiled.\n", extref->GetFileName());
	      }
	    }
	}

      // cleanup the iterators
      delete extref_iterator;
      
    }

  PatCompile::StopProgramTimer();
  if (ignore_pattern_compile_time == FALSE)
  	printf ("Total Compile Time = %s\n", PatCompile::GetTimeString(PatCompile::GetProgramTime()));

  return status;
}


//-------------------------------------------------------
// Write header comments in the file (do not edit etc)
//-------------------------------------------------------
void WriteHeaderComments(FILE* file, int ShellScript, const char* source)
{
  char comment[4];
  if (ShellScript)
    strcpy(comment, "#");
  else
    strcpy(comment, "//");
  fprintf (file, "%s===================================================================\n", comment);
  fprintf (file, "%s This file was machine generated by running the following command: \n", comment);  
  fprintf (file, "%s \n", comment);
  fprintf (file, "%s     epc -g %s \n", comment, source);
  fprintf (file, "%s===================================================================\n", comment);
  fprintf (file, "\n");
}

void GenerateCommandString(FILE * compile_patsetuppats_file, const char * def_pathname, const char * src_path, const char * binary_path, char * una_file, const char * patfilename, char** argv)
{
    fprintf (compile_patsetuppats_file, "%s ", argv[0]);
    if (PatCompile::GetIgnorePatCompileTimeFlag())
        fprintf (compile_patsetuppats_file, "-ipct ");

    fprintf (compile_patsetuppats_file, "-I %s ", una_file);
    if (src_path == NULL)
        fprintf (compile_patsetuppats_file, "-sp %s ",def_pathname); 
    else  {
        if (strcmp (def_pathname, "./") == 0)
            fprintf (compile_patsetuppats_file, "-sp '%s' ",src_path); 
        else  {
            const char* source_def_pathname = GetCanonicalPath(src_path );
            fprintf (compile_patsetuppats_file, "-sp '%s' ",source_def_pathname);
            delete[] source_def_pathname;
        }
    }
    if (binary_path == NULL) {
        fprintf (compile_patsetuppats_file, "-bp '%s' %s.uno\n",def_pathname, patfilename);
    }
    else {
        if (strcmp (def_pathname, "./") == 0) {
            fprintf (compile_patsetuppats_file, "-bp '%s' %s.uno\n",binary_path, patfilename);
        }
        else {
            const char* cache_def_pathname = GetCanonicalPath( binary_path );
            fprintf (compile_patsetuppats_file, "-bp '%s' %s.uno\n",cache_def_pathname, patfilename);
            delete[] cache_def_pathname;
        }
    }
}

//-------------------------------------------------------
// Generate the files needed to compile the patterns that
// are contained in the specified eva file.
//-------------------------------------------------------
int GenerateFiles(char* una_file, int argc, char** argv)
{

  if (FileExists(una_file) == FALSE)
    {
      printf ("Error, cannot parse ");
      PatCompile::PrintPath(una_file);
      printf (", File does not exist\n");
      return -1;
    }

  printf ("Generating upc compile files for %s:\n", una_file);

  // get the pathname to the .una file.
  const char * def_pathname = GetDefaultPath( una_file );
  int status = 0;
  status = ParseExternalFiles(una_file);
  if (status == 0) {
      CreatePatternMaps();
      
      if (PatCompile::GetNumPatMaps() == 0) {
	  perror ("Error, cannot create the CompilePatterns script, program contains no PatternsSetup objects");
	  goto generror;
      }
	  
      // create the CompilePatterns shell script file
      FILE* compile_pats_file = fopen("CompilePatterns", "w");
      if (compile_pats_file == NULL)
	  {
	      perror ("Error, cannot create the CompilePatterns script");
	      goto generror;
	  }
      
      printf ("   Creating CompilePatterns script\n");
      
      fprintf (compile_pats_file,"#!/bin/csh -f\n\n"); 
      WriteHeaderComments(compile_pats_file, TRUE, una_file);
      
      fprintf (compile_pats_file, "date\n");
      

      PatMapIterator* pmap_iterator = PatCompile::CreatePatMapIterator();
      while (pmap_iterator->Next())  {
	  // create a compile scripts for the pattern contain in this pattern map

	  PatMap* pmap = pmap_iterator->GetPatMap();
	  const char* map_name = pmap->GetName();
	  int map_name_len = (map_name) ? strlen(map_name) : 0;

	  const char* parent_file_name = pmap->GetParentFileName();
	  const char* def_src_path = pmap->GetDefaultSourcePath();
	  const char* def_binary_path = pmap->GetDefaultCachePath();
	  const char* def_pathname = GetDefaultPath(parent_file_name );

	  
	  char* compile_script = new char [map_name_len + 13];
	  sprintf (compile_script, "%s_CompilePats", map_name);
	  printf ("   Creating %s compile script\n", compile_script);
	  
	  // create the PatternSetup compile script
	  FILE* compile_patsetuppats_file = fopen(compile_script, "w");
	  if (compile_patsetuppats_file == NULL)  {
	      delete pmap_iterator;
	      delete[] compile_script;
	      perror ("Error, cannot create the PatternSetup compile script");
	      goto generror;
	  }
	  
	  // add command to execute the PatternSetup compile script from
	  // the main compile script
	  fprintf (compile_pats_file,"%s\n", compile_script); 
	  
	  fprintf (compile_patsetuppats_file,"#!/bin/csh -f\n\n"); 
	  WriteHeaderComments(compile_patsetuppats_file, TRUE, una_file);

	  int num_pmap_rows = pmap->GetNumRows();
	  for (int pmap_row_index = 0; pmap_row_index < num_pmap_rows; pmap_row_index++) {
	      PatMapRow* pmap_row = pmap->GetRow(pmap_row_index);
	      if (pmap_row != NULL) {
                  if (pmap_row->ContainsExpr()) {
                      int num_subrows = pmap_row->GetNumPatternListSubRow();
                      for(int subrow_index = 0; subrow_index < num_subrows; subrow_index++) {
                          PatternListSubRow* SubRowPtr = pmap_row->GetPatternListSubRow(subrow_index);
                          if (SubRowPtr == NULL)
                              continue;
                          const char* filename = SubRowPtr->GetFile();
                          if (filename == NULL || filename[0] == '\0') filename = pmap_row->GetFileName();
                          if (filename == NULL || filename[0] == '\0') filename = pmap_row->GetPatternName();
                          const char* src_path = SubRowPtr->GetPath();
                          if (src_path == NULL || src_path[0] == '\0') src_path = pmap_row->GetSourcePath();
                          if (src_path == NULL || src_path[0] == '\0') src_path = def_src_path;
                          const char* binary_path = SubRowPtr->GetCachePath();
                          if (binary_path == NULL || binary_path[0] == '\0') binary_path = pmap_row->GetCachePath();
                          if (binary_path == NULL || binary_path[0] == '\0') binary_path = def_binary_path;
                          GenerateCommandString(compile_patsetuppats_file, def_pathname, src_path, binary_path, una_file, filename, argv);
                      }
                  }
                  else {
                      const char* src_path = pmap_row->GetSourcePath();
                      if (src_path == NULL || src_path[0] == '\0')
                          src_path = def_src_path;
                      const char* binary_path = pmap_row->GetCachePath();
                      if (binary_path == NULL || binary_path[0] == '\0')
                          binary_path = def_binary_path;
                      const char* patname = pmap_row->GetFileName();
                      GenerateCommandString(compile_patsetuppats_file, def_pathname, src_path, binary_path, una_file, patname, argv);
                  }
	      }
	  }
	  
	  // close the pattern group compile script for this pattern group
	  status = fclose (compile_patsetuppats_file);
	  if (status != 0)	  {
	      delete pmap_iterator;
	      delete[] compile_script;
	      perror ("Unable to write pattern group compile script");
	      goto generror;
	  }
	  
	  // add execute rights to the script 
	  chmod(compile_script, S_IRWXU | S_IRWXG | S_IRWXO);
	  delete[] compile_script;

      }
      
      delete pmap_iterator;

      fprintf (compile_pats_file, "date\n");
      
      // close the main compile script
      status = fclose (compile_pats_file);
      if (status != 0)
	  {
	      perror ("Unable to write CompilePatterns script");
	  }
      
      // add execute rights to the CompilePatterns script 
      chmod("CompilePatterns", S_IRWXU | S_IRWXG | S_IRWXO);
      
  }
      

  printf ("File Generation Complete \n\n");

generror:
  return status;
}



//-----------------------------------------------------------------------------
//
// If a shared library has a valgrind issue such as a memory leak, but the
// library is unloaded before the process ends, then valgrind is not able to
// translate stack addresses to function names and line numbers.
//
// By re-running the process with valgrind and setting this environment
// variable, information about the addresses will be printed. E.g:
//
//     LTXC_DEBUG_DUMP_ADDRESS 0x12345678 0x98765432 <etc>
//
//-----------------------------------------------------------------------------

static void debugDumpDriverAddresses()
{
	char *env = getenv("LTXC_DEBUG_DUMP_ADDRESS");

	while (env && *env)
	{
		char *next;
		intptr_t address = strtol(env, &next, 0);

		if (address)
		{
			std::cout << std::hex;
			std::cout << "Address: " << address << std::endl;

			Dl_info info;
			if (dladdr((void *)address, &info))
			{
				std::cout << "Fname:   " << info.dli_fname << std::endl;
				std::cout << "Fbase:   " << info.dli_fbase << std::endl;
				std::cout << "Sname:   " << (info.dli_sname ? info.dli_sname : "") << std::endl;
				std::cout << "Saddr:   " << info.dli_saddr << std::endl;

				std::cout << "Offset:  " << address << " - " << info.dli_fbase << " = " << (address - reinterpret_cast<intptr_t>(info.dli_fbase)) << std::endl;
				if (info.dli_saddr)
					std::cout << "Offset:  " << info.dli_saddr << " - " << info.dli_fbase << " = " << (reinterpret_cast<intptr_t>(info.dli_saddr) -
                                                                                                       reinterpret_cast<intptr_t>(info.dli_fbase)) << std::endl;
			}

			std::cout << std::dec;
			env = next;
		}
		else
			env = 0;
	}
}



const char* GetLibraryPath()
{
    static char libpath[PATH_MAX];
    readlink("/proc/self/exe", libpath, sizeof(libpath));
    //back up two / to get to customer
    for (int index = 0; index < 2; index++) {
	char* slash_loc = strrchr(libpath, '/');
	if (slash_loc) *slash_loc = '\0';
    }

    // concatinate the "/lib64" to path

    strcat(libpath, "/lib64");

    return (const char*)libpath;
}


namespace bfs = boost::filesystem;

void LoadLibraries(list<void *>& dl_list, const char* lib_path, const char* lib_type_name, int mode)
{
    FILE *dl;   // handle to read directory
    char command_str[PATH_MAX];
    sprintf(command_str, "ls %s/lib*%s.so", lib_path, lib_type_name);  // command

    // get the names of all the dynamic libs (.so files) in the current dir
    dl = popen(command_str, "r");
    if(!dl){
	perror("Cannot open dynamic libraries");
	exit(-1);
    }

    void *dlib;
    char name[1024];
    const unsigned int BUF_SIZE = 1024;
    char in_buf[BUF_SIZE]; // input buffer for lib names

    while(fgets(in_buf, BUF_SIZE, dl)){
	// trim off the whitespace
	char *ws = strpbrk(in_buf, " \t\n");
	if(ws) *ws = '\0';
	// append ./ to the front of the lib name

        dlib = dlopen(in_buf, mode );
	if(dlib == NULL){
	    cerr << dlerror() << endl;
	    exit(-1);
	}

	// add the handle to our list
	dl_list.insert(dl_list.end(), dlib);
    }
    pclose(dl);
}

void LoadDynamicLibraries(list<void *>& dl_list)
{
    const char* libpath = GetLibraryPath();
    LoadLibraries(dl_list, libpath, "UTL_DigitalUpcSupport", RTLD_NOW | RTLD_GLOBAL);
    LoadLibraries(dl_list, libpath, "_UpcSupport", RTLD_NOW | RTLD_GLOBAL);
    LoadLibraries(dl_list, libpath, "_UpcDigital", RTLD_NOW);
    debugDumpDriverAddresses();
}


static bool handleTpraFile(const int argc, char** argv)
{
    bfs::path path;
    for (int idx = 1; idx < argc; ++idx)
    {
        if (strcmp(argv[idx], "-notpra") == 0)
            return false;

        if ( ((strcmp(argv[idx], "-c") == 0) || (strcmp(argv[idx], "-I") == 0)) && idx + 1 < argc && argv[idx + 1][0] != '-')
        {
            path = argv[idx + 1];
            if (!bfs::exists(path) || path.extension() != ".una")
                return false;
        }
    }

    if (path.empty())
        return false;

    // invalid .tpra or .tpra has the same release as the current
    UTL::TPRA::TpraDetails info(path.string());
    if (!info.Valid() || (info.GetVersion() == LTXC::Cosmos::FileUtil::getTargetName() &&
                                info.GetBuildNumber() == LTXC::Cosmos::FileUtil::getBuildNumber()))
        return false;

    // Set the TPRA file var so Unison in Containers can know about the TPRA context
    auto tpra_path = path;
    tpra_path.replace_extension("tpra");
    setenv("LTXC_TPRA_FILE", tpra_path.c_str(), 1);

    // get new executable path
    string exePath = "/opt/ltx/releases/" + info.GetVersion();
    if (!info.GetBuildNumber().empty())
        exePath +=  "/updates/" + info.GetBuildNumber();

    std::string customerDir = exePath + "/" + LTXC::Cosmos::FileUtil::getArchName();
    exePath = customerDir + "/bin/upc";
    if (!bfs::exists(exePath))
        return false;

    // build command with the same arguments
    std::ostringstream ostrm;
    ostrm << exePath;
    for (int idx = 1; idx < argc; ++idx)
        ostrm << " " << argv[idx];

    // Set customer dir for older upc's that don't set it
    setenv("CUSTOMER_DIR", customerDir.c_str(), 1);

    // execute command
    system(ostrm.str().c_str());

    return true;
}


//-------------------------------------------------------
//-------------------------------------------------------
int ltx_main (int argc, char** argv)
{

   // start PatternCompiler using release in .tpra if different
   if (handleTpraFile(argc, argv))
       return 0;


  char filelist[PATH_MAX];
  char buff[PATH_MAX];

  if (CheckArguments(argc, argv))
    {
      DisplayUsage();
      return -1;
    }


  // disable the flexfile lock file (the lock file is created by epc in
  // the PatCompile::ParseFile
  EVf_FlexFile::OverrideFileLock();


  int verbose_errors = FALSE;
  int scan_pattern = FALSE;

  int status = 0;	
  
  // recreate includes is true when a -I options follows the compile of a pattern,
  // if this is the case the includes data member needs to be recreated and the
  // includes need to be reparsed. This happens in the following case:
  // epc -I inc1 -I inc2 pat2 -I inc3 pat3. The when the first -I options is processed
  // recreate_includes is TRUE and parse_includes is set to TRUE. The recreate
  // includes flag cause all the old includes to be removed, durring processing of
  // the first -I the recreate_includes flag is set FALSE, so the next -I just adds
  // to the list. When the pattern is compiled, recreate includes is set TRUE so
  // the next -I it sees will clear out the old includes.

  int recreate_includes = TRUE;
  int parse_includes = TRUE;
  PatCompile patcomp;
  SAC_ExecMode mode = SAC_CompileFile;

  int dvm_mode = TRUE;
  CleanUpSetUp();

  int arg = 1;

  // Load the dynamic libraries that are required to compile the patterns.
  list<void *> dl_list;  // list to hold handles for dynamic libs

  LoadDynamicLibraries(dl_list);

  // UDIG HELP phase 1 is for X series MSDI and does not use gwids. There is currently no way to get
  // the aliasgroupid from the old MSDI alias map object. When the new AliasMap object exist this will
  // be possible.
  PatCompile::SetGwidsFlag(false);
  PatCompile::SetPSelIdsFlag(false);
  PatCompile::SetDirFlag(false);


  // create an array of the digital types
  list<void *>::iterator itr;
  map<string, SACDigitalMaker*, less<string> >::iterator fitr;
  for(fitr=SACDigRegistration.begin(); fitr!=SACDigRegistration.end(); fitr++){
      SACDigital* dig = fitr->second();
      string digtypeName = fitr->first;

      // Register valid digital type names
      EVP_DigitalId digtype(digtypeName.c_str(), true);  
      PatCompile::SetDigitalObj(digtypeName, dig);
      SACDigitals.push_back(dig);
  }

  // default the digital type to D96 if it has not been set.
  char* digital_type = PatCompile::GetDigitalType();
  if (digital_type == NULL) {
      digital_type = new char[4];
      strcpy(digital_type, "D96");
      PatCompile::SetDigitalType(digital_type);
  }

  for (arg = 1; arg < argc; arg++)
    {

      if (strcmp(argv[arg],"-g")== 0)
	{
	  mode = SAC_Generate; 
	  status = GenerateFiles(argv[arg+1], argc, argv);
	  arg++;
	}
      else if (strcmp(argv[arg],"-ipct") == 0)
	{
	 // PatCompile::IgnoreSizeChecks();
	  PatCompile::IgnorePatCompileTime();
	}
      else if (strcmp(argv[arg],"-scan_compression") == 0)
	{
	  arg++;
	  if (strcmp (argv[arg], "LEGACY") == 0)
	    PatCompile::SetScanBinaryType(EVP_LegacyScanBinary);
	  else if (strcmp(argv[arg],"HW") == 0)
	    PatCompile::SetScanBinaryType(EVP_SeaOfScanBinary);
	  else
	    PatCompile::SetScanBinaryType(EVP_BothBinaries);
	}
      else if (strcmp(argv[arg],"-c") == 0)
	{

	  mode = SAC_CompileEVA; 

	  // If the -ct was used on the command line set the variable to
	  // force translation of all CPM/DPM pattern (execpt for scan)
	  status = CompileEVA (argv[arg+1], dvm_mode);
	  PatCompile::Reset(TRUE);
	  arg++;

	  //	  printf ("arg -c status = %d \n",status);

	}
      else if (strcmp(argv[arg],"-e") == 0)
	{

 	  mode = SAC_EncryptUpfs; 

	  // If the -ct was used on the command line set the variable to
	  // force translation of all CPM/DPM pattern (execpt for scan)
	  status = EncryptUpfs (argv[arg+1]);
	  PatCompile::Reset(TRUE);
	  arg++;

	  //	  printf ("arg -c status = %d \n",status);

	}
     else if (strcmp(argv[arg],"-f") == 0)
       {
	 force_compile = TRUE;
       }

     else if (strcmp(argv[arg],"-fGWID") == 0) // Non documented switch to force creation of GWID
       {
	 PatCompile::SetGwidsFlag(TRUE);
       }

     else if (strcmp(argv[arg],"-fPSELID") == 0) // Non documented switch to force creation of PSelId
       {
	 PatCompile::SetPSelIdsFlag(TRUE);
       }

     else if (strcmp(argv[arg],"-fDIRID") == 0) // Non documented switch to force creation of DirId
       {
	 PatCompile::SetDirFlag(TRUE);
       }

      else if (strcmp(argv[arg],"-I")== 0)
	{
	  if (recreate_includes)
	    {
	      delete include_files;
	      include_files = new CharPtrArray(BASE_SHARED_SHMINFO, 3,0);
	    }

	  // get the name of the include file and add it to the list of
	  // include files.
	  (*include_files)[include_files->LargestDefined()+1] = argv[arg+1];
	  recreate_includes = FALSE;
	  parse_includes = TRUE;
	  arg++;
	}
      else if (strcmp(argv[arg], "-v") == 0)
	{
	  verbose_errors = TRUE;
	  PatCompile::SetVerboseCheckFlag(verbose_errors);
	}
      else if (strcmp(argv[arg], "-h") == 0)
	{
	       DisplayUsage();
	       goto error;
	}
      else if (strcmp(argv[arg], "-nv") == 0)
	{
	  verbose_errors = FALSE;
	  PatCompile::SetVerboseCheckFlag(verbose_errors);
	}
      else if (strcmp(argv[arg], "-nt") == 0)
	{
	  verbose_errors = FALSE;
	  PatCompile::DoNotTranslatePatterns();
	}
      else if (strcmp(argv[arg], "-bp") == 0)
	{
	  // get the path to put the binary files into (defaults to "./")
	  status = PatCompile::SetBinaryPath(argv[arg+1]);
	  if (status != 0)
	    {
	      goto error;
	    }
	  arg++;
	}
      else if (strcmp(argv[arg], "-sp") == 0)
	{
	  // get the path to put the binary files into (defaults to "./")
	  status = PatCompile::SetSourcePath(argv[arg+1]);
	  if (status != 0)
	    {
	      goto error;
	    }
	  arg++;
	}
      else if (strcmp(argv[arg], "-rc") == 0)
	{
            char* revCheckNum = argv[arg+1];
            int revCheckVal = -1;
            revCheckVal = atoi(revCheckNum);
            PatCompile::SetUnitTestRevCheckValue(revCheckVal);
            arg++;
	}
      else if (strcmp(argv[arg], "-subr") == 0)
	{
	// Hidden option from user provided to support subroutines as we turn them 
	// on.
	   PatCompile::SetSubrSupported(TRUE);
	}
      else
	{

	  // check for an invalid option
	  if (argv[arg][0] == '-')
	    {
	       DisplayUsage();
	       goto error;
	    }



	  // the file is a pattern file, compile the pattern
	  
	  if (mode == SAC_CompileFile)
	    {

		{

		  const char* source_path = PatCompile::GetSourcePath();
		  // check to see if the file name does not have any wild cards
		  
		  int wildcard = FALSE;
		  int arglen = strlen(argv[arg]);
		  for (int aindex = 0; aindex < arglen && wildcard == FALSE; aindex++)
		    {
		      if (argv[arg][aindex] == '?' | argv[arg][aindex] == '*' | argv[arg][aindex] == '$')
			wildcard = TRUE;
		    }
		  
		  char full_filename[PATH_MAX];
		  if (source_path != NULL)
		    sprintf (full_filename, "%s/%s", source_path, argv[arg]);
		  else
		    strcpy (full_filename, argv[arg]);
		  clean_path(full_filename);
		  
		  
		  
		  // if there is not a wildcard check to see if the file name exists, if it
		  // does not try to see if it is a compressed file.
		  if (wildcard == FALSE)
		    {
		      if (FileExists(full_filename) == FALSE)
			{
			  // check to see if the file is gzip compressed
			  strcat (full_filename, ".gz");
			  if (FileExists(full_filename) == FALSE)
			    {
			      char* ptr = rindex(full_filename, '.');
			      ptr++;
			      *ptr = 'Z';
			      ptr++;
			      *ptr = '\0';
			      if (FileExists(full_filename) == FALSE)
				{
				  ptr = rindex(full_filename, '.');
				  *ptr = '\0';
				}
			    }
			}
		    }


		  snprintf(filelist, sizeof(filelist), "ls %s ", full_filename);
		  FILE* lsfile = popen(filelist, "r");
		  if (!lsfile)
		    {
		      perror("popen");
		      goto error;
		    }
		  
		  
		  char* filename = NULL;
		  int num_compiled = 0;
		  while (fgets(buff, sizeof(buff), lsfile))
		    {
		      // get rid of new line
		      *(strchr(buff, '\n')) = '\0';
		      filename = new char[strlen(buff)+40];

		      strcpy(filename, buff);

		      // pattern name is the file name without the .uno and path. Strip off the
                      // uno and path if it exists.
		      char *patname = NULL;
		      patname = strrchr(buff, '/');
		      if (patname == NULL)
			  patname = buff;
		      else
			  patname += 1;
		      char* dotloc = strrchr(patname, '.');
		      if (dotloc) *dotloc = '\0';

		      int objname_len = strlen(patname);
		      char* object_name = new char[objname_len+1];
		      strcpy(object_name, patname);

		      status = compile_pattern (object_name, filename, recreate_includes, parse_includes, dvm_mode);
		      num_compiled++;
		      delete[] filename;
		      delete[] object_name;
		      if (status != 0)
			goto error;
		    }
		  int result = pclose(lsfile);
		  if (num_compiled == 0)
		    status = -1;
		  
		}
	    }
	}
    }

error:

  vector<SACDigital*>::iterator digIter;
  for (digIter = SACDigitals.begin(); digIter != SACDigitals.end(); digIter++) {
      SACDigital* dig = *digIter;
      delete dig;
  }

  for(itr=dl_list.begin(); itr!=dl_list.end(); itr++){
      dlclose(*itr);
  }
      


  SACDigitals.clear();
  PatCompile::Reset(TRUE);
  delete test_prog;
  delete include_files;
  
  //  printf ("ltx_main status = %d \n",status);
  if (status == 0)
      status = PatCompile::GetNumTotalErrors();

  return status;
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

