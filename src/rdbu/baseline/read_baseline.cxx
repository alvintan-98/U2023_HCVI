/***************************************************************************
        Copyright (C) LTX Corporation 2003. All rights reserved.

        Module: read_baseline.cxx 

        Created: Hem Oswal, July 15, 2003

        Function: This file is used to read the binary baseline file.
	This file is not compiled by the ST_Makefile.
	To compile this file, execute:
	  /opt/SUNWspro/bin/CC read_baseline.cxx -DVX6 -o read_baseline

	To run this file, execute:
	  read_baseline <baseline-file-name>
	  e.g., read_baseline $CUSTOMER_DIR/bin/VX500/baseline
	  e.g., read_baseline $CUSTOMER_DIR/bin/VX4/VX4_baseline

 **************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "baseline.hxx"

void read_baseline(char * baseline_filename);

main (int argc, char *argv[])
{
  if ( argc != 2){
    printf ("Error: Number of args = %d\n",argc);
    printf ("Syntax: read_baseline <baseline-file>\n");
    exit (1);
  }

  read_baseline(argv[1]);
}

void read_baseline(char * baseline_filename)
{
  FILE* fp;
  baseline_header bl_hdr;

  baseline_rec_hdr baselines;
 
    fp = fopen (baseline_filename, "r");
    if (fp == NULL) {
        fprintf (stderr, "Error - could not read baseline file: %s! Aborting program\n",baseline_filename);
	exit(1);
    }

    // read the baseline header
    fread (&bl_hdr, sizeof(bl_hdr), 1, fp);
    printf("File header: revision = %d, num_baselines = %d\n", bl_hdr.revision,
	   bl_hdr.num_baselines);

#if defined(VX6)
    int tester_type_baseline[NUM_TESTER_BASELINE][BASELINE_BOARD_MAX];
    baseline_board_rec board_recs[BASELINE_BOARD_MAX][NUM_BOARD_BASELINE];
    int blx = 0;
    // read the baseline records
       printf("PECFX      FACFX      TMBDFX      TMBBID_REF TMBBID_TMU TMBBID_TMU_REF \n");
       printf("------------------------------------------------------------------------\n");
    for ( blx = 0; blx < NUM_TESTER_BASELINE; blx++) {
        fread (&tester_type_baseline[blx], sizeof(tester_type_baseline[blx]), 1, fp);
    }

   // write the baseline records
    for ( blx = 0; blx < BASELINE_BOARD_MAX; blx++) {
	// write the board variation records for this board
	for (int bdx = 0; bdx < NUM_BOARD_BASELINE; bdx++) {
	  fread (&board_recs[blx][bdx], sizeof(baseline_board_rec), 1, fp);
	} 
    }

    for ( blx = 0; blx < NUM_TESTER_BASELINE; blx++) {
	// read the board variation records for this baseline
	// baseline_board_rec* bd_rec_ptr = vx5_board_recs[blx];
	for (int bdx = 0; bdx <BASELINE_BOARD_MAX ; bdx++) {
	  printf(" %02d        ", tester_type_baseline[blx][bdx] );
	}
	printf(" \n");  
    }

   // write the baseline records
    for ( blx = 0; blx < BASELINE_BOARD_MAX; blx++) {
	// write the board variation records for this board
	for (int bdx = 0; bdx < NUM_BOARD_BASELINE; bdx++) {
     	  printf("%2d \t%s \t0x%04X \t%4d \t%4d \t%4d \t%4d\n",bdx+1, board_recs[blx][bdx].bid_reg_name, board_recs[blx][bdx].board_type, board_recs[blx][bdx].variation, board_recs[blx][bdx].spare1, board_recs[blx][bdx].spare2, board_recs[blx][bdx].spare3);
	}
	printf(" \n");  
       
    }
#else
    baseline_board_rec board_recs;
    // read the baseline records
    for (int blx = 0; blx < bl_hdr.num_baselines; blx++) {

        fread (&baselines, sizeof(baseline_rec_hdr), 1, fp);
	printf("Baseline header: baseline_rec_size : %d, baseline_number: %d, num_board_recs: %d\n",
	        baselines.baseline_rec_size, baselines.baseline_number, baselines.num_board_recs);
	printf("S.No.   BoaName BoaType Variation Spare1 Spare2 Spare3\n");
        printf("----------------------------------------------------------\n");
	// read the board variation records for this baseline
	// baseline_board_rec* bd_rec_ptr = vx5_board_recs[blx];
	for (int bdx = 0; bdx < baselines.num_board_recs; bdx++) {
	  fread (&board_recs, sizeof(baseline_board_rec), 1, fp);
	  printf("%2d \t%s \t0x%04X \t%4d \t%4d \t%4d \t%4d\n",bdx+1, board_recs.bid_reg_name, board_recs.board_type, board_recs.variation, board_recs.spare1, board_recs.spare2, board_recs.spare3);
	}
    }
#endif

    // close the file
    fclose (fp);
}





