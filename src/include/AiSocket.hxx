#ifndef AISOCKET_HXX
#define AISOCKET_HXX

/*******************************************************************************

     SourceFile Location: vendor/EnterpriseDX/Server/AiSocket.cxx

******************************************************************************/

#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/un.h>

#define UNIXSTR_PATH "/tmp/DiagSocket"

enum AiCommand
{
    Load,             // Load a Knowledge, only valid for a kb client to send.
    RunCase,          // Used to cause a case to be run, only valid for a kb client to send.
    Table,            // This means a diag table is being passes.
    AddTest,          // This is an add test message.
    AddAdjList,       // This is an add test message.
    DxStatus,         // Causes the peer to respond with Ready or NotReady Used
    EchoText,         // This echos a text messge
    StartDxServer,    // This starts the Dx Server
    ShutdownDxServer, // This shutsdown the Dx Server
    NoMessage,        // This is a place holder
    EnvRun            // Cause enVision to Run.
};

enum AiStates
{
    Ready,            // Process is ready and doing nothing.
    Waiting,          // Process is waiting for its peer to changes state
    Running,          // Process is running as this master
    AiError           // An error condition has occured
};

struct AiCrossRef
{
    AiCommand Command;
    const char *String;
};

    
enum ConnectionType
{
    Client,
    Server
};

class AiSocket
{
  private:
    struct sockaddr_un serv_addr;
    int sockfd, ComSocket;
    socklen_t clilen;
    struct sockaddr_un cli_addr;
    void KillOldSocket();
    static AiStates State;
    static AiCommand CurrentCommand;
    static int DataBlockSize;
    static int ObjectCount;
    int DebugEnable;
  public:
    AiSocket( ConnectionType Type = Client );
    ~AiSocket();
    int Send(  AiStates State , 
	       AiCommand Command , 
	       int DataSize = 0 , 
	       char *ptr = NULL );
    AiCommand GetCommand() { return CurrentCommand; };
    char *Recieve(); // Recieve blocks until a message is ready
    void EnableDebug(int val = 1) { DebugEnable = val; };
    void DebugDump();
};


extern char *Package( const char *string , int *Size );


#endif
