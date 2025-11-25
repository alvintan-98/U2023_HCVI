//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: EvaObject.cxx
// Created: Jun 03, 1995
// Description:
//
// 08/31/95 -AL-  Added TIMING_VER and WIRE_DIAGS to EvaObject::BuildFlowlist().
// 02/26/96 -mm-  Added Check for Hr_Calibration test object.  This should be
//                removed if run on D100 or MM.
// 01/09/97 -IA   Added TIMING_VER2 and TVER_NIST to EvaObject::BuildFlowlist()
// 02/15/97 -AL-  Added FULL_BOARD_DIAG flow.


#include "EvaObject.hxx"
#include "EVATrans.hxx"
#include "Error.hxx"
#include <sysent.h>
#include <stdio.h>


#pragma  disable_warn                 // Required to suppress warning in rogue wave software

#include <rw/regexp.h>


// Helpful Constants

static const RWCRegexp SecondWord(" [0-9A-Za-z_]*");
static const RWCRegexp NameExp(    "[0-9A-Za-z_].*");
static const RWCRegexp TypeExp(   "^[0-9A-Za-z_]*");


int lineNo = 0;


static int     countCommentDelim(char* p);
static DcvType getDcvType(char* line);
static char*   nextNonWhite(char* p);
static void    Find_TesterName(char* testername);


// Load one set of Test Method arguments into a linked list

EvaObject::EvaObject() {
int        opens    = 0;         // number of {'s
int        closes   = 0;         // number of }'s
int        comment;              // count of /*s and */s
RWCString  Buf;
char*      p;
char*      q;
char*      r;
int        len;
int        i;
char       ch;
  
  if (!*iFile) return;

  while (!eof() && Buf.readLine(*iFile)) {
    
    p = (char*) Buf.data(); lineNo++;         
    
    if (dcvType == nilDcvType) dcvType = getDcvType(p);

    for (q = p; *q && *q == ' ' && *q == '\t'; q++) continue; // find first non-white char

    if (strncmp(q, "/*", 2) == 0) {                           // open comment?
      comment = countCommentDelim(q);

      while (comment && !eof() && Buf.readLine(*iFile)) {
        
        p = (char*) Buf.data(); lineNo++; comment += countCommentDelim(p);
        }
      
      continue;                                                 // Lose line on which */ 
      }                                                         // appears
      

    if (strncmp(p, "use", 3) == 0 && (p[3] == ' ' || p[3] == '\t')) {
      p = strchr(p, '"');

      if (p) p++;
      else 
        {error("Missing quote (\") around file name in line: '%s'", (char*) Buf.data()); continue;}

      q = strchr(p, '"');     if (q) *q = 0;

      if (!useFile(p)) {error("Unable to open file: '%s'", p); exit(1);}
      
      continue;
      }

    if ( opens > closes ) Buf.prepend("\t");

    len = Buf.length();

    for (i = 0; i < len; i++) {
      ch = Buf[i];

      if      (ch == '{')  opens++;
      else if (ch == '}') closes++;
      }

    Buf    += "\n";

    if (opens == 0) {cout << Buf; continue;}      // Blank and comment lines between nodes

    Text.insert(Buf);                             // Append to list 

    if (opens != 0 && opens == closes) break;     // All done when we find matching brace!
    }

  if (Text.entries() > 1) {
    Name = Text[0]; Name = Name(SecondWord); Name = Name(NameExp); 
    
    Type = Text[0]; Type = Type(TypeExp);
    }
  }


// return comment delimiter count

static int countCommentDelim(char* p) {
int   count = 0;
char  ch;

  for (; *p; p++) {
    
    ch = *p;
    
    if (ch == '/' && *(p+1) == '*') count++;
    if (ch == '*' && *(p+1) == '/') count--;
    }
  
  return count;
  }


// File types table 

typedef struct {
char*   name;
DcvType dcvType;
} FileTypes;


static FileTypes fileTypes[] = {{"analogclock_ck",  AnalogClockDiag},
                                {"dig_ctmu_cal",    CtmuCal},
                                {"dig_ctmu_ck",     CtmuDiag},
                                {"dig_farm_ck",     FarmDiag},
                                {"dig_levels_cal",  LevelsCal},
                                {"dig_levels_ck",   LevelsDiag},
                                {"dig_pec_ck",      PecDiag},
                                {"dig_pogo_ck",     PogoDiag},
                                {"dig_ppmu_cal",    PpmuCal},
                                {"dig_ppmu_ck",     PpmuDiag},
                                {"dig_quick_ck",    QuickDiag},
                                {"dig_testbay_ck",  TestBayDiag},
				{"dig_trignt_ck",   TrigntDiag},
                                {"dig_tsi_ck",      TsiDiag},
                                {"dig_timing_cal",  TimingCal},
                                {"dig_tver_ck",     TimingVer},
                                {"digital_cal",     Digital_cal},
                                {"digital_chkr",    Digital_ck},
                                };


// Determine dcvType or fatal error

static DcvType getDcvType(char* line) {
FileTypes* ft;
FileTypes* endFt = &fileTypes[no_elements(fileTypes)];

  line = nextNonWhite(line);

  if (strncmp(line, "TestProg", 8) == 0) {

    line += 9; line = nextNonWhite(line);
    
    for (ft = &fileTypes[0]; ft < endFt; ft++) 
                                  if (strncmp(line, ft->name, strlen(ft->name)) == 0) break;
    
    if (ft < endFt) return ft->dcvType;
    
    error("Unable to establish dcv type: %s", line); exit(0);
    }

  return dcvType;
  }


static char* nextNonWhite(char* p) {while (*p && *p <= ' ') p++; return p;}


// Use environment variables to find tester name (use simulated name if cannot find real one
// so that stand alone use of program will work properly).

static void Find_TesterName(char* testername) {
char* p;

  p = getenv("LTX_TESTER");
  
  if (p != NULL) sprintf(testername, p);
  else {
    p = getenv("LOGNAME");

    if (p) sprintf(testername, "%s_sim", p);
    else   testername[0] = 0;
    }
  }


void EvaObject::Output() {

  if (Type == "Test") {

    if (Name != "StartFlow"    && Name != "EndFlow" && 
        Name != "StartSubFlow" && Name != "EndSubFlow" &&
        Name != "DiagFlowPrep" && Name != "DiagEnd" && Name != "StartSubFlow" &&
        Name !=  "CalFlowPrep" && Name !=  "CalEnd" && Name != "EndSubFlow") {

      RWCString String("\tPortAction[0] = Expr { String = \"IncCounter(0)+"
                                                          "DiagInsertSummary(TRUE)\"; }\n");
      Text.insertAt(Text.entries() - 1, String);

      String =  "\tPortAction[1] = Expr { String = \"IncCounter(1)+"
                                                          "DiagInsertSummary(FALSE)\"; }\n";
      Text.insertAt(Text.entries() - 1, String);
      }
    }
  
  for (int i = 0; i < Text.entries(); i++) cout << Text[i];
  
  cout.flush();
  }


void EvaObject::DebugDump()
{
    cout << "Name = " << Name << "\n";
    cout << "Type = " << Type << "\n";
    for ( int i = 0; i < Text.entries(); i++ )
	cout << Text[i];
    cout << "\n";
    cout.flush();
}

