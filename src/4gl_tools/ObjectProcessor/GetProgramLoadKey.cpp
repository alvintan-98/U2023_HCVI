#include <string>
#include "test_program/utils/ExportManifest.h"
#include "encryption/EncryptionInterface.h"
#include "include/TestProg.hxx"
#include <stdlib.h>
#include <sstream>

// using namespace std;
// using namespace stgcore;

// namespace stgcore {
// namespace ObjectProcessor {

//     void GetProgramLoadKey(string const& manifestPath, const TestProgram::ExportManifest& manifest)
//     {
//         if (manifest.programId.empty())
//         {
//             ostringstream err;
//             err << "program_id field is missing in manifest file '" << manifestPath << "'. It is required to decrypt the program.";
//             throw std::runtime_error(err.str());
//         }
//         try
//         {
//             string keyServerInfo;
//             if (!manifest.keyServerInfo.empty())
//                 keyServerInfo = manifest.keyServerInfo;

//             EncryptionKeyClient::SetServerInfo(keyServerInfo);
//             EncryptionKeyClient::ImportKey(manifest.programId);
//             RestrictedFileAccessServer::UpdateKey();
//             EV_CURTP->SetProtectedProgram();
//         }
//         catch (const std::exception& e)
//         {
//             ostringstream strm;
//             // KeyClient can have some useful stuff, so tack it on.
//             strm << "Unable to acquire decryption key.\n"
//                  << e.what();
//             throw std::runtime_error(strm.str());
//         }
//     }
// }
// }