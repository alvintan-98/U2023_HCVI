

#include <stdlib.h>
#include <stdio.h>
#include <strings.h>
#include <primitives.h>
#include <EV_Buf.hxx>
#include <string.h>

/* Added the 3 following lines to initialize the static members.This is
   necessary for running under C++3.0.1  Neela 7/22/93. */

int EV_Buffer::loop_count = 0;
char* EV_Buffer::cur_ptr = NULL;
char EV_Buffer::buf[] = "";

const char *EV_Buffer::
Submit(const char *string)
{
	if (string == NULL)
		string = "";
	if (cur_ptr == NULL)
		cur_ptr = &buf[0];

	int len = strlen(string);
	EV_ASSERT2(len < EV_BUFFER_SIZE, "EV_Buffer::Submit(): String too long to fit in buffer (%d bytes > %d bytes)",
		len,EV_BUFFER_SIZE);

	if (len > (&buf[EV_BUFFER_SIZE-1] - cur_ptr)) {
		cur_ptr = &buf[0];
		loop_count++;
	}

	const char* rval = cur_ptr;
	while ((*cur_ptr++ = *string++))
		;

	return rval;
}

/* ***************************************************************************** */
#define EV_STR_BUF_MIN_SIZE	1024

EV_StrBuff::
EV_StrBuff (int size) : Buff (NULL), BuffLen (size), NextPos (0)
{
    if (BuffLen < EV_STR_BUF_MIN_SIZE)
	BuffLen = EV_STR_BUF_MIN_SIZE;
    Buff = new char[BuffLen];
    tr_assert (Buff != NULL);
}

EV_StrBuff::
~EV_StrBuff ()
{
    if (Buff != NULL) delete [] Buff;
    Buff = NULL;
    BuffLen = 0;
    NextPos = 0;
}

const char *EV_StrBuff::
Submit (const char *str)
{
    if (str != NULL) {
	int len = strlen (str) + 1;
	if (len <= BuffLen) {
	    tr_assert (Buff != NULL);
	    if ((NextPos + len) >= BuffLen)
	    	NextPos = 0;
	    char *Ret = &Buff[NextPos];
	    strcpy (Ret, str);
	    NextPos += len;
	    return Ret;
	}
    }
    return NULL;
}

