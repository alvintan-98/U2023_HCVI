////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      aio_iostream.cxx
// Created:     Sep 11, 1998
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/11/98  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#ifdef LEGACY_ASCII

#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

// #include <aio.hxx>
// #include "include/object_load.hxx"
#include <aio.tab.h>


#include <filestuff.h>


#include <mtplib/mtp_client.hxx>
#include <mtplib/evxio_client.hxx>
#include <evxa/ProgramControl.hxx>
#include <include/ltxprint.hxx>
#include "program_data/TestProgram.h"
#include "converters/convertAsciiIO.h"
#include <vector>
#include <sstream>

using namespace std;

extern const char* IO_TYPE_NAME[];
extern const char* IO_FLUSH_NAME[];
extern EV_IO_TYPE  get_iostream_type(const char* the_string);
extern EV_IO_FLUSH get_iostream_flush(const char* the_string);

//------------------------------------------------------------------------------
const char* EVA_IOStream_List::get_full_filename(void) const
{
    SharedMemory::lock shmLock;
    const char*        filename = ResolveObjectFile(get_file(), get_path(), TRUE,
                                             GetAIODefaultPath());
    return (filename ? filename : "");
} // EVA_IOStream_List::get_full_filename */

//------------------------------------------------------------------------------
static const char* tool_display_name(void)
{
    static char* displayName = 0;
    if ((displayName == NULL) || (displayName[0] == '\0'))
        displayName = XDisplayName(NULL);
    return displayName;
}

//------------------------------------------------------------------------------
static int find_evxio_client(ostream&      os,
                             EVXIO_CLIENT& the_evxio,
                             const char*   client_name)
{
    if ((client_name == NULL) || (client_name[0] == '\0'))
        return -1;

    STS sts;
    int total_clients = the_evxio.evxioGetNumClients(sts);
    if (!sts.ok())
    {
        os << "      Unable to get the total number of EVXIO's clients because "
           << EV_NS(sts.msg()) << endl;
        return -1;
    }

    for (int ii = 0; ii < total_clients; ii++)
    {
        sts.clear();
        EVXIO_CLIENT_MSG msg;
        the_evxio.evxioGetClient(ii, &msg, sts);
        if ((msg.name && msg.name[0] && (strstr(msg.name, client_name))))
            return ii;
    }

    return -1;
} // find_default_dataviewer */

//------------------------------------------------------------------------------
static int is_printer_found(const char* the_name)
{
    if ((the_name == NULL) || (the_name[0] == '\0'))
        return -1;

    // if it's a DefaultPrinter, printer is found
    if (strcmp(the_name, "DefaultPrinter") == 0)
        return 0;

    static char** printers = NULL;
    static int    num_prns = 0;
    if (printers == NULL)
        num_prns = ltxprint_printers(&printers);
    for (int ii = 0; ii < num_prns; ii++)
        if (printers[ii] && printers[ii][0] && (strcmp(printers[ii], the_name) == 0))
            return ii;
    return -1;
} // is_printer_found */

//------------------------------------------------------------------------------
int datalog_related_index(const long unsigned int the_stream,
                          VIntArray&              the_array)
{
    if ((the_stream & UDLOGS) == 0)
        return 0;
    if (the_stream & DLUSER0)
        the_array[0] = 1;
    if (the_stream & DLUSER1)
        the_array[1] = 1;
    if (the_stream & DLUSER2)
        the_array[2] = 1;
    if (the_stream & DLUSER3)
        the_array[3] = 1;
    if (the_stream & DLUSER4)
        the_array[4] = 1;
    if (the_stream & DLUSER5)
        the_array[5] = 1;
    if (the_stream & DLUSER6)
        the_array[6] = 1;
    if (the_stream & DLUSER7)
        the_array[7] = 1;
    if (the_stream & DLUSER8)
        the_array[8] = 1;
    if (the_stream & DLUSER9)
        the_array[9] = 1;

    return (the_array.LargestDefined() + 1);
} // datalog_related_index */

//----------------------------------------------------------------------------------

static pid_t spawning_iostream(EV_IO_TYPE   the_io_type,
                               const char*  the_client,
                               const char*  the_toolname,
                               std::string& err)
{
    pid_t pid = 0;

    if ((the_io_type == EV_IO_TYPE_SOCKET) && ((the_toolname == 0) || (the_toolname[0] == 0)))
    {
        err = "No socket base application given for the evxio";
        return 0;
    }

    char  argument[4096] = ""; // full argument line
    char* argv[10]       = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int   argc           = 0;

    if (the_io_type == EV_IO_TYPE_SOCKET)
    {
        argv[argc] = new char[strlen(the_toolname) + 1];
        strcpy(argv[argc], the_toolname);
        argc++;
    }
    else
    {
        const char* toolname = "dataviewer";
        argv[argc]           = new char[strlen(toolname) + 1];
        strcpy(argv[argc], toolname);
        argc++;
    }

    if (the_client && the_client[0])
    {
        const char* name = "-name";
        argv[argc]       = new char[strlen(name) + 1];
        strcpy(argv[argc], name);
        argc++;

        argv[argc] = new char[strlen(the_client) + 1];
        strcpy(argv[argc], the_client);
        argc++;
    }

    const char* tester_name = tr_sp->tester_name;

    if (tester_name && tester_name[0])
    {
        const char* sim_tester = "-tester";
        argv[argc]             = new char[strlen(sim_tester) + 1];
        strcpy(argv[argc], sim_tester);
        argc++;

        argv[argc] = new char[strlen(tester_name) + 1];
        strcpy(argv[argc], tester_name);
        argc++;
    }

    if (strncmp(argv[0], "dataviewer", 10) == 0)
    {
        int head_num = 1;

        char head_str[3];
        sprintf(head_str, "%d", head_num);

        const char* sim_head = "-head";
        argv[argc]           = new char[strlen(sim_head) + 1];
        strcpy(argv[argc], sim_head);
        argc++;

        argv[argc] = new char[strlen(head_str) + 1];
        strcpy(argv[argc], head_str);
        argc++;
    }

    argv[argc] = 0;

    if (the_io_type == EV_IO_TYPE_DATAVIEWER && (strstr(the_client, "DataViewerDefault") == the_client))
    {
        EVXAStatus status = EVXA::startTool(argv, &pid);

        if (status != EVXA::OK)
            err = EVXA::getStatusBuffer();
    }
    else
    {
        strcpy(argument, argv[0]);

        for (int i = 1; i < argc; i++)
        {
            strcat(argument, " ");
            strcat(argument, argv[i]);
        }

        ObjectProcess::FptrEalSpawnTool EAL_spawn_tool_ptr = ObjectProcess::get_EAL_spawn_tool_ptr();
        if (EAL_spawn_tool_ptr)
            pid = EAL_spawn_tool_ptr(EVX_dataviewer, 1, argument, NULL, NULL);
        else
            err = "ObjectProces::EAL_spawn_tool_ptr function pointer is not initialized.";
    }

    for (int ii = 0; ii < argc; ii++)
        delete[] argv[ii];

    return pid;
}


//------------------------------------------------------------------------------
static void load_IOStream_helper(ostream&                 os,
                                 const EVA_IOStream_List* the_io,
                                 EVXIO_CLIENT&            the_evxio)
{
    if (the_io == 0)
        return;

    STS              sts;
    EVXIO_CLIENT_MSG msg;
    if (the_io->is_name_empty()) // find the default one
    {
        int pos = find_evxio_client(os, the_evxio, "DataViewerDefault");
        if (pos < 0)
            return; // no default one, don't load
        the_evxio.evxioGetClient(pos, &msg, sts);
    }
    else
        strcpy(msg.name, the_io->get_name());

    msg.io_type = get_iostream_type(the_io->get_type());
    if ((msg.io_type == EV_IO_TYPE_PRINTER) && (is_printer_found(msg.name) < 0))
    {
        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "IOSTREAMS_NO_PRINTER", 0,
                         __FILE__, __LINE__, EV_NS(msg.name));
        os << "            Unable to add the EVXIO client because no such printer " << endl;
        return; // Not such printer
    }

    msg.flush_type = get_iostream_flush(the_io->get_flush());
    msg.strm_list  = the_io->get_stream() | EV_DLOG; // SPR 155080
    strcpy(msg.path, the_io->get_full_filename());
    strcpy(msg.display, tool_display_name());

    sts.clear();
    if (the_io->is_name_empty()) // set the stream of the default one
        the_evxio.evxioSetStrm(&msg, sts);
    else if (!strncmp(the_io->get_name(), "EIM_Proc", 8))
        the_evxio.evxioSetStrm(&msg, sts);
    else
    {
        ObjectProcess::FptrEalAddClient EAL_addClient_ptr = ObjectProcess::get_EAL_addClient_ptr();

        if (EAL_addClient_ptr)
        {
            the_evxio.evxioAddClient(&msg, sts);

            if (sts.ok())
            {
                string err;
                pid_t  pid = 0;

                if ((msg.io_type == EV_IO_TYPE_DATAVIEWER && !EV_CURTP->GetNoGUI()) || (msg.io_type == EV_IO_TYPE_SOCKET))
                {
                    pid = spawning_iostream(msg.io_type, msg.name, msg.path, err);

                    if (pid <= 0)
                    {
                        the_evxio.evxioDelClient(&msg, sts);

                        EV_WARNING3(FALSE, "Unable to load the EVXIO client, %s of type %s "
                                           "because %s",
                                    (the_io->is_name_empty()
                                         ? "DefaultViewer"
                                         : the_io->get_name()),
                                    the_io->get_type(), err.c_str());
                        os << "            Unable to add the EVXIO client because " << EV_NS(err.c_str()) << endl;
                        return;
                    }
                }

                if (strstr(msg.name, "DataViewerDefault") != msg.name)
                    EAL_addClient_ptr(msg.name, msg.io_type);
            }
        }
        else
        {
            ProgramControl* pc = EV_CURTP->GetProgramControlPtr();
            if (pc)
            {
                pc->clearStatus();
                if (pc->addClient(msg.name, msg.io_type, msg.flush_type, msg.strm_list,
                                  msg.path, msg.display)
                    != EVXA::OK)
                    sts.error(STS_ERROR, pc->getStatusBuffer());
            }
        }
    }

    if (!sts.ok())
    {
        EV_WARNING3(FALSE, "Unable to load the EVXIO client, %s of type %s "
                           "because %s",
                    (the_io->is_name_empty()
                         ? "DefaultViewer"
                         : the_io->get_name()),
                    the_io->get_type(), sts.msg());
        os << "            Unable to add the EVXIO client because " << EV_NS(sts.msg()) << endl;
    }
} // load_IOStream_helper */

//------------------------------------------------------------------------------
boolean EVA_TestProg::load_IOStream(void)
{
    ostream&                   os = ObjectProcess::get_log_stream();
    SharedMemory::reverse_lock reverseShmMutex;
    STS                        sts;
    SOCK_IPC*                  socket = MTP_Client::GetSocket(eNicif, sts);
    if (!sts.ok())
    {
        os << "      Unable to setup the socket between "
           << ObjectProcess::JustProcessName() << " and "
           << "Nicif because " << EV_NS(sts.msg()) << endl;
        return 0;
    }

    sts.clear();
    EVXIO_CLIENT evxio(socket, (int)tr_sp->test_head + 1, sts);
    if (!sts.ok())
    {
        os << "      Unable to create the EVXIO because "
           << EV_NS(sts.msg()) << endl;
        return 0;
    }
    os << "      Number of IOStreams to be setup: " << my_IOList.total_pointer_address();

    sts.clear();
    for (int ii = 0; ii <= my_IOList.get_last(); ii++)
        if (my_IOList[ii])
        {
            os << endl
               << "         IO[" << setw(2) << ii << "] with "
               << "<Name: " << my_IOList[ii]->get_name() << ">" << endl
               << setw(21) << " "
               << "<Type: " << my_IOList[ii]->get_type() << ">" << endl
               << setw(21) << " "
               << "<FullFile: " << my_IOList[ii]->get_full_filename() << ">" << endl;

            load_IOStream_helper(os, my_IOList[ii], evxio);
        }

    return TRUE;
} // EVA_TestProg::load_IOStream */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
static int save_iostreams_helper(FILE*                   the_file,
                                 const char*             the_indent,
                                 const EVXIO_CLIENT_MSG& the_msg,
                                 int                     the_index)
{
    if (the_msg.io_type == EV_IO_TYPE_STREAM)
        return 0;
    if ((the_msg.io_type == EV_IO_TYPE_SOCKET) && ((the_msg.path == 0) || (the_msg.path[0] == 0)))
        return 0;

    // If this stream destination is a file and is autogenerated for a dlog,
    // don't save it
    if ((the_msg.io_type == EV_IO_TYPE_FILE) && (((unsigned int)the_msg.strm_list) & UDLOGS))
    {
        int len = strlen(the_msg.name);
        if (len >= 5 && !strcmp(the_msg.name + len - 5, "_open"))
            return 0;
    }

    EVResource KeyWord(EV_KEYWORD);
    fprintf(the_file, "%s%s[%d] {\n", the_indent,
            EV_NS(MAKE_KEYWORD(EVA_IOSTREAM_LIST)), the_index);

    if (the_msg.name && the_msg.name[0] && (strstr(the_msg.name, "DataViewerDefault:") == 0))
    {
        fprintf(the_file, "%s   %s = \"%s\";\n", the_indent,
                EV_NS(MAKE_KEYWORD(EVA_NAME)), EV_NS(the_msg.name));
    }

    if ((EV_IO_TYPE_BEGIN < the_msg.io_type) && (the_msg.io_type < EV_IO_TYPE_END))
        fprintf(the_file, "%s   %s = %s;\n", the_indent,
                EV_NS(MAKE_KEYWORD(EVA_IOSTREAM_TYPE)),
                EV_NS(IO_TYPE_NAME[the_msg.io_type]));

    if ((EV_IO_FLUSH_BEGIN < the_msg.flush_type) && (the_msg.flush_type < EV_IO_FLUSH_END))
        fprintf(the_file, "%s   %s = %s;\n", the_indent,
                EV_NS(MAKE_KEYWORD(EVA_IOSTREAM_FLUSH)),
                EV_NS(IO_FLUSH_NAME[the_msg.flush_type]));

    if ((the_msg.io_type == EV_IO_TYPE_SOCKET) && the_msg.path && the_msg.path[0])
    {
        const char* file = file_part(the_msg.path);
        if (file && file[0])
            fprintf(the_file, "%s   %s = \"%s\";\n", the_indent,
                    EV_NS(MAKE_KEYWORD(EVA_FILE)), file);
        const char* path = dir_part(the_msg.path);
        if (path && path[0])
            fprintf(the_file, "%s   %s = \"%s\";\n", the_indent,
                    EV_NS(MAKE_KEYWORD(EVA_PATH)), path);
    }

    fprintf(the_file, "%s   %s = 0x%08x;\n", the_indent,
            EV_NS(MAKE_KEYWORD(EVA_IOSTREAM_CODE)),
            (unsigned int)the_msg.strm_list);

    fprintf(the_file, "%s}\n", the_indent);
    return 1;
} // save_iostreams_helper */

//------------------------------------------------------------------------------
int save_iostreams(FILE* the_file, const char* the_indent)
{
    ostream&  os = ObjectProcess::get_log_stream();
    STS       sts;
    SOCK_IPC* socket = MTP_Client::GetSocket(eNicif, sts);
    if (!sts.ok())
    {
        os << "      Unable to setup the socket between "
           << ObjectProcess::JustProcessName() << " and "
           << "Nicif because " << EV_NS(sts.msg()) << endl;
        return 0;
    }

    sts.clear();
    EVXIO_CLIENT evxio(socket, (int)tr_sp->test_head + 1, sts);
    if (!sts.ok())
    {
        os << "      Unable to create the EVXIO because "
           << EV_NS(sts.msg()) << endl;
        return 0;
    }

    sts.clear();
    int total_clients = evxio.evxioGetNumClients(sts);
    if (!sts.ok())
    {
        os << "      Unable to get the total number of EVXIO's clients because "
           << EV_NS(sts.msg()) << endl;
        return 0;
    }

    int total_written = 0;
    for (int ii = 0; ii < total_clients; ii++)
    {
        sts.clear();
        EVXIO_CLIENT_MSG msg;
        evxio.evxioGetClient(ii, &msg, sts);
        if (!sts.ok())
            os << "      Unable to get EVXIO's client[" << ii << "] because "
               << EV_NS(sts.msg()) << endl;
        else
            total_written = total_written + save_iostreams_helper(the_file, (the_indent ? the_indent : ""), msg, total_written);
    }

    return 1;
} // save_iostreams */

namespace {


    //------------------------------------------------------------------------------

#endif

