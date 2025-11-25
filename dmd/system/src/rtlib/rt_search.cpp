#if 0
$Header$

/******************************************************************
 *  Module:     rt_search.c
 *  Author:     Zeev Raz/Ying Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the run time library of generic
 *              serach routine
 ******************************************************************/


$Log$
#endif


/**********************************************************************************

                            Search - Multi Pin search.
                      ----------------------------------------

 General Assumptions:

 1. The search will utilize a Patgen burst
 2. Search decisions are a function of the fail counter per pin.
    ( based on 50% - averaged method)
 3. When done - search val contains the search results. Each pin has its own
    result value.
 4. The tester needs to be initialized by the calling function before the
    search.
 5. Values to search can be time or levels.
 6. This implementation is for both binary search and linear search.


 Description;

    There are two types of searches are implemented:

    << Binary Search >>
    Array of values ( search_val) is initialized to the low limit value
    of the search. The setup_run routine is called upon to set the hardware
    to run the patgen burst and to collect the fail counters data on a per pin
    basis. the chk_limit routine is called to evaluate whether fail counts are
    extreme. ( either 0% or 100%). Pins/cahnnels that have anything other than 
    two cases are marked bad at the search_val array (fail_val).
    All passing channels are then initialized to the high limit, and the setup_run 
    function routine is called again to set up the hardware to run the patgen burst 
    and to collect the fail counters data per pin. 'chk_limit' is called again to 
    the extreme case on fail counts, skipping previously marked-bad channels, and 
    again bad channels are marked in the search_val array.
    Search then initiates a loop that is a binary search process in which all
    channels not marked bad are exercised to find the 50% point. The loop is 
    terminated when ALL channels are either bad, 50% point found due to failures 
    number equal the rule, OR the disection of test range has yielded a subrange 
    that is smaller than the lsb passed to 'search()'. Upon exit from 'search()'
    the results array contains either a 'fail_val' or the value that generated
    the 50% failure rate.

    << Linear Search >>
    Similar to binary search, low and high limits are checked firstly, and bad
    channels are marked and skipped in the following search.
    All passing channels are then initialized to the low limit, and the search is 
    run linearly.  Each incremental step size is in lsb.  The search for a channel
    is stoped if its fail step over rule.  The loop is terminated when ALL channels 
    are either found, or the search reaches the high limit.  Upon exit from search(), 
    the search_val array contains either a "fail_val" or the search result.

  *********************************************************************************/


#include <stdio.h>
#include "rt_search.h"

#if 0
#include <math.h>

#endif



#define LOW     1
#define HIGH    0


typedef struct {	    /* search markers per channel */
	double low_mark;
	double high_mark;
	double test_point;
	int doneflag;		/* true when search is done for the channel */
} BAND;


/* local entities */

static UINT fail_count[N_CHNL];    /* pointer to array of fails for every channel */
static BAND band[N_CHNL];

static UINT *vplist;
static UINT pins;
static REAL lsb;
static REAL lo_limit;
static REAL hi_limit;
static REAL fail_val;
static UINT rule;
static int low_pass;
static REAL *psearchv;
static void (*psetup_run)(UINT *fail_count);



static void
b_search(void) {

  UINT  i;
  int search_again = FALSE ;
    

  /* initialize the search parameters */
  for ( i = 0; i < pins; i++) {
    band[i].low_mark  = lo_limit;
    band[i].high_mark = hi_limit;
    band[i].test_point= (band[i].low_mark + band[i].high_mark)/2.0;
    band[i].doneflag  = FALSE;
        
    if(psearchv[i] != fail_val){  /* at least one pin needs attention */
      psearchv[i] = band[i].test_point;
	  search_again = TRUE ;
    }
  }

  /* this is the start of the main search loop */
  while(search_again) {

    search_again = FALSE; 

    /* load hardware, run burst, get fail results */
    psetup_run(fail_count);

    for ( i = 0; i < pins; i++) {
      /* if pin is not done and is not bad */
      if ( (band[i].doneflag != TRUE) && (psearchv[i] != fail_val) ) {
        /* search is incomplete for current channel */
        if((fail_count[i] != rule) && 
           (fabs(band[i].high_mark - band[i].low_mark) > lsb)) {
          if( ((fail_count[i] < rule) && low_pass) || 
              ((fail_count[i] > rule) && !low_pass) )
            band[i].low_mark  = band[i].test_point;
          else
            band[i].high_mark = band[i].test_point;
                    
          band[i].test_point = (band[i].low_mark + band[i].high_mark)/2.0;
          psearchv[i] = band[i].test_point;
          search_again = TRUE;
          } 
        else { /* either 50% found or hi-lo < lsb, mark as done */                  
          psearchv[i] = band[i].test_point;
          band[i].doneflag = TRUE;
          } 
        }
      } 
    } /* end while */
} /*end search */


        
static void
l_search(void) {

  UINT  i;
  int search_again = TRUE;
    

  /* initialize the search parameters */
  for ( i = 0; i < pins; i++) {
    band[i].low_mark  = lo_limit;
    band[i].high_mark = hi_limit;
    band[i].test_point= band[i].low_mark;
    band[i].doneflag  = FALSE;
        
    if(psearchv[i] != fail_val)
      psearchv[i] = band[i].test_point;
    }


  /* this is the start of the main search loop */
  while(search_again) {
    search_again = FALSE; 

    /* load hardware, run burst, get fail results */
    psetup_run(fail_count);

    for ( i = 0; i < pins; i++) {
      /*  if pin is not done and is not bad */
      if ( (band[i].doneflag != TRUE) && (psearchv[i] != fail_val) ) {
        /* search is incomplete for current channel */
        if( ((fail_count[i] < rule) && low_pass) || 
            ((fail_count[i] > rule) && !low_pass) ) {

          if ( 
          	lsb > 0 
          	? band[i].test_point >=  band[i].high_mark
          	: band[i].test_point <= band[i].high_mark
          	)
			 { /* We never found a pulse */
			 	psearchv[i] = fail_val;
				band[i].doneflag = TRUE;
			}
		  else
			  {
	          band[i].test_point += lsb;
	          psearchv[i] = band[i].test_point;
	          search_again = TRUE;
			}
          } 
        else { /* over the guard band */
          band[i].doneflag = TRUE;
          psearchv[i] = band[i].test_point;
          } 
        } 
      } 
    } /* end while */   
} /*end search */

static void p_search(void)
{
	UINT j;
	REAL value = lo_limit;
	BOOL search_again, too_far;
	
	typedef enum { Before, Middle, After, Failed } state;

	for (j=0; j < pins; ++j)
	{
		BOOL bad = (psearchv[j] == fail_val);

		band[j].doneflag = bad ? Failed : Before;
		if (!bad)
			psearchv[j] = value;
	}
	do
	{
		psetup_run(fail_count);

		for (j=0; j < pins; ++j)
		{
			BOOL inside = fail_count[j] < rule;
			
			if (low_pass) 
				inside = !inside;
			switch (band[j].doneflag)
			{
				case Before: 
					if (inside)	/* First Edge */
					{
						band[j].low_mark = band[j].high_mark = value;
						band[j].doneflag = Middle;
					}
					break;
				case Middle:
					if (inside)
						band[j].high_mark = value;
					else /* Second Edge */
						band[j].doneflag = After;
					break;
				default: break;
			}
		}
		value += lsb;
		search_again = FALSE;
		if (lsb > 0)
			too_far = value > hi_limit;
		else
			too_far = value < hi_limit;
		for (j = 0; j < pins; ++j)
			switch (band[j].doneflag)
			{
				case Before:
				case Middle:
					search_again = !too_far;
					psearchv[j] = too_far ? fail_val : value;
					break;
				case After:
					psearchv[j] = (band[j].low_mark + band[j].high_mark)/2;
					break;
				case Failed:
					psearchv[j] = fail_val;
					break;
				default: ASSERT (FALSE); break;
			}
	}
	while (search_again);
}

static void
chk_limit(int low) {

  UINT i;

  /********************************/
  /*        Check Low Limit         */
  /********************************/
  if(low) { 
    switch (low_pass) {
    case TRUE: /**** low limit and low pass -> should all PASS *****/
      for ( i = 0; i < pins; i++)
        if (fail_count[i])  psearchv[i] = fail_val;                 
      break;
    case FALSE: /**** lo limit and !low pass -> should all fail ****/
      for ( i = 0; i < pins; i++)
        if ( fail_count[i] != 2*rule) psearchv[i] = fail_val;
      break;
      }
    } 
  /********************************/
  /*        Check High Limit        */
  /********************************/
  else {    
    switch (low_pass) {
    case TRUE: /**** High limit and low pass -> should all fail *****/
      for ( i = 0; i < pins; i++) 
        if ( fail_count[i] != 2*rule) psearchv[i] = fail_val;
      break;
    case FALSE: /**** High limit and !low pass -> should all pass *****/
      for ( i = 0; i < pins; i++)
        if (fail_count[i]) psearchv[i] = fail_val;                  
      break;
      }
    } 
} 


STATUS
rt_search(SEARCH *search) 
{
  UINT i, early_exit = TRUE  ;

  ASSERT(search);

  /******************************/
  /*    Initialize globals.     */
  /******************************/

  vplist = search->vplist;
  pins = vplist[0];
  fail_val = search->fail_val;
  lsb = search->lsb;
  rule = search->rule;
  lo_limit = search->lo_limit;
  hi_limit = search->hi_limit;
  low_pass = search->low_pass;
  psearchv = search->search_val;
  psetup_run = search->setup_run;


  /* Initialize all pins for the low mark and check for extreme  */
  for ( i = 0; i < pins; i++)
    psearchv[i] = lo_limit;

  /* load hardware, run burst, get fail results */
  psetup_run(fail_count);

  /* check low limit thru all channels in the pik */
  chk_limit(LOW);

        
  /* Initialize all pins for the high mark and check */
  for ( i = 0; i < pins; i++) {
	  if (psearchv[i] != fail_val){
		psearchv[i] = hi_limit;
		early_exit = FALSE ;
	  }
  }

  if ( early_exit ==  TRUE ) return OK ;
  
  /* load hardware, run burst, get fail results */
  psetup_run(fail_count);

  /* check high limit thru all channels in the pik */
  if (search->search_type == RT_PULSE)
    chk_limit(LOW);	/* hagh limit values the same as for low limit */
  else
    chk_limit(HIGH);


  /**************************************************************************/
  /* At this point, channels that did not meet the low limit and high limit */
  /* criteria are marked as bad and will not be searched                    */
  /**************************************************************************/

  switch (search->search_type)
	{
  	case RT_BINARY:
    	b_search(); break;
  case RT_PULSE:
	  p_search(); break;
	case RT_LINEAR:
    	l_search(); break;
	default:
	    printf("RT_ERROR>  rt_search: search_type invalid");
	    return ERROR;
	}

  return OK;
}

