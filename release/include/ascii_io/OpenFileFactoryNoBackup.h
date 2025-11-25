#pragma once
#include <string>
#include "OpenFileFactory.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace AsciiIO {

    class OpenFileFactoryNoBackup: public OpenFileFactory
    {
    public:
        OpenFileFactoryNoBackup() {}
        virtual void backupFile(const std::string&) {}
    };

}} // namespace AsciiIO
#pragma GCC visibility pop
