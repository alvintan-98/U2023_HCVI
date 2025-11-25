#pragma once

#include <string>
#include <map>
#include <vector>

// Forward declarations

namespace LTXC
{
    // Forward declarations

    //-------------------------------------------//
    //           TpraRevisionCompare             //
    //-------------------------------------------//
    class TpraRevisionCompare
    {
    
    public:
        TpraRevisionCompare();
        virtual ~TpraRevisionCompare();
        
        struct problemReport {
            std::string incompatibleInstrument;
            std::string tpraRevision;       
            std::string latestRevision;
            std::string changeComment;
        };
    
        bool appendTpraXMLFile(const std::string &pathToXMLFile);
        bool appendLatestReleaseXMLFile(const std::string &pathToXMLFile);
        void clearTpraData();

        std::vector<TpraRevisionCompare::problemReport> compareCalRevisions();

    protected:

    private:
        bool loadXMLFile(const std::string &pathToXMLFile, 
                         std::map<std::string, std::string> &revisionMap,
                         std::map<std::string, std::string> &commentMap);
        std::map<std::string, std::string> m_tpraRevisionMap;
        std::map<std::string, std::string> m_tpraCommentMap;
        std::map<std::string, std::string> m_latestRevisionMap;
        std::map<std::string, std::string> m_latestCommentMap;
        std::vector<TpraRevisionCompare::problemReport> m_differences;
    };
}
