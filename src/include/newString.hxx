// A string class that allocates space with new
// rrvt 5/9/01

/*
  This class provides some basic string functionality along with the confort of knowing that
  the heap memory will be restored to the heap when the object is deleted.  Note, any object
  in which a NewString object is placed must be "deleted" using the C++ delete operator.
  
  The object may be created with no initial value, a string, an integer or another 
  NewString.  In all cases but the default case (no initial value) a NewString will be 
  created by allocating space from the heap and copying the string (if any) into the space.
  
  One may index into the object to set or retrieve characters from the NewString object, for
  example:
  
    char      ch;
    NewString t("abcdef");      ch = t[3];      // will yield 'd' (remember 0 indexing)
                                t[2] = 'x';     // will replace c with x in string.
  
  One may use indirection to extract a pointer to the string object.  Furthermore the 
  (char*) cast operator extracts a pointer to the string object so that a NewString may be
  used wherever a char* may be used or where a NewString may be cast to a char* for example:
  
    NewString t("abcdef");    printf("display t = '%s'\n", *t);             // or
                              printf("display t = '%s'\n", (char*) t);
  
  One may assign a new value to the NewString object and the old space will be returned to
  the heap if necessary and new space assigned, for example:
  
    NewString t;            t = "abc";
    NewString t1("xyz");    t = t1;
  
  One may catenate a char* string or a NewString to a NewString (e.g. with ns += "abc";).
  This is the more efficient catenation function.
  
  One compute the length of the string (using the old faithful strlen) with length(), for 
  example:
  
    NewString t("abcdef");      lng = t.length();       // returns 6
    
  One may determine if the first characters of a NewString match a given character string 
  or NewString using the hasPrefix(char*) function, for example:
  
    NewString t     ("A great long string");
    NesString prefix("A great");
    
      if (t.hasPrefix("A great")) {}                    // will succeed
      if (t.hasPrefix(prefix))    {}                    // will succeed
      
  One may determine absolute equality (and by complementing inequality) of two strings using
  the "==" operator.  The NewString may be compared against another NewString or a char*
  string (either order).  These functions are inlined and the ptrs are checked for zero 
  first.  Some examples:
  
    NewString t ("abc");
    NewString t1("xyz");
    
      if (t     ==    t1) {}                            // will fail
      if (t     == "abc") {}                            // will succeed
      if ("xyz" ==     t) {}                            // will fail
      
  One may catenate two or more strings together to form a new string.  There is a cheap 
  version of this and there is an expensive version.
  
  The cheap version is the operator "+=".  This "add to" operator means that a new string on
  the right hand side of the operator will be catenated to the string on the left hand side
  of the operator.  The left hand side must be a NewString and the right hand side may be a
  NewString or a char* string.  Some examples:
  
    NewString t("abc");
    NewString t1("ghi");
    
      t += "def";                                       // t will now contain "abcdef"
      t += t1;                                          // t will now contain "abcdefghi"
      
  The cost of the += operation is creating a new heap block, copying both strings (if
  present) to the new heap block and deleting the original heap block.
  
  The expensive catenate operator is the operator "+".  This add operator will catenate two
  operands at least one of which must be a NewString and then copy it to a temporary 
  NewString.  The temporary copy is then used as the return value of the operation.  Of 
  course the catenation is not to useful unless the data is stored somewhere and the 
  NewString assignement operator makes another copy.  Here is an example:
  
  NewString t;
  NewString t1("abc");
  NewString t2("def");
  
    t = t1 + "xyz";                                     // t will now contain "abcxyz"
    t = t1 + t2;                                        // t will now contain "abcdef"
    
  Final Note:
  
  The user of this class should never delete the character string directly!  The object when
  it leaves scope or when the NewString object is deleted will delete the character string.
  If the user has already deleted it, it will get deleted twice!  Bad news...    
*/


#ifndef NewString_hxx
#define NewString_hxx


#include <string.h>


class NewString {

char* stg;

public:

  NewString() {stg = 0;}

  NewString(const char* s);
  NewString(const char* s, int n);
  NewString(int         n);
  NewString(NewString&  s);
 ~NewString();

  void Init () { if (stg) delete [] stg; stg = 0; }
  char&      operator[](int i) {return stg[i];}

  char*      operator     *() {return stg;}
             operator char*() {return stg;}

  NewString& operator  =(const char* s);

  NewString& operator  =(NewString& s);

  NewString& operator +=(const char* s);

  NewString& operator +=(NewString& s);


  int   length() {return stg ? strlen(stg) : 0;}

  // hasPrefix returns true when argument is exactly the same as the first characters of the 
  // body of the NewString, for example:
  //
  //   NewString newStg("Now is the time");
  //   char*     foo =  "Now is ";
  //
  //     newStg.hasPrefix(foo)     returns true

  int   hasPrefix(char* prefix) 
                        {return prefix && stg && strncmp(stg, prefix, strlen(prefix)) == 0;}

  int   hasPrefix(NewString& prefix) 
                       {return *prefix && stg && strncmp(stg, prefix, strlen(prefix)) == 0;}

private:

  void makeCopy(const char* s);
  };


inline int operator ==(NewString&  lhs, const char* rhs) 
                                           {return *lhs &&  rhs && strcmp(*lhs,  rhs) == 0;}
inline int operator ==(const char* lhs, NewString&  rhs) 
                                           {return  lhs && *rhs && strcmp( lhs, *rhs) == 0;}
inline int operator ==(NewString&  lhs, NewString&  rhs)
                                           {return *lhs && *rhs && strcmp(*lhs, *rhs) == 0;}

// Catenate two strings and return a temporary string
// Note:  This creates TWO copies of the final string (and there is no way to avoid this).  
//        Assignment will make a THIRD copy (e.g. t = t0 + t1; where t, t0 and t1 are 
//        NewStrings).  The temporary string is not deleted immediately, but will be by the
//        end of the function.
//
//        Consider using the += operator above which for the example
//            t = t0; t += t1;
//        will copy t0 to t1, then copy the current content of t to a new char array and 
//        append t1.  I count only two copies of t0 and one of t1 (a better deal).  There is
//        no temporary string created when using the += operator.

NewString operator+(NewString&  lhs, NewString&  rhs);
NewString operator+(NewString&  lhs, const char* rhs);
NewString operator+(const char* lhs, NewString&  rhs);

#endif

