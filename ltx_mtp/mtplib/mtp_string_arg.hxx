//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_string_arg.hxx  --
//
// Description:
//   Use this for string values that need to be passed around to various MTP
//   processes. This class knows how to pack and unpack itself into an IPC_MSG. 
// 
//////////////////////////////////////////////////////////////////////
#ifndef MTP_STRING_ARG_HXX
#define MTP_STRING_ARG_HXX

#include "mtplib/mtp_boolean.h"
#include "include/ipc_msg.hxx"

class MTP_StringArg
{
  public:
    MTP_StringArg();
    MTP_StringArg(const MTP_StringArg&);
    MTP_StringArg(const char* str);
    MTP_StringArg(IPC_MSG& msg, STS& sts);
    ~MTP_StringArg();

    const MTP_StringArg& operator=(const MTP_StringArg&);
    const MTP_StringArg& operator=(const char*);
    operator const char*() const;
    
    void Write(IPC_MSG&, STS& sts);

    boolean operator==(const MTP_StringArg& other) const;
    boolean operator!=(const MTP_StringArg& other) const;
  private:
    char* string;
    int stringlen;
};

inline MTP_StringArg::
MTP_StringArg()
  : string(NULL),
    stringlen(-1)
{
}

inline MTP_StringArg::
MTP_StringArg(const MTP_StringArg& other)
  : string(NULL),
    stringlen(-1)
{
    if (other.string != NULL)
    {
        stringlen = other.stringlen;
        string = new char[stringlen + 1];
        strcpy(string, other.string);
    }
}

inline MTP_StringArg::
MTP_StringArg(const char* str)
  : string(NULL),
    stringlen(-1)
{
    if (str != NULL)
    {
        stringlen = strlen(str);
        string = new char[stringlen + 1];
        strcpy(string, str);
    }
}

inline MTP_StringArg::
MTP_StringArg(IPC_MSG& msg_arg, STS& sts)
  : string(NULL),
    stringlen(-1)
{
    msg_arg.read_data(&stringlen, sizeof(stringlen), sts);
    if (stringlen >= 0)
    {
        string = new char[stringlen + 1];
        msg_arg.read_data(string, stringlen+1, sts);
    }
}

inline MTP_StringArg::
~MTP_StringArg()
{
    delete [] string;
}

inline const MTP_StringArg& MTP_StringArg::
operator=(const MTP_StringArg& other)
{
    if (this != &other)
    {
        if (string != NULL)
        {
            delete [] string;
            string = NULL;
        }
        stringlen = other.stringlen;
        if (stringlen >= 0)
        {
            string = new char[stringlen + 1];
            strcpy(string, other.string);
        }
    }
    return *this;
}

inline const MTP_StringArg& MTP_StringArg::
operator=(const char* str)
{
    if (string != NULL)
    {
        delete [] string;
        string = NULL;
        stringlen = -1;
    }
    if (str != NULL)
    {
        stringlen = strlen(str);
        string = new char[stringlen + 1];
        strcpy(string, str);
    }
    return *this;
}

inline MTP_StringArg::
operator const char*() const
{
    return string;
}

inline void MTP_StringArg::
Write(IPC_MSG& msg_arg, STS& sts)
{
    msg_arg.write_data(&stringlen, sizeof(stringlen), sts);
    if (stringlen >= 0)
        msg_arg.write_data(string, stringlen + 1, sts);
}

inline boolean MTP_StringArg::
operator==(const MTP_StringArg& other) const
{
    if (this == &other)
        return TRUE;

    if ((string == NULL) && (other.string == NULL))
        return TRUE;

    if ((string != NULL) && (other.string != NULL))
    {
        if (strcmp(string, other.string) == 0)
            return TRUE;
    }
    return FALSE;
}

inline boolean MTP_StringArg::
operator!=(const MTP_StringArg& other) const
{
    return operator==(other) ? FALSE : TRUE;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

