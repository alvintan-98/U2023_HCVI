/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: DLMidInfo.cxx - Dlog Method Interface Desriptor information.
		This provides some information to assist the Method tool
		in building mids.

 ***************************************************************************/


#include <DLMidInfo.hxx>



/*****************************************************************************************************
					DLMidInfo
 *****************************************************************************************************/

const char *DLMidInfo::
Name (EntryFlags func)
const
{
    return evm_BaseDlogMethod::Name (evm_BaseDlogMethod::DLEntryFlags (func));
};				       /* Name() */

const char *DLMidInfo::
FunctionName (EntryFlags func)
const
{
    return evm_BaseDlogMethod::FunctionName (evm_BaseDlogMethod::DLEntryFlags (func));
};				       /* FunctionName() */

const char *DLMidInfo::
PrototypeName (EntryFlags func, const char* indent, const char* dummy,
               const char* dummy2)
const
{
    return evm_BaseDlogMethod::PrototypeName (evm_BaseDlogMethod::DLEntryFlags (func), indent, dummy, dummy2);
};				       /* PrototypeName() */

const char *DLMidInfo::
FunctionDefinition (EntryFlags func, const char* class_name, const char* dummy)
const
{
    return evm_BaseDlogMethod::FunctionDefinition (evm_BaseDlogMethod::DLEntryFlags (func), class_name, dummy);
}


int DLMidInfo::
NumOfFlags ()
const
{
    return evm_BaseDlogMethod::NumOfFlags ();
};				       /* NumOfFlags() */

int DLMidInfo::
NumOfFlagsSet (EntryFlags func)
const
{
    return evm_BaseDlogMethod::NumOfFlagsSet (evm_BaseDlogMethod::DLEntryFlags (func));
};				       /* NumOfFlagsSet() */


#ifdef __STDC__
BaseMidInfo::EntryFlags DLMidInfo::
GetFlag (int which)
const
#else
EntryFlags DLMidInfo::
GetFlag (int which)
const
#endif
{
    return evm_BaseDlogMethod::GetFlag (which);
};				       /* GetFlag() */

int DLMidInfo::
Which (EntryFlags func)
const
{
    return evm_BaseDlogMethod::Which (evm_BaseDlogMethod::DLEntryFlags (func));
};				       /* Which() */

boolean DLMidInfo::
IsFlagSet (EntryFlags func, int which)
const
{
    return evm_BaseDlogMethod::IsFlagSet (evm_BaseDlogMethod::DLEntryFlags (func), which);
};				       /* IsFlagSet() */

void DLMidInfo::
SetFlag (EntryFlags & func, int which)
const
{
    evm_BaseDlogMethod::DLEntryFlags function = evm_BaseDlogMethod::DLEntryFlags (func);
evm_BaseDlogMethod::SetFlag (function, which);
    func = (EntryFlags) function;
};				       /* SetFlag() */
