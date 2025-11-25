#pragma once

// This will be statically linked so we can hide these symbols and have each lib have their own definitions
#pragma GCC visibility push(hidden)
namespace stgcore { namespace Encryption {
    // Get an object that knows how to open a file and return an iostream.
    // If encryption is enabled, this will handle decrypting the file
    // This can be used to implement fileapi and also passed into the ascii_io library.
    // Select the key that will be used for encryption
    enum class StreamKey
    {
        Global,
        Program,
        UserData,
        CPPSource,
        Datalog
    };
}}
#pragma GCC visibility pop
