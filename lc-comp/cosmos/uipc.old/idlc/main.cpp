#include "Exception.h"
#include "Tokenize.h"
#include <string>
#include "ParseTree.h"
#include "WriteCpp.h"
#include <iostream>
#include <stdexcept>
#include <string.h>

using namespace std;

static void usageError()
{
    cerr << "Usage: idlc filename.idl" << endl;
}

static void writeCppHeader(Top* top, const string& basename)
{
    string filename = basename + ".h";
    cout << "Creating " << filename << endl;

    ofstream stream(filename.c_str(), ios_base::out);

    WriteCppHeader cppHeaderWriter(stream);
    top->write(cppHeaderWriter);

    WriteCppHeaderNoNamespace cppHeaderNoNamespaceWriter(stream);
    top->write(cppHeaderNoNamespaceWriter);
}

static void writeCppSource(Top* top, const string& basename)
{
    string filename = basename + ".cpp";
    cout << "Creating " << filename << endl;

    ofstream       stream(filename.c_str(), ios_base::out);
    WriteCppSource cppSourceWriter(stream, basename);

    top->write(cppSourceWriter);
}

int main(int argc, char* const argv[])
{
    try
    {
        if (argc != 2)
        {
            usageError();
            exit(1);
        }

        string idlFilename = argv[1];
        string basename    = idlFilename;
        size_t pos         = basename.rfind(".idl");
        if (pos != string::npos)
            basename.erase(pos);
        else
            throw invalid_argument("Error: filename is missing the .idl extension.");

        // Now parse the input.

        Tokenize tokens(idlFilename);
        Top*     top = new Top(tokens, 0);

        // And write all the outputs.

        writeCppHeader(top, basename);
        writeCppSource(top, basename);
    }
    catch (exception& exp)
    {
        usageError();
        cout << exp.what() << endl;
        return 1;
    }

    return 0;
}
