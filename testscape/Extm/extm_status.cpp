/*******************************************************************************
 *             Copyright 2002, StepTech Inc., Hopkinton, MA
 */

static const char sccsidname   [] = "%Z%Wrapper Default Status Display - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%\n%Z% ";

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "MSVSDefs.h"
#include "sti.h"

#include "extm_wrappers.h"
#include "extm_common.h"

#define DEBUG_CODE( c ) c

static EXTM_BUFF * ovi_data_buff = NULL ;

char status_file_name[] ={"/user_data/ovi_status.html"};
//OVI_STATUS ovi_status[OVI_MAX_CHANS]; /*local status no more*/
char ovi_sts[100000];

void extm_init_status(void)
{
  //  extm_gen_status();
}

int extm_get_status_args(void)
{
    int ab_indx;
    BOOL done=0;
    unsigned short temp;

    for(ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2)
    {
        temp=getWdFrmAP();
        if(!(temp&0xff00) || !(temp&0xff))
	    done=1;
    }

    return(EXTM_PASS);
}


int extm_gen_status(void)
{
  static char page[] = "<caption><font strong color=blue size=+2>Status Page</font></caption>\n<center>This instrument does not support status page.</center>\n";

  add_data_buffer (page, sizeof(page), false);
  return(0);
}
