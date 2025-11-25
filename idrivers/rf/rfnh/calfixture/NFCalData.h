#if _MSC_VER > 1000
#pragma once
#endif
#ifndef _NFCALIBRATION_H_INCLUDED
#define _NFCALIBRATION_H_INCLUDED

#include "InventoryEntry.h"
#include <vector>
using std::vector;
using std::pair;

class CArchive;

class INVENTORY_API CFreqEnrPair : public pair<double, double>
{
public:
	CFreqEnrPair( const CFreqEnrPair &x );
	CFreqEnrPair( double f = 0, double enr = 0 ) : pair<double, double>(f, enr) {}
	~CFreqEnrPair() {}

	CFreqEnrPair& operator=( const CFreqEnrPair &x );
	void SetFreq( double f ) { first = f; }
	void SetENR( double enr ) { second = enr; }
	double GetFreq() const { return first; }
	double GetENR() const { return second; }
	void Serialize( CArchive &ar );
};


class INVENTORY_API CPortNFCalValue : public CFreqEnrPair
{
public:
	static const unsigned char m_iSz = 5;

	CPortNFCalValue( const CPortNFCalValue &x );
	CPortNFCalValue( double f = 0, double enr = 0, const double pData[] = 0, unsigned int sz = 0 );
	~CPortNFCalValue() {}

	CPortNFCalValue& operator=( const CPortNFCalValue &x );
	bool operator==( const CPortNFCalValue &x ) const;
	const double* GetData() const {return m_dData;}
	void SetPcold( double Pc ) { m_dData[0] = Pc; }	// set power of cold std measured with this port
	double GetPcold() const { return m_dData[0]; }	// get power of cold std measured with this port
	void SetPhot( double Ph ) { m_dData[1] = Ph; }	// set power of hot std measured with this port
	double GetPhot() const { return m_dData[1]; }	// get power of hot std measured with this port
	void SetF( double nf ) { m_dData[2] = nf; }	// set noise factor, linear
	double GetF() const { return m_dData[2]; }	// get noise factor, linear
	void SetA( double A1 ) { m_dData[3] = A1; }
	double GetA() const { return m_dData[3]; }
	void SetB( double B1 ) { m_dData[4] = B1; }
	double GetB() const { return m_dData[4]; }
	void Serialize( CArchive &ar );

private:
	double m_dData[m_iSz];
		// power of cold standard noise source measured with this port, W
		// power of hot standard noise source measured with this port, W
		// noise factor of this port, linear value
	// inherited from CFreqEnrPair are:
	// f - frequency all this data relevant to, Hz
	// enr - excess noise ratio (ENR) of this port as noise source, linear value
};

///////////////////////////////////////////////////////////////
//
//	New Noise Measurement inspired by work done for DragonRF
//
///////////////////////////////////////////////////////////////
//

class INVENTORY_API CPortNewNFCalValue : public CFreqEnrPair
{
public:
	static const unsigned char m_iSz = 7;

	CPortNewNFCalValue( const CPortNewNFCalValue &x );
	CPortNewNFCalValue( double f = 0, double enr = 0, const double pData[] = 0, unsigned int sz = 0 );
	~CPortNewNFCalValue() {}

	CPortNewNFCalValue& operator=( const CPortNewNFCalValue &x );
	bool	operator==( const CPortNewNFCalValue &x ) const;

	const double *GetData() const {return m_dData;}

	void	SetEnrPortDb( double enr )				{ m_dData[0] = enr;  }		//	EnrPortdB
	double	GetEnrPortDb( void ) const				{ return m_dData[0]; }

	void	SetSourceCold( double cold ) 			{ m_dData[1] = cold;  }		//	SourceCold
	double	GetSourceCold( void ) const 			{ return m_dData[1]; }	

	void	SetSourceHot( double hot ) 				{ m_dData[2] = hot;  }		//	SourceHot
	double	GetSourceHot( void ) const 				{ return m_dData[2]; }

	void	SetRxNoiseColdPower( double pwr ) 		{ m_dData[3] = pwr;  }		//	RxNoiseColdPower
	double	GetRxNoiseColdPower( void ) const 		{ return m_dData[3]; }

	void	SetReceiverGainBandwidth( double gain )	 { m_dData[4] = gain; }		//	ReceiverGainBandwidth
	double	GetReceiverGainBandwidth( void ) const	 { return m_dData[4]; }

	void	SetRxYcal( double ycal )				 { m_dData[5] = ycal; }		//	RxYcal
	double	GetRxYcal( void ) const					 { return m_dData[5]; }

	void	SetNFSysDb( double nfsys )				 { m_dData[6] = nfsys; }	//	NFSysdB
	double	GetNFSysDb( void ) const				 { return m_dData[6];  }

	void	Serialize( CArchive &ar );

private:

	double	m_dData[ m_iSz ];

		//	Source cal factors
		//		EnrPortdB
		//		SourceCold
		//		SourceHot

		//	Measure cal factors
		//		RxNoiseColdPower
		//		ReceiverGainBandwidth	//	equivalent to RxNoiseHotPower
		//		RxYcal
		//		NFSysdB

		// inherited from CFreqEnrPair are:
		// 		f	- frequency all this data relevant to, Hz
		// 		enr - excess noise ratio (ENR) of this port as noise source, linear value
};


template<class Tarr> inline
void find_span_by_freq( const Tarr& arr, double freq, unsigned int &a, unsigned int &b )
{
	a = 0;	b = 0;

	if ( arr.size() < 1 )
		return;

	b = arr.size() - 1;
	unsigned int c;

	if ( arr[a].GetFreq() >= freq ) {
		b = a;
	} else if ( arr[b].GetFreq() <= freq ) {
		a = b;
	} else {
		while ( b - a > 1 )
		{
			c = (a+b)/2;

			if ( arr[c].GetFreq() > freq ) {
				b = c;
			} else if ( arr[c].GetFreq() < freq ) {
				a = c;
			} else {
				a = b = c;
				return;
			}
		}
	}
}

#include <list>
typedef std::list<double> LstDbl;
#if defined(WIN32)
#pragma warning( disable:4251 )
#endif

class INVENTORY_API CPortNFCalTable : public vector<CPortNFCalValue>
{
public:
	CPortNFCalTable() {}
	CPortNFCalTable( const CPortNFCalTable &x ) : vector<CPortNFCalValue>(x) {}
	virtual ~CPortNFCalTable() {}

	CPortNFCalTable& operator=( const CPortNFCalTable &x ) { vector<CPortNFCalValue>::operator=(x); return *this; }

	void AddValue( const CPortNFCalValue &x );
	void GetAllFreqs( LstDbl &lstFreq ) const;
	const CPortNFCalValue* GetCalValByFreq( double freq ) const;
	void Serialize( CArchive &ar );
};

typedef CPortNFCalTable::iterator pPortNFCalValue;
typedef CPortNFCalTable::const_iterator cpPortNFCalValue;

class CStdioFile;

class CPortsNFCalData : public vector<CPortNFCalTable>
{
	typedef enum eFields {fFreq, fPort, fPcold, fPhot, fNFsys, fENR, fTermination} eFields;
	static char m_strSectionID[];
	struct sDataField {
		const char	*name;
		int 		width;
	} m_DataFields[fTermination];


public:
	CPortsNFCalData();
	CPortsNFCalData( const CPortsNFCalData &x ) : vector<CPortNFCalTable>(x) {}
	virtual ~CPortsNFCalData() {}

	CPortsNFCalData& operator=( const CPortsNFCalData &x ) { vector<CPortNFCalTable>::operator=(x); return *this; }

	void AddValue( const CPortNFCalTable &x );
	bool Save( CStdioFile &file ) const;
	bool Load( CStdioFile &file );
	void Serialize( CArchive &ar );
};

typedef CPortsNFCalData::iterator pPortNFCalTable;
typedef CPortsNFCalData::const_iterator cpPortNFCalTable;


///////////////////////////////////////////////////////////////
//
//	New Noise Measurement inspired by work done for DragonRF
//
///////////////////////////////////////////////////////////////
//

class INVENTORY_API CPortNewNFCalTable : public vector<CPortNewNFCalValue>
{
public:
	CPortNewNFCalTable() {}
	CPortNewNFCalTable( const CPortNewNFCalTable &x ) : vector<CPortNewNFCalValue>(x) {}
	virtual ~CPortNewNFCalTable() {}

	CPortNewNFCalTable& operator=( const CPortNewNFCalTable &x ) { vector<CPortNewNFCalValue>::operator=(x); return *this; }

	void						AddValue		( const CPortNewNFCalValue &x );
	void						GetAllFreqs		( LstDbl &lstFreq ) const;
	const	CPortNewNFCalValue *GetCalValByFreq	( double freq ) const;
	void						Serialize		( CArchive &ar );
};

typedef CPortNewNFCalTable::iterator		pPortNewNFCalValue;
typedef CPortNewNFCalTable::const_iterator	cpPortNewNFCalValue;

class CPortsNewNFCalData : public vector<CPortNewNFCalTable>
{
	typedef enum	eFields{ fFreq, fPort, fEnrDb, fDsa, fEnrRx, fCold, fGBw, fYcal, fNFsys, fTermination } eFields;
	static	char	m_strSectionID[];

	struct	sDataField 
			{
				const char	*name;
				int		width;
			} m_DataFields[ fTermination ];


public:
	CPortsNewNFCalData();
	CPortsNewNFCalData( const CPortsNewNFCalData &x ) : vector<CPortNewNFCalTable>(x) {}
	virtual ~CPortsNewNFCalData() {}

	CPortsNewNFCalData& operator=( const CPortsNewNFCalData &x ) { vector<CPortNewNFCalTable>::operator=(x); return *this; }

	void	AddValue( const CPortNewNFCalTable &x );
	bool	Save( CStdioFile &file ) const;
	bool	Load( CStdioFile &file );
	void	Serialize( CArchive &ar );
};

typedef CPortsNewNFCalData::iterator		pPortNewNFCalTable;
typedef CPortsNewNFCalData::const_iterator	cpPortNewNFCalTable;

#endif // _NFCALIBRATION_H_INCLUDED
