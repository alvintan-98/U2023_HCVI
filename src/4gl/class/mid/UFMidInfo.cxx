/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: UFMidInfo.cxx - UF Method Interface Desriptor information.
		This provides some information to assist the Method tool
		in building mids.

 ***************************************************************************/


#include <UFMidInfo.hxx>



/*****************************************************************************************************
					UFMidInfo
 *****************************************************************************************************/

const char *UFMidInfo::
Name (EntryFlags func)
const
{
    return evm_BaseUFMethod::Name (evm_BaseUFMethod::UFFunction (func));
};				       /* Name() */

const char *UFMidInfo::
FunctionName (EntryFlags func)
const
{
    return evm_BaseUFMethod::FunctionName (evm_BaseUFMethod::UFFunction (func));
};				       /* FunctionName() */

const char *UFMidInfo::
PrototypeName (EntryFlags func, const char* indent, const char* result_type,
               const char* conv_func)
const
{
    return evm_BaseUFMethod::PrototypeName (evm_BaseUFMethod::UFFunction (func), indent, result_type, conv_func);
};				       /* PrototypeName() */

const char *UFMidInfo::
FunctionDefinition (EntryFlags func, const char* result_type, const char* class_name)
const
{
    return evm_BaseUFMethod::FunctionDefinition (evm_BaseUFMethod::UFFunction (func), result_type, class_name);
}


int UFMidInfo::
NumOfFlags ()
const
{
    return evm_BaseUFMethod::NumOfFlags ();
};				       /* NumOfFlags() */

int UFMidInfo::
NumOfFlagsSet (EntryFlags func)
const
{
    return evm_BaseUFMethod::NumOfFlagsSet (evm_BaseUFMethod::UFFunction (func));
};				       /* NumOfFlagsSet() */


#ifdef __STDC__
BaseMidInfo::EntryFlags UFMidInfo::
GetFlag (int which)
const
#else
EntryFlags UFMidInfo::
GetFlag (int which)
const
#endif
{
    return evm_BaseUFMethod::GetFlag (which);
};				       /* GetFlag() */

int UFMidInfo::
Which (EntryFlags func)
const
{
    return evm_BaseUFMethod::Which (evm_BaseUFMethod::UFFunction (func));
};				       /* Which() */

boolean UFMidInfo::
IsFlagSet (EntryFlags func, int which)
const
{
    return evm_BaseUFMethod::IsFlagSet (evm_BaseUFMethod::UFFunction (func), which);
};				       /* IsFlagSet() */

void UFMidInfo::
SetFlag (EntryFlags & func, int which)
const
{
    evm_BaseUFMethod::UFFunction function = evm_BaseUFMethod::UFFunction (func);
    evm_BaseUFMethod::SetFlag (function, which);
    func = (EntryFlags) function;
};				       /* SetFlag() */
