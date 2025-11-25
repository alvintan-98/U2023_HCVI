//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
//
// EVXAInternalStatus.hxx
//		   This class holds the status code and buffer for the
//                 EVXA classes.  The design calls for the first non-ok
//                 status to be maintained if subsequent calls return
//                 non-ok status.  The first error is saved.  The way
//                 to get around this is to use the force methods.
// 
//////////////////////////////////////////////////////////////////////
#ifndef EVXA_INTERNAL_STATUS_HXX
#define EVXA_INTERNAL_STATUS_HXX

#ifndef EVXA_HXX
#include "EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#endif

#ifndef STSHXX
#endif

#ifndef _HSTRING_HXX
#include "classlib/hstring.hxx"
#endif


class EVXAInternalStatus {
private:
    EVXAInternalStatus(const EVXAInternalStatus&);
    EVXAInternalStatus& operator= (const EVXAInternalStatus&);

    void update();

    STS d_sts;
    EVXAStatus d_code;
    HString d_buffer;


public:
    EVXAInternalStatus();
    ~EVXAInternalStatus();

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

