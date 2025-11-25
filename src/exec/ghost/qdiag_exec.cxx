
/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

    Module:
        qdiag_exec.cxx

    Created:
        7/17/91        Todd R. Kemmerling

    Purpose: 
        To handle any computation of diagnostic limits and generate datalogging information in 
        human understandable form. This information is placed in shared memory and can be accessed
        by the appropriate tool.

    History:
	 7/17/91 TRK Created.
	 8/09/91 -mpb- Corrected bug in measurement check.
	 8/23/91 -mpb- Added routine to create expected data tables for PMU and added error processing
		       for PMU measurments.  Added counts for number of tests run and failed.
		       Moved AD limits struct to q_diag_dat.h.
	 9/04/91 -mpb- Added expected data tables for DPS.
	 9/09/91 -mpb- Added expected data tables for pin level tests.
	 9/21/91 -mpb- Extensive rewrite of data processing routines.
	 9/23/91  TRK
	 9/23/91 -mpb- Fixed expected data problem on TH2 pin levels.
	10/03/91 -mpb- Disabled TH2 stuff for now.  Added limits on error printing.
		       Changed limits for 4A DPS clamp.
	11/01/91 -mpb- Changed limit for V/I FI-MV test from 0.1 to 0.15.
		       Made output format changes.
	11/05/91 -mpb- Added quick_diag summary.
	11/08/91 -mpb- Changed display to print V/I 1-4 instead of 0-3. 
	10/14/92 -trk- Stubbed out the quick diag object for the delta series.
	10/20/92 -mpb- Moved summary init to constructor.  Removed unused variables and 2-headed stuff.

 ***************************************************************************/

#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <TestProg.hxx>
#include <q_diag_dat.h>
#include <qdiag_exec.hxx>

/* #define COPYBUFF (*sp)[line++]->strcpy( buff ) */

extern shmem_struct       *tr_sp;

static const char *comp_label[8] = 
{
    "LOW",
    "FLOAT",
    "LOW",
    "FLOAT",
    "HIGH",
    "FLOAT",
    "HIGH",
    "FLOAT"
};

static const char *comp_levels[2] = 
{
    "0.0",
    "5.0"
};

static test_values vi_values[6] = 
{   /* START      STOP       INC.      TOL. */
    {  -30.0,      30.1,      4.0,       2.0    },  /* Force V, Measure V */
    {  -29.0,      29.1,      4.0,       2.0e-3 },  /* Force V, Measure I */
    { -200.0e-3,  201.0e-3,  30.0e-3,   10.0e-3 },  /* Force I, Measure I */
    { -190.0e-3,  201.0e-3,  30.0e-3,  150.0e-3 },  /* Force I, Measure V */
    {  -30.0,      30.1,      4.0,       2.0    },  /* V Clamp */
    { -200.0e-3,  200.0e-3,  30.0e-3,   20.0e-3 }   /* I Clamp */
};

static test_values ps_values[3][3] = 
{
    {  /* START     STOP       INC.      TOL. */
	{  16.0,     -16.1,     -2.0,      2.0    },  /* Force V  evR_dps800mA_ranges */
	{  15.0,     -15.1,     -2.0,      2.0    },  /* Force I */
	{  14.0,       0.0,   -100.0e-3, 100.0e-3 }   /* I Clamp */
    },
    {
	{   8.0,      -8.1,     -2.0,      2.0    },  /* Force V  evR_dps4A3R_ranges */
	{   7.0,      -7.1,     -2.0,      2.0    },  /* Force I */
	{   7.0,       0.0,   -200.0e-3, 250.0e-3 }   /* I Clamp */
    },
    {
	{   8.0,      -8.1,     -2.0,      2.0    },  /* Force V  evR_dps4A5R_ranges */
	{   7.0,      -7.1,     -2.0,      2.0    },  /* Force I */
	{   7.0,       0.0,   -200.0e-3, 250.0e-3 }   /* I Clamp */
    }
};

static tr_float_t psres[3] = 
{
    33.0, 4.0, 2.0
};

static test_values pin_values[MAX_LEVELS_TYPES] = 
{   /* START     STOP       INC.    TOL. */
    {  0.0,	  0.0,	    0.0,    0.0    },  /*DUMMY: Enum for pins begin with DVL = 1. */
    {  5.0,      -2.0,     -3.2,    1.0    },  /*DVL */
    {  6.0,      -1.0,     -3.2,    1.0    },  /*DVH */
    {  5.0,      -2.0,     -3.2,    1.0    },  /*CVL */
    {  6.0,      -1.0,     -3.2,    1.0    },  /*CVH */
    {  1.7,       200e-3,  -700e-3, 300e-6 },  /*ISRC_LO */
    { 17.0,       2.0,     -7.0,    3e-3   },  /*ISRC_HI */
    { -1.7,      -200e-3,   700e-3, 300e-6 },  /*ISNK_LO */
    {-17.0,      -2.0,      7.0,    3e-3   },  /*ISNK_HI */
    {  6.0,      -1.0,     -3.2,    1.0    },  /*VREF */
};

static const char *refnames[] =
{
    "*****", "DVL", "DVH", "CVL", "CVH", "ISRC_LO", "ISRC_HI", "ISNK_LO", "ISNK_HI", "VREF"
  };

class qd_print
{
  private:
    char textbuff[256];
  public:
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff)  /*General purpose text output. */
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }
    
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, int inint1, int inint2)  /*Used by AD */
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, inint1, inint2);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }
    
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, int instance, int numfails, int numtests)
      {  /*Used by VI/DPS */
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, instance, numfails, numtests);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }
    
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, tr_float_t measured, tr_float_t expected, tr_float_t error, tr_float_t min, tr_float_t max)  /* For analog tests. */
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, measured, expected, error, min, max);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }
    
    
    /* These next three are used for pin levels tests. */
    
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, char* rname, int thnum)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, rname, thnum);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }

    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, int ppin, char *rname, tr_float_t measured, tr_float_t expected, tr_float_t error, tr_float_t min, tr_float_t max)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, ppin, rname, measured, expected, error, min, max);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }

    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, int ppin, char *str1, char *str2)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf( textbuff, inbuff, ppin, str1, str2);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }


    /* This is used for the summary. */
    
    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, char* refname, int fails, int ntests)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, refname, fails, ntests);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }

    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, int refnum)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, refnum);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }

    void cpbuff(Chrptr1dArray *sptr, int& lnum, char *inbuff, char* rname)
      {
	  memset( textbuff, 0, sizeof(textbuff) );
	  sprintf(textbuff, inbuff, rname);
	  (*sptr)[lnum++].strcpy( textbuff, BASE_SHMINFO );
      }
};


 quick_diag::quick_diag()
{
}  /* end of constructor */


int  quick_diag::get_first_test()
{
    return( test_array[index++] );
    
}

int quick_diag::get_next_test()
{
    return( test_array[index++] );
}

int quick_diag::get_memsize() /* returns the memory size that needs to be allocated fixed at 6K for now. */
{
    /*    return( 6144 ); */
    return( 8192 );
}
