#include <string>
#ifndef XSTR_INCLUDE
#define XSTR_INCLUDE
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>

static const std::string whitespace(" \t\n\r\f\v");

XERCES_CPP_NAMESPACE_USE
// ---------------------------------------------------------------------------
//  This is a simple class that lets us do easy (though not terribly efficient)
//  trancoding of char* data to XMLCh data.
// ---------------------------------------------------------------------------
//##ModelId=404932F40100
class XStr
{
public :
    // -----------------------------------------------------------------------
    //  Constructors and Destructor
    // -----------------------------------------------------------------------
    //##ModelId=404932F60026
    XStr(const char* const toTranscode)
    {
        // Call the private transcoding method
        fUnicodeForm = XMLString::transcode(toTranscode);
    }

    //##ModelId=404932F60031
    ~XStr()
    {
        XMLString::release(&fUnicodeForm);
    }


    // -----------------------------------------------------------------------
    //  Getter methods
    // -----------------------------------------------------------------------
    //##ModelId=404932F60032
    const XMLCh* unicodeForm() const
    {
        return fUnicodeForm;
    }

private :
    // -----------------------------------------------------------------------
    //  Private data members
    //
    //  fUnicodeForm
    //      This is the Unicode XMLCh format of the string.
    // -----------------------------------------------------------------------
    //##ModelId=404932F6001D
    XMLCh*   fUnicodeForm;
};


#define X(str) XStr(str).unicodeForm()

// ---------------------------------------------------------------------------
//  This is a simple class that lets us do easy (though not terribly efficient)
//  trancoding of XMLCh data to local code page for display.
// ---------------------------------------------------------------------------
//##ModelId=404932F400D8
class StrX
{
public :
    // -----------------------------------------------------------------------
    //  Constructors and Destructor
    // -----------------------------------------------------------------------
    //##ModelId=404932F60008
    StrX(const XMLCh* const toTranscode)
    {
        // Call the private transcoding method
        fLocalForm = XMLString::transcode(toTranscode);
    }

    //##ModelId=404932F60013
    ~StrX()
    {
        XMLString::release(&fLocalForm);
    }


    // -----------------------------------------------------------------------
    //  Getter methods
    // -----------------------------------------------------------------------
    //##ModelId=404932F60014
    const char* localForm() const
    {
        return fLocalForm;
    }


private :
    // -----------------------------------------------------------------------
    //  Private data members
    //
    //  fLocalForm
    //      This is the local code page form of the string.
    // -----------------------------------------------------------------------
    //##ModelId=404932F503E6
    char*   fLocalForm;
};

#define Str(str) StrX(str).localForm()

inline void ltoStr(unsigned long data, char *str)
{
	sprintf(str, "%ld", data);
}

inline void lltoStr(unsigned long long data, char *str)
{
#if defined(_MSC_VER)
	sprintf(str, "%I64u", data);
#else
	sprintf(str, "%lld", data);
#endif
}

inline void ftoStr(double data, char *str)
{
	        sprintf(str, "%15.12f", data);
}

inline std::string XMLtrim(const std::string& str)
{
	std::string::size_type fpos = str.find_first_not_of(whitespace);
	if (fpos == std::string::npos) {
		return "";
	}
	std::string::size_type rpos = str.find_last_not_of(whitespace);
	return str.substr(fpos, (rpos - fpos) + 1);
}

#endif   //XSTR_INCLUDE
