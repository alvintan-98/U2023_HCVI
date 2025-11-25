////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVSOToBeInstalled.cxx
// Created:     Mar 20, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/20       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <sstream>
#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <object_load.hxx>
#include "EVSOToBeInstalled.hxx"
#include <DLL_Installation.hxx>
#include <GhostExec.hxx>
#include <EVSOExtRef.hxx>
#include <UTL_ApplicationLibrary.h>
#include <TestProg.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************
PointerKeeper<EVSOToBeInstalled> EVSOToBeInstalled::my_evso4Loading;
EVRStrKeeper myEVSOLoadingError;
EV_RefStrAry my_DLL4Loading;

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
const char* EVSOToBeInstalled::evso_name( void ) const
{
   int pos = my_evso.locate( '/', 0, 1 );
   return( my_evso.getSafeString() + pos + 1 );
}
//------------------------------------------------------------------------------
int EVSOToBeInstalled::check2SeeIfInstalled(bool updateAppLib)
{
   if( is_installed() ) return 1;
   const char* filename = evso_filename();

   SharedMemory::lock shmLock;
   int attempts = 0;
   int found_at = EV_CURTP->pos_dll_filename( filename );
   if( found_at >= 0 )
   {
      installed();
      if( extref() ) EV_CURTP->saved_dll_filename( found_at, extref() );

      if (updateAppLib) { // update app lib time stamp
         EVSODescription *desc = EV_CURTP->dll_description_position(found_at);
         if (desc) {
            BaseSymbol *obj = desc->GetExternalRef();
            if (obj && obj->GetType() == EV_APPL_LIB)
               ((UTL_ApplicationLibrary *)obj)->updateLibTimeStamp();
         }
      }
   }

   return is_installed();
} // EVSOToBeInstalled::check2SeeIfInstalled */

//------------------------------------------------------------------------------
void EVSOToBeInstalled::addLibrary( const char* the_lib, BaseSymbol* the_extref )
{
   EVSOToBeInstalled* dll =  new EVSOToBeInstalled( the_lib, the_extref );
   if( dll )
   {
      my_evso4Loading.add_pointer_address( dll );
      my_DLL4Loading.add( dll->evso() );
   }
}

//------------------------------------------------------------------------------
void EVSOToBeInstalled::clearAll()
{
   my_evso4Loading.remove_all_pointers();
   my_DLL4Loading.clear();
}

//------------------------------------------------------------------------------
extern int ev_i_am_ghost;
int EVSOToBeInstalled::loadAllLibraries(bool defaultOnly)
{
   // Defined in $ms/4gl/base/shmptr/Shmptr.cxx because of Virtual Memoery.  I
   // want all of them to be in a single file, for easier to patch.
   int to_locally_installed_dll_method( void );
   void link_dll_method( const char* the_filename, int the_wait );

   EV_RefStrAry libs;

   if (!defaultOnly)
      UTL_ApplicationLibrary::ableToLoadLibrary( my_DLL4Loading, libs );

   unsigned total = libs.getTotal();
   EV_String buf;
   if (defaultOnly)
     buf = "Ready to load default dynamic library files...";
   else
     buf.sprintf("Ready to load %u dynamic library files...", total );
   set_load_progression( -1, buf.getSafeString() );

   ObjectProcess::get_log_stream() << endl
                                   << "    Loading " << total
                                   << " dynamic library files into the system..." << endl;

   if( to_locally_installed_dll_method() || ev_i_am_ghost )
      for( unsigned ii = 0; ii < total; ++ii ) link_dll_method( libs[ii], 1 );
   else
   {
      if( EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE )
      {
         SharedMemory::reverse_lock reverseShmMutex;
         bool     done          = false;
         unsigned waiting4ghost = 1;
         while( !done )
         {
            sleep( 1 );
            if( ( tr_sp->change_keys[EVg_BUILDID_MATCH] == FALSE ) ||
                ( tr_sp->change_keys[EVg_GHOST_ONLINE]  == TRUE ))
               done = true;
            if(( waiting4ghost % 120 ) == 0 )
            {
               buf.sprintf( "Waiting for utlrt for %d seconds...", waiting4ghost );
               set_load_progression( -1, buf.getSafeString() );
            }

            ++waiting4ghost;
         }
      }

      ObjectArray<sm_chrptr>* obj = new( BASE_SHMINFO ) ObjectArray<sm_chrptr>;
      obj->PreSize( 2 * total );
      int jj = 0;
      for( unsigned ii = 0; ii < total; ++ii )
      {
         (*obj)[jj + 0].strcpy( DLL_Installation::FR_OBJ_MGR(), BASE_SHMINFO );
         (*obj)[jj + 1].strcpy( libs[ii], BASE_SHMINFO );
         jj += 2;
      }
      EV_Command( EXEC_DLL_METHOD, obj, (short)DLL_Installation::LINK, 0, 0, 0 );
   }

   {
   SharedMemory::reverse_lock reverseShmMutex;
   const EVSOToBeInstalled* evso = NULL;
   if (!defaultOnly) {
      for( int ii = 0; ii <= my_evso4Loading.get_last(); ++ii )
         if(( evso = my_evso4Loading[ii] ) != NULL )
            if( libs.findItem( evso->evso() ) < 0 )
            {
               addEVSOLoadingErrorMsg( evso->evso() );
               my_evso4Loading.remove_pointer_address( ii );
            }
      my_evso4Loading.compress_pointer_address();
   }

   extern bool LtxSoftwareUnitTest;
   if( !ObjectProcess::is_stand_alone() && !LtxSoftwareUnitTest &&
       ( EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE ))
      while( !EV_CURTP->isDefaultDllLoaded() )
      {
         set_load_progression( -1,
                               "Waiting for utlrt to search through the default paths ..." );
		 if (ev_i_am_ghost)
			 EV_CURTP->loadedDefaultDll();

         sleep( 1 );
      }

   unsigned attempts = 0;
   unsigned loadedCnt = 0;
   std::vector<bool> loaded(total, false);

   while(( loadedCnt < total ) && ( attempts < ( total * 5 )) )
   {
      for( int ii = 0; ii < total; ii++ )
         if((( evso = my_evso4Loading[ii] ) != NULL ) && !loaded[ii] &&
            my_evso4Loading[ii]->check2SeeIfInstalled(!defaultOnly) )
         {
            loadedCnt++;
            loaded[ii] = true;
            buf.sprintf( "Loaded %d of %d libraries: %s ...", loadedCnt,
                         total, evso->evso_name() );
            set_load_progression( -1, buf.getSafeString() );
            ObjectProcess::get_log_stream() << "      "
                                            << evso->evso_filename()
                                            << endl;
         }

      attempts++;
      if( loadedCnt < total ) sleep( 2 );
   }

   if (loadedCnt > 0 && !defaultOnly) { // output loaded libraries to data viewer

      for (int idx = 0; idx < total; ++idx) {
         evso = my_evso4Loading[idx];
         if (evso && evso->is_installed()) {
            std::ostringstream strm;
            strm << "Loaded: " << evso->evso_filename() << std::endl;
            UTL_ApplicationLibrary::outputToDataViewer(strm.str().c_str());
         }
      }

   }

   if (loadedCnt < total) { // add failed file names
      for (int idx = 0; idx < total; ++idx) {
         evso = my_evso4Loading[idx];
         if (evso && !evso->is_installed())
            EV_CURTP->AddLoadFailedAppLibFile(evso->evso_filename());
      }
   }
   }

   EV_CURTP->updating_installed_method();
   return( myEVSOLoadingError.get_last() <= 0 ? 1 : 0 );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EVSOToBeInstalled::addEVSOLoadingErrorMsg( const EV_RefString& the_filename )
{
   myEVSOLoadingError.add_pointer_address( new EV_RefString( the_filename ));
   EV_CURTP->AddLoadFailedAppLibFile(the_filename);
}

//------------------------------------------------------------------------------
void EVSOExtRef::displayEVSOLoadingErrorMsg( void )
{
   if( myEVSOLoadingError.get_last() < 0 ) return;
   ostream& os = ( ObjectProcess::is_syntax_checked()
                   ? ( ostream& )cout
                   : ObjectProcess::get_log_stream() );

   os << "  List of Dynamic-Linked Libraries not loaded:" << endl;
   for( int ii = 0; ii <= myEVSOLoadingError.get_last(); ii++ )
      os << "    " << myEVSOLoadingError[ii]->getSafeString() << endl;
   os << endl;
} // displayEVSOLoadingError */

//==============================================================================
