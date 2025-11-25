#include <qapplication.h>
#include <qfileinfo.h>
#include "SMIQMainForm.h"

char HOME_DIR[512];
#ifdef WIN32
//const char CONFIG_DIR[] = "./";
#else
const char CONFIG_DIR[] = "/tmp/";
#endif

void SetHomeDir(const char* dir)
{
    if (!dir || !(*dir)) {
		strcpy(HOME_DIR, "./");
    }
    else {
		strcpy(HOME_DIR, dir);
		int l = strlen(dir)-1;
		char lastChar = dir[l];
		if (lastChar != '\\' && lastChar != '/') {
			HOME_DIR[++l] = '/';
			HOME_DIR[++l] = '\0';
		}
    }    

}

#ifdef WIN32
const char* GetConfigDir()
{
	return HOME_DIR;
}
#else
const char* GetConfigDir()
{
	return CONFIG_DIR;
}
#endif

int main (int argc, char* argv[])
{
    QFileInfo fi(argv[0]);
    SetHomeDir(fi.dirPath());

    QApplication SMIQApp (argc, argv); 
    SMIQMainForm mainForm(0, 0);

    SMIQApp.setMainWidget(&mainForm);
    mainForm.show();

    int ret = SMIQApp.exec();
    return ret;

}
