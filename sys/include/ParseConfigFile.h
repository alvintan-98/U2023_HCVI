#pragma once

#include <fstream>
#include <map>

// Forward declarations

namespace LTXC
{
    const char  PROFILE_SEC_HDR_OPEN      = '[';
    const char  PROFILE_SEC_HDR_CLOSE     = ']';
    const char  DFLT_SUBSECTION_SEPARATOR = '.';
    const char  VAR_NAME_SEPARATOR        = '"';

    class ParseConfigFile
    {
        public:
            /**
             * Example usage:
             * @code
             * // CRASH HANDLER REPORT SETUP
             * LTXC::ParseConfigFile::getInstance()->enableReporting(true);
             * LTXC::ParseConfigFile::getInstance()->setToolName("TestTool");
             * LTXC::ParseConfigFile::getInstance()->setUserName(getenv("LOGNAME"));
             * LTXC::ParseConfigFile::getInstance()->setHostName(getenv("HOSTNAME"));
             *
             * LTXC::ParseConfigFile::getInstance()->addAction("Debugger - startup request");
             * @endcode
             *
             * @return Instance of the ParseConfigFile
             */
            ParseConfigFile(const std::string &filePath);
            virtual ~ParseConfigFile();
            bool  getBool(const std::string &section, const std::string &entry, bool defaultValue = false);

        protected:

        private:
            std::ifstream m_file;
            std::map<std::string, std::map<std::string, bool> > m_fields;
    };
}
