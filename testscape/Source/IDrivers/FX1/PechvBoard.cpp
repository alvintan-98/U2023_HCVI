//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "PechvBoard.h"

//---------------------------------------------------------------------------

StiPechvBoard::StiPechvBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiPechvBoard::StiPechvBoard (const StiPechvBoard& source)
{
    *this = source;
}

StiPechvBoard& StiPechvBoard::operator = (const StiPechvBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiPechvBoard::~StiPechvBoard ()
{
}
