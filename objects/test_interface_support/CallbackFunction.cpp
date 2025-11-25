////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Eric von Bayer (bayer)
// Module:  CallbackFunction.cpp
// Created: Tuesday July 10, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/07/10       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

#include <UTL_TestInterfaceSupport.h>

std::vector<TestCallback> UTL_CallbackFunctionStack::stack;

bool UTL_CallbackFunctionStack::
CallCallbackTF(int site)
{
    if (stack.empty())
	return false;

    TestCallback testCbck(stack.back());
    switch (testCbck.type) {
	case TestCallback::Bool: {
	    BoolM val(testCbck.callback.b());
            return bool(val[SITE(site)]);
	}
	case TestCallback::Int: {
	    IntM val(testCbck.callback.i());
            return (int(val[SITE(site)]) != 0);
	}
	case TestCallback::UInt: {
	    UnsignedM val(testCbck.callback.u());
            return (int(val[SITE(site)]) != 0);
	}
	case TestCallback::TMResult: {
	    TMResultM val(testCbck.callback.tm());
            return (val[SITE(site)] == TM_PASS);
	}
	case TestCallback::Float: // no rules to convert to bool
	    return false;
    }

    return false;
}

BoolM UTL_CallbackFunctionStack::
CallCallbackTF()
{
    BoolM ret(false);
    if (stack.empty())
	return ret;

    TestCallback testCbck(stack.back());
    switch (testCbck.type) {
	case TestCallback::Bool: {
	    ret = testCbck.callback.b();
            return ret;
	}
	case TestCallback::Int: {
	    IntM val(testCbck.callback.i());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		ret[*s1] = (val[*s1] != 0);
            return ret;
	}
	case TestCallback::UInt: {
	    UnsignedM val(testCbck.callback.u());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		ret[*s1] = (val[*s1] != 0);
            return ret;
	}
	case TestCallback::TMResult: {
	    TMResultM val(testCbck.callback.tm());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		ret[*s1] = (val[*s1] == TM_PASS);
            return ret;
	}
	case TestCallback::Float: // no rules to convert to bool
	default:
	    break;
    }
    return false;
}

TMResultM UTL_CallbackFunctionStack::
CallCallbackTMResult()
{
    TMResultM ret(TM_FAIL);
    if (stack.empty())
	return ret;

    TestCallback testCbck(stack.back());
    switch (testCbck.type) {
	case TestCallback::Bool: {
	    BoolM val(testCbck.callback.b());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                if (val[*s1]) ret = TM_PASS;
            return ret;
	}
	case TestCallback::Int: {
	    IntM val(testCbck.callback.i());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                if (val[*s1]) ret = TM_PASS;
            return ret;
	}
	case TestCallback::UInt: {
	    UnsignedM val(testCbck.callback.u());
	    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                if (val[*s1]) ret = TM_PASS;
            return ret;
	}
	case TestCallback::TMResult:
	    return testCbck.callback.tm();

	case TestCallback::Float: // no rules to convert to TMResult
	default:
	    break;
    }
    return ret;
}

bool UTL_CallbackFunctionStack::
ValidCallback()
{
    return !stack.empty();
}

void UTL_CallbackFunctionStack::
PushCallback(TestCallback callback)
{
    stack.push_back( callback );
}

void UTL_CallbackFunctionStack::
PopCallback()
{
    stack.pop_back();
}


//----------------------------------------------------------------------
UTL::CallbackFunction::
CallbackFunction(CallbackBool callback)
{
    UTL_CallbackFunctionStack::PushCallback(TestCallback(callback));
}

UTL::CallbackFunction::
CallbackFunction(CallbackInt callback)
{
    UTL_CallbackFunctionStack::PushCallback(TestCallback(callback));
}

UTL::CallbackFunction::
CallbackFunction(CallbackUnsigned callback)
{
    UTL_CallbackFunctionStack::PushCallback(TestCallback(callback));
}

UTL::CallbackFunction::
CallbackFunction(CallbackFloat callback)
{
    UTL_CallbackFunctionStack::PushCallback(TestCallback(callback));
}

UTL::CallbackFunction::
CallbackFunction(CallbackTMResult callback)
{
    UTL_CallbackFunctionStack::PushCallback(TestCallback(callback));
}

UTL::CallbackFunction::
~CallbackFunction()
{
    UTL_CallbackFunctionStack::PopCallback();
}

