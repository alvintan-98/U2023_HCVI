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
//  started 9-17-93 VG
// This is the base class for an array of pointers to "things". To make it really
// useful, it has to be derived, so that a specific type "thing" can be created and
// destroyed by the array. This class will contain the "thing" independent services.
// 
#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

#ifndef DO_SAUILIB
#else
#include <SaUi_Utility.hxx>
#endif

using namespace std;


//This is used for casting static methods that are being pass in
//function do_sort(int, exterm"C" int(*)(const void*, const void*), void*)

extern "C" {
typedef int(*Compare_Pointer)(const void*, const void*, void*);
}


pointer_base::pointer_base()  // constructor
{
   void_ptr = NULL;
   void_ptr_length = 0;
   last_used = 0;
   number_valid = 0;
   grow_by = 5;
}

pointer_base::pointer_base( int the_increment )
   : last_used( 0 ),
     number_valid( 0 ),
     void_ptr( NULL ),
     void_ptr_length( 0 ),
     grow_by( the_increment )
{}

pointer_base::~pointer_base()  // destructor
{
   if ( void_ptr )
   {
      for ( int i=0; i<void_ptr_length; i++ )
        if ( void_ptr[i] ) void_ptr[i] = NULL;  // dereference
   delete[] void_ptr;
   }
   void_ptr = NULL;
   void_ptr_length = 0;
   last_used = 0;
   number_valid = 0;
}

void pointer_base::calculate_internals() // gen last, and # valid
{
   last_used = 0;
   number_valid = 0;  // reset these
   for ( int i=0; i<void_ptr_length; i++ ) // scan array, collect stats
      if ( void_ptr[i] != NULL )
      {
         number_valid++;
         last_used = i;
      }
}

void pointer_base::swap_index ( int index1, int index2 )  // swap pointers
{
   void *temp = void_ptr[index1];          // get ptr 1
   void_ptr[index1] = void_ptr[index2];    // move ptr 2
   void_ptr[index2] = temp;                // move ptr 1
}

void pointer_base::set_grow_size ( int increment ) // sets the grow_by resizing 
{                                                  // increment
   if (increment > 0 )     // value must be greater than 0
     grow_by = increment;  // in order to be replaced.
}

int pointer_base::get_array_length() const // returns pointer array size
{
   return void_ptr_length;
}

int pointer_base::get_last() const  // get last non-NULL pointer index
{
   return last_used;
}

int pointer_base::get_grow_size() const // returns grow_by 
{
   return grow_by;
}

int pointer_base::get_non_null() const // returns number of non-null indexes
{
   return number_valid;
}

int pointer_base::grow_array ( int needed_size )  // request array resize,
{                                                  // factor in grow_by
   int i;
   int return_status = 0;  // no resize occured
   if ( void_ptr == NULL ) // handle trivial case #1, no array created
   {
      void_ptr_length = needed_size + grow_by;  // calc size
      void_ptr = new void* [ void_ptr_length ]; // create pointer array
      memset( void_ptr, 0, sizeof( void* ) * void_ptr_length );
      last_used = 0;
      number_valid = 0;
      return_status = ~0;  // resize did occured
   }
   else if ( needed_size + grow_by > void_ptr_length ) // need to resize ?
   {
      void **temp = new void *[ needed_size + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( needed_size + grow_by ));
      for ( i = 0; i < void_ptr_length - 1 ; i++ ) // transfer & unzip; LTXun16069 -SH	
      {
           temp[i] = void_ptr[i];  // transfer contents
           void_ptr[i] = NULL;     // dreference old pointer
      }
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = needed_size + grow_by; // update end count
      return_status = ~0;    // resize did occured
   }
   // else nothing needs to occur, fall thru
   return ( return_status );
}

int pointer_base::contract_array () // get rid of empties at the end of
{                                           //  the array if possible.
   int return_status = 0;  // no resize occured
   if ( last_used + grow_by < void_ptr_length ) // can we contract ?
   {
      void **temp = new void *[ last_used + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( last_used + grow_by ));
      for ( int i = 0; i< void_ptr_length; i++ ) // transfer & unzip
      {
         if( i < ( last_used + grow_by )) temp[i] = void_ptr[i]; // transfer contents
            void_ptr[i] = NULL;    // dreference old pointer
      } 
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = last_used + grow_by; // update end count
      calculate_internals(); // fix other stats
      return_status = ~0;    // resize did occured
   }
   return ( return_status );
}

void pointer_base::compress_array()  // readjusts indexes so there are no NULLs.
{
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] == NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
           if ( void_ptr[search] != NULL ) break;  // scan for non-null
         if ( search < void_ptr_length )    // if we didnt fall off the world
           swap_index ( current, search );  // swap it with the null position
      }
      current++; // do the next index
   }
   calculate_internals(); // fix other stats
} 

void pointer_base::invert_array()  // flips valid index smallest to largest.
{
   int last = get_last();            // get last valid pointer
   int half_last = int ( last / 2 ); // rotation point
   for ( int i= 0; i<half_last; i++) // do active ptrs
     swap_index ( i, last-i );       // just swap'm
}

int pointer_base::remove_duplicates() // searches array for duplicate pointers 
{         // and removes duplicates if any are found, returns ~0 if it found
   int return_status = 0;         // any, then internal stats will be updated.
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] != NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
         {
            if ( void_ptr[search] != NULL )  // scan for non-null
            {
               if ( void_ptr[current] ==  void_ptr[search] ) // match
               {
                  clear_index ( search ); // swat dupe index
                  return_status = ~0;     // found dupe flag set
               }
            }
         }
      }
      current++;  // onward
   }
   if ( return_status ) calculate_internals(); // fix other stats, if ness.
   return ( return_status );
}

int pointer_base::append_array ( pointer_base *append_array ) // append
{                                 // entire array at the end of the local array.
   int return_status = 0;  // no append occured
   if ( append_array )  // check pointer, if none, bail
   {
      int alast = append_array->get_last()+1; // get last valid
      for ( int i = 0; i < alast; i++ ) // insert them on
        insert_index ( get_last()+1+i, append_array->get_index(i) ); 
      return_status = ~0;  // append did occured
   }
   return ( return_status );
}

int pointer_base::merge_array ( pointer_base *append_array, int start_index, 
       int end_index, int place_at )     // more options to merge two arrays
{                           // start_index, end_index refer to append array.
   int return_status = 0;  // no merge occured
   if ( append_array ) // check pointer, if none, bail
   {
      for ( int i = start_index; i < end_index; i++ )
        insert_index ( place_at+i, append_array->get_index(i) ); 
      return_status = ~0;  // merge did occured
   }
   return ( return_status );
}

pointer_base *pointer_base::sub_array ( int from_index, int to_index ) // returns  
{                        // a subsection of the list, copies pointers values only.
    pointer_base *temp = new pointer_base( get_grow_size() );
    for ( int i = from_index; i < to_index; i++ )
       temp->insert_index ( i - from_index, get_index(i) ); 
    return temp;
}

void *pointer_base::get_index ( int at_index ) // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    return NULL;
}

const void *pointer_base::get_index ( int at_index ) const // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    return NULL;
}
void pointer_base::set_index ( int at_index, void* pointer )       // replaces
{   // "at_index" with the passed pointer, old contents is overwritten ( lost )
   if ( at_index >= void_ptr_length - 1 ) grow_array ( at_index );  //LTXun16069 - SH
   void_ptr[at_index] = pointer;
}

void pointer_base::insert_index ( int at_index, void* pointer ) // inserts
{ // pointer at index with the passed pointer, moves following entries down 1 
   int last = get_last();
   for ( int i = last; i >= at_index; i-- ) // move thre rest down
   {
      void *tmp = get_index(i);
      set_index ( i+1, tmp );
   }
   set_index ( at_index, pointer );
   calculate_internals(); // fix other stats
}

void pointer_base::clear_index ( int at_index )  // disappears "at_index" and
{  // doesnt make any index adjustments. Old contents is overwritten ( lost )
   if ( at_index >= 0 && at_index < void_ptr_length )
      void_ptr[at_index] = NULL;
}
 
void pointer_base::remove_index ( int at_index )  // disappears "at_index" and
{  // adjusts all following entries up one index. 
   if ( at_index >= 0 && at_index < void_ptr_length )
   {
       for ( int i = at_index; i < void_ptr_length-1; i++ )
         set_index ( i, get_index( i+1 ) );
       clear_index ( void_ptr_length-1 );
    }
    calculate_internals(); // fix other stats
}

void pointer_base::move_index ( int at_index, int to_index )  // takes "at_index"
{   // and it inserts it at "to_index", then the array is adjusted to fill holes.
                                             // and pushes all entries down by 1.
   void *temp = get_index (at_index);
   clear_index ( at_index );
   insert_index ( to_index, temp );
   compress_array();
}


//------------------------------------------------------------------------------
void pointer_base::append_tail( void* the_ptr, int the_duplicate )
{
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return;
   }
   int index = (( get_non_null() <= 0 ) ? 0 : ( get_last() + 1 ));

   // appending tail, so all the item is just increment if the ptr is not NULL
   set_index( index, the_ptr );
   if( void_ptr[index] )
   {
      last_used = index;
      number_valid++;
   }
   else calculate_internals();
} // pointer_base::append_tail */

//------------------------------------------------------------------------------
int pointer_base::insert_at_empty( void* the_ptr, int the_duplicate )
{
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return found;
   }

   if( get_non_null() < ( get_last() + 1 ))  // all is filled
      for( int ii = 0; ii <= get_last(); ii++ )
         if( get_index( ii ) == NULL )
         {
            set_index( ii, the_ptr );
            calculate_internals(); // fix other stats
            return ii;
         }

   append_tail( the_ptr, 1 );	// 2nd parameter == 1, since we don't want to repeat the duplicate checks again
   return get_last();
} // pointer_base::insert_at_empty */

//------------------------------------------------------------------------------
int pointer_base::insert_at( int the_index, void* the_ptr, int the_duplicate )
{
   // This was updated to adjust the last_used and number_valid members based on the usage
   // instead of blindly calling set_index and then traversing the array to figure out the
   // two "internal" members. It was found that this method and the null_out_index method were 
   // taking 60%+ of the time for Expr::Evaluate to execute in the runtime.
   if(( the_index < 0 ) || ( the_ptr == 0 )) return -1;
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last()))
         return found;
   }
   // If we get to here, the_index is valid, the_ptr is a valid pointer, and it should be inserted
   if ( the_index >= void_ptr_length - 1 ) 
     grow_array ( the_index );  //LTXun16069 - SH
   if ( the_index > last_used)
     last_used = the_index;
   if ( void_ptr[the_index] == nullptr )
     ++number_valid;
   void_ptr[the_index] = the_ptr;

//   set_index( the_index, the_ptr );
//   calculate_internals(); // fix other stats
   return the_index;
} // pointer_base::insert_at */

//------------------------------------------------------------------------------
void* pointer_base::get_N_null_out_index( int the_index )
{
   void* ptr = get_index( the_index );
   null_out_index( the_index );
   return ptr;
} // pointer_base::get_N_null_out_index */

//------------------------------------------------------------------------------
void pointer_base::move_to_head_of_array( int the_index )
{
   if( number_valid <= 0 ) return;
   if( the_index > get_last() ) return;

   void** ary = new void*[void_ptr_length];
   memset( ary, 0, sizeof( void* ) * void_ptr_length );
   int ii = 0; 
   for(  ii = 0; ii <= ( get_last() - the_index ); ii++ )
   {
      ary[ii]                = void_ptr[ii + the_index];
      void_ptr[ii+the_index] = NULL;
   }

   int jj = 0;
   for(  jj = 0; jj < the_index; jj++, ii++ )
   {
      ary[ii]      = void_ptr[jj];
      void_ptr[jj] = NULL;
   }

   delete[] void_ptr;
   void_ptr = ary;
   calculate_internals();
} // pointer_base::move_to_head_of_array */

//------------------------------------------------------------------------------
void pointer_base::null_out_index( int the_index )
{
   // This was updated to adjust the last_used and number_valid members based on the usage
   // instead of blindly calling clear_index and then traversing the array to figure out the
   // two "internal" members. It was found that this method and the insert_at method were taking
   // 60% + of the time for Expr::Evaluate to execute in the runtime.
   if (( the_index >= 0 ) && ( the_index < void_ptr_length ) && ( void_ptr[the_index] != nullptr ))
   {	// if the_index points to a valid pointer then something will change, otherwise internals stay the same
     if ( the_index == last_used )
     {
       last_used = 0;
       for ( int ii = the_index - 1; ii > 0; --ii )
       {
         if ( void_ptr[ii] != nullptr )
         {
           last_used = ii;
           break;
         }
       }
     }
     void_ptr[the_index] = nullptr;
     if ( number_valid > 0 )
        --number_valid;
   }
//   clear_index( the_index );
//   calculate_internals(); // fix other stats
} // pointer_base::null_out_index */

//------------------------------------------------------------------------------
int pointer_base::find_index( const void* the_ptr ) const
{
   if (( the_ptr == NULL ) || ( void_ptr == NULL )) return -1;
   int last_index = get_last();
   for( int ii = 0; ii <= last_index; ii++ )
   {
      const void* ptr = void_ptr[ii];
      if( ptr && ( the_ptr == ptr )) return ii;
   }
   return -1;
} // pointer_base::find_index */

//------------------------------------------------------------------------------
void** pointer_base::get_void_ptr( void ) const
{
   return void_ptr;
} // pointer_base::get_void_ptr */

//------------------------------------------------------------------------------
void pointer_base::do_sort ( int (*compar)(const void *, const void *, void*), void* sort )  // 7-10-02 VG
{
  if (compar)
    {
      calculate_internals(); // just to make sure
      qsort_r ( (void*)void_ptr, last_used+1, sizeof (void*), (Compare_Pointer)compar, sort );
    }
}


//------------------------------------------------------------------------------
void pointer_base::DebugDump() const
{
  // 32_to_64_porting
   fprintf ( stderr, "pointer_base::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n", 
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n", 
    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX\n", i, (uintptr_t)void_ptr[i] );
  fprintf ( stderr, "\n" );
}  

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const pointer_base& the_ptr )
{
   os << "pointer_base address: " << setw( 2 + (sizeof(pointer_base*) << 1) ) << setfill( '0' ) << internal 
      << &the_ptr << dec << endl;		// 32_to_64_porting
   os << "   pointer_base:  void_ptr  = 0x" << hex << the_ptr.get_void_ptr()
      << dec << endl
      << "                  length    = " << the_ptr.get_array_length() << endl
      << "                  last_used = " << the_ptr.get_last() << endl
      << "                  num_valid = " << the_ptr.get_non_null() << endl
      << "                  grow_by   = " << the_ptr.get_grow_size() << endl
      << "   Pointer array: " << endl;

   for( int ii = 0; ii < the_ptr.get_array_length(); ii++ )
      os << "      void_ptr[" << setw( 3 ) << setfill( ' ' ) << ii << "] = 0x"
         << hex << setw( sizeof(intptr_t) << 1 ) << setfill( '0' ) << reinterpret_cast<intptr_t>(the_ptr.get_index( ii ))  // 32_to_64_porting
         << dec << endl;

   return os;
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const pointer_base* the_ptr )
{
   if( the_ptr == 0 ) return os;
   return( operator<<( os, *the_ptr ));
}

//==============================================================================
pointer_queue::pointer_queue( int the_increment )
   : my_head( 0 ),
     my_tail( 0 ),
     my_queue( new pointer_base( the_increment ))
{
   assert( my_queue );
} // pointer_queue::pointer_queue */

//------------------------------------------------------------------------------
pointer_queue::~pointer_queue( void )
{
   if( my_queue ) delete my_queue;
   my_queue = NULL;
} // pointer_queue::~pointer_queue */

//------------------------------------------------------------------------------
void* pointer_queue::pop( void )
{
   void* ptr = NULL;
   if( my_head != my_tail )
   {
      ptr = my_queue->get_N_null_out_index( my_head );
      my_head = ( my_head + 1 ) % my_queue->get_array_length();
   }
   return ptr;
} // pointer_queue::pop */

//------------------------------------------------------------------------------
void pointer_queue::not_enough_room_to_push( void )
{
   my_queue->move_to_head_of_array( my_head );
   my_head = 0;
   my_tail = my_queue->get_last();
} // pointer_queue::not_enough_room_to_push */

//------------------------------------------------------------------------------
void pointer_queue::expand_queue( void )
{
   if((( my_tail + 1 ) % my_queue->get_array_length() ) == my_head )
      my_queue->insert_index( my_tail + 2, NULL );
} // pointer_queue::expand_queue */

//------------------------------------------------------------------------------
// PURPOSE: To push the pointer into the end of the queue
// RECEIVE: the_pointer - the pointer to be pushed into the queue
void pointer_queue::queuing( void* the_ptr )
{
   my_queue->insert_at( my_tail, the_ptr, 1 );
   expand_queue();
   my_tail = ( my_tail + 1 ) % my_queue->get_array_length();
} // pointer_queue::queuing */

//------------------------------------------------------------------------------
// PURPOSE: To push the pointer into the end of the queue
// RECEIVE: the_pointer - the pointer to be pushed into the queue
void pointer_queue::push( void* the_ptr )
{
   if(( my_tail + 1 ) == my_head ) not_enough_room_to_push();
   queuing( the_ptr );
} // pointer_queue::push */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const pointer_queue& the_ptr )
{
   os << "   my_head = " << the_ptr.get_head() << endl
      << "   my_tail = " << the_ptr.get_tail() << endl
      << the_ptr.ptr_keeper();
   return os;
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const pointer_queue* the_ptr )
{
   if( the_ptr == 0 ) return os;
   return( operator<<( os, *the_ptr ));
}
      
//==============================================================================
class SegmentedNode
{
   public:
      SegmentedNode( int the_increment       = 50,
                     SegmentedNode* the_next = NULL,
                     SegmentedNode* the_prev = NULL );
      ~SegmentedNode( void );

      void* get_index( int the_index ) const;
      int   get_array_length( void ) const;
      int   find_index( const void* the_ptr ) const;
      int   insert_at( int the_index, void* the_ptr );
      void  null_out_index( int the_index );
      int   get_non_null( void ) const;
      int   get_last( void ) const;
      void  DebugDump( void ) const;

      SegmentedNode* get_next( void ) const;
      SegmentedNode* get_prev( void ) const;
      const pointer_base* ptr_keeper( void ) const { return( &my_array ); }

      void set_next( SegmentedNode* the_ptr );
      void set_prev( SegmentedNode* the_ptr );
      void set_ptr( SegmentedNode* the_next, SegmentedNode* the_prev );

   private:
      int   validate_index( int the_index ) const;

      int            my_size;
      pointer_base   my_array;
      SegmentedNode* my_next;
      SegmentedNode* my_prev;
}; // class SegmentedList */

//------------------------------------------------------------------------------
inline SegmentedNode::SegmentedNode( int            the_increment,
                                     SegmentedNode* the_next,
                                     SegmentedNode* the_prev )
   : my_size( the_increment ),
     my_array( the_increment ),
     my_next( the_next ),
     my_prev( the_prev )
{} // SegmentedNode::SegmentedNode */

//------------------------------------------------------------------------------
inline SegmentedNode::~SegmentedNode( void )
{
   my_next = my_prev = NULL;
} // SegmentedNode::~SegmentedNode */

//------------------------------------------------------------------------------
inline int SegmentedNode::validate_index( int the_index ) const
{
   return(( 0 <= the_index ) && ( the_index < my_size ));
} // SegmentedNode::validate_index */

//------------------------------------------------------------------------------
inline void* SegmentedNode::get_index( int the_index ) const
{
   return( validate_index( the_index ) ? ( void* )my_array.get_index( the_index ) : NULL );
} // SegmentedNode::get_index */

//------------------------------------------------------------------------------
inline int SegmentedNode::get_array_length( void ) const
{
   return my_size;
} // SegmentedNode::get_array_length */

//------------------------------------------------------------------------------
inline int SegmentedNode::find_index( const void* the_ptr ) const
{
   return my_array.find_index( the_ptr );
} // SegmentedNode::find_index */

//------------------------------------------------------------------------------
inline int SegmentedNode::insert_at( int the_index, void* the_ptr )
{
   return my_array.insert_at( the_index, the_ptr );
} // SegmentedNode::insert_at */

//------------------------------------------------------------------------------
inline void SegmentedNode::null_out_index( int the_index )
{
   my_array.null_out_index( the_index );
} // SegmentedNode::null_out_index */

//------------------------------------------------------------------------------
inline int SegmentedNode::get_non_null( void ) const
{
   return my_array.get_non_null();
} // SegmentedNode::get_non_null */

//------------------------------------------------------------------------------
inline int SegmentedNode::get_last( void ) const
{
   return my_array.get_last();
} // SegmentedNode::get_last */

//------------------------------------------------------------------------------
void SegmentedNode::DebugDump( void ) const
{
   for( int ii = 0; ii < my_array.get_array_length(); ii++ )
      fprintf( stderr, "      ptr[%3d] = 0x%tX\n", ii, (uintptr_t)my_array.get_index( ii ));	// 32_to_64_porting
} // SegmentedNode::DebugDump */

//------------------------------------------------------------------------------
inline SegmentedNode* SegmentedNode::get_next( void ) const
{
   return my_next;
} // SegmentedNode::get_next */

//------------------------------------------------------------------------------
inline SegmentedNode* SegmentedNode::get_prev( void ) const
{
   return my_prev;
} // SegmentedNode::get_prev */

//------------------------------------------------------------------------------
inline void SegmentedNode::set_next( SegmentedNode* the_ptr )
{
   my_next = the_ptr;
} // SegmentedNode::set_next */

//------------------------------------------------------------------------------
inline void SegmentedNode::set_prev( SegmentedNode* the_ptr )
{
   my_prev = the_ptr;
} // SegmentedNode::set_prev */

//------------------------------------------------------------------------------
inline void SegmentedNode::set_ptr( SegmentedNode* the_next,
                                    SegmentedNode* the_prev )
{
   my_next = the_next;
   my_prev = the_prev;
} // SegmentedNode::set_ptr */

//==============================================================================
SegmentedList::SegmentedList( int the_increment )
   : my_head( NULL ),
     my_tail( NULL ),
     my_curr( NULL ),
     my_pos_of_curr( -1 ),
     my_size( the_increment ),
     my_nodes( 0 )
{} // SegmentedList::SegmentedList */

//------------------------------------------------------------------------------
SegmentedList::~SegmentedList( void )
{
   destroy();
} // SegmentedList::~SegmentedList */


//------------------------------------------------------------------------------
int SegmentedList::get_array_length( void ) const
{
   return ( my_nodes * my_size );
} // SegmentedList::get_array_length */

//------------------------------------------------------------------------------
int SegmentedList::get_non_null( void ) const
{
   int non_null = 0;
   for( SegmentedNode* node = my_head; node; node = node->get_next() )
      non_null = non_null + node->get_non_null();
   return non_null;
} // SegmentedList::get_non_null */

//------------------------------------------------------------------------------
int SegmentedList::get_last( void ) const
{
   return( my_tail
           ? ((( my_nodes - 1 ) * my_size ) + ( my_tail->get_last() ))
           : 0 );
} // SegmentedList::get_last */

//------------------------------------------------------------------------------
void SegmentedList::destroy( void )
{
   SegmentedNode* node = my_head;
   while( node )
   {
      SegmentedNode* killed = node;
      node                  = node->get_next();
      if( killed ) delete killed;
   }

   my_head = my_tail = my_curr = NULL;
   my_pos_of_curr = -1;
   my_nodes       = 0;
} // SegmentedList::destroy */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const SegmentedNode& the_node )
{
   // 32_to_64_porting
   os << "SegmentedNode address: " << setw( 2 + (sizeof(SegmentedNode*) << 1) ) << setfill( '0' ) << internal 
      << &the_node << dec << endl
      << "   Segment Size = " << the_node.get_array_length() << endl
      << "   Next Pointer = " << setw( 2 + (sizeof(SegmentedNode*) << 1) )
      << the_node.get_next() << endl
      << "   Prev Pointer = " << setw( 2 + (sizeof(SegmentedNode*) << 1) )
      << the_node.get_prev() << dec << endl;
   for( int ii = 0; ii < the_node.get_array_length(); ii++ )
      os << "      Ptr[" << setw( 3 ) << setfill( ' ' ) << ii << "] = 0x"
         << hex << setw( sizeof(intptr_t) << 1 ) << setfill( '0' ) << reinterpret_cast<intptr_t>(the_node.get_index( ii ))
         << dec << endl;

   return os;
} // overload operator for SegmentedNode */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SegmentedNode* the_node )
{
   return( the_node ? operator<<( os, *the_node ) : os );
} // overload operator for SegmentedNode */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SegmentedList& the_list )
{
   os << "SegmentedList address: " << setw( 2 + (sizeof(SegmentedList*) << 1) ) << setfill( '0' ) << internal 
      << &the_list << dec << endl		// 32_to_64_porting
      << "   Segment Size = " << the_list.get_size() << endl
      << "   Total nodes  = " << the_list.total_nodes() << endl
      << "   Non-null ptr = " << the_list.get_non_null() << endl
      << "   Last Index   = " << the_list.get_last() << endl
      << "   Total Alloc  = " << the_list.get_array_length() << endl
      << "   Pointer array: " << endl;

   int index = 0;
   for( SegmentedNode* node = the_list.get_head(); node; node = node->get_next() )
      for( int ii = 0; ii < node->get_array_length(); ii++, index++ )
         os << "      Ptr[" << setw( 3 ) << setfill( ' ' ) << index << "] = 0x"
            << hex << setw( sizeof(intptr_t) << 1 ) << setfill( '0' ) << reinterpret_cast<intptr_t>(node->get_index( ii ))	// 32_to_64_porting
            << dec << endl;

   return os;
} // overload operator for SegmentedList */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const SegmentedList* the_list )
{
   return( the_list ? operator<<( os, *the_list ) : os );
} // overload operator for SegmentedList */

//==============================================================================
