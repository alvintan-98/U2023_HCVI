#include "Exception.h"
#include "Tokenize.h"
#include <string>
#include "ParseTree.h"
#include "WritePyBind.h"
#include <iostream>
#include <stdexcept>
#include <string.h>

using namespace std;

static bool   pythonHideUipc = false;
static string idlFilename;
static string pythonCommonModule;


static void usageError()
{
    cerr << "Usage: pyidlc [-python] [-pythonCommonModule moduleName] [-pythonHideUipc] filename.idl" << endl;
}


static void parseCommandLine(int argc, char* const argv[])
{
    for (int it = 1; it < argc; ++it)
    {
        std::string arg = argv[it];
        if (arg[0] != '-')
        {
            if (!idlFilename.empty())
                throw std::runtime_error("Expected only one idl filename");

            idlFilename = std::move(arg);
            continue;
        }

        // Output bindings, but not reference UIPC types/support methods
        if (arg == "-pythonHideUipc")
            pythonHideUipc = true;
        else if (arg == "-pythonCommonModule")
        {
            if (!pythonCommonModule.empty())
                throw std::runtime_error("Expected only one value for -pythonCommonModule");
            ++it;
            if (it >= argc)
                throw std::runtime_error("Expected argument to -pythonCommonModule");
            pythonCommonModule = argv[it];
        }
    }
    if (idlFilename.empty())
    {
        usageError();
        exit(1);
    }
}

static void writePyBindHeader(Top* top, const string& basename)
{
    string filename = basename + ".pybind.h";
    cout << "Creating " << filename << endl;

    ofstream          stream(filename.c_str(), ios_base::out);
    WritePyBindHeader pyBindHeaderWriter(stream, basename);

    top->write(pyBindHeaderWriter);
}

static void writePyBindSource(Top* top, const string& basename)
{
    string filename = basename + ".pybind.cpp";
    cout << "Creating " << filename << endl;

    ofstream          stream(filename.c_str(), ios_base::out);
    WritePyBindSource pyBindSourceWriter(stream, basename, WritePyBindSource::PythonContext {pythonCommonModule, pythonHideUipc});

    top->write(pyBindSourceWriter);
}

int main(int argc, char* const argv[])
{
    try
    {
        parseCommandLine(argc, argv);

        string basename = idlFilename;
        size_t pos      = basename.rfind(".idl");
        if (pos != string::npos)
            basename.erase(pos);
        else
            throw invalid_argument("Error: filename is missing the .idl extension.");

        pos = basename.rfind("/");
        if (pos != string::npos)
            basename.erase(0, pos + 1);

        // Now parse the input.

        Tokenize tokens(idlFilename);
        Top*     top = new Top(tokens, 0);

        // And write all the outputs.
        writePyBindHeader(top, basename);
        writePyBindSource(top, basename);
    }
    catch (exception& exp)
    {
        usageError();
        cout << exp.what() << endl;
        return 1;
    }

    return 0;
}
