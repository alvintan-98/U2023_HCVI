//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
//
// EVXAInternalStatusSingle.hxx
//		   This class holds the status code and buffer for the
//                 EVXA classes.  The design calls for the first non-ok
//                 status to be maintained if subsequent calls return
//                 non-ok status.  The first error is saved.  The way
//                 to get around this is to use the force methods.
// 
//////////////////////////////////////////////////////////////////////
#ifndef EVXA_INTERNAL_STATUS_SINGLE_HXX
#define EVXA_INTERNAL_STATUS_SINGLE_HXX

#ifndef EVXA_HXX
#include "../evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#endif

#ifndef STSHXX
#endif

#ifndef _HSTRING_HXX
#include "classlib/hstring.hxx"
#endif


class EVXAInternalStatusSingle {
private:
    EVXAInternalStatusSingle(const EVXAInternalStatusSingle&);
    EVXAInternalStatusSingle& operator= (const EVXAInternalStatusSingle&);

    void update();

    STS d_sts;
    EVXAStatus d_code;
    HString d_buffer;


public:
    EVXAInternalStatusSingle();
    ~EVXAInternalStatusSingle();

    EVXAStatus code();
    int ok();
    const char *buffer();
    STS& sts();
    STS& operator()();
    EVXAStatus clear();
    void set(EVXAStatus code, const TEXT *format = 0, ...);
    void force(EVXAStatus code, const TEXT *format = 0, ...);
};

#endif

