/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: TMMidInfo.cxx - Test Method Interface Desriptor information.
		This provides some information to assist the Method tool
		in building mids.

 ***************************************************************************/


#include <TMMidInfo.hxx>



/*****************************************************************************************************
					TMMidInfo
 *****************************************************************************************************/

const char *TMMidInfo::
Name (EntryFlags func)
const
{
    return evm_BaseTestMethod::Name (evm_BaseTestMethod::TMFunction (func));
};				       /* Name() */

const char *TMMidInfo::
FunctionName (EntryFlags func)
const
{
    return evm_BaseTestMethod::FunctionName (evm_BaseTestMethod::TMFunction (func));
};				       /* FunctionName() */

const char *TMMidInfo::
PrototypeName (EntryFlags func, const char* indent, const char* result_type,
               const char* conv_func)
const
{
    return evm_BaseTestMethod::PrototypeName (evm_BaseTestMethod::TMFunction (func), indent, result_type, conv_func);
};				       /* PrototypeName() */

const char *TMMidInfo::
FunctionDefinition (EntryFlags func, const char* result_type, const char* class_name)
const
{
    return evm_BaseTestMethod::FunctionDefinition (evm_BaseTestMethod::TMFunction (func), result_type, class_name);
}


int TMMidInfo::
NumOfFlags ()
const
{
    return evm_BaseTestMethod::NumOfFlags ();
};				       /* NumOfFlags() */

int TMMidInfo::
NumOfFlagsSet (EntryFlags func)
const
{
    return evm_BaseTestMethod::NumOfFlagsSet (evm_BaseTestMethod::TMFunction (func));
};				       /* NumOfFlagsSet() */


#ifdef __STDC__
BaseMidInfo::EntryFlags TMMidInfo::
GetFlag (int which)
const
#else
EntryFlags TMMidInfo::
GetFlag (int which)
const
#endif     
{
    return evm_BaseTestMethod::GetFlag (which);
};				       /* GetFlag() */

int TMMidInfo::
Which (EntryFlags func)
const
{
    return evm_BaseTestMethod::Which (evm_BaseTestMethod::TMFunction (func));
};				       /* Which() */


boolean TMMidInfo::
IsFlagSet (EntryFlags func, int which)
const
{
    return evm_BaseTestMethod::IsFlagSet (evm_BaseTestMethod::TMFunction (func), which);
};				       /* IsFlagSet() */

void TMMidInfo::
SetFlag (EntryFlags & func, int which)
const
{
    evm_BaseTestMethod::TMFunction function = evm_BaseTestMethod::TMFunction (func);
    evm_BaseTestMethod::SetFlag (function, which);
    func = (EntryFlags) function;
};				       /* SetFlag() */
