#include "EncryptedStream.h"

namespace stgcore { namespace Encryption {
    int EncryptedStream::fd()
    {
        auto* comp = member.component();
        if (!comp)
            return -1;
        return comp->handle();
    }

    // Make sure to seek to a valid location after truncating
    int EncryptedStream::truncate(off_t length)
    {
        auto* comp = member.component();
        if (!comp)
            return -1;
        length += comp->getHeaderSize();
        return ::ftruncate(fd(), length);
    }
}}
