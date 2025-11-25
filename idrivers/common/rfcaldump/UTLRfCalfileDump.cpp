////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Todor Petrov
// Cal file dump utility. 
////////////////////////////////////////////////////////////////////////////////

#include "dev/UTLCalfile.h"
#include <iostream>
#include <string>
using namespace std;

void UTL_ReportFatalError (const char* message)
{
	cout << message << endl;
}

void UTL_ReportCriticalError (const char* message)
{
	cout << message << endl;
}

int main (int argc, char** argv)
{
	if (argc == 1 || (argc == 2 && argv[1][0] == '-') || argc > 2)
    {
         cout << endl << "****************************************"  << endl << endl;
         cout <<         "                 RFCALDUMP"     << endl << endl;
         cout <<         "****************************************"  << endl << endl;
         cout <<         "  Tool to extract a binary RF calfile into text"     << endl << endl;
         cout << "  Usage: rfcaldump <input file> > <output file>"   << endl << endl;
         cout << "  Example: rfcaldump RED_DRAGONCalibration > rdCalDump.log" << endl << endl;
         cout <<         "****************************************"  << endl << endl;
         return 0;
    }

    cout << "*** RFCALDUMP ***" << endl;
    cout << "File Name: " << argv[1] << endl;
    UTL_CALFILE* cf = new UTL_CALFILE (argv[1], 99, 0, UTL_CALFILE_MODE_READ);
    string mtxt;
    cf->GetMasterRecord()->GetText(mtxt);
    cout << mtxt;
    const UTL_CALFILE_REC* rec = cf->NextRecord();
    while (rec)
    {
	    string txt;
        rec->GetText(txt);

        //if header in top scope, add line break
        if (rec->GetType() == UTL_CALFILE_REC_TYPE_SCOPE 
            && txt[0] >= 'A' 
            && txt[0] <= 'Z')
                cout << endl;

        cout << txt;
        rec = cf->NextRecord();
    }    
    delete cf;
	return 0;
}
