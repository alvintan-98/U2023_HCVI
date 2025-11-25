#ifndef WAVEFORM_H
#define WAVEFORM_H



#define WaveNameType	2
#define WaveNameType_c	3

enum
{
	WAVEFORM_MODE_PARALLEL = 0,
	WAVEFORM_MODE_LSB,
	WAVEFORM_MODE_MSB
};

// class Waveform
// {
// public:
// 	Waveform ();
// 
// 	const BOOL Define ( const unsigned __int32 size, const unsigned __int8 width, const int mode );	// Defines a new waveform
// 	const BOOL Undefine ( void );																	// Destroys a waveform
// 	
// 	void SetData ( const void * data );
// 	void GetData ( void * data ) const;
// 
// 	void SetDataAt ( const unsigned __int32 offset, const unsigned __int32 size, const void * data );
// 	void GetDataAt ( const unsigned __int32 offset, const unsigned __int32 size, void * data ) const;
// 
// 	void SetDataAt ( const unsigned __int32 offset, const void * data );
// 	void GetDataAt ( const unsigned __int32 offset, void * data ) const;
// 
// 	const Waveform ReadWaveformAt ( const unsigned __int32 offset, const unsigned __int32 size ) const;
// 	void WriteWaveformAt ( const unsigned __int32 offset, const unsigned __int32 size, const Waveform &wave );
// 
// 	const Waveform &operator = ( const Waveform &wf );
// 
// 	const int Mode ( void ) const;
// 	const __int32 Size ( void ) const;
// 	const __int8 Width ( void ) const;
// 
// //protected:
// //	void Mode ( const int state );
// //
// //	void Size ( const __int8 width, const __int32 size );
// //	const __int32 SizeOf ( void );
// //
// 	
// private:
// 	unsigned __int32	_wfvk;
// 
// 	unsigned __int16 *	_waveform;
// 	unsigned __int8		_width;
// 	unsigned __int32	_size;
// 	__int8				_mode;
// };

#endif //WAVEFORM_H

