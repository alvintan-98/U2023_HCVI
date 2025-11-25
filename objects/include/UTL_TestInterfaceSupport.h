////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer (bayer)
// Module:      UTL_TestInterfaceSupport.h
// Created:     Monday July 10, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/10/08       Initial implementation
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/test_interface_support/CallbackFunction.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_TESTINTERFACESUPPORT_H)
#define UTL_TESTINTERFACESUPPORT_H

#include <Unison.h>
#include <vector>

class TestCallback {
    public:
        enum { Bool, Int, UInt, Float, TMResult } type;
        union {
    	    CallbackBool     b;
    	    CallbackInt      i;
    	    CallbackUnsigned u;
    	    CallbackFloat    f;
            CallbackTMResult tm;
        } callback;
    
        TestCallback(CallbackBool     cbck) : type(Bool)     { callback.b  = cbck; }
        TestCallback(CallbackInt      cbck) : type(Int)      { callback.i  = cbck; }
        TestCallback(CallbackUnsigned cbck) : type(UInt)     { callback.u  = cbck; }
        TestCallback(CallbackFloat    cbck) : type(Float)    { callback.f  = cbck; }
        TestCallback(CallbackTMResult cbck) : type(TMResult) { callback.tm = cbck; }
	~TestCallback() {}
    
    private:
        TestCallback(); // not allowed
};

class UTL_CallbackFunctionStack {
    public:

        // Call the callback and force the return into true/false for compatibility
        // with the older system.
        static bool CallCallbackTF(int site);
	static BoolM CallCallbackTF();

        // Call the callback and force the return into TMResult for Shmoo
	static TMResultM CallCallbackTMResult();

        static bool ValidCallback();

    private:
        static void PushCallback(TestCallback callback);
        static void PopCallback();

        static std::vector<TestCallback> stack;

        friend class UTL::CallbackFunction;
};

#endif // UTL_TESTINTERFACESUPPORT_H
