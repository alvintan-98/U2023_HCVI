
#include "include/evxio_sts.h"
#include "xclasslib/shell.hxx"

#include <info.hxx>
#include <optool.hxx>
#include "util/ltx_trans_path.h"
#include <ss_streams.hxx>
#include <streams.hxx>
#include <testhead.hxx>
#include <program.hxx>
#include "cosmlib/process/ProcessInfo.h"

typedef struct {
    char name[MAX_CLIENT_NAME+1];
    EV_IO_TYPE type;
    pid_t pid;
    unsigned int streams;
} ClientEntry;

static ClientEntry* client_table;
static int client_table_count;

// Make available to optool.cxx -- LTXun18103
char dv_client[MAX_CLIENT_NAME+1];

static const char* default_name = "DataViewerDefault";
static Widget form = NULL;


// Table of Contents
static void add_client(char* name, EV_IO_TYPE type, pid_t pid);
static Boolean add_default_dataviewer();
static ClientEntry* find_client(char *name, EV_IO_TYPE type, Boolean add);
static void update_client_table();


static void add_client(char* name, EV_IO_TYPE type, pid_t pid)
{
    ClientEntry* e = find_client(name, type, True);
    strcpy(e->name, name);
    e->pid = pid;
    e->type = type;

    testhead->clearStatus();
    unsigned int streams = testhead->getStreams(name, type);
    EVXAStatus status = testhead->getStatus();
    if (status == EVXA::OK)
        e->streams = streams;
    else
        e->streams = DFLT_STRM;
}

static Boolean add_default_dataviewer()
{
    //    int                 curr_head;

    //    testhead->clearStatus();
    //    curr_head = testhead->getHead();
    //    sprintf(dv_client, "%s:%s:%s:head_%d", default_name, 
    //                                           username, 
    //                                           pid_string,
    //                                           curr_head);
    
    // Data Viewer with default streams + stdin
    program->clearStatus();
    EVXAStatus code = program->addClient(dv_client,
                                          EV_IO_TYPE_DATAVIEWER,
                                          DFLT_FLUSH,
                                          (DFLT_DV_STRM_LIST | STDIN),
                                          0,
                                          (char*)tool_display_name());

    if (code == EVXA::EVXIO_ERR)
    {
        PrintTimeMessage("Error adding client %s: \"%s\" code=%d\n",
                         dv_client, program->getStatusBuffer(), code);
        return True;
    }

    if (code != EVXA::OK)
    {
        // Let callers handle the error. -- LTXun18103
        //
        //        errMgr->issue(ERR_ERROR,
        //                      "Adding client %s:\n\n   \"%s\"\n   Error code = %d",
        //                      dv_client, testhead->getStatusBuffer(), code);
        
        PrintTimeMessage("Error adding client %s: \"%s\" code=%d\n",
                         dv_client, testhead->getStatusBuffer(), code);
        return True;
    }

//     code = testhead->addStreams(dv_client, EV_IO_TYPE_DATAVIEWER, STDIN);
//     if (code != EVXA::OK)
//     {
//         errMgr->issue(ERR_ERROR,
//                       "Adding stream STDIN to %s:\n\n   \"%s\""
//                       "\n   Error code = %d",
//                       dv_client, testhead->getStatusBuffer(), code);
//         return False;
//     }

    PrintTimeMessage("Success adding default dataviewer %s\n", dv_client);
    return False;
}

static ClientEntry* find_client(char *name, EV_IO_TYPE type, Boolean add)
{
    for (int i = 0; i < client_table_count; ++i)
    {
        if (name)
        {
            if ((client_table[i].type == type) &&
                strcmp(client_table[i].name, name) == 0)
                return &client_table[i];
        }
        else if (!client_table[i].name)
            return &client_table[i];
    }
    if (!add)
        return NULL;

    ++client_table_count;
    client_table = (ClientEntry*) realloc(client_table,
                                          sizeof(ClientEntry) *
                                          client_table_count);
    *client_table[client_table_count-1].name = '\0';
    client_table[client_table_count-1].pid = 0;
    return &client_table[client_table_count-1];
}

void end_streams()
{
    EVXAStatus status;

    update_client_table();
    for (int i =0;i < client_table_count; ++i)
        if( client_table[i].name && client_table[i].name[0] )
        {
            PrintTimeMessage("Killing and deleting client %s\n",
                             client_table[i].name);
            program->clearStatus();
            status = program->delClient(client_table[i].name,
                                        client_table[i].type );
            if(status != EVXA::OK)
            {
                PrintTimeMessage("Unable to delete client %s, trying to kill from Optool.\n",
                                 client_table[i].name);
		
                if (client_table[i].type == EV_IO_TYPE_DATAVIEWER)
                {
                    std::vector<unsigned int> pids = LTXC::Cosmos::ProcessInfo::getProcessIds("dataviewer");
                    for (auto pid : pids)
                    {
                        std::string commandLine = LTXC::Cosmos::ProcessInfo::getCommandLine(pid);
                        if (commandLine.find(client_table[i].name) != std::string::npos)
                            EVXA::killTool(pid);
                    }
                }
            }
            client_table[i].name[0] = '\0';
        }
}

void unload_streams( void )
{
//    testhead->clearStatus();
//    int total_streams = testhead->getNumClients();
//    EVXAStatus status = testhead->getStatus();

//    if( status != EVXA::OK ) return;

//    for( int ii = ( total_streams - 1 ); ii >= 0; ii-- )
//    {
//       char clientName[MAX_CLIENT_NAME] = "";
//       EV_IO_TYPE io_type;
//       EV_IO_FLUSH io_flush;
//       unsigned int streams;
//       char socket_cmd[MAXPATHLEN];
//       testhead->clearStatus();
//       status = testhead->getClient( ii, clientName, &io_type, &io_flush,
//                                     &streams, socket_cmd );

//       if( status != EVXA::OK ) fprintf( stderr, "ERROR: in getting client\n" );
//       if( clientName && clientName[0] && ( strstr( clientName, default_name ) == 0 ))
//       {
//          ClientEntry* e = find_client( clientName, io_type, True );
//          e->name[0] = '\0';
//          e->pid = 0;

//          PrintTimeMessage( "Killing and deleting client %s\n", clientName );
//          status = program->delClient( clientName, io_type );
//          if( status != EVXA::OK )
//             fprintf( stderr, "ERROR: in deleting client <%s>\n", clientName );
//          program->clearStatus();
//       }
//    }
 if(form)
   XtUnmanageChild(form);
}


void invoke_client(char* name, EV_IO_TYPE type)
{
   PrintTimeMessage("Invoking client \"%s\"\n", name);
   add_client(name, type, 0);
}

void kill_client(char* name, EV_IO_TYPE type)
{
    ClientEntry* e = find_client(name, type, True);

    PrintTimeMessage("Killing client \"%s\"\n", name);
    *e->name = '\0';
    e->pid = 0;
    e->streams = DFLT_STRM;
}

// -h- void restore_client_streams()
// Restores the previously stored stream list for each client in the
// client_table.
void restore_client_streams()
{
    EVXAStatus status;

    update_client_table();
    for (int i = 0; i < client_table_count; ++i)
    {
        if (client_table[i].name && client_table[i].name[0])
        {
            testhead->clearStatus();
            status = testhead->setStreams(client_table[i].name,
                                          client_table[i].type,
                                          client_table[i].streams);

            if (status !=  EVXA::OK)
                errMgr->issue(ERR_ERROR,
                              "Modifying streams for client \"%s\":\n   %s",
                              client_table[i].name,
                              testhead->getStatusBuffer());
        }
    }
}

// -h- void set_stream_for_clients(unsigned int stream_mask,
//                                 EVXA::ON_OFF_TYPE mode)
// Sets the stream bits specified in stream_mask on or off for all clients in
// the client_table and saves the former streams settings so they can be
// restored later.
void set_stream_for_clients(unsigned int stream_mask, EVXA::ON_OFF_TYPE mode)
{
    unsigned int new_streams;
    EVXAStatus status;

    update_client_table();
    for (int i = 0; i < client_table_count; ++i)
    {
        if (client_table[i].name && client_table[i].name[0])
        {
            testhead->clearStatus();
            client_table[i].streams = testhead->getStreams(client_table[i].name,
                                                           client_table[i].type);
            status = testhead->getStatus();
            if(status != EVXA::OK)
            {
                errMgr->issue(ERR_ERROR,
                              "Getting streams list for client %s:"
                              "\n   %s",
                              client_table[i].name, testhead->getStatusBuffer());
                testhead->clearStatus();
                continue;
            }

            if (mode == EVXA::ON)
                new_streams = (client_table[i].streams | stream_mask);
            else
                new_streams = (client_table[i].streams & ~stream_mask);

            status = testhead->setStreams(client_table[i].name,
                                          client_table[i].type,
                                          new_streams);
            if (status !=  EVXA::OK)
                errMgr->issue(ERR_ERROR,
                              "Modifying streams for client \"%s\":\n   %s",
                              client_table[i].name,
                              testhead->getStatusBuffer());
        }
    }
}

void show_io_streams_box()
{
    if (!form)
    {
        form = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                 "SetupIOStreams");
        io_streams_box(form);
    }
    else if (raise_if_managed(form))
        return;

    XtManageChild(form);
}

// LTXun18103
// Return Values:
//    True: the default dataviewer is started (either exists or newly created);
//    False: the default dataviewer is not started or errors occur.
Boolean start_default_dataviewer(Boolean raise_if_exist)
{

    // Re-write for LTXun17353 and some other dataviewer related bugs.
    
    if (testhead)
    {
        // Compose the name of default dataviewer
        int curr_head;
        testhead->clearStatus();
        curr_head = testhead->getHead();
	char tester_name[TESTER_NAME_LEN];
	memset( tester_name, 0, sizeof( tester_name ));
	snprintf(tester_name, TESTER_NAME_LEN, "%s", getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "null");

	char host[HOST_NAME_LEN];
	memset( host, 0, sizeof( host ));
	gethostname(host , HOST_NAME_LEN);
	
        sprintf(dv_client, "%s:%s:%s:%s:head_%d", default_name, 
                tester_name,
	 	host,
                pid_string,
                curr_head);

        // Check if default dataviewer already exists
        testhead->clearStatus();
        EVXAStatus code = (EVXAStatus)testhead->checkForClient (dv_client,
                                                    EV_IO_TYPE_DATAVIEWER);

        // Error
        if ( testhead->getStatus() != EVXA::OK )
        {
            // Leave to callers to handle. -- LTXun18103
            
            //            errMgr->issue(ERR_ERROR,
            //                          "Checking client %s:\n\n   \"%s\"\n   Error code = %d",
            //                          dv_client, testhead->getStatusBuffer(), testhead->getStatus());
            PrintTimeMessage("Error checking client %s: \"%s\" Error code=%d\n",
                             dv_client, testhead->getStatusBuffer(), testhead->getStatus());
            return False; // error
        }

        // Exist
        if ( (enum STS_EVXIO)code == EVXIO_STS_CLIENT_EXIST )
        {
            if (raise_if_exist)
                testhead->writeln(STDOUT, "SpecialStringToRaiseDefaultDataviewer");
            PrintTimeMessage("Previously invoked default dataviewer %s\n", dv_client);
            return true; // already exists.
        }

        // Start default dataviewer
        Boolean retry = add_default_dataviewer();

        // Add client if successful
        if (!retry)
        {
            add_client(dv_client, EV_IO_TYPE_DATAVIEWER,
                       testhead->getClientPid(dv_client,
                                              EV_IO_TYPE_DATAVIEWER));
            return True; // newly created.
        }
        else
            return False; // error.
    }
    else
        return False; // error
}

// -h- void update_client_streams(char *name, EV_IO_TYPE type,
//                           unsigned int stream_mask)
// Update the client's stream list stored in the optool client_table.
void update_client_streams(char *name, EV_IO_TYPE type,
                           unsigned int stream_mask)
{
    ClientEntry *client = find_client(name, type, False);

    if (client != NULL)
        client->streams = stream_mask;
}

// -h- static void update_client_table()
// Update the optool client_table, removing any entries that are not in the
// evxio routing table.
static void update_client_table()
{
    int i;
    int found;
    EVXAStatus status;

    for (i = 0; i < client_table_count; i++)
    {
        if( client_table[i].name && client_table[i].name[0] )
        {
            testhead->clearStatus();
            found = testhead->checkForClient(client_table[i].name,
                                             client_table[i].type);
            status = testhead->getStatus();
            if (status != EVXA::OK)
            {
               PrintTimeMessage("Searching for client %s:\n\n   \"%s\"",
                              client_table[i].name,
                              testhead->getStatusBuffer());
                continue;
            }
            if (!found)
                // client is not in the evxio table, delete it from the
                // list of optool clients by clearing its name field...
                client_table[i].name[0] = '\0';
        }
    }
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
