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
// 08/13/01  ming LTXun16180: LTX_TESTER_TYPE replaced with TESTER.


#include "EvaObject.hxx"
#include "EVATrans.hxx"
#include "Error.hxx"
#include <sysent.h>

#pragma  disable_warn                 // Required to suppress warning in rogue wave software

#include <rw/regexp.h>


// Helpful Constants

static const RWCRegexp SecondWord(" [0-9A-Za-z_]*");
static const RWCRegexp NameExp(    "[0-9A-Za-z_].*");
static const RWCRegexp TypeExp(   "^[0-9A-Za-z_]*");

int lineNo = 0;


// Load one set of Test Method arguments into a linked list

EvaObject::EvaObject() {
int       opens    = 0;         // number of {'s
int       closes   = 0;         // number of }'s
RWCString Buf;
RWCString TestBayFlow("    Flow = TESTBAY_BOARD_DIAG;");
#if 0
RWCString QuickDiagFlow("    Flow = QUICK_DIAG;");
#endif
char*     p;
char*     q;
int       len;
int       i;
char      ch;
  
  if (!*iFile) return;

  while (!eof() && Buf.readLine(*iFile)) {
    
    p = (char*) Buf.data(); lineNo++;

    if (lineNo <= 2 && strncmp(p, "#!dcv", 5) == 0) {

      if (strstr(p, "vx250")) {
        if      (strstr(p, "diagnostic"))  dcvType = Vx250_ck;
        else if (strstr(p, "calibration")) dcvType = Vx250_cal;
        }

      else if (strstr(p, "vx500")) {
        if      (strstr(p, "diagnostic"))  dcvType = Vx500_ck;
        else if (strstr(p, "calibration")) dcvType = Vx500_cal;
        }

      else if (strstr(p, "analog") && strstr(p, "clock")) {
	dcvType = AnalogClockDiag;
      }

      else if (strstr(p, "ctmu")) dcvType = CTMUDiag;

      continue;
      }


    if (strncmp(p, "use", 3) == 0 && (p[3] == ' ' || p[3] == '\t')) {
      p = strchr(p, '"');

      if (p) p++;
      else 
        {error("Missing quote (\") around file name in line: '%s'", (char*) Buf.data()); continue;}

      q = strchr(p, '"');     if (q) *q = 0;

      if (!useFile(p)) error("Unable to open file: '%s'", p); 
      
      continue;
      }

    if( strstr(p, "Flow = FULL_DIAG;")  && (IAmATestBay))                               //Check if testbay, is so, change the Default flow to TESTBAY_DIAG
      Buf = TestBayFlow;
#if 0
    if( strstr(p, "Flow = FULL_DIAG;")  && (strcmp(getenv("TESTER"),"VX125") == 0 )) //Check if testbay, is so, change the Default flow to QUICK_DIAG
      Buf = QuickDiagFlow;
#endif

	     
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



void EvaObject::Output() {

  if (Type == "Test") {

    if (Name != "DiagFlowPrep" && Name != "DiagEnd" && Name != "StartSubFlow" &&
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

