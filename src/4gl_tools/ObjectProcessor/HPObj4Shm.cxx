////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      HPObj4Shm.cxx
// Created:     Apr 29, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/29       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <symtab.hxx> // This must be the first in the include list
#include <HPObj4Shm.hxx>
#include <object_load.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

HPObj4Shm::~HPObj4Shm()
{
}
void HPObj4Shm::SetObjectPointer(BaseSymbol* obj)
{
    my_sharedObject = obj;
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<(ostream& os, const HPObj4Shm& the_node)
{
    const BaseSymbol* obj             = the_node.GetObjectPointer();
    char              loadtype_str[2] = {the_node.LoadType()[0], '\0'};

    os << setw(16) << ev_GetTypeStr((the_node.GetEvType() != EV_NOTHING) ? the_node.GetEvType() : (obj ? obj->GetType() : EV_NOTHING));
    os << " " << loadtype_str;
    os << (obj && obj->IsRequestOverlay() ? "Y" : " ");
    os << (obj && obj->IsToOverlay() ? "Y" : " ");
    os << (obj && obj->GetSyntaxComment() ? "Y" : " ") << " ";

    char ch = os.fill('0');
    os << setw(10) << hex << obj << dec << " "
       << setw(10) << hex
       << (obj ? ((BaseSymbol*)obj)->GetNextEvaObject() : 0) << dec << " "
       << setw(10) << hex
       << (obj ? ((BaseSymbol*)obj)->GetPrevEvaObject() : 0) << dec << " "
       << "0x" << setw(8) << hex << reinterpret_cast<uintptr_t>(&the_node) << dec << " "
       << "0x" << setw(8) << hex << reinterpret_cast<uintptr_t>(the_node.GetNext()) << dec << " "
       << "0x" << setw(8) << hex << reinterpret_cast<uintptr_t>(the_node.GetPrevious()) << dec
       << " ";
    os.fill(ch);

    if (obj)
        os << EV_NS(obj->GetName());
    else
        os << the_node.GetNames();

    return os;
}

//------------------------------------------------------------------------------
ostream& operator<<(ostream& os, const HPObj4Shm* the_node)
{
    if (the_node == NULL)
        return os;
    return (operator<<(os, *the_node));
}

//------------------------------------------------------------------------------
void ObjectProcess::DebugListObjects(ostream& os, HP_ObjectList* the_list,
                                     const char* the_str) const
{
    if (!TR_DEBUG0(EXTERNAL_REF, BIT_20, 0, ""))
        return;

    if (the_str && the_str[0])
        os << the_str << (the_list ? the_list->total_objects() : 0) << endl;

    os << the_list << endl;
} // ObjectProcess::DebugListObjects */

//==============================================================================
