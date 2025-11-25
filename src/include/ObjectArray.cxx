////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ObjectArray.cxx
// Created:     Sep 19, 2003
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/19/03  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////
//
// This file is included by /vobs/src/include/ObjectArray.hxx
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

template <class T>
ObjectArray<T>::ObjectArray( const ev_ShmDebugInfo&  the_info,
                             const T&                the_default,
                             int                     the_step_size,
                             int                     the_start,
                             int                     the_2Xs_step,
                             int                     the_max_step )
   : BaseSharedObject(),
     my_max_step( 0 ),
     my_2Xs_step( 0 ),
     my_realloc_count( 0 ),
     my_defaultConstructor( 0 ),
     my_length( 0 ),
     my_step_size( the_step_size ),
     my_elements( 0 ),
     my_array(),
     my_default( the_default )
{
   tr_assert( the_step_size > 0 );
   tr_assert( the_start >= 0 );

   ev_ShmDebugInfo::StoreInfo(my_array, the_info);
   
   if( the_2Xs_step <= 0xF    ) my_2Xs_step = the_2Xs_step;
   if( the_max_step <= 0xFFFF ) my_max_step = the_max_step;

   Resize( the_start - 1 );
}

//------------------------------------------------------------------------------
template <class T>
ObjectArray<T>::ObjectArray( const ev_ShmDebugInfo&  the_info,
                             int                     the_step_size,
                             int                     the_start,
                             int                     the_2Xs_step,
                             int                     the_max_step )
   : BaseSharedObject(),
     my_max_step( 0 ),
     my_2Xs_step( 0 ),
     my_realloc_count( 0 ),
     my_defaultConstructor( 1 ),
     my_length( 0 ),
     my_step_size( the_step_size ),
     my_elements( 0 ),
     my_array(),
     my_default()
{
   tr_assert( the_step_size > 0 );
   tr_assert( the_start >= 0 );

   ev_ShmDebugInfo::StoreInfo(my_array, the_info);

   if( the_2Xs_step <= 0xF    ) my_2Xs_step = the_2Xs_step;
   if( the_max_step <= 0xFFFF ) my_max_step = the_max_step;

   Resize( the_start - 1 );
}

//------------------------------------------------------------------------------
template <class T>
#ifndef WS6
inline
#endif
ObjectArray<T>::ObjectArray( const ev_ShmDebugInfo&  the_info,
                             const T*                the_array,
                             int                     the_elements,
                             const T&                the_default,
                             int                     the_step_size,
                             int                     the_2Xs_step,
                             int                     the_max_step )
   : BaseSharedObject(),
     my_max_step( 0 ),
     my_2Xs_step( 0 ),
     my_realloc_count( 0 ),
     my_defaultConstructor( 0 ),
     my_length( 0 ),
     my_step_size( the_step_size ),
     my_elements( 0 ),
     my_array(),
     my_default( the_default )
{
   ev_ShmDebugInfo::StoreInfo(my_array, the_info);

   if( the_2Xs_step <= 0xF    ) my_2Xs_step = the_2Xs_step;
   if( the_max_step <= 0xFFFF ) my_max_step = the_max_step;

   tr_assert( the_step_size > 0 );

   copyArray( the_elements, the_array  );
}

//------------------------------------------------------------------------------
template <class T>
#ifndef WS6
inline
#endif
ObjectArray<T>::ObjectArray( const ObjectArray<T>&  the_array,
                             const ev_ShmDebugInfo& the_info)
   : BaseSharedObject(),
     my_max_step( the_array.my_max_step ),
     my_2Xs_step( the_array.my_2Xs_step ),
     my_realloc_count( 0 ),
     my_defaultConstructor( the_array.my_defaultConstructor ),
     my_length( 0 ),
     my_step_size( the_array.my_step_size ),
     my_elements( 0 ),
     my_array(),
     my_default( the_array.getDefault() )
{
   ev_ShmDebugInfo::StoreInfo(my_array, the_info);
  
   *this = the_array;
}

//------------------------------------------------------------------------------
template <class T>
inline
ObjectArray<T>::~ObjectArray( void )
{
   ev_ShmDebugInfo::FindInfo(my_array, true);

   Destroy();
}

//------------------------------------------------------------------------------
template <class T>
void ObjectArray<T>::AllocArray( int the_size )
{
   int memory_required = the_size * sizeof( T );
   int previous_size   = 0;

   if( GetSize() == 0 )
      my_array.malloc( memory_required, GetDebugInfo() );
   else
   {
      previous_size = GetSize() * sizeof( T );
      my_array.realloc( memory_required, GetDebugInfo() );
   }

   memset( (char*)my_array.dref() + previous_size, 0, memory_required - previous_size );
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::Resize( int the_index )
{
   if( the_index < GetSize() ) return;

   int required_size = RequiredSize( the_index );
   AllocArray( required_size );

   int temp  = GetSize();
   my_length = required_size;
   T* arr    = getArray();

   for( int ii = temp; ii < GetSize(); ii++ ) arr[ii] = getDefault();

   RecalculateStepSize();
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::RecalculateStepSize( void )
{
   if(( my_2Xs_step > 0 ) && ( my_max_step > 0 ))
   {
      my_realloc_count++;
      if(( my_realloc_count % my_2Xs_step ) == 0 )
      {
         int step = GetStepSize() * 2;
         if( step <= my_max_step ) SetStepSize( step );
         my_realloc_count = 0;
      }
   }
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::copyArray( int the_elements, const T* the_array )
{
   if(( the_elements <= 0 ) || ( the_array == NULL )) return;
   Resize( the_elements - 1 );

   T* array = getArray();
   for( int ii = 0; ii < the_elements; ii++ )
      array[ii] = the_array[ii];

   // If current array was already larger than other array,
   // we need to clear the remaining elements by setting the_default in all of
   // them.
   for( int jj = the_elements; jj < GetSize(); jj++ )
      array[jj] = getDefault();

   my_elements = the_elements;
}

//------------------------------------------------------------------------------
template <class T>
#ifndef WS6
inline
#endif
ObjectArray<T>& ObjectArray<T>::operator=( const ObjectArray<T>& the_other )
{
   if( this == &the_other ) return *this;

   my_step_size = the_other.my_step_size;
   my_2Xs_step  = the_other.my_2Xs_step;
   my_max_step  = the_other.my_max_step;

   tr_assert( my_step_size > 0 );
   tr_assert( the_other.GetSize() >= 0 );

   my_default = the_other.getDefault();
   copyArray( the_other.GetSize(), the_other.GetArray() );
   return *this;
}

//------------------------------------------------------------------------------
template <class T>
inline
const T& ObjectArray<T>::GetDefault( void ) const
{
   static T item;
   item = getDefault();
   return item;   // if user unconst and modify.
}

//------------------------------------------------------------------------------
template <class T>
inline
T& ObjectArray<T>::operator[]( int the_index )
{
   if( the_index < 0 ) return (( T& )GetDefault() );
   if( the_index >= GetSize() ) Resize( the_index );
   if( the_index >= my_elements ) my_elements = the_index + 1;
   return( getArray()[the_index] );
}

//------------------------------------------------------------------------------
// I want to make this return a const&, but I have to finish first cause the classes
// that derive from IntArray, e.g. ByteArray, call this in their const versions
template <class T>
inline
const T& ObjectArray<T>::operator[]( int the_index ) const
{
   if( the_index < 0 ) return GetDefault();
   if( the_index >= GetSize() )
   {
      ObjectArray<T>* non_const_this = ( ObjectArray<T>* )this;
      non_const_this->Resize( the_index );
   }

   return( GetArray()[the_index] );
}

//------------------------------------------------------------------------------
template <class T>
inline
const T& ObjectArray<T>::GetData( int the_index ) const
{
   if(( 0 <= the_index ) && ( the_index < GetSize() ))
      return( GetArray()[the_index] );

   return GetDefault();
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::operator==( const ObjectArray<T>& the_other ) const
{
   if( this == &the_other ) return 1;

   int this_largest  = LargestDefined();
   int other_largest = the_other.LargestDefined();
   if( this_largest != other_largest ) return 0;

   const T* this_data  = GetArray();
   const T* other_data = the_other.GetArray();

   // I don't see how they can both have the same array ptr
   // but this allows for the case where both are NULL
   if( this_data == other_data ) return 1;

   if( this_data  == NULL ) return 0;
   if( other_data == NULL ) return 0;

   for( int ii = 0; ii <= this_largest; ii++ )
      if( !( this_data[ii] == other_data[ii] )) return 0;
   return 1;
}

//------------------------------------------------------------------------------
//
//      Move everything from position index on one cell to the right
//      and nullify the entry at position index.
//
template <class T>
inline
void ObjectArray<T>::Skootch( int the_index )
{
   int size = GetSize();

   if(( 0 <= the_index ) && ( the_index < size ))
   {
      // Due to FMR because of the realloc, even we did a memcpy, but purify is
      // still complain.  So I need any array to save all the data before
      // resizing the array.
      ObjectArray<T> tmp;
      for( int ii = the_index; ii < size; ii++ )
         tmp[ii] = GetData( ii );

      // Cause the resize to take place if needed
      if( !( GetData( size-1 ) == getDefault() )) {
        (*this)[size];
        size = GetSize();
      }
      else
        my_elements++;  // we need to increment this if we did not resize

      T* data = getArray();
      for( int jj = the_index; jj < (size - 1); jj++ )
         data[jj+1] = tmp[jj];
      data[the_index] = getDefault();
   }
}

//------------------------------------------------------------------------------
//
//      Move everything to the right of position index one cell
//      to the left overwriting position index.
//
template <class T>
inline
void ObjectArray<T>::Squeeze( int the_index )
{
   int size = GetSize();

   if(( 0 <= the_index ) && ( the_index < size ))
   {
      T* data = getArray();
      for( int jj = the_index; jj < size - 1; jj++ )
         data[jj] = data[jj + 1];
      data[size - 1] = getDefault();
      my_elements--;
   }
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::FindValue( const T& the_value, int the_instance ) const
{
   int count = 0;
   const T* ptr = GetArray();
   for( int ii = 0; ii < GetSize(); ii++ )
      if(( ptr[ii] == the_value ) && ( ++count == the_instance ))
         return ii;

   return -1;
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::Max( int the_start, int the_stop )
{
   int max_index = the_start;

   for( int ii = the_start + 1; ii <= the_stop; ii++ )
   {
      if( GetData( ii ) > GetData( max_index )) max_index = ii;
   }

   return max_index;
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::Min( int the_start, int the_stop )
{
   int min_index = the_start;
  
   for( int ii = the_start + 1; ii <= the_stop; ii++ )
   {
      if( GetData( ii ) < GetData( min_index )) min_index = ii;
   }

   return min_index;
}

//------------------------------------------------------------------------------
template <class T>
#ifndef WS6
inline
#endif
int ObjectArray<T>::StickIt( const T& the_value )
{
   int where = FindEmpty();
   ( *this )[where] = the_value;
   return where;
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::FindEmpty( int the_start )
{
   int max_index = GetSize();
   const T* ptr  = GetArray();

   for( int index = the_start; index < max_index; index++ )
      if( ptr[index] == getDefault() )
         return index;

   if( the_start > max_index ) max_index = the_start;
   Resize( max_index );   // allocate without increment # of elements
   return max_index;
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::LargestDefined( void ) const
{
   int ii = GetSize() - 1;
   const T* ptr = GetArray();

   EV_ASSERT1(( ii==-1 ) || ( ptr != NULL ),
              "ObjectArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", 
              ii+1 );
  
   while(( ii >= 0 ) && ( ptr[ii] == getDefault() )) ii--;

   return ii;
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::nonDefaultValue( void ) const
{
   const T* ptr = GetArray();
   int num = 0;
   for( int ii = 0; ii <= LargestIndex(); ii++ )
      if( !( ptr[ii] == getDefault() )) num++;

   return num;
}

//------------------------------------------------------------------------------
template <class T>
const T* ObjectArray<T>::GetArray( void ) const
{
   return my_array.dref();
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::Zap( void )
{
   T* ptr = getArray();
   for( int ii = 0; ii < GetSize(); ii++ )
      ptr[ii] = getDefault();
   my_elements = 0;
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::Zap( int the_index )
{
   if(( 0 <= the_index ) && ( the_index < GetSize() ))
   {
      getArray()[the_index] = getDefault();
      if( the_index >= my_elements ) my_elements = LargestDefined() + 1;
   }
}

//------------------------------------------------------------------------------
template <class T>
void ObjectArray<T>::Destroy( void )
{
    // tasatrya, SPR158552, 7/3/2015
    for (int i = 0; i < GetSize(); ++i)
    {
        getArray()[i].destroy();
    }
   if( !IsNull() ) my_array.free();
   my_array.SetNull();
   my_length   = 0;
   my_elements = 0;
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::Memory_Destroy( void )
{
   Destroy();
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::PreSizeExact(int the_index )
{
   if( the_index < GetSize() ) return;

   // ignore current step size, make sure the array is big enough
   // to hold data in required_index
   int saved_step_size = GetStepSize();

   SetStepSize( 1 );
   Resize( the_index );
  
   // put the step size back so the array resizes using the step
   // size if a resize is required.
   SetStepSize( saved_step_size );
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::Append( int the_elements, const T* the_array )
{
   if(( the_elements <= 0 ) || ( the_array == NULL )) return LargestIndex();
   Resize( my_elements + the_elements - 1 );

   T* data = getArray();
   for( int ii = 0; ii < the_elements; ii++, my_elements++ )
      data[my_elements] = the_array[ii];
   return LargestIndex();
}

//------------------------------------------------------------------------------
template <class T>
inline
void ObjectArray<T>::DebugDump( FILE* the_file, int the_indent ) const
{
   int max = LargestDefined();
   T*  ary = getArray();

   fprintf( the_file, "%sLargestDefined(%d);  LargestIndex(%d);  Size(%d)\n",
            Indent( the_indent ), max, LargestIndex(), GetSize() );
   for( int ii = 0; ii <= max; ii++ )
   {
      fprintf( the_file, "%s", Indent( the_indent + 1 ));
      ary[ii].DebugDump( the_file, the_indent + 2 );
   }
}

//------------------------------------------------------------------------------
template <class T>
inline
int ObjectArray<T>::MaxIndexInSegment( int the_step )
{
   static int shmemSize    = shmptr::largest_size();
   const  int LargeRoundup = 255;

   static int prevMaxIdx   = -1;
   static int prevSizeOfT  = -1;
   static int prevStepSize = -1;

   int sizeofT = sizeof( T );

   if(( prevMaxIdx >= 0 ) && ( prevSizeOfT == sizeofT ) &&
      ( prevStepSize == the_step )) return prevMaxIdx;

   prevSizeOfT  = sizeofT;
   prevStepSize = the_step;

   int max_index = ( shmemSize - sizeof( ShmP<T> )) / sizeofT;
   if( the_step > 0 ) max_index = (( max_index / the_step ) * the_step );
   max_index--;

   int roundup = (( max_index * sizeofT ) + LargeRoundup ) & ~LargeRoundup;
   while( roundup > shmemSize )
   {
      max_index -= (( the_step > 0 ) ? the_step : 1 );
      roundup = (( max_index * sizeofT ) + LargeRoundup ) & ~LargeRoundup;
   }

   prevMaxIdx = max_index - 1;
   return( prevMaxIdx );
}

//------------------------------------------------------------------------------
template <class T>
T* ObjectArray<T>::getArray( void ) const
{
   return my_array.dref();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template <class T>
inline
Object2dArray<T>::Object2dArray( const ev_ShmDebugInfo& the_info,
                                 const T&               the_default,
                                 int                    the_a_step,
                                 int                    the_a_start,
                                 int                    the_b_step,
                                 int                    the_b_start,
                                 int                    the_2Xs_step,
                                 int                    the_max_step )
   : BaseSharedObject(),
     my_array( the_info, the_a_step, the_a_start ),
     my_default( the_default ),
     my_b_step( the_b_step ),
     my_b_start( the_b_start ),
     my_2Xs_step( the_2Xs_step ),
     my_max_step( the_max_step )
{}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template <class T>
inline
Object2dArray<T>::Object2dArray( const ev_ShmDebugInfo& the_info,
                                 int                    the_a_step,
                                 int                    the_a_start,
                                 int                    the_b_step,
                                 int                    the_b_start,
                                 int                    the_2Xs_step,
                                 int                    the_max_step )
   : BaseSharedObject(),
     my_array( the_info, the_a_step, the_a_start ),
     my_default(),
     my_b_step( the_b_step ),
     my_b_start( the_b_start ),
     my_2Xs_step( the_2Xs_step ),
     my_max_step( the_max_step )
{}

//------------------------------------------------------------------------------
template <class T>
inline
Object2dArray<T>::Object2dArray( const Object2dArray<T>& the_array,
                                 const ev_ShmDebugInfo&  the_info )
   : BaseSharedObject(),
     my_array( the_info, the_array.GetStepSize(), the_array.GetSize() ),
     my_default( the_array.getDefault() ),
     my_b_step( the_array.GetBStepSize() ),
     my_b_start( the_array.my_b_start ),
     my_2Xs_step( the_array.my_2Xs_step ),
     my_max_step( the_array.my_max_step )
{
   *this = the_array;
}

//------------------------------------------------------------------------------
template <class T>
inline
Object2dArray<T>::~Object2dArray( void )
{
   int size = GetSize();
   for( int ii = size-1; ii >= 0; ii-- )
   {
      ObjectArray<T>* killed = my_array[ii].dref();
      if( killed ) delete killed;
   }
}

//------------------------------------------------------------------------------
template <class T>
#ifndef WS6
inline
#endif
Object2dArray<T>& Object2dArray<T>::operator=( const Object2dArray<T>& the_array )
{
   if( this == &the_array ) return *this;

   my_array.SetStepSize( the_array.GetStepSize() );
   my_b_step   = the_array.GetBStepSize();
   my_b_start  = the_array.my_b_start;
   my_2Xs_step = the_array.my_2Xs_step;
   my_max_step = the_array.my_max_step;
   my_default  = the_array.getDefault();

   int size = the_array.GetSize();
   for( int ii = size-1; ii >= 0; ii-- )
   {
      my_array[ii] = *new( my_array.GetDebugInfo() )
         ObjectArray<T>( the_array.my_array[ii].dref(),
                         my_array.GetDebugInfo(),
                         GetBStepSize(),
                         my_b_start,
                         my_2Xs_step,
                         my_max_step );
   }

   // If current array was already larger than other array,
   // we need to clear the remaining elements by setting them to null.
   int oldSize = my_array.GetSize();
   if( oldSize > size )
      for( int jj = size; jj < oldSize; jj++ ) my_array[jj].SetNull();

   return *this;
}

//------------------------------------------------------------------------------
template <class T>
inline
const T& Object2dArray<T>::GetDefault( void ) const
{
   static T item;
   item = getDefault();
   return item;   // if user unconst and modify.
}

//------------------------------------------------------------------------------
template <class T>
ObjectArray<T>& Object2dArray<T>::operator[]( int the_index )
{
   ObjectArray<T>* item = my_array[the_index].dref();

   if( item == NULL )
   {
      item = new( my_array.GetDebugInfo() )
         ObjectArray<T>( my_array.GetDebugInfo(),
                         getDefault(),
                         GetBStepSize(),
                         my_b_start,
                         my_2Xs_step,
                         my_max_step );

      my_array[the_index] = *item;
   }

   return( *item );
}

//------------------------------------------------------------------------------
template <class T>
inline  
const ObjectArray<T>& Object2dArray<T>::operator[]( int the_index ) const
{
   // I really hate modifying const objects -- but many of the existing 2d array
   // implementations create the 1d array at the given index (when it is does
   // not yet exist), even in the const version operator[]. So this is the
   // safest choice for those 2d arrays that were doing this. For those that
   // were not there's no impact.
   Object2dArray<T>* non_const_this = ( Object2dArray<T>* )this;
   return ( *non_const_this )[the_index];
}

//------------------------------------------------------------------------------
template <class T>
inline
int Object2dArray<T>::LongestRow( void ) const
{
   int max_index = LargestDefined();
   int max_row   = -1;
   for( int idx = 0; idx <= max_index; idx++ )
      if( !my_array[idx].IsNull() )
      {
         int row = my_array[idx]->LargestDefined();
         if( row > max_row ) max_row = row;
      }

   return max_row;
}

//------------------------------------------------------------------------------
template <class T>
inline
int Object2dArray<T>::LargestIndex( void ) const
{
   int max_index = LargestDefined();
   int max_row   = -1;
   for( int idx = 0; idx <= max_index; idx++ )
      if( !my_array[idx].IsNull() )
      {
         int row = my_array[idx]->LargestIndex();
         if( row > max_row ) max_row = row;
      }

   return max_row;
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::PreSize( int the_index )
{
   for( int ii = the_index; ii >= 0; ii-- ) (*this)[ii];
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::PreSize( int the_a, int the_b )
{
   for( int ii = the_a; ii >= 0; ii-- ) ( (*this)[ii] ).PreSize( the_b );
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::Squeeze( int the_index )
{
   int largest_index = my_array.LargestDefined();
   if(( 0 <= the_index ) && ( the_index <= largest_index ))
   {
      Zap( the_index );

      for( int jj = the_index; jj <= largest_index - 1; jj++ )
         my_array[jj] = my_array[jj + 1];
      my_array[largest_index].SetNull();
   }
}

//------------------------------------------------------------------------------
template<class T>
inline
void Object2dArray<T>::Skootch( int the_index )
{
   int largest_index = my_array.LargestDefined();
   if(( 0 <= the_index ) && ( the_index <= largest_index ))
   {
      my_array.Skootch( the_index );

      my_array[the_index] = *new( my_array.GetDebugInfo() )
         ObjectArray<T>( my_array.GetDebugInfo(),
                         getDefault(),
                         GetBStepSize(),
                         my_b_start,
                         my_2Xs_step,
                         my_max_step );
   }
}

//------------------------------------------------------------------------------
template <class T>
void Object2dArray<T>::Zap( int the_index )
{
   int largest_index = my_array.LargestDefined();
   if(( 0 <= the_index ) && ( the_index <= largest_index ))
      if( !my_array[the_index].IsNull() )
      {
         ObjectArray<T>* ptr = my_array[the_index].dref();
         delete ptr;
         my_array[the_index].SetNull();
      }
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::Zap( void )
{
   int size = my_array.GetSize();
   for( int ii = size-1; ii >= 0; ii-- ) Squeeze( ii );
}

//------------------------------------------------------------------------------
template <class T>
inline
int Object2dArray<T>::IsNull( int the_index ) const
{
   int largest_index = my_array.GetSize();
   if(( 0 <= the_index ) && ( the_index <= largest_index ))
      return( my_array[the_index].IsNull() );
   return 1;
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::SetBStepSize( int the_step )
{
   /*
     my_b_step = the_step;
     int size = GetSize();
     for( int index = 0; index < size; index++ )
     if( !my_array[index].IsNull() )
     {
     PrimitiveArray2XStep<T>* ptr = my_array[index].dref();
     ptr->SetStepSize( the_step );

     }
   */
}

//------------------------------------------------------------------------------
template <class T>
inline
void Object2dArray<T>::DebugDump( FILE* the_file, int the_indent ) const
{
   int max = LargestDefined();

   fprintf( the_file, "%sLargestDefined(%d);  Size(%d)\n",
            Indent( the_indent ), max, GetSize() );
   for( int ii = 0; ii <= max; ii++ )
   {
      fprintf( the_file, "%sDump of array[%d]: %s", Indent( the_indent + 1 ),
               ii, ( IsNull( ii ) ? "Empty\n" : "" ));
      if( !IsNull( ii )) (*this)[ii].DebugDump( the_file, the_indent + 2 );
   }
}

