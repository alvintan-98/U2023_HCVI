/*    
    The GTKWave electronic waveform viewer
    Copyright (C) 1999-2002 Tony Bybell
    
    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.
    
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
    
    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA

    `fileio.h'
    Trace file I/O (and compression) handling

    $Id: fileio.h,v 1.4 2002/02/03 01:48:28 bardslea Exp $
*/

#ifndef WAVE_FILEIO_H
#define WAVE_FILEIO_H

#include <stdio.h>
#include "../config.h"

#ifdef HAVE_LIBZ
# include <zlib.h>
#endif

#ifdef HAVE_LIBBZ2
# include <bzlib.h>
#endif

typedef enum
{
    FILE_COMP_NONE,             /* no file compression, fopen/fclose ... */
    FILE_COMP_GZIP,             /* gzip compression */
    FILE_COMP_BZIP2             /* bzip2 compression */
}
FileCompressionType;

struct FileFunctions;

typedef struct
{
    FileCompressionType compression_type;
    void *handle;
    struct FileFunctions *functions;
}
FileDesc;

typedef struct FileFunctions
{
    int (*open) (const char *, const char *); /* filename mode */
    void (*close) (void *);     /* handle */
    int (*eof) (void *);        /* handle */
    int (*getc) (void *);       /* handle */
    int (*read) (void *, size_t, size_t, void *); /* ptr size nelem handle */
    int (*write) (const void *, size_t, size_t, void *); /* ptr size nelem handle */
    int (*seek) (void *, long, int); /* handle offset whence */
    long (*tell) (void *);      /* handle */
}
FileFunctions;

#define FILE_DESC_OPEN(stream, filename, mode) \
	(((stream)->functions->open) ((filename), (mode)))
#define FILE_DESC_CLOSE(stream) \
	(((stream)->functions->close) ((stream)->handle))
#define FILE_DESC_EOF(stream) \
	(((stream)->functions->eof) ((stream)->handle))
#define FILE_DESC_GETC(stream) \
	(((stream)->functions->getc) ((stream)->handle))
#define FILE_DESC_READ(ptr, size, nelem, stream) \
	(((stream)->functions->read) ((ptr), (size), (nelem), (stream)->handle))
#define FILE_DESC_WRITE(ptr, size, nelem, stream) \
	(((stream)->functions->write) ((ptr), (size), (nelem), (stream)->handle))
#define FILE_DESC_SEEK(stream, offset, whence) \
	(((stream)->functions->seek) ((stream)->handle, (offset), (whence)))
#define FILE_DESC_TELL(stream) \
	(((stream)->functions->tell) ((stream)->handle))

extern FileDesc *file_desc_new (void);

extern FileFunctions file_functions_none;

#ifdef HAVE_LIBZ
extern FileFunctions file_functions_gzip;
#endif
#ifdef HAVE_LIBBZ2
extern FileFunctions file_functions_bzip2;
#endif

#endif
