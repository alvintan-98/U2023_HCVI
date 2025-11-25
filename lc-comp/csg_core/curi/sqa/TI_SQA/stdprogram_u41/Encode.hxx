 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : Encode.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 07/25/11 16:45:05
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.Encode.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  Encode.hxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     07/09/07    First release of Encode routines     ***/
/***  dvo   1.2     07/09/07    Increase string length to 4096 to    ***/
/***                            handle MAX_PATH of 1024              ***/
/***  dvo   1.3     07/09/07    Make args in encode and decode const ***/
/***  dvo   1.4     07/09/07    Move SUMROUTINE and SUMFILE to Encode***/
/***  dvo   1.5     07/11/07    Change NULL to '\0' in char compare  ***/
/***                            for Linux compiler warning           ***/
/***  dvo   1.6     06/25/11    Eliminate unused variables           ***/
/***                                                                 ***/
/***********************************************************************/



#include "stdio.h"
#include <sys/types.h>
#include <time.h>
#include <strings.h>
#include <stdlib.h>
const int MAXSTRING = 4096;
const char*     SUMROUTINE                              = "cksum";
const char*     SUMFILE                                 = "/tmp/.cksums";

inline int recovercalc(char inchar, int offset)
{
  return( ((int) (inchar) - ((inchar >= 'a') ? (((int) 'a')-10) : (int) '0') + (16-offset)) % 16);
}
inline char* encodecalc(char inchar, int offset)
{
  static char rtnstr[10];
  int highnibble= ((((int) inchar) / 16) + offset) % 16;
  int lownibble = ((((int) inchar) % 16) + offset) % 16;
  sprintf(rtnstr, "%x%x", highnibble, lownibble);  
  return rtnstr;
}
inline int offsetcalc()
{
  srandom(time(0));
  long offsetseed = random();
  int offset = offsetseed%16;
  return offset;
}

inline char* encode (const char* instr)
{
  static char encodestr[MAXSTRING];
  int offset = offsetcalc();
  sprintf(encodestr, "%x", offset);  

  const char* currpos = instr;
  while (*currpos != '\0')
  {
    sprintf(encodestr, "%s%s", encodestr, encodecalc(*currpos, offset));
    currpos++;
  }
  return (encodestr);
}

inline char* decode(const char* instr)
{
  static char recoverstr[MAXSTRING];
  int recovernibble;
  int recoverbyte;
  int offset;
  char recoverchar;
  const char* currpos;

  currpos = instr;
  strcpy(recoverstr, "");
  offset = recovercalc(*currpos, 0);
  currpos++;
  while (strlen(currpos) >= 2)
  {
    recovernibble = recovercalc(*currpos, offset);
    recoverbyte = recovernibble*16;
    currpos++;
    recovernibble = recovercalc(*currpos, offset);
    recoverbyte = recoverbyte + recovernibble;

    recoverchar = recoverbyte;
    sprintf(recoverstr, "%s%c", recoverstr, recoverchar);
    currpos++;
  }
  return (recoverstr);
}


