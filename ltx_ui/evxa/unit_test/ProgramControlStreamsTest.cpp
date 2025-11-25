#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>

using namespace std;

void ProgramControlStreamsTest()
{
//     EVXAStatus addClient( char*             the_client,
//                           EV_IO_TYPE        the_io_type,
//                           EV_IO_FLUSH       the_flush_type     = DFLT_FLUSH,
//                           EVXA_ULONG        the_stream_list    = DFLT_STRM,
//                           char*             the_socket_path    = 0,
//                           const char        the_display_name[] = ":0.0" );


//     // Alternate version to be used when client names may contain system and/or
//     // environment variables to be translated.  The translated client name is
//     // passed back in the "client_name" argument.
//     EVXAStatus addClient( char*             the_client,
//                           EV_IO_TYPE        the_io_type,
//                           EV_IO_FLUSH       the_flush_type,
//                           EVXA_ULONG        the_stream_list,
//                           char*             the_socket_path,
//                           const char        the_display_name[],
//                           char*&            client_name,
//                           boolean           backup_flag = FALSE );

//     EVXAStatus delClient( char*       the_client,
//                           EV_IO_TYPE  the_io_type );

//     //Methods to support I/O using streams. Callers need to allocate reply char buffer.
//     EVXAStatus readln(const char *prompt, const int reply_size, char *reply);
//     EVXAStatus readlnWithModule(int moduleId, const char *prompt, const int reply_size, char *reply);
//     EVXAStatus writeln(EVXA_ULONG streamList, const char *format, ...);
//     EVXAStatus writelnWithModule(int moduleId, EVXA_ULONG streamList, const char *format, ...);
}