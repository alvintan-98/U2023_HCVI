/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the implementation for the EVO_TimeSet class
  Created:      11/1//06 Henk Zantman
  Header:       /vobs/src/include/TimeSet.hxx

*/

#include <PatSetup.hxx>

#ifndef EV_REGEXPR_HXX
#endif // ifndef EV_REGEXPR_HXX

/* *************************************************************************************************************** */
/* *************************************************************************************************************** */

EVO_TimeSet::
EVO_TimeSet () :
    BaseSymbol (EV_TIMESET)
{
}

/* *************************************************************************************************************** */

EVO_TimeSet::
EVO_TimeSet (const char* name) :
    BaseSymbol (name, EV_TIMESET)
{
}

/* *************************************************************************************************************** */

EVO_TimeSet::
EVO_TimeSet (const EVO_TimeSet &other) :
    BaseSymbol (other)
{
}

/* *************************************************************************************************************** */

EVO_TimeSet::
~EVO_TimeSet ()
{
}

