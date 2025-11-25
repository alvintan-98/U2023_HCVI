#pragma once
#include <string>
#include <vector>

namespace pugi { class xml_node; }

namespace UTL { namespace TPRA {
    // This class can be used to read the three types of tpra files
    class TpraDetails
    {
        private:
            struct AddonInfo;
            std::vector<AddonInfo> addons;
        public:
            // Read the file and save it's content
            TpraDetails(const std::string &file, bool onlyReadBuildnumber = false);
            // Returns the version found in the tpra file
            std::string GetVersion() { return version; }
            // Returns the build number if its found or if a build number could be calculated by using the plugins rev
            std::string GetBuildNumber() { return buildNumber; }
            // Get the list of addons found in the tpra file
            std::vector<AddonInfo> GetAddons() { return addons; } // Used by unit_test
            // This will be false if we had any issues reading the file
            bool Valid() { return valid; }
            // Get error that happend when reading the file
            std::vector<std::string> GetErrors() { return errors; }
            // Get the errors but as a single string
            std::string GetErrorString();
            // Get the diagnostics path found in the release
            std::vector<std::string> GetCalRevisionPaths();

        private:
            struct AddonInfo// Phased out in U1909
            {
                std::string name;
                std::string rev;
                std::string path; // U1709 and older
            };
            std::string version;
            std::string buildNumber; // U1909 and newer
            std::vector<std::string> errors;
            bool valid;
            bool onlyReadBuildnumber;
            int disableArchSubstitution;
            std::string testProgFullPath;

            void ParseXmlFile(const std::string &filename);
            void ParseQualifiedRelease(pugi::xml_node const& node);
            void FindBuildNumberFromRelease(const std::string &release);
            void ParseAddons(pugi::xml_node const& node);
            void ParseAddon(pugi::xml_node const& node);
            void AppendAddon(const std::string &path);
            std::string RevToBuildNumber(const std::string &rev);
    };
}}
