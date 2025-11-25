//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "PechdBoard.h"

//---------------------------------------------------------------------------

StiPechdBoard::StiPechdBoard ()
{
    m_enabled = FALSE;
    m_virtualSlot = -1;
}

StiPechdBoard::StiPechdBoard (const StiPechdBoard& source)
{
    *this = source;
}

StiPechdBoard& StiPechdBoard::operator = (const StiPechdBoard& source)
{
    m_enabled = source.m_enabled;
    m_virtualSlot = source.m_virtualSlot;
    return *this;
}

StiPechdBoard::~StiPechdBoard ()
{
}
