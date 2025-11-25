///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2000 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    spreadsheet.cxx for the details.  -- Mark
//
// This file contains code to manage a gapped-buffer for a text string.  A
// gapped buffer is overkill for the tiny text strings that the spreadsheet
// will typically display, but the functionality and the memory management
// are a good fit, and the code comes pre-tested from the pattern tool.  The
// buffer structure is also used for text accumulation most notably for
// PostScript printing.
//
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "spreadsheetP.hxx"

// Initial size for the buffer gap (empty space in the buffer where
// text might be inserted if the user is typing sequential chars)
const int PREFERRED_GAP_SIZE = 100;

//
// Create an empty buffer.  The optional requestedSize parameter can be used
// to pre-allocate the buffer to a pre-determined size (use this to avoid
// unnecessary re-allocation if you know exactly how many characters the
// buffer will need to hold.
//
Buffer::Buffer(int requestedSize)
{
    Initialize(requestedSize);
}

//
// These are stand-ins for the buffer constructor and destructor so that the
// buffer object can be used in the non-C++ context of the spreadsheet widget.
// Don't call this unless you really know what you're doing.
//
void Buffer::Initialize(int requestedSize)
{
    m_length = 0;
    m_buf = new char[requestedSize + PREFERRED_GAP_SIZE];
    m_gapStart = 0;
    m_gapEnd = requestedSize + PREFERRED_GAP_SIZE;
}
void Buffer::Destroy()
{
    delete [] m_buf;
}

Buffer::~Buffer()
{
    delete [] m_buf;
}

//
// Set the entire contents of the buffer and reallocate it to a good size
// for the new text.
//
void Buffer::SetAll(const char *text)
{
    delete [] m_buf;
    m_length = strlen(text);
    m_buf = new char[m_length + PREFERRED_GAP_SIZE];
    m_gapStart = 0;
    m_gapEnd = PREFERRED_GAP_SIZE;
    memcpy(&m_buf[PREFERRED_GAP_SIZE], text, m_length);
}

//
// Get the entire contents of the buffer.  Caller is responsible for freeing
// the returned text with the C++ delete operator.
//
char *Buffer::GetAll() const
{
    return GetRange(0, m_length);
}

//
// Return a copy of the text between "start" and "end" character positions
// in the buffer.  Positions start at 0, and the range does not include
// the character pointed to by "end".  Caller is responsible for freeing
// the returned text with the C++ delete operator.
//
char *Buffer::GetRange(int start, int end) const
{
    // Make sure start and end are ok, and allocate memory for returned string.
    // If start is bad, return "", if end is bad, adjust it.
    if (start < 0 || start > m_length) {
    	char *empty = new char[1];
	empty[0] = '\0';
        return empty;
    }
    if (end < start) {
    	int temp = start;
    	start = end;
    	end = temp;
    }
    if (end > m_length)
        end = m_length;
    int length = end - start;
    char *text = new char[length+1];
    
    // Copy the text from the buffer to the returned string
    if (end <= m_gapStart) {
        memcpy(text, &m_buf[start], length);
    } else if (start >= m_gapStart) {
        memcpy(text, &m_buf[start+(m_gapEnd-m_gapStart)], length);
    } else {
        int part1Length = m_gapStart - start;
        memcpy(text, &m_buf[start], part1Length);
        memcpy(&text[part1Length], &m_buf[m_gapEnd], length-part1Length);
    }
    text[length] = '\0';
    return text;
}

//
// Return the character at buffer position "pos".  Positions start at 0.
//
inline char Buffer::GetCharacter(int pos) const
{
    if (pos < 0 || pos > m_length)
        return '\0';
    if (pos < m_gapStart)
        return m_buf[pos];
    else
    	return m_buf[pos + m_gapEnd-m_gapStart];
}

//
// Delete the characters between "start" and "end", and insert the
// null-terminated string "text" in their place
//
void Buffer::Replace(int start, int end, const char *text)
{
    Delete(start, end);
    Insert(start, text);
}

//
// Insert text at pos.  pos must be contiguous with the existing text in the
// buffer (i.e. not past the end).
//
void Buffer::Insert(int pos, const char *text)
{
    if (text == NULL)
	return;
    
    // Prepare the buffer to receive the new text.  If the new text fits in
    // the current buffer, just move the gap (if necessary) to where
    // the text should be inserted.  If the new text is too large, reallocate
    // the buffer with a gap large enough to accomodate the new text and a
    // gap size of the existing buffer length
    int length = strlen(text);
    if (length > m_gapEnd - m_gapStart)
    	reallocateBuf(pos, 2*length + m_length);
    else if (pos != m_gapStart)
	moveGap(pos);
    
    // Insert the new text (pos now corresponds to the start of the gap)
    memcpy(&m_buf[pos], text, length);
    m_gapStart += length;
    m_length += length;
}

//
// Removes the contents of the buffer between start and end (and moves the gap
// to the site of the delete).
//
void Buffer::Delete(int start, int end)
{
    // if the gap is not contiguous to the area to remove, move it there
    if (start > m_gapStart)
    	moveGap(start);
    else if (end < m_gapStart)
    	moveGap(end);

    // expand the gap to encompass the deleted characters
    m_gapEnd += end - m_gapStart;
    m_gapStart -= m_gapStart - start;
    
    // update the length
    m_length -= end - start;
}

//
// Append with printf-style formatted string and arguments.  (C++ fans, I
// make no appologies for this.  We've got no string class, we're using C
// strings, might as well do it the C way)
//
void Buffer::AppendF(const char *string, ...)
{
    va_list var;
    va_start (var, string);
    char stringOut[BUF_MAX_APPENDF_LEN+1];
    vsprintf (stringOut, string, var);
    Insert(m_length, stringOut);
}

//
// Shuffle around the contents of the buffer so that the gap starts at pos
//
void Buffer::moveGap(int pos)
{
    int gapLen = m_gapEnd - m_gapStart;
    if (pos > m_gapStart)
    	memmove(&m_buf[m_gapStart], &m_buf[m_gapEnd], pos - m_gapStart);
    else
    	memmove(&m_buf[pos + gapLen], &m_buf[pos], m_gapStart - pos);
    m_gapEnd += pos - m_gapStart;
    m_gapStart += pos - m_gapStart;
}

//
// Reallocate the storage in the buffer to have a gap starting at
// "newGapStart" and a gap size of "newGapLen", preserving the buffer's
// current contents.
//
void Buffer::reallocateBuf(int newGapStart, int newGapLen)
{
    char *newBuf = new char[m_length + newGapLen];
    int newGapEnd = newGapStart + newGapLen;
    if (newGapStart <= m_gapStart) {
	memcpy(newBuf, m_buf, newGapStart);
	memcpy(&newBuf[newGapEnd], &m_buf[newGapStart],
		m_gapStart - newGapStart);
	memcpy(&newBuf[newGapEnd + m_gapStart - newGapStart],
		&m_buf[m_gapEnd], m_length - m_gapStart);
    } else { /* newGapStart > m_gapStart */
	memcpy(newBuf, m_buf, m_gapStart);
	memcpy(&newBuf[m_gapStart], &m_buf[m_gapEnd],
		newGapStart - m_gapStart);
	memcpy(&newBuf[newGapEnd],
		&m_buf[m_gapEnd + newGapStart - m_gapStart],
		m_length - newGapStart);
    }
    delete [] m_buf;
    m_buf = newBuf;
    m_gapStart = newGapStart;
    m_gapEnd = newGapEnd;
}
