#ifndef ZIPPER_TABLE_HXX
#define ZIPPER_TABLE_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: ZipperTable.hxx

	Created: Don Organ - April 22, 1991

	Purpose: Manages the information from combining a pattern
		with CycleFormats.

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/


// these things from below duplicated here to make thing compile 5-13-95 VG
// these things from below duplicated here to make thing compile 5-13-95 VG

#define EVZ_NO_SIGNATURE -1
#define EVZ_HASH_TABLE_SIZE 0x400          /* Must be a power of 2 */
#define EVZ_DEFAULT_NUM_OF_ERRORS	10
#define EVZ_EXPR_STR_LEN		1024
#define EVZ_TIMING_PATTERN_ZID_STR	"123456"		/* make it a large number */

typedef int evz_Wcmdid;		/* Ditto. This is an identifier for a block (vector) */

class evz_ZipperTableObjectPtr;
enum evz_ZipperType
{
    NOTHING_HERE_BOSS
};

class reg_val_t;


#endif
