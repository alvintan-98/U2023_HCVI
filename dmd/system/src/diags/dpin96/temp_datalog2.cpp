// temp_datalog2.cpp
// This version of datalog utilities is for use with
// SPE controller rev 2.

#define SPE_CONTROLLER_REV2

#include <iostream>
#include <stdarg.h>
#include <string.h>
#include <sstream>
#include <assert.h>
#include "cd_pg.h"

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
	//int rtn;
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
	/*rtn =*/ vsprintf(txt, fmt, vaList);
	va_end(vaList);

#if 0
	// If the message is too big for the datalog buffer truncate it.
	if (rtn > 70)
		strcpy(txt+70,"...");
#endif

        getDCInterface()->LogMessage(txt, keDCLOG_ALL, keLF_AddNewLine);
        //cout << txt << endl;
        //f_out << txt << endl;
         
        return 0;
}

/*-------------------------------------------------------------------------------
 *
 *  Name:       dlg_ptest_init()
 *  Returns:    0 no error, 1 error
 *  Synopsis:   This function initializes the  parametric test parameters.  
 *              lolim/hilim specifies the test limit intend to use; lsb is 
 *              conversion factor for the REAL test result; unit is the 
 *              unit. prec is the datalog precision to use for display. currently
 *              there are 3 precisons to use: 1E-1, 1E-2, and 1E-3. there are 
 *              #defines for them.  This function need to be called before the 
 *              datalog call.  The parameters passed are cached and thus this 
 *              function need not to be called again if those parameters 
 *              are up-to-date.
 *
 *              The flag PTST_FORCEDLG can be used to make a pass result
 *              datalog when in Datalog Fails Only mode. It has no
 *              effect if datalogging is disabled. Once set, the mode
 *              remains in effect until the next dlg_ptest_init() call.
 */


int
dlg_ptest_init(REAL lolim, REAL hilim, int fmt) 
{
    REAL /*hi, lo,*/ saveMult(0.0);
    stringstream  sout;

#ifdef inhouse
    
    	REAL range;
    
    	range = hilim-lolim;
    
    	hilim = hilim - ( range / MARGIN );
    	lolim = lolim + ( range / MARGIN );
    
    
#endif
    
        // save hi, lo, fmt for statistics initialization
    	//hi=hilim;
    	//lo=lolim;
    
      /* ptest datalog unit */
      switch(fmt & 0x0f) {
      case PTST_UNIT_V:
        saveMult = 1.0; 
        sprintf(pptest48_unit, "V");
        break;
      case PTST_UNIT_mV:
        saveMult = 1.0e+3; 
        sprintf(pptest48_unit, "mV");
        break;
      case PTST_UNIT_mA:
        saveMult = 1.0e+3; 
        sprintf(pptest48_unit, "mA");
        break;
      case PTST_UNIT_uA:
        saveMult = 1.0e+6; 
        sprintf(pptest48_unit, "uA");
        break;
      case PTST_UNIT_nA:
        saveMult = 1.0e+9; 
        sprintf(pptest48_unit, "nA");
        break;
      case PTST_UNIT_us:
        saveMult = 1.0e+6; 
        sprintf(pptest48_unit, "us");
        break;
      case PTST_UNIT_ns:
        saveMult = 1.0e+9; 
        sprintf(pptest48_unit, "ns");
        break;
      case PTST_UNIT_ps:
        saveMult = 1.0e+12;
        sprintf(pptest48_unit, "ps");
        break;
      case PTST_UNIT_Oh:
        saveMult = 1.0; 
        sprintf(pptest48_unit, "Oh");
        break;
      case PTST_UNIT_pF:
        saveMult = 1.0e+12; 
        sprintf(pptest48_unit, "pF");
        break;
      case PTST_UNIT_MHz:
        saveMult = 1.0e-6;
        sprintf(pptest48_unit, "MHz");
        break;
      case PTST_UNIT_KHz:
        saveMult = 1.0e-3;
        sprintf(pptest48_unit, "KHz");
        break;    
      case PTST_UNIT_NULL:
        saveMult = 1.0;
        sprintf(pptest48_unit, "   ");
        break;
        }
    
      /* ptest datalog limit */
      pptest48_lolim = lolim * saveMult;
      pptest48_hilim = hilim * saveMult;
    
      return 0;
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


static unsigned int s_slot;
static unsigned int s_slice;
static CTaskBase   *s_DCInterface;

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
char *getSlotStr()
{
   static char buf[32];
   sprintf(buf, "S%d", getSlot());

   return(buf);
}
void setDCInterface(CTaskBase *DCInterface)
{
   s_DCInterface = DCInterface;
}

CTaskBase *getDCInterface()
{
   return(s_DCInterface);
}


