/*
 * implementation of bit fields for pin resource identification
 * BB 4/2003
 *
 * THis file contains method bodies for ev_PinResourceFlags and ev_PecResourceFlags
 */


#include <ev_PinResourceFlags.hxx>


/* ***************************************************************************** */

EV_PinResourceFlags::
EV_PinResourceFlags ()
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] = 0;
}

EV_PinResourceFlags::
EV_PinResourceFlags (const EV_PinResourceFlags &other)
{
    *this = other;
}

EV_PinResourceFlags::
~EV_PinResourceFlags ()
{
}

EV_PinResourceFlags &EV_PinResourceFlags::
operator = (const EV_PinResourceFlags &other)
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] = other.Bits[ii];
    return *this;
}

EV_PinResourceFlags &EV_PinResourceFlags::
operator |= (const EV_PinResourceFlags &other)
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] |= other.Bits[ii];
    return *this;
}

EV_PinResourceFlags &EV_PinResourceFlags::
operator &= (const EV_PinResourceFlags &other)
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] &= other.Bits[ii];
    return *this;
}

boolean EV_PinResourceFlags::
operator == (const EV_PinResourceFlags &other) const
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	if (Bits[ii] != other.Bits[ii])
	    return FALSE;
    return TRUE;
}

boolean EV_PinResourceFlags::
operator != (const EV_PinResourceFlags &other) const
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	if (Bits[ii] != other.Bits[ii])
	    return TRUE;
    return FALSE;
}

int &EV_PinResourceFlags::
operator [] (int index)
{
    if ((index > 0) && (index < EV_PIN_MAX_RESOURCE_TYPE))
	return *((int *) &Bits[index]);
    return *((int *) &Bits[0]);
}

void EV_PinResourceFlags::
SetBit (int bit)
{
    if ((bit >= 0) && (bit < EV_PIN_MAX_RESOURCE_TYPE))
	Bits[bit >> 5] |= (1 << (bit & 0x1F));
}

void EV_PinResourceFlags::
ResetBit (int bit)
{
    if ((bit >= 0) && (bit < EV_PIN_MAX_RESOURCE_TYPE))
	Bits[bit >> 5] &= (~(1 << (bit & 0x1F)));
}

boolean EV_PinResourceFlags::
TestBit (int bit) const
{
    if ((bit >= 0) && (bit < EV_PIN_MAX_RESOURCE_TYPE))
    	if (Bits[bit >> 5] & (1 << (bit & 0x1F)))
	    return TRUE;
    return FALSE;
}

EV_PinResourceFlags::
operator int * () const
{
    return (int *) Bits;
}

boolean EV_PinResourceFlags::
IsClear () const
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	if (Bits[ii] != 0)
	    return FALSE;
    return TRUE;
}

void EV_PinResourceFlags::
SetAll ( )
{
    for (int ii = 0; ii < EV_PIN_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] = 0xFFFFFFFF;
}

/* ***************************************************************************** */

EV_PecResourceFlags::
EV_PecResourceFlags ()
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] = 0;
}

EV_PecResourceFlags::
EV_PecResourceFlags (const EV_PecResourceFlags &other)
{
    *this = other;
}

EV_PecResourceFlags::
~EV_PecResourceFlags ()
{
}

EV_PecResourceFlags &EV_PecResourceFlags::
operator = (const EV_PecResourceFlags &other)
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] = other.Bits[ii];
    return *this;
}

EV_PecResourceFlags &EV_PecResourceFlags::
operator |= (const EV_PecResourceFlags &other)
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] |= other.Bits[ii];
    return *this;
}

EV_PecResourceFlags &EV_PecResourceFlags::
operator &= (const EV_PecResourceFlags &other)
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	Bits[ii] &= other.Bits[ii];
    return *this;
}

boolean EV_PecResourceFlags::
operator == (const EV_PecResourceFlags &other) const
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	if (Bits[ii] != other.Bits[ii])
	    return FALSE;
    return TRUE;
}

boolean EV_PecResourceFlags::
operator != (const EV_PecResourceFlags &other) const
{
    for (int ii = 0; ii < EV_PEC_MAX_RESOURCE_LENGTH; ii++)
	if (Bits[ii] != other.Bits[ii])
	    return TRUE;
    return FALSE;
}

int &EV_PecResourceFlags::
operator [] (int index)
{
    if ((index > 0) && (index < EV_PEC_MAX_RESOURCE_TYPE))
	return *((int *) &Bits[index]);
    return *((int *) &Bits[0]);
}


EV_PecResourceFlags::
operator int * () const
{
    return (int *) Bits;
}

EV_PinResourceFlagArray::EV_PinResourceFlagArray (int step_size)
  : IntArray (BASE_SHARED_SHMINFO, 0, step_size * EV_PIN_MAX_RESOURCE_LENGTH)	
{ }

EV_PecResourceFlagArray::EV_PecResourceFlagArray (int step_size)
  : IntArray (BASE_SHARED_SHMINFO, 0, step_size * EV_PIN_MAX_RESOURCE_LENGTH)	
{ }
