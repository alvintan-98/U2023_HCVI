#include "encryption/EncryptionInterface.h"
#include "test_program/utils/export_program_cli/CliCommon.h"

#include <unistd.h>
#include <iostream>
#include <fstream>

using namespace stgcore;
namespace bfs = boost::filesystem;

int main(int argc, char* argv[])
{
    try
    {
        Encryption::StartStandalone();
        // This can only be run on a machines that have the ltxkey device driver installed
        bfs::path keyFilePath      = Encryption::TrustedKeyFilename();
        bfs::path localKeyFilename = bfs::absolute(keyFilePath.filename());
        if (bfs::exists(localKeyFilename))
        {
            std::string err = "\"" + localKeyFilename.string() + "\" exists.\nThis program will not overwrite old files for your protection.";
            throw std::runtime_error(err);
        }
        std::ofstream ofs(localKeyFilename.string());
        if (!ofs.is_open())
        {
            std::string err = "Cannot create \"" + localKeyFilename.string() + "\"";
            throw std::runtime_error(err);
        }
        ofs << Encryption::GenerateTrusted() << std::endl;
        std::cout << "\"" << localKeyFilename.string() << "\" created.\nFor use, it must be moved or copied to \"";
        std::cout << keyFilePath.parent_path().string() << "/\"\n";
        std::cout << "However, do not overwrite any existing file there unless you are sure the old one is no longer needed.\n";
        std::cout << "Programs encrypted using a lost file can no longer decrypted by DecryptProgram." << std::endl;
    }
    catch (std::exception const& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}
