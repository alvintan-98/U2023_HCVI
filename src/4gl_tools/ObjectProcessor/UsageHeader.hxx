////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      UsageHeader.hxx
// Created:     Apr 09, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/09/02  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/tools/SyntaxCheck/UsageHeader.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(USAGEHEADER_HXX)
#define USAGEHEADER_HXX

#include <iostream>

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

static void display_usage( const char the_program[], int the_syntax_check,
			   int        the_exit = 0 )
{
   const char* C_TCID  = " +C??";
   const char* OPTIONS = " <options>";
   const char* EXTRA   = "";

   if( the_syntax_check )
   {
      C_TCID  = "";
      OPTIONS = " [[-pat] -d] [-y] filename";
#if defined(PHASE_SA_TOOLS)
      EXTRA   = " [-t tester]";
#endif
   }

   std::cerr << std::endl
	<< the_program << C_TCID << " [-compile] [-eng]" << OPTIONS << EXTRA << std::endl
        << "  -compile -- To autocompile any dynamic linked in the file." << std::endl
        << "  -eng     -- To indicating it is an engineering mode." << std::endl;

   if( the_syntax_check )
      std::cerr << "  -d       -- To follows the ExternalRef, by default, one level." << std::endl
	   << "  -pat     -- To load the pattern as well, only with -depth" << std::endl
	   << "  -y       -- Just do the YACC parsing, no symbol lookup" << std::endl
#if defined(PHASE_SA_TOOLS)
	   << "  -t tester-- Tester name (ex: DNT). By default, the first found "
	   << "tester is used" << std::endl
#endif
	   << std::endl
	   << "NOTES: The .evso is required during a symbol lookup, so the "
	   << "process will load" << std::endl
	   << "       any .evso found in ExternalRef of .eva, even if "
	   << "-depth is not given." << std::endl
	   << std::endl;
   else
      std::cerr << "  options  -- To save or load the program, or the object." << std::endl
	   << "  The options are:" << std::endl
	   << "  -i filename -- To load the test program in the file." << std::endl
	   << "  -s filename -- To save the current test program." << std::endl
	   << "  -o filename -- To overlay the object in the file." << std::endl
	   << "  -c filename -- To check the syntax of the test program." << std::endl
	   << "  -g n object_list -- To overlay the list of objects given." << std::endl
	   << "  -p n object_list -- To save the list of objects given." << std::endl
	   << "  -f filename n object_list -- To save the list of given objects to a file which is not included by the test program." << std::endl
           << "  -import object -- To import CSV of the given object." << std::endl
           << "  -export object -- To export CSV of the given object." << std::endl
	   << std::endl;

   if( the_exit ) exit( 0 );
} // display_usage */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // USAGEHEADER_HXX
