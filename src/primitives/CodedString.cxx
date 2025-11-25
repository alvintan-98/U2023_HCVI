
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <primitives.h>
#include <CodedString.hxx>

// List of special characters require special processing
static char SCharList[] = { '/', '`', '*', '"', '\\', '\'', '{', '}' };
char *CodedString::specialCharList = NULL;

CodedString::
CodedString(const char *str)
{
    if (specialCharList == NULL)
	specialCharList = SCharList;

    buffer = NULL;
    if (str != NULL)
        buffer = new char[strlen(str) * 2 + 1];
}

CodedString::
~CodedString()
{
    delete [] buffer;
}

const char* CodedString::
GetEncodeString(const char *str)
{
    if (str == NULL)
	return( NULL);

    delete [] buffer;

    buffer = new char[strlen(str)*2+1];

    int strpos = 0;
    int len = strlen(str);
    int ii = 0;
    for (ii = 0; ii < len; ii++)
    {
	if (IsSpecialCharacter(str[ii])) 
	    buffer[strpos++] = '\\';
	buffer[strpos++] = str[ii];
    }
    buffer[strpos] = str[ii];
    return buffer;
}

const char* CodedString::
GetDecodeString(const char *str)
{
    if (str == NULL)
	return( NULL);

    delete [] buffer;
    buffer = new char[strlen(str)*2+1];

    int strpos = 0;
    int len = strlen(str);
    int ii = 0;;
    for (ii = 0; ii < len; ii++)
    {
	if (str[ii] == '\\' && IsSpecialCharacter(str[ii+1])) 
	    buffer[strpos++] = str[++ii];
        else
	    buffer[strpos++] = str[ii];
    }
    buffer[strpos] = str[ii];
    return buffer;
}

boolean CodedString::
IsSpecialCharacter(char ch)
{
    for (int ii = 0; ii < EV_DIM(SCharList); ii++)
    {
	if (ch == specialCharList[ii])
	    return(TRUE);
    }
    return(FALSE);
}
