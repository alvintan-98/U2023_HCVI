#include "UipcObject.h"

using namespace std;
using namespace LTXC::Uipc;


//-----------------------------------------------------------------------------
//
// Constructor. Makes sure we always have a shared-pointer to an object
// reference. The default reference will be empty, but the pointer will
// always be valid.
//
//-----------------------------------------------------------------------------

Object::Object()
{
    oref = make_shared<ObjectReference>();
}


//-----------------------------------------------------------------------------
//
// Copy constructor. The reference count of the object reference shared_ptr
// will be incremented.
//
//-----------------------------------------------------------------------------

Object::Object(const Object& obj)
{
    oref = obj.oref;
}


//-----------------------------------------------------------------------------
//
// The compiler's default operator= will work fine, but lets be explicit.
//
//-----------------------------------------------------------------------------

Object& Object::operator=(const Object& obj)
{
    oref = obj.oref;

    return *this;
}


//-----------------------------------------------------------------------------
//
// If we are the last object using a remote object reference, then tell the
// server that we are going away so it can tidy up its own memory and delete
// the servant that serves this object.
//
//-----------------------------------------------------------------------------

Object::~Object()
{
}


//-----------------------------------------------------------------------------
//
// Get the objectId of the server object. This may be zero if this Object
// does not refer to a valid server object.
//
//-----------------------------------------------------------------------------

uint32_t Object::uipcGetObjectId() const
{
    return oref->objectId;
}


//-----------------------------------------------------------------------------
//
// Get the classId of the server object. This may be zero if this Object
// does not refer to a valid server object.
//
//-----------------------------------------------------------------------------
uint32_t Object::uipcGetClassId() const
{
    return oref->classId;
}

//-----------------------------------------------------------------------------
//
// Compare the underlying object references.
//
//-----------------------------------------------------------------------------

bool Object::operator==(const Object& rhs) const
{
    return (*oref == *rhs.oref);
}

//-----------------------------------------------------------------------------
//
// Compare the underlying object references.
//
//-----------------------------------------------------------------------------

bool Object::operator!=(const Object& rhs) const
{
    return (*oref != *rhs.oref);
}


//-----------------------------------------------------------------------------
//
// Compare the underlying object references.
//
//-----------------------------------------------------------------------------

bool Object::operator<(const Object& rhs) const
{
    return (*oref < *rhs.oref);
}

Object::operator bool() const
{
    return uipcGetObjectId() != 0;
}
