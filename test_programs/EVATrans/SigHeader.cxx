//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: SigHeader.cxx
// Created: Jun 09, 1995
// Description:
//
// 08/31/95 -AL-  Added routines to create signal headers for WireDiag and TimingVer
//
// 07/28/00 -BS-  Added setw() and setfill() to left-fill pin and group numbers in order
//                that the pins/groups will appear in ascending sequence when displayed
//                (SPR LTXun12212)
//



#include "SigHeader.hxx"
#include "AdapterBoard.hxx"
#include "EVATrans.hxx"
#include <fstream.h>
#include <stdlib.h>
#include <iomanip.h>


static void setChannels(int n, int FarmOffset);



void SignalHeaders() {
int          FarmOffset;
int          Start, End;
register int Cnt;
    
    switch (tester.type()) {
      case DNTester :
      case Vx125    :
      case Vx250    :
      case Vx500    : FarmOffset = 16; break;

      default       : FarmOffset =  0; break;
      }
    
    //signal headers for both types of tester
    
    cout << "SignalHeader SH0 {\n"; //timing ver 
    cout << "    Rate 1;\n";
    cout << "    Default Format Fixed 1;\n";
    cout << "    Signals {\n";
    cout << "\t";

    if (dcvType == CtmuDiag) 
      {
	for ( Cnt = 0; Cnt < MaxFarms; Cnt++ ) 
	  {
	    if (Cnt < 16) 
	      {
		Start = Cnt * FarmOffset;
		End   = Start + FarmOffset;
		if ( FarmPecsInstalled[ Cnt ] == 1 )
		  {
		    while ( Start < End )
		      {
			cout << "CH" << setw(4) << setfill('0') << Start++ << " ";
		      }
		    cout << " \n        ";
		  }
	      }
	  }
      }
    else if(dcvType == TimingVer) 
      {
	for ( Cnt = 0; Cnt < MaxFarms; Cnt++ ) 
	  {
	    Start = Cnt * FarmOffset;
	    End   = Start + FarmOffset;
//	    if ( FarmPecsInstalled[ Cnt ] == 1 )
	      {
		while ( Start < End )
		  {
		    cout << "CH" << setw(4) << setfill('0') << Start++ << " ";
		  }
		cout << " \n        ";
	      }
	  }
      }
    else 
      {
	for ( Cnt = 0; Cnt < MaxFarms; Cnt++ ) 
	  {
	    Start = Cnt * FarmOffset;
	    End   = Start + FarmOffset;
	    if ( FarmPecsInstalled[ Cnt ] == 1 )
	      {
		while ( Start < End )
		  {
		    cout << "CH" << setw(4) << setfill('0') << Start++ << " ";
		  }
		cout << " \n        ";
	      }
	  }
      }
    cout << "    }\n}\n";
    
}



//signal headers for both types of tester

static void setChannels(int n, int FarmOffset) {
int Cnt;
int Start, End;
    
  cout << "SignalHeader SH0 {\n";
  cout << "  Rate 1;\n";
  cout << "  Default Format Fixed 1;\n";
  cout << "  Signals {\n";
  cout << "   ";

  for (Cnt = 0; Cnt < n; Cnt++) {
    
    Start = Cnt * FarmOffset; End = Start + FarmOffset;

    if (FarmPecsInstalled[Cnt] == 1) {
      
      while ( Start < End ) {cout << " CH" << setw(4) << setfill('0') << Start++;}

      cout << "\n   ";
      }
    }
  
  cout << " }\n  }\n";
  }







