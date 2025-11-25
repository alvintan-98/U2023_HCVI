//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: Config.hxx
// Created: Nov 04, 1994
// Description:
//
//  05/05/95  -jmd-  Added board_names typedef
//  05/08/95  -jmd-  Added BoardToName( ) and NameToBoard( )
//  08/23/96  -AL-   Added IsBoardTypeRevInstalled().
// 07/29/97 -jmd- Removed rtls_stubs include file, added tm_globals.hxx


#ifndef CONFIG_HXX
#define CONFIG_HXX

#ifndef RTUS_BIT_CODES_H
#endif

#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif

#ifndef RTTS_STUBS_H
#endif

#include <stdarg.h>
#include <stdio.h>

enum  board_names {
    TSINT,
    DWBFNT,
    FARMNT,
    
	NULL_BOARD
	};
	
//
//  Given an arbitrary register name return it's respective board ID register
//
reg_names
GetRegBdID( reg_names RegName,
	    boolean PrintStatus	= FALSE,
	    boolean FailStatus	= FALSE,
	    boolean Debug	= FALSE );


//
//  See if the board for the given pin number is installed
//
boolean
IsBoardPinInstalled( reg_names BdId,
		  int32 PinNumber     = 0,
		  boolean PrintStatus = FALSE,
		  boolean FailStatus  = FALSE,
		  boolean Debug	      = FALSE );


//
//  See if any instance of a board is installed
//
boolean
IsBoardInstalled( reg_names BdId,
		  boolean PrintStatus = FALSE,
		  boolean FailStatus  = FALSE,
		  boolean Debug	      = FALSE );

//
//  Find the format of the board given it's board ID
//
int32
GetBoardFormat( reg_names BoardID,
		boolean PrintStatus = FALSE,
		boolean FailStatus  = FALSE,
		boolean Debug	    = FALSE );

//
//  Given an arbitrary register and a pin number find out if that register
//  instance is installed
//
boolean
IsRegInstalled( reg_names RegName,
		int32 PinNumber	    = 0,
		boolean PrintStatus = FALSE,
		boolean FailStatus  = FALSE,
		boolean Debug	    = FALSE );


//
//  Given an board ID and a board type find out if that register
//  instance is installed
//
boolean
IsBoardTypeInstalled( reg_names BdId,
		      int32 BdType,
		      boolean PrintStatus,
		      boolean FailStatus,
		      boolean Debug );


//
//  Given an board ID, a board type, and rev find out if that register
//  instance is installed
//
boolean
IsBoardTypeRevInstalled( reg_names BdId,
                         int32 BdType,
                         int32 Rev,
                         boolean PrintStatus,
                         boolean FailStatus,
                         boolean Debug );

//
//  given a register scan the DiagInfo[] database to determine the board name for that register.
//  if the register is not found then a NULL pointer is returned.
//
const char *
GetBoardName( reg_names Register,
	      boolean PrintStatus = FALSE,
	      boolean FailStatus  = FALSE,
	      boolean Debug	  = FALSE );


//
//  given a register find the number of registers per tpa
//
int
GetRegInstsPerTpa( reg_names Register,
	      boolean PrintStatus = FALSE,
	      boolean FailStatus  = FALSE,
	      boolean Debug	  = FALSE );


//
//  given a register scan the DiagInfo[] database to find the register instances per tpa and
//  return the register format
//
int
GetRegFormat( reg_names Register,
	      boolean PrintStatus = FALSE,
	      boolean FailStatus  = FALSE,
	      boolean Debug	  = FALSE );

/**
 * 
 * given a register and the register instance per system return the TPA number.
 * on error TPA_0 is returned.
 * @param Register
 * @param InstPerSystem
 * @param PrintStatus
 * @param FailStatus
 * @param Debug
 * 
 * @return ev_tpa_num
 */
ev_tpa_num
GetRegTpaNumber( reg_names Register,
		 int32 InstPerSystem,
		 boolean PrintStatus = FALSE,
		 boolean FailStatus  = FALSE,
		 boolean Debug	     = FALSE );


/**
 * basically the converts a char string to reg_names enum with check for NULL input
 * @param Register
 * 
 * @return reg_names
 */
reg_names
NameToReg( char* Register );


/**
 *  converts a reg_names enumeration to a char string
 * @param name
 * @param Register
 * 
 * @return const char*
 */
const char *
RegToName( char *name, reg_names Register );

/**
 * converts a reg_names enumeration to a char string
 * @param Register
 * 
 * @return const char*
 */
const char *
RegToName( reg_names Register );


/**
 * Returns the board's revision level.  Returns ( -1 ) if board not found
 * @param BoardID
 * @param Tpa
 * @param InstPerTpa
 * 
 * @return int
 */
int
GetBoardRev( reg_names BoardID, int Tpa, int InstPerTpa );


/**
 * 
 * Using the DiagInfo[] structure get all of the different boards that can be used in
 * the test system.
 * given a pointer to an array of char pointers to store the board names
 * @param Boards
 * @param Debug
 * 
 * @return int
 */
int
GetSystemBoards( char** Boards, boolean Debug = FALSE );


/**
 * 
 * Using the DiagInfo[] structure get all of the different registers that are part of
 *  a given board
 * @param Board
 * @param Registers
 * 
 * @return int
 */
int
GetBoardRegs( char* Board, char** Registers );

/**
 * Fill an array with the all of the possible instances of the given register that the
 *   test system can have.  This routine does not check for installed instances just possible
 *   instances.
 * 
 * @param RegName
 * @param RegInstAry
 * 
 * @return int
 */
int
GetRegInsts( char* RegName, int* RegInstAry );


//
//  This routine checks to see if the given pin has it's respective supporting sub-assemblies
//  installed.
//  The following sub-assemblies are checked to see if they are installed:
//  D50:
//      DWBF
//      DWBF-VMOD
//      FARM50
//      FARM50-VMOD
//
//  D100:
//       CPMYP
//       DPMP
//       FARMB
//
//  If any of the above sub-assemblies for the given pin are not installed then a FALSE is
//  returned.
//
boolean
IsPinInstalled( int32 PinNumber,
		int32 TestHead	    = 0,
		boolean PrintStatus = FALSE,
		boolean FailStatus  = FALSE,
		boolean Debug	    = FALSE);


boolean
IsPinGroupInstalled( evc_Pgid  PinGroup,
		int32 TestHead	    = 0,
		boolean PrintStatus = FALSE,
		boolean FailStatus  = FALSE,
		     boolean Debug  = FALSE );


//
//  Given a pin group and a pointer to an array of integers fill the array of integers
//  with the pin numbers of the pins that are installed.  Return the number of installed
//  pins that were found.
//
int
GetPinArray( evc_Pgid PinGroup, int32 *PinArray );



//
// basically the converts a char string to board_names enum with check for NULL input
//
board_names
NameToBoard( char* Board );


//
// converts a board_names enumeration to a char string
//
const char *
BoardToName( char *name, board_names Board );

const char *
BoardToName( board_names Board );


#endif
