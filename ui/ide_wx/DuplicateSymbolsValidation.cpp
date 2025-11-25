#include "DuplicateSymbolsValidation.h"
#include <string>
#include <cstdio>
#include <iostream>
#include <algorithm>
#include <ctype.h>
#include <vector>
#include <set>
#include <map>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <boost/filesystem.hpp>
#include <boost/crc.hpp>
#include <cxxabi.h> // needed for abi::__cxa_demangle
#ifndef DUPLICATE_SYMBOLS_UNIT_TEST
#include <wx/thread.h>
#include <TestProg.hxx>
#include <evxa/ProgramControl.hxx>
#endif // DUPLICATE_SYMBOLS_UNIT_TEST


using namespace std;
namespace bfs = boost::filesystem;
// map from symbol name (not demangled) to a list of libraries that include that symbol
typedef map<string, vector<string>> SymbolMap;

// BEGIN UNNAMED NAMESPACE
namespace
{

    // parse a line of output from nm
    struct nmOutput
    {
        string file;
        char   section;
        string signature;

        nmOutput(string line)
            : section(' ')
        {
            try
            {
                std::stringstream ss(line);
                vector<string>    fields;
                string            field;
                while (getline(ss, field, '|'))
                {
                    // remove spaces and tabs
                    field.erase(remove_if(field.begin(), field.end(), ::isblank), field.end());
                    fields.push_back(field);
                }
                size_t colonPos = fields[0].find(":");
                if (colonPos != string::npos)
                {
                    file      = fields[0].substr(0, colonPos);
                    file      = file.substr(file.rfind("/") + 1);
                    signature = fields[0].substr(colonPos + 1);
                    // symbols can have a version string that shows up as a suffix after an
                    // @ sign. Strip that off.
                    size_t atPos = signature.find('@');
                    if (atPos != string::npos)
                        signature = signature.substr(0, atPos);
                }
                else
                    throw runtime_error("colon not found separating file name from symbol name");

                if (fields.size() > 2 && !fields[2].empty())
                    section = fields[2][0];
                else
                    throw runtime_error("no field for section");
            }
            catch (std::exception& e)
            {
                throw runtime_error(string("Error parsing nm output") + line + " : " + e.what());
            }
        }
    };

    // Get the library dependencies of the passed in library or file.
    vector<bfs::path> getLibs(bfs::path filepath, ostream& err)
    {
        vector<bfs::path> rval;
        string            outputString;
        char              buffer[1024];

        bfs::path ldd = bfs::path("/usr/bin/ldd");

        // first add the file itself
        boost::system::error_code ec;
        rval.push_back(bfs::canonical(filepath, ec));

        // use ldd to get the dependencies of the library
        FILE* output = popen((ldd.native() + " " + filepath.native() + " 2> /dev/null").c_str(), "r");
        while (!feof(output))
        {
            if (fgets(buffer, 1024, output) != NULL)
                outputString += buffer;
        }
        pclose(output);

        std::stringstream ss(outputString);
        std::string       line;
        while (std::getline(ss, line, '\n'))
        {
            // skip not found lines
            if (line.find("not found") != string::npos)
                continue;

            // remove the memory address
            size_t openParenPos = 0;
            if ((openParenPos = line.find("(")) != string::npos)
            {
                size_t closeParenPos = line.find(")", openParenPos);
                if (closeParenPos != string::npos)
                    line.erase(openParenPos, closeParenPos - openParenPos + 1);
            }

            // remove the library name (leaving only the resolved library path)
            size_t arrowPos = 0;
            if ((arrowPos = line.find("=>")) != string::npos)
                line.erase(0, arrowPos + 2);

            // remove spaces and tabs
            line.erase(remove_if(line.begin(), line.end(), ::isblank), line.end());

            try
            {
                // Get the canonical path to the library
                if (!line.empty() && bfs::exists(line))
                    rval.push_back(bfs::canonical(line));
            }
            catch (const bfs::filesystem_error& ex)
            {
                err << ex.what() << endl;
            }
        }
        return rval;
    }

    // get the symbols from the given library and add them to the symbol table
    void getSymbols(string filepath, SymbolMap& symbols, ostream& err)
    {
        string outputString;
        char   buffer[1024];
        bfs::path nm = bfs::path("/usr/bin/nm");
        // Run nm with options
        // -g globals only
        // -A print file names
        // -fsysv SysV nm format (it's the easiest to parse)
        FILE* output = popen((nm.native() + " -gA -fsysv " + filepath + " 2> /dev/null").c_str(), "r");
        while (!feof(output))
        {
            if (fgets(buffer, 1024, output) != NULL)
                outputString += buffer;
        }
        pclose(output);

        if (outputString.find("no symbols") == string::npos)
        {
            std::stringstream ss(outputString);
            std::string       line;
            while (std::getline(ss, line, '\n'))
            {
                if (!line.empty() && line.find("Symbols from " + filepath) == string::npos && (line.find("Name") == string::npos || line.find("Class") == string::npos || line.find("Type") == string::npos))
                {
                    try
                    {
                        nmOutput nmo(line);
                        // skip undefined symbols and weak symbols
                        if (nmo.section != 'U' && nmo.section != 'v' && nmo.section != 'V' && nmo.section != 'w' && nmo.section != 'W')
                            symbols[nmo.signature].push_back(nmo.file);
                    }
                    catch (std::exception& e)
                    {
                        err << e.what() << endl;
                    }
                }
            }
        }
    }

    // generate a checksum for the symbol table
    long getCrc(SymbolMap& symbols)
    {
        boost::crc_32_type crc32;
        for (SymbolMap::iterator symbolsIter = symbols.begin(); symbolsIter != symbols.end(); ++symbolsIter)
        {
            crc32.process_bytes(symbolsIter->first.c_str(), symbolsIter->first.size());
            for (vector<string>::iterator libsIter = symbolsIter->second.begin(); libsIter != symbolsIter->second.end(); ++libsIter)
                crc32.process_bytes(libsIter->c_str(), libsIter->size());
        }
        return crc32.checksum();
    }

    // write symbol table to the cache file
    void writeCache(bfs::path cacheFilePath, SymbolMap& symbols)
    {
        ofstream cacheFile(cacheFilePath.native());
        if (cacheFile.good())
        {
            for (SymbolMap::iterator symbolsIter = symbols.begin(); symbolsIter != symbols.end(); ++symbolsIter)
            {
                cacheFile << symbolsIter->first << ",";
                for (vector<string>::iterator libsIter = symbolsIter->second.begin(); libsIter != symbolsIter->second.end(); ++libsIter)
                    cacheFile << *libsIter << ",";
                cacheFile << endl;
            }
            cacheFile << "Checksum: " << getCrc(symbols) << endl;
        }
    }

    // read symbol table from the cache file
    void readCache(bfs::path cacheFilePath, SymbolMap& symbols, ostream& err)
    {
        boost::system::error_code accessErr;
        // test whether cache is valid
        bool cacheExists = bfs::exists(cacheFilePath, accessErr);
        if (cacheExists && !accessErr)
        {
            // don't use cache if it's over 24 hours old
            time_t modified = last_write_time(cacheFilePath);
            // age is the number of seconds since the cache file was modified
            double age = difftime(std::time(NULL), modified);
            if (age > 24 * 60 * 60)
                return;
        }
        else // cache file not found
            return;

        // read cache file
        ifstream cacheFile(cacheFilePath.native());
        if (cacheFile.good())
        {
            string line;
            while (getline(cacheFile, line, '\n').good())
            {
                istringstream lineStream(line);
                string        field;
                //
                // Compare checksum to the symbol table entries read in so far
                if (line.find("Checksum:") == 0)
                {
                    long checksum = 0;
                    // skip over "Checksum:"
                    getline(lineStream, field, ':');
                    // read the checksum value
                    lineStream >> checksum;
                    // compare the checksum value read from the file to the generated checksum
                    // from the symbol entries that we read
                    if (checksum != getCrc(symbols))
                    {
                        symbols.clear();
                        cerr << "Checksum error reading symbol cache file. Not using cache." << endl;
                    }
                    return;
                }
                //
                // Read symbol and library name from file
                else
                {
                    string symbolName;
                    getline(lineStream, symbolName, ',');
                    string libraryName;
                    while (getline(lineStream, libraryName, ',').good())
                        symbols[symbolName].push_back(libraryName);
                }
            }
            // if we got here we never found a checksum entry.
            symbols.clear();
        }
    }

    // Get symbols from all dependencies of utlrt and plugins
    void getUnisonSymbols(SymbolMap& symbols, ostream& err)
    {
        char* cdEnv(getenv("CUSTOMER_DIR"));
        char* anEnv(getenv("ARCH_NAME"));
        char* tgEnv(getenv("TARGET_NAME"));

        symbols.clear();

        if (cdEnv && anEnv && tgEnv)
        {
            string    archName(anEnv);
            bfs::path customerDir(cdEnv);
            bfs::path libdir    = customerDir / archName;
            bfs::path cacheFile = bfs::path("/tmp/") / (string(tgEnv) + "_symbols.csv");

            readCache(cacheFile, symbols, err);

            if (!symbols.empty())
                return;

            std::set<bfs::path> libraries;
            try
            {
                auto utlrtLibs(getLibs(customerDir / "bin/utlrt", err));
                libraries.insert(utlrtLibs.begin(), utlrtLibs.end());

                // get symbols from each .so in plugins
                for (bfs::recursive_directory_iterator it(customerDir / "plugins"); it != bfs::recursive_directory_iterator(); ++it)
                {
                    if (it->path().extension().native() == ".so" && it->path().native().find("diagnostic") == string::npos)
                    {
                        auto pluginLibs(getLibs(it->path(), err));
                        libraries.insert(pluginLibs.begin(), pluginLibs.end());
                    }
                }
                for (std::set<bfs::path>::iterator libIter = libraries.begin(); libIter != libraries.end(); ++libIter)
                    getSymbols(libIter->native(), symbols, err);
            }
            catch (const bfs::filesystem_error& ex)
            {
                err << "file error " << ex.what() << endl;
            }
            writeCache(cacheFile, symbols);
        }
    }

} // END OF UNNAMED NAMESPACE

void DuplicateSymbolsValidationImpl(const vector<string>& libraryNames, ostream& out, ostream& err)
{
    try
    {
        SymbolMap           unisonSymbols;
        SymbolMap           appLibSymbols;
        std::set<bfs::path> appLibLibraries;
        bool                passed = true;

        vector<string> exclusions = {"__bss_start", "_edata", "_end", "_fini", "_init"};
        if (!libraryNames.empty())
        {
            getUnisonSymbols(unisonSymbols, err);

            for (vector<string>::const_iterator libIter = libraryNames.begin(); libIter != libraryNames.end(); ++libIter)
            {
                if (!bfs::exists(*libIter))
                {
                    err << "The application library to be validated: " << *libIter << " does not exist." << endl;
                    passed = false;
                }
                // Get dependencies for passed in application libraries
                auto applibLibs(getLibs(bfs::path(*libIter), err));
                appLibLibraries.insert(applibLibs.begin(), applibLibs.end());
            }
        }
        // Get symbols for application libraries
        for (std::set<bfs::path>::iterator libIter = appLibLibraries.begin(); libIter != appLibLibraries.end(); ++libIter)
            getSymbols(libIter->native(), appLibSymbols, err);

        // Check the application library symbols against the Unison symbols
        for (SymbolMap::iterator symbolsIter = appLibSymbols.begin(); symbolsIter != appLibSymbols.end(); ++symbolsIter)
        {
            const string& symbolName = symbolsIter->first;

            // Some symbols are expected to be duplicated in every library. Skip them
            if (find(exclusions.begin(), exclusions.end(), symbolName) != exclusions.end())
                continue;

            // Search for this application library symbol in the Unison symbols list
            auto iter = unisonSymbols.find(symbolName);
            if (iter != unisonSymbols.end())
            {
                // we found a duplicated symbol. Check the libraries that have that symbol in the application library
                // and see whether they came from the same library in the Unison dependencies.
                const vector<string>& unisonLibrariesUsingSymbol = iter->second;
                const vector<string>& appLibLibrariesUsingSymbol = symbolsIter->second;
                for (vector<string>::const_iterator libsIter = appLibLibrariesUsingSymbol.begin(); libsIter != appLibLibrariesUsingSymbol.end(); ++libsIter)
                {
                    if (find(unisonLibrariesUsingSymbol.begin(), unisonLibrariesUsingSymbol.end(), *libsIter) == unisonLibrariesUsingSymbol.end())
                    {
                        // demangle the symbol name
                        int   status              = 0;
                        char* demangledSymbolName = abi::__cxa_demangle(symbolName.c_str(), 0, 0, &status);
                        out << "The symbol ";
                        if (status == 0 && demangledSymbolName)
                            out << demangledSymbolName;
                        else
                            out << symbolName;
                        out << " is in the application library " << *libsIter << " and also in the library " << unisonLibrariesUsingSymbol.front() << endl;
                        free(demangledSymbolName);
                        passed = false;
                        break;
                    }
                }
            }
        }
        if (passed)
            out << "Check passed, no duplicated symbols were found." << endl
                << endl;
        else
            out << "Validation failed." << endl
                << endl;
    }
    catch (std::exception& e)
    {
        err << "DuplicateSymbolsValidation fatal error: " << e.what() << endl;
    }
}

#ifndef DUPLICATE_SYMBOLS_UNIT_TEST
class DuplicateSymbolsValidationThread : public wxThread
{
public:
    DuplicateSymbolsValidationThread(const vector<string>& libraryNames, ProgramControl* pc)
        : wxThread(wxTHREAD_DETACHED)
        , libraryNames(libraryNames)
        , pc(pc)
    {
    }
    virtual ~DuplicateSymbolsValidationThread()
    {
    }

protected:
    virtual ExitCode Entry()
    {
        DuplicateSymbolsValidationImpl(libraryNames, stdout, stderr);
        // output to data viewer
        // it should be save to do this in a thread. ProgramControl is thread safe.
        if (pc)
        {
            pc->writeln(STDOUT, stdout.str().c_str());
            pc->writeln(STDOUT, stderr.str().c_str());
        }
        return (wxThread::ExitCode)0; // success
    }
    ProgramControl* pc;
    stringstream    stdout, stderr;
    vector<string>  libraryNames;
};

bool DuplicateSymbolsValidation(const vector<string>& libraryNames)
{
    ProgramControl* pc = EV_CURTP->GetProgramControlPtr();

    // write the header first, so it comes out right away.
    ostringstream header;
    header << "Duplicated symbols validation report for libraries:" << endl;
    for (vector<string>::const_iterator libIter = libraryNames.begin(); libIter != libraryNames.end(); ++libIter)
        header << *libIter << endl;
    header << "---------------------------------------------------" << endl;
    pc->writeln(STDOUT, header.str().c_str());

    // start a thread to do the validation. it can take a while and we don't
    // want to hang testtool in the meantime.
    auto duplicateSymbolsValidationThread = new DuplicateSymbolsValidationThread(libraryNames, pc);
    if (duplicateSymbolsValidationThread->Create() != wxTHREAD_NO_ERROR)
        cerr << "could not create thread" << endl;
    if (duplicateSymbolsValidationThread->Run() != wxTHREAD_NO_ERROR)
        delete duplicateSymbolsValidationThread;
    return true;
}
#endif // DUPLICATE_SYMBOLS_UNIT_TEST