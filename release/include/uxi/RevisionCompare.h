#pragma once

#include <string>
#include <map>
#include <vector>
#include <set>
#include <boost/regex.hpp>

// Forward declarations

namespace LTXC { namespace Uxi {
    // Forward declarations

    //-------------------------------------------//
    //           TpraRevisionCompare             //
    //-------------------------------------------//
    class TpraRevisionCompare
    {

    public:
        TpraRevisionCompare();
        virtual ~TpraRevisionCompare();

        struct problemReport
        {
            std::string incompatibleInstrument;
            std::string tpraRevision;
            std::string latestRevision;
            std::string changeComment;
        };

        bool                                                        appendTpraXMLFile(const std::string& pathToXMLFile);
        bool                                                        appendLatestReleaseXMLFile(const std::string& pathToXMLFile);
        void                                                        clearTpraData();
        static bool                                                 instrumentRelatedToBoards(const std::string& instr, const std::set<std::string>& testerBoards);
        static const std::map<std::string, std::set<boost::regex>>& getInstrToBoardMap();

        // passing in empty vector means to check ALL board types
        std::vector<TpraRevisionCompare::problemReport> compareCalRevisions(const std::set<std::string>& testerBoards = std::set<std::string>());

        // std::vector<TpraRevisionCompare::problemReport> compareCalRevisions();

    protected:
    private:
        bool                                            loadXMLFile(const std::string&                  pathToXMLFile,
                                                                    std::map<std::string, std::string>& revisionMap,
                                                                    std::map<std::string, std::string>& commentMap);
        std::map<std::string, std::string>              m_tpraRevisionMap;
        std::map<std::string, std::string>              m_tpraCommentMap;
        std::map<std::string, std::string>              m_latestRevisionMap;
        std::map<std::string, std::string>              m_latestCommentMap;
        std::vector<TpraRevisionCompare::problemReport> m_differences;
    };
    // function creates a popup on errors and returns false if user 'cancels'
    bool checkTpraCalRevision(const std::string& testerPath, const std::string& tpraFile, std::string& errors);
}}
