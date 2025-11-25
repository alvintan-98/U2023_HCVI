/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HardwareParse.cxx

    Created:  Mark Deome,  Date 9/12/90

    Purpose: Parsing of HardwareTool command lines

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        No.  Date    Who      Description
        --- -------- -------- ------------------------------------------------
        1   08/13/97 Niro     Modified logic of handling +/- token
                              in function "evH_parse_command".
                              Earlier "+/-" used to append next token with the
                              previous one. With modification, "+/-" will go
                              as separate token.
                              Note : "+/-" within braces "()" will behave same.
                                     This will allow specifying of -ve/+ve values
                                     for the parameters, which setting them.
                              Ref. : SPR Nr : LTXtr10962.

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "HWT_Primitives.hxx"
#include "memory.h"

void evH_dump_params(int amount)
{
  for (int ii = 0; ii < amount; ii++)
    fprintf(evH_file, " %d - %s\n",  ii, EV_NS(evH_db_com.tokens[ii]));
}

int evH_parse_command(const char *cl)
{
  int lix = 0;
  int strix = 0;
  int ii = 0;
  //int st_mark = 0;
  int size = strlen(cl);
  int spaces_off = 0;
  int ignore_space = 0;
  /* int resv_strix = 0; */

  TR_DEBUG1(PCBB, BIT_8, FALSE, "Parsing - %s", cl);

  for (int zz = 0; zz < EVh_MAX_DEBUG_TOKENS; zz++)
    evH_db_com.tokens[zz][0] = '\0';

  while (cl[lix] == EVh_SPACE) lix++;           /* remove any preceeding spaces */
  //st_mark = lix;                                /* mark beginning of token */
  
  while (1) {
    if (ii >= EVh_MAX_DEBUG_TOKENS)
      return(0);
    if (strix >= EVh_MAX_TOKEN_LENGTH)
      return(0);
    switch(cl[lix]) {
      case EVh_ENDCH:
      case EVh_LINEF:
        if (strix > 0) {
          evH_db_com.tokens[ii][strix] = EVh_ENDCH;     /* terminate string */
          ii++;                                         /* bump comm index */
        }
        if (TR_DEBUG(PCBB,BIT_8,0))
          evH_dump_params(ii);
        return(ii);
      case EVh_SPACE:
        if ((!spaces_off) && (!ignore_space)) {
          if (strix > 0) {
            evH_db_com.tokens[ii][strix] = EVh_ENDCH;   /* terminate string */
            ii++;                                       /* bump comm index */
            /* resv_strix = strix; */
          }
          strix = 0;
        }
        break;
      case '+' :
      case '-' :
        /* if (resv_strix) { */
          /* ii--; */
          /* strix = resv_strix; */
          /* resv_strix = 0; */
        /* } */
        evH_db_com.tokens[ii][strix++] = cl[lix];
        ignore_space = 1;
        break;
      case EVh_BEGPAR:
        if (!spaces_off) {
          if (strix > 0) {
            evH_db_com.tokens[ii][strix] = EVh_ENDCH;   /* terminate string */
            ii++;                                       /* bump comm index */
          }
          strix = 0;
        }
        else evH_db_com.tokens[ii][strix++] = cl[lix];
        spaces_off++;
        ignore_space = 0;
        /* resv_strix = 0; */
        break;
      case EVh_ENDPAR:
        spaces_off--;
        if (!spaces_off) {
          if (strix > 0) {
            evH_db_com.tokens[ii][strix] = EVh_ENDCH;   /* terminate string */
            ii++;                                       /* bump comm index */
          }
          strix = 0;
        }
        else evH_db_com.tokens[ii][strix++] = cl[lix];
        ignore_space = 0;
        /* resv_strix = 0; */
        break;
      case EVh_COMMA:
      case EVh_SIMCOL:
        if (spaces_off < 2) {
          if (strix > 0) {
            evH_db_com.tokens[ii][strix] = EVh_ENDCH;   /* terminate string */
            ii++;                                       /* bump comm index */
          }
          strix = 0;
        }
        else evH_db_com.tokens[ii][strix++] = cl[lix];
        ignore_space = 0;
        break;
      default:
        evH_db_com.tokens[ii][strix++] = cl[lix];
        /* resv_strix = 0; */
        ignore_space = 0;
        break;
    }
    lix++;
  }
}

/* ***************************************************************************** */
