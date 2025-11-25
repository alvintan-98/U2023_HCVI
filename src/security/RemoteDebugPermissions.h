#pragma once

// This is an interface to the remote debug permissions
// Currently just a shell for supporting other stuff

namespace stgcore { inline namespace Security {
    bool GetDebugging();
    void SetDebugging(int val);
}}
