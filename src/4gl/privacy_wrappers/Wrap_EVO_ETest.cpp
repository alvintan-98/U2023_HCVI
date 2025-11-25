#include "Wrap_EVO_ETest.h"

namespace stgcore { namespace PrivacyWrappers {

    EVET_Block* Access<EVO_ETest>::AppendBlock(int index, EVET_Block* block)
    {
        return ptr()->::EVO_ETest::AppendBlock(index, block);
    }

    EVET_Block* Access<EVO_ETest>::GetBlock(int index) const
    {
        return ptr()->::EVO_ETest::GetBlock(index);
    }

    int Access<EVO_ETest>::GetNumBlocks() const
    {
        return ptr()->::EVO_ETest::GetNumBlocks();
    }

    template class Access<::EVO_ETest>;
    template class BaseObjectCaster<::EVO_ETest>;
}}
