////////////////////////////////////////////////////////////////////////////
//
//   Copyright 1998, LTX Corporation, Westwood, MA
//
//
//   hstring.cxx  --  Heap string class implementation file.
//
////////////////////////////////////////////////////////////////////////////

#include "hstring.hxx"

//-h-  inline VOID init(LWORD minBufferSize)
//
//  Inits class members.
//
inline VOID HString::init(LWORD minBufferSize)
    {
    m_buffer = NULL;
    m_minBufferSize = LTX_MAX(minBufferSize, AbsoluteMinBufferSize);
    m_bufSize = 0;
    }


//-h-   HString(LWORD minBufferSize)
//
//  minBufferSize - Requested minimum buffer size
//
//  Constructs an HString object.  Initializes it to a blank string.
//
 HString::HString(LWORD minBufferSize /* = DefaultMinBufferSize */)
    {
    init(minBufferSize);

    // Initially, it is an empty string, so start off with the minimum
    // buffer size.
    resetBuffer(m_minBufferSize);
    }


//-h-   HString(const HString &source, LWORD minBufferSize)
//
//  source        - HString to copy
//  minBufferSize - Requested minimum buffer size
//
//  Constructs an HString object.  Initializes it with a copy of the
//  contents of 'source'.
//
 HString::HString(const HString &source,
                             LWORD minBufferSize /* = DefaultMinBufferSize */)
    {
    init(minBufferSize);

    set(source);
    }

//-h-   HString(const TEXT *source, LWORD minBufferSize)
//
//  source        - String to initialize with.
//  minBufferSize - Requested minimum buffer size
//
//  Constructs an HString object.  Initializes it with a copy of the
//  string 'source'.
//
 HString::HString(const TEXT *source,
                             LWORD minBufferSize /* = DefaultMinBufferSize */)
    {
    init(minBufferSize);

    set(source);
    }


//-h-   ~HString()
//
//  Destroys an HString object.  Frees the buffer if allocated.
//
 HString::~HString()
    {
    if (m_buffer)
        delete [] m_buffer;
    }


//-h-  VOID set(const TEXT *source, LCOUNT sourceLength)
//
//  source       - String to copy
//  sourceLength - Length of 'source'.
//
//  Copies 'source' into the current HString.  The length of the source
//  string may be passed in 'sourceLength'.  If 'sourceLength' is -1,
//  then the function will figure out how big the string in 'source' is.
//  This function will allocate a new buffer if the source string is larger
//  or smaller than what the current buffer can hold.
//
VOID HString::set(const TEXT *source, LCOUNT sourceLength)
    {
    // If the source string is bogus.
    if (source == NULL)
        {
        resetBuffer(m_minBufferSize); // Set it to an empty string.
        }
    else if (source >= m_buffer && source < m_buffer + m_bufSize)
        {
        fprintf(stderr, "Can't set an HString from its own data "
                "HString::set(const TEXT *source, LCOUNT sourceLength)");
        return;
        }
    else
        {
        // Calculate length if we need to.
        if (sourceLength < 0)
            sourceLength = strlen(source);

        LWORD bufSize;

        // Find the appropriate buffer size.
        bufSize = calcBufferSize(sourceLength);

        if (bufSize > 0)
            {
            // Make sure the buffer is the proper size.
            resetBuffer(bufSize);

            if (m_buffer)
                {
                // Copy the data.
                memcpy(m_buffer, source, sourceLength);
                m_buffer[sourceLength] = '\0'; // Make sure it's NULL terminated.
                m_length = sourceLength;
                }
            }
        else // Needed buffer was too big.
            {
            // Init with an empty string in this case.
            resetBuffer(m_minBufferSize);
            }
        }
    }


//-h-  VOID cat(const TEXT *source, LCOUNT sourceLength)
//
//  source       - String to concatenate
//  sourceLength - Length of 'source'.
//
//  Concatenates 'source' to the end of the current HString.  The length of
//  'source' may be passed in 'sourceLength'.  If 'sourceLength' is
//  negative, then this function will calculate the size of the string in
//  'source'.  This function will allocate a new buffer if the result
//  string grows larger than what the current buffer can hold.
//
VOID HString::cat(const TEXT *source, LCOUNT sourceLength )
    {
    // Bail out if nothing to concatenate.
    if (source == NULL || *source == '\0')
        return;

    // Calculate length if we need to.
    if (sourceLength < 0)
        sourceLength = strlen(source);

    // Calculate length of new string.
    LWORD newLength = m_length + sourceLength;

    // If our buffer is not big enough, generate a new one.
    if (newLength >= m_bufSize)
        {
        // Find the appropriate buffer size.
        LWORD bufSize = calcBufferSize(newLength);

        if (bufSize > 0)
            {
            TEXT *newBuffer = allocateBuffer(bufSize);

            if (newBuffer)
                {
                if (m_buffer)
                    {
                    // Copy over the old string.
                    memcpy(newBuffer, m_buffer, m_length);
                    // Free the old buffer.
                    delete [] m_buffer;
                    }

                // Add the new string to the end.
                memcpy(newBuffer + m_length, source, sourceLength);
                // Switch to new buffer.
                m_buffer = newBuffer;

                // Null terminate.
                m_buffer[newLength] = '\0';

                // Update size members.
                m_bufSize = bufSize;
                m_length  = newLength;
                }
            }
        }
    else // The current buffer was big enough.
        {
        if (m_buffer)
            {
            // Add the new string to the end.
            memcpy(m_buffer + m_length, source, sourceLength);
            m_length = newLength;
            // Null terminate.
            m_buffer[newLength] = '\0';
            }
        }
    }


//-h-  inline LWORD calcBufferSize(LWORD length)
//
//  length - Length of string to be stored in the buffer.
//
//  Returns the appropriate size for a text buffer to store a string
//  of length 'length'.
//
inline LWORD HString::calcBufferSize(LWORD length)
    {
    LWORD neededBufferSize = (length + 1),   // Minimum needed buffer size.
          bufSize = m_minBufferSize;        // Minimum allowable buffer size.

    // Find the smallest buffer big enough to completely contain the
    // string.  We double the tentative buffer size with each iteration.
    while (bufSize < neededBufferSize && bufSize < MaxBufferSize)
        bufSize <<= 1;

    if (bufSize >= MaxBufferSize) // Too big...
        {
        fprintf(stderr, "String too big to allocate "
                "HString::calcBufferSize(const TEXT *source");
        bufSize = 0;
        }

    return bufSize;
    }


//-h-  VOID resetBuffer(LWORD size)
//
//  size - Size of the new buffer to allocate.
//
//  Sets the HString's buffer to be an empty string of size 'size'.
//  If the current buffer is not the correct size, it allocates a new
//  buffer.
//
VOID HString::resetBuffer(LWORD size)
    {
    // Length is zero in any case.
    m_length = 0;

    if (m_bufSize != size)
        {
        // Kill the current one.
        if (m_buffer)
            delete [] m_buffer;

        // Allocate the new buffer.
        m_buffer = allocateBuffer(size);

        if (!m_buffer)
            {
            m_bufSize = 0;
            return;
            }

        m_bufSize = size;
        }

    // Set the buffer to be an empty string.
    *m_buffer = '\0';
    }


//-h-  inline TEXT *allocateBuffer(LWORD size)
//
//  size - Size of the new buffer to allocate.
//
//  Creates a new buffer of size 'size'.  Returns its address, or NULL
//  on error.
//
inline TEXT *HString::allocateBuffer(LWORD size)
    {
    TEXT *newBuffer = new TEXT[size];

    if (newBuffer == NULL)
        fprintf(stderr, "Memory allocation of %ld bytes failed "
                "HString::allocateBuffer(LWORD size)",
                  size);

    return newBuffer;
    }

//-h-  LWORD getCountOf(TEXT ImportantChar) const
//
//  ImportantChar - Charactor to look for
//
//  Returns a count of the number of character 'ImportantChar' present
//  in the string.
//
LWORD HString::getCountOf(TEXT ImportantChar) const
    {
    LWORD numChar = 0; // Start off with none.

    if (valid())
        {
        TEXT *p = m_buffer;

        // Scan through the string buffer, counting...
        while (*p != '\0')
            {
            if (*p == ImportantChar)
                numChar++;
            p++;
            }
        }
    return (numChar);
    }


