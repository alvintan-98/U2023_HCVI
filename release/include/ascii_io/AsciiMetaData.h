#pragma once
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace AsciiIO {
    struct AsciiMetaData
    {
        AsciiMetaData() { init(); }
        AsciiMetaData(const std::string& json) { from_json(json); }

        std::string filename;
        int         line;
        std::string asciiSyntax;
        std::string syntaxComment;
        int         loadOrder;

        void        init();
        std::string to_json();
        void        from_json(std::string json);
    };
}}
#pragma GCC visibility pop
