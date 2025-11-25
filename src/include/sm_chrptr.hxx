#ifndef SM_CHRPTR_HXX
#define SM_CHRPTR_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: sm_chrptr.hxx - header file for the shared memory pointer class.

	Created: Don Organ  May 9, 1989

 ***************************************************************************/
#include <stdio.h>
#include <string.h>

#ifndef SHMPTR_HXX
#include <Shmptr.hxx>
#endif

#ifndef SHMEM_STRUCT_H
#include <shmem_struct.h>
#endif

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

// sm_chrptr is derived from the shmptr class. sm_chrptr is a class providing
//	shared memory pointers to character strings. The character strings
//	reside in shared memory. The pointers are not typical pointers, since
//	the shared memory may appear as different virtual addresses in different
//	processes.

class sm_chrptr : public shmptr {

        // sm_chrptr(const &sm_chrptr) purposely does not exist, please use
        // sm_chrptr(const sm_chrptr&, const ev_ShmDebugInfo &) instead.
        // 
        // This macro prevents its use at compile time by generating a warning or
        // an error (This should always be before the first private/public/protected
        // as the macro will modify the access level.)
        INVALIDATE_COPY_CONSTRUCTOR( sm_chrptr, "sm_chrptr(const sm_chrptr&, const ev_ShmDebugInfo &) should be used instead" );

        private:
                // After adding the debugInfo arg to the sm_chrptr(char*) constructor, 
                // calls to it continued to work because they first called shmptr(void*)
                //  and then sm_chrptr(shmptr&). Added this so that would no longer 
                // be possible.
                sm_chrptr(const char*);

      char* get_null_chrptr(); // get null character pointer
      bool  isPointingToNullChrptr( void );
      
	public:
		char *dref() const	{ return (char*)shmptr::dref(); };

		sm_chrptr() : shmptr()	{};	// Create a NULL pointer.
		sm_chrptr(const sm_chrptr&, const ev_ShmDebugInfo &);

		sm_chrptr(int sz, const ev_ShmDebugInfo &debugInfo);

		sm_chrptr( const char *p, const ev_ShmDebugInfo &debugInfo);
		sm_chrptr(const shmptr &p) : shmptr(p) {}; // Create a duplicate pointer.
		//sm_chrptr(const ev_ShmAddr &ds):shmptr(ds) { };

      ~sm_chrptr();
      void free( void );

		void test();

		char *operator()() const;
		operator char*() const;
		//const char* operator ->() const	{ return dref(); }
//		operator ev_ShmAddr() const  { return shmptr::operator ev_ShmAddr () ; };  /* Changed by Neela 6/23/93 */

		const char* GetString() const;	// Similar to dref()
		const char* GetStringSafe() const;	// Similar to GetString(), but will never return NULL ("" instead)
                std::string GetStdString() const { return (std::string(GetStringSafe())); }

		void strcpy(const char *p, const ev_ShmDebugInfo &debugInfo);
		void strncpy(const char *p, int len, const ev_ShmDebugInfo &debugInfo);

		void operator=(const sm_chrptr &p)	{ shmptr::operator=((shmptr&)p); };
                void operator=(const std::string &s)    { strcpy (s.c_str(), BASE_SHARED_SHMINFO); }

  // DLS, LTXun07844: After making the copy constructor private I started
  // getting these warnings:
  //   Warning: sm_chrptr::sm_chrptr(const sm_chrptr&) is not accessible from
  //            anyplace doing    my_sm_chrptr = my_shmptr
  // What this should have done was call the sm_chrptr(const shmptr &p)
  // constructor for the RHS, and then pass that to sm_chrptr::operator=.
  // That sequence would do a pointer copy. Instead if it really was doing
  // a sm_chrptr(sm_chrptr(const shmptr &p)) (which is of course redundant)
  // the result would have been a string copy.
  //
  // I added this version of operator= so that assignments like this
  //      my_sm_chrptr = SHMNULL
  // wouldn't have to be changed to
  //      my_sm_chrptr = sm_chrptr(SHMNULL)
  //
  // DLS - 8/27/2002, as part of CoreCleanup, no more SHMNULL, assignments like the
  // one above become
  //      my_sm_chrptr.SetNull()
  // so we don't need this operator anymore
  //
  //void operator=(const shmptr &p)	{ shmptr::operator=(p); };


  //
  // diana, 2/14/2003
  // Chrptr1dArray::operator[] use to return a sm_chrptr*, hence there was often
  // code written like this:
  //   Chrptr1dArray myArray;
  //      ...
  //   char *myString = (char*)(*myArray[index]);
  // As part of the CoreCleanup project, the Chrptr1dArray::operator[] was changed to
  // return a sm_chrptr&. Due to implicit casting on the part of C++, a line of code
  // such as the one above would still compile, but be wrong. Since myArray[index]
  // now returns a &, and the * in front of it wants a pointer to de-reference, the
  // implicit cast is that C++ calls sm_chrptr::operator char*() to create a pointer.
  // This is in addition to the explicit call to (char*) that is being done. Now we're
  // not exactly sure what the compiler does after that, but the end result is that
  // myString will be a bad pointer.
  //
  // By declaring this operator int*() the compiler will not be able to do the implicit
  // cast because it will be ambiguous whether it should choose operator char*() or
  // operator int*(). Note that operator int*() has no meaning for sm_chrptr and
  // therefore is not implemented. It's sole purpose is to avoid subtle bugs that
  // could be introduced if the programmer is not aware that the API changed.
  //
  operator int*() const;


  //
  // These functions are needed if you want to use sm_chrptr as the key in the new
  // EV_HashTable object
  //
  unsigned ComputeHashValue() const;
  bool MatchesHashKey(const sm_chrptr& key) const;
  void CopyHashKey(const sm_chrptr& key, const ev_ShmDebugInfo &debugInfo);
  void DebugDump(FILE *fout, int indent = 0) const;

  // tasatrya, SPR158552, 7/3/2015
  // ObjectArray needs for compilation
  int destroy( void ){ return 0; }
};

#endif

