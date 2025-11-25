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

#if !defined(VFILE_HXX)
#define VFILE_HXX

#include <stdio.h>
#include <string.h>
#include <strings.h>

#if !defined(RTLS_STUBS_H)
#include <std_cal.h>  //For EVk_cal_path
#endif

#if !defined(TR_TYPEDEFS)
#endif

#include <shmem_struct.h>

// get the path to the calibration files. Make sure the string you call this with 
// has 1024 bytes allocated to it
inline void calpath (char *calfiles_path) {
   const char*  p = NULL;
   if (p = getenv(EVk_cal_path))
   {
      snprintf(calfiles_path, 1024, "%s", p);;
   }
   else
   {
      const char* Tester_Name = tr_sp -> tester_name;//-wsb-
      snprintf(calfiles_path, 1024, "/opt/ltx/ltx_os/testers/%s/calfiles",Tester_Name);// path changed 000720 -wsb-
   }
}

struct VFile
{
      const char*   fnName;                   // Name of function requiring file (used for diagnostic
                                        // when unable to open file)
      char*   path;                     // Initialized by the constructor
      const char*   name;                     // pointer to the sequence of characters following the
                                        // last '/', i.e. the name of the file
      boolean dynamic;                  // Indicates that path was created by constructor.
      boolean save;                     // Indicates that before opening file, save current file
      FILE*   file;                     // Files "logical unit number"

      // constructor 
      // functionName - name of function to report for failure to open file
      // buf          - a pointer to a buffer in which to place path
      // fileSave  - instructs open to save files before creating the new file

      VFile(char* buf, const char* functionName = 0, boolean fileSave = FALSE);
  
      // requires the size of a dynamic buffer in which to place path, otherwise the same as 
      // above

      VFile(int pathBufSize, const char* functionName = 0, boolean fileSave = FALSE);
      ~VFile();                        // Releases all resources 

      // open a file
      // name   - main portion of the name
      // headNo - head number or -1
      //          The name of the file takes the following form:
      //            <name>_th<headNo>     when headNo >= 0, or
      //            <name>
      // fileType - the file type used in fopen (e.g. "r", "wb"), default is "r"
 
      boolean fileopen(const char* mainName, int headNo, const char* fileType = "r");
      void fileclose();

      void FileBackUp ();
};

#endif

