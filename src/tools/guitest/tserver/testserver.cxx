#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "testserver.hxx"
#include "tool_frames.hxx"


Widget nbook = NULL;
Widget majorOM = NULL;
Widget majorPane = NULL;
Widget minor_label = NULL;
Widget minorWindow = NULL;
Widget minHSB = NULL;
Widget minVSB = NULL;
Widget minorSS = NULL;
Widget subjectPane = NULL;
Widget subject_label = NULL;
Widget subjectWindow = NULL;
Widget subjHSB = NULL;
Widget subjVSB = NULL;
Widget subjectSS = NULL;
Widget argPane = NULL;
Widget arg_label = NULL;
Widget argWindow = NULL;
Widget argHSB = NULL;
Widget argVSB = NULL;
Widget argSS = NULL;
Widget commandPane = NULL;
Widget command_label = NULL;
Widget perlizeButton = NULL;
Widget cmdWindow = NULL;
Widget message_text = NULL;

int verbose = 0;


struct timeval default_timeout;


extern const char * minors_Heading[];
extern const char * args_Heading[];
extern Pixel read_only_color;
extern Pixel selected_color;

Browser * widgetBrowser = NULL;
MinorList * minorList = NULL;
ArgsList * argList = NULL;

extern void displayIn(char * msg);
extern void displayOut(char * msg);
extern void major_cb( Widget, XtPointer, XtPointer );
extern void perlized_changed_cb( Widget, XtPointer, XtPointer );
extern void edit_find_cb( Widget , XtPointer , XtPointer );

TSERV_ERROR error_table[] =
{   
    {TSERV_NO_ERROR, "0", "Success"},

    // communication errors
    {TSERV_NOT_FOUND, "600", "Not Found"},
    {TSERV_REQUEST, "601", "Illegal Request"},
    {TSERV_SYNTAX, "602", "Syntax Error"},
    {TSERV_ADDRESS, "603", "Unknown Address"},
    {TSERV_UNKNOWN, "999", "Internal Error: Unknown error"} // make this the last one ALWAYS!
};

/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *  fixed "finder growth" LTXun25416 05-12-03                           *
 ************************************************************************/
static void  resize_handler( Widget, XtPointer, XEvent *event ) 
{
    switch ( event->type )
    {
        case ConfigureNotify : 
            {
                Dimension height = 0;
                Dimension buttonHeight = 0;
                if ( commandWizardForm )
                {
                    // update the height
                    XtVaGetValues( commandWizardForm, XmNheight, &height, NULL );
                    XtVaGetValues( buttonForm, XmNheight, &buttonHeight, NULL);

                    height = ((event->xconfigure.height - buttonHeight) > 0) 
                             ? event->xconfigure.height - buttonHeight : height;
                    XtVaSetValues( commandWizardForm, XmNheight, height, NULL );                    

                    // update the width of the browser columns
                    if ( widgetBrowser )
                    {
                        //     widgetBrowser->SetColMinWidth(event->xconfigure.width);
                    }
                    if ( minorList )
                    {
                        //      minorList->SetColMinWidth(event->xconfigure.width);
                    }
                    if ( argList )
                    {
                        //        argList->SetColMinWidth(event->xconfigure.width);
                    }
                }
            }
            break;
        default:
            break;
    }
}
int TestServer::find_fd(int pid)
{
    if ( m_connections )
    {
        for ( int ii = 0; ii < MAX_CONNECTIONS; ii++ )
        {
            if ( pid == m_connections[ii].pid )
            {
                return (m_connections[ii].fd);
            }
        }
    }
    return (-1);
}

int TestServer::get_pid(int index)
{
    int conn_pid = -1;

    if ( m_connections && index < MAX_CONNECTIONS )
    {
        return(m_connections[index].pid );
    }
    return (conn_pid);
}

int TestServer::get_wid(int index)
{
    int conn_wid = 0;

    if ( m_connections && index < MAX_CONNECTIONS )
    {
        return((int)m_connections[index].wid );
    }
    return (conn_wid);
}

const char * TestServer::get_name(int index)
{
    const char * conn_name = NULL;

    if ( m_connections && index < MAX_CONNECTIONS )
    {
        return(m_connections[index].name );
    }
    return (conn_name);
}

int TestServer::find_connection(int fd)
{
    int conn_index = -1;

    if ( m_connections && fd > sockfd )
    {
        for ( int ii = 0; ii < MAX_CONNECTIONS; ii++ )
        {
            if ( fd == m_connections[ii].fd )
            {
                return (ii);
            }
        }
    }
    return (conn_index);
}
int TestServer::get_num_connections()
{
    return (MAX_CONNECTIONS);
}

PCONNECTIONS TestServer::get_connections()
{
    return (m_connections);
}


char * TestServer::getPidList()
{
    char * pidlist = NULL;
    char * buffer = NULL;
    const char * name = NULL;
    int num = get_num_connections();
    int bufSize = (num * (25 + ((strlen(ITEM_TAG) * 4)*2))) + 1;
    for ( int jj = 0; jj < num; jj++ )
    {
        name = get_name(jj);
        if ( name )
        {
            bufSize += strlen(name);
        }
        else
        {
            bufSize += strlen("unnamed");
        }
    }
    buffer = new char[bufSize];

    if ( buffer )
    {
        memset(buffer, 0, bufSize);
        int in = 0;

        for ( int ii = 0; ii < num; ii++ )
        {
            if ( ii != server_index )
            {
                int pid = get_pid(ii);
                int wid = get_wid(ii);
                if ( pid > 0 )
                {
                    in += sprintf(&buffer[in], "<%s>%d</%s><%s>%d</%s>", 
                                  ITEM_TAG, pid, ITEM_TAG,
                                  ITEM_TAG, wid, ITEM_TAG);
                    name = get_name(ii);
                    if ( name )
                    {
                        in += sprintf(&buffer[in], "<%s>%s</%s>", ITEM_TAG, name, ITEM_TAG);
                    }
                    else
                    {
                        in += sprintf(&buffer[in], "<%s>unnamed</%s>", ITEM_TAG, ITEM_TAG);
                    }
                }
            }
        }
    }

    pidlist = MakeResponseString( CONTROL_CONTEXT_TAG, CODE_TAG, 
                                  "0", buffer );
    if ( buffer )
    {
        delete [] buffer;
        buffer = NULL;
    }
    return (pidlist);
}
int TestServer::make_connection(int fd, Window wid, int pid, char * name, int is_server)
{
    int conn_index = -1;

    if ( m_connections && fd > sockfd )
    {
        for ( int ii = 0; ii < MAX_CONNECTIONS; ii++ )
        {
            if ( m_connections[ii].fd < 0 )
            {
                m_connections[ii].fd = fd;
                m_connections[ii].pid = pid;
                m_connections[ii].wid = wid;
                m_connections[ii].name = SHStrDup(name);

                if ( is_server )
                {
                    server_fd = fd;
                    server_index = ii;
                }
                if (verbose)
                {
                    fprintf(stderr, "making conection for %d PID(%d)\n",
                         m_connections[ii].fd, m_connections[ii].pid);
                }
                return (ii);
            }
        }
    }
    if (verbose)
    {
        fprintf(stderr, "Refused conection for %d PID(%d)\n", fd, pid);
    }
    return (conn_index);
}

int TestServer::clear_fd(int fd)
{
    int conn_index = find_connection(fd);
    if ( conn_index >= 0 )
    {
        if ( clear_connection(conn_index) < 0 )
        {
            return (-1);
        }
    }
    return (conn_index);
}

int TestServer::clear_connection(int index)
{
    if ( m_connections && index >= 0 && index < MAX_CONNECTIONS )
    {
        //  fprintf(stderr, "clearing connection for %d PID(%d)\n",
        //        m_connections[index].fd, m_connections[index].pid);
        if ( m_connections[index].fd == server_fd )
        {
            server_fd = -1;
            server_index = -1;
        }
        m_connections[index].fd = -1;
        m_connections[index].pid = 0;
        m_connections[index].wid = 0;
        if ( m_connections[index].name )
        {
            delete [] m_connections[index].name;
        }
        m_connections[index].name = NULL;
        return (index);
    }
    return (-1);
}

void TestServer::zap_connections()
{
    if ( m_connections )
    {
        for ( int ii = 0; ii < MAX_CONNECTIONS; ii++ )
        {
            clear_connection(ii);
        }
    }
}


void TestServer::get_registration( char * msg, char **pid, char ** wid, char ** name, int * is)
{
    char * pc = NULL;

    if (msg)
    {
        *pid = msg;
        pc  = strchr(msg, ':'); // response will hold pid
        if (pc)
        {
            *pc = '\0'; // terminate it
            pc++;
            msg = pc;
        }
        if (pc && *pc && isdigit(*pc))
        {
            *wid = pc;
            pc = strchr(msg, ':');
            if (pc)
            {
                *pc = '\0'; // terminate it
                pc++;
                msg = pc;
            }
        }
        
        if (pc && *pc) 
        {
           *name = pc;
           pc = strchr(msg, ':');
           if (pc)
           {
               *pc = '\0'; // terminate it
               pc++;
               msg = pc;
           }
        }

        if (pc && *pc)
        {
            // this is probably a server
            *is = 1;
        }
    }
}
                                   

void TestServer::do_server_event()
{
    if ( GetChannelState() != CH_OPEN_STATE )
    {
    }
    if ( XPending(m_display) == 0 )
    {

        int i = 0, j = 0;
        struct timeval timeout;
        memset(&timeout, 0, sizeof(struct timeval));

        read_fds = master; // copy it
        int ready = select(fdmax+1, &read_fds, NULL, NULL, &timeout);
        if ( ready == -1 )
        {
            perror("select");
        }
        else if (ready)
        {
            int this_time = fdmax;
            for ( i = 0; i <= this_time; i++ )
            {
                //fprintf(stderr, "this_time is ticking (%d of %d)\n", i, this_time);
                if ( FD_ISSET(i, &read_fds) )
                { // we got one!!
                    if ( i == sockfd ) // new connection
                    {
                        struct sockaddr_in remoteaddr; // client address
                        int newfd;        // newly accept()ed socket descriptor                         // handle new connections
                        int addrlen = sizeof(remoteaddr);

                        if ( (newfd = accept(sockfd, (struct sockaddr *)&remoteaddr,
                                             (socklen_t*)&addrlen)) == -1 )
                        {
                            perror("accept");
                        }
                        else
                        {
                            if (verbose)    fprintf(stderr,"selectserver: new connection from %s on "
                                           "socket %d\n", inet_ntoa(remoteaddr.sin_addr), newfd);
                            char * response = NULL;

                            // response to whoareyou is:
                            // pid:name[:server] or pid:wid:name[:server]
                           // fcntl(newfc, F_SET_FL, FNDELAY);
                            struct timeval long_timeout;
                            memset(&long_timeout, 0, sizeof(struct timeval));
                            long_timeout.tv_sec = 240;// wait 4 minutes

                            int rbytes = send_query( newfd, "WhoAreYou", &response, 
                                                     &long_timeout);
                            if ( rbytes )
                            {
                                FD_CLR(newfd,&read_fds);
                                if ( response )
                                {
                                    // initial state
                                    int is_server = 0;
                                    char * name = NULL;
                                    char * p = NULL;
                                    char * w = NULL;
                                    
                                    get_registration(response, &p, &w, &name, &is_server);
                                    
                                    pid_t pid = 0;
                                    Window wid = 0;

                                    if (p && *p)
                                    {
                                        pid = atoi(p);
                                    }

                                    if (w && *w)
                                    {
                                        wid = atoi(w);
                                    }
                                        
                                    

                                    if ( make_connection(newfd, wid, pid, name, is_server) == -1 )
                                    {
                                        if (verbose) fprintf(stderr, "connection from %d refused\n", pid);
                                        close(newfd); // bye!
                                    }
                                    else
                                    {
                                        //fprintf(stderr, "Welcome %d\n", pid);
                                        FD_SET(newfd, &master); // add to master set
                                        if ( newfd > fdmax )
                                        {    // keep track of the maximum
                                            fdmax = newfd;
                                        }
                                    }
                                    delete [] response;
                                    response = NULL;
                                }
                                else
                                {
                                    if (verbose) fprintf(stderr, "You didn't tell me who you are.\n");
                                    close(newfd);
                                }
                                break;
                            }
                            else
                            {
                                if (verbose) fprintf(stderr, "some error occurred here.\n");
                                close(newfd);
                            }
                        }
                    }
                    else
                    {
                        char * resp_msg = NULL;
                        struct timeval local_timeout;
                        local_timeout.tv_sec = default_timeout.tv_sec;
                        local_timeout.tv_usec = default_timeout.tv_usec;

                        int numbytes = read_msg(i,&resp_msg, &local_timeout);  
                        if ( numbytes == -1 )
                        {
                            if ( errno != EWOULDBLOCK )
                            {
                                continue;
                            }
                            // otherwise don't do anything
                        }
                        else
                        {
                            if ( numbytes == 0 || resp_msg == NULL )
                            {
                                // connection closed
                                disconnect(i);
                                continue;
                            }

                            transferIt(i, resp_msg);

                            delete [] resp_msg;
                            resp_msg = NULL;
                        }
                    }
                }
            }
        }
    }
    else
    {
        XFlush(m_display);
    }

    XtAppAddTimeOut(m_app,SERVER_TIME_OUT, TestServer::TimerLoopHandler,this);
}

void TestServer::transferIt(int from_fd, char * raw_msg)
{
    if ( raw_msg )
    {
        if ( from_fd != server_fd && server_fd > -1 )
        {
            // we have success!
            displayIn(raw_msg);

            send_msg(server_fd, raw_msg);
        }
        else
        {
            int error_code = TSERV_UNKNOWN;

            if ( *raw_msg == ':' )
            {
                // this is a message meant for the comm server
                // check it out and respond if possible.
                raw_msg++;
                if ( strcmp(raw_msg, "GetPidList") == 0 )
                {
                    // requestor wants to know the pids and
                    // program names of every one connected to the 
                    // comm server.
                    char * pidlist = getPidList();
                    if ( pidlist )
                    {
                        // we have success!
                        displayIn(pidlist);

                        send_msg(server_fd, pidlist);
                        delete [] pidlist;
                        return;
                    }
                    // we don't have anything to return. However,
                    // server will be waiting for a response.
                    error_code = TSERV_NOT_FOUND;
                }
                else
                {
                    // have no idea what is being requested
                    error_code = TSERV_REQUEST;
                }
            }
            else
            {
                error_code = TSERV_SYNTAX; // if we fail to find pid, then it's a 
                                           // syntax error
                char * to_pid = raw_msg;
                char * msg = strchr(raw_msg, ':');
                if ( msg )
                {
                    *msg = 0;
                    msg++;
                    if ( *to_pid )
                    {
                        int pid = atoi(to_pid);
                        int to_fd = find_fd(pid);

                        error_code = TSERV_ADDRESS; // if we fail to find to_fd,
                                                    // then we have an address error
                        if ( to_fd > 0 )
                        {
                            // we have success!
                            displayOut(msg);
                            send_msg(to_fd, msg);
                            return;
                        }
                    }
                }
            }
            char * err = MakeErrorString( READ_CONTEXT_TAG, error_code );
            send_msg(from_fd, err);
            delete [] err;
        }
    }
}

int t_recv(int fd, char * buf, int buf_size, struct timeval *timeout)
{
    int numbytes = -1;
    fd_set read_this;
    int flags = 0;

    FD_ZERO(&read_this);
    FD_SET(fd, &read_this); // add to read set

    // The select() function tests file descriptors in the range of 0 to fd-1.
    int ready = select(fd+1, &read_this, NULL, NULL, timeout);
    if (  ready > 0 )
    {
        if (FD_ISSET(fd, &read_this) )
        {
            numbytes = recv(fd, buf, buf_size, flags);
            if (verbose) fprintf(stderr, "%d = recv(%s)\n", numbytes, buf);
        }
    }
    else
    {
        numbytes = ready;
        if (verbose) fprintf(stderr, "select failed... ready = %d\n", ready);
    }
    return numbytes;
}

int TestServer::read_msg(int fd, char ** resp_msg, struct timeval *timeout)
{
    int numbytes = 0, msg_len = 0, total_bytes = 0;
    if ( !IsListening() )
    {
        return (-1);
    }
    *resp_msg = NULL;

    // first find how much is being sent
    if ( numbytes = t_recv(fd, (char*)&msg_len, sizeof(int), timeout) != sizeof(int))
   // if ( numbytes=recv(fd, &msg_len, sizeof(int), 0) != sizeof(int) )
    {
        if (verbose) fprintf(stderr, "msg_len received: %d\n", msg_len);
        //perror("recv message length: ");
        return (numbytes);
    }
    msg_len = ntohl(msg_len);
    if ( msg_len > 500000 )
    {
        if (verbose) fprintf(stderr, "msg_len is greater than 500000... fix it.\n");
        return (-1);
    }
    *resp_msg = new char[msg_len + 1];
    memset(*resp_msg, 0, msg_len + 1);
    numbytes = 0;
    while ( total_bytes < msg_len )
    {
        if ( (numbytes=t_recv(fd, &(*resp_msg)[total_bytes], msg_len-total_bytes, timeout)) == -1 )
        {
            if ( errno != EWOULDBLOCK )
            {
                perror("recv message: ");
                break;
            }
             perror("non-blocking recv message: ");
        }
        else if ( numbytes == 0 )
        {
            if (verbose) 
                 fprintf( stderr, "recv message: Got 0 bytes from recv.\n");
            break;
        }
        else
        {
            total_bytes += numbytes;
        }
    }
    if (total_bytes != msg_len)
    {
        fprintf( stderr, "TServer: Expected %d received %d\n", total_bytes, msg_len);
    }
    return (total_bytes);
}

void TestServer::TimerLoopHandler( XtPointer client_data, XtIntervalId *)
{
    TestServer *server = (TestServer*)client_data;
    if ( server )
    {
        server->do_server_event();
    }
}

int TestServer::StartListening()
{
    memset(&default_timeout, 0, sizeof(struct timeval));
    default_timeout.tv_sec = 45;

    if ( sockfd == -1 )
    {
        struct sockaddr_in my_addr;
        int yes=1;        // for setsockopt() SO_REUSEADDR, below

        FD_ZERO(&master);    // clear the master and temp sets
        FD_ZERO(&read_fds);

        // get the listener
        if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1 )
        { // do some error checking!
            perror("socket");
            return (False);
        }
        //fcntl(sockfd, F_SETFL, O_NONBLOCK);

        // lose the pesky "address already in use" error message
        if ( setsockopt( sockfd, SOL_SOCKET, SO_REUSEADDR, &yes,
                         sizeof(int)) == -1 )
        {
            perror("setsockopt");
            close(sockfd);
            sockfd = -1;
            return (False);
        }
        memset(&(my_addr.sin_zero), 0, sizeof(struct sockaddr)); // zero the rest of the struct
        my_addr.sin_family = AF_INET;         // host byte order
        my_addr.sin_port = htons(SERVER_PORT);     // short, network byte order
        my_addr.sin_addr.s_addr = htons(INADDR_ANY); // use my machine's address
  
	errno = 0;
        // don't forget your error checking for bind():
        if ( bind(sockfd, (struct sockaddr *)&my_addr, sizeof(struct sockaddr)) == -1 )
        {
            perror("bind");
            close(sockfd);
            sockfd = -1;
            return (False);
        }

        fdmax = 0;

        if ( listen(sockfd, 10) == -1 )
        {
            perror("listen");
            close(sockfd);
            sockfd = -1;
            return (False);
        }
        // add the listener to the master set
        FD_SET(sockfd, &master);

        // keep track of the biggest file descriptor
        fdmax = sockfd; // so far, it's this one
        setState(CH_OPEN_STATE);
    }

    return (True);
}
TestServer::~TestServer()
{
    if ( m_connections )
    {

        StopListening();

        delete [] m_connections;
        m_connections = NULL;
    }
}

TestServer::TestServer( XtAppContext app, Display* display )
:   m_app(app),
m_state(CH_INIT_STATE),
m_display(display),
sockfd(-1),
fdmax(-1),
server_fd(-1),
server_index(-1)
{
    m_connections = new CONNECTIONS[MAX_CONNECTIONS];
    memset(m_connections, 0, sizeof(CONNECTIONS)*MAX_CONNECTIONS);

    zap_connections();

    if ( !StartListening() )
    {
        return;
    }
    XtAppAddTimeOut(app, 300, TestServer::TimerLoopHandler, (XtPointer)this );
}


void TestServer::StopListening()
{
    setState(CH_INIT_STATE);
    if ( m_connections )
    {
        for ( int ii = 0; ii < MAX_CONNECTIONS; ii++ )
        {
            if ( m_connections[ii].fd != -1 )
            {
                //fprintf(stderr,"closing %d\n", m_connections[ii].fd);
                close(m_connections[ii].fd);
                FD_CLR(m_connections[ii].fd, &master);
            }
        }
        zap_connections();
    }
    //fprintf(stderr,"now closing %d\n",sockfd);
    close(sockfd);
    sockfd = -1;
    FD_ZERO(&master);    // clear the master and temp sets
    FD_ZERO(&read_fds);
    fdmax = 0;        // maximum file descriptor number
}

int TestServer::getPidSocket(int pid)
{
    return (find_fd(pid));
}


void TestServer::disconnect(int con)
{
    if ( m_connections )
    {
       if (verbose)
       {
           fprintf(stderr, "*********selectclient: socket %d hung up*********\n", con);
       }

        close(con);
        clear_fd(con);
        FD_CLR(con, &master);
    }
}

int TestServer::send_query(int fd, const char *msg, char** response, struct timeval *timeout)
{
    if ( !IsListening() )
    {
        if (verbose)
        {
            fprintf(stderr, "send_query: stopped listening\n");
        }
        return (-1);
    }
    // let's check that the socket is still valid
    if (*msg && strncmp("WhoAreYou", msg, strlen("WhoAreYou")) != 0 && find_connection(fd) == -1)
    {
        if (verbose)
        {
            fprintf(stderr, "send_query: socket(%d) is not valid\n", fd);
        }
        return -1;
    }
    int numbytes = 0;
    if ( send_msg(fd, msg) > 0 )
    {
        numbytes = read_msg(fd, response, timeout);
    }
    return (numbytes);
}

int TestServer::send_msg(int fd, const char*msg)
{
    if ( !IsListening() )
    {
        if (verbose)
        {
            fprintf(stderr, "send_msg: stopped listening\n");
        }
        return (-1);
    }

    int len = 0; 
    int bytes_sent = 0;

    if ( msg && *msg )
    {
        len = strlen(msg);
        int nlen = htonl(len);
        int bsent = send(fd, &nlen, sizeof(int), 0);

        do
        {
            int current = 0;
            if (verbose)
            {
                fprintf(stderr, "Sending %d bytes of %s\n",len-bytes_sent, &msg[bytes_sent]);
            }
            current = send(fd, &msg[bytes_sent], len-bytes_sent, 0);
            if ( current < 0 )
            {
                perror("TServer send error: ");
                fprintf(stderr, "%d = Sent %d bytes of %d\n",current,bytes_sent,len);
                break;
            }
            bytes_sent += current;
        } while ( bytes_sent < len );
    }
    return (bytes_sent);
}

CHANNEL_STATE TestServer::setState(CHANNEL_STATE state)
{
    CHANNEL_STATE tmp = m_state;  
    m_state = state; 
    return (tmp);
}

char *TestServer::MakeResponseString( const char* context,
                                      const char* result,
                                      const char* result_id,
                                      const char* item_str,
                                      const char* response,
                                      const char* response_str )
{
    char * return_string = NULL;
    int    length = 0;

    if ( context )
    {
        length += strlen(context) * 2;
        length += 5;
        if ( result )
        {
            length += strlen(result) * 2;
            length += 5;

            if ( result_id )
            {
                length += strlen(result_id);
            }
        }

        if ( response )
        {
            length += strlen(response) * 2;
            length += 5;

            if ( response_str )
            {
                length += strlen(response_str);
            }
        }
        if ( item_str )
        {
            length += strlen(item_str); // item_str comes with its own tags embedded
        }
    }

    if ( length )
    {
        return_string = new char[length+10];
        memset(return_string, 0, length+10);

        int position = 0;
        if ( context )  // <context>
        {
            position += sprintf(&return_string[position], 
                                "<%s>", context);
            if ( result ) // <result>
            {
                position += sprintf(&return_string[position], 
                                    "<%s>", result);

                if ( result_id )    // result_id
                {
                    position += sprintf(&return_string[position], 
                                        "%s", result_id);
                }
                // </result>
                position += sprintf(&return_string[position], 
                                    "</%s>", result);
            }
            if ( response ) // <response>
            {
                position += sprintf(&return_string[position], 
                                    "<%s>", response);
                if ( response_str ) // response_str
                {
                    position += sprintf(&return_string[position], 
                                        "%s", response_str);
                }
                position += sprintf(&return_string[position], 
                                    "</%s>", response);
            }
            if ( item_str )
            {
                // item_str has its own tags embedded
                position += sprintf(&return_string[position],
                                    "%s", item_str);
            }
            position += sprintf(&return_string[position], 
                                "</%s>", context);
        }
    }
    if (verbose)
    {
        fprintf(stderr, "MakeResponseString %s\n", return_string);
    }
    return (return_string);
}

TSERV_ERROR * TestServer::GetError(int error_code)
{
    int last_error = sizeof(error_table)/sizeof(TSERV_ERROR);
    for ( int ii = 0; ii < last_error; ii++ )
    {
        if ( error_table[ii].error_code == error_code )
        {
            return (&error_table[ii]);
        }
    }
    return (&error_table[last_error-1]);
}

char *TestServer::MakeErrorString( const char* context, int error_code, const char *over_ride )
{
    TSERV_ERROR *gerr = GetError(error_code);

    if ( gerr )
    {
        return (MakeResponseString( context, CODE_TAG, gerr->error_code_str,
                                    NULL, INFO_TAG, over_ride?over_ride:gerr->error_message ));
    }
    char buff[32];
    sprintf(buff, "%d", error_code);
    return (MakeResponseString( context, CODE_TAG, buff, NULL, INFO_TAG, 
                                over_ride?over_ride:"Error: Undefined error" ));

}


void init_app(TestServer *server_channel)
{
    Cardinal ac = 0;
    Arg      args[256];

    if ( nbook == NULL )
        finish_command_wizard();

    read_only_color = name_to_pixel("#B6AEA6");
    selected_color = name_to_pixel("yellow");

    //XtSetSensitive(perlizeButton, False);
    XtVaSetValues( perlizeButton, XmNset, perlized, NULL);

    // arg list depends upon the selected widget and minor
    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, argHSB ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, argVSB ); ac++;
    argList = new ArgsList ( args, ac, argSS, server_channel, args_Heading);

    // minor list depends only upon the selected process and major
    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, minHSB ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, minVSB ); ac++;
    minorList = new MinorList ( args, ac, minorSS, server_channel, minors_Heading, argList);

    // widget list depends only upon the selected process
    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, subjHSB ); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, subjVSB ); ac++;
    widgetBrowser = new Browser ( args, ac, subjectSS, server_channel, argList);

    argList->SetSubjectContainer(widgetBrowser);
    argList->SetCommandContainer(minorList);

    XtAddEventHandler ( dialogBox, StructureNotifyMask, False, 
                        (XtEventHandler)resize_handler, (XtPointer)NULL );  
}



void  finish_command_wizard()
{
    nbook = XtVaCreateManagedWidget("Notebook1", 
                                    xmNotebookWidgetClass, commandWizardForm,
                                    XmNtopAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNbottomAttachment, XmATTACH_FORM,
                                    XmNorientation, XmVERTICAL,
                                    XmNbindingType, XmNONE, // the goofy-spiral remover!
                                    NULL);

    // Make the XmPAGE before the XmMAJOR_TAB part of the XmNotebook
    // otherwise it behaves oddly. 2/14/05 VG
    majorPane = XtVaCreateManagedWidget("majors",
                                        xmFormWidgetClass, nbook,
                                        XmNnotebookChildType, XmPAGE, 
                                        NULL);

    XmString tab_button_string = XmStringCreateSimple ( (char *)"Minor Command" );
    minor_label = XtVaCreateManagedWidget( "tabLabel",
                                           xmPushButtonWidgetClass, nbook, 
                                           XmNlabelString, tab_button_string,
                                           XmNnotebookChildType, XmMAJOR_TAB,
                                           NULL);  
    XmStringFree(tab_button_string);

    Widget major_status = XtVaCreateManagedWidget("majorstatus",
                                                  xmFormWidgetClass, nbook,
                                                  XmNnotebookChildType, XmSTATUS_AREA, 
                                                  NULL);

    argPane = XtVaCreateManagedWidget("arguments",
                                      xmFormWidgetClass, nbook,
                                      XmNnotebookChildType, XmPAGE, 
                                      NULL);

    tab_button_string = XmStringCreateSimple ( (char *)"Arguments" );
    arg_label = XtVaCreateManagedWidget( "tabLabel",
                                         xmPushButtonWidgetClass, nbook, 
                                         XmNlabelString, tab_button_string,
                                         XmNnotebookChildType, XmMAJOR_TAB,
                                         NULL);  
    XmStringFree(tab_button_string);

    subjectPane = XtVaCreateManagedWidget("subjects",
                                          xmFormWidgetClass, nbook,
                                          XmNnotebookChildType, XmPAGE, 
                                          NULL);

    tab_button_string = XmStringCreateSimple ( (char *)"Widget Browser" );
    subject_label = XtVaCreateManagedWidget( "tabLabel",
                                             xmPushButtonWidgetClass, nbook, 
                                             XmNlabelString, tab_button_string,
                                             XmNnotebookChildType, XmMAJOR_TAB,
                                             NULL);  

    Widget subject_status = XtVaCreateManagedWidget("subjectstatus",
                                                    xmFormWidgetClass, nbook,
                                                    XmNnotebookChildType, XmSTATUS_AREA, 
                                                    NULL);
    XmStringFree(tab_button_string);

    commandPane = XtVaCreateManagedWidget("command",
                                          xmFormWidgetClass, nbook,
                                          XmNnotebookChildType, XmPAGE, 
                                          NULL);

    tab_button_string = XmStringCreateSimple ( (char *)"Format Commands" );
    command_label = XtVaCreateManagedWidget( "tabLabel",
                                             xmPushButtonWidgetClass, nbook, 
                                             XmNlabelString, tab_button_string,
                                             XmNnotebookChildType, XmMAJOR_TAB,
                                             NULL);  

    Widget command_status = XtVaCreateManagedWidget("cmdstatus",
                                                    xmFormWidgetClass, nbook,
                                                    XmNnotebookChildType, XmSTATUS_AREA, 
                                                    NULL);
    XmStringFree(tab_button_string);

    minorWindow = XtVaCreateManagedWidget("Window",
                                          xmScrolledWindowWidgetClass,
                                          majorPane,
                                          XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                          XmNscrollBarDisplayPolicy, XmSTATIC,
                                          XmNvisualPolicy,  XmVARIABLE,
                                          XmNtopAttachment, XmATTACH_FORM,
                                          XmNleftAttachment, XmATTACH_FORM,
                                          XmNrightAttachment, XmATTACH_FORM,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          XmNshadowThickness, 2,
                                          NULL);

    minVSB = XtVaCreateManagedWidget("vScrollbar",
                                     xmScrollBarWidgetClass, minorWindow,
                                     XmNorientation, XmVERTICAL,
                                     NULL);

    minHSB = XtVaCreateManagedWidget("hScrollbar",
                                     xmScrollBarWidgetClass, minorWindow,
                                     XmNorientation, XmHORIZONTAL,
                                     NULL);

    minorSS = XtVaCreateManagedWidget("ss", 
                                      spreadsheetWidgetClass, minorWindow,
                                      NULL);

    XtVaSetValues ( minorWindow, XmNworkWindow, minorSS,
                    XmNverticalScrollBar, minVSB, XmNhorizontalScrollBar, minHSB, NULL ); 


    subjectWindow = XtVaCreateManagedWidget("Window",
                                            xmScrolledWindowWidgetClass,
                                            subjectPane,
                                            XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                            XmNscrollBarDisplayPolicy, XmSTATIC,
                                            XmNvisualPolicy,  XmVARIABLE,
                                            XmNtopAttachment, XmATTACH_FORM,
                                            XmNleftAttachment, XmATTACH_FORM,
                                            XmNrightAttachment, XmATTACH_FORM,
                                            XmNbottomAttachment, XmATTACH_FORM,
                                            XmNshadowThickness, 2,
                                            NULL);

    subjVSB = XtVaCreateManagedWidget("vScrollbar",
                                      xmScrollBarWidgetClass, subjectWindow,
                                      XmNorientation, XmVERTICAL,
                                      NULL);

    subjHSB = XtVaCreateManagedWidget("hScrollbar",
                                      xmScrollBarWidgetClass, subjectWindow,
                                      XmNorientation, XmHORIZONTAL,
                                      NULL);
    subjectSS = XtVaCreateManagedWidget("ss", 
                                        spreadsheetWidgetClass, subjectWindow,
                                        NULL);

    XtVaSetValues ( subjectWindow, XmNworkWindow, subjectSS,
                    XmNverticalScrollBar, subjVSB, XmNhorizontalScrollBar, subjHSB, NULL ); 



    argWindow = XtVaCreateManagedWidget("Window",
                                        xmScrolledWindowWidgetClass,
                                        argPane,
                                        XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                        XmNscrollBarDisplayPolicy, XmSTATIC,
                                        XmNvisualPolicy,  XmVARIABLE,
                                        XmNtopAttachment, XmATTACH_FORM,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        XmNbottomAttachment, XmATTACH_FORM,
                                        XmNshadowThickness, 2,
                                        NULL);

    argVSB = XtVaCreateManagedWidget("vScrollbar",
                                     xmScrollBarWidgetClass, argWindow,
                                     XmNorientation, XmVERTICAL,
                                     NULL);

    argHSB = XtVaCreateManagedWidget("hScrollbar",
                                     xmScrollBarWidgetClass, argWindow,
                                     XmNorientation, XmHORIZONTAL,
                                     NULL);
    argSS = XtVaCreateManagedWidget("ss", 
                                    spreadsheetWidgetClass, argWindow,
                                    NULL);

    XtVaSetValues ( argWindow, XmNworkWindow, argSS,
                    XmNverticalScrollBar, argVSB, XmNhorizontalScrollBar, argHSB, NULL ); 

    cmdWindow = XtVaCreateManagedWidget("Window",
                                        xmScrolledWindowWidgetClass,
                                        commandPane,
                                        XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                        XmNscrollBarDisplayPolicy, XmSTATIC,
                                        XmNvisualPolicy,  XmVARIABLE,
                                        XmNtopAttachment, XmATTACH_FORM,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        XmNbottomAttachment, XmATTACH_FORM,
                                        XmNshadowThickness, 2,
                                        NULL);

    message_text  = XtVaCreateManagedWidget("ss", 
                                            xmTextWidgetClass, cmdWindow,
                                            XmNeditMode, XmMULTI_LINE_EDIT,
                                            XmNwordWrap, True,
                                            XmNautoShowCursorPosition, False,
                                            XmNeditable, True,
                                            NULL);



    Widget mpopup = XmCreatePulldownMenu ( major_status, (String)"statusPopup", NULL, 0);
    Widget buttonx1 = XtVaCreateManagedWidget ( "Resource", xmPushButtonWidgetClass, mpopup, NULL );
    Widget buttonx2 = XtVaCreateManagedWidget ( "Utility", xmPushButtonWidgetClass, mpopup, NULL );
    Widget buttonx3 = XtVaCreateManagedWidget ( "Spreadsheet", xmPushButtonWidgetClass, mpopup, NULL );
    Widget buttonx4 = XtVaCreateManagedWidget ( "Tool", xmPushButtonWidgetClass, mpopup, NULL );

    XtAddCallback( buttonx1, XmNactivateCallback, major_cb, (XtPointer)0);
    XtAddCallback( buttonx2, XmNactivateCallback, major_cb, (XtPointer)0);
    XtAddCallback( buttonx3, XmNactivateCallback, major_cb, (XtPointer)0);
    XtAddCallback( buttonx4, XmNactivateCallback, major_cb, (XtPointer)0);

    int nargs = 0;
    Arg wargs[11];

    tab_button_string = XmStringCreateSimple ( (char *)"Command Class" );

    nargs = 0;
    XtSetArg ( wargs[nargs], XmNsubMenuId, mpopup ); nargs++;
    XtSetArg ( wargs[nargs], XmNadjustLast, False ); nargs++;
    XtSetArg ( wargs[nargs], XmNlabelString, tab_button_string );  nargs++;
    XtSetArg ( wargs[nargs], XmNtopAttachment, XmATTACH_FORM );  nargs++;
    XtSetArg ( wargs[nargs], XmNrightAttachment, XmATTACH_FORM );  nargs++;
    XtSetArg ( wargs[nargs], XmNrightOffset, 26 );  nargs++;
    XtSetArg ( wargs[nargs], XmNleftAttachment, XmATTACH_NONE );  nargs++;
    XtSetArg ( wargs[nargs], XmNbottomAttachment, XmATTACH_FORM );  nargs++;

    majorOM = XmCreateOptionMenu( major_status, (String)"majorOM", wargs, nargs );
    nargs++;
    XtManageChild ( majorOM );

    XmStringFree(tab_button_string);

    nargs = 0;
    tab_button_string = XmStringCreateSimple ( (char *)"Show in Perl" ); nargs++;
    XtSetArg( wargs[nargs], XmNlabelString, tab_button_string );  nargs++; 
    //  XtSetArg( wargs[nargs], XmNalignment, XmALIGNMENT_BEGINNING);  nargs++;
    XtSetArg( wargs[nargs], XmNset, False);  nargs++;
    XtSetArg( wargs[nargs], XmNindicatorSize, 16);   nargs++;
    XtSetArg( wargs[nargs], XmNvisibleWhenOff, True);   nargs++;
    XtSetArg ( wargs[nargs], XmNtopAttachment, XmATTACH_FORM );  nargs++;
    XtSetArg ( wargs[nargs], XmNrightAttachment, XmATTACH_FORM );  nargs++;
    XtSetArg ( wargs[nargs], XmNrightOffset, 26 );  nargs++;
    XtSetArg ( wargs[nargs], XmNleftAttachment, XmATTACH_NONE );  nargs++;
    XtSetArg ( wargs[nargs], XmNbottomAttachment, XmATTACH_FORM );  nargs++;
    perlizeButton = XmCreateToggleButton(command_status,
                                         (String)"perlizeButton",
                                         wargs, nargs );
    XtManageChild(perlizeButton);
    XtAddCallback(perlizeButton, XmNvalueChangedCallback, perlized_changed_cb, (XtPointer)0);

    XmStringFree(tab_button_string);


    tab_button_string = XmStringCreateSimple ( (char *)"Find..." );

    Widget buttonx5 = XtVaCreateManagedWidget ( "subjectfind", xmPushButtonWidgetClass, subject_status,
                                                XmNtopAttachment, XmATTACH_FORM,
                                                XmNrightAttachment, XmATTACH_FORM,
                                                XmNleftAttachment, XmATTACH_NONE,
                                                XmNbottomAttachment, XmATTACH_FORM,
                                                XmNrightOffset, 26,
                                                XmNlabelString, tab_button_string,
                                                NULL );
    XmStringFree(tab_button_string);


    XtAddCallback( buttonx5, XmNactivateCallback, edit_find_cb, (XtPointer)0);



}


