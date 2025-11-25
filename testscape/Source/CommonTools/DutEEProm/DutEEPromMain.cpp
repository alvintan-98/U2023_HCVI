#include <qapplication.h>
#include "DutEEPromImpl.h"

#include "MSVSDefs.h"
#include "Sba/Sba.h"
#include "Sequencer.h"

//extern "C" int SbiOpen();

int main (int argc, char *argv[])
{

	QApplication app (argc, argv);
	StiSba sba;
	StiSequencer1 seq;	

/*
        if (SbiOpen() < 0)
        {
		qWarning ("Cannot open SBI, continue in emulation mode.");
        }
*/
    StiIDriver::InitializeStepBus (seq.GetBusType(),0);

	DutEEPromImpl dutEEProm;
	dutEEProm.readFromDut();

	app.setMainWidget (&dutEEProm);
	dutEEProm.show();
	int ret = app.exec();
	return ret;

}
