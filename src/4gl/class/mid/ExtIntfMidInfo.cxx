/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: ExtIntfMidInfo.cxx - External Interface Method Interface 
                                   Desriptor information.
		This provides some information to assist the Method tool
		in building mids.

 ***************************************************************************/


#include <ExtIntfMidInfo.hxx>



/****************************************************************************
					ExtIntfMidInfo
 ***************************************************************************/

const char *ExtIntfMidInfo::
Name (EntryFlags func)
const
{
    return evm_BaseExtIntfMethod::Name (evm_BaseExtIntfMethod::ExtIntfFunction (func));
};				       /* Name() */

const char *ExtIntfMidInfo::
FunctionName (EntryFlags func)
const
{
    return evm_BaseExtIntfMethod::FunctionName (evm_BaseExtIntfMethod::ExtIntfFunction (func));
};				       /* FunctionName() */

const char *ExtIntfMidInfo::
PrototypeName (EntryFlags func, const char* indent, const char* dummy,
               const char* dummy2)
const
{
    return evm_BaseExtIntfMethod::PrototypeName (evm_BaseExtIntfMethod::ExtIntfFunction (func), indent, dummy, dummy2);
};				       /* PrototypeName() */

const char *ExtIntfMidInfo::
FunctionDefinition (EntryFlags func, const char* class_name, const char* dummy)
const
{
    return evm_BaseExtIntfMethod::FunctionDefinition (evm_BaseExtIntfMethod::ExtIntfFunction (func), class_name, dummy);
}


int ExtIntfMidInfo::
NumOfFlags ()
const
{
    return evm_BaseExtIntfMethod::NumOfFlags ();
};				       /* NumOfFlags() */

int ExtIntfMidInfo::
NumOfFlagsSet (EntryFlags func)
const
{
    return evm_BaseExtIntfMethod::NumOfFlagsSet (evm_BaseExtIntfMethod::ExtIntfFunction (func));
};				       /* NumOfFlagsSet() */


#ifdef __STDC__
BaseMidInfo::EntryFlags ExtIntfMidInfo::
GetFlag (int which)
const
#else
EntryFlags ExtIntfMidInfo::
GetFlag (int which)
const
#endif
{
    return evm_BaseExtIntfMethod::GetFlag (which);
};				       /* GetFlag() */

int ExtIntfMidInfo::
Which (EntryFlags func)
const
{
    return evm_BaseExtIntfMethod::Which (evm_BaseExtIntfMethod::ExtIntfFunction (func));
};				       /* Which() */

boolean ExtIntfMidInfo::
IsFlagSet (EntryFlags func, int which)
const
{
    return evm_BaseExtIntfMethod::IsFlagSet (evm_BaseExtIntfMethod::ExtIntfFunction (func), which);
};				       /* IsFlagSet() */

void ExtIntfMidInfo::
SetFlag (EntryFlags & func, int which)
const
{
    evm_BaseExtIntfMethod::ExtIntfFunction function = evm_BaseExtIntfMethod::ExtIntfFunction (func);
evm_BaseExtIntfMethod::SetFlag (function, which);
    func = (EntryFlags) function;
};				       /* SetFlag() */
