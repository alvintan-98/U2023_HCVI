////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      StrForFormat.cxx
// Created:     May 13, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/13/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <StrForFormat.hxx>

// CONSTANT DECLARATION ********************************************************

const EV_RefString EMPTY( "" );
const EV_RefString SPACE( " " );
const EV_RefString SLASH( "/" );

const EV_RefString PLUS( "+" );
const EV_RefString MINUS( "-" );
const EV_RefString STAR( "*" );
const EV_RefString COMMA( "," );
const EV_RefString UNDERSCORE( "_" );
const EV_RefString FULLSTOP( "." );

const EV_RefString EOLINE( "\n" );
const EV_RefString TAB( "   " );

const EV_RefString optStr( " - " );
const EV_RefString optBeg( "[" );
const EV_RefString optEnd( "]" );
const EV_RefString dashStr( " --" );

const EV_RefString LINE ( "--------------------------------------------------------------------------------" );
const EV_RefString BLANK( "                                                                                " );

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

EV_RefString replaceStrWStr( const EV_RefString& the_str,
                             const EV_RefString& the_lookup,
                             const EV_RefString& the_replace )
{
   if( the_str.isEmpty() ) return the_str;
   if( the_str.locate( the_lookup ) < 0 ) return the_str;

   EV_RefString str( the_str );
   int beg = 0;
   int pos = -1;
   while(( pos = str.locate( the_lookup, beg )) >= 0 )
   {
      beg = pos + the_lookup.length();
      EV_RefString temp( str, pos );
      temp += the_replace;
      temp.concat( str, -1, beg );
      str = temp;
   }

   return str;
}

