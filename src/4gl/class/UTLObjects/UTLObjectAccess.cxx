////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      UTLObjectAccess.cxx
// Created:     Sep 17, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/17       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <map>

// IMPORT -- UNISON LIBRARIES **************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <object_load.hxx>
#include <NewFlow.hxx>
#include <UTLObjectAccess.hxx>
#include <ExternalVarSupport.h>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// FORWARD REFERENCES *********************************************************
   // All three APIs are in /vobs/vars/common/utl_ObjectAccessor.cpp
ev_type     getObjectEvTypeFrom( unsigned the_type, unsigned the_index = 0 );
const char* getObjectTypeNameFrom( unsigned the_type );
unsigned    getObjectTypeFrom( ev_type the_type );
unsigned    getMaxEvTypePerObjectAccess();

/***
struct ltstr
{
      bool operator()( const char* s1, const char* s2 ) const
      {
         return bool( strcmp( s1, s2 ) < 0 );
      }
};

typedef map<std::string, unsigned> map_type;
 */

typedef map<string, unsigned> map_type;
inline map_type & utl_ObjectRefMap()
{
    static map_type * utl_ObjectRefMap = new map_type;
    return *utl_ObjectRefMap;
}
extern int ev_i_am_ghost;

// CLASS IMPLEMENTATION ********************************************************
UTLObjectRefRec::UTLObjectRefRec( const char* the_name,
                                  unsigned    the_type,
                                  ev_type     the_ev,
                                  BaseSymbol* the_obj )
   : my_name( the_name, BASE_SHARED_SHMINFO ),
     my_objType( the_type ),
     my_type( the_ev ),
     my_object( the_obj )
{}

//------------------------------------------------------------------------------
UTLObjectRefRec::~UTLObjectRefRec( void )
{
   if( !my_object.IsNull() )
   {
      my_object->setObjectRefPosition( 0 );
      SharedMemory::lock shmLock;
      my_object->Destruct();
   }

   if( !my_name.IsNull() ) my_name.free();
   my_object.SetNull();
   my_objType = 0;
   my_type    = EV_NOTHING;
}

//------------------------------------------------------------------------------
const char* UTLObjectRefRec::typeName( void ) const
{
   return getObjectTypeNameFrom( my_objType );
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefRec::object( unsigned    the_type,
                                     unsigned    the_position,
                                     bool        the_error,
                                     BaseSymbol* the_object )
{
   if( !my_object.IsNull() )
   {
      if( the_type && ( the_type != my_objType ))
      {
         if( the_error )
             utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Invalid Object type");
         my_object.SetNull();
         return NULL;
      }

      return my_object.dref();
   }

   ev_type type = the_type ? getObjectEvTypeFrom( the_type ) : EV_NOTHING;
   my_object = ( the_object ? the_object : TR_FindSymbol( my_name, type ));
   unsigned ii = 1;
   unsigned num = getMaxEvTypePerObjectAccess();
   while( my_object.IsNull() && the_type && ( ii < num ))
   {
      type = getObjectEvTypeFrom( the_type, ii );
      my_object = TR_FindSymbol( my_name, type );
      ++ii;
   }

   if( my_object.IsNull() )
   {
      if( the_error )
          utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Object not found");
      return NULL;
   }

   // So has not yet update my_type.
   if( my_type == EV_NOTHING ) my_type = my_object->GetType();
   if( !the_type || !my_objType ) my_objType = getObjectTypeFrom( my_type );

   // So request a type, the first instantiate is the same, but the symbol's
   // type are not.
   // If no ObjectAccess type was found, return NULL
   if( !my_objType || (the_type && (( the_type != my_objType ) || ( my_type != type ))))
   {
      if( the_error )
          utl_SVReportError(UTL_ERR_TYPE_MISMATCH, "Invalid Object type");
      my_object.SetNull();
      return NULL;
   }

   if( !my_object.IsNull() ) my_object->setObjectRefPosition( the_position );
   return my_object.dref();
}

//------------------------------------------------------------------------------
void UTLObjectRefRec::setNull( void )
{
   if( !my_object.IsNull() ) my_object->setObjectRefPosition( 0 );
   my_object.SetNull();
   my_objType = 0;
   my_type    = EV_NOTHING;
}

//------------------------------------------------------------------------------
void UTLObjectRefRec::setName( const char* the_name )
{
   if( the_name && the_name[0] )
      my_name.strcpy( the_name, BASE_SHARED_SHMINFO );
   else
      my_name.free();
}

//==============================================================================
UTLObjectRefArray::UTLObjectRefArray( void )
   : utl_ObjectRefInitialized( false ),
     utl_ObjectRefLength( 1 ),
     utl_ObjectRefRecords( BASE_SHARED_SHMINFO, 10, 0 ),
     utl_ObjectRefObjects( BASE_SHARED_SHMINFO, ( intptr_t )0, 10 ),
     utl_ObjectRefEmpty( BASE_SHARED_SHMINFO, 1, 10 ),
     utl_ObjectRefTotal( 1 ),
     utl_ObjectRefPositions( BASE_SHARED_SHMINFO, 0, 10 ),
     utl_ObjectRefNameChanges( BASE_SHARED_SHMINFO, 0, 10 ),
     utl_ObjectRefOldNames( BASE_SHMINFO, 10, 0 ),
     utl_ObjectRefNumNames( 0 ),
     utl_ObjectRefPosNames( BASE_SHARED_SHMINFO, -1, 10 )
{
   utl_ObjectRefRecords[0]   = new(BASE_SHARED_SHMINFO) UTLObjectRefRec;
   utl_ObjectRefObjects[0]   = 0;
   utl_ObjectRefPositions[0] = 0;
}

//------------------------------------------------------------------------------
UTLObjectRefArray::~UTLObjectRefArray( void )
{
   utl_ObjectRefInitialized = false;
   for( int ii = ( utl_ObjectRefTotal - 1 ); ii >= 0; --ii ) destroy( ii );

   utl_ObjectRefRecords.Zap();
   utl_ObjectRefObjects.Memory_Destroy();

   utl_ObjectRefEmpty.Memory_Destroy();
   utl_ObjectRefPositions.Memory_Destroy();

   utl_ObjectRefLength   = 0;
   utl_ObjectRefTotal    = 0;
  
   if( ev_i_am_ghost ) 
       utl_ObjectRefMap().clear();

   clearNameChanges();
}

//------------------------------------------------------------------------------
void UTLObjectRefArray::clearNameChanges( void )
{
   utl_ObjectRefNameChanges.Memory_Destroy();
   utl_ObjectRefPosNames.Memory_Destroy();

   for( int ii = ( utl_ObjectRefNumNames - 1 ); ii >= 0; --ii )
   {
      if( !utl_ObjectRefOldNames[ii].IsNull() ) utl_ObjectRefOldNames[ii]->free();
      utl_ObjectRefOldNames.Zap( ii );
   }
   utl_ObjectRefOldNames.Zap();

   utl_ObjectRefNumNames = 0;
}

//------------------------------------------------------------------------------
void UTLObjectRefArray::setProgramLoaded( const bool the_value )
{
   utl_ObjectRefInitialized = the_value;

   void updateUTLObjectAccessor( UTLObjectRefArray* );
   if( ev_i_am_ghost ) updateUTLObjectAccessor( this );
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::notifyDelete( const char* the_name  )
{
   return notifyDelete( positionLookup( the_name ));
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::notifyDelete( unsigned the_position  )
{
   UTLObjectRefRec* rec = obtain( the_position );
   if( rec  )
   {
      utl_ObjectRefObjects[the_position] = 0;
      rec->setNull();
      return true;
   }
   return false;
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::getIndex( const char* the_name, unsigned the_type )
{
   return( getPosition( the_name, the_type, true ));
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::findIndex( const char* the_name, unsigned the_type )
{
   return( getPosition( the_name, the_type, false ));
}

//------------------------------------------------------------------------------
const char* UTLObjectRefArray::getName( unsigned the_position ) const
{
   const UTLObjectRefRec* rec = obtain( the_position );
   if (rec) {
      BaseSymbol *obj = rec->getObject();
      return (obj ? obj->GetDisplayName() : rec->name());
   }

   return "UTL_VOID";
}
//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::getType( unsigned the_position )
{
   return typeInfo( the_position, true );
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::findType( unsigned the_position )
{
   return typeInfo( the_position, false );
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::getType( const char* the_name )
{
   return typeInfo( positionLookup( the_name, 0, true ), true );
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::findType( const char* the_name )
{
   return typeInfo( positionLookup( the_name, 0, true ), false );
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefArray::getObject( unsigned the_position, unsigned the_type )
{
   if( ev_i_am_ghost )
   {
      BaseSymbol* obj = ( BaseSymbol* )utl_ObjectRefObjects[the_position];
      if( obj && !the_type )  return(( BaseSymbol* )obj );
   }

   return object( the_position, the_type, true );
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefArray::findObject( unsigned the_position, unsigned the_type )
{
   if( ev_i_am_ghost )
   {
      BaseSymbol* obj = ( BaseSymbol* )utl_ObjectRefObjects[the_position];
      if( obj && !the_type )  return(( BaseSymbol* )obj );
   }

   return object( the_position, the_type, false );
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefArray::getObject( const char* the_name, unsigned the_type )
{
   return getObject( positionLookup( the_name, the_type, true ), the_type );
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefArray::findObject( const char* the_name, unsigned the_type )
{
   return findObject( positionLookup( the_name, the_type, true ), the_type );
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::createObject( const char* the_name,
                                          unsigned the_type,
                                          ev_type the_ev_type )
{
   unsigned    loc = 0;
   unsigned    pos = posNlocLookup( the_name, loc, the_type, true );
   BaseSymbol* obj = object( pos, the_type, false );

   if( obj ) return pos;
   const char* name = the_name;
   if( strstr( the_name, ANONYMOUS_PREFIX )) name = NULL;

   ev_type type = (( the_ev_type == EV_NOTHING )
                   ? getObjectEvTypeFrom( the_type )
                   : the_ev_type );
   SharedMemory::lock shmLock;
   obj = ObjectProcess::creatingObject( name, type );
   if( obj == NULL ) return pos;

   // Set flag to indicate that the object was created by ObjectAccessor
   obj->SetCreatedByObjectAccessor();

   if( name != the_name ) modifyName( pos, loc, obj->GetFullName() );
   object( pos, the_type, false, obj );
   return pos;
}
//------------------------------------------------------------------------------
bool UTLObjectRefArray::remove( unsigned the_position )
{
   UTLObjectRefRec* tmp = obtain( the_position );
   if( tmp == NULL ) return true;
   
   UTLObjectRefRec* rec = remove( the_position, locationLookup( tmp->name() ));
   if( rec )
   {
      delete rec;
      return true;
   }

   return false;
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::modify( unsigned the_position, const char* the_name )
{
   return modifyName( the_position, locationLookup( the_position ), the_name );
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::insertName( unsigned the_position, const char* the_name,
                                    unsigned the_type,     bool        the_create,
                                    bool     the_empty,    ev_type     the_ev_type )
{
   if( the_position == 0 ) return true;  // UTL_VOID, should be ignored

   if( the_empty )
   {
      ++utl_ObjectRefLength;
      unsigned empty = ( utl_ObjectRefLength - utl_ObjectRefTotal ) - 1;
      utl_ObjectRefEmpty[empty] = the_position;
      return true;
   }

   BaseSymbol* obj = NULL;
   ev_type    type = EV_NOTHING;
   bool    objLkup = true;
   if( the_create )
   {
      const char* name = the_name;
      if( strstr( the_name, ANONYMOUS_PREFIX )) name = NULL;
      type    = (( the_ev_type == EV_NOTHING )
                 ? getObjectEvTypeFrom( the_type ) 
                 : the_ev_type );
      SharedMemory::lock shmLock;
      obj     = ObjectProcess::creatingObject( name, type );
      objLkup = false;

      if( obj )
      {
         obj->setObjectRefPosition( the_position );
         the_name = obj->GetFullName();
      }
   }

   UTLObjectRefRec* rec =  new(BASE_SHARED_SHMINFO) UTLObjectRefRec( the_name,
                                                                     the_type,
                                                                     type,
                                                                     obj );
   if( rec == NULL ) return false;
   utl_ObjectRefRecords[the_position] = rec;
   utl_ObjectRefMap().insert( map_type::value_type(the_name, the_position) );
   utl_ObjectRefMap()[ the_name ] = the_position;;

   unsigned loc = utl_ObjectRefTotal;
   utl_ObjectRefPositions[loc] = the_position;
   ++utl_ObjectRefTotal;
   ++utl_ObjectRefLength;

   if( objLkup ) obj = rec->object( the_type, the_position, false );
   if( ev_i_am_ghost ) utl_ObjectRefObjects[the_position] = reinterpret_cast<intptr_t>(obj);
   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: the position to the Object Reference Array.
// PURPOSE: The function looks up the name given using binary search on the name
//          sorted position array.  If the name is not found and if request to
//          create, the
unsigned UTLObjectRefArray::positionLookup( const char* the_name,
                                            unsigned    the_type,
                                            bool        the_create )
{
   unsigned loc = 0;
   return posNlocLookup( the_name, loc, the_type, the_create );
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::posNlocLookup( const char* the_name,
                                           unsigned&   the_location,
                                           unsigned    the_type,
                                           bool        the_create )
{
   the_location = 0;
   if( !the_name || !the_name[0] ) return 0;

   if( ev_i_am_ghost )
   {
      unsigned pos = posNloc4Evtc( the_name, the_location );
      if( pos ) return pos;
   }

   unsigned mid = ( utl_ObjectRefTotal / 2 );
   unsigned beg = 0;
   unsigned end = utl_ObjectRefTotal;
   while(( beg < mid ) && ( mid < end ) && (( end - beg ) > 1 ))
   {
      unsigned pos = utl_ObjectRefPositions[mid];
      UTLObjectRefRec* rec = obtain( pos );
      if( rec )
      {
         int result = strcmp( rec->nameSafe(), the_name );

         if( result > 0 )
            end = mid;
         else if( result < 0 )
            beg = mid;
         else  // found the name, since result is zero
         {
            the_location = mid;
            return pos;
         }
      }
      mid = beg + (( end - beg ) / 2 );
   }

   if( !the_create ) return 0;

   unsigned pos = 0;
   if( utl_ObjectRefTotal < utl_ObjectRefLength ) 
   {
      unsigned empty = ( utl_ObjectRefLength - utl_ObjectRefTotal ) - 1;;
      pos = utl_ObjectRefEmpty[empty];
      utl_ObjectRefEmpty[empty] = 0;
   }
   else
   {
      pos = utl_ObjectRefLength;
      ++utl_ObjectRefLength;
   }

   utl_ObjectRefRecords[pos] = new(BASE_SHARED_SHMINFO) UTLObjectRefRec( the_name, the_type );

   if( ev_i_am_ghost )
       utl_ObjectRefMap()[ the_name ] = pos;
   else if( utl_ObjectRefPosNames[pos] < 0 )
   {
      utl_ObjectRefPosNames[pos] = utl_ObjectRefNumNames;
      utl_ObjectRefNameChanges[utl_ObjectRefNumNames] = pos;
      ++utl_ObjectRefNumNames;
   }

   ++mid;
   for( unsigned ii = utl_ObjectRefTotal - 1; ii >= mid; --ii )
      utl_ObjectRefPositions[ii+1] = utl_ObjectRefPositions[ii];

   utl_ObjectRefPositions[mid] = pos;
   ++utl_ObjectRefTotal;

   the_location = mid;
   return pos;
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::updateNameMap( const char* the_old, const char* the_new,
                                       unsigned    the_position )
{
   if( ev_i_am_ghost )
   {
      map_type & utl_ObjectRefMapRef = utl_ObjectRefMap();
      if( the_old && the_old[0] )
      {
         utl_ObjectRefMapRef.erase(the_old);
      }
      
      if( the_new && the_new[0] )
         utl_ObjectRefMapRef[ the_new ] = the_position;
      return true;
   }

   if( utl_ObjectRefPosNames[the_position] >= 0 ) return true;

   if( the_old && the_old[0] )
   {
      if( utl_ObjectRefOldNames[utl_ObjectRefNumNames].IsNull() )
         utl_ObjectRefOldNames[utl_ObjectRefNumNames].malloc( sizeof( sm_chrptr ),
                                                              BASE_SHMINFO );
      utl_ObjectRefOldNames[utl_ObjectRefNumNames]->strcpy( the_old, BASE_SHMINFO );
   }

   utl_ObjectRefPosNames[the_position] = utl_ObjectRefNumNames;
   utl_ObjectRefNameChanges[utl_ObjectRefNumNames] = the_position;
   ++utl_ObjectRefNumNames;

   return true;
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::posNloc4Evtc( const char* the_name,
                                          unsigned&   the_location )
{
   // Assumption that the name is not NULL or EMPTY.
   if( utl_ObjectRefNumNames )
   {
      for( int ii = 0; ii < utl_ObjectRefNumNames; ++ii )
      {
         int         pos  = utl_ObjectRefNameChanges[ii];
         const char* name = NULL;
         UTLObjectRefRec* rec = obtain( pos );
         if( rec ) name = rec->name();

         updateNameMap( ( utl_ObjectRefOldNames[ii].IsNull()
                          ? NULL
                          : utl_ObjectRefOldNames[ii]->GetString() ),
                        name, pos );
      }

      clearNameChanges();
   }

   map_type & utl_ObjectRefMapRef = utl_ObjectRefMap();
   unsigned pos = 0;
   auto it = utl_ObjectRefMapRef.find( the_name );

   if( it != utl_ObjectRefMapRef.end() ) return it->second;
   return 0;
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::locationLookup( const char* the_name ) const
{
   unsigned mid = ( utl_ObjectRefTotal / 2 );
   unsigned beg = 0;
   unsigned end = utl_ObjectRefTotal;
   while(( beg < mid ) && ( mid < end ) && (( end - beg ) > 1 ))
   {
      const UTLObjectRefRec* obj = obtain( utl_ObjectRefPositions[mid] );
      if( obj )
      {
         int result = strcmp( the_name, obj->nameSafe() );

         if( result < 0 )
            end = mid;
         else if( result > 0 )
            beg = mid;
         else  // found the name, since result is zero
            return mid;
      
         mid = beg + (( end - beg ) / 2 );
      }
   }

   return 0; // So the name is not found
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::locationLookup( unsigned the_position ) const
{
   const UTLObjectRefRec* rec = obtain( the_position );
   if( rec ) return locationLookup( rec->nameSafe() );
   return 0;
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::getPosition( const char* the_name, unsigned the_type,
                                         bool        the_error )
{
   unsigned pos = positionLookup( the_name, the_type, true );

   if( isLoaded() )
   {
      UTLObjectRefRec* obj = obtain( pos );
      if( obj && ( obj->object( the_type, pos, the_error ) == NULL ))
         return 0;  // No error report, make it UTL_VOID
   }

   return pos;
}

//------------------------------------------------------------------------------
unsigned UTLObjectRefArray::typeInfo( unsigned the_position, bool the_error )
{
   UTLObjectRefRec* obj = obtain( the_position );
   if( obj )
   {
      if( isLoaded() )
      {
         obj->object( 0, the_position, the_error );
         return obj->type();
      }

      if( the_error )
         utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Shared memory not initialized - Object not found");
   }

   return 0;
}

//------------------------------------------------------------------------------
BaseSymbol* UTLObjectRefArray::object( unsigned    the_position,
                                       unsigned    the_type,
                                       bool        the_error,
                                       BaseSymbol* the_object )
{
   UTLObjectRefRec* rec = obtain( the_position );
   if( rec )
   {
      SharedMemory::lock shmLock;
      BaseSymbol* obj = rec->object( the_type, the_position, the_error, the_object );
      if( ev_i_am_ghost ) utl_ObjectRefObjects[the_position] = reinterpret_cast<intptr_t>(obj);
      return obj;
   }

   if( the_error )
       utl_SVReportError(UTL_ERR_OBJECT_NOT_FOUND, "Object not found");

   return NULL;
}

//------------------------------------------------------------------------------
void UTLObjectRefArray::destroy( unsigned the_position )
{
   UTLObjectRefRec* killed = obtain( the_position );
   if( killed )
   {
      delete killed;
      utl_ObjectRefObjects[the_position] = 0;
      utl_ObjectRefRecords.Zap( the_position );
   }
}

//------------------------------------------------------------------------------
UTLObjectRefRec* UTLObjectRefArray::obtain( unsigned the_position )
{
   if( within( the_position )) return utl_ObjectRefRecords[the_position].dref();
   return NULL;
}

//------------------------------------------------------------------------------
const UTLObjectRefRec* UTLObjectRefArray::obtain( unsigned the_position ) const
{
   if( within( the_position )) return utl_ObjectRefRecords[the_position].dref();
   return NULL;
}


//------------------------------------------------------------------------------
// RETURNS: the Object Reference Record at the position
// PURPOSE: When record is removed from the Object Reference Array, the element
//          in that position will be emptied, the position value will be added
//          to the Empty Array.  The Name-Sorted-Position array will be squeezed
//          at the location given.  The total object will be decrement.
UTLObjectRefRec* UTLObjectRefArray::remove( unsigned the_position,
                                            unsigned the_location )
{
   if( the_position == 0 ) return NULL;
   if( the_location == 0 ) return NULL;

   UTLObjectRefRec* object = obtain( the_position );
   utl_ObjectRefRecords.Zap( the_position );
   utl_ObjectRefObjects[the_position] = 0;
   --utl_ObjectRefTotal;

   updateNameMap( object ? object->name() : NULL, NULL, the_position );

   unsigned empty = ( utl_ObjectRefLength - utl_ObjectRefTotal ) - 1;
   utl_ObjectRefEmpty[empty] = the_position;

   for( unsigned ii = the_location; ii < utl_ObjectRefTotal; ++ii )
      utl_ObjectRefPositions[ii] = utl_ObjectRefPositions[ii+1];
   utl_ObjectRefPositions[utl_ObjectRefTotal] = 0;

   return object;
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::modifyName( unsigned    the_position,
                                    unsigned    the_location,
                                    const char* the_name )
{
   UTLObjectRefRec* rec = obtain( the_position );
   if( rec == NULL ) return false;

   const char* prev = rec->nameSafe();
   int result = strcmp( the_name, prev );
   if( result == 0 ) return true; // do nothing, same name, no modification

   updateNameMap( prev, the_name, the_position );

   rec->setName( the_name );

   if( result < 0 )
   {
      unsigned loc = the_location - 1;
      while( loc > 0 )
      {
         rec = obtain( utl_ObjectRefPositions[loc] );
         if( rec )
            if( strcmp( the_name, rec->nameSafe() ) < 0 )
            {
               utl_ObjectRefPositions[loc+1] = utl_ObjectRefPositions[loc];
               utl_ObjectRefPositions[loc]   = the_position;
            }
            else
            {
               return true;
            }
         --loc;
      }

      return true;
   }

   unsigned loc = the_location + 1;
   while( loc < utl_ObjectRefTotal )
   {
      rec = obtain( utl_ObjectRefPositions[loc] );
      if( rec )
         if( strcmp( rec->nameSafe(), the_name ) < 0 )
         {
            utl_ObjectRefPositions[loc-1] = utl_ObjectRefPositions[loc];
            utl_ObjectRefPositions[loc]   = the_position;
         }
         else
         {
            return true;
         }
      ++loc;
   }

   return true;
}

//------------------------------------------------------------------------------
bool UTLObjectRefArray::objectHasTypeConflict(const char *name, unsigned the_type) const
{
   if (name != NULL) 
   {
      BaseSymbol *obj = TR_FindSymbol(name);
      if (obj != NULL)
      {
         ev_type env_type = getObjectEvTypeFrom(the_type);
         if (obj -> GetType() != env_type)		// should catch mismatched types and unsupported types
            return true;
      }
   }
   return false;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTLObjectRefRec::DebugDump( FILE* the_file, int ) const
{
   if( !the_file ) return;

   fprintf( the_file, "[0x,%p,%s],%s,", nameSafe(), nameSafe(), typeName() );
   if( !my_object.IsNull() )
      fprintf( the_file, "0x%p,%s", my_object.dref(), my_object->Id() );
}

//------------------------------------------------------------------------------
void UTLObjectRefRec::DebugDump( ostream& os ) const
{
   os << "[" << setw( 2 + (sizeof(char*) << 1) ) << nameSafe() << dec
      << "," << nameSafe() << "],"
      << typeName() << ",";

   if( !my_object.IsNull() )
      os << setw( 2 + (sizeof(BaseSymbol*) << 1) ) << my_object.dref()
         << dec << "," << my_object->Id();
}

//------------------------------------------------------------------------------
void UTLObjectRefArray::DebugDump( FILE* the_file, int the_indent ) const
{
   if( !the_file ) return;

   const char* indent = Indent( the_indent );
   if( indent == NULL ) indent = "";
   fprintf( the_file, "%sProgramLoaded:  %s\n", indent,
            ( utl_ObjectRefInitialized ? "Yes" : "No" ));

   if( utl_ObjectRefLength > utl_ObjectRefTotal )
   {
      unsigned total = ( utl_ObjectRefLength - utl_ObjectRefTotal ) - 1;

      fprintf( the_file, "%sTotal Empties:  %3d [%3d", indent,
               utl_ObjectRefLength - utl_ObjectRefTotal,
               utl_ObjectRefEmpty[total] );

      for( unsigned ii = total - 1; ii < total; --ii )
            fprintf( the_file, ", %3d", utl_ObjectRefEmpty[ii] );
      fprintf( the_file, "]\n" );
   }

   fprintf( the_file, "%sTotal Objects:  %3d (Length<%d>)\n", indent,
            utl_ObjectRefTotal, utl_ObjectRefLength );

   for( int ii = 1; ii < utl_ObjectRefTotal; ++ii )
   {
      unsigned pos = utl_ObjectRefPositions[ii];
      fprintf( the_file, "%s%3d) [%3d]:", indent, ii, pos );
      const UTLObjectRefRec* rec = obtain( pos );
      if( rec ) rec->DebugDump( the_file, 0 );
      fprintf( the_file, "\n" );
   }

   if( utl_ObjectRefNumNames )
   {
      fprintf( the_file, "%sName Changes:   %d\n", indent, utl_ObjectRefNumNames );
      for( unsigned ii = 0; ii < utl_ObjectRefNumNames; ++ii )
         fprintf( the_file, "%s%3d) [%3d]: %s\n", indent, ii+1,
                  utl_ObjectRefNameChanges[ii],
                  ( utl_ObjectRefOldNames[ii].IsNull()
                    ? ""
                    : utl_ObjectRefOldNames[ii]->GetStringSafe() ));
   }

   if( !ev_i_am_ghost ) return;
   map_type & utl_ObjectRefMapRef = utl_ObjectRefMap();
   if( utl_ObjectRefMapRef.size() )
   {
      fprintf( the_file, "%sTotal NameMap:  %3zd\n", indent,
               utl_ObjectRefMapRef.size() );
      unsigned ii = 1;
      for( auto it = utl_ObjectRefMapRef.begin();
           it != utl_ObjectRefMapRef.end(); ++it, ++ii )
      {
         BaseSymbol* obj = ( BaseSymbol* )utl_ObjectRefObjects[it->second];
         fprintf( the_file, "%s%3d) [%3d]: %s,", indent, ii, it->second,
                  it->first.c_str() );
         if( obj )
            fprintf( the_file, "%p,%s", obj, obj->Id() );
         fprintf( the_file, "\n"  );
      }
   }
}

//------------------------------------------------------------------------------
void UTLObjectRefArray::DebugDump( ostream& os, int the_indent ) const
{
   const char* indent = Indent( the_indent );
   if( indent == NULL ) indent = "";
   os << indent << "ProgramLoaded:  "
      << ( utl_ObjectRefInitialized ? "Yes" : "No" )
      << endl;

   if( utl_ObjectRefLength > utl_ObjectRefTotal )
   {
      unsigned total = ( utl_ObjectRefLength - utl_ObjectRefTotal ) - 1;

      os << indent << "Total Empties:  " << setw( 3 )
         << ( utl_ObjectRefLength - utl_ObjectRefTotal )
         << " [" << setw( 3 ) << utl_ObjectRefEmpty[total];

      for( unsigned ii = total - 1; ii < total; --ii )
         os << ", " << setw( 3 ) << utl_ObjectRefEmpty[ii];
      os << "]" << endl;
   }

   os << indent << "Total Objects:  " << setw( 3 ) << utl_ObjectRefTotal
      << " (Length<" << utl_ObjectRefLength << ">)" << endl;

   for( int ii = 1; ii < utl_ObjectRefTotal; ++ii )
   {
      unsigned pos = utl_ObjectRefPositions[ii];
      os << indent << setw( 3 ) << ii << ") [" << setw( 3 ) << pos << "]:";
      const UTLObjectRefRec* rec = obtain( pos );
      if( rec ) rec->DebugDump( os );
      os << endl;
   }

   if( utl_ObjectRefNumNames )
   {
      os << indent << "Name Changes:   " << utl_ObjectRefNumNames << endl;
      for( unsigned ii = 0; ii < utl_ObjectRefNumNames; ++ii )
         os << indent << setw( 3 ) << ( ii + 1 ) << ") ["
            << utl_ObjectRefNameChanges[ii] << "]: "
         << utl_ObjectRefOldNames[ii]->GetStringSafe() << endl;
   }

   if( !ev_i_am_ghost ) return;
   map_type & utl_ObjectRefMapRef = utl_ObjectRefMap();
   if( utl_ObjectRefMapRef.size() )
   {
      os << indent << "Total NameMap:  " << setw( 3 ) << utl_ObjectRefMapRef.size()
         << endl;
      unsigned ii = 1;
      for( auto it = utl_ObjectRefMapRef.begin();
           it != utl_ObjectRefMapRef.end(); ++it, ++ii )
      {
         BaseSymbol* obj = ( BaseSymbol* )utl_ObjectRefObjects[it->second];
         os << indent << setw( 3 ) << ii << ") [" << setw( 3 ) << it->second
            << "]: " << it->first.c_str() << ",";
         if( obj )
            os << setw( 2 + (sizeof(BaseSymbol*) << 1) ) << obj << dec << "," << obj->Id();
         os << endl;
      }
   }
}

//==============================================================================
