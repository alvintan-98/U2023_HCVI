////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Robert R. Van Tuyl
// Module: vfile.hxx
// Created: ??
// Description:
//     VFile - Vigilant File public Class
//     The purpose of this class is to ensure that a file is closed at the end of a block
//     (i.e. function or if body).  It is just enough general purpose to fit all the needs
//     in focus timing, but could be extended.
// History:
//           020307 -mpb- Made into a stand-alone class.

#include <sys/stat.h>
#if !defined(VFILE_HXX)
#include <VFile.hxx>
#endif

#include <sys/types.h>
#include <dirent.h>
#include <stdlib.h>
#include <primitives.h>
#include <signal.h>
#include <errno.h>
#include <fstream>

using namespace std;

//extern void EVc_FileBackUp (char * file);


// constructor
// buf         - a pointer to a buffer in which to place path
// fileSave - instructs open to save files before creating the new file

VFile::VFile(char* buf, const char* functionName, boolean fileSave) {

  if (!buf) {fprintf(stderr, "VFile buffer is nil\n"); exit(1);}

  path = buf; dynamic = FALSE;

  file = 0; fnName = functionName; save = fileSave;
}


// requires the size of a dynamic buffer in which to place path, otherwise same as above

VFile::VFile(int pathBufSize, const char* functionName, boolean fileSave) {
  if (!pathBufSize) {fprintf(stderr, "VFile buffer size is zero\n"); exit(1);}

  path = new char[pathBufSize]; dynamic = TRUE;

  file = 0; fnName = functionName; save = fileSave;
  }


// Releases all resources

VFile::~VFile() {

   if (file)
   { TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Closing file %s", EV_NS(path)); }

   if (dynamic)
   {
	   if ( path ) delete [] path;
	   dynamic = FALSE;
   }
   path = 0;

   if (file) {fclose(file); file = 0;}
}


// open a file
// name     - main portion of the name
// headNo   - head number or -1
//            The name of the file takes the following form:
//              <name>_th<headNo>     when headNo >= 0, or
//              <name>
// fileType - the file type used in fopen (e.g. "r", "wb"), default is "r"

boolean VFile::fileopen(const char* mainName, int headNo, const char* fileType)
{
   mode_t mask;
   char calfiles_path[1024];

   calpath (calfiles_path);

   if (!mainName)
   {
      fprintf(stderr, "VFile file name is nil\n");
      return FALSE;
   }

   if (file)
   {
      fprintf(stderr, "VFile already open\n");
      return FALSE;
   }

   if (headNo >= 0)
      sprintf(path, "%s/%s_th%d", calfiles_path, mainName, headNo);
   else
      sprintf(path, "%s/%s", calfiles_path, mainName);

   name = strrchr(path, '/') + 1;

   if (save)
      FileBackUp();                              //Writes the back-up file

   mask = umask(0111); file = fopen(path, fileType); umask(mask);

   if (!file)
   {
      const char* io = fileType[0] == 'w' ? "output" : "input";
      const char* fn = fnName ? fnName : "Focus Timing Function";

      fprintf(stderr, "%s cannot open file %s for %s!\n", fn, path, io);
   }

   return file != 0;
}

void VFile::fileclose()
{
   if (file)
   {
      fclose(file);
      file = 0;
   }
}

inline int exists (const char * filename)
{
   FILE *deep_ptr = NULL;
   if ((deep_ptr = fopen(filename, "r")) != NULL)
   {
      fclose(deep_ptr);
      return 1;
   }
   else
   {
      return 0;
   }
}

// This is the code for saving a back-up of the various cal files.
void VFile::FileBackUp ()
{
   char cmd[4096];
   char backupFile[4096];
   memset(cmd, char(0), sizeof(cmd));
   memset(backupFile, char(0), sizeof(backupFile));

   snprintf(backupFile, sizeof(backupFile), "%s.bak.1", path);
   snprintf(cmd, sizeof(cmd), "rm -f %s", backupFile);

   if (exists(backupFile))
      system(cmd);

   snprintf(cmd, sizeof(cmd), "cp -pf %s %s", path, backupFile); //copy it in needs to be there in Sol's file

   if (exists(path))
      system(cmd);
}  //FileBackUp

//
// Find all of the Focus Cal Files in the calfile directory and delete them.
void PurgeFocusCalFiles ()
{
   // search the calfiles directory for focus cal files
   // and delete them
   char calfiles_path[1024];

   calpath (calfiles_path);

   DIR *calfileDir = opendir (calfiles_path);
   if (calfileDir == NULL) {
      printf("opendir(%s) failed, errno = %d\n", calfiles_path, errno);
      perror("PurgeFocusCalFiles: opendir failed");
   }
   errno = 0;
   struct dirent *dp;
   while (true)
   {
      dp = readdir(calfileDir);
      if (dp == NULL || errno != 0)
          break;

      char lineString[256];   // line buffer
      char filepath[1024];    // full path to cal file
      std::ifstream calfile;  // calibration file
      char sysCmd[256];       // system command

      // Skip the files that are generated by standard cal
      if ((!strncmp (dp->d_name, "sys_cal", 7)) ||
          (!strncmp (dp->d_name, "timing", 6)) ||
          (!strncmp (dp->d_name, "group_offsets", 13)) ||
          (!strncmp (dp->d_name, "diag_STD", 8)) ||
          (!strncmp (dp->d_name, "diag_MUX", 8)) ||
          (!strncmp (dp->d_name, "levels_PPMU", 11)) ||
          (!strncmp (dp->d_name, ".", 1)) ||
          (!strncmp (dp->d_name, "..", 2)))
         continue;

      snprintf (filepath, 1024, "%s/%s", calfiles_path, dp->d_name);

      // Wipe the Focus Cal measurements database and lenths files
      // when we run cal
      if (!strncmp (dp->d_name, "FocusCalMeasurements", 20) ||
          !strncmp (dp->d_name, "lengths_", 8))
      {
         snprintf (sysCmd, 256, "rm -f %s", filepath);
         system (sysCmd);
         continue;
      }

      calfile.open (filepath);

      // couldn't open the file for some reason
      if (calfile.fail()) {
          continue;
      }
      //
      // read the 2nd line of the file for the string
      // that identifies this as a focus cal file
      calfile.getline (lineString, 256);
      calfile.getline (lineString, 256);

      if (strncmp (lineString, "/* Fusion FOCUS CALIBRATION FILE", 32) == 0)
      {
         // Yes, this is a focus cal file
         calfile.close();   // close the file before deleting it
         snprintf (sysCmd, 256, "rm -f %s", filepath);
         system (sysCmd);
      }
      else
      {
         // didn't find the string, this is not a focus cal file
         calfile.close();
      }
      errno = 0;
   }
   if (errno != 0) {
      perror("PurgeFocusCalFiles: readdir_r failed");
   }
   closedir (calfileDir);
}

