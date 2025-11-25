#include "Exception.h"
#include "Tokenize.h"
#include <string>
#include "ParseTree.h"
#include "WriteOAS3.h"
#include <iostream>
#include <stdexcept>
#include <string.h>

using namespace std;

static void usageError()
{
    cerr << "Usage: oas3idlc filename.idl" << endl;
}

static void writeOAS3Source(Top* top, const string& basename)
{
    string filename = basename + "_oas3.json";
    cout << "Creating " << filename << endl;

    ofstream        stream(filename.c_str(), ios_base::out);
    WriteOAS3Source oas3SourceWriter(stream, basename);

    top->write(oas3SourceWriter);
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

        pos = basename.rfind("/");
        if (pos != string::npos)
            basename.erase(0, pos + 1);

        // Now parse the input.
        Tokenize tokens(idlFilename);
        Top*     top = new Top(tokens, 0);

        // And write all the outputs.
        writeOAS3Source(top, basename);
    }
    catch (exception& exp)
    {
        usageError();
        cout << exp.what() << endl;
        return 1;
    }

    return 0;
}
