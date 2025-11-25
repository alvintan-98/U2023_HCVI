#include <string>

namespace stgcore { namespace RestrictedFileAccessFuse {
    void Mount(const std::string& mountpoint); // start
    void WaitForFuseMount();
}}