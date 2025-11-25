//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Types.hxx
// Created: Oct 14, 1994
// Description:
//
//UPDATED 10/2004 Brune
// folded generic_type into the multi_type class to allow for the actual data storage
// to be _my_type.  All of the previous functionality of generic_type is now included here.
// and generic_type is no longer built.


// ev_multi_my_type class is built on top of the ev_generic_type class (see
// Generic_Type.hxx for details). This class is the common interface for all the
// different multi_type classes that can occur. "_my_type" determines the type
// for which this class is being used.Before using this class the user has to
// define _my_type and ev_multi_my_type. This is usually done in the header files
// which include this file in turn. For example, if the user wanted to use this
// class to define a ev_multi_int32 object(i.e. each of the sites will have an
// integer value) then he does so by defining _my_type to be "int", and
// ev_multi_my_type to be "ev_multi_int32" in a header file and then includes
// "Multi_Type.hxx" in that header file (see Multi_Int32.hxx).A listing of all the
// available Multi_type classes can be seen in the master source include
// directory by doing "ls Multi_*.hxx".

// As its private data member this class has an object(namely generic_obj) of
// type ev_generic_type.Most of its operations are done via generic_obj. The
// default constructor of this class creates a single_valued object.This can be
// converted to a multi_valued object by invoking the indexing operator on a
// non_const object. A constant object of course cannot be changed and if
// labeled single_valued at creation will always be single_valued.

// Some of the types for which the multi_type classes are created will need
// arithmetic operations (e.g. ev_multi_int32 objects should be able to perform
// simple addition , subtraction etc.) while some classes (e.g. ev_multi_EV_Plid
// objects) cannot perform these functions. For this reason a variable
// "arith_type" is defined for such classes as ev_multi_int32 in their header
// files (see Multi_Int32.hxx). If this variable is defined then this class
// includes another header file namely Multi_Arith_Type.hxx which has all the
// arithmetic operations implemented in it.  Any variable (like arith_type,
// mod_type, print_type) that are defined in the various header files like
// Multi_Int32.hxx are all undefined in this file at the very end.
 
#include <stdio.h>
#include <string.h>
#include <type_traits>
#include <Multi_Print_Type.hxx>
#include <Multisite.hxx>

#ifndef _my_type
    #if 0
        #define _my_type double
    #else
        #error Not self-compilable
    #endif
#endif

class ev_multi_my_type 				
{					
  public:
	enum GT_State		// These can be passed into the constructors of
			// multitypes to set to pass special information to the
			// tester. 
	{
    		GT_NORMAL,
    		GT_AUTO_RANGE,
    		GT_NO_CHANGE,
    		GT_BAD_VALUE,
    		GT_AMBIGUOUS_VALUE,
    		GT_NO_VALUE
	};
						
    static const ev_multi_my_type NIL;
			// Null object of this class.
    
    ev_multi_my_type()
      : my_status(SingleValue),
        my_state(GT_NO_VALUE),
	reference_pointer(NULL)

			// Default constructor.
    {
        clearArray( values, ev_MaxSite + 1 );
    }

    ~ev_multi_my_type() {}
    ev_multi_my_type(_my_type val)
			// Constructor that takes a value to be assigned to the
			// first index of the array.
      : my_status(SingleValue),
        my_state(GT_NORMAL),
	reference_pointer(NULL)
    {
        clearArray( values, ev_MaxSite + 1 );
	FastAssign(val);
    }

    ev_multi_my_type(const ev_multi_my_type& other)
    {
       (*this) = other;
    }

    ev_multi_my_type(_my_type *ptr)
      : my_status(My_TypeReference),
	my_state(GT_NORMAL),
	reference_pointer(ptr)
    {
        clearArray( values, ev_MaxSite + 1 );
    }

    ev_multi_my_type(GT_State state)
      : my_status(SingleValue),
	my_state(state),
	reference_pointer(NULL)
    {
        clearArray( values, ev_MaxSite + 1 );
    }

    GT_State GetState() const
    {
	return my_state;
    }
    const ev_multi_my_type& SetState(GT_State state)
    {
	my_state = state;
	return *this;
    }

    void SetSingleValued() { my_status = SingleValue; }

						
    const ev_multi_my_type& operator=(const ev_multi_my_type& other)
    {
       if (this == &other)
            return *this;
       my_status = other.my_status;
       my_state = other.my_state;
       switch (my_status)
       {
            case MultiValue:
                  copyArray (values, other.values, ev_MaxSite + 1);
                break;
           case SingleValue:
              values[1] = other.values[1];
          break;
           case My_TypeReference:
              reference_pointer = other.reference_pointer; 
               break;
           default:
              break;
       }
       return *this;

    }
				  // The following operator overloading are used
				  // for TestMethods which only used for single
				  // site operations.
    const ev_multi_my_type& operator=(_my_type val)
    {
	FastAssign(val);
	return *this;
    }
    
    operator _my_type () const;
    
    bool operator==(const _my_type ) const;
    bool operator!=(const _my_type) const;
    bool operator>(const _my_type ) const;
    bool operator>=(const _my_type) const;
    bool operator<(const _my_type) const;
    bool operator<=(const _my_type) const;

    bool operator==(const ev_multi_my_type& ) const;
    bool operator!=(const ev_multi_my_type&) const;
    bool operator>(const ev_multi_my_type& ) const;
    bool operator>=(const ev_multi_my_type&) const;
    bool operator<(const ev_multi_my_type&) const;
    bool operator<=(const ev_multi_my_type&) const;

    _my_type& operator[](ev_SiteNumber index);
    /* diana -- outline this --
    _my_type& operator[](ev_SiteNumber index)
			// The indexing operator is to be used only by non_const
			// ev_multi_my_type objects.If the object is
			// multi_valued it just returns the contents of the
			// array at the specified index. If the object is
			// single_valued and the index is 1 then this function
			// returns the contents at index 1 of the array and does
			// not do anything else. However if the object is
			// single_valued and the index is > 1, then this
			// operator will copy the contents at index 1 into all
			// the available sites and label the object
			// multi_valued.
    {
        EV_ASSERT0 (index >= 0, "Calling ev_multi_my_type::operator[]() with index < 0 !"); 
        EV_ASSERT2 (index <= ev_MaxSite, "Calling ev_multi_my_type::operator[]() with index %d while max is %d\n",index,ev_MaxSite);


        if (my_status == SingleValue) ExpandToMultiValue ();

        if (my_status == MultiValue)
        {
             return (values[index]);
        }
	// the only other possibility is this case so I removed the if -BB
	// else if(my_status == My_TypeReference)
        else 
        {
              EV_ASSERT1 (index == 1, "Calling ev_multi_my_type::operator[]() for a My_TypeReference  with index (%d)  where index should be 1 !", index);
              return *reference_pointer;
        }


    }  
    */
  
    const _my_type& GetValue(ev_SiteNumber index) const
			// The GetValue function operates in a manner similar to
			// the indexing operator. It is a const function and
			// hence can be invoked from a const or a non_const
			// object. In case of a multi-valued object it returns a
			// constant reference to the content of the array at the
			// specified index. In case of a single_valued object it
			// always returns a constant reference to the content of
			// the array at index 1(even if index is > 1). This
			// function does not flatten the array by copying the
			// contents of index 1 into all the other indexes.
    {
        EV_ASSERT0 (index >= 0, "Calling ev_multi_my_type::operator[]() const with index < 0 !");
        EV_ASSERT2 (index <= ev_MaxSite, "Calling ev_multi_my_type::operator[]() with index %d while max is %d\n",index,ev_MaxSite);
       switch (my_status)
       {
         case MultiValue:
				     //fprintf(stderr,"Inside GetValue, values[%d] = %d\n",index,values[index]);
           return (values[index]);
         case SingleValue:
           return (values[1]);  /* All sites would have same value, no need to flatten them */
         case My_TypeReference:
           EV_ASSERT1 (index == 1, "Calling ev_multi_my_type::operator[]() const for a My_TypeReference  with index (%d) where index should be 1 !\n", index);
           return *reference_pointer;
        }
       static _my_type retval;
       retval = _my_type();
       return retval;

    } 

    /*
    const char* GetString(ev_SiteNumber index) const
			// This is only used for when _my_type is char*
    {
	    return NULL;
    }
    */
    boolean IsMultiValued() const
			// IsMultiValued tells whether the object in question is
			// multi_valued or not.
    {
    	return (my_status == MultiValue ? ev_True : ev_False);

    } 

#ifdef print_type
    void DebugDump(FILE*fout=stderr,
		   unsigned int indent	       = 0,
		   const char* filter	       = NULL,
		   available_types type_to_use = print_type) const;
    
#if (PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_EV_COM || PHASE_EV_TOOLS || PHASE_EXEC_TOOLS || PHASE_ART)
    void LoadedSitesDebugDump(FILE*fout=stderr,
			      unsigned int indent	  = 0,
			      const char* filter	  = NULL,
			      available_types type_to_use = print_type) const;
#endif

#else
    void DebugDump(FILE*fout=stderr,
		   unsigned int indent	       = 0,
		   const char* filter	       = NULL,
		   available_types type_to_use = TYPE_INT) const;

#if (PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_EV_TOOLS || PHASE_EXEC_TOOLS || PHASE_ART)
    void LoadedSitesDebugDump(FILE*fout=stderr,
			      unsigned int indent	  = 0,
			      const char* filter	  = NULL,
			      available_types type_to_use = TYPE_INT) const;
#endif

#endif

#ifdef arith_type	
// This has inline definitions of
// all the possible arithmetic operations that can be performed on a
// ev_multi_my_type object.


    ev_multi_my_type operator+ (const ev_multi_my_type& other);
    ev_multi_my_type operator- (const ev_multi_my_type& other);
    ev_multi_my_type operator* (const ev_multi_my_type& other);
    ev_multi_my_type operator/ (const ev_multi_my_type& other);

    ev_multi_my_type& operator+= (const ev_multi_my_type& other);
    ev_multi_my_type& operator-= (const ev_multi_my_type& other);
    ev_multi_my_type& operator*= (const ev_multi_my_type& other);
    ev_multi_my_type& operator/= (const ev_multi_my_type& other);
    ev_multi_my_type& operator++ ();
    ev_multi_my_type& operator-- ();
    ev_multi_my_type& operator- ();


#ifdef mod_type
    ev_multi_my_type operator% (const ev_multi_my_type& other);
    ev_multi_my_type& operator%= (const ev_multi_my_type& other);
#endif

#endif

#ifdef mod_type
#undef mod_type
#endif

#ifdef print_type
#undef print_type
#endif

  private:			

    enum MyStatus
    {
	SingleValue,
	MultiValue,
	My_TypeReference
    } my_status;
    GT_State my_state;
    _my_type *reference_pointer;
    _my_type values[ev_MaxSite + 1];

    void ExpandToMultiValue ();
    /* Outlined
    {
        for (ev_SiteNumber ii = 1; ii <= ev_MaxSite; ii++)
	    values[ii] = values[1];
        my_status = MultiValue;
    }
	*/
    			
    void FastAssign(_my_type val)
    {
	(*this)[1] = val;
	SetSingleValued();
    }

    void _dump(FILE *fout, int sites, available_types which) const;

    template<typename T> void copyArray(T *dest, const T *src, const size_t count)
    {
        if constexpr (std::is_scalar<T>::value)
            memcpy(dest, src, sizeof(T) * count);
        else
            for (size_t i = 0; i < count; i++)
                dest[i] = src[i];
    }

    template<typename T> void clearArray(T *dest, const size_t count)
    {
        if constexpr (std::is_scalar<T>::value)
            memset(dest, 0, sizeof(T) * count);
        else if constexpr (std::is_object<T>::value)
            for (size_t i = 0; i < count; i++)
                dest[i] = T();
    }
};

// these need to be global to avoid customer code impact since they used to be global macros  -Brune 7/2004 GCC port
#ifdef arith_type	

    ev_multi_my_type EVt_ABS(ev_multi_my_type type);
    _my_type	     EVt_ABS(_my_type type);

#undef arith_type
#endif
