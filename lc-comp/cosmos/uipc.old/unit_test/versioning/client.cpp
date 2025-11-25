#include "version2.h"
#include <iostream>
#include <stdlib.h>
#include <string.h>

using namespace std;
using namespace LTXC;
using namespace Demo;


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    int exitCode = 0;

    Uipc::RemoteServer server(address, port);
    Versioning         version(server, "top");

	vector<string> methods = version.uipcGetInterfaceMethods();
	for (size_t i = 0; i < methods.size(); ++i)
		cout << methods[i] << endl;
	if (methods[0] != "std::string oneArgument(const std::string &)")
		exitCode = 1;

    if (version.oneArgument("hello", "world") != "hello")
		exitCode = 2;
    if (version.twoArguments("hello") != "hello")
		exitCode = 3;

    Map map;
    map.arg1 = false;
    map.arg2 = 0;
    map.arg3 = 0;
    map.arg4 = 0;
    map.arg6 = Color::Red;

    vector<bool> vbool;
    vbool.push_back(false);
    vector<unsigned char> vbyte;
    vbyte.push_back(0);
    vector<short> vshort;
    vshort.push_back(0);
    vector<int> vint;
    for (int i = 0; i < 1024; ++i)
        vint.push_back(0);
    // 32_to_64_porting
    vector<int64_t> vlong;
    vlong.push_back(0);
    vector<float> vfloat;
    vfloat.push_back(0);
    vector<double> vdouble;
    vdouble.push_back(0);
    vector<string> vstring;
    vstring.push_back("");
    vector<Color> vcolor;
    vcolor.push_back(Color::Red);
    vector<Map> vmap;
    vmap.push_back(map);
    vector<vector<int> > vvint;
    vvint.push_back(vint);
    Demo::Other         ref;
    vector<Demo::Other> vref;
    vref.push_back(ref);

    try
    {
        cout << version.newMethod(false, 0, 0, 0, 0, 0.0, 0.0,
                                  "hello", Color::Red, map,
                                  vbool, vbyte, vshort, vint, vlong, vfloat,
                                  vdouble, vstring, vcolor, vmap,
                                  vvint, ref, vref)
             << endl;
        exitCode = 4;
    }
    catch (Uipc::NotImplementedException& exp)
    {
        cout << "Caught expected NotImplementedException: " << exp.what() << endl;
    }

    cout << version.oneArgument("hello", "again") << endl;

    return exitCode;
}
