#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK("Production", "Development");

#include "Merge.h"
#include "Repair.h"
#include <memory>
#include <sstream>
#include <cstdlib>

#include <boost/filesystem.hpp>

int main(int argc, char * argv[])
{
    int ret = 0;

    // Set up command line parser
    po::options_description desc("Available options");
    po::options_description merge("Merge options");
    po::options_description hidden("Hidden options");
    desc.add_options()
        ("help,h", "produce help message")
        ("merge,m", "merge two or more stdf files together")
        ("repair", "repair a file where possible");
    merge.add_options()
        ("output,o", po::value<string>(), "output stdf file (required for merge and repair)")
        ("force,f", "force output even if file exists");
    hidden.add_options()
        ("input", po::value< vector<fs::path> >(), "input stdf file")
        ("debug", "debug");

    po::positional_options_description p;
    p.add("input", -1);

    po::options_description cmdline_options;
    cmdline_options.add(desc).add(merge).add(hidden);

    po::variables_map vm;
    
    fs::path stlistPath = "stlist";
    try
    {
        fs::path exePath = fs::read_symlink("/proc/self/exe").parent_path();
        stlistPath = exePath / "stlist";
        if (!fs::exists(stlistPath))
        {
            stlistPath = exePath / "../com/stlist";
            if (!fs::exists(stlistPath))
                stlistPath = "stlist";
        }
        // Parse
        try
        {
            po::store(po::command_line_parser(argc, argv).options(cmdline_options).positional(p).allow_unregistered().run(), vm);
            po::notify(vm);
        }
        catch (std::exception & e)
        {
            std::stringstream cmd;
            cmd << stlistPath.string() << " ";
            for(int it = 1; it < argc; ++it)
                cmd << argv[it] << " ";

            system(cmd.str().c_str());
        }

        // Verify command line options
        if (!vm.count("help"))
        {
            if (vm.count("merge") && vm.count("output"))
            {
                Merge(vm).execute();
            }
            else if (vm.count("repair") && vm.count("output"))
            {
                Repair(vm).execute();
            }
            /*else if (vm.count("debug"))
            {
                SDebug(vm).execute();
            }*/
            else if (argc > 1)
            {
                std::stringstream cmd;
                cmd << stlistPath.string() << " ";
                for(int it = 1; it < argc; ++it)
                    cmd << argv[it] << " ";
    
                system(cmd.str().c_str());
            }
            else
                throw po::error("No operation specified. See 'ustdfv4 -h' for options.");

            return ret;
        }
    }
    catch(std::exception & e)
    {
        cerr << "Error: " << e.what() << endl << endl;
        return 1;
    }
    cout << "Usage:" << endl
         << "  ustdfv4 <options> files..." << endl << endl
         << desc << endl
         << merge << endl;

    cout << "stlist options:" << endl;

    std::stringstream cmd;
    cmd << stlistPath.string() << " -h 2>&1";
    std::stringstream strm;
    FILE * stlistFile = popen(cmd.str().c_str(), "r");

    char buff[1024] {};
    size_t result;

    while((result = fread(buff,1,sizeof(buff)-1, stlistFile)) == sizeof(buff)-1)
    {
        strm << buff;
    }
    if (result > 0)
    {
        strm << buff;
    }
    

    pclose(stlistFile);

    std::string stlistOutput = strm.str();

    size_t apos = stlistOutput.find("Available options:") + 19;

    size_t pos = apos;

    while((pos = stlistOutput.find("stlist", pos)) != std::string::npos)
    {
        stlistOutput.replace(pos, 6, "ustdfv4");
        pos += 7;
    }

    cout << stlistOutput.substr(apos, stlistOutput.size() - apos - 1);
    cout << "    5. Merge 2 STDF files into /tmp/output.std:" << endl
         << "           ustdfv4 -m -o /tmp/output.std module1.std module2.std" << endl << endl;


    return ret;
}
