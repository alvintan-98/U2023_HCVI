#include "CompileCommands.h"

#define RAPIDJSON_HAS_STDSTRING 1
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>

namespace stgcore { namespace LSP {

    std::string GenerateCompileCommands(std::vector<CompileEntry> const& entries)
    {
        rapidjson::StringBuffer buff;
        rapidjson::PrettyWriter<rapidjson::StringBuffer> writer {buff};

        writer.StartArray();
        for(auto & entry : entries)
        {
            writer.StartObject();
            writer.Key("directory");
            writer.String(entry.directory);
            writer.Key("file");
            writer.String(entry.file);
            writer.Key("arguments");
            writer.StartArray();
            for(auto & arg : entry.arguments)
                writer.String(arg);
            writer.EndArray();
            writer.EndObject();
        }
        writer.EndArray();

        return buff.GetString();
    }

}}
