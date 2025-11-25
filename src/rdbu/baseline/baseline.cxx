/***************************************************************************
        Copyright (C) LTX Corporation 1999. All rights reserved.

        Module: baseline.cxx 

        Created: Vincent Schommer, July 22, 1999

	Function: Generates the VX250 and VX500 hardware baseline levels definition file.
	  The file format is:

	  --------------------------------------------------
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

	  This program is compiled and executed during system software build
	  and the generated binary file and associated header file are then
	  copied to the $CUSTOMER_DIR directory.

	History:
	 07-23-99  vas  Initial creation.
	 08-16-99  vas  Added DWBFNT board to baseline. (SPR LTXun05613)
	                Revised baseline level ordering
	 02-24-00  vas  Revised variation levels for baseline 4  and added baseline 5. (SPR LTXun09668)
         04-15-10  rep  SPR128837. Add fifth baseline to FX1
         09-27-10  rep  SPR130287. Add second board baseline for HS
         10-18-10  rep  SPR130287. Add sixth and seventh tester baselines

 **************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <baseline.hxx>

#if 0
const int FILE_REV = 3;
const int NUM_BASELINES = 5;
const int NUM_BOARD_RECS = 10;

baseline_board_rec bl_2_board_recs[] = {
    { "FABID",  0x0D9, 3, 1, 0, 0 },
    { "TSBDID", 0x0F7, 2, 0, 0, 0 },
    { "DWBBID", 0x0E9, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_3_board_recs[] = {
    { "FABID",  0x0D9, 4, 1, 0, 0 },
    { "TSBDID", 0x0F7, 3, 0, 0, 0 },
    { "DWBBID", 0x0E9, 2, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_4_board_recs[] = {
    { "FABID",  0x0D9, 4, 1, 0, 0 },
    { "TSBDID", 0x0F7, 4, 0, 0, 0 },
    { "DWBBID", 0x0E9, 3, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_5_board_recs[] = {
    { "FABID",  0x0D9,  5, 1, 0, 0 },
    { "TSBDID", 0x0F7,  4, 0, 0, 0 },
    { "DWBBID", 0x0E9,  3, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_6_board_recs[] = {
    { "FABID",  0x0D9,  5, 1, 0, 0 },
    { "TSBDID", 0x0F7,  4, 0, 0, 0 },
    { "DWBBID", 0x0E9,  3, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_rec_hdr baselines[] = {
    { sizeof(baseline_rec_hdr) + sizeof(bl_6_board_recs), 6, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_5_board_recs), 5, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_4_board_recs), 4, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_3_board_recs), 3, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_2_board_recs), 2, NUM_BOARD_RECS, 0, 0, 0 },
};

#elif defined(VX500)
const int FILE_REV = 3;
const int NUM_BASELINES = 4;
const int NUM_BOARD_RECS = 10;

baseline_board_rec bl_3_board_recs[] = {
    { "FABID" , 0x0E4, 0, 1, 0, 0 }, 
    { "TSBDID", 0x0F6, 0, 0, 0, 0 }, 
    { "TSBDID", 0x0FB, 0, 0, 0, 0 },
    { "DWBBID", 0x0E9, 0, 0, 0, 0 },
    { "PECHF",  0x088, 0, 1, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_4_board_recs[] = {
    { "FABID" , 0x0E4, 3, 1, 0, 0 },
    { "TSBDID", 0x0F6, 2, 0, 0, 0 },
    { "TSBDID", 0x0FB, 0, 0, 0, 0 },
    { "DWBBID", 0x0E9, 4, 0, 0, 0 },
    { "PECHF",  0x088, 5, 1, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_5_board_recs[] = {
    { "FABID" , 0x0E4, 4, 1, 0, 0 },
    { "TSBDID", 0x0F6, 3, 0, 0, 0 },
    { "TSBDID", 0x0FB, 0, 0, 0, 0 },
    { "DWBBID", 0x0E9, 4, 0, 0, 0 },
    { "PECHF",  0x088, 5, 1, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_6_board_recs[] = {
    { "FABID" , 0x0E4, 4, 1, 0, 0 },
    { "TSBDID", 0x0F6, 3, 0, 0, 0 },
    { "TSBDID", 0x0FB, 0, 0, 0, 0 },
    { "DWBBID", 0x0E9, 4, 0, 0, 0 },
    { "PECHF",  0x088, 5, 1, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_rec_hdr baselines[] = {
    { sizeof(baseline_rec_hdr) + sizeof(bl_6_board_recs), 6, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_5_board_recs), 5, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_4_board_recs), 4, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_3_board_recs), 3, NUM_BOARD_RECS, 0, 0, 0 }
};

#elif defined (VX4)

const int FILE_REV = 3;
const int NUM_BASELINES = 7;
const int NUM_BOARD_RECS = 10;

baseline_board_rec bl_1_board_recs[] = {
    { "PEXBID", 0x06A, 1, 1, 0, 0 }, 
    { "FACBID", 0x06B, 2, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 0, 0, 0, 0 },
    { "FTBPID", 0x06F, 0, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 },  
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_2_board_recs[] = {
    { "PEXBID", 0x06A, 2, 1, 0, 0 }, 
    { "FACBID", 0x06B, 2, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 0, 0, 0, 0 },
    { "FTBPID", 0x06F, 0, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_3_board_recs[] = {
    { "PEXBID", 0x06A, 3, 1, 0, 0 }, 
    { "FACBID", 0x06B, 3, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 0, 0, 0, 0 },
    { "FTBPID", 0x06F, 0, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 }, 
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};
baseline_board_rec bl_4_board_recs[] = {
    { "PEXBID", 0x06A, 3, 1, 0, 0 }, 
    { "FACBID", 0x06B, 3, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 0, 0, 0, 0 },
    { "FTBPID", 0x06F, 0, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 }, 
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};
baseline_board_rec bl_5_board_recs[] = {
    { "PEXBID", 0x06A, 4, 1, 0, 0 }, 
    { "FACBID", 0x06B, 4, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 1, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 }, 
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_6_board_recs[] = {
    { "PEXBID", 0x06A, 5, 1, 0, 0 }, 
    { "FACBID", 0x06B, 4, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 1, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 }, 
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec bl_7_board_recs[] = {
    { "PEXBID", 0x06A, 7, 1, 0, 0 }, 
    { "FACBID", 0x06B, 6, 0, 0, 0 },
    { "VXBDID", 0x06C, 2, 0, 0, 0 }, 
    { "TMBBID", 0x071, 2, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "VXDBID", 0x073, 1, 0, 0, 0 }, 
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_rec_hdr baselines[] = {
    { sizeof(baseline_rec_hdr) + sizeof(bl_7_board_recs), 7, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_6_board_recs), 6, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_5_board_recs), 5, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_4_board_recs), 4, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_3_board_recs), 3, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_2_board_recs), 2, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_1_board_recs), 1, NUM_BOARD_RECS, 0, 0, 0 },
};

// VX5 Baselines
const int NUM_VX5_BASELINES = 5;

baseline_board_rec vx5_bl_1_board_recs[] = {
    { "PEXBID", 0x0A1, 1, 1, 0, 0 }, 
    { "FACBID", 0x06B, 5, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 1, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "JDBPID", 0x074, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec vx5_bl_2_board_recs[] = {
    { "PEXBID", 0x0A1, 2, 1, 0, 0 }, 
    { "FACBID", 0x06B, 5, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 1, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "JDBPID", 0x074, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec vx5_bl_3_board_recs[] = {
    { "PEXBID", 0x0A1, 3, 1, 0, 0 }, 
    { "FACBID", 0x06B, 5, 0, 0, 0 },
    { "VXBDID", 0x06C, 1, 0, 0, 0 }, 
    { "TMBBID", 0x071, 1, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "JDBPID", 0x074, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec vx5_bl_4_board_recs[] = {
    { "PEXBID", 0x0A1, 4, 1, 0, 0 }, 
    { "FACBID", 0x06B, 6, 0, 0, 0 },
    { "VXBDID", 0x06C, 2, 0, 0, 0 }, 
    { "TMBBID", 0x071, 2, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "JDBPID", 0x074, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};

baseline_board_rec vx5_bl_5_board_recs[] = {
    { "PEXBID", 0x0A1, 4, 1, 0, 0 }, 
    { "FACBID", 0x06B, 6, 0, 0, 0 },
    { "VXBDID", 0x06C, 2, 0, 0, 0 }, 
    { "TMBBID", 0x071, 2, 0, 0, 0 },
    { "FTBPID", 0x06F, 1, 0, 0, 0 },
    { "JDBPID", 0x074, 1, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 },
    { "", 0, 0, 0, 0, 0 }
};


baseline_rec_hdr vx5_baselines[] = {
    { sizeof(baseline_rec_hdr) + sizeof(vx5_bl_5_board_recs), 5, NUM_BOARD_RECS, 0, 0, 0 },  
    { sizeof(baseline_rec_hdr) + sizeof(vx5_bl_4_board_recs), 4, NUM_BOARD_RECS, 0, 0, 0 },  
    { sizeof(baseline_rec_hdr) + sizeof(vx5_bl_3_board_recs), 3, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(vx5_bl_2_board_recs), 2, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(vx5_bl_1_board_recs), 1, NUM_BOARD_RECS, 0, 0, 0 }
};

#elif defined(VX6) // FX1
const int FILE_REV = 2;
const int NUM_BASELINES = 6;
const int NUM_BOARD = 6;
const int NUM_BOARD_RECS = 4;

const int tester_type_baseline[NUM_TESTER_BASELINE][BASELINE_BOARD_MAX] = {
// 0   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15   16   17   18 
  {0 ,-1, -1, -1,  0,  0, -1, -1, -1, -1, -1, -1, -1,  0, -1, -1,  -1,  -1,  -1 },
  {1 ,-1 ,-1 ,-1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {2 , 1 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {3 , 1 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {4 , 1 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {2 , 2 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {3 , 2 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 },
  {4 , 2 , 1 , 1,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   0,  -1,  -1 }
};


baseline_board_rec board_recs[BASELINE_BOARD_MAX][NUM_BOARD_BASELINE] = {
  {  //  EVb_PECFX 0
    { "PEXBID",           0x0A7, 0, 1, 'N',  29, 19, 0, 0 },
    { "PEXBID",           0x0A7, 1, 1, 'F',  35, 37, 0, 0 },
    { "PEXBID",           0x0A7, 2, 1, 'A',  35, 41, 0, 0 },
    { "PEXBID",           0x0A7, 3, 1, 'A',  35, 52, 0, 0 },
    { "PEXBID",           0x0A7, 4, 1, 'A',  35, 71, 0, 0 },
    { "",                 0,     0, 0, '0',   0,  0, 0, 0 },
  },

  {  // EVb_PECHS 1 
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "PEXBID",           0x0AD, 1, 1, 'A',  41, 82, 0, 0 },
    { "PEXBID",           0x0AD, 2, 1, 'B',  47, 85, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 0, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 0, '0',  0,  0,  0, 0 }
  },

  {  // EVb_PECFX2 2 
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "PEXBID",           0x0AF, 1, 1, 'B',  41, 82, 0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 }
  },

  {  //  EVb_PECHV 3
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "PEXBID",           0x0AE, 1, 1, 'B',  69, 80, 0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 },
    { "",                 0,     0, 1, '0',  0,  0,  0, 0 }
  },

  {   // EVb_FACFX 4
    { "FACBID",           0x0A8, 0, 0, 'A',  38, 0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 }
  },

  { //  EVb_TMBDFX_TMBD2_REFCLK 5// crate 0  
    { "EVb_TMBDFX_TMBD2_REFCLK",   0x0B0, 0, 0, 'B',  0,  0, 0, 0 },
    { "EVb_TMBDFX_TMBD2_REFCLK",   0x0B0, 0, 0, 'C',  0,  0, 0, 0 },
    { "",                              0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                              0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                              0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                              0, 0, 0, '0',  0,  0, 0, 0 }
  },

  { // EVb_TMBDFX_TMBD3_REFCLK 6
    { "EVb_TMBDFX_TMBD3_REFCLK", 0x0BA, 0, 0, 'F', 0, 0, 0, 0 },
    { "",                        0,     0, 0, '0', 0, 0, 0, 0 },
    { "",                        0,     0, 0, '0', 0, 0, 0, 0 },
    { "",                        0,     0, 0, '0', 0, 0, 0, 0 },
    { "",                        0,     0, 0, '0', 0, 0 , 0, 0 },
    { "",                        0,     0, 0, '0', 0, 0 , 0, 0 }
  },
  {  //  EVb_TMBDFX_TMBD2_TMU_REFCLK 7
    { "EVb_TMBDFX_TMBD2_TMU_REFCLK",   0x0B2, 0, 0, 'D',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 }
  },

  {  // EVb_TMBDFX_TMBD3_TMP_REFCLk 8
    { "EVb_TMBDFX_TMBD3_TMP_REFCLK",   0x0B8, 0, 0, 'H',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                              0,     0, 0, '0',  0, 0, 0, 0 }
  },
 {  // EVb_TMBDFX 9
    { "EVb_TMBDFX",      0x0A9, 0, 0, 'B',  0, 0, 0, 0 },
    { "",                0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                0,     0, 0, '0',  0, 0, 0, 0 }
  },

 {  // EVb_TMBDFX_TMBD3 10
    { "EVb_TMBDFX_TMBD3",      0x0B9, 0, 0, 'G',  0, 0, 0, 0 },
    { "",                      0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                      0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                      0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                      0,     0, 0, '0',  0, 0, 0, 0 },
    { "",                      0,     0, 0, '0',  0, 0, 0, 0 }
  },
 {   // EVb_TMBDFX_TMBD2_TMU 11 
   { "EVb_TMBDFX_TMBD2_TMU",       0x0B1, 0, 0, 'F',  0, 0, 0, 0 },
   { "",                           0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                           0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                           0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                           0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                           0,     0, 0, '0',  0, 0, 0, 0 }
  },

 {  // EVb_TMBDFX_TMBD3_TMP 12
   { "EVb_TMBDFX_TMBD3_TMP",   0x0BB, 0, 0, 'H',  0, 0, 0, 0 },
   { "",                       0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                       0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                       0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                       0,     0, 0, '0',  0, 0, 0, 0 },
   { "",                       0,     0, 0, '0',  0, 0, 0, 0 }
  },
  {  //  EVb_TMBDFX_RIDR1 13 
    { "EVb_TMBDFX_RIDR1",       0x0B3, 0, 0, 'A',  0, 0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 }
  },
  {  // EVb_TMBDFX_RIDR2 14
    { "EVb_TMBDFX_RIDR2",       0x0B4, 2, 0, 'A',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 }
  },
  {  // EVb_TMBDFX_RIDR3 15
    { "EVb_TMBDFX_RIDR3",       0x0B5, 1, 0, 'B',  0, 0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                       0,     0, 0, '0',  0,  0, 0, 0 }
  },
  {  // EVb_TMBDFX_RIDR4 16
    { "EVb_TMBDFX_RIDR4",       0x0B3, 2, 0, 'B',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 },
    { "",                           0, 0, 0, '0',  0,  0, 0, 0 }
  },
  {  //   BASELINE_board_spare1,
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 }
  },
  {  //   BASELINE_board_spare2,
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 },
    { "",                 0,     0, 0, '0',  0,  0, 0, 0 }
  },

};

#else
const int FILE_REV = 3;
const int NUM_BASELINES = 4;
const int NUM_BOARD_RECS = 3;

baseline_board_rec bl_2_board_recs[] = {
    { "FABID",  0x0D9, 3, 1, 0, 0 },
    { "TSBDID", 0x0F7, 2, 0, 0, 0 },
    { "DWBBID", 0x0E9, 1, 0, 0, 0 }
};

baseline_board_rec bl_3_board_recs[] = {
    { "FABID",  0x0D9, 4, 1, 0, 0 },
    { "TSBDID", 0x0F7, 3, 0, 0, 0 },
    { "DWBBID", 0x0E9, 2, 0, 0, 0 }
};

baseline_board_rec bl_4_board_recs[] = {
    { "FABID",  0x0D9, 4, 1, 0, 0 },
    { "TSBDID", 0x0F7, 4, 0, 0, 0 },
    { "DWBBID", 0x0E9, 3, 0, 0, 0 }
};

baseline_board_rec bl_5_board_recs[] = {
    { "FABID",  0x0D9,  5, 1, 0, 0 },
    { "TSBDID", 0x0F7,  4, 0, 0, 0 },
    { "DWBBID", 0x0E9,  3, 0, 0, 0 }
};

baseline_rec_hdr baselines[] = {
    { sizeof(baseline_rec_hdr) + sizeof(bl_5_board_recs), 5, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_4_board_recs), 4, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_3_board_recs), 3, NUM_BOARD_RECS, 0, 0, 0 },
    { sizeof(baseline_rec_hdr) + sizeof(bl_2_board_recs), 2, NUM_BOARD_RECS, 0, 0, 0 }
};
#endif

int main (int, char *[])
{

    FILE* fp;
    baseline_header bl_hdr;
    bl_hdr.revision = FILE_REV;

#if defined (VX250) || defined (VX500) || 0
    baseline_board_rec* board_recs[NUM_BASELINES];
    bl_hdr.num_baselines = NUM_BASELINES;
    bl_hdr.num_board_baselines = 0;
#else
    bl_hdr.num_baselines = NUM_TESTER_BASELINE;
    bl_hdr.num_board_baselines = NUM_BOARD_BASELINE;

#endif
    
#if defined(VX4) 
    baseline_board_rec* vx5_board_recs[NUM_VX5_BASELINES];
#endif
    
    // initialize the board record data pointer array
#if 0
    board_recs[0] = &bl_6_board_recs[0];
    board_recs[1] = &bl_5_board_recs[0];
    board_recs[2] = &bl_4_board_recs[0];
    board_recs[3] = &bl_3_board_recs[0];
#elif defined (VX4)

    board_recs[0] = &bl_7_board_recs[0];
    board_recs[1] = &bl_6_board_recs[0];
    board_recs[2] = &bl_5_board_recs[0];
    board_recs[3] = &bl_4_board_recs[0];
    board_recs[4] = &bl_3_board_recs[0];
    board_recs[5] = &bl_2_board_recs[0];
    board_recs[6] = &bl_1_board_recs[0];
    // VX5 Baselines
    vx5_board_recs[0] = &vx5_bl_5_board_recs[0];
    vx5_board_recs[1] = &vx5_bl_4_board_recs[0];
    vx5_board_recs[2] = &vx5_bl_3_board_recs[0];
    vx5_board_recs[3] = &vx5_bl_2_board_recs[0];
    vx5_board_recs[4] = &vx5_bl_1_board_recs[0];
#elif defined(VX250)
    board_recs[0] = &bl_6_board_recs[0];
    board_recs[1] = &bl_5_board_recs[0];
    board_recs[2] = &bl_4_board_recs[0];
    board_recs[3] = &bl_3_board_recs[0];
    board_recs[4] = &bl_2_board_recs[0];
#endif

    // create the  baseline data file
#if defined(VX4) 
    fp = fopen ("VX4_baseline", "w");
#else    
    fp = fopen ("baseline", "w");
#endif  

    if (fp == NULL) {
        fprintf (stderr, "Error - could not create baseline file! Aborting program\n");
	exit(1);
    }
    // write the baseline header
    fwrite (&bl_hdr, sizeof(bl_hdr), 1, fp);

    int blx = 0;
   // write the baseline records
#if defined(VX6)
    // write the tester baseline records
    for ( blx = 0; blx < NUM_TESTER_BASELINE; blx++) {
        fwrite (&tester_type_baseline[blx], sizeof(tester_type_baseline[blx]), 1, fp);
    }
    for ( blx = 0; blx < BASELINE_BOARD_MAX; blx++) {
        // write the board variation records for this board
	for (int bdx = 0; bdx < NUM_BOARD_BASELINE; bdx++) {
	    fwrite (&board_recs[blx][bdx], sizeof(baseline_board_rec), 1, fp);
	}
    }
#else
    for ( blx = 0; blx < NUM_BASELINES; blx++) {
        fwrite (&baselines[blx], sizeof(baseline_rec_hdr), 1, fp);

	// write the board variation records for this baseline
	baseline_board_rec* bd_rec_ptr = board_recs[blx];
	for (int bdx = 0; bdx < baselines[blx].num_board_recs; bdx++) {
	  fwrite (bd_rec_ptr++, sizeof(baseline_board_rec), 1, fp);
	}
    }
#endif

    // close the file
    fclose (fp);
    
// create the VX5 baseline data file
#if defined(VX4)
    fp = fopen ("VX5_baseline", "w");
    bl_hdr.num_baselines = NUM_VX5_BASELINES;

    if (fp == NULL) {
        fprintf (stderr, "Error - could not create VX5 baseline file! Aborting program\n");
	exit(1);
    }
    // write the baseline header
    fwrite (&bl_hdr, sizeof(bl_hdr), 1, fp);

    // write the baseline records
    for (blx = 0; blx < NUM_VX5_BASELINES; blx++) {
        fwrite (&vx5_baselines[blx], sizeof(baseline_rec_hdr), 1, fp);

	// write the board variation records for this baseline
	baseline_board_rec* bd_rec_ptr = vx5_board_recs[blx];
	for (int bdx = 0; bdx < vx5_baselines[blx].num_board_recs; bdx++) {
	  fwrite (bd_rec_ptr++, sizeof(baseline_board_rec), 1, fp);
	}
    }
    // close the file
    fclose (fp);
#endif
    
    return 0;
}
