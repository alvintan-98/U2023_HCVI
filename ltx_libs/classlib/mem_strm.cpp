/*
 *  mem_strm.cxx - memory stream class
 *
 *  Revision History
 *
 *  96-07-16    jtao    Fixed SUN Bus Error
 *  96-04-16    inna    SPR 8653: fixed compiler's warning message.
 *  95-11-02    jfs     Fixed sprintf compiler warnings for SPR 7725.
 *  26-apr-94   alski   added data_to_buffer.
 *  08-jul-93   sherryl created
 *
 */

#include "include/mem_strm.hxx"

/*-h-   MEM_STRM::MEM_STRM ( STS &sts, BOOL debug_in )
 *
 *      STS &sts        - return status
 *      BOOL debug_in   - debug flag, default is NO
 *
 *  Create a memory stream with the default size of 1024 bytes.
 *  The growth increment is also set the 1024 bytes so that each
 *  time a write to the memory stream would overflow the allocated
 *  space an additional 1024 bytes are allocated.
 */
 MEM_STRM::MEM_STRM ( STS &sts, BOOL debug_in )
{
    increment = 1024;
    len = increment;
    init_buffer ( sts, debug_in );
}

 MEM_STRM::MEM_STRM ( )
{
    increment = 1024;
    len = increment;
    STS sts(STS_DIE);
    init_buffer ( sts, NO );
}

/*-h-   MEM_STRM::MEM_STRM ( LCOUNT size, STS &sts, BOOL debug_in )
 *
 *      LCOUNT size     - size of initial memory stream and growth increment
 *      STS &sts        - return status
 *      BOOL debug_in   - debug flag, default is NO
 *
 *  Create a memory stream of the passed in size in bytes.
 *  The default growth increment is also set the size passed in.
 *  Each time a write to the memory stream would overflow the allocated
 *  space the number of additional bytes allocated is the size passed in.
 */
 MEM_STRM::MEM_STRM ( LCOUNT size, STS &sts, BOOL debug_in )
{
    increment = size;
    len = increment;
    init_buffer ( sts, debug_in );
}

 MEM_STRM::MEM_STRM ( LCOUNT size )
{
    increment = size;
    len = increment;
    STS sts(STS_DIE);
    init_buffer ( sts, NO );
}

/*-h-  VOID MEM_STRM::init_buffer ( STS &sts, BOOL debug_in )
 *
 *      STS &sts        - return status
 *      BOOL debug_in   - debug flag, default is NO
 *
 *  Private method called by both constructors to do the actual work
 *  of allocating the buffer and updating the members that point to it.
 */
VOID MEM_STRM::init_buffer ( STS &sts, BOOL debug_in )
{
    sts.clear ();

    buffer = (BYTE *)malloc ( (unsigned int)len );
    if ( !buffer )
        sts.error (STS_ERROR, "Cannot allocate %d bytes in MEM_STRM::MEM_STRM.\n", len);

    memset(buffer, 0, len);

    current_pos = buffer;
    end_buf = buffer;
    debug = debug_in;
    if ( debug )
        fprintf (stderr,"In MEM_STRM::MEM_STRM() current len is %ld\n", len);
}

/*-h-   MEM_STRM::~MEM_STRM ()
 *
 *  Deallocate all memory held by the class.
 */
 MEM_STRM::~MEM_STRM ()
{
    free (buffer);
    if ( debug )
        fprintf (stderr,"In MEM_STRM::~MEM_STRM( )\n");
}

/*-h-  VOID MEM_STRM::check_size ( LCOUNT size, STS &sts )
 *
 *      LCOUNT size     - number of bytes needed for a write operation
 *      STS &sts        - return status
 *
 *  If the number of bytes needed is greater than the number of free bytes the
 *  memory buffer will be reallocated with additional bytes.  The number of
 *  additional bytes is a multiple of the current "increment".  For intstance,
 *  if the increment is 512 bytes and 800 bytes are needed 1024 addtional bytes
 *  will be allocated.
 */
VOID MEM_STRM::check_size ( LCOUNT size, STS &sts )
    {
  // If the new size to add is greater than what is available allocate more memory

  // The number of free bytes is from the current position to the end of the
  // allocated memory regardless of the amount of data actually written (end_buf).
    LCOUNT bytes_free = len - ( current_pos - buffer );

    if ( size > bytes_free )
        {
      // always allocate in increments of size "increment", figure out how many blocks
      // of size "increment" are needed for the additional size.  Round up if need be.
        LCOUNT blocks = (size / increment);
        if ( size % increment )
            blocks++;

        LCOUNT newlen = len + (increment * blocks);
        if ( debug )
            {
            fprintf (stderr, "In MEM_STRM::write_data(...); - increasing stream size\n");
            fprintf (stderr, "      blocks added = %d\n", blocks);
            fprintf (stderr, "      blocks size  = %d\n", increment);
            fprintf (stderr, "      current size = %d\n", len);
            fprintf (stderr, "      new size     = %d\n", newlen);
            }

      // Remember how many bytes into the buffer the current position and end of
      // data is right now since the whole buffer may move on the reallocation.
        LCOUNT offset = current_pos - buffer;
        LCOUNT end_data = end_buf - buffer;

        if ( debug )
            {
            fprintf (stderr, "In MEM_STRM::write_data(...); - before realloc positions are:\n");
            fprintf (stderr, "      buffer       = %p\n",  buffer);
            fprintf (stderr, "      current_pos  = %p\n",  current_pos);
            fprintf (stderr, "      offset       = %d\n", offset);
            fprintf (stderr, "      end of data  = %p\n",  end_buf);
            }

        buffer = (BYTE *)realloc ( buffer, (unsigned int)newlen );
        if ( !buffer )
            {
            sts.error ( UNIX_STS, "Cannot increase size of memory stream in MEM_STRM::write_data");
            return;
            }

      // The buffer may have moved so reset the current offset and end of data
        current_pos = buffer + offset;
        end_buf = buffer + end_data;

        if ( debug )
            {
            fprintf (stderr, "In MEM_STRM::write_data(...); - after realloc positions are:\n");
            fprintf (stderr, "      buffer       = %p\n", buffer);
            fprintf (stderr, "      current_pos  = %p\n", current_pos);
            fprintf (stderr, "      end of data  = %p\n", end_buf);
            }

      // reset the len to the new length
        len = newlen;
        }
}

/*-h-  VOID MEM_STRM::write_data ( VOID *buf, LCOUNT size, STS &sts )
 *
 *      VOID *buf       - buffer to data to write to stream
 *      LCOUNT size     - number of bytes in buffer
 *      STS &sts        - return status
 *
 *  Writes binary data to the memory stream.  The first argument is a pointer to a buffer
 *  of data, the second is the number of bytes to write.  Status is returned in sts.
 *
 *  To write specific types of data ( WORD, COUNT, TEXT, etc. ) see the the CLASSDOC
 *  of the base class STRM.  To write the contents of a file directly to memory see
 *  the data_from_file method below.
 */
VOID MEM_STRM::write_data ( const VOID *buf, LCOUNT size, STS &sts )
{
    sts.clear ();

  // Check the size, if not enough check_size allocates more
    check_size ( size, sts );

  // Write the given data to the buffer
    memcpy ( current_pos, buf, (int)size );
    current_pos += size;
    end_buf = current_pos;

    if ( debug )
        {
        fprintf (stderr,"In MEM_STRM::write_data(...) current position is %p\n",
                 current_pos);
        }

    return;
}

/*-h-  VOID MEM_STRM::data_from_file ( FILE *file, LCOUNT size, STS &sts )
 *
 *      FILE *file      - pointer to a file opened by the caller
 *      LCOUNT size     - number of bytes to read in from current position in file
 *      STS &sts        - status
 *
 *  Reads bytes from a file and writes them directly to the memory stream.
 *  This saves the caller from having to allocate memory to read the file into
 *  and then reading it in and writing it to the memory stream.
 */
VOID MEM_STRM::data_from_file ( FILE *file, LCOUNT size, STS &sts )
{
    sts.clear ();

  // Check the size, if not enough check_size allocates more
    check_size ( size, sts );

  // At this point the memory stream is large enough to hold the entire file contents
    int bytes_read = fread ( current_pos, sizeof(*current_pos), (int)size,  file );
    if ( bytes_read == EOF )
        {
        sts.error ( STS_ERROR, "End of file encountered in input file.");
        return;
        }

    if ( !bytes_read )
        {
        sts.error ( STS_ERROR, "Error reading input file.");
        }

    current_pos += size;
    end_buf = current_pos;
    return;
}

/*-h-  BOOL MEM_STRM::read_data ( VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err )
 *
 *      VOID *buf       -
 *      LCOUNT size     -
 *      STS &sts        -
 *      BOOL eof_is_err -
 *
 *  Reads binary data from the memory stream.  The first argument is a pointer to
 *  a buffer of data, the second is the number of bytes to read.
 *  Status is returned in sts.
 *  If read succeeds returns YES.  If there are not enough bytes to read and "eof_is_err"
 *  is NO returns NO with a good status, no bytes are read and the pointer is not
 *  advanced.  If "eof_is_err" is YES returns NO with an error status.
 *
 *  To read specific types of data ( WORD, COUNT, TEXT, etc. ) see the the CLASSDOC
 *  of the base class STRM.
 *
 */
BOOL MEM_STRM::read_data ( VOID *buf, LCOUNT size, STS &sts, BOOL eof_is_err )
{
    sts.clear ();

    if ( debug )
        fprintf (stderr,"In MEM_STRM::read_data(...) current position is %p\n",
                 current_pos);

  // figure out how much written memory stream is left to be read
  // (current_pos - buffer) is how much has already been read, len is total length
    LCOUNT bytes_left = end_buf - current_pos;
    if ( size > bytes_left )
        {
      // return NO in any case, if "eof_is_err" set sts to an error
        if ( eof_is_err )
            {
            sts.error ( STS_ERROR, "Cannot read %d bytes of memory stream, only %d left in MEM_STRM::read_data",
                size, bytes_left);
            }
        return (NO);
        }

  // Copy the bytes
    memcpy ( buf, current_pos, (int)size );

    current_pos += size;

    return (YES);
}

/*- h- static VOID get_2_bytes (BYTE *src, BYTE *target)
 *
 *    BYTE *src     - source to copy from
 *    BYTE *target  - target to copy into
 *
 *    This function was written to handle SUN Bus Error.
 */


/*-h-  BOOL MEM_STRM::preview ( WORD &preview_data, STS &sts )
 *
 *      WORD &preview_data      - word of data to be previewed
 *      STS &sts                - return status
 *
 *  Reads the next WORD of data.  The read pointer is not updated.
 *  Returns YES on success, NO otherwise.
 */

BOOL MEM_STRM::preview ( WORD &preview_data, STS &sts )
{


    LCOUNT bytes_left = len - ( current_pos - buffer );
    if (bytes_left < (int)sizeof (WORD))
        {
        sts.error ( STS_ERROR, "Cannot preview WORD, not enough data in stream in MEM_STRM::preview");
        return ( NO );
        }

    //copy current_pos into preview_data - needed for SUN Bus Error

    *(BYTE *)&preview_data = *current_pos;

    if ( debug )
        fprintf (stderr,"In MEM_STRM::preview(...) current len is %d\n", len);

    return ( YES );

}


/*-h-  VOID *data_to_buffer ( STS &sts )
 *
 *      STS &sts    - return status
 *
 *  Returns a COPY of the buffer being maintained by the class. It is the
 *  callers responsibility to free the buffer by use of the free() system call.
 *  Returns NULL if the buffer was not reallocated.
 */
VOID *MEM_STRM::data_to_buffer ( STS &sts )
{
	VOID *ptr;

	// Malloc the new buffer.
	if ((ptr = malloc ((unsigned int)len)) == NULL)
		{
			sts.error (STS_ERROR, "Malloc failed");
			return (NULL);
		}

	// Copy the managed buffer into the malloc'd buffer.
	memcpy (ptr, buffer, (int)len);

	// Return the malloc'd buffer.
	return (ptr);
}
