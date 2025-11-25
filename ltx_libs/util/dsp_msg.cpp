/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  dsp_msg.c     --    Implementation of the DSP_MSG class.
 *                      
 */

#include "include/dsp_msg.h"

/* Default constructor - (all inputs default to 0) */
DSP_MSG::DSP_MSG (LWORD status_i, OLD_BOOL eoc_i, WORD head_i,
                  WORD source_i, WORD dest_i, WORD cmd_i,
                  WORD len_i, BYTE *buff) :
  DSP_HDR(status_i, eoc_i, head_i, source_i, dest_i, cmd_i, len_i)        
{
  memset(data, 0, sizeof(data)); /* always initialize to be 0 */
  if (buff && len_i > 0 && len_i <= MAX_MBUF)
    {
      memcpy(data, buff, len_i);
    }
}


/* Overloaded assignment operator */
DSP_MSG& DSP_MSG::operator=(const DSP_MSG &right)
{
  if (this != &right)
    {
      status = right.status;
      eoc    = right.eoc;
      head   = right.head;
      source = right.source;
      dest   = right.dest;
      cmd    = right.cmd;
      len    = right.len;
      memcpy(data, right.data, right.len);
    }
  return *this;
}
    
/* Overloaded assignment operator */
DSP_MSG& DSP_MSG::operator=(const DSP_HDR &right)
{
  if (this != &right)
    {
      status = right.status;
      eoc    = right.eoc;
      head   = right.head;
      source = right.source;
      dest   = right.dest;
      cmd    = right.cmd;
      len    = right.len;
    }
  return *this;
}
