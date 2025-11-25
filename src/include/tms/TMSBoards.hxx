#ifndef TMSBOARDS_HXX
#define TMSBOARDS_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Defines and includes for Boards
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdio.h>
#include <string.h>
#include <tms/TMSRegisters.hxx>
#include <evPin.hxx>

class evBoard {
	private:
		// The default and copy constructor should not be called.
		// Pass object by reference.
		evBoard() {}
		evBoard(evBoard &From) { From = From; }

		const char *BoardName;
		int DiagRunResult;
		int Optional;
	public:
		typedef enum {
			
		} evBrdType;
		
		evBoard(const char *name) : Optional(0), DiagRunResult(-1) { BoardName = name; }
		~evBoard() {}


		const char *Name( ) 		{ return BoardName; }
		void SetOptional(int val) 	{ Optional = val; }	// 1 == the board is not required 

		virtual int IsInstalled(const evTestCh &inst);
		virtual int IsUpdated(const evTestCh &inst);
		virtual unsigned long BoardIDValue(const evTestCh &inst);	// This is the full Board ID register read
		virtual unsigned long BoardID(const evTestCh &inst);		// Just the Board ID
		virtual unsigned long BoardRev(const evTestCh &inst);		// Just the Board Rev
		virtual unsigned long BoardSerialNumber(const evTestCh &inst);	// Just the Serial Number

		virtual int QuickTest(int option);	// Do a quick diag of the board and return 0 if FAILED
};

class evCrate {
	private:
		// The default and copy constructor should not be called.
		// Pass object by reference.
		evCrate() {}
		evCrate(evCrate &From) { From = From; }
		int Optional;
                int DiagRunResult;
		char *CrateName;
	public:
		evCrate(const char *name);
		~evCrate() {};
		
};

class evTester {
	private:
		// The default and copy constructor should not be called.
		// Pass object by reference.
		evTester() {}
		evTester(evTester &From) { From = From; }
                int DiagRunResult;
		char *TesterName;

	public:
		evTester(const char *name);
		~evTester() {}
		
};

#endif // TMSBOARDS_HXX
