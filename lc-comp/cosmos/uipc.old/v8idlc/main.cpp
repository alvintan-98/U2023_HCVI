#include "Exception.h"
#include "Tokenize.h"
#include <string>
#include "ParseTree.h"
#include "WriteV8Bind.h"
#include <iostream>
#include <stdexcept>
#include <string.h>

using namespace std;

static void usageError()
{
    cerr << "Usage: v8idlc filename.idl" << endl;
}

static void writeV8BindHeader(Top* top, const string& basename)
{
    string filename = basename + ".v8bind.h";
    cout << "Creating " << filename << endl;

    ofstream          stream(filename.c_str(), ios_base::out);
    WriteV8BindHeader v8BindHeaderWriter(stream, basename);

    top->write(v8BindHeaderWriter);
}

static void writeV8BindSource(Top* top, const string& basename)
{
    string filename = basename + ".v8bind.cpp";
    cout << "Creating " << filename << endl;

    ofstream          stream(filename.c_str(), ios_base::out);
    WriteV8BindSource v8BindSourceWriter(stream, basename);

    top->write(v8BindSourceWriter);
}

static void writeV8BindTypes(Top* top, const string& basename)
{
    string filename = basename + ".d.ts";
    cout << "Creating " << filename << endl;

    ofstream         stream(filename.c_str(), ios_base::out);
    WriteV8BindTypes v8BindTypesWriter(stream);

    top->write(v8BindTypesWriter);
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

        writeV8BindHeader(top, basename);
        writeV8BindSource(top, basename);
        writeV8BindTypes(top, basename);
    }
    catch (exception& exp)
    {
        usageError();
        cout << exp.what() << endl;
        return 1;
    }

    return 0;
}
