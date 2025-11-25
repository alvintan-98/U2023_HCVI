#pragma once
#include "encryption/FStreamFactory.h"
#include "encryption/interface/EncryptionInterface.h"
#include <string>
#include <memory>

namespace stgcore {
namespace Encryption {

    class EncryptionInterfaceImpl
    {
    public:
        // Register a program with the key server. This will be used from the ExportProgram api in the testprog_utils library.
        // Returns program id and server config string to be stored in the manifest file.
        // Also gets the generated encryption string and imports it into the file api.
        std::pair<std::string, std::string> RegisterProgram(std::string const& name, std::string const& versionId, std::string const& packageId,
                                                            std::string const& username, std::string const& password) const;

        // Check whether the program is encrypted, read the Manifest file
        // import the load key from the key server, validate the Watermark.txt
        // This code is currently in ObjectProcessor in LoadEnvisionFile and GetProgramLoadKey.
        // We might want a different version of this or maybe some configuration flags for the decrypt API
        // If encryption is not enabled, this does nothing.
        void ImportProgramLoadKey(std::string const& programFilename);

        // Get an object that knows how to open a file and return an iostream.
        // If encryption is enabled, this will handle decrypting the file
        // This can be used to implement fileapi and also passed into the ascii_io library.
        std::shared_ptr<stgcore::FStreamFactory> GetFStreamFactory(stgcore::Encryption::StreamKey key);

        // Returns true if the program was loaded from encrypted sources.
        bool IsProtectedProgram();

        // Returns true if we are in remote debug mode
        bool IsRemoteDebug();

        static EncryptionInterfaceImpl& instance();
    };
}
}