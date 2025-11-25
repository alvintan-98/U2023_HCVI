/***************************************************************************
        Copyright (C) LTX Corporation 1999. All rights reserved.

        Module: baseline.hxx 

        Created: Vincent Schommer, July 22, 1999

	Function: Defines the record structures for the VX250 hardware
	          baseline levels definition file and some baseline level enum
                  parameters (rrvt).

	  The file format is:

	  ==================================================
	  |  baseline_header                               |
	  ==================================================
	  |  first baseline_rec_hdr                        |
	  --------------------------------------------------
	  |  first baseline_board_rec for first baseline   |
	  --------------------------------------------------
	  |  second baseline_board_rec for first baseline  |
	  --------------------------------------------------
	  |  nth baseline_board_rec for first baseline     |
	  ==================================================
	  |  second baseline_board_rec                     |
	  --------------------------------------------------
	  |  first baseline_board_rec for second baseline  |
	  --------------------------------------------------
	  |  second baseline_board_rec for second baseline |
	  --------------------------------------------------
	  |  nth baseline_board_rec for second baseline    |
	  ==================================================
	  |  nth baseline_board_rec for last baseline      |
	  --------------------------------------------------
	  --------------------------------------------------
	  --------------------------------------------------
	  ==================================================

	  The baseline definitions are in the order of the highest baseline
	  to the lowest with the first baseline being the highest.

	History:
	 07-23-99  vas  Initial creation.
	 07-26-99  vas  Added file structure comments. (SPR LTXun05613)
	 08-17-99  vas  Added baseline level ordering comment. (SPR LTXun05613)
	 02-24-00  vas  Added baseline 5. (SPR LTXun09668)
         04-15-10  rep  SPR128837. Add fifth baseline to FX1
         10-18-10  rep  SPR128837. Add sixth and seventh tester baseline (SPR130287)


 **************************************************************************/



// Baseline values


enum {MinBaseline = 2,
      MaxBaseline = 5
      };

typedef int bl_int32;  // needs to always be 32 bits
const int NUM_TESTER_BASELINE = 8; // number of tester baseline 
const int NUM_BOARD_BASELINE = 6;  // number of board specific baseline   
const int BASELINE_BOARD_MAX = 19;

const int NAME_SIZE = 64;


// baseline file header
struct baseline_header{
    bl_int32 revision;               // baseline file revision level
    bl_int32 num_baselines;          // number of tester baseline records in file
    bl_int32 num_board_baselines;    // number of board baseline records in file for FX tester
    bl_int32 spare2;
    bl_int32 spare3;
};

// baseline definition header
struct baseline_rec_hdr {
    bl_int32 baseline_rec_size;  // size of this baseline record (includes all baseline board records)
    bl_int32 baseline_number;    // baseline number defined by the board records
    bl_int32 num_board_recs;     // number of board records for this baseline
    bl_int32 spare1;
    bl_int32 spare2;
    bl_int32 spare3;
};

// board variation level required for baseline
struct baseline_board_rec{
    char  bid_reg_name[NAME_SIZE];  // board ID register name
    bl_int32 board_type;            // board type (enum evC_board_types_t)
    bl_int32 variation;             // minimum board variation for baseline
    bl_int32 pin_board;		    // a 1 identifies a per pin board type
    bl_int32 revision;              // minimum board revision for this baseline
    bl_int32 bibb_rev;              // minimum BIBB Rev for this baseline.
    bl_int32 reg_cap;               
    bl_int32 spare2;
    bl_int32 spare3;
};

