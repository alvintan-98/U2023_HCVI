
#ifndef EV_CODEDSTRING_HXX
#define EV_CODEDSTRING_HXX

#include <stddef.h>
#include "mtplib/mtp_boolean.h"

class CodedString {
    public:
	CodedString(const char *str = NULL);
	~CodedString();

        /* add a '\' for all special chars in the string */
        const char *GetEncodeString(const char *str); 
        /* remove the '\' for all special chars in the string */
        const char *GetDecodeString(const char *str);

    private:
        // List of special characters require special processing
	static char* specialCharList;
	char *buffer;
        static boolean IsSpecialCharacter(char ch);
};

#endif
