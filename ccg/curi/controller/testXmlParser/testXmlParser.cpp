#if (defined(WIN32) || defined(_WINDOWS))
#include <windows.h>
#endif

#include <string>
#include <cmos_curi_settings_xmlParser.h>

#include <iostream>


int main (int argc, char *argv[])
{
    curi::settings::xml::curiConfiguration curiConf("V:\\agilliga_CURI_v1_win\\isg\\curi\\build\\win32\\asl\\CURI\\debug\\curi_conf.xml");

//    curi::settings::xml::curiConfiguration curiConf;

	curiConf.scan();

	curiConf.showAll(std::cout, "    ");

	return(0);
}


