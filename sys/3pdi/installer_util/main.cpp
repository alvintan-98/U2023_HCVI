#include <sstream>
#include <iostream>
#include <sys/utsname.h>
#include <algorithm>
#include <utility>
#include <functional>
#include <tuple>

#include <boost/filesystem.hpp>
#include <boost/filesystem/fstream.hpp>
#include <boost/program_options.hpp>
#include <boost/xpressive/xpressive.hpp>
#include <boost/container/flat_set.hpp>
#include <boost/container/flat_map.hpp>
#include <boost/algorithm/string.hpp>

#include "cosmlib/file/PluginRevision.h"
#include <string>

// Use libtidy to get title from html file
// Should work even for malformed xhtml
#include <tidy.h>
#include <buffio.h>
#include <stdio.h>
#include <errno.h>

namespace po = boost::program_options;
namespace fs = boost::filesystem;
namespace rx = boost::xpressive;

bool VERBOSE = false;
bool DRY = false;

const char * VERSION = "2.0";


struct AddonData
{
    std::string name;
    std::string revision;
    std::tuple<int, int, int> revision_hash;
    fs::path index;
};

// Search for path/doc/<addon>/<release>/<rev>/ARCH_NAME/doc/index.html
// 3 values: 0 is the list of UnisonRevs seen
// 1 is the list of index files
// 2 is the list of Rev directories (for linking)
typedef std::tuple<std::vector<AddonData>, std::vector<AddonData> > index_tuple_type;
index_tuple_type GetAddonIndexFiles(fs::path const & path, bool hasPlugin)
{
    index_tuple_type retVal;
    if(!hasPlugin) return retVal;
    fs::recursive_directory_iterator dit(path), end;

    auto & datVal = std::get<0>(retVal);
    auto & revVal = std::get<1>(retVal);

    std::string  plugin;
    for(; dit != end; ++dit)
    {
        fs::path dir = *dit;
        std::string filename = dir.filename().string();
        
        // /doc/<plugin>/<version>/html/index.html
        // Level 0: <doc directory>
        // Level 1: <plugin name>
        // Level 3: <version> and html/inded.html
        switch(dit.depth())
        {
        // Picks up plugins name
        case 0:
            plugin = filename;
            if (filename == "doc") dit.disable_recursion_pending();
            break;
        case 1:
        // Only keep directories that begin with Rev for level 1
        // From here, check if we see an index.html file under html/index.html
        // and add that to the list
            {
                fs::path indexPath = dir / "html" / "index.html";
                AddonData data { plugin, filename, LTXC::Cosmos::SplitPluginRevision(filename), indexPath };
                revVal.push_back(data);
                if (VERBOSE)
                    std::cout << "Found doc dir: " << dir << std::endl;
                if (fs::exists(indexPath) && fs::is_regular_file(indexPath))
                {
                    if (VERBOSE)
                        std::cout << "Found index.html: " << indexPath << std::endl;
                    datVal.push_back(data);
                }
                dit.disable_recursion_pending();
                break;
            }
        };
    }
    return retVal;
}

struct TidyData
{
    TidyData() : doc(tidyCreate()), buff({0}) {}
    ~TidyData()
    {
        if (buff.bp)
            tidyBufFree(&buff);
        tidyRelease(doc);
    }
    TidyDoc doc;
    TidyBuffer buff;
};

std::string GetFileTitle_impl(fs::path const & path)
{
    static_assert(sizeof(byte) == sizeof(char),"byte should be equal to char");
    // Store data in a class so it'll properly call the free/release methods
    TidyData data;
    TidyDoc & doc = data.doc;
    TidyBuffer & buff = data.buff;

    // disable warnings tidy would otherwise output
    tidyOptSetBool(doc, TidyShowWarnings, no);

    if (tidyParseFile(doc, path.string().c_str()) < 0)
        return std::string();

    // Get the <head> tag
    auto head = tidyGetHead(doc);
    for(auto child = tidyGetChild(head); child; child = tidyGetNext(child))
    {
        // For each child under <head>, if we find <title>, extract the title and return it
        if (tidyNodeIsTITLE(child))
        {
            // The text is the child node under <title>
            auto title = tidyGetChild(child);
            // Grab the text from the node, otherwise return no title
            if (!tidyNodeGetText(doc, title, &buff))
                return std::string();
            // Convert the byte pointer to a char pointer
            const char * cp = reinterpret_cast<const char*>(buff.bp);
            std::string ret(cp, buff.size);
            // Trim out spaces/newlines on the left/right
            boost::trim(ret);
            return ret;
        }
    }

    return std::string();
}

std::string GetFileTitle(fs::path const & path)
{
    static boost::container::flat_map<fs::path, std::string> titles;

    auto it = titles.find(path);
    if (it != titles.end())
        return it->second;
    
    return titles[path] = GetFileTitle_impl(path);
}

/*
template<template<class> class Comp>
struct compare_rev
{
    compare_rev(UTL::UnisonRev const & rev) : rev(rev) {}
    template<class T>
    bool operator()(T const & lh) const
    {
        return Comp<UTL::UnisonRev>()(lh.release,rev);
    }
    UTL::UnisonRev const & rev;
};
*/

struct sort_by_name_release_rev
{
    template<class LH, class RH>
    bool operator()(LH const & lh, RH const & rh) const
    {
        return std::tie(lh.name, lh.revision_hash) < 
               std::tie(rh.name, rh.revision_hash);
    }
};

void GenerateHeader(std::ostream & strm, std::string const & releaseName)
{
    strm << "<html><head><title>" << releaseName << "</title></head>\n"
         << "<body>\n"
         << "  <h4>Add-on documentation relevant to " << releaseName << ":</h4>\n";
}

void GenerateFooter(std::ostream & strm)
{
    strm << "</body></html>" << std::endl;
}

template<class T>
void GenerateTable(std::ostream & strm, T const & arr)
{
    if (arr.empty())
    {
        strm << "  <p>No compatible addons found for this release.</p>\n";
        return;
    }

    std::string currentAddon = arr.begin()->name;

    strm << "<div style=\"display:table\">\n";
    for(auto const & data : arr)
    {
        std::stringstream nameStrm;
        nameStrm << data.name << "/";
        nameStrm << data.revision;

        std::string name = nameStrm.str();
        std::string title = GetFileTitle(data.index);
        if (VERBOSE)
        {
            if (title.empty())
                std::cout << "No title found title for " << data.name << std::endl;
            else
                std::cout << "Found title for " << data.name << ": " << title << std::endl;
        }

        // Separate each addon with a blank line
        if (data.name != currentAddon)
        {   
            strm << "  </br>\n";
            currentAddon = data.name;
        }

        strm << "  <a href=\"file://" << data.index.string() << "\" style=\"display: table-row\">\n"
             << "    <div style=\"display: table-cell\">" << name << "&nbsp;</div>\n"
             << "    <div style=\"display: table-cell\">&mdash;&nbsp;" << title << "</div>\n"
             << "  </a>\n";
    }
    strm << "</div>\n";
}



template<class T>
void GenerateForRelease(std::string const & releaseName, T const & indexList, fs::path const & basedir)
{
    fs::path dir = basedir / "doc";
    fs::path filename = dir / "index.html";

    if (VERBOSE)
        std::cout << "Generating for rev: " << filename << std::endl;
    if (DRY)
    {
        std::ostringstream strm;
        GenerateHeader(strm, releaseName);
        GenerateTable(strm, indexList);
        GenerateFooter(strm);
        return;
    }

    fs::create_directories(dir); // throws if it fails

    fs::ofstream file(filename);
    if (!file)
        throw std::runtime_error(std::string("Could not open ") + filename.string());

    GenerateHeader(file, releaseName);
    GenerateTable(file, indexList);
    GenerateFooter(file);
    file.close();
}


int main(int argc, char * argv[])
{
    po::options_description desc("Allowed options");
    desc.add_options()
        ("help,h", "produce help message")
        ("dir,d", po::value<fs::path>(), "directory to search for addons under - defaults to <exe_dir>/../plugins")
        ("version,v", po::value<bool>()->implicit_value(false), "display version")
        ("verbose", po::value<bool>()->implicit_value(false), "verbose messages")
        ("dry", po::value<bool>()->implicit_value(false), "dry run");

    // Parse options and present any errors
    po::variables_map vm;
    try
    {
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm); 
    }
    catch(std::exception & ex)
    {
        std::cerr << ex.what() << std::endl;
        std::cerr << desc << std::endl;
        return 1;
    }
    
    if (vm.count("version"))
    {
        std::cout << VERSION << std::endl;
        return 0;
    }

    if (vm.count("verbose"))
    {
        VERBOSE = true;
    }

    if (vm.count("dry"))
    {
        DRY = true;
    }

    // Present help
    if (vm.count("help"))
    {
        std::cout << desc << std::endl;
        return 0;
    }

    // Determine directory to work on
    fs::path path = fs::read_symlink("/proc/self/exe").parent_path() / ".." / ".." / "common" / "unison_doc" / "plugins";
    if (vm.count("dir"))
        path = vm["dir"].as<fs::path>();
    bool hasPlugin = true;
    if (!fs::exists(path) || !fs::is_directory(path))
    {
        //Directory does not exist: No plugin with doc installed
        hasPlugin = false;
    }

    fs::path buildPath = fs::read_symlink("/proc/self/exe").parent_path().parent_path().parent_path();
    std::string buildName = buildPath.filename().string();
    if (VERBOSE)
        std::cout << "Working with: " << buildName << std::endl;

    auto addonData = GetAddonIndexFiles(path, hasPlugin);

    auto & addons = std::get<0>(addonData);

    // sort by addon name, unison release, addon revision
    std::sort(addons.begin(), addons.end(), sort_by_name_release_rev());

    if (VERBOSE)
        std::cout << std::endl;

    // generate/regenerate
    try
    {
        GenerateForRelease(buildName, addons, path);
    }
    catch(std::exception & ex)
    {
        std::cerr << "Failed to generate index.html doc file: " << ex.what() << std::endl;
    }

    if (VERBOSE)
        std::cout << std::endl;

    return 0;
}
