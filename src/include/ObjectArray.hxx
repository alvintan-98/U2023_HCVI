////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ObjectArray.hxx
// Created:     Sep 11, 2003
//
// Description: Array of objects, not pointer.
//              The class "T", must have copy constructor, operator=,
//              operator==.  There are some required for operator< and/or
//              operator> in order to use Min() or Max().
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/11/03  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/ObjectArray.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(OBJECTARRAY_HXX)
#define OBJECTARRAY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "BaseSharedObject.hxx"
#include "shmptr_template.hxx"

#include <pointer_base.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

template<class T> class ObjectArray : public BaseSharedObject
{
   public:
      ObjectArray( const ev_ShmDebugInfo& the_info,
		   const T&               the_default,
		   int                    the_step     = 1,
		   int                    the_start    = 0,
		   int                    the_2Xs_step = 0,
		   int                    the_max_step = 0 );
      ObjectArray( const ev_ShmDebugInfo& the_info     = BASE_SHMINFO,
		   int                    the_step     = 1,
		   int                    the_start    = 0,
		   int                    the_2Xs_step = 0,
		   int                    the_max_step = 0 );
      ObjectArray( const ev_ShmDebugInfo& the_info,
		   const T*               the_array,
		   int                    the_elements,
		   const T&               the_default  = T(),
		   int                    the_step     = 1,
		   int                    the_2Xs_step = 0,
		   int                    the_max_step = 0 );
      ObjectArray( const ObjectArray<T>&  the_array,
		   const ev_ShmDebugInfo& the_info );
      ~ObjectArray( void );

      ObjectArray<T>& operator=( const ObjectArray<T>& the_array );

      const T& GetDefault( void ) const;

      T& operator[]( int the_index );
      const T& operator[]( int the_index ) const;

      const T& GetData( int the_index ) const; 
  
      int operator==( const ObjectArray<T>& the_array ) const;
      int operator!=( const ObjectArray<T>& the_array ) const
         { return !( operator==( the_array )); }

      int GetSize( void ) const { return my_length; }

      // Move everything from position ii one cell to the right, making cell[ii]
      // to have default value.
      void Skootch( int the_index );
      // Move everything to the right of cell ii one cell to the left squeezing
      // out position ii.
      void Squeeze( int the_index );

      // Returns the index of the 'which_instance'th of 'value' in the array
      int FindValue(const T& the_value, int the_instance = 1 ) const;

      // Returns the index of the Min/Max element, respectively, between the
      // start and stop positions in the array, inclusively.  This two methods
      // required the class "T" to have overloaded operator> and operator<
      int Min( int the_start, int the_stop );
      int Max( int the_start, int the_stop );

      // Sticks value somewhere in the list and returns the index where it put
      int StickIt( const T& the_value );

      // Returns the index of the first empty element at or past start.
      int FindEmpty( int the_start = 0 );

      // Returns the highest index whose value is not equal to the default value
      int LargestDefined( void ) const;

      // Returns the highest index that operator[] has been called
      int LargestIndex( void ) const { return( my_elements - 1 ); }
      int nonDefaultValue( void ) const;
  
      const T* GetArray( void ) const;

      // Set all data (or data just at index) to default - does not free memory
      void Zap( void );
      void Zap( int the_index );
      void Destroy( void ); // destroy the array

      int IsNull( void ) const { return my_array.IsNull(); }

      void PreSize( int the_index ) { Resize( the_index ); }

      void Memory_Destroy( void );

      // Add this API so it matches the API of IntArray for ShmptrReplacement
      void PreSizeExact( int the_index );
      void SetStepSize( int the_step ) { my_step_size = the_step; }
      int  GetStepSize( void ) const { return my_step_size; }
  
      int Append( int the_elements, const T* the_array );
      int Append( const ObjectArray<T>& the_array )
         { return Append( the_array.LargestDefined() + 1, the_array.GetArray() ); }

      const ev_ShmDebugInfo& GetDebugInfo( void ) const
      { return ev_ShmDebugInfo::FindInfo(my_array); }

      // Required class "T" to have DebugDump methods
      void DebugDump( FILE* the_file = stdout, int the_indent = 0 ) const;

      static int MaxIndexInSegment( int the_step );

   protected:
      const T& getDefault( void ) const { return my_default; }
      T* getArray( void ) const;
      void copyArray( int the_elements, const T* the_array );
      void Resize( int the_size );
      void AllocArray( int the_size );

      int  RequiredSize( int the_index ) const
      {
	return (( the_index < 0 ) ? 0
		: (((int)( the_index / my_step_size )) + 1 ) * my_step_size );
      }

      void RecalculateStepSize( void );

      int  Get2XsStep( void ) const { return my_2Xs_step; }
      int  GetMaxStep( void ) const { return my_max_step; }

   private:
      unsigned int     my_max_step:16;
      unsigned int     my_2Xs_step:4;
      unsigned int     my_realloc_count:4;
      unsigned int     my_defaultConstructor:8;

      int     my_length;
      int     my_step_size;
      int     my_elements;

      // If this is changed, MaxIndexInSegment() has to be modified
      ShmP<T> my_array;
      T       my_default;

      ObjectArray( const ObjectArray& ) { /* not implemented */ }
};


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template<class T> class Object2dArray : public BaseSharedObject
{
   public:
      Object2dArray( const ev_ShmDebugInfo& the_info,
		     const T&               the_default,
		     int                    the_a_step   = 1,
		     int                    the_a_start  = 0,
		     int                    the_b_step   = 1,
		     int                    the_b_start  = 0,
		     int                    the_2Xs_step = 0,
		     int                    the_max_step = 0 );
      Object2dArray( const ev_ShmDebugInfo& the_info     = BASE_SHMINFO,
		     int                    the_a_step   = 1,
		     int                    the_a_start  = 0,
		     int                    the_b_step   = 1,
		     int                    the_b_start  = 0,
		     int                    the_2Xs_step = 0,
		     int                    the_max_step = 0 );
      Object2dArray( const Object2dArray<T>& the_array,
		     const ev_ShmDebugInfo&  the_info = BASE_SHMINFO );
      ~Object2dArray( void );

      Object2dArray<T>& operator=( const Object2dArray<T>& the_array );

      ObjectArray<T>& operator[]( int the_index );
      const ObjectArray<T>& operator[]( int the_index ) const;

      const T& GetDefault( void ) const;

      int GetSize( void ) const { return my_array.GetSize(); }
      int LargestDefined( void ) const { return my_array.LargestDefined(); }

      // returns the largest LargestDefined() in all the rows of this array.
      int LongestRow( void ) const;

      // return the largest LargestIndex() in all the rows of this array.
      int LargestIndex( void ) const;

      void PreSize( int the_index );
      void PreSize( int the_a, int the_b );

      void Squeeze( int the_index );
      void Skootch( int the_index );

      void Swap( int the_idx1, int the_idx2 )
         { my_array.Swap( the_idx1, the_idx2 ); }
  
      void Zap( int the_index );
      void Zap( void );

      int IsNull( int the_index ) const;
      int IsNull( void ) const { return( my_array.GetSize() == 0 ); }

      void SetStepSize( int the_step ) { my_array.SetStepSize( the_step ); }
      void SetBStepSize( int the_step );

      int  GetStepSize( void ) const  { return my_array.GetStepSize(); }
      int  GetBStepSize( void ) const { return my_b_step; }

      const BaseSharedShmP< ObjectArray<T> >* GetArray() const
         { return my_array.GetArray(); }

      void DebugDump( FILE* the_file = stdout, int the_indent = 0 ) const;

   private:
      const T& getDefault( void ) const { return my_default; }

      BaseSharedShm1D< ObjectArray<T> > my_array;
      T                                 my_default;
      int                               my_b_step;
      int                               my_b_start;
      int                               my_2Xs_step;
      int                               my_max_step;
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

#include <ObjectArray.cxx>

//------------------------------------------------------------------------------
#endif // OBJECTARRAY_HXX
