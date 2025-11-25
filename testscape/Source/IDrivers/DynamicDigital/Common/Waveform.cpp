#include "Waveform.h"

#pragma warning (disable : 4018)

#define WFVK_INIT	0x494e4954	// "INIT"
#define WFVK_NULL	0x4e554c4c	// "NULL"

Waveform::Waveform ()
{
	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );

	_wfvk = WFVK_NULL;
	_waveform = (unsigned __int16 *)0;
	_width = 0;
	_size = 0;
	_mode = -1;
}

const bool Waveform::Define ( const unsigned __int32 size, const unsigned __int8 width, const int mode )
{
	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );

	if ( _wfvk != WFVK_NULL )
		return false;

	if ( width == 0 )
		return false;

	if ( size == 0 )
		return false;

	if ( mode > WAVEFORM_MODE_MSB || mode < WAVEFORM_MODE_PARALLEL )
		return false;

	_waveform = new unsigned __int16 [size * ( width / 16 + 1 )];

	DDPASSERT ( _waveform, "Waveform memory allocation failed.", WAVELIB );

	_width = width;
	_size = size;
	_mode = mode;
	_wfvk = WFVK_INIT;

	return true;
}

const bool Waveform::Undefine ( void )
{
	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );

	if ( _wfvk != WFVK_INIT )
		return false;

	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );

	delete [] _waveform;

	_wfvk = WFVK_NULL;
	_waveform = (unsigned __int16 *)0;
	_width = 0;
	_size = 0;
	_mode = -1;

	return true;
}

void Waveform::SetData ( const void * data )
{
	unsigned __int32 s;
	const unsigned __int16 * dd = (const unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );

	for ( s = 0; s < _size * d; s++ )
	{												// We would need here a check for parallel mode eventually
		_waveform[s] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( dd[s] & mask ) : dd[s] & 0xffff )
													: ( ( s % d == 0 ) ? ( dd[s] & mask ) : dd[s] & 0xffff );
	}
}

void Waveform::GetData ( void * data ) const
{
	unsigned __int32 s;
	unsigned __int16 * dd = (unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );

	for ( s = 0; s < _size * d; s++ )
	{												// We would need here a check for parallel mode eventually
		dd[s] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( _waveform[s] & mask ) : _waveform[s] & 0xffff )
											 : ( ( s % d == 0 ) ? ( _waveform[s] & mask ) : _waveform[s] & 0xffff );
	}
}

void Waveform::SetDataAt ( const unsigned __int32 offset, const unsigned __int32 size, const void * data )
{
	unsigned __int32 s;
	const unsigned __int16 * dd = (const unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int32 s1 = offset * d;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );
	DDPASSERT ( offset + size < _size, "Required block exceeds waveform size.", WAVELIB )

	for ( s = 0; s < size * d; s++ )
	{												// We would need here a check for parallel mode eventually
		_waveform[s+s1] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( dd[s] & mask ) : dd[s] & 0xffff )
													   : ( ( s % d == 0 ) ? ( dd[s] & mask ) : dd[s] & 0xffff );
	}
}

void Waveform::GetDataAt ( const unsigned __int32 offset, const unsigned __int32 size, void * data ) const
{
	unsigned __int32 s;
	unsigned __int16 * dd = (unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int32 s1 = offset * d;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );
	DDPASSERT ( offset + size < _size, "Required block exceeds waveform size.", WAVELIB )

	for ( s = 0; s < size * d; s++ )
	{												// We would need here a check for parallel mode eventually
		dd[s] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( _waveform[s+s1] & mask ) : _waveform[s+s1] & 0xffff )
											 : ( ( s % d == 0 ) ? ( _waveform[s+s1] & mask ) : _waveform[s+s1] & 0xffff );
	}
}

void Waveform::SetDataAt ( const unsigned __int32 offset, const void * data )
{
	unsigned __int32 s;
	const unsigned __int16 * dd = (const unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int32 s1 = offset * d;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );
	DDPASSERT ( offset < _size, "Required block exceeds waveform size.", WAVELIB )

	for ( s = 0; s < d; s++ )
	{												// We would need here a check for parallel mode eventually
		_waveform[s+s1] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( dd[s] & mask ) : dd[s] & 0xffff )
													   : ( ( s % d == 0 ) ? ( dd[s] & mask ) : dd[s] & 0xffff );
	}
}

void Waveform::GetDataAt ( const unsigned __int32 offset, void * data ) const
{
	unsigned __int32 s;
	unsigned __int16 * dd = (unsigned __int16 *) data;
	unsigned __int16 d = _width / 16 + 1;
	unsigned __int32 s1 = offset * d;
	unsigned __int16 mask = ( _width % 16 + 1 ) << 1 - 1;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );
	DDPASSERT ( offset < _size, "Required block exceeds waveform size.", WAVELIB )

	for ( s = 0; s < d; s++ )
	{												// We would need here a check for parallel mode eventually
		dd[s] = (_mode == WAVEFORM_MODE_LSB) ? ( ( s % d == d - 1) ? ( _waveform[s+s1] & mask ) : _waveform[s+s1] & 0xffff )
											 : ( ( s % d == 0 ) ? ( _waveform[s+s1] & mask ) : _waveform[s+s1] & 0xffff );
	}
}

void Waveform::WriteWaveformAt ( const unsigned __int32 offset, const unsigned __int32 size, const Waveform &wave )
{
	DDPASSERT ( this, "Illegal waveform object.", WAVELIB )
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB )
	DDPASSERT ( wave._mode == _mode, "Different definition of source waveform.", WAVELIB )
	DDPASSERT ( wave._width == _width, "Different definition of source waveform.", WAVELIB )

	wave.GetDataAt ( (unsigned __int32)0, size, (void *)&(_waveform[offset*(_width / 16 + 1)]) );
}

const Waveform Waveform::ReadWaveformAt ( const unsigned __int32 offset, const unsigned __int32 size ) const
{
	Waveform wave;

	DDPASSERT ( this, "Illegal waveform object.", WAVELIB );
	DDPASSERT ( _wfvk == WFVK_INIT, "Waveform is undefined.", WAVELIB )
	DDPASSERT ( _waveform, "Illegal waveform memory block.", WAVELIB );
	DDPASSERT ( offset < _size, "Required block exceeds waveform size.", WAVELIB )

	wave.Define ( size, _width, _mode );
	wave.SetDataAt ( (unsigned __int32)0, size, &(_waveform[offset*(_width / 16 + 1)]) );

	return wave;
}


const Waveform &Waveform::operator = ( const Waveform &wf )
{
	Undefine ();
	Define ( wf._size, wf._width, wf._mode );

	memcpy ( _waveform, wf._waveform, _size*(_width / 16 + 1) );

	return * this;
}

const int Waveform::Mode ( void ) const
{
	return _mode;
}

const __int32 Waveform::Size ( void ) const
{
	return _size;
}

const __int8 Waveform::Width ( void ) const
{
	return _width;
}

#undef WFVK_INIT
#undef WFVK_NULL

