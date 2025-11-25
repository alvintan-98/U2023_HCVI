#include "FaprocImpl.h"
#include "ProgramSessionImpl.h"
#include "evxa/MutexSupport.hxx"
#include "common.h"

using namespace std;

extern ProgramControl* programControl;

bool FaprocImpl::Invoke(string&& Command)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocInvoke(Command);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::InvokeParam(string&& Command, string&& Param)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocInvoke(Command, Param);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::InvokeSite(string&& Command, uint32_t Site)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocInvoke(Command, Site);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::InvokeParamSite(string&& Command, string&& Param, uint32_t Site)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocInvoke(Command, Param, Site);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::SetInt(string&& Token, int32_t Value)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocSet(Token, Value);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::SetSiteInt(string&& Token, int32_t Value, uint32_t Site)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocSet(Token, Value, Site);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::SetString(string&& Token, string&& Value)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocSet(Token, Value);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool FaprocImpl::SetSiteString(string&& Token, string&& Value, uint32_t Site)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocSet(Token, Value, Site);
    throwIfStatusNotOk(programControl);
    return true;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

int32_t FaprocImpl::GetInt(string&& Token)
{
#if UNISON_RELEASE >= 420
#if UNISON_RELEASE >= 1709
    EVXA_LONG value;
#else
    long value;
#endif

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocGet(Token, value);
    throwIfStatusNotOk(programControl);
    return value;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

int32_t FaprocImpl::GetSiteInt(string&& Token, uint32_t Site)
{
#if UNISON_RELEASE >= 420
#if UNISON_RELEASE >= 1709
    EVXA_LONG value;
#else
    long value;
#endif

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocGet(Token, Site, value);
    throwIfStatusNotOk(programControl);
    return value;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

string FaprocImpl::GetString(string&& Token)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string value;
    programControl->faprocGet(Token, value);
    throwIfStatusNotOk(programControl);
    return value;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

string FaprocImpl::GetSiteString(string&& Token, uint32_t Site)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string value;
    programControl->faprocGet(Token, Site, value);
    throwIfStatusNotOk(programControl);
    return value;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

std::vector<std::string> FaprocImpl::GetEquipmentList()
{
    std::vector<std::string> rval;
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocGetEquipmentList(rval);
    throwIfStatusNotOk(programControl);
    return rval;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void FaprocImpl::SendCommand(std::string&& Command, std::string&& StringParam, int32_t LongParam, bool BoolParam)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->faprocSendCommand(move(Command), move(StringParam), LongParam, BoolParam);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}
