#pragma once

#include "program_data/BaseObject.h"
#include "include/symtab.hxx"
#include "include/PrivacyEnum.h"

namespace stgcore { namespace ProgramData {
    inline BaseObject_Privacy convert(stgcore::Privacy privacy)
    {
        switch (privacy)
        {
        case stgcore::Privacy::Inherit: return BaseObject_Privacy::Inherit;
        case stgcore::Privacy::Public: return BaseObject_Privacy::Public;
        case stgcore::Privacy::Private: return BaseObject_Privacy::Private;
        }
        return BaseObject_Privacy::Inherit;
    }

    inline stgcore::Privacy convert(BaseObject_Privacy privacy)
    {
        switch (privacy)
        {
        case BaseObject_Privacy::Inherit: return stgcore::Privacy::Inherit;
        case BaseObject_Privacy::Public: return stgcore::Privacy::Public;
        case BaseObject_Privacy::Private: return stgcore::Privacy::Private;
        }
        return stgcore::Privacy::Inherit;
    }
}}
