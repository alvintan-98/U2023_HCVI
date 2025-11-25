////////////////////////////////////////////////////////////////////////////////////
//             Copyright 2014, Xcerra Corporation
//
// Author: Jim Panopulos
// CommandNotification.hxx
//
//	Header file for CommandNotification class. This is part of the Envision++
//	Access Library. This class is used to register for command notifications.
//	This class must be sub-classed and the virtual methods corresponding to
//	the state notifications must be redefined. When a command notification
//	is generated, the corresponding virtual methods get called.
//
//
///////////////////////////////////////////////////////////////////////////////////
#ifndef COMMAND_NOTIFICATION_HXX
#define COMMAND_NOTIFICATION_HXX

#include "EVXA.hxx"
#include "EVX_Types.hxx"


class CommandNotificationImpl; // forward declaration
class TestheadConnection; // forward declaration.

//class CommandNotification
class CommandNotification 
{ 
private:

    CommandNotificationImpl *command_data;	
  
    CommandNotification(); 
    CommandNotification(const CommandNotification &); 
    CommandNotification & operator=(const CommandNotification &); 

public: 

    //constructor
    CommandNotification(const TestheadConnection &testheadcxn);
  
    //destructor 
    virtual ~CommandNotification(); 

    //Returns the socket id connection to the CommandNotification Server
    int getSocketId(void) const;

    //Returns an fd_set with all of the CommandNotification sockets set.
    fd_set *getAllSocketIds(void) const;

    //Returns the TestheadConnection that was passed in the constructor
    TestheadConnection *getTestheadConnection() const;
  
    //These functions register for Notifications
    EVXAStatus registerNotification (const int array_size, const EVX_NOTIFY_COMMANDS evx_cmds[]); 
    EVXAStatus registerNotification (const EVX_NOTIFY_COMMANDS evx_cmd); 
  

    //These functions unregister for Notifications 
    EVXAStatus unregisterNotification(const int array_size, const EVX_NOTIFY_COMMANDS evx_cmds[]); 
    EVXAStatus unregisterNotification(const EVX_NOTIFY_COMMANDS evx_cmd); 
  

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

    // The following function is provided as a convenience to allow the Recipe Status
    // to be displayed in debug messages, etc.
    const char *getRecipeParseStatusName(EVX_RECIPE_PARSE_STATUS state);

    // This CommandNotification is called by teh loader to determine if a 
    // client is available to decode the given recipe.
    // If the client can decode the recipe then this function should
    // set result to true.  Else the function should set result to false.
    // recipe_text : The actual recipe.  It is the contents of the recipe.
    // result : value set in this function. 
    // Set result to true if client can decode the given recipe.
    // Set result to false if client cannot decode the given recipe.
    virtual void RecipeDecodeAvailable(const char *recipe_text, bool &result);

    // This commmandNotification is called by the hub if a client
    // responded back to RecipeDecodeAvailable result as true.
    // This function passes teh recipe_text to the client for the client to parse.
    // recipe_text : The actual recipe.  It is the contents of the recipe.
    virtual void RecipeDecode(const char *recipe_text);

    // This CommandNotifcation will come from the process that decoded the recipe.
    // It is used to tell cgem the state of recipe decoding.
    // status_text : See include/evxa/EVX_Types.hxx for values of EVX_RECIPE_PARSE_STATUS. .. 
    virtual void RecipeStatus(const EVX_RECIPE_PARSE_STATUS recipe_status);


}; // class CommandNotification
#endif
