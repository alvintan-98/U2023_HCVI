#include "dev/UTLSerMapIterSupport.h"
#ifndef UTL_SERMAP_H
#include "UTL_SerMap.h"
#endif

/// @par
/// Get the current Serialization Map Iterator name
const char *UTLSerMapIterSupport::GetSerMapIterName()
{
    return UTL_SerMap::GetSerMapIterName();
}

/// @par
/// Get the current Serialization Map Iterator Loop Index

const int   UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex()
{
    return UTL_SerMap::GetSerMapIterCurrentLoopIndex();
}

/// @par
/// Get the current Serialization Map Iterator maximum loop index
const int   UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex()
{
    return UTL_SerMap::GetSerMapIterMaxLoopIndex();
}

/// @par
/// Get the current Serialization Map Iterator pointer
UTL::SerMapIter *UTLSerMapIterSupport::GetSerMapIterPtr()
{
    return UTL_SerMap::GetSerMapIterPtr();
}

