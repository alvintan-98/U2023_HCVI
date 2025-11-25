#include <qapplication.h>
//#include "MSVSDefs.h"
#include "mainform.h"

int main (int argc, char* argv[])
{
#ifndef WIN32
/*
    if (argc<2) {
	printf("Usage:%s tester_name\n", argv[0]);
	return -1;
    }

    char dir_name[256];
    char *tester_name = argv[1];

	
    sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
    EnvisionSetInventoryDir(dir_name);

    sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_data/",tester_name);
    EnvisionSetCalibrationDir(dir_name);

    sprintf(dir_name,"/ltx/testers/%s/calfiles/cx_var/",tester_name);
    EnvisionSetLocalVarDir(dir_name);

    sprintf(dir_name,"/ltx/testers/%s/dlog/",tester_name);
    EnvisionSetDlogDir(dir_name);
	*/
#endif
    //ConnectIDriversStandAlone();

    QApplication fxPPApp (argc, argv); 
    MainForm mainForm(0, 0);

#ifndef WIN32
	QFont font;
	font.setPointSize(10);
	mainForm.setFont(font);
#endif
    fxPPApp.setMainWidget(&mainForm);
    mainForm.show();

    int ret = fxPPApp.exec();
    return ret;

}
