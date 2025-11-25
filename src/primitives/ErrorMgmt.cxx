// Error Management Module
// rrvt 4/6/04




#include <ErrorMgmt.hxx>
#include <stdio.h>

#ifdef ASCII_READER
#include "OStream.h"
#endif // ASCII_READER

using namespace std;


const char* CurExprName::name = 0;
ErrorMgmt*  ErrorMgmt::cur    = 0;

ErrorMgmt::ErrorMgmt(const char* Description, bool NeedsFileInfo )
   : oldCur(cur),
     flowOn(true),
     description(Description),
     noErrors(0),
     noWarnings(0),
     envMessage(false),
     needsFileInfo(NeedsFileInfo),
     p(errbuf),
     end(errbuf + ErrorMgmtBufLng),
     errorlineno( -1 )
  {
     memset( errbuf, 0, sizeof( errbuf ));
     memset( sourcefilename, 0, sizeof( sourcefilename ));
     if( oldCur )
        flowOn = oldCur->flowOn;
     cur = this;
  }

ErrorMgmt::ErrorMgmt( const char* the_dscp, const char* the_file,
                      int         the_line )
   : oldCur(cur),
     flowOn( cur ? cur->flowOn : true ),
     description( the_dscp ),
     noErrors(0),
     noWarnings(0),
     envMessage(false),
     needsFileInfo( bool( the_file )),
     p(errbuf),
     end(errbuf + ErrorMgmtBufLng),
     errorlineno( the_line )
  {
     memset( errbuf, 0, sizeof( errbuf ));
     memset( sourcefilename, 0, sizeof( sourcefilename ));
     if( the_file ) strncpy( sourcefilename, the_file, 255 );
     cur = this;
  }

int ErrorMgmt::store(const char* fmt, ... )
{
  va_list	args;
  char    *buf = NULL;
  int     lng = 0;
  
  if (!isOn())
    return lng;

  va_start(args, fmt);
  lng = vasprintf(&buf, fmt, args);
  va_end(args); 
  
  if (cur)
    cur->place(buf, lng);
  free(buf); buf = NULL;

  return lng;
}



//  store message with va_list -- called only from yy_err.cxx
void ErrorMgmt::place(const char* fmt, va_list args)
{
  char buf[ErrorMgmtBufLng];
  int  lng = vsprintf(buf, fmt, args);

  if (cur)
    cur->place(buf, lng);
}



// Place String in buffer, being careful to not overflow.
void ErrorMgmt::place(const char* stg, int lng)
{
  if (p + lng + 1 > end) {
    report();
    p = errbuf;
  }

  if (p < errbuf || end <= p)
    p = errbuf;

  if (lng >= ErrorMgmtBufLng) {
    truncateStore(stg);
    return;
  }

  p += sprintf(p, "%s", stg);
}


void ErrorMgmt::truncateStore(const char* stg)
{
  char buf[ErrorMgmtBufLng];
  static const char msg[] = " ... Message to large -- Truncated!\n";
  int currentErrorSize = (int) (p - errbuf);
  int max = sizeof(buf) - sizeof(msg) - 3 - currentErrorSize;

  strncpy(buf, stg, max);
  buf[max] = 0;
  strcat(buf, msg);
  p += snprintf(p, ErrorMgmtBufLng - currentErrorSize, "%s", buf);

  report();
  p = errbuf;
}


void ErrorMgmt::report()
{
  if (noErrors + noWarnings && p > errbuf)
#ifdef ASCII_READER
     (cerrTeeStream ? *cerrTeeStream : cerr) << description << ":" << endl << errbuf << endl;
#else
     cerr << GetFileName() << " @ " << GetLineNumber() << endl
          << description << endl
          << errbuf << endl
          << "Total number: " << noErrors << endl;
#endif // ASCII_READER
}

const char* ErrorMgmt::GetFileName()
{
  return (cur) ? cur->sourcefilename : NULL;
}
    
int ErrorMgmt::GetLineNumber()
{
  return (cur) ? cur->errorlineno : -1;
}
