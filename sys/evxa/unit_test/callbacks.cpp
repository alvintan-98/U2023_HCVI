#include <iostream>
#include <errno.h>
#include "callbacks.h"
#include "globals.h"

using namespace std;



Callback::Callback(const TestheadConnection &testheadConnection) : StateNotification(testheadConnection)
{
}


Callback::~Callback()
{
}


void Callback::loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList)
{
  cout << "loadedSitesChange called" << endl;

  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);

}

void Callback::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
  cout << "lotChange called" << endl;
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
}


void Callback::programChange(const EVX_PROGRAM_STATE state, const char *message)
{
  /* These are the state changes that Jim wants to make sure we induce
   *    EVX_PROGRAM_BEGIN_CALIBRATION
   *    EVX_PROGRAM_CALIBRATING_DONE
   *    EVX_PROGRAM_READY
   *    EVX_PROGRAM_LOADED
   * The first two should happen when we run on the hardware. 
   * The last two are happening when running on the simulator.
   */
  cout << "Program changed: " << getProgramStateName(state) << " " << message << endl;
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
}

void Callback::programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
                    int hw_bin[], int pass[], unsigned int dsp_status)
{
  cout << "programRunDone called" << endl;
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
}

void Callback::selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList)
{
  cout << "selectedSitesChange called" << endl;
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
}

void Callback::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
  cout << "waferChange called" << endl;
  const char *exprVal = 
    programControl->getExpression("InitializeBinValues.SetBinValue.ShowAdditionalArgs", 
                                  EVX_SHOW_VALUE);
}

//-----------------------------------------------------------------------------
//
// The main loop to listen for and handle state notification callbacks.
//
//-----------------------------------------------------------------------------

void *Callback::Listen(void *)
{
	Callback *callback = new Callback(*testheadConnection);
	int sock = callback->getSocketId();

	while (1)
	{
		fd_set readfds;
		FD_ZERO(&readfds);
		FD_SET(sock, &readfds);

		if ((select(sock+1, &readfds, 0, 0, 0) < 0) && (errno != EINTR))
			break;

		if (FD_ISSET(sock, &readfds))
			callback->respond(sock);
	}

	cout << "Callback::Listen is returning" << endl;

	return 0;
}

