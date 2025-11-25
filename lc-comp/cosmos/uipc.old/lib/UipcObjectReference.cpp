#include "UipcObjectReference.h"
#include <stdint.h>
#include <tuple>
#ifdef __linux__
#include <unistd.h>
#else
#include <process.h>
#endif

using namespace LTXC::Uipc;


//-----------------------------------------------------------------------------
//
// Constructor. Defaults to being a local object reference.
//
//-----------------------------------------------------------------------------

ObjectReference::ObjectReference()
{
#ifdef __linux__
    pid = getpid();
#else
    pid = _getpid();
#endif

    classId  = 0;
    objectId = 0;
}


//-----------------------------------------------------------------------------
//
// Note it is only valid to compare objects which live in the same server
// process because objectIds are not guaranteed to be unique across different
// processes. Therefore we compare the object's process ID as well as the
// object ID. There is no need to compare the port number, because the same
// object can communicate through different ports. There is also no need to
// compare the classId because object IDs are unique even across different
// classes.
//
//-----------------------------------------------------------------------------

bool ObjectReference::operator==(const ObjectReference& rhs) const
{
    return ((pid == rhs.pid) && (objectId == rhs.objectId));
}


//-----------------------------------------------------------------------------
//
// This must be the opposite of operator =
//
//-----------------------------------------------------------------------------

bool ObjectReference::operator!=(const ObjectReference& rhs) const
{
    return !(*this == rhs);
}


//-----------------------------------------------------------------------------
//
// Operator < allows object references to be sorted in STL containers.
//
//-----------------------------------------------------------------------------

bool ObjectReference::operator<(ObjectReference const& rhs) const
{
    return std::tie(pid, objectId, ipAddress) < std::tie(rhs.pid, rhs.objectId, rhs.ipAddress);
}
