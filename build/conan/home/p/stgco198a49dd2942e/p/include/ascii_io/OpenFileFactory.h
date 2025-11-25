#pragma once
#include <iostream>
#include <memory>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace AsciiIO {

    // This is an abstract interface class used by the Ascii Reader/Writer to open
    // files. It can be used to override default behavior.
    class OpenFileFactory
    {
    public:
        OpenFileFactory();
        virtual void                          backupFile(const std::string& file);
        virtual std::unique_ptr<std::ostream> createOstream(const std::string& file);
        virtual std::unique_ptr<std::istream> createIstream(const std::string& file);
    protected:
        int maxBackups = 5;
    };

}} // namespace AsciiIO
#pragma GCC visibility pop
