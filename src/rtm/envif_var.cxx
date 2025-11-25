/**********************************************************
This file contains variables and functions that only envif has defined.
They are defined here as well so other tools can compile but don't
use the variables or functions.
**********************************************************/
#include <include/sts.hxx>

int ev_i_am_envif = 0;	/* See comments in sur_main.cxx */

void EAL_reset(STS&)
{
}
