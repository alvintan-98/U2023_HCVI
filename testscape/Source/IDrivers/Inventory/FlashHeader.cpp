//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxes and test head boards.
//---------------------------------------------------------------------------

#include "FlashHeader.h"
#include <string.h>                     // for strncpy

#define FLASH_VERSION 1

StiHeaderCore::StiHeaderCore ()
{
    Init();
}

StiHeaderCore::StiHeaderCore (const StiHeaderCore& source)
{
    *this = source;
}

StiHeaderCore& StiHeaderCore::operator = (const StiHeaderCore& source)
{
    memcpy (this, &source, sizeof(*this));
    return *this;
}

StiHeaderCore::~StiHeaderCore ()
{
}

void StiHeaderCore::Init()
{
    memset (this, 0, sizeof(*this));
    //memcpy (m_key, "STEPTECH", STRINGSIZE);
    memcpy (m_key, "LTXC    ", STRINGSIZE);
    memcpy (m_serialNumber, "00000000", STRINGSIZE);
    memcpy (m_partNumber, "000-0000", STRINGSIZE);
    memcpy (m_boardVersion, "00", VERSIONSIZE);
    memcpy (m_boardRevision, "00", VERSIONSIZE);
    m_format = 0x0100;
}

BOOL StiHeaderCore::operator == (const StiHeaderCore& source)
{
    return ! memcmp (this, &source, sizeof(*this) - sizeof(int));
}

BOOL StiHeaderCore::operator != (const StiHeaderCore& source)
{
    return memcmp (this, &source, sizeof(*this) - sizeof(int));
}

//IMPLEMENT_SERIAL (StiHeaderCore, CObject, 0x0001)
void StiHeaderCore::Serialize(CArchive& ar)
{
    char* position = (char*) this;
    size_t size = sizeof(*this);
	if (ar.IsStoring())
	{
        for (size_t i = 0 ; i < size ; i++)
            ar << *position++;
	}
	else
	{
        for (size_t i = 0 ; i < size ; i++)
            ar >> *position++;
    }
}

void StiHeaderCore::_SetValue(char *s, const char *d, size_t n)
{
    size_t size = 0;
    while (size < n)
    {
        if (d[size] == '\0') break;
        size++;
    }
    if (size < n) memset(s + size, '\0', n - size);
    memcpy(s, d, size);
}

void StiFlashHeader::Init ()
{
    m_core.Init();
    memset (m_ioArray, 0, sizeof(m_ioArray));
}

StiFlashHeader::StiFlashHeader ()
{
    Init();
}

StiFlashHeader::StiFlashHeader (const StiFlashHeader& source)
{
    *this = source;
}

StiFlashHeader& StiFlashHeader::operator = (const StiFlashHeader& source)
{
    memcpy (this, &source, sizeof(*this));
    return *this;
}

StiFlashHeader::~StiFlashHeader ()
{
}

BOOL StiFlashHeader::operator == (const StiFlashHeader& source)
{
    return m_core == source.m_core;
}

BOOL StiFlashHeader::operator != (const StiFlashHeader& source)
{
    return m_core != source.m_core;
}

//IMPLEMENT_SERIAL (StiFlashHeader, CObject, 0x0001)
void StiFlashHeader::Serialize(CArchive& ar)
{
    m_core.Serialize(ar);
}

void StiFlashHeader::DoEndianTranslation()
{
#ifndef WIN32

	unsigned short *pageArray;
	unsigned int index;
	pageArray=(STEPREG*) this;

    for(index = 1 ; index < sizeof(StiHeaderCore) / sizeof(STEPREG);index++)
	{
		*(pageArray+index) = (((*(pageArray+index) & 0xff) << 8) | (*(pageArray+index) & 0xff00) >>8);
	}
#endif
}

