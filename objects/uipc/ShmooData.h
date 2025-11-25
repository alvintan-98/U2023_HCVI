#pragma once
#include "Margin.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        namespace ShmooData
        {
            bool & SentDoneEvent();
            struct MarginContext
            {
                MarginContext(LTXC::Uipc::Object const &);
                ~MarginContext();
                LTXC::Uipc::Object obj;
            };
        }
    }
}
