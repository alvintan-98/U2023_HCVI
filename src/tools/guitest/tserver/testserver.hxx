#ifndef _TESTSERVER_HXX_
#define _TESTSERVER_HXX_

#include <Xm/Xm.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>
#include <Xm/Notebook.h>   // make a motif 2.1 tab book
#include <Xm/ScrolledW.h>
#include <spreadsheet.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/Text.h>
#include <Xm/Form.h>


#define CLIENT_TIME_OUT 300
#define SERVER_TIME_OUT 200
#define SERVER_PORT 12741
#define MAXDATASIZE 4098
#define MAX_CONNECTIONS 100


// tag strings:
#define CONTROL_CONTEXT_TAG "control" 
#define READ_CONTEXT_TAG "read" 
#define ID_TAG "id" 
#define CODE_TAG "code" 
#define ITEM_TAG "item"
#define INFO_TAG "info"

extern Boolean perlized;

extern Widget nbook;
extern Widget majorOM;
extern Widget majorPane;
extern Widget minor_label;
extern Widget minorWindow;
extern Widget minHSB;
extern Widget minVSB;
extern Widget minorSS;
extern Widget subjectPane;
extern Widget subject_label;
extern Widget subjectWindow;
extern Widget subjHSB;
extern Widget subjVSB;
extern Widget subjectSS;
extern Widget argPane;
extern Widget arg_label;
extern Widget argWindow;
extern Widget argHSB;
extern Widget argVSB;
extern Widget argSS;
extern Widget commandPane;
extern Widget command_label;
extern Widget perlizeButton;
extern Widget cmdWindow;
extern Widget message_text;
extern struct timeval default_timeout;
 
void finish_command_wizard();

class TestServer;

typedef struct {
   int fd;
   unsigned int pid;
   Window wid;
   char * name;
} *PCONNECTIONS, CONNECTIONS;


typedef enum {
    CH_INIT_STATE = 0,
    CH_OPEN_STATE
} CHANNEL_STATE;

enum TSERV_ERR_CODE {
    TSERV_NO_ERROR      = 0,
    TSERV_NOT_FOUND     = 600,
    TSERV_REQUEST       = 601,
    TSERV_SYNTAX        = 602,
    TSERV_ADDRESS       = 603,
    TSERV_UNKNOWN       = 999
};


typedef struct {
    TSERV_ERR_CODE error_code;
    const char * error_code_str;
    const char * error_message;
} TSERV_ERROR;

extern TSERV_ERROR error_table[];

class OptionMenu
{
private:
    Widget omb;

public:
    OptionMenu(Widget){};
    ~OptionMenu(){};

    virtual void Fill() = 0;
    virtual void Clear() = 0;
    virtual void Reset() = 0;
};

class TestServer 
{
    private:
        XtAppContext m_app;
        Display * m_display;
        CONNECTIONS *m_connections;
        
        int server_fd;
        int server_index;

        int sockfd;
        fd_set master;   // master file descriptor list
        fd_set read_fds; // temp file descriptor list for select()
        int fdmax;        // maximum file descriptor number

        CHANNEL_STATE m_state;

       // set the current state and return the previous state
        CHANNEL_STATE setState(CHANNEL_STATE state);
        
        // STATIC HELPERS

        // prints the message to standard error and flushes it
        static void progress( char * msg );
        // prints the message to standard error and flushes it before calling exit
        static void die(char*msg, int code);
         

        void do_server_event();
        int find_connection(int fd);
        int get_pid(int index);
        int get_wid(int index);
        void get_registration( char * msg, char **pid, char ** wid, char ** name, int * is);

        const char * get_name(int index);

        int make_connection(int fd, Window wid, int pid, char * name, int is_server);
        int clear_fd(int fd);
        int clear_connection(int index);
        int get_num_connections();
        PCONNECTIONS get_connections();
        int find_fd(int pid);
        void zap_connections();
        void transferIt(int from_fd, char * raw_msg);

        // MakeResponseString is the most basic return string
        // function. It creates an xml response string from the data
        // passed in. Caller is responsible for releasing string.
        static char *MakeResponseString( const char* context,
                                         const char* result,
                                         const char* result_id,
                                         const char* item_str = NULL,
                                         const char* response = NULL,
                                         const char* response_str = NULL );

        // create an xml error string where code will be error_code and the
        // info is from the tserv error table or the over_ride string if 
        // provided.
        static char *MakeErrorString( const char* context, int error_code, 
                                      const char *over_ride = NULL );

        // find the error record for the given error_code.
        static TSERV_ERROR * GetError(int error_code);

    public:
        // initializes our channel to the control state
        TestServer(XtAppContext app, Display*);

        // close down all channels and clean up
        ~TestServer();
        // whilst I would like to make timeout a default, apparently the linux
        // selection modifies the struct that you send it!
        int read_msg(int fd, char ** resp_msg, struct timeval *timeout);
        int send_msg(int fd, const char *msg);

        // whilst I would like to make timeout a default, apparently the linux
        // selection modifies the struct that you send it!
        int send_query(int fd, const char *msg, char** response, struct timeval *timeout);

        int getPidSocket(int pid);
        char *getPidList();

        // get the channel state.
        CHANNEL_STATE GetChannelState() { return m_state;}

        int IsListening() { return GetChannelState() == CH_OPEN_STATE;}
        int StartListening();

        void disconnect(int con);

        void StopListening();
        static void TimerLoopHandler( XtPointer client_data, XtIntervalId *);
};

#endif
