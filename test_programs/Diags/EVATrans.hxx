//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: EVATrans.hxx
// Created: Jun 09, 1995
// Description:
//
// 08/31/95 -AL-  Added int *FarmPecsInstalled
// 02/26/96 -mm-  Added ASPUHR support
// 11/21/96 -AL-  Added several variables to filter out the high speed PWT.
//


#ifndef EVATrans_hxx
#define EVATrans_hxx


#include <rw/cstring.h>
#include <fstream.h>


// Define to allow standalone running and other debugging problems to be resolved

#define debug


typedef enum {False, True} l_bool;

enum {MaxTesterPins      = 1024,            // Maximum number of pins for all tester types
      OtherMaxTesterPins =  512
      };


//#define no_elements(a) (sizeof(a)/sizeof(a[0]))


typedef enum {NilTester, DNTester, Vx250, Vx500, Vx125} TesterType;


typedef enum {Vx250_ck, Vx250_cal, Vx500_ck, Vx500_cal, AnalogClockDiag, CTMUDiag} DcvType;




class Tester {

TesterType val;
char       stg[25];

public:

  Tester();
 ~Tester() {}

  TesterType  Tester::type() {return val;}

  const char* Tester::name() {return stg;}
  };




extern Tester    tester;
extern DcvType   dcvType;
extern ifstream* iFile;
extern int IAmATestBay;


l_bool useFile(const char* name);
l_bool eof();


#endif
