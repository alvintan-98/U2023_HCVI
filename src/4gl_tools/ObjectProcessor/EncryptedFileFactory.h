
#include "encryption/EncryptionInterface.h"
#include <iostream>
#include <sstream>

class EncryptedFileFactory : public stgcore::AsciiIO::OpenFileFactory
{
public:
    EncryptedFileFactory() {}
    virtual std::unique_ptr<std::ostream> createOstream(const std::string& file) 
    {
        // create and open file
        return stgcore::Encryption::CreateOStream(file, stgcore::Encryption::StreamKey::Program);
    }
    virtual std::unique_ptr<std::istream> createIstream(const std::string& file) 
    {
        return stgcore::Encryption::CreateIStream(file, stgcore::Encryption::StreamKey::Program);
    }    
};
