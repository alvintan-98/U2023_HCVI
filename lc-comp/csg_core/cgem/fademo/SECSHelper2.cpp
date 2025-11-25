#include <SECSHelper2.h>

const char* getS9ErrDesc(S9ErrType errType)
{
    if (errType == eUDN)
    {
        return "Unrecognized device type";
    }
    else if (errType == eUSN)
    {
        return "Unrecognized stream type";
    }
    else if (errType == eUFN)
    {
        return "Unrecognized function type";
    }
    else if (errType == eIDN)
    {
        return "Illegal data";
    }
    else if (errType == eTTN)
    {
        return "Transaction timer timeout";
    }
    else if (errType == eDLN)
    {
        return "Data too long";
    }
    else if (errType == eCTN)
    {
        return "Conversation timeout";
    }
    else
    {
        return "Unknown S9 error";
    }
}

const char* getACKC7Desc(SECS_B ACKC7)
{
    if (ACKC7 == 0)
    {
        return "Accepted";
    }
    else if (ACKC7 == 1)
    {
        return "Permission not granted";
    }
    else if (ACKC7 == 2)
    {
        return "Length error";
    }
    else if (ACKC7 == 3)
    {
        return "Matrix overflow";
    }
    else if (ACKC7 == 4)
    {
        return "PPID not found";
    }
    else if (ACKC7 == 5)
    {
        return "Mode unsupported";
    }
    else
    {
        return "ACKC7 Other error";
    }
}

const char* getHCACKDesc(SECS_B HCACK)
{
    if (HCACK == 0)
    {
        return "Acknowledge, OK";
    }
    else if (HCACK == 1)
    {
        return "Command does not exist";
    }
    else if (HCACK == 2)
    {
        return "Can not perform now";
    }
    else if (HCACK == 3)
    {
        return "At least one parameter is invalid";
    }
    else if (HCACK == 4)
    {
        return "Acknowledge, deferred run";
    }
    else if (HCACK == 5)
    {
        return "Rejected, already in desired condition";
    }
    else if (HCACK == 6)
    {
        return "No such object exists";
    }
    else
    {
        return "HCACK other error";
    }
}
