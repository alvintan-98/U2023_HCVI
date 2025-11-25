/* ***************************************************************************** 
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: WFTable.cxx                                                          ** 
**                                                                               **
**  Created:  Mark Deome - 6/10/93                                               **
**                                                                               **
**  Purpose:                                                                     ** 
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**            1.0                                                                ** 
**                                                                               **
   ***************************************************************************** */



#include <PatternGroup.hxx>

#ifndef PWT_BASE_HXX
#endif
extern int ev_i_am_object_mgr;

/* ***************************************************************************** */
/* ***************************************************************************** */
/* EVO_WFTable */
/* ***************************************************************************** */
/* ***************************************************************************** */

EVO_WFTable::EVO_WFTable ()
  : EV_PWTBase (EV_WAVEFORM_TABLE)
{
}

/* ***************************************************************************** */

EVO_WFTable::EVO_WFTable (const char *name)
  : EV_PWTBase (name, EV_WAVEFORM_TABLE)
{
}

/* ***************************************************************************** */

#define EVW_SPECIAL_CHAR	'_'

EVO_WFTable::EVO_WFTable (const char *PatGroupName, const char *WFTRef)
  : EV_PWTBase (EV_WAVEFORM_TABLE)
{
}

/* ***************************************************************************** */

EVO_WFTable::
EVO_WFTable (const EVO_WFTable &other)
  : EV_PWTBase (other)
{
}

/* ***************************************************************************** */
static BaseSymbol* my_TableDeleting = 0;
EVO_WFTable::
~EVO_WFTable ()
{
}
