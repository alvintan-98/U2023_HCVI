#pragma once
#include <string>

// They are used to open up the documention in the default web browser, not necessarily firefox
namespace stgcore
{
    namespace Browser
    {
        // Opens help using default browser
        // To open the help homepage, pass empty string to context and topic
        void OpenHelp(const std::string & context = "", const std::string & topic = "");
    }
}
