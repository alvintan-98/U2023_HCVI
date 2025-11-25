#include "client_lib/Common.h"
#include "UnisonGlobals.h"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "mtplib/ev_type.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        UTL::OBJECT_TYPE ConvertType(ObjectType type);
        ObjectType ConvertType(ev_type type);

        // Returns true if the ev_type is handled by UIPC correctly
        bool ValidType(ev_type type);

        // Sites:
        SITE ConvertSite(UTL::SITE site);
        UTL::SITE ConvertSite(SITE);
    }
}