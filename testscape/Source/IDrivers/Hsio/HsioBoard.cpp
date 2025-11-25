//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "HsioBoard.h"

//---------------------------------------------------------------------------

StiHsioBoard::StiHsioBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiHsioBoard::StiHsioBoard (const StiHsioBoard& source)
{
    *this = source;
}

StiHsioBoard& StiHsioBoard::operator = (const StiHsioBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiHsioBoard::~StiHsioBoard ()
{
}
