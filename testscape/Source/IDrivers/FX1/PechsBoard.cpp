//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "PechsBoard.h"

//---------------------------------------------------------------------------

StiPechsBoard::StiPechsBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiPechsBoard::StiPechsBoard (const StiPechsBoard& source)
{
    *this = source;
}

StiPechsBoard& StiPechsBoard::operator = (const StiPechsBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiPechsBoard::~StiPechsBoard ()
{
}
