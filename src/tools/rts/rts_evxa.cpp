/*
** REAL-TIME STATISTICS
**
** 2010-09-10	RM  v2 release  (compiled against R15.4.0)
**                  - Added an "EXEC_OUTPUT_CHANGE" call when deleting the dlog entry, fixing an issue
**                  - where the tool would need to be started twice when the user had another dlog client enabled.
** 2010-06-22	RM  v1 release (State Notification model)
** 2010-05-27	RM  v0 release
**
*/

#include "rts_evxa.h"
#include "evxa/ProgramControl.hxx"
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif


using namespace std;

// Datalog column declarations
#define 	DL_EXP_COL         		0
#define 	DL_IMM_COL         		1
#define 	DL_BUFF_COL        		2

const int 	SIZE 					= 1024;
const int 	dlogDefaultIndex 		= 9;
char 		testerName				[SIZE];
/* State notification variables */
int 		isTesterReady;		// Are we connected to the tester with a program loaded?
int 		isProgramReady;		// Are we ok to send a start signal to the tester?
int 		isProgramLoaded;	// Is the program loaded?
int			isRunDone;			// Did we get the program run done signal from evxa?
int 		isSummaryDone;		// Did the dlog summary finish?

EVX_PROGRAM_STATE evxState;

//class BasicStateNotification;  //forward declaration of class
//int 	build_tester_connections (char *theTesterName);
//void 	delete_tester_objects();

//External Globals ------------------------------------------
//TesterObjectsStruct TesterObjects;


//---- TestObjects class functions ---------------------------
TesterObjectsStruct::TesterObjectsStruct(const MainFrame &frame) : m_frame(frame), tester(NULL), testhead(NULL),
		myProgram(NULL), statePtr(NULL), evxioPtr(NULL)
{
}


TesterObjectsStruct::~TesterObjectsStruct()
{
  deleteTesterObjects();
}


int TesterObjectsStruct::BuildTesterConnections()
{
	int timeout = 5;
	int head	= 1;

//	EVXA::initEnv();  /// Necessary?

	deleteTesterObjects();

	// Create a connection to a tester.
    tester = new TesterConnection(m_tester_name.c_str(), timeout);
    if (tester->getStatus() != EVXA::OK)
	{
//        fprintf(stdout, "\n");
//        fprintf(stderr, "Error in TesterConnection constructor:\n%s\n", tester->getStatusBuffer());
    	deleteTesterObjects();
        return(0);
	}

    // Create a Test head connection
	testhead = new TestheadConnection(*tester, head);
	if (testhead->getStatus()!=EVXA::OK)
	{
//		fprintf(stderr, "\nError in TesterHeadConnection constructor:\n%s\n",
//				testhead->getStatusBuffer());
//        printf("couldn't make test-head connection\n\n");
        deleteTesterObjects();
		return(0);
	}

	// Create a program connection
    myProgram = new ProgramControl(*testhead);
	if (myProgram->getStatus()!=EVXA::OK)
	{
//		fprintf(stderr, "\nError in TesterHeadConnection constructor:\n%s\n",
//				myProgram->getStatusBuffer());
//        printf("%s\n", statePtr->getStatusBuffer());
        deleteTesterObjects();
		return(0);
	}

	// Create a state notification
    statePtr = new BasicStateNotification (*testhead, m_frame);
    if (statePtr->getStatus() != EVXA::OK)
	{
//        fprintf(stderr, "\nError in  StateNotification constructor:\n%s\n",
//        		myProgram->getStatusBuffer());
        deleteTesterObjects();
        return(0);
	}
    return (1);
}


int TesterObjectsStruct::StartTester ()
{
	if (myProgram == NULL)
		return (EVXA::BAD_STATUS);

	isRunDone      = 0;
	isProgramReady = 0;

	EVXAStatus status;
	myProgram->clearStatus();
	status = myProgram->start(EVXA::NO_WAIT);
	return ((int)status);
}


int TesterObjectsStruct::AddDlogClient (const wxString &dlog_file)
{
	EVXAStatus 	status;

	if (myProgram == NULL)
		return (EVXA::BAD_STATUS);

	myProgram->clearStatus();

//	status = myProgram->setDatalogString(dlogDefaultIndex, DL_BUFF_COL, "STDFV4_BinaryDL");			// enVision
	status = myProgram->setDatalogString(dlogDefaultIndex, DL_IMM_COL, "LTXC_Datalog:STDFV4");		// Unison
	if (status != EVXA::OK)
		return(int(status));
	status = myProgram->setDatalogFileDestination(dlogDefaultIndex, dlog_file.c_str());
	status = myProgram->setDatalogFileFreq       (dlogDefaultIndex, "DlogFreq:Lot");
	status = myProgram->setDatalogString         (dlogDefaultIndex, DL_EXP_COL, "Dlog:FilterOn");
	status = myProgram->setDatalogString         (-1, -1, "EXEC_OUTPUT_CHANGE");		// asserts changes

	/* We want to return a 1 if everything went OK */
	if (status != EVXA::OK)
		return(0);
	else
		return(1);
}


int TesterObjectsStruct::DeleteDlogClient ()
{
	EVXAStatus status;

	if (myProgram == NULL)
		return (EVXA::BAD_STATUS);

	myProgram->clearStatus();

	status = myProgram->setDatalogString		( dlogDefaultIndex, DL_BUFF_COL, NULL ); // reset all values
	status = myProgram->setDatalogString		( dlogDefaultIndex, DL_IMM_COL, NULL );
	status = myProgram->setDatalogString		( dlogDefaultIndex, DL_EXP_COL, NULL );
	status = myProgram->setSampleFreqForStream	( dlogDefaultIndex, NULL );
	status = myProgram->setTestIdForStream		( dlogDefaultIndex, NULL );
	status = myProgram->setDatalogFileFreq		( dlogDefaultIndex, NULL );
	status = myProgram->setDatalogFileDestination( dlogDefaultIndex, NULL );
	status = myProgram->setDatalogString         (-1, -1, "EXEC_OUTPUT_CHANGE");		// asserts changes

	/* We want to return a 1 if everything went OK */
	if (status != EVXA::OK)
		return(0);
	else
		return(1);
}


int TesterObjectsStruct::OutputSummary ()
{
	EVXAStatus status;

	if (myProgram == NULL)
		return (EVXA::BAD_STATUS);

	myProgram->clearStatus();
	status = myProgram->outputFinalSummary(EVXA::WAIT);
//	status = myProgram->outputPartialSummary(EVXA::WAIT);
//	status = myProgram->clearPartialSummary(EVXA::WAIT);

	if (status == EVXA::OK){
		myProgram->setLotInformation(EVX_LotNextSerial, "1");
	}

   	return(int(status));
}

// Return the name of the loaded program
const char * TesterObjectsStruct::GetProgramName ()
{
	if (myProgram == NULL)
		return ("");
	else
		return(myProgram->getProgramName());
}

/*
 * This function returns a snapshot of whether or not a program has finished its run
 * by using the State Notification callback.
 */
int TesterObjectsStruct::GetProgramReady ()
{
	int status = isProgramReady && isRunDone;

	return (status);
}


/*
 * This function populates the vector "site_list" with
 * a compressed list of active sites.
 * i.e.  site_list = 1,3,4
 */
void TesterObjectsStruct::GetActiveSites (vector <int> &site_list)
{
	int i, highest_site;
	int *siteList;

	if (myProgram == NULL)
		return;

	site_list.clear();

	highest_site = myProgram->getNumberOfSelectedSites();
	siteList     = myProgram->getSelectedSites();

	// Search through each site in list for a '1'
	for (i=0; i<highest_site; i++){
		if (siteList[i] == 1){
			site_list.push_back(i);
		}
	}
}


/*
 * This calls the Program->isProgramLoaded() function, which unfortunately is not as
 * accurate as the Tester Notification version.  For example, this will return TRUE while
 * the program is *still* loading.
 *
 * However, this will give a snapshot view of whether or not a program is loaded when
 * Tester Notifications are quiet.
 */
bool TesterObjectsStruct::GetProgramLoaded ()
{
	if (myProgram == NULL)
		return (false);
	else{
		isTesterReady   = myProgram->isProgramLoaded();
		isProgramLoaded = isTesterReady;

		if (isTesterReady)
			return(true);
		else
			return(false);
	}
}


int TesterObjectsStruct::GetSummaryDone ()
{
	return (isSummaryDone);
}


/*
 * Main loop to catch EVTC notifications
 */
void TesterObjectsStruct::MainServerLoop()
{
	fd_set read_fd;
	int stateSockId;
	int testerConnected;
	int num_fds, num_ready;

	while(1){
		testerConnected = 1;
		isProgramReady  = 0;
		isSummaryDone   = 0;
		while(testerConnected == 1){
			/*
			 * If statePtr is NULL, we don't have contact with the tester
			 * Break from inner loop and rebuild tester connections
			 */
			if (statePtr == NULL){
				testerConnected = 0;
				isProgramReady  = 0;
				isSummaryDone   = 0;
//				fprintf(stderr, "No contact with the tester.  state ptr was null\n");
				break;
			}

			stateSockId = statePtr->getSocketId();

			FD_ZERO(&read_fd);
			FD_SET (stateSockId, &read_fd); //add state notifications to select

			num_fds = stateSockId+1;

			//Blocking call, select "loop", waiting for a notification
			if((num_ready = select(num_fds, &read_fd, NULL, NULL, NULL)) < 0) {
//				perror("MainServerLoop select failed");
//				printf(" %d\n", num_ready);
			}

			if(FD_ISSET(stateSockId, &read_fd)) {//handle requests for state notifications.
				if(statePtr->respond(stateSockId) != EVXA::OK) {
					const char *errbuf = statePtr->getStatusBuffer();
//					fprintf(stdout, "ERROR state respond: %s\n\n", errbuf);
					testerConnected = 0;
				}
			}
		} // while()

		// Tester connection is broken, send back an event
//		wxCommandEvent ee(wxEVT_UPDATE_GUI);
//		ee.SetInt(RTS_START_BTN|RTS_LOOP_RUN_BOX);
//		ee.SetString("false");
//		m_frame->AddPendingEvent(ee);  // send message
		sleep(1);

		BuildTesterConnections();
	}
	return;
}


void BasicStateNotification::programRunDone(const int array_size,int site[],int serial[],int swbin[],int hwbin[],int pass[],LWORD dsp_status)
{
//	printf("program run done!\n");
	isRunDone = 1;

	wxCommandEvent ee(wxEVT_RUN_DONE); //, GetId() );
	m_frame.GetEventHandler()->AddPendingEvent(ee);
}


void BasicStateNotification::programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	wxCommandEvent ee(wxEVT_UPDATE_TESTER_STATUS);

	evxState = state;
//printf("%d, %s\n", state, text_msg);
	switch (state) {
	case EVX_PROGRAM_LOADING:
		isRunDone      = 0;
		isProgramReady = 0;
		isProgramLoaded= 0;
		isTesterReady  = 0;
		isSummaryDone  = 0;
		break;

	case EVX_PROGRAM_LOADED:
		isRunDone      = 0;
		isProgramReady = 1;
		isProgramLoaded= 1;
		isTesterReady  = 1;
		isSummaryDone  = 0;
		ee.SetInt(EVX_PROGRAM_LOADED);
		m_frame.GetEventHandler()->AddPendingEvent(ee);
		break;

	case EVX_PROGRAM_SAVING:
		isRunDone      = 0;
		isProgramReady = 0;
		isProgramLoaded= 1;
		isTesterReady  = 0;
		break;

	case EVX_PROGRAM_SAVED:
		isRunDone      = 0;
		isProgramReady = 1;
		isProgramLoaded= 1;
		isTesterReady  = 1;
		break;

	case EVX_PROGRAM_UNLOADING:
		isRunDone      = 0;
		isProgramReady = 0;
		isProgramLoaded= 0;
		isSummaryDone  = 0;
		isTesterReady  = 0;
		ee.SetInt(EVX_PROGRAM_UNLOADING);
		m_frame.GetEventHandler()->AddPendingEvent(ee);
		break;

	case EVX_PROGRAM_START:
		isRunDone      = 0;
		isProgramReady = 0;
		isProgramLoaded= 1;
		isTesterReady  = 1;
		isSummaryDone  = 0;
		break;

	case EVX_PROGRAM_READY:
		isProgramReady = 1;
		isTesterReady  = 1;
		break;

	case EVX_PROGRAM_RUNNING:
		isRunDone      = 0;
		isProgramReady = 0;
		isSummaryDone  = 0;
		isProgramLoaded= 1;
		break;

	case EVX_SUMMARY_COMPLETE:
		isSummaryDone = 1;
//		printf("Program summary complete\n");
		break;

	case EVX_ENVISION_DLOG_CHANGE:						// Doesn't work
//		printf("State Notification: Dlog changed\n");
		break;
	default:
		break;
	}  //end switch

//	printf("program change: %d %s\n", state, text_msg);
//	printf("evxa tester ready: %d\n", isTesterReady);
}


//~ void BasicStateNotification::dlogChange(const EVX_DLOG_STATE state)
//~ {
//~ printf("dlog state: %d...............\n", state);
	//~ switch (state) {
		//~ case EVX_DLOG_ON:
//~ //printf("dlog turned on\n");
		//~ break;
//~ 
	//~ default:
		//~ break;
	//~ }
//~ }


void BasicStateNotification::testerReady(void)
{
	isTesterReady = 1;
}


void BasicStateNotification::restartTester(void)
{
	isTesterReady  = 0;
	isProgramLoaded= 0;
}

void BasicStateNotification::evtcDisconnected(void)
{
	wxCommandEvent ee(wxEVT_UPDATE_TESTER_STATUS);
	ee.SetInt(10);
	m_frame.GetEventHandler()->AddPendingEvent(ee);
}


/*
 * Cleanup
 */
void TesterObjectsStruct::deleteTesterObjects()
{
	if (tester != NULL){
		delete tester;
		tester = NULL;
	}
	if (testhead  != NULL){
		delete testhead;
		testhead = NULL;
	}
	if (myProgram != NULL){
		delete myProgram;
		myProgram = NULL;
	}
	if (statePtr != NULL){
		delete statePtr;
		statePtr = NULL;
	}
}
