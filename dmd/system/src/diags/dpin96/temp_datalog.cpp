#include <iostream>
#include <stdarg.h>
#include <string.h>
#include <assert.h>
#include "temp_datalog.h"
#include "cd_pg.h"

#include "dcTaskBase.h"

CTaskBase* g_ptrCurrTaskBase = NULL;


static REAL pptest48_lolim, pptest48_hilim;
static char pptest48_unit[10];

using namespace std;


/*  ----------------------------------------------------------------------
 *
 *  Name:       dlg_hdr(int, const char*)
 *  Returns:    0 no error, 1 error
 *  Synopsis:   This function writes a header to the datalog.
 *              which_hdr specifies which header style to use.  Currently 
 *              there are HDR1, HDR2 and HDR3 three styles to choose from.  
 *              txt is the ASCII text header, which should not exceed 79 
 *              characters.
 */
int
dlg_hdr(UINT txt_flags, const char *fmt,...) 
{ 
	int rtn;
	char txt[500];
	va_list vaList;

/* lisa
	// Extract the message level
	UINT msglvl = (txt_flags>>4)&0xF;

	// Ignore messages beyond the message level threshold
	if (msglvl > cd_debug_flags.msglvl_threshold)
		return 1;
*/

	// Format the message into a big buffer. There's no way to limit
	// the output of vsprintf so use a big one to ensure it won't
	// overrun.
	va_start(vaList, fmt);
	rtn = vsprintf(txt, fmt, vaList);
	va_end(vaList);

	// If the message is too big for the datalog buffer truncate it.
	if (rtn > 70)
		strcpy(txt+70,"...");

        cout << txt << endl;
        // f_out << txt << endl;
         
        return 0;
}


/*  ------------------------------------------------------------------------
 *
 *  Name:       dlg_btest()
 *  Returns:    0 pass, 1 fail
 *  Synopsis:   This function datalogs the regular (non-parallel) bit test.
 *
 *              addr is the register address (or memory location when doing
 *              memory test); act and exp are the actual result and expect 
 *              result respectively.
 */

int 
dlg_btest(UINT addr, UINT act, UINT exp) 
{
  static BOOL only_once = FALSE;
  int fail_count = 0;
  char pass_fail[10];
  static BOOL show_pass = TRUE;
  stringstream sout;

  if (!only_once) 
  {
        if (getenv("NOPASS") != NULL) 
        {
              only_once = TRUE;
              show_pass = FALSE;
        }
  }

  if ((show_pass) || (act != exp)) {  // Lisa: 9/21/2004 no "PASS"

        if (act == exp) 
                strcpy(pass_fail, "PASS");
        else 
        {
                strcpy(pass_fail, "**FAIL**");
                fail_count++;
        } 

        if(g_ptrCurrTaskBase) {
            sout << getSlotSlice() << "  ";
            sout << hex;
            sout << addr << "  " << act << "  " << exp << "  " << pass_fail << endl;
            sout << dec;
            g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
        }
        else {
            cout << getSlotSlice() << "  ";
            cout << hex;
            cout << addr << "  " << act << "  " << exp << "  " << pass_fail << endl;
            cout << dec;

           // f_out << getSlotSlice() << "  ";
           // f_out << hex;
           // f_out << addr << "  " << act << "  " << exp << "  " << pass_fail << endl;
           // f_out << dec;
        }

  }  // Lisa 9/21/2004

#if 0  // Lisa: 9/21/2004 
  if (!only_once) 
  {
        if (getenv("PAUSE") != NULL) 
        {
              only_once = TRUE;
              // Trigger the scope. 
              pRT->w_K2write(IC0, R_IC_SCOP_TP1, 0x0);
              exit(1);
        }
  }
#endif  //Lisa: 9/21/2004
           
  return fail_count; 
}


/*  ------------------------------------------------------------------------------------------
 *
 *  Name:       dlg_pbtest48()
 *  Returns:    fail counts
 *  Synopsis:   This function datalogs the parallel channel test. The "48" in
 *              the function name has a historical reason but this function is
 *              not limited to display channel test result for 48 channels
 *              only.
 *
 *              addr is the register address (or memory location when doing
 *              memory test); vplist is a flex array which provides channel
 *              information; actlist provides the actual measured result;
 *              exp is the expect result.
 *              
 *  Display the result in the following table format:
 *
 *  exp_result
 *  chan_0_result  chan_1_result  chan_2_result  chan_3_result  chan_4_result  chan_5_result
 *  chan_6_result  chan_7_result  chan_8_result  chan_9_result  chan_10_result chan_11_result
 *  ...            ...            ...            ...            ...            ...
 *  chan_90_result chan_91_result chan_92_result chan_93_result chan_94_result chan_95_result
 *
 *  For the channels that do not appear in vplist, leave a "-" in the corresponding table cell.
 */

#define  VALUE_PER_LINE  8 

int 
dlg_pbtest48(UINT addr, UINT *vplist, UINT *actlist, UINT exp) 
{ 
  unsigned int i, j, tot, fail_count, tot_num_row, omni0_max_row_num;
  char actlist_per_line[VALUE_PER_LINE][10];
  char s_exp[10];
  
  fail_count = 0;
  /* tot stands for the total number of channels that have matched the 
     ones appearing in vplist. */
  tot = 0;

  stringstream sout;

  if(g_ptrCurrTaskBase)
  {
       sout << "lolim = " << pptest48_lolim << " " << pptest48_unit << endl;

       sout << "hilim = " << pptest48_hilim << " " << pptest48_unit << endl;
       g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
  }
  else
  {
      cout << hex;
      // f_out << hex;
      sprintf(s_exp, "%#X", exp);//32_to_64_porting
      cout << s_exp << endl;
      // f_out << s_exp << endl;
  }

  /* omni0_max_row_num stands for the maximum number of rows for values of OMNI0. */
  omni0_max_row_num = N_OMNI_CHNL/VALUE_PER_LINE;
  tot_num_row = (1 < n_board_chnl/VALUE_PER_LINE)? (n_board_chnl/VALUE_PER_LINE) : 1;

  for (i=0; i<tot_num_row; i++) {

     for (j=0; j<VALUE_PER_LINE; j++) {

        strcpy(actlist_per_line[j], " - ");
        if ((tot<vplist[0]) && (vplist[tot+1]==(i*VALUE_PER_LINE+j))) {
           if (actlist[tot] != exp) {
              sprintf(actlist_per_line[j], "%#X(FAIL)", actlist[tot]);//32_to_64_porting
              fail_count++;
           } else 
              sprintf(actlist_per_line[j], "%#X(PASS)", actlist[tot]);//32_to_64_porting
           tot++;
        }

        if (j==0) {
            if(g_ptrCurrTaskBase)
            {
                if (i<omni0_max_row_num) {
                        sout << getSlotStr() << "s0" << " ";
                } else {
                        sout << getSlotStr() << "s1" << " ";
                }
                g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
            }
            else
            {
                if (i<omni0_max_row_num) {
                        cout << getSlotStr() << "s0" << " ";
                       // f_out << getSlotStr() << "s0" << " ";
                } else {
                        cout << getSlotStr() << "s1" << " ";
                       // f_out << getSlotStr() << "s1" << " ";
                }
            }
        }

        if(g_ptrCurrTaskBase)
        {
           sout << actlist_per_line[j] << " ";
           g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
        }
        else
        {
            cout << actlist_per_line[j] << " ";
            // f_out << actlist_per_line[j] << " ";
        }
     }

    if(g_ptrCurrTaskBase)
    {
        sout << endl;
        g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
    }
    else
    {
        cout << endl;
        // f_out << endl;
    }

   }

    if(g_ptrCurrTaskBase)
    {
        sout << endl;
        g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
    }
    else
    {
        cout << endl;
        // f_out << endl;

        cout << dec;
        // f_out << dec;
    }

  return fail_count;
}
unsigned int TestCount;


/******************************************************************************\
*
*	FUNCTION:	TPESetTestCount
*
*	PURPOSE:	set test count in TPE environment to count
*
*	INPUTS:		count
*					new value of test count
*
*	RETURNS:	none
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/
void TPESetTestCount(unsigned int count)
{
	TestCount = count;
}	/* end TPESetTestCount */



/******************************************************************************\
*
*	FUNCTION:   TPEIncTestCount
*
*	PURPOSE:    increment test count in TPE environment by inc
*		    check if debug break applies at this test
*
*	INPUTS:	    inc - value to add to test count
*
*	RETURNS:    none
*
*	REMARKS:    inc TPE environment variable testNumber
*		    this call does not necessarily mean a test has completed
*		    see TPETestDone
*
*	EXAMPLE:	
*
\******************************************************************************/
void TPEIncTestCount(unsigned int inc)
{
	TestCount += inc;
}	/* end TPEIncTestCount */

int rt_printf(const char* fmt, ...)
{
  int rtn;
  char _rt_error_str[256];
  va_list vaList;
  stringstream  sout;

  va_start(vaList, fmt);

  rtn = vsprintf(_rt_error_str, fmt, vaList);

  va_end(vaList);

  if (rtn != 0)
  {
    if(g_ptrCurrTaskBase)
    {
      sout << getSlotStr() << endl;
      sout << _rt_error_str << endl;
      g_ptrCurrTaskBase->LogMessage(sout, keDCLOG_ALL );
    }
    else 
    {
      cout << getSlotStr() << endl;
      cout << _rt_error_str << endl;

      // f_out << getSlotStr() << endl;
      // f_out << _rt_error_str << endl;
    }
  }

  return rtn;
}

BOOL dlg_SetSliceOffset(int slice)
{
  return TRUE;
}

static unsigned int s_slot;
static unsigned int s_slice;

void setSlot(int slot)
{
   s_slot   = slot;
}

void setSlice(int slice)
{
   s_slice   = slice;
}

unsigned int getSlot()
{
   return(s_slot);
}

unsigned int getSlice()
{
   return(s_slice);
}

char *getSlotStr()
{
   static char buf[32];
   sprintf(buf, "S%d", getSlot());

   return(buf);
}

char *getSlotSlice()
{
   static char buf[32];
   sprintf(buf, "S%ds%d", getSlot(), getSlice());

   return(buf);
}

int get_pptest48_val_per_line()
{
    return VALUE_PER_LINE;
}



