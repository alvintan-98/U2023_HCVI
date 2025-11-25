#include <UtlDatalogAttribute.h>
#include <DatalogAttribute.h>

using namespace UTL;

//====================================================================
//=======================   USER SECTION   ===========================
//====================================================================

/**
 * DatalogAttribute is the class user/customer will use.
 * Once created it will refer to a null UTL attribute.
 * UTL attribute will be created when DatalogMethod
 * or DatalogFormat will register the user attribute.
 */

DatalogAttribute::DatalogAttribute()
{
    utlAttribute = 0;
}


/**
 * Destructor.
 * Once the user attribute is deleted the UTL attribute should
 * be unlinked from this object. The UTL attribute not necessarily
 * deleted because it can be linked to other user attributes.
 */

DatalogAttribute::~DatalogAttribute()
{
    if (utlAttribute)
	utlAttribute->DecRefCount();
}


/**
 * Get value from UTL attribute if exist, otherwise return false.
 */

bool DatalogAttribute::GetValue() const
{
    return utlAttribute ? utlAttribute->GetValue() : false;
}


/**
 * Check if attribute value is true.
 *
 */
DatalogAttribute::operator bool() const
{
    return GetValue();
}


/**
 * Unison Internal class for DatalogAttribute
 */

UTLDatalogAttribute::UTLDatalogAttribute()
{
    refCount = 0;
    value    = false;
}

/**
 * Simple destructor
 */

UTLDatalogAttribute::~UTLDatalogAttribute()
{
}


void UTLDatalogAttribute::SetValue(bool _value)
{
    value = _value;
}


bool UTLDatalogAttribute::GetValue() const
{
    return value;
}


/**
 * Increment reference count.
 * Reference count keeps track of how many user
 * attributes with same name points to this object.
 * This is one additional refcount for this object itself.
 * This is to make sure the object get deleted.
 *
 */
void UTLDatalogAttribute::IncRefCount()	// Should have shared pointers ??
{
    ++refCount;
}

/**
 * Decrement reference count. 
 * In addition delete this object when refcount become zero.
 *
 */
void UTLDatalogAttribute::DecRefCount()
{
    if (--refCount == 0)
        delete this;
}

