#ifndef SHARED_STRING_HXX
#define SHARED_STRING_HXX


/*************************************************************************************************

	These classes implement "shareable strings" that reside in shared memory.

	Normally, (in C and enVision) strings are implemented as a pointer to the beginning of
	continguous memory locations that contains the string (the ASCII characters). The pointer
	is what is passed around and saved in other data structures, the ASCII characters
	themselves are not normally copied (somewhat expensive). The problem is when there are
	several copies of the pointer to a string distributed around the software, and someone
	wants to change the string itself. If the new string is longer than the original string,
	then often we must allocate more memory somewhere else to contain the new string. However,
	all the old pointers are pointing to the wrong area.

	These classes implement a dual pointer scheme. The SharedStringData class is an object
	of fixed size. An object of this class is never relocated once established in memory.
	It contains a pointer to where the ASCII string resides in memory. Other parts of software
	may contain pointers to it (the SharedStringData), but it contains the only pointer to
	the string. Therefore the location of the string can be easily moved in memory since only
	one object cares where it is. Other software can easily point to the SharedStringData since
	they don't need to worry about it moving in memory.

	The SharedString class is a pointer to a SharedStringData and is intended to be used by
	software as a string pointer. It works closely with the SharedStringData class to
	deal with the strings, including deleting the ASCII strings when there are no more
	interested SharedStrings.

	Thus there can be several SharedString objects all "pointing" to the same ASCII string through
	the same (hidden from the user) SharedStringData object. The SharedString object provides
	access to the user.

	
 *************************************************************************************************/


#include <primitives.h>
#include <tr_typedefs.h>
#include <sm_chrptr.hxx>
#include <BaseSharedObject.hxx>

#include <array_typedefs.hxx>
#include <shmptr_template.hxx>

class SharedStringData;
class SharedString;
class SharedStringArray;

/***************************************************************************************************
				class SharedStringData
 ***************************************************************************************************/

class SharedStringData : public BaseSharedObject {
    /* This class represents a string that can be used by multiple parent objects. When a parent
       object is interested in using one of these strings, it calls IncUsageCount(), and when it is
       done, it calls DecUsageCount(). When the UsageCount is zero, the string is no longer in use,
       and the object is free to delete itself from memory. */
public:
    enum StringStatus {
	IsEmpty = 0x01
    };
private:
    SharedStringData ();
    ~SharedStringData ();
    void SetString (const char *, const ev_ShmDebugInfo&);
    const char* GetString () const;	/* Blank for NULL strings and !StringAvailable() */
    const char* GetFullString () const;	/* Keyword for !StringAvailable() */
    int IncUsageCount ();	       /* Increase the number of objects looking at this string by
				          one. */
    int DecUsageCount ();	       /* Decrease the number of objects looking at this string by
				          one. */

    boolean StringAvailable() const;	/* Returns TRUE if this contains a valid string. False if
						not initialized (or Zapped) */
    TransCounter64 GetTransactionCount() const;
    void Zap();

    sm_chrptr String;		       /* This is the string that everyone is interested in looking
				          at. */
    int UsageCount;		       /* How many objects are currently looking at this object.
				          When the UsageCount is zero, this object is free to
				          delete itself from memory. */
    TransCounter64 TransactionCount;		/* "Time" of the last change to the string. */
    StringStatus Flags;
    void DebugDump(FILE *fout = stderr, int indent=0) const;

    friend class SharedString;
};					/* Class SharedString */

/***************************************************************************************************
				class SharedString
 ***************************************************************************************************/

class SharedString : public SharedStringDataPtr {
    /* This class is the only interface to the SharedStringData class. Each object that needs a
       reference to a shared string should contain a SharedString and only call member functions on
       that. */
public:

    SharedString (const char*str, const ev_ShmDebugInfo&);

    SharedString (const SharedString & handle);

    SharedString (const SharedStringData & str);
    ~SharedString ();

    // D. Snitily, LTXsj20430:
    // When I added an arg to the constructor that takes a char*, then calls like
    //    SharedString s("foo")
    // still compiled because this one got called
    //    SharedString (const shmptr & handle);
    // So I got rid of that shmptr constructor and added this new constructor and
    // this version of operator=. The new constructor can be used to replace code
    // like this: 
    //     SharedString myString(SHMNULL) or  SharedString myString = SHMNULL
    // with 
    //     SharedString myString(FALSE)
    // and can be used as the default constructor (a replacement for the fact that
    // the original char* constructor had a str=NULL default arg). 
    // The addition of the operator= still allows this:
    //    my_shared_string = SHMNULL;
    // to compile and work equivalently to what was a construction of a SharedString
    // from the SHMNULL followed by a call to operator=(const SharedString &).
    //
    // NOTE: this operator= should ONLY be used to assign SHMNULL to this SharedString!!
    // NOTE: The constructor was made explicit to prevent it from trying to cast from
    //       other base types and therefore giving bizzarre error messages.
    explicit SharedString (boolean allocate = TRUE);
    void operator = (const SharedString & handle);

    /* Here are several ways to get the string (for various compatibility reasons. Use GetString() for new code. */
    const char* GetString () const;
    //const char* operator-> () const;
    operator const char*() const;
    operator char*() const;
    const char* GetFullString () const;	/* Substitutes keyword for !StringAvailable() and NULL */

    void SetString (const char *str, const ev_ShmDebugInfo&);
    void strcpy (const char *str, const ev_ShmDebugInfo&); /* Use SetString() instead. This is for compatiblity with sm_chrptr. */
    boolean Cmp (const SharedString & handle) const;
    /* Compares to see if this and handle refer to equivalent string. That is, are the handles
       identical, or are the strings that the handles represent equivalent (i.e. they strcmp() to
       zero). Returns true if they are the same (note that "" and NULL are considered equal). */

    void Init();			/* Useful if the SharedString is SHMNULL - this will cause it to claim its own
						unique StringData. Never harmful. Use this on a SHMNULL value to make
						it contain its own unique data. */
    boolean StringAvailable() const;
    void Zap();				/* Removes the shared string. (affects all users of the sting). */
    TransCounter64 GetTransactionCount() const;

    const char* Id() const;
    void DebugDump(FILE *fout=stderr,int indent=0) const;

private:
    SharedStringData * dref () const;
    SharedStringData *GetSharedStringData () const;
    /* Acts just like a dref, but guarantees that a SharedStringData will be there */
};					/* Class SharedString */
 

/***************************************************************************************************
				SharedString Arrays
 ***************************************************************************************************/

class SharedStringArray:public SharedStringSimpleArray
{
private:
    SharedStringArray (const SharedStringArray & array);
  
public:
    SharedStringArray (const ev_ShmDebugInfo&, int step_size=1, int start_size=0);
    SharedStringArray (const SharedStringArray & array, const ev_ShmDebugInfo&);

    // diana, 11/2002: normal users of the array templates do not need to
    // overload these. But in this case, I defined SharedStringSimpleArray as a
    // Shm1D<SharedStringData> (because SharedString derives from
    // SharedStringDataPtr)  And I still want these operators to return a
    // SharedString not a ShmP<SharedStringData> 
    SharedString &operator[] (int index);
    SharedString &operator[] (int index) const;
};


class SharedStringIndirectArray;

class SharedString2dArray : public BaseSharedObjectArray
{
public:
        SharedString2dArray(const ev_ShmDebugInfo&);
        ~SharedString2dArray();

	const SharedString *Submit(ev_type, const char*);
	int MaxStringIndex(ev_type) const;
	const char* GetString(ev_type, int index) const;

        // D. Snitily, add for LTXsj20430, ~TestProg calls -- deletes the 
	// strings in the array.
        void Destruct();
  
      void DebugDump(FILE *fout=stderr, int indent=0) const;
      void DebugDump(FILE *fout, int indent,const char*) const
      { DebugDump( fout, indent ); }
      

private:
	SharedString* TableSearch(ev_type, const char*, boolean) const;
        const SharedStringIndirectArray& operator[](ev_type index) const;  /* Change for C++3.0 Neela 8/13/93 */

//following 2 functions are added for avoid hiding-base-function warning in WorkShop6 compiler
        const SharedStringIndirectArray& operator[](int index) const;
        SharedStringIndirectArray& operator[](int index);
};



#endif
