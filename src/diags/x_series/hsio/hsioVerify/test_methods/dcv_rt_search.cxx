#if 0
$Header$

/******************************************************************
 *  Module:     rt_search.c
 *  Author:     Zeev Raz/Ying Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the run time library of generic
 *              serach routine
 ******************************************************************/
//
// Oct 15, 2009 Kurt R. Bunce
// Brought it into Envision and converted it to a C++ class.
// The c version had complications.  The results buffer was always a global
// so the call back could find it.  Now that the function pointer has been 
// replaced with a virtual method, the callback has access to members of the 
// structure.  
// 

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


#include "dcv_rt_search.hxx"
#include "TestExecApi.h"			// For ASSERT
#include "evIterator.hxx"			// pg iterator

#define REAL tr_float_t


#define LOW     1
#define HIGH    0

#define N_CHNL 1024

UINT dcv_rt_search::fail_count[N_CHNL];    /* pointer to array of fails for every channel */
dcv_rt_search::BAND dcv_rt_search::band[N_CHNL];

/* local entities */
#ifdef OLD_STUFF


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

#endif // OLD_STUFF

void dcv_rt_search::b_search(void) 
{

  UINT  i;
  int search_again = FALSE ;
    

  /* initialize the search parameters */
  for ( i = 0; i < pins; i++) {
    band[i].low_mark  = lo_limit;
    band[i].high_mark = hi_limit;
    band[i].test_point= (band[i].low_mark + band[i].high_mark)/2.0;
    band[i].doneflag  = FALSE;
        
    if(m_result[i] != fail_val){  /* at least one pin needs attention */
      m_result[i] = band[i].test_point;
	  search_again = TRUE ;
    }
  }

  /* this is the start of the main search loop */
  while(search_again) {

    search_again = FALSE; 

    /* load hardware, run burst, get fail results */
    call_back(fail_count);

    for ( i = 0; i < pins; i++) {
      /* if pin is not done and is not bad */
      if ( (band[i].doneflag != TRUE) && (m_result[i] != fail_val) ) {
        /* search is incomplete for current channel */
        if((fail_count[i] != rule) && 
           (fabs(band[i].high_mark - band[i].low_mark) > lsb)) {
          if( ((fail_count[i] < rule) && low_pass) || 
              ((fail_count[i] > rule) && !low_pass) )
            band[i].low_mark  = band[i].test_point;
          else
            band[i].high_mark = band[i].test_point;
                    
          band[i].test_point = (band[i].low_mark + band[i].high_mark)/2.0;
          m_result[i] = band[i].test_point;
          search_again = TRUE;
          } 
        else { /* either 50% found or hi-lo < lsb, mark as done */                  
          m_result[i] = band[i].test_point;
          band[i].doneflag = TRUE;
          } 
        }
      } 
    } /* end while */
} /*end search */


        
void dcv_rt_search::l_search(void) 
{

  UINT  i;
  int search_again = TRUE;
    

  /* initialize the search parameters */
  for ( i = 0; i < pins; i++) {
    band[i].low_mark  = lo_limit;
    band[i].high_mark = hi_limit;
    band[i].test_point= band[i].low_mark;
    band[i].doneflag  = FALSE;
        
    if(m_result[i] != fail_val)
      m_result[i] = band[i].test_point;
    }


  /* this is the start of the main search loop */
  while(search_again) {
    search_again = FALSE; 

    /* load hardware, run burst, get fail results */
    call_back(fail_count);

    for ( i = 0; i < pins; i++) {
      /*  if pin is not done and is not bad */
      if ( (band[i].doneflag != TRUE) && (m_result[i] != fail_val) ) {
        /* search is incomplete for current channel */
        if( ((fail_count[i] < rule) && low_pass) || 
            ((fail_count[i] > rule) && !low_pass) ) {

          if ( 
          	lsb > 0 
          	? band[i].test_point >=  band[i].high_mark
          	: band[i].test_point <= band[i].high_mark
          	)
			 { /* We never found a pulse */
			 	m_result[i] = fail_val;
				band[i].doneflag = TRUE;
			}
		  else
			  {
	          band[i].test_point += lsb;
	          m_result[i] = band[i].test_point;
	          search_again = TRUE;
			}
          } 
        else { /* over the guard band */
          band[i].doneflag = TRUE;
          m_result[i] = band[i].test_point;
          } 
        } 
      } 
    } /* end while */   
} /*end search */
/*--------------------------------------------------------------**
** searches for a pulse and sets the search value to the middle **
**--------------------------------------------------------------*/
void dcv_rt_search::p_search(void)
{
	UINT j;
	REAL value = lo_limit;
	BOOL search_again, too_far;
	
	typedef enum { Before, Middle, After, Failed } state;

	for (j=0; j < pins; ++j)
	{
		BOOL bad = (m_result[j] == fail_val);

		band[j].doneflag = bad ? Failed : Before;
		if (!bad)
			m_result[j] = value;
	}
	do
	{
		call_back(fail_count);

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
					m_result[j] = too_far ? fail_val : value;
					break;
				case After:
					m_result[j] = (band[j].low_mark + band[j].high_mark)/2;
					break;
				case Failed:
					m_result[j] = fail_val;
					break;
				default: ASSERT (FALSE); break;
			}
	}
	while (search_again);
}

void dcv_rt_search::chk_limit(int low) 
{

  UINT i;

  /********************************/
  /*        Check Low Limit         */
  /********************************/
  if(low) { 
    switch (low_pass) {
    case TRUE: /**** low limit and low pass -> should all PASS *****/
      for ( i = 0; i < pins; i++)
        if (fail_count[i])  m_result[i] = fail_val;                 
      break;
    case FALSE: /**** lo limit and !low pass -> should all fail ****/
      for ( i = 0; i < pins; i++)
        if ( fail_count[i] != m_max_fail) m_result[i] = fail_val;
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
        if ( fail_count[i] != m_max_fail) m_result[i] = fail_val;
      break;
    case FALSE: /**** High limit and !low pass -> should all pass *****/
      for ( i = 0; i < pins; i++)
        if (fail_count[i]) m_result[i] = fail_val;                  
      break;
      }
    } 
} 

// STATUS
// rt_search(SEARCH *search)
void dcv_rt_search::Run (tr_float_t *result)
{
  UINT i, early_exit = TRUE  ;

  ASSERT(search);

  /******************************/
  /*    Initialize globals.     */
  /******************************/
#ifdef OLD_STUFF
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
#endif // OLD_STUFF

  if (result) 
      m_result = result;
  // The pin group and buffer pointer must be set somewhere, 
  // either in the constructor or the 
  // other overload of run.
  ASSERT (m_result);
  ASSERT (pins);
      

  /* Initialize all pins for the low mark and check for extreme  */
  for ( i = 0; i < pins; i++)
    m_result[i] = lo_limit;

  /* load hardware, run burst, get fail results */
  call_back(fail_count);

  /* check low limit thru all channels in the pik */
  chk_limit(LOW);

        
  /* Initialize all pins for the high mark and check */
  for ( i = 0; i < pins; i++) {
	  if (m_result[i] != fail_val){
		m_result[i] = hi_limit;
		early_exit = FALSE ;
	  }
  }

  if ( early_exit ==  TRUE ) return ;
  
  /* load hardware, run burst, get fail results */
  call_back(fail_count);

  /* check high limit thru all channels in the pik */
  if (search_type == PULSE_MIDDLE)
    chk_limit(LOW);	/* hagh limit values the same as for low limit */
  else
    chk_limit(HIGH);


  /**************************************************************************/
  /* At this point, channels that did not meet the low limit and high limit */
  /* criteria are marked as bad and will not be searched                    */
  /**************************************************************************/

  switch (search_type)
	{
  	case BINARY:
    	b_search(); break;
	case PULSE_MIDDLE:
		p_search(); break;
	case LINEAR:
    	l_search(); break;
	}
}

// STATUS
// rt_search_init_struct(SEARCH* src_pack)
void dcv_rt_search::init 
    (search_kind kind, tr_float_t step, UINT hi_fail, tr_float_t *result)
{
	low_pass = false ;
    switch (kind) 
    {
        // The missing breaks are deliberate
    case low_pass_linear:    low_pass = true;  
    case high_pass_linear:   search_type = LINEAR; 
        break;               
    case low_pass_binary:    low_pass = true;  
    case high_pass_binary:   search_type = BINARY; 
        break;               
    case low_outside_pulse:  low_pass = true;  
    case high_outside_pulse: search_type = PULSE_MIDDLE; 
        break; 
    }
	lsb = step ;
	rule = hi_fail /2;
    m_max_fail = hi_fail;
	m_result = result ;
}
dcv_rt_search::dcv_rt_search 
    (search_kind kind, tr_float_t step, UINT hi_fail, 
     tr_float_t low_lim, tr_float_t hi_lim, 
     EV_Pgid pg, tr_float_t *result)
{
    init (kind, step, hi_fail, result);
    pins = pg.NumPins(); m_pg = pg;
    set_limits (low_lim,hi_lim);
}
dcv_rt_search::dcv_rt_search 
    (search_kind kind, tr_float_t step, UINT hi_fail, 
     tr_float_t low_lim, tr_float_t hi_lim, 
     tr_float_t *result)
{
    init (kind, step, hi_fail, result);
    pins = 0;
    set_limits (low_lim,hi_lim);
}
void dcv_rt_search::set_limits (tr_float_t low_lim, tr_float_t hi_lim)
{
    set_limits (low_lim,hi_lim, 101*low_lim - 100*hi_lim);
}
void dcv_rt_search::set_limits 
    (tr_float_t low_lim, tr_float_t hi_lim, tr_float_t fail)
{
	lo_limit = low_lim;
	hi_limit = hi_lim ;
	fail_val = fail   ;
}
void  dcv_rt_search::Run (EV_Pgid pg, tr_float_t *result)
{
    pins = pg.NumPins(); 
    m_pg = pg;
    Run (result);
}
UINT dcv_rt_search::pin_call_back (EV_Pgid pin, tr_float_t result)
{
    // Thou shalt override at least one of the call backs.
    ASSERT (0);
    return(0);  //dummy to satify the compiler.
}
void dcv_rt_search::call_back(UINT* fail_count)
{
    evPinIterator pinInfo(m_pg);
    EV_Pgid pin;
    tr_float_t *rslt = m_result;

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
    {
        if (*rslt != fail_val)
            *fail_count = pin_call_back(pin, *rslt);
        ++fail_count;
        ++rslt;
    }
}
