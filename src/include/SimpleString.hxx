//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// SimpleString.hxx  --  A simple string class header file
//
//     NOTE:  the source file lives in /vobs/src/focus_cal/tc_code
// 
//////////////////////////////////////////////////////////////////////
#ifndef SIMPLESTRING_HXX
#define SIMPLESTRING_HXX

//#include <>

class SimpleString
{
private:

    // Variables
    char *StrPtr;
    int   StrLen;

    // Unused Constructors
    SimpleString(const SimpleString&);

    // Functions
    void Release();// cleans up allocated memory
    void Init();// alloc and initialize to empty string
    
public:
    
    // Constructors
    SimpleString();
    SimpleString(const char *);
    
    // Destructor
    ~SimpleString();
    
    // Properties
    int GetLength() const;// includes the terminator

    // Retreival
    char *Get() const;// return the stored string
    
    // Manipulation
    void Set(const char *s);// dealloc/realloc and set string to s
    // dealloc/realloc and set string to formatted, variable input args; akin to sprintf()
};


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

