#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include <termios.h>
#include <boost/filesystem.hpp>
#include "fileapi/Progress.h"
#include "cosmlib/file/FileUtil.h"

namespace {
    struct cli_progress : stgcore::FileAPI::Progress
    {
        inline void BeginFileCopy(std::string const& filename, bool runningTar) const override
        {
        }
        inline void EndFileCopy(std::string const& filename, bool runningTar) const override
        {
        }
        inline void Warning(std::string const& string) const override
        {
            std::cout << "Warning: " << string << std::endl;
        }
        inline void Info(std::string const& string) const override
        {
            std::cout << string << std::endl;
        }
    };

    inline void checkPermissions(boost::filesystem::path const& toPath)
    {
        boost::filesystem::path path = boost::filesystem::absolute(toPath);

        while (true)
        {
            if (boost::filesystem::exists(path))
            {
                if (::access(path.string().c_str(), W_OK) != 0)
                    throw std::runtime_error("Permissions do not allow writing: " + path.string());
                else
                    return;
            }

            if (!path.has_parent_path())
                break;
            path = path.parent_path();
        }
        throw std::runtime_error("Permissions do not allow writing: " + toPath.string());
    }

    // returns error condition string
    inline std::string checkPasswordRules(const std::string& password)
    {
        if (password.size() < 8)
            return "Passwords must have at least 8 characters.";
        return "";
    }

    inline void getPassword(std::string& password, const std::string& passType)
    {
        std::string passErr;

        if (!password.empty()) // pre-supplied password
        {
            passErr = checkPasswordRules(password);
            if (passErr.empty())
                return;
            else
            {
                std::cerr << passErr << std::endl;
                password.clear(); // password was no good, try again
            }
        }

        std::string passAttempt;
        std::string passVerify;

        // disable input echo
        struct termios save;
        memset(&save, 0, sizeof(save));
        tcgetattr(STDIN_FILENO, &save);
        struct termios term = save;
        term.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &term);

        while (password.empty())
        {
            std::cout << "Enter " << passType << " password: ";
            std::getline(std::cin, passAttempt);
            std::cout << std::endl;
            passErr = checkPasswordRules(passAttempt);
            if (!passErr.empty())
            {
                std::cerr << passErr << std::endl;
                continue;
            }
            std::cout << "Verify " << passType << " password: ";
            std::getline(std::cin, passVerify);
            std::cout << std::endl;
            if (passAttempt != passVerify)
            {
                std::cerr << "Passwords do not match. Try again." << std::endl;
            }
            else
            {
                password = passAttempt;
            }
        }
        // restore input echo
        tcsetattr(STDIN_FILENO, TCSANOW, &save);
    }     

    inline void getUserInfo(std::string& username, std::string& password)
    {
        if (username.empty())
        {
            std::cout << "Enter user name: ";
            std::getline(std::cin, username);
        }

        getPassword(password, "");
    }

    // not gonna get all secret implement-y on this as it's just a file-reader for 
    // convenience since it's read in by DecryptProgram, ExportProgram CLI & GUI
    inline std::string GetSiteTrustedKey(bool addGenerateErrSuffix)
    {
        std::string utFilePath = getenv("UNIT_TEST_ALT_PATH_FOR_TRUSTED_KEY_BIN_FILE") ?: "";
        namespace bfs = boost::filesystem;
        auto origPath = stgcore::Encryption::TrustedKeyFilename();
        bfs::path trustedKeyPath(utFilePath.empty() ? origPath : utFilePath);
        if (!bfs::exists(trustedKeyPath))
        {
            std::string err = "Required file \"" + origPath + "\" does not exist.";
            // Decrypt can't be fixed by generating new key, so skip telling how to 
            // generate the file...it could confuse the user
            if (addGenerateErrSuffix)
                err += "\nThe file is generated using program GenerateTrustedKey.";
            throw std::runtime_error(err);
        }
        std::ifstream ifs(trustedKeyPath.string());
        if (!ifs.is_open())
        {
            std::string err = "Cannot open file \"" + origPath + "\"";
            throw std::runtime_error(err);
        }
        std::string key;
        ifs >> key;
        ifs.close();
        return key;
    }
}
