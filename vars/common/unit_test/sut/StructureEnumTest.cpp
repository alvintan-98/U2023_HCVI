////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      StructureEnumTest.cpp
// Created:     Oct 03, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/10/03       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Unison.h>
// #include <DigitalEnums.h> - Vinh, all enums have been move to DIGITAL.h and UnisonDriversCommon.h
#include <unit_test/LtxSutMacros.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

void functionReceiving( const DigitalEdgeEventS the_event )
{
   cout << "  " << the_event.GetEnumName();
   switch( the_event )
   {
      case DIGITAL_EDGE_NO_ACTION:
         cout << ": No action on edge" << endl;
         break;

      case DIGITAL_EDGE_DRV_DATA:
         cout << ": Drive to data." << endl;
         break;

      case DIGITAL_EDGE_DRV_DATANOT:
         cout << ": Drive to invert of data." << endl;
         break;

      case DIGITAL_EDGE_DRV_LOW:
         cout << ": Drive low." << endl;
         break;

      case DIGITAL_EDGE_DRV_HIGH:
         cout << ": Drive high." << endl;
         break;

      case DIGITAL_EDGE_DRV_PREVIOUS:
         cout << ": Drive to previous state." << endl;
         break;

      case DIGITAL_EDGE_DRV_LOW_IF0:
         cout << ": Drive low if data is zero." << endl;
         break;

      case DIGITAL_EDGE_DRV_HIGH_IF1:
         cout << ": Drive high if data is one." << endl;
         break;

      case DIGITAL_EDGE_STB_DATA:
         cout << ": Edge strobe data." << endl;
         break;

      case DIGITAL_EDGE_STB_DATA_H:
         cout << ": Edge strobe data, hold calibration." << endl;
         break;

      case DIGITAL_EDGE_STB_LOW:
         cout << ": Edge strobe low." << endl;
         break;

      case DIGITAL_EDGE_STB_LOW_H:
         cout << ": Edge strobe low, hold calibration." << endl;
         break;

      case DIGITAL_EDGE_STB_HIGH:
         cout << ": Edge strobe high." << endl;
         break;

      case DIGITAL_EDGE_STB_HIGH_H:
         cout << ": Edge strobe high, hold calibration." << endl;
         break;

      case DIGITAL_EDGE_STB_LOW_IF0:
         cout << ": Edge strobe low if zero." << endl;
         break;

      case DIGITAL_EDGE_STB_HIGH_IF1:
         cout << ": Edge strobe high if one." << endl;
         break;

      case DIGITAL_EDGE_STB_FLOAT:
         cout << ": Edge strobe float." << endl;
         break;

      case DIGITAL_EDGE_STB_VALID:
         cout << ": Edge strobe valid." << endl;
         break;

      case DIGITAL_EDGE_STB_DPRO:
         cout << ": Edge strobe to capture." << endl;
         break;

      case DIGITAL_EDGE_WIN_DATA:
         cout << ": Open window data." << endl;
         break;

      case DIGITAL_EDGE_WIN_LOW:
         cout << ": Open window low." << endl;
         break;

      case DIGITAL_EDGE_WIN_HIGH:
         cout << ": Open window high." << endl;
         break;

      case DIGITAL_EDGE_WIN_FLOAT:
         cout << ": Open window float." << endl;
         break;

      case DIGITAL_EDGE_WIN_VALID:
         cout << ": Open window valid." << endl;
         break;

      case DIGITAL_EDGE_WIN_DPRO:
         cout << ": Open window to capture." << endl;
         break;

      case DIGITAL_EDGE_WIN_CLOSE:
         cout << ": Close window." << endl;
         break;

      default:
         cout << ": Not Found." << endl;
         break;
   };
}


TEST(StructureEnumTest)
{
   cout << "Single Site Structure Enumeration" << endl;
   DigitalEdgeEventS digitalEdgeEventS( DIGITAL_EDGE_WIN_DATA );
   CHECK_EQUAL( DIGITAL_EDGE_WIN_DATA, digitalEdgeEventS );
   functionReceiving( digitalEdgeEventS );        // by structure enum
   functionReceiving( DIGITAL_EDGE_WIN_CLOSE );   // just passing enum

   cout << "Multi Site Structure Enumeration" << endl;
   DigitalEdgeEventM digitalEdgeEventM;
   DIGITAL_EDGE_EVENT event = DIGITAL_EDGE_NO_ACTION;
   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      event = ( DIGITAL_EDGE_EVENT )(( int )event + 1 );
      if( *si == SITE_1 )
         digitalEdgeEventM[*si] = digitalEdgeEventS; // assigning each site
      else
         digitalEdgeEventM[*si] = event; // assigning each site
   }

   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
      functionReceiving( digitalEdgeEventM[*si] ); // accessing each site

   cout << "Single Site 1D Structure Enumeration" << endl;
   DigitalEdgeEventS1D digitalEdgeEventS1D( 5 );
   event = DIGITAL_EDGE_STB_DATA;
   for( int ii = 0; ii < 5; ++ii )
   {
      event = ( DIGITAL_EDGE_EVENT )(( int )event + 1 );
      if( ii == 0 )
         digitalEdgeEventS1D[ii] = digitalEdgeEventS;
      else
         digitalEdgeEventS1D[ii] = event;
   }

   for( RWEnumS1DIter<DIGITAL_EDGE_EVENT> it = digitalEdgeEventS1D.Begin();
        !it.End(); ++it )
      functionReceiving( *it );

   cout << "Multi Site 1D Structure Enumeration" << endl;
   DigitalEdgeEventM1D digitalEdgeEventM1D( 5 );
   event = DIGITAL_EDGE_DRV_LOW;
   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      EnumS1DRef<DIGITAL_EDGE_EVENT> site = digitalEdgeEventM1D[*si];
      for( int ii = 0; ii < 5; ++ii )
      {
         event = ( DIGITAL_EDGE_EVENT )(( int )event + 1 );
         if( ii == 0 )
            site[ii] = digitalEdgeEventS;
         else
            site[ii] = event;
      }
   }

   for( SiteIter si = ActiveSites.Begin(); !si.End(); ++si )
   {
      EnumS1DRef<DIGITAL_EDGE_EVENT> site = digitalEdgeEventM1D[*si];
      for( RWEnumS1DIter<DIGITAL_EDGE_EVENT> it = site.Begin();
           !it.End(); ++it )
         functionReceiving( *it );
   }
}

//==============================================================================
// Please use ONLY one type of these macros, and remove the rest of it
// Software Unit Test
LOAD_OBJECTS_RUN_ALL( "Simple.uno" )
