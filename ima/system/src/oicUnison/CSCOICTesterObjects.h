#ifndef _CSC_OIC_TESTER_OBJECTS_H_
#define _CSC_OIC_TESTER_OBJECTS_H_

#include <evxa/ProgramControl.hxx>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <atomic>

class BasicStateNotification;  //forward declaration of class
class BasicEvxioStreamClient;  //forward declaration of class

//---- Tester objects structure ------------------------------
class TesterObjects
{
public:

	static TesterObjects *getInstance() {
		if (sm_instance == 0)
		{
			sm_instance = new TesterObjects;
		}
		return sm_instance;
	}

	static ProgramControl *getProgram(){
		if (sm_instance == 0)
		{
			sm_instance = new TesterObjects;
		}
		return sm_instance->m_pProgram;
	}

	static TestheadConnection *getTestheadConnection(){
		if (sm_instance == 0)
		{
			sm_instance = new TesterObjects;
		}
		return sm_instance->m_pThConnection;
	}



	TesterConnection *m_pTester;
	TestheadConnection *m_pThConnection;
	ProgramControl *m_pProgram;
	BasicStateNotification *m_pStateNotif;
	BasicEvxioStreamClient *m_pEvxio;


	TesterObjects();
	~TesterObjects();



	EVXAStatus createTesterObjects(const char *testerName1, int head1);
	static void unload();
	void deleteTesterObjects();

	char* getClientName() {return client_name;}


private:

	static TesterObjects *sm_instance;
	char client_name[50];

};


// SNWaitObject - StateNotificationWait class
// This is a singleton class that is used to synchronize the StateNotification thread 
// with teh main thread.
// This takes the place of calling ProgramControl functions with the EVXA::WAIT parameter.
class SNWaitObject
{
private:
    std::mutex m_condMutex;
    std::condition_variable m_wakeUp;
    std::atomic<bool> m_taskComplete;
    unsigned int m_currentState;
    unsigned int m_currentMinorState;
    std::vector<EVX_PROGRAM_STATE> m_currentProgramStateArray;
    
    SNWaitObject();
    SNWaitObject(SNWaitObject const &) = delete;
    SNWaitObject(SNWaitObject &&) = delete;

 public:
    static SNWaitObject & GetInstance();
    void ExitNotificationEarly();
    

    /* setupProgramNotification will setup a condition variable
       and wait for the StateNotification to occur before continuing.
       This version will take an arry of EVX_PROGRAM_STATE so we can 
       wait for 1 of several different states.
       The array must end with MAX_EVX_PROGRAM_STATE
    */ 
    void setupProgramNotification(std::vector<EVX_PROGRAM_STATE> const & wait_program_states);

    /* waitForNotification will wait for the condition variable to be set 
       from the StateNotification.
    */ 
    void waitForNotification();

    /* senNotificationComplete will set the condtion variable to contiue 
       if the given wait_state and wait_program_wait state match
       what was given from setup.
    */ 
    void sendNotificationComplete(unsigned int wait_state, unsigned int wait_minor_state);

};

#endif

