//////////////////////////////////////////////////////////////////////
//             Copyright 2014, Xcerra Corporation
//
// Author: Jim Panopulos
// generate_command_notification.hxx
//
//   Header file for the class  GenerateCommandNotification. This is
//   a convenience class that provides methods to easily generate
//   various command notifications. The class takes care of all RPC
//   communication.
//
//
//////////////////////////////////////////////////////////////////////
#ifndef GENERATE_COMMAND_NOTIFICATION_HXX
#define GENERATE_COMMAND_NOTIFICATION_HXX

#include <string>

#include "include/ipc_msg.hxx"
#include "evxa/EVX_Types.hxx"

class SOCK_IPC; // forward declaration.
class GenerateCommandNotification 
{ 
private: 

    SOCK_IPC *sipc;     //socket connection to nicif
    IPC_MSG msg;        //ipc msg to send cmds and data to nicif
    int hd;             //head number, 1 or 2
    int dest;           //destination id, in this case DEV_NICIF
    BOOL allocated_sipc; //flag to tell if sipc was allocated in the second constructor
	 
	    
    GenerateCommandNotification(); 
    GenerateCommandNotification(const GenerateCommandNotification &); 
    GenerateCommandNotification & operator=(const GenerateCommandNotification &); 
    void wait_for_reply(WORD expected_reply_cmd, STS &sts);

public: 

    //constructors
    //use this constructor if the process does not have a connection to nicif
    GenerateCommandNotification(char *tester_name, int head_num, STS &sts );

    //use this constructor if the process already has a connection to nicif
    GenerateCommandNotification(SOCK_IPC *sock_ipc, int head_num, STS &sts ); 
  
    //destructor 
    ~GenerateCommandNotification();

    // This function checks if the client knows how to parse the 
    // given recipe.  It is the clients responsiblitly to answer correctly.
    // This function will get a result value back.
    // result = true means a evxa client can parse the given recipe.
    // If result = true then the CommandNotification::recipeDecode() function will be called
    // so the evxa client has the recipe to parse.
    void RecipeDecodeAvailable(const std::string &recipe_text, bool &result, STS &sts);

    // This function is used to send the recipe status to evxa clients
    // such as cgem or optool.
    void RecipeStatus(const EVX_RECIPE_PARSE_STATUS &status, STS &sts);

};
#endif
