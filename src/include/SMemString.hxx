////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SMemString.hxx
// Created:     Mar 12, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/12       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/SMemString.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SMEMSTRING_HXX)
#define SMEMSTRING_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <Shmptr.hxx>

// CLASS DECLARATION ***********************************************************

template<class T,bool REF> class EV_StrBase;

class SMemString
{
   public:
      SMemString( void );
      ~SMemString( void );

      bool destruct( void ); 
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
      inline int updateData( const SMemString& the_str );
      inline char* resize( unsigned the_size, bool the_copy );
      char* resizeNsaveOld( unsigned the_size, bool the_copy );

      struct DataStr
      {
            DataStr( void )
               : my_string(),
                 my_length( 0 ),
                 my_alloc( 0 ),
                 my_reference( 0 )
            {}

            ~DataStr( void )
            {
               if( !my_string.IsNull() ) my_string.free();
               my_string.SetNull();
               my_length    = 0;
               my_alloc     = 0;
               my_reference = 0;
            }

            char* getStr( void )
               { return(( char* )my_string.dref() ); }

            const char* getStr( void ) const
               { return(( const char* )my_string.dref() ); }

            shmptr    my_string;
            unsigned  my_length;  // length of string, must be < my_alloc
            unsigned  my_alloc;   // size of buffer being allocated
            unsigned  my_reference;
      };

      DataStr* getData( void ) { return(( DataStr* )my_data.dref() ); }
      const DataStr* getData( void ) const { return(( const DataStr* )my_data.dref() ); }

      shmptr my_data;
      shmptr my_save;
      friend class EV_StrBase<SMemString,true>;
      friend class EV_StrBase<SMemString,false>;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline SMemString::SMemString( void )
   : my_data(),
     my_save()
{}

//------------------------------------------------------------------------------
inline SMemString::~SMemString( void )
{
   destruct();
}

//------------------------------------------------------------------------------
inline const char* SMemString::disassociate( void )
{
   const char* str = NULL;
   if( !my_data.IsNull() )
   {
      DataStr* data = getData();
      if( data->my_reference > 0 ) --data->my_reference;
      str = data->getStr();

      // Check is there is any more instances pointing to this data.
      if( data->my_reference > 0 ) my_data.SetNull();
   }

   return str;
}

//------------------------------------------------------------------------------
inline bool SMemString::isNull( void ) const
{
   return(( my_data.IsNull() ) || ( getData()->my_string.IsNull() ));
}

//------------------------------------------------------------------------------
inline bool SMemString::isEmpty( void ) const
{
   return(( my_data.IsNull() ) ||
          ( getData()->my_string.IsNull() ) ||
          ( getData()->getStr()[0] == 0 ));
}

//------------------------------------------------------------------------------
inline SMemString::operator const char*( void ) const
{
   return( !my_data.IsNull() ? getData()->getStr() : NULL );
}

//------------------------------------------------------------------------------
inline const char* SMemString::getString( void ) const
{
   return( !my_data.IsNull() ? getData()->getStr() : NULL );
}

//------------------------------------------------------------------------------
inline const char* SMemString::getSafeString( void ) const
{
   const char* str = getString();
   return( str ? str : "" );
}

//------------------------------------------------------------------------------
inline unsigned SMemString::length( void ) const
{
   return( !my_data.IsNull() ? getData()->my_length : 0 );
}

//------------------------------------------------------------------------------
inline unsigned SMemString::references( void ) const
{
   return( !my_data.IsNull() ? getData()->my_reference : 0 );
}

//------------------------------------------------------------------------------
inline SMemString::operator char*( void )
{
   return( !my_data.IsNull() ? getData()->getStr() : 0 );
}

//------------------------------------------------------------------------------
inline unsigned SMemString::allocated( void ) const
{
   return( !my_data.IsNull() ? getData()->my_alloc : 0 );
}

//------------------------------------------------------------------------------
inline char* SMemString::internalStr( void )
{
   return( !my_data.IsNull() ? getData()->getStr() : 0 );
}

//------------------------------------------------------------------------------
bool SMemString::delSaveStr( void )
{
   if( !my_save.IsNull() ) my_save.free();
   my_save.SetNull();
   return true;
}

//------------------------------------------------------------------------------
inline void SMemString::setLength( unsigned the_len, bool the_ref )
{
   if( !my_data.IsNull() )
   {
      DataStr* data = getData();
      data->my_length = the_len;
      if( the_ref ) ++data->my_reference;
   }
}

//------------------------------------------------------------------------------
inline int SMemString::updateData( const SMemString& the_str )
{
   if(( this != &the_str ) && ( my_data.dref() != the_str.my_data.dref() ))
   {
      destruct();
      my_data = the_str.my_data;
      if( !my_data.IsNull() ) ++getData()->my_reference;
   }
   return 1;
}

//------------------------------------------------------------------------------
inline char* SMemString::resize( unsigned the_size, bool the_copy )
{
   char* str = resizeNsaveOld( the_size, the_copy );
   delSaveStr();
   return str;
}

//------------------------------------------------------------------------------

#endif // SMEMSTRING_HXX
