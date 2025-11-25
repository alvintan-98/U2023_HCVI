//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "PecfxBoard.h"

//---------------------------------------------------------------------------

StiPecfxBoard::StiPecfxBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiPecfxBoard::StiPecfxBoard (const StiPecfxBoard& source)
{
    *this = source;
}

StiPecfxBoard& StiPecfxBoard::operator = (const StiPecfxBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiPecfxBoard::~StiPecfxBoard ()
{
}
