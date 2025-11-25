#include "ClientInterfaceCommon.h"

bool operator== (const LTXC::UBI::UBIReference& a, const LTXC::UBI::UBIReference& b)
{
    return ((a.Name == b.Name) && (a.Object == b.Object));
}