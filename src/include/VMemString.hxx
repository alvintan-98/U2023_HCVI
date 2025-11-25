////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      VMemString.hxx
// Created:     Feb 29, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/02/29       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/EV_String.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(VMEMSTRING_HXX)
#define VMEMSTRING_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

template<class T,bool REF> class EV_StrBase;

class VMemString
{
   public:
      VMemString( void );
      ~VMemString( void );

      inline bool destruct( void ); 
      inline const char* disassociate( void );

      inline bool isNull( void ) const;
      inline bool isEmpty( void ) const;

      inline operator const char*( void ) const;
      inline const char* getString( void ) const;
      inline const char* getSafeString( void ) const;

      inline unsigned length( void ) const;
      inline unsigned references( void ) const;

      void DebugDump( int the_indent ) const;

   private:
      inline operator char*( void );
      inline unsigned allocated( void ) const;
      inline char* internalStr( void );
      inline bool delSaveStr( void );
      inline void setLength( unsigned the_len, bool the_ref );
      inline int updateData( const VMemString& the_str );
      inline char* resize( unsigned the_size, bool the_copy );
      char* resizeNsaveOld( unsigned the_size, bool the_copy );

      struct DataStr
      {
            DataStr( void )
               : my_string( NULL ),
                 my_length( 0 ),
                 my_alloc( 0 ),
                 my_reference( 0 )
            {}

            ~DataStr( void )
            {
               if( my_string ) delete[] my_string;
               my_length    = 0;
               my_alloc     = 0;
               my_reference = 0;
            }

            char*     my_string;
            unsigned  my_length;  // length of string, must be < my_alloc
            unsigned  my_alloc;   // size of buffer being allocated
            unsigned  my_reference;
      };

      DataStr* my_data;
      char*    my_save;
      friend class EV_StrBase<VMemString,true>;
      friend class EV_StrBase<VMemString,false>;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline VMemString::VMemString( void )
   : my_data( NULL ),
     my_save( NULL )
{}

//------------------------------------------------------------------------------
inline VMemString::~VMemString( void )
{
   destruct();
}

//------------------------------------------------------------------------------
inline bool VMemString::destruct( void )
{
   if( my_data )
   {
      if( my_data->my_reference <= 1 ) // the last in the counting
         delete my_data;
      else disassociate();
   }
   if( my_save ) delete[] my_save;

   my_data = NULL;
   my_save = NULL;
   return true;
}

//------------------------------------------------------------------------------
inline const char* VMemString::disassociate( void )
{
   const char* str = NULL;
   if( my_data )
   {
      if( my_data->my_reference > 0 ) --my_data->my_reference;
      str = my_data->my_string;

      // Check is there is any more instances pointing to this data.
      if( my_data->my_reference > 0 ) my_data = NULL;
   }

   return str;
}

//------------------------------------------------------------------------------
inline bool VMemString::isNull( void ) const
{
   return(( my_data == NULL ) || ( my_data->my_string == NULL ));
}

//------------------------------------------------------------------------------
inline bool VMemString::isEmpty( void ) const
{
   return(( my_data == NULL ) ||
          ( my_data->my_string == NULL ) ||
          ( my_data->my_string[0] == 0 ));
}

//------------------------------------------------------------------------------
inline VMemString::operator const char*( void ) const
{
   return( my_data ? my_data->my_string : NULL );
}

//------------------------------------------------------------------------------
inline const char* VMemString::getString( void ) const
{
   return( my_data ? my_data->my_string : NULL );
}

//------------------------------------------------------------------------------
inline const char* VMemString::getSafeString( void ) const
{
   const char* str = getString();
   return( str ? str : "" );
}

//------------------------------------------------------------------------------
inline unsigned VMemString::length( void ) const
{
   return( my_data ? my_data->my_length : 0 );
}

//------------------------------------------------------------------------------
inline unsigned VMemString::references( void ) const
{
   return( my_data ? my_data->my_reference : 0 );
}

//------------------------------------------------------------------------------
inline VMemString::operator char*( void )
{
   return internalStr();
}

//------------------------------------------------------------------------------
inline unsigned VMemString::allocated( void ) const
{
   return( my_data ? my_data->my_alloc : 0 );
}

//------------------------------------------------------------------------------
inline char* VMemString::internalStr( void )
{
   return( my_data ? my_data->my_string : 0 );
}

//------------------------------------------------------------------------------
bool VMemString::delSaveStr( void )
{
   if( my_save ) delete[] my_save;
   my_save = NULL;
   return true;
}

//------------------------------------------------------------------------------
inline void VMemString::setLength( unsigned the_len, bool the_ref )
{
   if( my_data )
   {
      my_data->my_length = the_len;
      if( the_ref ) ++my_data->my_reference;
   }
}

//------------------------------------------------------------------------------
inline int VMemString::updateData( const VMemString& the_str )
{
   if(( this != &the_str ) && ( my_data != the_str.my_data ))
   {
      destruct();
      my_data = the_str.my_data;
      if( my_data ) ++my_data->my_reference;
   }
   return 1;
}

//------------------------------------------------------------------------------
inline char* VMemString::resize( unsigned the_size, bool the_copy )
{
   char* str = resizeNsaveOld( the_size, the_copy );
   delSaveStr();
   return str;
}

//------------------------------------------------------------------------------

#endif // VMEMSTRING_HXX
