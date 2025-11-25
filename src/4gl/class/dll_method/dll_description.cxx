////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_description.cxx
// Created:     Feb 11, 1999
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/11/99  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************


#include <EVSODescription.hxx>

#include <TestProg.hxx>
#include <UTL_ApplicationLibrary.h>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

EVSODescription::EVSODescription( const char* the_filename )
   : my_dll_fullname(),
     my_path_as_in_eva(),
     my_handle_address( 0 ),
     my_dll_tempname(),
     my_methods(),
     my_extref(),
     my_saved_in_eva( 0 )
{
   adding_dll_filename( the_filename );
} // EVSODescription::EVSODescription */

//------------------------------------------------------------------------------
EVSODescription::EVSODescription( const EVSODescription& the_descriptor )
   : my_dll_fullname( the_descriptor.get_dll_filename(), BASE_SHARED_SHMINFO ),
     my_handle_address( the_descriptor.get_handle_address() ),
     my_dll_tempname( the_descriptor.get_dll_tempname(), BASE_SHARED_SHMINFO ),
     my_methods( the_descriptor.my_methods ),
     my_extref( the_descriptor.GetExternalRef() ),
     my_path_as_in_eva( the_descriptor.dll_eva_pathname(), BASE_SHARED_SHMINFO ),
     my_saved_in_eva( the_descriptor.is_dll_filename_saved() )
{} // EVSODescription::EVSODescription */

//------------------------------------------------------------------------------
EVSODescription::~EVSODescription( void )
{
   if( !my_dll_fullname.IsNull() )   my_dll_fullname.free();
   if( !my_path_as_in_eva.IsNull() ) my_path_as_in_eva.free();
   if( !my_dll_tempname.IsNull() )   my_dll_tempname.free();

   my_saved_in_eva   = 0;
   my_handle_address = 0;

   updateApplicationLibrary( true );
} // EVSODescription::~EVSODescription */

//------------------------------------------------------------------------------
int EVSODescription::total_methods( void ) const
{
   return my_methods.getTotal();
} // EVSODescription::total_methods */

//------------------------------------------------------------------------------
SM_RefString EVSODescription::get_method_filenameString( int the_index ) const
{
   return my_methods[the_index].my_source;
} // EVSODescription::get_method_filenames */

//------------------------------------------------------------------------------
SM_RefString EVSODescription::get_method_nameString( int the_index ) const
{
   return my_methods[the_index].my_method;
} // EVSODescription::get_method_names */

//------------------------------------------------------------------------------
ev_type EVSODescription::get_method_type( int the_index ) const
{
   return my_methods[the_index].my_type;
}

//------------------------------------------------------------------------------
void EVSODescription::adding_dll_filename( const char* the_filename )
{
  if( the_filename && the_filename[0] )
    my_dll_fullname.strcpy( the_filename, BASE_SHARED_SHMINFO );
} // EVSODescription::adding_dll_filename */

//------------------------------------------------------------------------------
int EVSODescription::is_method_installed( int the_index ) const
{
   return( validate_position( the_index )
           ? my_methods[ the_index ].my_install
           : 0 );
} // EVSODescription::is_method_installed */

//------------------------------------------------------------------------------
void EVSODescription::adding_dll_tempname( const char* the_filename )
{
  if( the_filename && the_filename[0] )
    my_dll_tempname.strcpy( the_filename, BASE_SHARED_SHMINFO );
} // EVSODescription::adding_dll_tempname */

//------------------------------------------------------------------------------
void EVSODescription::updateApplicationLibrary( bool the_remove )
{
   if(( my_extref.IsNull() ) || ( my_extref->GetType() != EV_APPL_LIB )) return;

   UTL_ApplicationLibrary* lib = ( UTL_ApplicationLibrary* )my_extref.dref();
   lib->setDescription( the_remove ? NULL : this );
}

//------------------------------------------------------------------------------
void EVSODescription::adding_method( const char* the_name,
                                     const char* the_source,
                                     int         the_installed )
{
   adding_method( SM_RefString( the_name ),
                  SM_RefString( the_source ),
                  EV_BEGIN_TYPES,
                  the_installed );
} //EVSODescription::adding_method */

//------------------------------------------------------------------------------
void EVSODescription::adding_method( const SM_RefString& the_name,
                                     const SM_RefString& the_source,
                                     ev_type             the_type,
                                     bool                the_install )
{
   if( the_name.isEmpty() || the_source.isEmpty() ) return;

   int index = method_position( the_name );
   if( validate_position( index ) == 0 )
      index = my_methods.add( MethodInfo( the_name, the_source, the_install ));
   else
   {
      my_methods[index].my_source  = the_source;
      my_methods[index].my_install = the_install;
   }
} //EVSODescription::adding_method */

//------------------------------------------------------------------------------
void EVSODescription::saved_dll_filename( int         the_save,
                                          const char* the_path_as_in_eva )
{
   if( the_path_as_in_eva && the_path_as_in_eva[0] )
      my_path_as_in_eva.strcpy( the_path_as_in_eva, BASE_SHARED_SHMINFO );

   my_saved_in_eva = the_save;
} // EVSODescription::saved_dll_filename */

//------------------------------------------------------------------------------
void EVSODescription::saved_dll_filename( BaseSymbol* the_extref )
{
   my_saved_in_eva = ( the_extref != NULL );
   SetExternalRef( the_extref );
} // EVSODescription::saved_dll_filename */

//------------------------------------------------------------------------------
void EVSODescription::updating_installed_method( void )
{
   static EV_RefString COLON( ":" );
   for( int ii = 0; ii < total_methods(); ii++ )
   {
      SharedMemory::lock shmLock;
      MethodInfo* mth = my_methods.get( ii );
      if( mth )
      {
         mth->my_install = false;
         const BaseSymbol* symbol = TR_FindSymbol( get_method_name( ii ));
         SM_RefString dllpath;
         if( symbol )
         {
            mth->my_type = symbol->GetType();
            switch( mth->my_type )
            {
               case EV_MID_TM_FAMILY:
               case EV_MID_FUNC_DESCRIPTOR:
               {
                  (( ShmBaseMid* )symbol )->set_application( GetExternalRef() );
               }
               // No break here, because the second part regarding install needs
               // to be updated as well


               case EV_MID_TEST_METHOD:
               case EV_MID_USER_FUNC:
               case EV_MID_DLOG_FORMAT:
               case EV_MID_EXT_INTF:
               {
                  dllpath = (( const ShmBaseMid* )symbol )->getDllPath();
                  if( dllpath.hasString() &&
                      ( dllpath.compare( get_dll_filename() ) == 0 ))
                     mth->my_install = true;
               }
               break;

               default: break;
            } // switch
         } // if symbol
         else
         {
            EV_RefString name( get_method_name( ii ) + COLON );
            if( ev_EnumTypeLookup( name ) >= 0 )
            {
               mth->my_install = true;
               mth->my_type    = EV_NOTHING;
            }
         }
      } // if mth
   } // for
} // EVSODescription::updating_installed_method */

//------------------------------------------------------------------------------
void EVSODescription::MethodInfo::DebugDump( FILE*    the_os,
                                             unsigned the_pos,
                                             bool     the_title ) const
{
   static EV_RefString typeEnums( LEFT, 20, "Enumeration" );
   static EV_RefString typeEmpty( LEFT, 20, " " );
   static EV_RefString idexStr( 4, ' ' );
   static EV_RefString loadStr( CENTER, 4, "LOAD" );
   static EV_RefString nameStr( LEFT, 34, "NAME" );
   static EV_RefString typeStr( LEFT, 20, "TYPE" );
   static EV_RefString applStr( LEFT, 8, "LIBRARY" );
   static EV_RefString srcsStr( "SOURCE" );

   EV_RefString idex( idexStr );
   EV_RefString load( loadStr );
   EV_RefString name( nameStr );
   EV_RefString type( typeStr );
   EV_RefString appl( applStr );
   EV_RefString srcs( srcsStr );

   if( the_title )
      fprintf( the_os, "     %s%s %s %s %s %s\n",
               idex.getSafeString(),
               load.getSafeString(),
               name.getSafeString(),
               type.getSafeString(),
               appl.getSafeString(),
               srcs.getSafeString() );

   idex.sprintf( "%3.3d)", the_pos );
   load = EV_RefString( CENTER, 4, my_install ? "yes" : "no" );
   name = EV_RefString( LEFT, 34, my_method.getSafeString() );
   srcs = my_source.getSafeString();
   switch( my_type )
   {
      case EV_NOTHING:
         type = typeEnums;
         break;

      case EV_BEGIN_TYPES:
         type = typeEmpty;
         break;

      default:
         type = EV_RefString( LEFT, 20, ev_GetTypeStr( my_type ));
         break;
   }

   appl = EV_RefString( LEFT, 8, " " );
   BaseSymbol* sym = TR_FindSymbol( my_method );
   if( sym )
      switch( sym->GetType() )
      {
         case EV_MID_TM_FAMILY:
         case EV_MID_FUNC_DESCRIPTOR:
         {
            BaseSymbol* lib = (( ShmBaseMid* )sym )->get_application();
            appl.sprintf( "%08X", lib );
            break;
         }

         default: break;
      }

   fprintf( the_os, "     %s%s %s %s %s %s\n",
            idex.getSafeString(),
            load.getSafeString(),
            name.getSafeString(),
            type.getSafeString(),
            appl.getSafeString(),
            srcs.getSafeString() );
}

//------------------------------------------------------------------------------
void EVSODescription::DebugDump( FILE* the_os, int /*  the_indent  */ ) const
{
   fprintf( the_os, "   Dynamic-Linked Library: %s\n", get_dll_filename() );
   fprintf( the_os, "        Address of handle: 0x%p\n", get_handle_address() ); // 32_to_64_porting
   fprintf( the_os, "        Temporary library: %s\n", get_dll_tempname() );

   BaseSymbol* sym = GetExternalRef();
   fprintf( the_os, "           To be saved as: %s<%p>[%s]\n",
            ( sym ? ev_GetTypeStr( sym->GetType() ) : "Symbol" ),
            sym,
            ( sym ? sym->GetFullName() : "" ));

   int total = total_methods();
   fprintf( the_os, "      List of %d method%s: \n", total, (( total > 1 ) ? "s" : "" ));

   for( int ii = 0; ii < total; ii++ )
      my_methods[ii].DebugDump( the_os, ii+1, bool( ii == 0 ));
} // EVSODescription::DebugDump */

//------------------------------------------------------------------------------
void EVSODescription::SetExternalRef( BaseSymbol* the_ptr )
{
   updateApplicationLibrary( true );
   if( the_ptr ) my_extref = *the_ptr; else my_extref.SetNull();
   updateApplicationLibrary( false );
} // EVSODescription::SetExternalRef */

//------------------------------------------------------------------------------
BaseSymbol* EVSODescription::GetExternalRef( void ) const
{
   return my_extref.dref();
} // EVSODescription::GetExternalRef */

//------------------------------------------------------------------------------
int EVSODescription::method_position( const SM_RefString& the_name ) const
{
   if( the_name.hasString() )
      return my_methods.findItem( MethodInfo( the_name ));
   return -1;
} // EVSODescription::method_position */

//==============================================================================
EVSODscp_List::EVSODscp_List( void )
   : my_evso(),
     my_list(BASE_SHARED_SHMINFO)
{} // EVSODscp_List::EVSODscp_List */

//------------------------------------------------------------------------------
EVSODscp_List::~EVSODscp_List( void )
{
   for( int ii = my_list.LargestDefined(); ii >= 0; ii-- ) destroy( ii );
   my_list.Zap();
} // EVSODscp_List::~EVSODscp_List */

//------------------------------------------------------------------------------
int EVSODscp_List::pos_dll_handle( const void* the_handle ) const
{
   if( !the_handle ) return -1;
   int total = total_dll_filename();
   for( int ii = 0; ii < total; ii++ )
   {
      const EVSODescription* dscp = get_evso_dscp( ii );
      if( dscp && ( dscp->get_handle_address() == the_handle )) return ii;
   }
   return -1;
} // EVSODscp_List::pos_dll_filename */

//------------------------------------------------------------------------------
int EVSODscp_List::adding_dll_filename( const char* the_filename )
{
   if(( the_filename == 0 ) && ( the_filename[0] == 0 )) return -1;

   // look for it,
   int pos = pos_dll_filename( the_filename );
   if( validate_dll_position( pos )) return pos;

   pos = my_evso.AddName( the_filename, BASE_SHARED_SHMINFO );
   EVSODescription* dscp = get_evso_dscp( pos );
   if( dscp ) delete dscp;   // it supposed to be NULL!!!
   my_list[pos] = new(BASE_SHARED_SHMINFO) EVSODescription( the_filename );
   return pos;
} // EVSODscp_List::adding_dll_filename */

//------------------------------------------------------------------------------
int EVSODscp_List::removing_dll_filename( int the_dll_position )
{
   if( validate_dll_position( the_dll_position ) == 0 ) return 0;

   destroy( the_dll_position );
   my_list.Squeeze( the_dll_position );
   my_evso.SqueezeName( the_dll_position );

   return 1;
} // EVSODscp_List::removing_dll_filename */

//------------------------------------------------------------------------------
int EVSODscp_List::saved_dll_filename( int         the_dll_position,
                                       int         the_save,
                                       const char* the_path_as_in_eva )
{
   if( validate_dll_position( the_dll_position ) == 0 ) return -1;

   EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return -1;   // it is not supposed to be NULL!!!!

   dscp->saved_dll_filename( the_save, the_path_as_in_eva );
   return the_dll_position;
} // EVSODscp_List::saved_dll_filename */

//------------------------------------------------------------------------------
int EVSODscp_List::saved_dll_filename( int         the_dll_position,
                                       BaseSymbol* the_extref )
{
   if( validate_dll_position( the_dll_position ) == 0 ) return -1;

   EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return -1;   // it is not supposed to be NULL!!!!

   dscp->saved_dll_filename( the_extref );
   return the_dll_position;
} // EVSODscp_List::saved_dll_filename */

//------------------------------------------------------------------------------
const char* EVSODscp_List::dll_filename( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return "";

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return "";   // it is not supposed to be NULL!!!!

   return dscp->get_dll_filename();
} // EVSODscp_List::dll_filename */

//------------------------------------------------------------------------------
const char* EVSODscp_List::dll_eva_pathname( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return "";

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return "";   // it is not supposed to be NULL!!!!

   return dscp->dll_eva_pathname();
} // EVSODscp_List::dll_eva_pathname */

//------------------------------------------------------------------------------
const char* EVSODscp_List::dll_tempname( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return "";

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return "";   // it is not supposed to be NULL!!!!

   return dscp->get_dll_tempname();
} // EVSODscp_List::dll_tempname */

//------------------------------------------------------------------------------
bool EVSODscp_List::using_tempname( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return false;

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return false;   // it is not supposed to be NULL!!!!

   return dscp->using_tempname();
} // EVSODscp_List::dll_eva_pathname */

//------------------------------------------------------------------------------
int EVSODscp_List::is_dll_filename_saved( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return 0;

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return 0;   // it is not supposed to be NULL!!!!

   return dscp->is_dll_filename_saved();
} // EVSODscp_List::is_dll_filename_saved */

//------------------------------------------------------------------------------
BaseSymbol* EVSODscp_List::GetExternalRef_4_dll( int the_dll_position ) const
{
   if( validate_dll_position( the_dll_position ) == 0 ) return 0;

   const EVSODescription* dscp = get_evso_dscp( the_dll_position );
   if( dscp == 0 ) return 0;   // it is not supposed to be NULL!!!!

   return dscp->GetExternalRef();
} // EVSODscp_List::GetExternalRef_4_dll */

//------------------------------------------------------------------------------
int EVSODscp_List::total_dll_saved( void ) const
{
   int total = 0;
   for( int ii = 0; ii < total_dll_filename(); ii++ )
   {
      const EVSODescription* dscp = get_evso_dscp( ii );
      if( dscp ) total = total + dscp->is_dll_filename_saved();
   }

   return total;
} // EVSODscp_List::total_dll_saved */

//------------------------------------------------------------------------------
void EVSODscp_List::updating_installed_method( void )
{
   for( int ii = 0; ii < total_dll_filename(); ii++ )
   {
      EVSODescription* dscp = get_evso_dscp( ii );
      if( dscp ) dscp->updating_installed_method();
   }
} // EVSODscp_List::updating_installed_method */

//------------------------------------------------------------------------------
EVSODescription* EVSODscp_List::get_evso_dscp( int the_dll_position )
{
   if( validate_dscp_position( the_dll_position ) == 0 ) return 0;
   return my_list[ the_dll_position ].dref();
} // EVSODscp_List::get_evso_dscp */

//------------------------------------------------------------------------------
const EVSODescription* EVSODscp_List::get_evso_dscp( int the_dll_position ) const
{
   if( validate_dscp_position( the_dll_position ) == 0 ) return 0;
   return my_list[ the_dll_position ].dref();
} // EVSODscp_List::get_evso_dscp */

//------------------------------------------------------------------------------
void EVSODscp_List::DebugDump( FILE* the_os, int /*  the_indent  */ ) const
{
   int total = total_dll_filename();

   fprintf( the_os, "List of %d opened Dynamic-Linked Library File%s: \n",
	    total, (( total > 1 ) ? "s" : "" ));

   for( int ii = 0; ii < total; ii++ )
   {
      const EVSODescription* evso = get_evso_dscp( ii );
      if( evso )
      {
	 evso->DebugDump( the_os, 0 );
	 fprintf( the_os, "\n" );
      }
   }
} // EVSODscp_List::DebugDump */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EVSODscp_List::destroy( int the_dll_position )
{
   if( validate_dscp_position( the_dll_position ) )
   {
      EVSODescription* killed = get_evso_dscp( the_dll_position );
      if( killed ) delete killed;
      my_list.Zap( the_dll_position );
   }
} // EVSODscp_List::destroy */

//==============================================================================
ostream& operator<<( ostream& os, const EVSODescription& the_descriptor )
{
   os << "   Dynamic-Linked Library: " << the_descriptor.get_dll_filename() << endl
      << "        Address of handle: 0x" << hex << the_descriptor.get_handle_address()
      << dec << endl
      << "        Temporary library: " << the_descriptor.get_dll_tempname() << endl;

   BaseSymbol* sym = the_descriptor.GetExternalRef();
   os << "              To be saved: Symbol(" << hex << setw( 2 + (sizeof(BaseSymbol*) << 1) ) << sym << dec
      << "," << ( sym ? ev_GetTypeStr( sym->GetType() ) : "" ) << ") ";
   if( the_descriptor.is_dll_filename_saved() )
      os << "Yes with path = <" << the_descriptor.dll_eva_pathname() << ">" << endl;
   else
      os << "No" << endl;

   int total = the_descriptor.total_methods();
   os << "      List of " << total << " method" << (( total > 1 ) ? "s" : "" )
      << ": " << endl;

   if( total <= 0 ) return os;

   os << "       " << setw( 3 ) << "    " << "INSTALL" << " NAME"
      << setw( 30 ) << " " << "  SOURCE" << endl;
   for( int ii = 0; ii < total; ii++ )
   {
      os << "      " << setw( 3 ) << ii + 1 << ")   "
         << ( the_descriptor.is_method_installed( ii ) ? "yes" : " no" )
         << " ";
      os.setf( ios::left );
      os << "  " << setw( 34 ) << the_descriptor.get_method_name( ii );
      os.unsetf( ios::left );
      os << "  " << the_descriptor.get_method_filename( ii ) << endl;
   }

   return os;
} // overload operator << for EVSODescription */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const EVSODescription* the_descriptor )
{
   if( the_descriptor == 0 ) return os;
   return operator<<( os, *the_descriptor );
} // overload operator << for EVSODescription */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const EVSODscp_List& the_descriptor )
{
   int total = the_descriptor.total_dll_filename();

   os << "List of " << total << " opened Dynamic-Linked Library File"
      << (( total > 1 ) ? "s" : "" ) << ": " << endl;

   for( int ii = 0; ii < total; ii++ )
      os << the_descriptor.get_evso_dscp( ii ) << endl;

   return os;
} // overload operator << for EVSODscp_List */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const EVSODscp_List* the_descriptor )
{
   if( the_descriptor == 0 ) return os;
   return operator<<( os, *the_descriptor );
} // overload operator << for EVSODscp_List */

//==============================================================================
