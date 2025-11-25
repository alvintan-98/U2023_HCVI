/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//--------------------------------------------------------------------------
// Edit Buffer
//
//--------------------------------------------------------------------------


#include "stdafx.h"
#include "EditBuffer.h"

StiEditBuffer::StiEditBuffer()
{
    m_bufferFileMap = NULL;
    m_bufferMMFView = NULL;
    m_allocationSize= 0;
    m_extensionSize = 4096;
}         

StiEditBuffer::~StiEditBuffer() 
{
    DeAllocate();
}

BOOL StiEditBuffer::Allocate (UINT size)
{
    if (m_bufferFileMap)
        DeAllocate();

    size += m_extensionSize;

    m_bufferFileMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, size, NULL);
    m_bufferMMFView = MapViewOfFile(m_bufferFileMap, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, 0);
    if (m_bufferFileMap == NULL || m_bufferMMFView == NULL)
        return FALSE;
    m_allocationSize = size;

    return TRUE;
}

BOOL StiEditBuffer::DeAllocate ()
{
    BOOL success = (m_bufferMMFView != NULL);
    if (m_bufferMMFView)
        UnmapViewOfFile(m_bufferMMFView);
    if (m_bufferFileMap)
        CloseHandle(m_bufferFileMap);
    m_bufferFileMap = NULL;
    m_bufferMMFView = NULL;
    return success;
}

BOOL StiEditBuffer::ReadFile (const char* fileName, UINT extensionSize)
{
    BOOL success = FALSE;
    if (GetFileAttributes(fileName) != 0xFFFFFFFF)
    {
        SetFileName(fileName);
        if (extensionSize)
            SetExtensionSize (extensionSize);

        CFile editFile(fileName, CFile::modeRead | CFile::shareDenyNone | CFile::typeBinary);
        DWORD fileLength = (DWORD) editFile.GetLength();
        if (Allocate (fileLength + extensionSize))
        {
            editFile.Read(m_bufferMMFView, fileLength);
            m_fileSize = fileLength;
            success = TRUE;
        }
    }
    return success;
}

BOOL StiEditBuffer::WriteFile (const char* fileName)
{
    BOOL success = FALSE;
    if (fileName)
        SetFileName(fileName);

    CFile editFile(GetFileName(),
		    CFile::modeWrite | CFile::modeCreate);
    DWORD fileLength = GetLength();
    editFile.Write(m_bufferMMFView, fileLength);
    success = TRUE;
    return success;
}

BOOL StiEditBuffer::InsertAt (UINT position, const char* string)
{
    BOOL success = FALSE;
    int length = strlen(string);
    if (InsertAt(position, length))
    {
        char* copyTo = (char*) m_bufferMMFView + position;
        memcpy (copyTo, string, length);
        success = TRUE;
    }
    return success;
}

BOOL StiEditBuffer::InsertAt (UINT position, int length)
{
    BOOL success = FALSE;
    int slack = m_allocationSize - m_fileSize;
    if (position <= m_fileSize && length < slack)
    {
        int moveSize = m_fileSize - position;
        char* moveFrom = (char*) m_bufferMMFView + position;
        if (moveSize > 0)
        {
            char* moveTo   = (char*) m_bufferMMFView + position + length;
            memmove(moveTo, moveFrom, moveSize); 
        }
        m_fileSize += length;
        memset (moveFrom, 0, length);
        success = TRUE;
    }
    return success;
}

BOOL StiEditBuffer::ReplaceAt(UINT position, const char* string)
{
    BOOL success = FALSE;
    int length = strlen(string);
    if (position + length < m_fileSize)
    {
        char* copyTo = (char*) m_bufferMMFView + position;
        memcpy (copyTo, string, length);
        success = TRUE;
    }
    return success;
}

BOOL StiEditBuffer::RemoveAt (UINT position, int length)
{
    BOOL success = FALSE;
    if (position + length < m_fileSize)
    {
        char* moveTo   = (char*) m_bufferMMFView + position;
        char* moveFrom = (char*) m_bufferMMFView + position + length;
        int moveSize = m_fileSize - position - length;
        memmove (moveTo, moveFrom, moveSize);
        m_fileSize -= length;
        success = TRUE;
    }
    return success;
}

BOOL StiEditBuffer::RemoveLineContaining (const CString& uniqueString, int startingPoint, int endingPoint)
{
    BOOL success = FALSE;
    int startPosition = FindStringNoCase(uniqueString, startingPoint);
    if (endingPoint == -1)
        endingPoint = GetLength();
    if (startPosition != -1 && startPosition >= startingPoint && startPosition <= endingPoint)
    {
        startPosition = ReverseFind('\n', startPosition) + 1;
        int endPosition = Find('\n', startPosition);
        if (endPosition != -1 && (endPosition - startPosition > 0))
        {
            endPosition++;
            RemoveAt(startPosition, endPosition - startPosition);
            success = TRUE;
        }
    }
    return success;
}

int StiEditBuffer::Find (const char letter, int startingPoint)
{
    int length = 1;
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + startingPoint;
        if (searchSize > 0)
            for (int i = startingPoint ; i < searchSize ; i++)
            {
                if (*searchStart++ == letter)
                    return i;
            }
    }
    return -1;
}

int StiEditBuffer::ReverseFind (const char letter, int startingPoint)
{
    int length = 1;
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + m_fileSize - length;
        if (startingPoint)
        {
            searchStart = (char*) m_bufferMMFView + startingPoint;
            searchSize = startingPoint;
        }
        if (searchSize > 0)
            for (int i = searchSize ; i >= 0 ; i--)
            {
                if (*searchStart-- == letter)
                    return i;
            }
    }
    return -1;
}

int StiEditBuffer::FindString (const char* string, int startingPoint)
{
    int length = strlen(string);
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + startingPoint;
        if (searchSize > 0)
            for (int i = startingPoint ; i < searchSize ; i++)
            {
                if (strncmp(searchStart++, string, length) == 0)
                    return i;
            }
    }
    return -1;
}

int StiEditBuffer::FindStringNoCase (const char* string, int startingPoint)
{
    int length = strlen(string);
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + startingPoint;
        if (searchSize > 0)
            for (int i = startingPoint ; i < searchSize ; i++)
            {
                if (_strnicmp(searchStart++, string, length) == 0)
                    return i;
            }
    }
    return -1;
}

int StiEditBuffer::ReverseFindString (const char* string, int startingPoint)
{
    int length = strlen(string);
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + m_fileSize - length;
        if (startingPoint)
        {
            searchStart = (char*) m_bufferMMFView + startingPoint;
            searchSize = startingPoint;
        }
        if (searchSize > 0)
            for (int i = searchSize ; i >= 0 ; i--)
            {
                if (strncmp(searchStart--, string, length) == 0)
                    return i;
            }
    }
    return -1;
}

int StiEditBuffer::ReverseFindStringNoCase (const char* string, int startingPoint)
{
    int length = strlen(string);
    int searchSize = m_fileSize - length;
    if (startingPoint < 0)
        startingPoint = 0;
    if (startingPoint <= searchSize)
    {
        char* searchStart = (char*) m_bufferMMFView + m_fileSize - length;
        if (startingPoint)
        {
            searchStart = (char*) m_bufferMMFView + startingPoint;
            searchSize = startingPoint;
        }
        if (searchSize > 0)
            for (int i = searchSize ; i >= 0 ; i--)
            {
                if (_strnicmp(searchStart--, string, length) == 0)
                    return i;
            }
    }
    return -1;
}

CString StiEditBuffer::GetLine(int * pos)
{
	BOOL success = FALSE;
	CString  line;
	int startPosition;
	int inPos = *pos;
	int len = GetLength();
	if (inPos != -1 && inPos <= len)
	{
		startPosition = ReverseFind('\n', *pos) + 1;
		int endPosition = Find('\n', startPosition);
		if (endPosition != -1 && (endPosition - startPosition > 0))
		{ 
			char* buffer = (char*) m_bufferMMFView + startPosition;
			line = "";
			int cnt = 0;
			for (int i = startPosition ; i < endPosition ; i++)
			{
				line += buffer[cnt++];             
			}
			
			endPosition++;
			*pos = endPosition;
		}
	}
	return line;
}

BOOL StiEditBuffer::RemoveLineAt (int * pos)
{
    BOOL success = FALSE;
	int position = *pos;
    if (position != -1 && position <= GetLength())
    {
        int startPosition = ReverseFind('\n', position) + 1;
        int endPosition = Find('\n', startPosition);
        if (endPosition != -1 && (endPosition - startPosition > 0))
        {
            endPosition++;
            RemoveAt(startPosition, endPosition - startPosition);
            success = TRUE;
        }
		*pos = startPosition;
    } 
    return success;
}

BOOL StiEditBuffer::ReplaceLineAt (CString line,int * pos)
{
    BOOL success = FALSE;
	success = RemoveLineAt (pos);
	int position = *pos;
	success =InsertAt(position,line);
	*pos = position + line.GetLength();
    return success;
}