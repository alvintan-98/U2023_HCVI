//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "PecUnknownBoard.h"

//---------------------------------------------------------------------------

StiPecUnknownBoard::StiPecUnknownBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiPecUnknownBoard::StiPecUnknownBoard (const StiPecUnknownBoard& source)
{
    *this = source;
}

StiPecUnknownBoard& StiPecUnknownBoard::operator = (const StiPecUnknownBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiPecUnknownBoard::~StiPecUnknownBoard ()
{
}
