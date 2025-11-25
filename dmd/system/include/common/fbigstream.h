#ifndef CSCRS_FBIGSTREAM_H_HEADER_INCLUDED
#define CSCRS_FBIGSTREAM_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   fbigstream.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Big file stream
//
//--------------------------------------------------------------

// NOTE:  For MSW, changes are for compilation only.  They have
// not been tested nor are they expected to work.  GPZ - 10/20/04.

//##ModelId=40C62C8E01B8
#ifndef _LARGEFILE_SOURCE
#define _LARGEFILE_SOURCE
#endif
#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif

#define _FILE_OFFSET_BITS   64

#include <iostream>
#if defined(_MSC_VER)
#else
#endif

#include <cstring>
#include <unistd.h>

//##Documentation
//## Big file stream.
class fbigstream
{
  public:
    //##Documentation
    //## Constructor.
    //##ModelId=40C62C8E02E4
   fbigstream()
        { m_file = 0; m_bWriting = false; }

    //##Documentation
    //## Destructor.
    //##ModelId=40C62C8E02E5
   virtual ~fbigstream()
        { close(); }

    //##Documentation
    //## Opens file.
    //##ModelId=40C62C8E02EE
   void open(const char* fileName, const char* szAccess)
        { 
            close(); 
#if defined(_MSC_VER)
                m_file = fopen(fileName, szAccess);
#else
            if ((strchr(szAccess, 'w') == 0 || access(fileName, F_OK) != 0 || access(fileName, W_OK) == 0) &&
                (strchr(szAccess, 'a') == 0 || access(fileName, F_OK) != 0 || access(fileName, W_OK) == 0) &&
                (strchr(szAccess, 'r') == 0 || access(fileName, R_OK) == 0))
            {
                m_file = fopen64(fileName, szAccess);
            }
#endif
        }

    //##Documentation
    //## Closes file.
    //##ModelId=40C62C8E0321
   void close()
        { if (is_open()) fclose(m_file); m_file = 0; }

    //##Documentation
    //## Returns whether the file was opened.
    //##ModelId=40C62C8E0322
   bool is_open()
        { if(m_file != 0){
              return true;
            }
          return false; 
        }

    //##Documentation
    //## Writes data into file.
    //##ModelId=40C62C8E032B
   void write(const char* buf, size_t size)
   {
       fwrite(buf, 1, size, m_file); 
       if (!m_bWriting) m_bWriting = true; 
   }

    //##Documentation
    //## Reads data from file.
    //##ModelId=40C62C8E0337
   size_t read(char* buf, size_t size)
   { 
       size_t sz = fread(buf, 1, size, m_file); 
       if (m_bWriting) { flush(); m_bWriting = false; } 
       return sz;
   }

   // Read a character
   int getc()
   {
	   return ::fgetc(m_file);
   }

    //##Documentation
    //## Returns cursor position inside the file.
    //##ModelId=40C62C8E0349
#if defined(_MSC_VER)
   __int64 tell() { return _telli64(_fileno(m_file)); }
#else
   __off64_t tell() { return ftello64(m_file); }
#endif

    //##Documentation
    //## Sets cursor position inside the file.
    //##ModelId=40C62C8E034A
#if defined(_MSC_VER)
   __int64 seek(__int64 pos, int whence = SEEK_SET) {
      return _lseeki64(_fileno(m_file), pos, whence);
   }
#else
   int seek(__off64_t pos, int whence = SEEK_SET)
        { return fseeko64(m_file, pos, whence); }
#endif

    //##Documentation
    //## Flushes data into file.
   void flush()
        { fflush(m_file); }

    //##Documentation
    //## Returns whether we reached eof.
   bool eof()
        { return (feof(m_file) != 0); }

  protected:
    //##Documentation
    //## File descriptor.
    //##ModelId=40C62C8E023A
   FILE* m_file;

    //##Documentation
    //## Write flag.
   bool m_bWriting;
};

#endif /* CSCRS_FBIGSTREAM_H_HEADER_INCLUDED */

