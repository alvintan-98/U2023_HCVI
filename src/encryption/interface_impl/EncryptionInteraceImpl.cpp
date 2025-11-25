#include "EncryptionInterfaceImpl.h"
#include <fstream>

using namespace std;
using namespace stgcore::Encryption;
using namespace stgcore;


// Non-encryption implementation of NonEncryptedFStreamFactory.
class NonEncryptedFStreamFactory : public FStreamFactory
{
public:
    NonEncryptedFStreamFactory() {}
    ~NonEncryptedFStreamFactory() {}

    std::unique_ptr<std::ostream> createOstream(const std::string& file)
    {
        return (unique_ptr<std::ostream>(new std::ofstream(file)));
    }

    std::unique_ptr<std::istream> createIstream(const std::string& file)
    {
        return (unique_ptr<std::istream>(new std::ifstream(file)));
    }
};


// Register a program with the key server. This will be used from the ExportProgram api in the testprog_utils library.
// Returns program id and server config string to be stored in the manifest file.
// Also gets the generated encryption string and imports it into the file api.
std::pair<std::string, std::string> EncryptionInterfaceImpl::RegisterProgram(std::string const& /*name*/, std::string const& /*versionId*/,
                                                                             std::string const& /*packageId*/, std::string const& /*username*/,
                                                                             std::string const& /*password*/) const
{
    return make_pair("", "");
}

// Check whether the program is encrypted, read the Manifest file
// import the load key from the key server, validate the Watermark.txt
// This code is currently in ObjectProcessor in LoadEnvisionFile and GetProgramLoadKey.
// We might want a different version of this or maybe some configuration flags for the decrypt API
// If encryption is not enabled, this does nothing.
void EncryptionInterfaceImpl::ImportProgramLoadKey(const std::string& /*programFilename*/)
{
}

// Get an object that knows how to open a file and return an iostream.
// If encryption is enabled, this will handle decrypting the file
// This can be used to implement fileapi and also passed into the ascii_io library.
std::shared_ptr<FStreamFactory> EncryptionInterfaceImpl::GetFStreamFactory(StreamKey key)
{
    return make_shared<NonEncryptedFStreamFactory>();
}

// Returns true if the program was loaded from encrypted sources.
bool EncryptionInterfaceImpl::IsProtectedProgram()
{
    return false;
}

// Returns true if we are in remote debug mode
bool EncryptionInterfaceImpl::IsRemoteDebug()
{
    return false;
}
