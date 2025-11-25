//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: EVATrans.cxx
// Created: Jun 03, 1995
// Description:
//
// 08/31/95 -AL-  Modified  LoadEvaFile() to support implementation of WireDiag
//                and TimingVer


#include "EVATrans.hxx"
#include "AdapterBoard.hxx"
#include "Error.hxx"
#include "EvaObject.hxx"
#include "GenerateFlows.hxx"
#include "SigHeader.hxx"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/utsname.h>
#include <classlib/tester.hxx>
#include <include/util.h>
#include <sys/param.h>
#include <string.h>
#include <unistd.h>




// Globals exported by this module

Tester    tester;
DcvType   dcvType = nilDcvType;
ifstream* iFile;


// Local globals

static RWCString DiagProgram;
static char      path[512];
static int       useX;
static ifstream  useStk[20];


// Local functions

static void  initUseStk(const char* name);
static l_bool  LoadEvaFile();
static char* GetTesterName();


// Start here

int main( int argc , char **argv ) {

  if (argc < 2) return -1;

  DiagProgram = argv[1]; initUseStk(DiagProgram.data()); 
  
  if (!LoadEvaFile()) {printf("Unable to load file %s\n", DiagProgram.data()); return 0;}
  
  GenerateFlows(); return 0;
  }


static l_bool LoadEvaFile() {
  
  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : break;

    default       : return false;
    }

  if (!useFile(DiagProgram.data())) return false;
  
  if ( ! eof() ) { 
    
    EvaObject Foo;                  // Reads comments, blank lines and one node. Outputs 
                                    // comments, does not output blank lines.
    AdtBdPinGrps(); SignalHeaders();                                  // GeneratePatterns(); 

    Foo.Output(); 
    }

  while (!eof()) {EvaObject Foo; Foo.Output();}

  return true;
  }



static void initUseStk(const char* name) {
char* p;
  
  useX = 0; strcpy(path, name); p = strrchr(path, '/');  
  
  if (p) p[1]    = 0;
  else   path[0] = 0;
  }


l_bool useFile(const char* name) {
char* p;
char  filename[512];

  if (useX >= no_elements(useStk)) {error("Use stack overflow"); return false;}

  iFile = &useStk[++useX];

  iFile->open(name, ios::in);           if (*iFile != 0) return true;

  if (path[0]) {

    p = (char*) strrchr(name, '/');             p = p ? p + 1 : (char*) name;  
    
    sprintf(filename, "%s%s", path, p);
  
    iFile->open(filename, ios::in);     if (*iFile != 0) return true;
    }

  --useX; return false;
  }


l_bool eof() {
  
  while (useX > 0) {
  
    if (!iFile->eof()) return false;

    iFile->close(); iFile = &useStk[--useX];        
    }

  return true;
  }


static char* testerTypeStgs[] = {"nilTester", "DNT", "VX250", "VX500", "VX125"};


Tester::Tester() {
char* p = getenv("TESTER");
int   i;

  strncpy(stg, p, sizeof(stg)); stg[sizeof(stg)-1] = 0;   // Be safe

  for (i = 0; i < no_elements(testerTypeStgs); i++) 
                                                   if (!strcmp(p, testerTypeStgs[i])) break;
  if (i > no_elements(testerTypeStgs)) i = 0;

  val = (TesterType) i;
  }
