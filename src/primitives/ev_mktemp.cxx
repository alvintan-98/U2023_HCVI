/***************************************************************************
	Copyright (C) Trillium A Division of LTX 2005. All rights reserved.

	Module: ev_mktemp.cxx -  A function to make temp files much like
	        mkstemp() but also allow for extensions.

	Created: Eric von Bayer  March 14, 2005

 ***************************************************************************
 
 NOTE: The whole reason for this file is that all the posix compliant temp
       creation functions are either "unsafe" due to low numbers of random
       names, or they don't allow for file extensions.  This function is just
       about the same as what mkstemp() does, but it allows for extensions
       and opens the file with custom permissions.
 
 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>

#include <primitives.h>
#include "cosmlib/numeric/Random.h"

// String of all letters to work from
static const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
static const int num_letters = 62;

// Function to make a temp file and return an fd for it.  The template can have XXXXXX
// appear anywhere within the string.  The name of the file used will be in template at
// the return of the function.
int ev_mktemp( char *templ, int perms ) {
    // Storage for the return fd
    int fd = -1;

    // Keep the old errno
    int old_errno = errno;

    // Protect against NULL templates
    if( templ == NULL ) { errno = EINVAL; return -1; }

    // Find the string to replace
    char *repl = strstr( templ, "XXXXXX" );

    // If we didn't find a match, fail
    if( repl == NULL ) { errno = EINVAL; return -1; }

    // Get the time of day for random data
    struct timeval tval;
    gettimeofday( &tval, NULL );

    // Build up a value that is fairly random
    unsigned64 ext_val = ( (unsigned64) tval.tv_usec << 16 ) ^ tval.tv_sec ^ getpid();

	int rand_res;
    // Loop will we get a success
    for( int tries = 0; tries < TMP_MAX; tries++  ) {
        LTXC::Cosmos::random_r(&rand_res);
	ext_val += ( rand_res & 0x7FFF );

	// Local copy of the extension value that we can mangle
	unsigned64 temp_val = ext_val;

	// Build up the extension letters
	repl[0] = letters[ temp_val % num_letters ]; temp_val /= num_letters;
	repl[1] = letters[ temp_val % num_letters ]; temp_val /= num_letters;
	repl[2] = letters[ temp_val % num_letters ]; temp_val /= num_letters;
	repl[3] = letters[ temp_val % num_letters ]; temp_val /= num_letters;
	repl[4] = letters[ temp_val % num_letters ]; temp_val /= num_letters;
	repl[5] = letters[ temp_val % num_letters ]; temp_val /= num_letters;

	// Try to create the file and fail if it already exists
	fd = open( templ, O_RDWR | O_CREAT | O_EXCL, perms );

	// If we had a good fd, return it
	if( fd >= 0 ) {
	    errno = old_errno;
	    return fd;

	// If the failure wasn't that we already existed, bail out
	} else if( errno != EEXIST ) {
	    return -1;
	}
    }

    // We tried a ton and didn't find a one, return a failure
    errno = EEXIST;
    return -1;
}

// Variant that returns a FILE* instead
FILE *ev_fmktemp( char *templ, int perms ) {

    // Get an fd for the new temp file
    int fd = ev_mktemp( templ, perms );
    
    // Return a FILE pointer for the fd we got back
    if( fd >= 0 ) {
	return fdopen( fd, "w+" );
    }

    // If we failed, return NULL
    return NULL;
}

// Make a temp file but don't keep it open, just update the template to be the
// real name.
bool ev_mktemp_name( char *templ, int perms ) {

    // Get an fd for the new temp file
    int fd = ev_mktemp( templ, perms );
    
    // Return success if we got a temp file
    if( fd >= 0 ) {
	close(fd);
	return true;
    }

    // If we failed, pass our result back
    return false;
}

