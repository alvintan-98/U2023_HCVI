#pragma once
#include "evxa/EVXA.hxx"
#include "evxa/EVX_Streams.hxx"
#include "mtplib/mtp_boolean.h"

class TestheadConnection;
#include "evxa/EvxioStreamsClient.hxx"

#ifndef CLASS_MEMBER_OVERRIDE
#if GCC_VERSION > 40600 || defined(__clang__)
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

class ErrorSubscriber : public EvxioStreamsClient
{
public:
    ErrorSubscriber(char* tester_name);
    virtual ~ErrorSubscriber();

#if UNISON_RELEASE >= 420
    virtual void ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum) CLASS_MEMBER_OVERRIDE;
    virtual void ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum) CLASS_MEMBER_OVERRIDE;
#endif
};
