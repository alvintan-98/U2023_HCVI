////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 9-17-93 VG
// This is the base class for an array of pointers to "things". To make it really
// useful, it has to be derived, so that a specific type "thing" can be created and
// destroyed by the array. This class will contain the "thing" independent services.
// 

#ifndef _POINTER_BASE_
#define _POINTER_BASE_

#ifndef DO_SAUILIB
#include <mtplib/ev_iostream.hxx>
#else
#include <SaUi_Utility.hxx>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

class pointer_base
{
   private:
    int last_used;        // index of the last non-NULL index
    int number_valid;     // number of non-NULL entries

    virtual int grow_array ( int needed_size );  // request array resize, all
        // internal statistics are not updated

  protected : 

    void **void_ptr;      // array of pointers
    int void_ptr_length;  // length of pointer array
    int grow_by;          // resize increment

    virtual void calculate_internals(); // gen last, and # valid

    virtual void swap_index ( int index1, int index2 );  // swap pointers

    virtual void clear_index ( int at_index );  // disappears "at_index" and doesnt
          // make any index adjustments. Old contents if not NULL are overwritten.

    virtual void remove_index ( int at_index );  // disappears "at_index" and adjusts
          // all following entries up one index. 

    virtual void set_index ( int at_index, void* pointer = NULL );  // replaces 
          // "at_index" with the passed pointer, old contents is overwritten (lost)
          // It will resize the array only if at_index > length of the array.

    virtual int contract_array();  // get rid of empties at the end of the array
        // if possible, returns True if it succeeded.
 
    virtual void compress_array();  // readjusts indexes so there are no NULLs. 
        // will adjust #valid, last used variables, if necessary.

    virtual int remove_duplicates(); // searches array for duplicate pointers
        // and removes duplicates if any are found, returns True if it found
        // any, then internal stats will be updated.

  public :

    pointer_base();  // constructor
      pointer_base( int the_increment );
    virtual ~pointer_base();  // destructor

    virtual void set_grow_size ( int increment = 5 ); // sets grow_by sizing

    virtual int get_array_length() const;  // returns pointer array size

    virtual int get_last() const;   // get last non-NULL pointer index

    virtual int get_grow_size() const;  // returns grow_by 

    virtual int get_non_null() const;   // returns number of non-null indexes

    virtual void invert_array();  // flips valid index smallest to largest.

    virtual int append_array ( pointer_base *append_array = NULL );  // append 
          // entire array at the end of the local array. 

    virtual int merge_array ( pointer_base *append_array, int start_index, 
       int end_index, int place_at );  // more options to merge two arrays

    virtual pointer_base *sub_array ( int from_index, int to_index ); // returns a 
         // subsection of the list, copies pointers values only.

    virtual void *get_index ( int at_index ); // returns void pointer for "at_index"
          // will not resize array, will return NULL is index outside of the array is
          // entered.

    virtual const void *get_index ( int at_index ) const; // returns void pointer for "at_index"
          // will not resize array, will return NULL is index outside of the array is
          // entered.

    virtual void insert_index ( int at_index, void* pointer = NULL ); // inserts 
          // pointer at index with the passed pointer moves following entries down 1
          // It may resize the array, if necessary. 

    virtual void move_index ( int at_index, int to_index );  // takes "at_index" and
          // it inserts it at "to_index", then the array is adjusted to fill holes.
          // and pushes all entries down by 1. Will resize array if necessary.

      // If the_duplicate is given, don't look for the same address in the array
      virtual void append_tail( void* the_ptr = NULL, int the_duplicate = 0 );

      // search the first empty slot and place in that slot, otherwise append
      // the tail.  If the_duplicate is given, don't look for same address in
      // the array
      virtual int  insert_at_empty( void* the_ptr = NULL, int the_duplicate = 0 );

      // replace the index with the_ptr given.  If the_duplicate is given, don't
      // look for same address in the array.  However, if no duplicate, will
      // return the found index and ignore the_index given.
      virtual int  insert_at( int the_index, void* the_ptr = NULL, int the_duplicate = 0 );

      // returns the pointer at index and null out that pointer as well.
      virtual void* get_N_null_out_index( int the_index );

      // Move all item starting from the_from till the last item in the array,
      // and put it in the head of the array.  Ex: Array of 5 items, and the
      // from is 2.  Then item 2 is at 0, 3 at 1, 4 at 2, 0 will be at 3, and 1
      // will be at 4 -- the from is the index of the array
      virtual void move_to_head_of_array( int the_from );

      // null out the pointer in the index given
      virtual void null_out_index( int the_index );
      virtual int  find_index( const void* the_ptr = NULL ) const;
      virtual void** get_void_ptr( void ) const;

      virtual void house_keep() {compress_array(); }

    virtual void DebugDump() const;  // view into internals

    virtual void do_sort ( int (*compar)(const void *, const void *, void*), void* sort ); // 7-10-02 VG
};

std::ostream& operator<<( std::ostream& os, const pointer_base& the_ptr );
std::ostream& operator<<( std::ostream& os, const pointer_base* the_ptr );

//------------------------------------------------------------------------------
// Create it for PointerQueu problem with the inline expansion
class pointer_queue
{
   public:
      pointer_queue( int the_increment = 5 );
      ~pointer_queue( void );

      void* pop( void );
      void  push( void* the_ptr );

      int                 get_head( void ) const   { return my_head; }
      int                 get_tail( void ) const   { return my_tail; }
      const pointer_base* ptr_keeper( void ) const { return my_queue; }

   private:
      void  not_enough_room_to_push( void );
      void  expand_queue( void );
      void  queuing( void* the_ptr );

      int           my_head;
      int           my_tail;
      pointer_base* my_queue;
}; // pointer_queue

//------------------------------------------------------------------------------
class SegmentedNode;  // In the pointer_base.cxx
class SegmentedList
{
   public:
      SegmentedList( int the_increment = 50 );
      ~SegmentedList( void );
      int   get_array_length( void ) const;
      int   get_non_null( void ) const;
      int   get_last( void ) const;

      SegmentedNode* get_head( void ) const { return my_head; }
      int   get_size( void ) const { return my_size; }
      int   total_nodes( void ) const { return my_nodes; }

   private:
      void destroy( void );

      int  calculate_node( int the_index ) const
            { return( my_size ? ( the_index / my_size ) : -1 ); }
      int  calculate_position( int the_index ) const
            { return( my_size ? ( the_index % my_size ) : -1 ); }
      int  validate_index( int the_index ) const
            { return(( 0 <= the_index ) && ( the_index < ( my_nodes * my_size ))); }

      SegmentedNode* my_head;
      SegmentedNode* my_tail;
      SegmentedNode* my_curr;
      int            my_pos_of_curr;
      int            my_size;    // size of each segmented node
      int            my_nodes;   // total nodes currently have
}; // class SegmentedList */

std::ostream& operator<<( std::ostream& os, const SegmentedList& the_list );
std::ostream& operator<<( std::ostream& os, const SegmentedList* the_list );

//------------------------------------------------------------------------------
// This template is identical with pointer_base with one exception -- it will
// call a delete when destructed -- so a new must be called before adding
// Also, no duplicate is allowed in here.
template<class T> class PointerKeeper
{
   public:
      // For DUP_ALLOW, NO_DELETE is imply and can't change the type either.
      enum DelType { NO_DELETE = 0, DELETE_PTR, DELETE_ARY, USING_FREE,
		     DUP_ALLOW };
      static const char* DelType_String( const DelType the_delete );

      PointerKeeper( DelType     the_delete    = DELETE_PTR,
                     const char* the_class     = NULL,
                     int         the_increment = 50 );
      PointerKeeper( const char* the_class, int the_increment = 50 );

      ~PointerKeeper( void );

      // Because no duplication is allowed, before adding any pointer, the
      // system will search the whole array for the same pointer address before
      // adding.  However, the user can over-write the search is the user knows
      // for sure there will be no duplicate pointer.
      int add_pointer_address( T* the_ptr, bool the_unique = false );
      int insert_pointer_address( int the_index, T* the_ptr, bool the_unique = false );
      int addto_pointer_address( int the_index, T* the_ptr, bool the_unique = false );

      T* get_pointer_address( int the_index );
      T* operator[]( int the_index );
      const T* get_pointer_address( int the_index ) const;
      const T* operator[]( int the_index ) const;

      int locate_pointer_address( const T* the_ptr ) const;

      int remove_pointer_address( int the_index );
      int remove_pointer_address( const T* the_ptr );
      int remove_all_pointers( void );

      int nullout_pointer_address( int the_index );
      int nullout_pointer_address( const T* the_ptr );
      int nullout_all_pointers( void );

      void        set_deltype( const DelType the_delete );
      DelType     get_deltype( void ) const { return my_delete;}
      const char* deltype_str( void ) const;
      const char* get_class_name( void ) const;

      int  total_pointer_address( void ) const;  // total non-null pointers
      int  get_last( void ) const;
      void DebugDump( void ) const;

      const pointer_base* ptr_keeper( void ) const;
//       const SegmentedList* ptr_keeper( void ) const;
      void pointer_sort ( int (*compar)(const void *, const void *, void*), void* sort ); // 7-10-02 VG

      // 2-6-2007 MEM
      void compress_pointer_address( void );

   private:
      int get_allocate_address( void ) const;   // get size of allocated array
      int validate_pointer_address( int the_index ) const;

      void remove_index( int the_index );
      void delete_pointer_address( T* the_killed );


      DelType       my_delete;
      const char*   my_class;     // the name of the class

      pointer_base  my_keeper;    // just null out all the pointer.
//      SegmentedList my_keeper;
}; // template class PointerKeeper

// this specialization is to get arround the problem of PointerKeeper trying to
// delete T* which for the case of BaseSymbol is protected -you can't do that.
// so we specialize this template for BaseSymbol and make sure we don't instantiate
// any code for delete   -Brune 5/2004
class BaseSymbol;
template < >
inline void PointerKeeper<BaseSymbol>::delete_pointer_address( BaseSymbol* )
{
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T> class PointerQueue
{
   public:
      PointerQueue( int the_increment = 50, const char* the_class = NULL );
      ~PointerQueue( void );

      T*       pop( void );
      const T* pop( void ) const;

      void push( T* the_ptr );

      const char*          get_class_name( void ) const;
      const pointer_queue* ptr_keeper( void ) const;

   private:
      pointer_queue* my_queue;
      const char*    my_class;     // the name of the class
}; // template class PointerQueue

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T> class PointerStack
{
   public:
      PointerStack( int the_increment = 50, const char* the_class = NULL );
      ~PointerStack( void );

      T*       pop( void );
      const T* pop( void ) const;
      T*       peek( void );
      const T* peek( void ) const;
      void     push( T* the_ptr );

      int is_empty( void ) const;
      int cardinality( void ) const;

      const char*         get_class_name( void ) const;
      const pointer_base* ptr_keeper( void ) const;

   private:
      T* pop_top( void );
      T* peek_top( void );

      int           my_total;
      pointer_base* my_stack;
      const char*   my_class;
}; // template class PointerQueue

// INLINE FUNCTION DEFINITIONS *************************************************
// RETURNS: the string corresponding to the DelType given.
// RECEIVE: the_delete - the type of delete to be converted
template<class T>
inline const char* PointerKeeper<T>::DelType_String( const DelType the_delete )
{
   switch( the_delete )
   {
      case NO_DELETE:  return "No deletion";
      case DELETE_PTR: return "Delete pointer";
      case DELETE_ARY: return "Delete array of pointer";
      case USING_FREE: return "Free pointer";
      case DUP_ALLOW:  return "Duplication, No deletion";
   }
   return "Unknown";
} // PointerKeeper::DelType_String */

//------------------------------------------------------------------------------
// PURPOSE: constructing the pointer keeper
// RECEIVE: the_delete    - the type of delete so the class can do an
//                          appropriate delete
//          the_class     - a name of the string, easier when doing a debug dump
//          the_increment - size of the grow step for the array
template<class T>
inline PointerKeeper<T>::PointerKeeper( DelType      the_delete,
                                        const char*  the_class,
                                        int          the_increment )
   : my_delete( the_delete ),
     my_class( the_class ),
     my_keeper( the_increment )
{} // PointerKeeper::PointerKeeper */

//------------------------------------------------------------------------------
// PURPOSE: constructing the pointer keeper
// RECEIVE: the_class     - a name of the string, easier when doing a debug dump
//          the_increment - size of the grow step for the array
template<class T>
inline PointerKeeper<T>::PointerKeeper( const char*  the_class,
                                        int          the_increment )
   : my_delete( DELETE_PTR ),
     my_class( the_class ),
     my_keeper( the_increment )
{} // PointerKeeper::PointerKeeper */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the index given is within the range
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline int PointerKeeper<T>::validate_pointer_address( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index <= get_last() ));
} // PointerKeeper::validate_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: object at the index given
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline T* PointerKeeper<T>::get_pointer_address( int the_index )
{
   return(( T* )my_keeper.get_index( the_index ));
} // PointerKeeper::get_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: object at the index given
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline T* PointerKeeper<T>::operator[]( int the_index )
{
   return get_pointer_address( the_index );
} // PointerKeeper::operator[] */

//------------------------------------------------------------------------------
// RETURNS: nothing
// RECEIVE: pointer to sorting function - uses qsort.
template<class T>
inline void PointerKeeper<T>::pointer_sort( int (*compar)(const void *, const void *, void* ), void* sort )  
{
    my_keeper.do_sort( compar, sort );
} // PointerKeeper::get_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: object at the index given
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline const T* PointerKeeper<T>::get_pointer_address( int the_index ) const
{
   return(( const T* )my_keeper.get_index( the_index ));
} // PointerKeeper::get_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: object at the index given
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline const T* PointerKeeper<T>::operator[]( int the_index ) const
{
   return get_pointer_address( the_index );
} // PointerKeeper::operator[] */

//------------------------------------------------------------------------------
// PURPOSE: set the delete type so the class can do an appropriate delete
// RECEIVE: the_delete - the type of delete to be set
template<class T>
inline void PointerKeeper<T>::set_deltype( const DelType the_delete )
{
   if( get_deltype() != DUP_ALLOW ) my_delete = the_delete;
} // PointerKeeper::set_deltype */

/*MK

//------------------------------------------------------------------------------
// RETURNS: the type of delete currently employed
template<class T>
inline PointerKeeper<T>::DelType PointerKeeper<T>::get_deltype( void ) const
{
   return my_delete;
} // PointerKeeper::get_deltype 

*/

//------------------------------------------------------------------------------
// RETURNS: the string corresponding to the type of delete currently employed
template<class T>
inline const char* PointerKeeper<T>::deltype_str( void ) const
{
   return DelType_String( get_deltype() );
} // PointerKeeper::deltype_str */

//------------------------------------------------------------------------------
// RETURNS: the class name
template<class T>
inline const char* PointerKeeper<T>::get_class_name( void ) const
{
   return( my_class ? my_class : "" );
} // PointerKeeper::get_class_name */

//------------------------------------------------------------------------------
// RETURNS: doing an appropriate delete on the pointer given.
// RECEIVE: the_killed - the pointer to be destroyed
// POSTCON: the pointer will be deleted or freed, and set to NULL.
template<class T>
inline void PointerKeeper<T>::delete_pointer_address( T* the_killed )
{
   if( the_killed && ( get_deltype() != NO_DELETE ))
      switch( get_deltype() )
      {
         case DELETE_PTR: delete the_killed;            break;
         case DELETE_ARY: delete[] the_killed;          break;
         case USING_FREE: free( the_killed );           break;
         default:                                       break;
      } // switch
   the_killed = NULL;
} // PointerKeeper::delete_pointer_address */

template < >
inline void PointerKeeper<char>::delete_pointer_address(char * the_killed )
{
   if( the_killed && ( get_deltype() != NO_DELETE ))
      switch( get_deltype() )
      {
         case DELETE_PTR: delete[] the_killed;          break;
         case DELETE_ARY: delete[] the_killed;          break;
         case USING_FREE: free( the_killed );           break;
         default:                                       break;
      } // switch
   the_killed = NULL;
}

//------------------------------------------------------------------------------
// RETURNS: the total array size allocated for storage.
template<class T>
inline int PointerKeeper<T>::get_allocate_address( void ) const
{
   return( my_keeper.get_array_length());
} // PointerKeeper::get_allocate_address */

//------------------------------------------------------------------------------
// PURPOSE: destructing this class.
// NOTES:   will do an appropriate delete on the object depending on the delete
//          type employed.
template<class T>
inline PointerKeeper<T>::~PointerKeeper( void )
{
   my_class = NULL;
   for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
      delete_pointer_address( get_pointer_address( ii ) );

   my_delete = NO_DELETE;
} // PointerKeeper::~PointerKeeper */

//------------------------------------------------------------------------------
// RETURNS: the position of the pointer given
// RECEIVE: the_ptr - the object pointer to be searched
template<class T>
inline int PointerKeeper<T>::locate_pointer_address( const T* the_ptr ) const
{
   return my_keeper.find_index( the_ptr );
} // PointerKeeper::locate_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: the position of the pointer being added
// RECEIVE: the_ptr    - the object pointer to be added to the array
//          the_unique - pointer given is unique, no need to check for dup
template<class T>
inline int PointerKeeper<T>::add_pointer_address( T*   the_ptr,
                                                  bool the_unique )
{
   return my_keeper.insert_at_empty( the_ptr,
                                     ( the_unique ||
                                       ( get_deltype() == DUP_ALLOW )));
} // PointerKeeper::add_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: the position of the pointer being inserted at the_index given
// RECEIVE: the_index - the position where the pointer is to be placed
//          the_ptr   - the object pointer to be inserted to the array
//          the_unique - pointer given is unique, no need to check for dup
// NOTES:   If the pointer is found in the array, it will return that position
//          and ignore the given index.  Also, the pointer in the given index
//          will be replaced by this pointer, if this pointer is not found
// CAUTION: This will not delete the pointer that is already there, so there
//          might be a problem with memory leaks.
template<class T>
inline int PointerKeeper<T>::insert_pointer_address( int the_index, T* the_ptr,
                                                     bool the_unique )
{
   return my_keeper.insert_at( the_index, the_ptr,
                               ( the_unique ||
                                 ( get_deltype() == DUP_ALLOW )));
} // PointerKeeper::insert_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: the position of the pointer being inserted at the index given
// RECEIVE: the_index - the position where the pointer is to be added to
//          the_ptr   - the object pointer to be inserted to the array
//          the_unique - pointer given is unique, no need to check for dup
// NOTES:   If the pointer is found in the array, it will return that position
//          and ignore the given index.  If not found, it will shift other
//          pointers down one, so this can be inserted into the index given
template<class T>
inline int PointerKeeper<T>::addto_pointer_address( int the_index, T* the_ptr,
                                                    bool the_unique )
{
   int pos = ( the_unique || ( get_deltype() == DUP_ALLOW )
               ? -1 : locate_pointer_address( the_ptr ));
   if( pos < 0 ) my_keeper.insert_index( the_index, the_ptr );
   return(( pos >= 0 ) ? pos : the_index );
} // PointerKeeper::addto_pointer_address */

//------------------------------------------------------------------------------
// PURPOSE: to null out at the pointer at the index given
// RECEIVE: the_index - the integer indicating the position in the array
template<class T>
inline void PointerKeeper<T>::remove_index( int the_index )
{
   my_keeper.null_out_index( the_index );
} // PointerKeeper::remove_index */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully remove the pointer from the array
// RECEIVE: the_index - the integer indicating the position in the array
// POSTCON: The pointer being removed will be deleted according to the delete
//          type employed
template<class T>
inline int PointerKeeper<T>::remove_pointer_address( int the_index )
{
   T*  killed  = get_pointer_address( the_index );
   int success = 0;
   if( killed )
   {
      delete_pointer_address( killed );
      remove_index( the_index );
      success = 1;
   }
   return success;
} // PointerKeeper::remove_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully remove the pointer from the array
// RECEIVE: the_ptr - the pointer to be search in the array
// POSTCON: The pointer being removed will be deleted according to the delete
//          type employed
template<class T>
inline int PointerKeeper<T>::remove_pointer_address( const T* the_ptr )
{
   return remove_pointer_address( locate_pointer_address( the_ptr ));
} // PointerKeeper::remove_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully remove all the pointer from the array
// POSTCON: The pointer being removed will be deleted according to the delete
//          type employed
template<class T>
inline int PointerKeeper<T>::remove_all_pointers( void )
{
   for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
      remove_pointer_address( ii );
   return 1;
} // PointerKeeper::remove_all_pointers */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully null out the pointer from the array
// RECEIVE: the_index - the integer indicating the position in the array
// POSTCON: The pointer being removed will NOT be deleted according to the
//          delete type employed.
template<class T>
inline int PointerKeeper<T>::nullout_pointer_address( int the_index )
{
   int success = 0;
   if( get_pointer_address( the_index ))
   {
      remove_index( the_index );
      success = 1;
   }
   return success;
} // PointerKeeper::nullout_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully null out the pointer from the array
// RECEIVE: the_ptr - the pointer to be search in the array
// POSTCON: The pointer being removed will NOT be deleted according to the
//          delete type employed
template<class T>
inline int PointerKeeper<T>::nullout_pointer_address( const T* the_ptr )
{
   return nullout_pointer_address( locate_pointer_address( the_ptr ));
} // PointerKeeper::nullout_pointer_address */

//------------------------------------------------------------------------------
// RETURNS: non-zero if successfully remove all the pointer from the array
// POSTCON: The pointer being removed will NOT be deleted according to the
//          delete type employed
template<class T>
inline int PointerKeeper<T>::nullout_all_pointers( void )
{
   for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
      nullout_pointer_address( ii );
   return 1;
} // PointerKeeper::nullout_all_pointers */

//------------------------------------------------------------------------------
// RETURNS: total non-null pointer currently in the array
template<class T>
inline int PointerKeeper<T>::total_pointer_address( void ) const
{
   return ( my_keeper.get_non_null() );
} // PointerKeeper::total_pointer_address */


//------------------------------------------------------------------------------
// RETURNS: compresses the internal array removing the Null pointers
template<class T>
inline void PointerKeeper<T>::compress_pointer_address( void )
{
   my_keeper.house_keep();
} // PointerKeeper::compress_pointer_address */


//------------------------------------------------------------------------------
// RETURNS: last position of the pointers in the array.
// NOTES:   get_last() + 1 will be total elements in the array including null
//          pointer.
template<class T>
inline int PointerKeeper<T>::get_last( void ) const
{
   return(( total_pointer_address() > 0 ) ? my_keeper.get_last() : -1 );
} // PointerKeeper::get_last */

//------------------------------------------------------------------------------
template<class T>
inline void PointerKeeper<T>::DebugDump( void ) const
{
   fprintf( stderr, "PointerKeeper::DebugDump(), class name: %s\n",
            ( my_class ? my_class : "" ));
   fprintf( stderr, "PointerKeeper::DebugDump(), Delete? = %s\n",
            DelType_String( get_deltype() ));
   my_keeper.DebugDump();
} // PointerKeeper::DebugDump */

//------------------------------------------------------------------------------
template<class T>
inline const pointer_base* PointerKeeper<T>::ptr_keeper( void ) const
//inline const SegmentedList* PointerKeeper<T>::ptr_keeper( void ) const
{
   return &my_keeper;
} // PointerKeeper::ptr_keeper */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerKeeper<T>& the_keeper )
{
   os << "PointerKeeper for class:  " << the_keeper.get_class_name() << std::endl
      << "                  delete? " << the_keeper.deltype_str() << std::endl
      << the_keeper.ptr_keeper() << std::endl;
   return os;
} // overload operator<< for class PointerKeeper<T> */

//------------------------------------------------------------------------------
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerKeeper<T>* the_keeper )
{
   return ( the_keeper ? operator<<( os, *the_keeper ) : os );
} // overload operator<< for class PointerKeeper<T> */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PURPOSE: constructing the pointer queue
// RECEIVE: the_increment - the size of the grow step for the array
//          the_class     - a name of th estring, easier when doing a debug dump
template<class T>
inline PointerQueue<T>::PointerQueue( int the_increment, const char* the_class )
   : my_queue( new pointer_queue( the_increment )),
     my_class( the_class )
{
   assert( my_queue );
} // PointerQueue::PointerQueue */

//------------------------------------------------------------------------------
// PURPOSE: destructing this class.
template<class T>
inline PointerQueue<T>::~PointerQueue( void )
{
   if( my_queue ) delete my_queue;
   my_queue = NULL;
   my_class = NULL;
} // PointerQueue::~PointerQueue */

//------------------------------------------------------------------------------
// RETURNS: the top item in the queue
template<class T>
inline T* PointerQueue<T>::pop( void )
{
   return ( my_queue ? my_queue->pop() : NULL );
} // PointerQueue::pop */

//------------------------------------------------------------------------------
// RETURNS: the top item in the queue
template<class T>
inline const T* PointerQueue<T>::pop( void ) const
{
   return ( my_queue ? my_queue->pop() : NULL );
} // PointerQueue::pop */

//------------------------------------------------------------------------------
// PURPOSE: To push the pointer into the end of the queue
// RECEIVE: the_pointer - the pointer to be pushed into the queue
template<class T>
inline void PointerQueue<T>::push( T* the_ptr )
{
   if( my_queue ) my_queue->push( the_ptr );
} // PointerQueue::push */

//------------------------------------------------------------------------------
// RETURNS: the class name
template<class T>
inline const char* PointerQueue<T>::get_class_name( void ) const
{
   return( my_class ? my_class : "" );
} // PointerQueue::get_class_name */

//------------------------------------------------------------------------------
template<class T>
inline const pointer_queue* PointerQueue<T>::ptr_keeper( void ) const
{
   return my_queue;
} // PointerQueue::ptr_keeper */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerQueue<T>& the_keeper )
{
   os << "PointerQueue for class: " << the_keeper.get_class_name() << std::endl
      << the_keeper.ptr_keeper() << std::endl;
   return os;
} // overload operator<< for class PointerQueue<T> */

//------------------------------------------------------------------------------
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerQueue<T>* the_keeper )
{
   return ( the_keeper ? operator<<( os, *the_keeper ) : os );
} // overload operator<< for class PointerQueue<T> */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T>
inline PointerStack<T>::PointerStack( int the_increment, const char* the_class )
   : my_total( -1 ),
     my_stack( new pointer_base( the_increment )),
     my_class( the_class )
{
   assert( my_stack );
} // PointerStack::PointerStack */

//------------------------------------------------------------------------------
template<class T>
inline PointerStack<T>::~PointerStack( void )
{
   if( my_stack ) delete my_stack;
   my_stack = NULL;
   my_class = NULL;
   my_total = -1;
} // PointerStack::~PointerStack */

//------------------------------------------------------------------------------
template<class T>
inline T* PointerStack<T>::pop_top( void )
{
   T* ptr = NULL;
   if( !is_empty() )
   {
      ptr = ( T* )my_stack->get_N_null_out_index( my_total );
      my_total--;
   }
   return ptr;
} // PointerStack::pop_top */

//------------------------------------------------------------------------------
template<class T>
inline T* PointerStack<T>::peek_top( void )
{
   T* ptr = NULL;
   if( !is_empty() )
   {
      ptr = ( T* )my_stack->get_index( my_total );
   }
   return ptr;
} // PointerStack::peek_top */

//------------------------------------------------------------------------------
template<class T>
inline T* PointerStack<T>::pop( void )
{
   return pop_top();
} // PointerStack::pop */

//------------------------------------------------------------------------------
template<class T>
inline const T* PointerStack<T>::pop( void ) const
{
   return pop_top();
} // PointerStack::pop */

//------------------------------------------------------------------------------
template<class T>
inline T* PointerStack<T>::peek( void )
{
   return peek_top();
} // PointerStack::pop */

//------------------------------------------------------------------------------
template<class T>
inline const T* PointerStack<T>::peek( void ) const
{
   return peek_top();
} // PointerStack::pop */

//------------------------------------------------------------------------------
template<class T>
inline void PointerStack<T>::push( T* the_ptr )
{
   my_total++;
   my_stack->insert_at( my_total, the_ptr, 1 );
} // PointerStack::push */

//------------------------------------------------------------------------------
template<class T>
inline int PointerStack<T>::is_empty( void ) const
{
   return( my_total < 0 );
} //  PointerStack::is_empty */

//------------------------------------------------------------------------------
template<class T>
inline int PointerStack<T>::cardinality( void ) const
{
   return( my_total + 1 );
} // PointerStack::cardinality */

//------------------------------------------------------------------------------
// RETURNS: the class name
template<class T>
inline const char* PointerStack<T>::get_class_name( void ) const
{
   return( my_class ? my_class : "" );
} // PointerStack::get_class_name */

//------------------------------------------------------------------------------
template<class T>
inline const pointer_base* PointerStack<T>::ptr_keeper( void ) const
{
   return my_stack;
} // PointerStack::ptr_keeper */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerStack<T>& the_stack )
{
   os << "PointerStack for class: " << the_stack.get_class_name() << std::endl
      << "   Total Elements: " << the_stack.cardinality() << std::endl
      << the_stack.ptr_keeper() << std::endl;
   return os;
} // overload operator<< for class PointerStack<T> */

//------------------------------------------------------------------------------
template<class T>
inline std::ostream& operator<<( std::ostream& os, const PointerStack<T>* the_stack )
{
   return( the_stack ? operator<<( os, *the_stack ) : os );
} // overload operator<< for class PointerStack<T> */

//------------------------------------------------------------------------------
#endif
