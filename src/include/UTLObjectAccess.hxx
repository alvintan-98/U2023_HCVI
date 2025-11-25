////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      UTLObjectAccess.hxx
// Created:     Sep 17, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/17       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/UTLObjects/UTLObjectAccess.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTLOBJECTACCESS_HXX)
#define UTLOBJECTACCESS_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <sm_chrptr.hxx>
#include <mtplib/ev_type.h>
#include "BaseSharedObject.hxx"
#include "pointer_typedefs.hxx"
// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class BaseSymbol;
class BaseSharedObject;

//------------------------------------------------------------------------------
class UTLObjectRefRec : public BaseSharedObject
{
   public:
      UTLObjectRefRec( const char* the_name = 0,
                       unsigned    the_type = 0,
                       ev_type     the_ev   = (ev_type)EV_NOTHING,
                       BaseSymbol* the_obj  = NULL );
      ~UTLObjectRefRec( void );

      // The function returns the name of the Object Reference Record.
      inline const char* name( void ) const { return my_name; }
      inline const char* nameSafe( void ) const { return my_name.GetStringSafe(); }

      // The function returns the name of the Object Reference Record
      inline unsigned type( void ) const { return my_objType; }
      inline ev_type  evType( void ) const { return my_type; }
      const char* typeName( void ) const;

      // The function return the object of the Object Reference Record.  If the
      // object is not found yet (i.e. NULL), the function will lookup the
      // BaseSymbol object.  The function will throw an error if and only if the
      // error is true.
      BaseSymbol* object( unsigned    the_type     = 0,
                          unsigned    the_position = 0,
                          bool        the_error    = false,
                          BaseSymbol* the_object   = NULL );
      BaseSymbol* getObject() const { return my_object.dref(); }

      // The function will set both the object to NULL, and the type to OBJ_NO_TYPE
      void setNull( void );

      // The function will change the name to the name given
      void setName( const char* the_name );

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;
      void DebugDump( std::ostream& os ) const;

   protected:
      UTLObjectRefRec( const UTLObjectRefRec& );

   private:
      sm_chrptr   my_name;     // name of the object access to be lookup
      unsigned    my_objType;  // type of the object access to be lookup
      ev_type     my_type;     // type of the ev_type to be lookup

      // pointer to the BaseSymbol object.  Reason for using a pointer instead
      // of shmptr is for quick access.  The assumption is that only evtc
      // process really access the pointer.  The other process will only check
      // or set to NULL.
      BaseSymbolPtr my_object;
};

//------------------------------------------------------------------------------
class UTLObjectRefArray : public BaseSharedObject
{
   public:
      UTLObjectRefArray( void );
      ~UTLObjectRefArray( void );

      // The function will mark the Object Reference Records of the name given
      // as the Object has been deleted from enVision session.
      bool notifyDelete( const char* the_name );

      // The function will mark the Object Reference Records at the position
      // given as the Object has been deleted from enVision session.
      bool notifyDelete( unsigned the_position );

      // The function returns the index to the Object Reference Array for
      // the name given.  Once the enVision session is up and running, if the
      // object within the Object Reference Record is not found, 'get' function
      // will throw an error, where as 'find' function will just set to NULL.
      unsigned getIndex( const char* the_name, unsigned the_type = 0 );
      unsigned findIndex( const char* the_name, unsigned the_type = 0 );

      // The function returns the name of the Object Reference Records at the
      // position given.  If the position given is invalid, "UTL_VOID" is
      // returned.
      const char* getName( unsigned the_position ) const;
      // The function returns the type to the Object Reference Records of the
      // name given.  Once the enVision session is up and running, if the object
      // is not found, 'get' function will throw an error, where as 'find'
      // function will returns OBJ_NO_TYPE.
      unsigned getType( const char* the_name );
      unsigned findType( const char* the_name );

      // The function returns the type of the Object Reference Records at the
      // position given.  If the position given is invalid, OBJ_NO_TYPE is
      // returned.  Once the enVision session is up and running, if the object
      // is not found, 'get' function will throw an error, where as 'find'
      // function will returns OBJ_NO_TYPE.
      unsigned getType( unsigned the_position );
      unsigned findType( unsigned the_position );

      // The function returns the object pointer of the Object Reference Records
      // of the name given.  Once the enVision session is up and running, if the
      // object is not found, 'get' function will throw an error, where as 'find'
      // function will returns OBJ_NO_TYPE.
      BaseSymbol* getObject( const char* the_name, unsigned the_type = 0 );
      BaseSymbol* findObject( const char* the_name, unsigned the_type = 0 );

      // The function returns the object pointer of the Object Reference Records
      // at the position given.  If the position given is invalid, OBJ_NO_TYPE is
      // returned.  Once the enVision session is up and running, if the object
      // is not found, 'get' function will throw an error, where as 'find'
      // function will returns OBJ_NO_TYPE.
      BaseSymbol* getObject( unsigned the_position, unsigned the_type = 0 );
      BaseSymbol* findObject( unsigned the_position, unsigned the_type = 0 );

      unsigned createObject( const char* the_name, unsigned the_type = 0,
                             ev_type the_ev_type = EV_NOTHING );
      bool remove( unsigned the_position );

      bool modify( unsigned the_position, const char* the_name );

      void setProgramLoaded( const bool the_value = true );
      inline bool isLoaded( void ) const;

      // The function is for those global object access created while enVision's
      // shared memory has not yet been initialized.  This should be done only
      // when the array is still empty.
      bool insertName( unsigned the_index, const char* the_name,
                       unsigned the_type, bool the_create, bool the_empty,
                       ev_type the_ev_type = EV_NOTHING );

      void DebugDump( FILE* the_file = stderr, int the_indent = 0 ) const;
      void DebugDump( std::ostream& os, int the_indent = 0 ) const;

      bool objectHasTypeConflict(const char *name, unsigned the_type = 0) const;
   private:
      inline bool within( unsigned the_position ) const;

      // The function return the position to the Object Reference Array when the
      // name given is found.  On the other hand, if request to create, the
      // object will be created, and the position to that newly created record
      // will be returned.  Otherwise, zero is return indicating the name given
      // is not found.
      unsigned positionLookup( const char* the_name,
                               unsigned    the_type   = 0,
                               bool        the_create = false );

      // Same functionality as positionLookup, but also return the location of
      // the sorted position array.
      unsigned posNlocLookup( const char* the_name,
                              unsigned&   the_location,
                              unsigned    the_type     = 0,
                              bool        the_create   = false );

      // The function return the index of the sorted position array.  This is
      // the index to the utl_ObjectRefPositions, not the position of the Object
      // Reference Array.
      unsigned locationLookup( const char* the_name ) const;

      // The function return the index of the sorted position array, where the
      // value of that location is the_position.
      unsigned locationLookup( unsigned the_position ) const;

      // The function return the position to the Object Reference Array of the
      // name given.  If the name is not found, the name will be added to the
      // Object Reference Array, and the pointer to the Object in the Object
      // Reference Record will be set to NULL.
      unsigned getPosition( const char* the_name, unsigned the_type,
                            bool        the_find );
      unsigned typeInfo( unsigned the_position, bool the_find );
      BaseSymbol* object( unsigned the_position, unsigned    the_type,
                          bool     the_find,     BaseSymbol* the_object = NULL );

      void destroy( unsigned the_position );
      UTLObjectRefRec*       obtain( unsigned the_position );
      const UTLObjectRefRec* obtain( unsigned the_position ) const;
      UTLObjectRefRec* remove( unsigned the_position, unsigned the_location  );

      bool modifyName( unsigned    the_position, unsigned the_location,
                       const char* the_name );

      unsigned posNloc4Evtc( const char* the_name,
                             unsigned&   the_location );
      bool updateNameMap( const char* the_old, const char* the_new,
                          unsigned    the_position );
      void clearNameChanges( void );

      // ------------------------------------------------------------
      // An indication that the enVision session has been loaded.
      bool                             utl_ObjectRefInitialized;

      // A total length of the Records, including the empty element
      unsigned                         utl_ObjectRefLength;

      // An array of records, with first element as UTL_VOID object (zero
      // index).  When element ii is remove, that element ii will be NULL out.
      // The corresponding Empty array will be set to true for quick access to
      // the first empty element.
      BaseSharedShm1D<UTLObjectRefRec> utl_ObjectRefRecords;
      IntPtrArray                      utl_ObjectRefObjects;

      // A stack of empty index position for the Object Reference Records.
      IntArray                         utl_ObjectRefEmpty;

      // A total valid elements, excluding empty element.
      unsigned                         utl_ObjectRefTotal;

      // An array of index positions to the non-empty Records
      // (utl_ObjectRefRecords), sorted by name, for a quick accessing to the
      // Records.
      IntArray                         utl_ObjectRefPositions;

      // To co-ordinate with virtual map array, so the map array can change the
      // name.
      IntArray                         utl_ObjectRefNameChanges;
      Shm1D<sm_chrptr>                 utl_ObjectRefOldNames;
      unsigned                         utl_ObjectRefNumNames;
      IntArray                         utl_ObjectRefPosNames;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline bool UTLObjectRefArray::isLoaded( void ) const
{
   return utl_ObjectRefInitialized;
}

//------------------------------------------------------------------------------
inline bool UTLObjectRefArray::within( unsigned the_position ) const
{
   return(( 0 < the_position ) && ( the_position < utl_ObjectRefLength ));
}

//------------------------------------------------------------------------------

#endif // UTLOBJECTACCESS_HXX
