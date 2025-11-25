////////////////////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// StateNotification.hxx
//
//	Header file for StateNotification class. This is part of the Envision++
//	Access Library. This class is used to register for state notifications.
//	This class must be sub-classed and the virtual methods corresponding to
//	the state notifications must be redefined. When a state notification
//	is generated, the corresponding virtual methods get called.
//
//
///////////////////////////////////////////////////////////////////////////////////
#ifndef STATE_NOTIFICATION_HXX
#define STATE_NOTIFICATION_HXX

#include <X11/Xlib.h>

#include <vector>
#include "EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "EVX_Types.hxx"
#include "TestheadConnection.hxx"
#include "alarms_def.hxx"


class DmdDeviceResultRecord
{
public:
    void setSiteNumber(unsigned int siteNumber){ m_siteNumber = siteNumber; }
    unsigned int getSiteNumber() const { return m_siteNumber; }
    void setStatus(DmdTestStatus status) { m_status = status; }
    DmdTestStatus getStatus() const { return m_status; }
    void setHardBinNumber(unsigned int number) { m_hardBinNumber = number; }
    unsigned int getHardBinNumber() const { return m_hardBinNumber; }
    void setHardBinName(const std::string& name) { m_hardBinName = name; }
    const std::string& getHardBinName() const { return m_hardBinName; }
    void setSoftBinNumber(unsigned int number) { m_softBinNumber = number; }
    unsigned int getSoftBinNumber() const { return m_softBinNumber; }
    void setSoftBinName(const std::string& name) { m_softBinName = name; }
    const std::string& getSoftBinName() const { return m_softBinName; }
    void setSerialNumber(const EVXA_ULONG SerialNumber) { m_SerialNumber = SerialNumber; }
    const EVXA_ULONG getSerialNumber() const { return m_SerialNumber; }
private:
    DmdTestStatus m_status;
    unsigned int m_siteNumber;
    unsigned int m_hardBinNumber;
    std::string m_hardBinName;
    unsigned int m_softBinNumber;
    std::string m_softBinName;
    EVXA_ULONG m_SerialNumber;
};

class StateNotificationImpl;

//class StateNotification
class StateNotification 
    { 

private:

    StateNotificationImpl *notify_data;	
  
    StateNotification(); 
    StateNotification(const StateNotification &); 
    StateNotification & operator=(const StateNotification &); 

public: 

    //constructor
    StateNotification(const TestheadConnection &testheadcxn);
  
    //destructor 
    virtual ~StateNotification(); 

    //Returns the socket id connection to the State Notification Server
    int getSocketId(void) const;

    //Returns an fd_set with all of the StateNotification sockets set.
    fd_set *getAllSocketIds(void) const;

    //Returns the TestheadConnection that was passed in the constructor
    TestheadConnection *getTestheadConnection() const;
  
    //These functions register for Notifications
    EVXAStatus registerNotification (const int array_size, const EVX_STATE evx_state[]); 
    EVXAStatus registerNotification (const EVX_STATE evx_state); 
  

    //These functions unregister for Notifications 
    EVXAStatus unregisterNotification(const int array_size, const EVX_STATE evx_state[]); 
    EVXAStatus unregisterNotification(const EVX_STATE evx_state); 
  

    //The following functions register  for specific expressions 
    EVXAStatus registerExpression (const int array_size, const char **expression, const char *expr_obj_name=NULL); 
    EVXAStatus registerExpression (const char *expression, const char *expr_obj_name=NULL); 

    //The following functions unregister for specific expressions
    EVXAStatus unregisterExpression (const int array_size, const char **expression, const char *expr_obj_name=NULL);	
    EVXAStatus unregisterExpression (const char *expression, const char *expr_obj_name=NULL); 

    //The following functions register  for specific objects
    EVXAStatus registerObject (const int array_size, const char **object); 
    EVXAStatus registerObject (const char *object); 

    //The following functions unregister for specific objects 
    EVXAStatus unregisterObject (const int array_size, const char **object); 
    EVXAStatus unregisterObject (const char *object); 
  
    //The following function re-establishes a connection with the notification server
    EVXAStatus reconnectNotification(int numTrys = 1, int interval = 0);
	
    //This function is called from the application's select() loop. First verifies
    //that the sock_id is the notification socket. Then reads from the socket, looks inside
    //the data structure to determine what type of tester state change, reads any 
    //additional data from the socket and sets up any data structures. Finally calls the
    //appropriate functions passing in any data structures needed. The second argument,
    //"void *data", is for LTX internal software usage only. OperatorTool and other
    //customer written programs should not use this argument.
    EVXAStatus respond(int sock_id, void *data=NULL); 

    //Error handling 
    EVXAStatus getStatus() const; 
    const char *getStatusBuffer() const; 
    EVXAStatus clearStatus(); 

    // The following function is provided as a convenience to allow program
    // states to be displayed in debug messages, etc.
    const char *getProgramStateName(EVX_PROGRAM_STATE state);

    // The following function is provided as a convenience to allow tester
    // states to be displayed in debug messages, etc.
    const char *getTesterStateName(EVX_STATE state);

    //Following default virtual member functions, turn off the corresponding State Notification.
    //The exceptions are objectChange() and expressionChange() and restartTester(),
    //these do nothing by default.
    //If any of these virtual functions are redefined in the sub-class, notifications
    //corresponding to those functions will be automatically turned on.

    //The following function dlogChange()  is called when an EVX_DLOG_CHANGE
    //notification is generated.	
    virtual void dlogChange(const EVX_DLOG_STATE state);

    //the following function expressionChange() is called when an
    //EVX_EXPRESSION_CHANGE notification is generated. expr_obj_name
    //provides the name of the exression object that changed. the
    //optool and other processes can use the default value if
    //only concerned with the optool's production panel system variables
    virtual void expressionChange(const char *expr_obj_name=NULL);
    // Like the above function except that in addition to the expression
    // object name, the expression's name, value in string format and site 
    // number are also provided.  Note: expr_obj_name, expr_name and expr_value
    // could be a NULL pointer.  The application must validate these inputs
    // before use!
    virtual void expressionChange(const char *expr_obj_name, const char *expr_name,
                                  const char *expr_value, int site);
        
    //The following function objectChange()  is called when an EVX_OBJECT_CHANGE
    //notification is generated. The structure 	XClientMessageEvent is to be used
    //only by the LTX Envision++ internal software. This structure is not useful
    //to the customers. When this notification is generated, customers' programs
    //need to update all of the registered objects and expresions using the  Access
    //Library APIs.
    virtual void objectChange(const XClientMessageEvent xmsg);	
	
    //The following function programChange() is called when an EVX_PROGRAM_CHANGE state notification
    //is generated. Argument prog_state defines the exact nature of the change, argument
    //text_message is some useful text message passed along by the process that
    //generated the notification, possibly the name of the test program
    virtual void programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message); 

    //This function implements update mode variables which are also operator
    //variables, these include Operator, LofId, SublotId
    virtual void modVarChange(const int id, char *value);
        
    //The following function programRunDone() is called when an EVX_PROGRAM_RUN_DONE
    //notification is generated. Argument array_size defines the size of the int array
    //data that are also passed along. The data site contains the array of site numbers,
    //serial is the array of serial numbers, sw_bin is the array of software bins, hw_bin is the
    //array of the hardware bins and the argument pass is an array containing pass/fail
    //information, 0=FAIL, 1=PASS.
    virtual void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
				int hw_bin[], int pass[], EVXA_ULONG dsp_status = 0);

    //The following function restartTester() is called when the tester is restarted
    //and is sent to all processes registered for at least one notification
    virtual void restartTester(void);

    // The following function evtcDisconnected() is called when the evtc process gets 
    // disconnected from the tester for whatever reason (Eg. crashed, killed, or exited)
    virtual void evtcDisconnected(void);

    // The following function evtcConnected() is called when the evtc process gets 
    // connected to the tester (usually after a disconnect).
    virtual void evtcConnected(void);

    //The following function streamChange()  is called when an EVX_STREAM_CHANGE
    //notification is generated.	
    virtual void streamChange(void);	

    //The following function tcBooting()  is called when an EVX_TC_BOOTING
    //notification is generated. 
    virtual void tcBooting(void); 

    //The following function testerReady()  is called when an EVX_TESTER_READY
    //notification is generated.	
    virtual void testerReady(void); 

    //The following function gemRunning() is called when an EVX_GEM_RUNNING
    //notification is generated.
    virtual void gemRunning(void);

    //The following function alarmChange() is called when an EVX_ALARM_CHANGE
    //notification is generated.
    virtual void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                             EVXA_LONG time_occurred, const char *description = NULL);

    //The following fuction testerStateChange() is called when an EVX_TESTER_STATE_CHANGE
    //notification is generated.
    virtual void testerStateChange(const EVX_TESTER_STATE tester_state);

    //The following function waferChange() is called when an EVX_WAFER_CHANGE
    //notification is generated.
    virtual void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);

    //The following function lotChange() is called when an EVX_LOT_CHANGE
    //notification is generated.
    virtual void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);

    //The following function testerDisconnect() is called when .....
    //notification is generated.
    virtual void testerDisconnect();

    virtual void siteEnable(unsigned int siteNumber);
    virtual void siteDisable(unsigned int siteNumber);

    virtual void sitesReady(unsigned int numberOfSites, unsigned int* sites);

    virtual void deviceStart(unsigned int siteNumber);
    virtual void deviceEnd(const DmdDeviceResultRecord& deviceResult);

    virtual void gemControlModeChange(GemControlMode newMode);

    // selectedSitesChange() is called when an EVX_SELECTED_SITES_CHANGE
    // notification is generated.
    virtual void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList);
    virtual void selectedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleSelectedSitesList, int iModule);
    // loadedSitesChange() is called when an EVX_LOADED_SITES_CHANGE
    // notification is generated.
    virtual void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList);
    virtual void loadedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleLoadedSitesList, int iModule);

    virtual void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *text_msg);

    //The following function gemStateChange() is called when an EVX_GEM_STATE_CHANGE
    //notification is generated.
    virtual void gemStateChange(const bool linkState, const bool controlState, const bool spoolState, const char *text_msg);

    //The following function gemStateChange() is called when an EVX_GEM_TERMINAL_MESSAGE
    //notification is generated.
    virtual void gemTerminalMessage(const char *pcMessage);

    //The following function recipeDecode() is called when an EVX_RECIPE_DECODE
    //notification is generated.
    // Depricated DO NOT USE
    virtual void recipeDecode(const char *ext_text, const char *recipe_text); // Depricated DO NOT USE

    //The following function decodedRecipe() is called when an EVX_DECODED_RECIPE
    //notification is generated.
    // Depricated DO NOT USE
    virtual void decodedRecipe(const char *prog_name); // Depricated DO NOT USE

    //The following function recipeStatus() is called when an EVX_RECIPE_STATUS
    //notification is generated.
    // Depricated DO NOT USE
    virtual void recipeStatus(const char *status_text); // Depricated DO NOT USE

    //The following function datalogChange() is called when an EVX_DATALOG_CHANGE
    //notification is generated.
    // datalogType is a string "STDF"
    // identifier is the name of the file.
    // interim is the name of the file while it is open such as name.std.open.
    virtual void datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim); 

   };//class StateNotification 

#endif
