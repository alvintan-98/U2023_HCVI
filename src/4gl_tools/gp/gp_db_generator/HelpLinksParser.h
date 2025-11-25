#ifndef HELP_LINKS_PARSER
#define HELP_LINKS_PARSER

#include <string>
#include <map>

class HelpLinksParser
{
    public:
        HelpLinksParser(): m_compoundStartPos(std::string::npos) {}
        ~HelpLinksParser() {}

        bool SetHelpDir(const std::string& helpDir);

        bool GetCompoundLink(const std::string& compound, std::string& link);
        bool GetNameLink(const std::string& name, std::string& link);
        bool GetCompoundNameLink(const std::string& compound, const std::string& name, std::string& link);

    protected:
        bool LoadDefaultTagsText(const std::string& fileName);
        void ParseScope(const std::string& fullName, std::string& namesp, std::string& name);
        bool ParseNames(const std::string &compound, size_t startPos, size_t endPos);
        bool ParseCompounds();

    private:
        std::string m_defaultTagsText;
        size_t m_compoundStartPos;

        std::map<std::string,std::string> m_mapLinks;
};

#endif// HELP_LINKS_PARSER

