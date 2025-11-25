#ifndef BSO_HXX
#define BSO_HXX
    
//      
// Copyright: (C) Trillium a division of LTX 1992.
//                All rights reserved
//
    
/******************************************************************************

     SourceFile Location: 4gl/class/symtab/BaseSharedObject.cxx

******************************************************************************/

#include <sys/types.h>
#include <stdio.h>
#include <mtplib/mtp_boolean.h>

class ev_ShmDebugInfo;

//
//			BaseSharedObject
//

// Implements a class which all objects in shared memory should be derived
// from. This class knows how to construct itself and derived classes in shared
// memory, and provides a couple of "useful" routines for debugging. This is the
// only place in enVision where the memory for shared data structures should be
// allocated and deallocated. The operator new() allocates the space in shared
// memroy, and the operator delete() deallocates it. This class should be
// considered an Abstract Base Class: there should be no objects of this class
// directly, its only purpose is to provide a base from which other classes can
// be derived. (Note that in this implementation it is not considered an
// Abstract Base Class by C++ since there are no virtual functions.)
//
// Note: all the member functions below (except Indent()) require the shared
// memory semaphore to have been acquired by the caller! Often, the checking of
// this semaphore is turned off internally, for performance reasons.
// 
class BaseSharedObject
{
  private:
    static const int indent_step;
			// Used by Indent(), it is how many spaces are in the
			// indent string per level passed in. For DebugDump()s. 
				
    void *operator new(size_t);
			// Define this as private so that anyone trying to call it 
                        // gets a compile error. We want to force use of the new version 
                        // below with the ev_ShmDebugInfo arg.

  protected:
    BaseSharedObject();
    ~BaseSharedObject();
    
  public:
    void *operator new(size_t, const ev_ShmDebugInfo &debugInfo) throw ();
			// Allocates a block in shared memory of the requested
			// size. 
    void operator delete(void *);
    const char *to_cmd_line() const;
			// Returns this object's shared memory address. For
			// debugging an for command line argument (allows us to
			// pass an object's address to a tool as a command line
			// argument - the shmptr class provides capabilities to
			// convert this address to a virtual address). This
			// routine is here primarily for historical reasons. 

    BaseSharedObject(const BaseSharedObject&);
			// Intend to make this private in the future, once all
			// dependent code has been modified (DVO 10/2/92). 

    BaseSharedObject& operator=(const BaseSharedObject&);
			// Intend to make this private in the future, once all
			// dependent code has been modified (DVO 10/2/92). 

    static const char *Indent(int indent);
			// To be used by DebugDump()s.

			// The following routines are intended to be overloaded
			// in derived classes. The provide an interface for
			// debugging. 
    void DebugDump(FILE *fout = stderr, int indent=0)	const;
			// Intended to output the contents of the object in a
			// form useful to an enVision development programmer.
			// Should dump as much information as is useful and
			// error on the side of verboseness. fout is where the
			// information should be written. indent should be
			// passed to Indent(), the result of Indent() should be
			// the first string printed on each line. A DebugDump()
			// of one object that calls a DebugDump() of another
			// should pass its own indent+1 (to provide a view of
			// object nesting). 

    const char *Id() const;
			// a short (portion of a line) description of the
			// object. Generally, its type, name and address. Used
			// in TR_DEBUG()s, etc. to provide debugging information
			// to enVision development programmers. 

    static boolean DumpEnable(FILE *fout, const char* selector,
			      const char* section, const char* description);
			// Intended for selecting sections in a DebugDump. Many
			// objects contain (directly or indirectly) a tremendous
			// amount of information, hence a complete DebugDump is
			// very large (some are thousands of lines). This is
			// intended to provide a selecting mechanism some we can
			// dump just the desired sections of an object. Intended
			// to be used with the 3 argument version of DebugDump()
			// - the 3rd argument is a character string indicating
			// the desired section. This routine is used in the
			// implementation of DebugDump() to control whether a
			// particular section should be dumped or not: 
			 
			// void X::DebugDump(FILE*fout, int indent,
			//                   const char*selector)
			// {
			//     //dump header stuff
			//     if (DumpEnable(fout,selector,"SectionA",
			//                    "SectionA blah blah"))
			//     {
			//         ... // dump data applicable to SectionA
			//     }
			//     if (DumpEnable(fout,selector,
			//         "SectionB", "SectionB blah blah"))
			//     {
			//	   ... // dump data applicable to SectionB
			//     }
			//     ... // more sections
			//     // dump wrap-up message
			// };

			// The section string should be a single identifying
			// name for some portion of the object (it should not
			// contain any spaces). The selector string is a list of
			// 0 or more strings - each taken as a section to match
			// agains. DumpEnable() checks to see if a particular
			// section should be dumped by comparing the selector
			// string with the section string. If the section is
			// contained in the selector string - it returns TRUE.
			// DumpEnable() deals with the following special cases
			// for selector:
    
			// "help" or "?" - always return FALSE,
                        //                 but dump to fout the section
			//                 name (the section string) and also its
			//                 description. Intended to allow a
			//                 caller to see what sections are
			//                 available. 
			// "all"         - always return TRUE.
			// 
};

#endif
