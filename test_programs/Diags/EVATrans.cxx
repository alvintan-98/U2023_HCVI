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
#include "GenPatterns.hxx"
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
DcvType   dcvType;
ifstream* iFile;
int  IAmATestBay;


// Local globals

static RWCString DiagProgram;
static char      path[512];
static int       useX;
static ifstream  useStk[20];
static char testername[1027];


// Local functions

static void initUseStk(const char* name);
static l_bool LoadEvaFile();
static void IsATestBay( );
static char* GetTesterName();
static void Find_TesterName();


// Start here

int main( int argc , char **argv ) {

  if (argc < 2) return -1;

  DiagProgram = argv[1]; initUseStk(DiagProgram.data()); 

  #ifndef debug
  
    FlushInputStream(); // We flush the input stream because cpp messes with the
                        // input stream. This is a work around and should be
                        // corrected at some future date. The reason to redo
                        // this is becasue it take a long time to flush the input.
  #endif
  
    IsATestBay( );

    if (LoadEvaFile()) {  GenerateFlows(); }
    else printf("Unable to load file %s\n", DiagProgram.data());
  
  return 0;
  }



static void FlushInputStream() {
RWCString Buf;

  while (Buf.readFile(cin)) continue;
  }


static void IsATestBay( )
{
 
  char Path[1024];
 
  memset( Path, char(0), 1024*sizeof(char));
  memset( testername, char(0), 1027*sizeof(char));

  Find_TesterName();

  if( testername[0] == '\0' )
    {IAmATestBay = 0; return;}

  sprintf( Path, "/opt/ltx/testers/%s/pwrup/IamATestBay.dcv", testername);    // Check for the present of IamATestBay.dcv

  ifstream iFilePresent(Path, ios::in);   
  if (iFilePresent != 0) 
    IAmATestBay = 1;                                                         // File exist and thus is a testbay
  else
    IAmATestBay = 0;                                                         // File does not exist and thus is a system

  iFilePresent.close();
}


static void Find_TesterName( )
{
    char* p;

    p = getenv( "LTX_TESTER" );
    if(!p) p = NULL;

    if( p != NULL )
      sprintf( testername, p );
    else
    {
        testername[0] = '\0';
        sprintf(testername, getenv("LOGNAME"));
	if( testername[0] != '\0' )
	  strcat( testername, "_sim" );
    }
}




static l_bool LoadEvaFile() {
  
  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : break;

    default       : return False;
    }

  if (!useFile(DiagProgram.data())) return False;
  
  if ( ! eof() ) { 
    
    EvaObject Foo;                  // Reads comments, blank lines and one node. Outputs 
                                    // comments, does not output blank lines.
    AdtBdPinGrps(); SignalHeaders(); GeneratePatterns(); 

    Foo.Output(); 
    }

  while (!eof()) {EvaObject Foo; Foo.Output();}

  return True;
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

  if (useX >= no_elements(useStk)) {error("Use stack overflow"); return False;}

  iFile = &useStk[++useX];

  iFile->open(name, ios::in);           if (*iFile != 0) return True;

  if (path[0]) {

    p = (char*) strrchr(name, '/');             p = p ? p + 1 : (char*) name;  
    
    sprintf(filename, "%s%s", path, p);
  
    iFile->open(filename, ios::in);     if (*iFile != 0) return True;
    }

  --useX; return False;
  }


l_bool eof() {
  
  while (useX > 0) {
  
    if (!iFile->eof()) return False;

    iFile->close(); iFile = &useStk[--useX];        
    }

  return True;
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




#if 0
  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : 

    default       :
    }
#endif
