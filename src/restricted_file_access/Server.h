#include "uipc/RestrictedFileAccess.h"

namespace stgcore { namespace RestrictedFileAccessServer {
    void StartServer();

    void UpdateKey();

    // Adds an allowed file, resolves symlinks via getting the canonical path
    void AddFile(const std::string& filename);
    void Remove(const std::string& filename);
}}
