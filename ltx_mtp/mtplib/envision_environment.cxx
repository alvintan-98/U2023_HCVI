//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: envision_enviornment.cxx
// Created: Jun 16, 1999
// Description:
//
//  This file has the functions and API necessary to set the enVision envrionment variables.
//
// Revision History:
// ~~~~~~~~~~~~~~~~
//
// 11/28/2000 - Pal: I moved the setting of XFILESEARCHPATH and XUSERFILESEARCH PATH into
//                   its own routine. This is to allow Optool to set the up the cadence
//                   app-default files without having to load a program.(Optool calls
//                   this routine before it makes any calls to X)

//#include <envision_enviornment.hxx>
#include <evxa/EVXA.hxx>
#include "include/ltx_names.h"
#include "include/util.h"
#include "mtplib/evx_arch_name.hxx"
#include "mtplib/mtp_common.h"
#include <stdio.h>
#include <vector>
#include <sstream>
#include <algorithm>

#include "cosmlib/file/FileUtil.h"

#include "classlib/tester.hxx"

/**************************************************************************
evxGetTargetName will get target from LTXHOME
**************************************************************************/
const char * evxGetTargetName(char * homeName)
{
  char *ltxhome = getenv ("LTXHOME");
  if(ltxhome == NULL) {
    fprintf(stderr, "ERROR evxGetTargetName LTXHOME is not defined.\n"); //jp
    strcpy(homeName, "NULL");
    return homeName;
  }
  
  char commandString[PATH_MAX] = "";
  sprintf(commandString, "%s/service/build_version", ltxhome);
  FILE *ptr = popen(commandString, "r");
  if(ptr != NULL) {
    while (fgets(homeName, PATH_MAX, ptr) != NULL);
    //remove \n from homeName.
    int msgLen = strlen(homeName);
    homeName[msgLen-1] = '\0';
  }
  else {
    fprintf(stderr, "ERROR evxGetTargetName %s returned %d\n", commandString, errno);
    strcpy(homeName, "NULL");
  }
  
  pclose(ptr);
  
  return homeName;
  
}


/*************************************************************************
*************************************************************************/
const char * evxGetHome(char *homeName)
{
  char *home = getenv("HOME");
  if(home == NULL)
    strcpy(homeName,"NULL");
  else
    strcpy(homeName, home);

  return homeName;
}


/*************************************************************************
*************************************************************************/
const char * evxGetLtxhome(char *ltxhome)
{
  char *home = getenv("LTXHOME");
  if(home == NULL)
    strcpy(ltxhome, "NULL");
  else
    strcpy(ltxhome, home);

  return ltxhome;
}


/*************************************************************************
*************************************************************************/
const char * evxGetReleaseBase(char *release_base)
{
   strcpy(release_base, "/opt/ltx/releases");
   return release_base;

}

//------------------------------------------------------------------------------
void setup_TMPATH( const char* the_target,
                   const char* the_tester,
                   const char* the_home    = NULL,
                   const char* the_ltxhome = NULL )
{
   char* target  = NULL;
   char* ltxhome = NULL;
   char* homedir = NULL;
   char temp[PATH_MAX] = "";

   if( the_target == NULL )
   {
      strcpy (temp, LTXC::Cosmos::FileUtil::getTargetName().c_str());
      if (temp[0] && (strcmp(temp, "NULL") == 0)) return;
      target     = strdup( temp );
      the_target = target;
   }

   if( the_ltxhome == NULL )
   {
      ltxhome     = strdup( evxGetLtxhome( temp ));
      the_ltxhome = ltxhome;
   }

   if( the_home == NULL )
   {
      homedir  = strdup( evxGetHome( temp ));
      the_home = homedir;
   }

   static char tm_path[PATH_MAX] = "";
   sprintf( tm_path,"TM_PATH="
            ".:"
            "%s/tm_src/%s:"
            "/opt/ltx/tm_src/%s:"
            "%s/customer/custom_methods:"
            "%s/customer/test_methods",
            the_home, the_target, the_target, the_ltxhome, the_ltxhome );

   if( putenv( tm_path ) != 0 )
      fprintf( stderr, "ERROR setup_TMPATH: putenv error %s\n", tm_path );

   static char env_include_path[PATH_MAX] = "";
   sprintf( env_include_path, "ENV_INCLUDE_PATH="
            ".:"
            "%s/include:"
            "%s/customer/include/%s:"
            "%s/customer/include",
            the_home, the_ltxhome,
            ( the_tester ? the_tester : "DNT" ), the_ltxhome );

   if( putenv( env_include_path ) != 0 )
      fprintf( stderr, "ERROR setup_TMPATH: putenv error %s\n",
               env_include_path );

   static char arch_name[PATH_MAX] = "";

   sprintf( arch_name, "ARCH_NAME=%s", evx_arch_name() );

   if( putenv( arch_name ) != 0 )
      fprintf( stderr, "ERROR setup_TMPATH: putenv error %s\n",
               arch_name );

   if( ltxhome ) free( ltxhome );
   if( homedir ) free( homedir );
   if( target  ) free( target );
}

/*************************************************************************
*************************************************************************/
void evxSetEnvironment(char* target, char* tester, char * home, char *
                          ltxhome, char * release_base)
{
   char *ltx_testers = LTX_TESTERS;

   // set ENVISION
   if(getenv("ENVISION") == NULL) {
      static char envEnvision[PATH_MAX];
      sprintf(envEnvision, "ENVISION=%s", release_base);
      if(putenv(envEnvision) != 0) { // error doing putenv
         fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envEnvision); 
      }
   }
   

   // set CUSTOMER_DIR
   static char envCustomerDir[PATH_MAX];
   sprintf(envCustomerDir, "CUSTOMER_DIR=%s/customer", ltxhome);
   if(putenv(envCustomerDir) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envCustomerDir);  
   }


   // set TARGET
   static char envTarget[PATH_MAX];
   sprintf(envTarget, "TARGET=%s/sun4/%s", target, tester);
   if(putenv(envTarget) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTarget);  
   }

   // set TARGET_NAME
   static char envTargetName[PATH_MAX];
   sprintf(envTargetName, "TARGET_NAME=%s", target);
   if(putenv(envTargetName) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTargetName);
   }

   // set TESTER
   static char envTester[PATH_MAX];
   sprintf(envTester, "TESTER=%s",tester);
   if(putenv(envTester) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTester); 
   }

   // set TESTER_ROOT
   if(getenv("TESTER_ROOT") == NULL) {
     static char envTesterRoot[PATH_MAX];
     sprintf(envTesterRoot, "TESTER_ROOT=%s/%s", release_base, target); 
     if(putenv(envTesterRoot) != 0) { // error doing putenv
        fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTesterRoot);
     }
   }

   // set CALFILES
   char *ltxTester = getenv("LTX_TESTER");
   std::string calfilesOrig(getenv("CALFILES") ?: "");
   std::string calfiles;
   if (ltxTester)
   {
    if(calfilesOrig.empty()) {
        static char envCalfiles[PATH_MAX];
        sprintf(envCalfiles, "%s/%s/calfiles", LTX_TESTERS, ltxTester);
        calfiles = envCalfiles;
        }
    else
        calfiles = LTXC::Cosmos::FileUtil::updatePathForRelease(calfilesOrig, ltxhome);
   }
   if (calfiles != calfilesOrig)
   {
     if(setenv("CALFILES", calfiles.c_str(), 1) != 0) { // error doing putenv
        fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", calfiles.c_str());
     }
   }
   // set OPERATOR_TP_PATH
   std::string operatorTpPathOrig(getenv("OPERATOR_TP_PATH") ?: "");
   std::string operatorTpPath;

   if(operatorTpPathOrig.empty()) {
     static char envOperatortppath[PATH_MAX];
     sprintf(envOperatortppath, ".:%s:%s/testers/%s/user_data:%s/site",
             home, ltxhome, ltxTester, ltxhome);
     operatorTpPath = envOperatortppath;
   }
   else
     operatorTpPath = LTXC::Cosmos::FileUtil::updatePathForRelease(operatorTpPathOrig, ltxhome);

   if (operatorTpPath != operatorTpPathOrig)
   {
     if(setenv("OPERATOR_TP_PATH", operatorTpPath.c_str(), 1) != 0) { // error doing putenv
        fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", operatorTpPath.c_str());
     }
   }

   // Call to set the search paths. XFILESEARCHPATH and XUSERFILESEARCHPATH
   evxSetFilesearchPath(ltxhome);

   // set DXHOME
   static char envDxhome[PATH_MAX];
   sprintf(envDxhome, "DXHOME=%s/customer/ExpertSystem", ltxhome);
   if(putenv(envDxhome) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envDxhome); 
   }

   // set BITMAP_PATH
   static char envBitmappath[PATH_MAX];
   sprintf(envBitmappath, "BITMAP_PATH=.:%s/bitmaps:%s/../common/bitmaps", home, ltxhome);
   if(putenv(envBitmappath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envBitmappath);
   }

   // set CONTROL_PATH
//    static char envControlpath[PATH_MAX];
//    sprintf(envControlpath, "CONTROL_PATH=.:%s/control_data:%s/sun4/trillium/debug_files", home,ltxhome);
//    if(putenv(envControlpath) != 0) { // error doing putenv
//       fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envControlpath);
//    }

   // set GDT_PATH 109143
   static char envGdtpath[PATH_MAX];
   sprintf(envGdtpath, "GDT_PATH=.:%s/gdt_support:%s/../common/gdt_support", home, ltxhome);
   if(putenv(envGdtpath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envGdtpath);
   }

   // set HELPDOC_PATH
   static char envHelpdocpath[PATH_MAX];
   sprintf(envHelpdocpath, "HELPDOC_PATH=.:%s:%s/../common/doc:%s/../common/doc/Cadence_OS_Methods",home,ltxhome,ltxhome );
   if(putenv(envHelpdocpath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envHelpdocpath);
   }

   static char envManpath[PATH_MAX]; // SPR145108
   sprintf(envManpath, "MANPATH=/usr/share/man:%s/unison/ltx/docs/UnisonAPI/man",ltxhome);
   if(putenv(envManpath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envManpath);
   }

   // set TM_PATH -- this also requires to set ENV_INCLUDE_PATH because of
   // expression enumeration needed for test methods.
   setup_TMPATH( target, tester, home, ltxhome );

   // set RDBU_PATH
   static char envRdbupath[PATH_MAX];
   sprintf(envRdbupath, "RDBU_PATH=.:%s/rdbu_data:%s/../common/rdbu_data",
           home,ltxhome);
   if(putenv(envRdbupath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envRdbupath); 
   }

   // set PROJECTBIN
   static char envProjectbin[PATH_MAX];
   sprintf(envProjectbin, "PROJECTBIN=%s/customer/bin/%s %s/customer/bin", ltxhome, tester, ltxhome);
   if(putenv(envProjectbin) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envProjectbin);
   }

   // LD_LIBRARY_PATH
   // Make any existing /opt/ltx/releases/... paths in LD_LIBRARY_PATH point to the current release
   std::string ldLibraryPath = LTXC::Cosmos::FileUtil::updatePathForRelease(getenv("LD_LIBRARY_PATH") ?: "", ltxhome);
   std::vector<std::string> paths;
   std::stringstream s_stream(ldLibraryPath); //create string stream from the string
   while(s_stream.good()) {
      std::string substr;
      getline(s_stream, substr, ':'); //get first string delimited by comma
      paths.push_back(substr);
   }
    std::string lib64Path = std::string(ltxhome) + "/lib64";
    std::string lib64CustomerPath = std::string(ltxhome) + "/customer/lib64";
    std::string addPaths;
    if (std::find(paths.begin(), paths.end(), lib64Path) == paths.end() && 
        std::find(paths.begin(), paths.end(), lib64CustomerPath) == paths.end())
        ldLibraryPath = lib64Path + ":" + ldLibraryPath;

   struct stat st;
   std::string tester_name = ltxTester;
   std::string type;
   std::string variation;
   bool use_dmdx = false;
   bool result = EVXGetConfigInfrastructure(tester_name, type, variation);
   if (true == result) {
       if (type.compare("DMDx") == 0)
	   use_dmdx = true;
   }
   if ((false == use_dmdx) && (stat("/usr/dmd/current/system", &st) == 0)) {
       ldLibraryPath += ":/usr/dmd/current/system/lib";
   }

   if(setenv("LD_LIBRARY_PATH", ldLibraryPath.c_str(), true) != 0)
      fprintf(stderr, "ERROR evxSetEnvironment: setenv error %s\n", ldLibraryPath.c_str());

   // set DMD
   static char dmdpath[PATH_MAX];
   if ((false == use_dmdx) && (stat("/usr/dmd/current/system", &st) == 0))
   {
       // directory exists so use it for $DMD
       sprintf(dmdpath, "DMD=/usr/dmd/current/system"); //SPR 140932
   }
   else 
   { 
       // directory doesn't exist so set to unison build
       sprintf(dmdpath, "DMD=%s/SiteConfig", ltxhome);
   }
   if(putenv(dmdpath) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", dmdpath);
   }

   // set ARCH
   static char envArch[PATH_MAX];
#if defined(LINUX_TARGET)
   sprintf(envArch, "ARCH=i686");
#else
   sprintf(envArch, "ARCH=sun4");
#endif
   if(putenv(envArch) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envArch); 
   }

   // set TPA_BOARD
   static char envTpaboard[PATH_MAX];
   sprintf(envTpaboard, "TPA_BOARD=FORCE");
   if(putenv(envTpaboard) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTpaboard); 
   }

   // set EV_PHASE
   static char envEvphase[PATH_MAX];
   sprintf(envEvphase, "EV_PHASE=PHASE_TM");
   if(putenv(envEvphase) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envEvphase);
   }

   // set OPENWINHOME
   static char envOpenwinhome[PATH_MAX];
   sprintf(envOpenwinhome, "OPENWINHOME=/usr/openwin");
   if(putenv(envOpenwinhome) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envOpenwinhome);
   }

   // set DO_XTERM
   static char envDoxterm[PATH_MAX];
   sprintf(envDoxterm, "DO_XTERM=/usr/openwin/bin/xterm");
   if(putenv(envDoxterm) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envDoxterm); 
   }
  
   // set TTY_TERM_PORT
   static char envTtyport[PATH_MAX];
   sprintf(envTtyport, "TTY_TERM_PORT=/dev/ttyb");
   if(putenv(envTtyport) != 0) { // error doing putenv
      fprintf(stderr, "ERROR evxSetEnvironment: putenv error %s\n", envTtyport);
   }
}

/**************************************************************************
evxInitEnvironment initializes environment variables for the envision processes.
***************************************************************************/
void evxInitEnvironment(const char * testerName, char *envString = NULL)
{
   if (!testerName)
       return;
   
   char target_name[PATH_MAX] = "";
   char tester_name[PATH_MAX] = "";
   char home_name[PATH_MAX] = "";
   char ltxhome[PATH_MAX] = "";
   char release_base[PATH_MAX] = "";
   char temp[PATH_MAX]; 
   
   strcpy(tester_name, EVXA::getTesterType(testerName));
   strcpy(home_name, evxGetHome(temp));
   strcpy(ltxhome, evxGetLtxhome(temp));
   strcpy(release_base, evxGetReleaseBase(temp));
   // target_name is based on ltxhome in case we are in the process of switching releases
   std::string version, buildNumber;
   LTXC::Cosmos::FileUtil::parsePath(ltxhome, version, buildNumber);
   strcpy(target_name, version.c_str());

   if(envString != NULL)
     sprintf(envString, "target=%s tester=%s home=%s release base=%s ltxhome=%s", target_name, tester_name, home_name, release_base, ltxhome);

   //Set the needed envision environments
   evxSetEnvironment(target_name, tester_name, home_name, ltxhome, release_base);

   // checkTestCellIdentityXml should be performed after evxSetEnvironment
   // because the function uses environment variables
   checkTestCellIdentityXml();

}   

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
