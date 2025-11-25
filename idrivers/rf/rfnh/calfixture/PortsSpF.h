#pragma once
#include <utility>
#include <string>
#include <map>
#include "CComplex.h"

typedef unsigned short SpIndex;

// N-port network S-parameters.
// Map key is s-parameter index, e.g. 1 for 1-port network; 11, 12, 21, 22 for 2-port, etc.
class CSp : public std::map<SpIndex, CComplex>
{
public:
	CSp() {}
	CSp( const CSp& x ) : std::map<SpIndex, CComplex>(x) {}
	virtual ~CSp() {}
	CSp& operator=( const CSp& x ) { std::map<SpIndex, CComplex>::operator=( x ); return *this; }

	void Set( SpIndex i, const CComplex &x );
	const CComplex& Get( SpIndex i ) const;
    CSp& ReversePorts();

    static CSp InterpolatePolar( const CSp& a, const CSp& b, double f1, double f2, double freq );   
};




// class template to add frequency dimension to class T
template <class T> class TFreq : public T
{
	double	m_dFreq;

public:
	TFreq() : m_dFreq(0) {}
	TFreq( double F, const T& x ) : T(x), m_dFreq(F) {}
	TFreq( const TFreq& x ) : T(x), m_dFreq(x.m_dFreq) {}
	virtual ~TFreq() {}
	TFreq& operator=( const TFreq& x )
	{
		T::operator=( x );
		m_dFreq = x.m_dFreq;
		return *this;
	}

	double GetFreq() const {return m_dFreq;}
	void SetFreq( double f ) {m_dFreq = f;}
};




#include <vector>
using std::vector;




// Class template, array of class T over frequency. Uses previous template to add frequency dimension to class T.
// Features GetValue methods to return class T value for requested frequency. Calls to T::InterpolatePolar
// if requested frequency is not exactly equal to any of the array points.
template <class T> class TFreqArr : public vector< TFreq<T> >
{
public:
	typedef TFreq<T> value_type;	// add frequency dimension to class T

	TFreqArr() {}
	TFreqArr( const TFreqArr &x ) : vector< TFreq<T> >(x) {}
	virtual ~TFreqArr() {}
	TFreqArr& operator=( const TFreqArr &x )
	{
		vector< TFreq<T> >::operator=(x);
		return *this;
	}

	void push_back( double freq, const T &x )
	{
		vector< TFreq<T> >::push_back( TFreq<T>(freq, x) );
	}

	void push_back( const TFreq<T> &x )
	{
		vector< TFreq<T> >::push_back( x );
	}

	void GetValue( double freq, T &x ) const
	{
		unsigned int a, b;

		find_span_by_freq( *this, freq, a, b );

		const value_type	&x1 = (*this)[a],
							&x2 = (*this)[b];
		
		if ( x1.GetFreq() == x2.GetFreq() )
			x = x1;
		else
		{
            x = T::InterpolatePolar( x1, x2, x1.GetFreq(),  x2.GetFreq(), freq );
		}
	}
	T GetValue( double freq ) const
	{
		unsigned int a, b;

		find_span_by_freq( *this, freq, a, b );

		const value_type	&x1 = (*this)[a],
							&x2 = (*this)[b];

		if ( x1.GetFreq() == x2.GetFreq() )
			return x1;
		else
		{
            return T::InterpolatePolar( x1, x2, x1.GetFreq(), x2.GetFreq(), freq );
        }
#if 0
	printf("x1.GetFreq(): %e\tx1.GetFreq(): %e\tfreq:\t %e\n",x1.GetFreq(),x2.GetFreq(),freq);
#endif

    }
};




class CRFPower
{
	double m_dVal;
public:
	CRFPower() : m_dVal(0) {}
	CRFPower( double x ) : m_dVal(x) {}
	virtual ~CRFPower() {}

	CRFPower& operator=( const CRFPower& x ) {m_dVal = x.m_dVal; return *this;}
	CRFPower& operator=( double x ) {m_dVal = x; return *this;}
	operator double() const {return m_dVal;}
	double GetValue() const {return m_dVal;}
};




typedef unsigned short PortNumber;	// 0-based port number, equivalent of RF16_PORT enum in IDrivers

class CNetworkPorts : public vector<PortNumber>
{
public:
	CNetworkPorts() {}
	CNetworkPorts( const CNetworkPorts &x ) : vector<PortNumber>(x) {}
	virtual ~CNetworkPorts() {}

	CNetworkPorts& operator=( const CNetworkPorts &x ) {vector<PortNumber>::operator=(x); return *this;}
	bool operator<( const CNetworkPorts &x ) const;
	operator std::string() const;
	bool FindPort( PortNumber p ) const;
    bool FindPortPair( PortNumber p1, PortNumber p2 ) const;
};




class COneNetworkPort : public CNetworkPorts
{
public:
	COneNetworkPort( PortNumber a );
	~COneNetworkPort() {}

	COneNetworkPort& operator=( const COneNetworkPort &x ) {CNetworkPorts::operator=(x); return *this;}
};




class CTwoNetworkPorts : public CNetworkPorts
{
public:
	CTwoNetworkPorts( PortNumber a, PortNumber b );
	~CTwoNetworkPorts() {}

	CTwoNetworkPorts& operator=( const CTwoNetworkPorts &x ) {CNetworkPorts::operator=(x); return *this;}
};




typedef TFreqArr<CSp> CSpFarr;


class CPortsSpArr : public std::map<CNetworkPorts, CSpFarr>
{
public:
	CPortsSpArr() {}
	CPortsSpArr( const CPortsSpArr &x ) : std::map<CNetworkPorts, CSpFarr>(x) {}
	virtual ~CPortsSpArr() {}
	CPortsSpArr& operator=( const CPortsSpArr &x ) {std::map<CNetworkPorts, CSpFarr>::operator=(x); return *this;}

	CPortsSpArr::const_iterator FindPort( PortNumber port ) const;
    CPortsSpArr::const_iterator FindPortPair( PortNumber p1, PortNumber p2 ) const;
	void AddPortsSp( const CNetworkPorts &ports, const CSpFarr& pspf );
	CSpFarr GetSpArr( PortNumber port ) const;
    CSpFarr GetSpArr( PortNumber p1, PortNumber p2 ) const;
	/*void GetSp( PortNumber port, double freq, CSp &sp ) const;
	CSp GetSp( PortNumber port, double freq ) const;*/
};




class CPortState
{
	unsigned short m_uState;
public:
	CPortState( unsigned short x ) : m_uState(x) {}
	virtual ~CPortState() {}

	operator unsigned short() const {return m_uState;}
	operator std::string() const;

	static const unsigned short psSource, psSrcCorr, psMsrCorr, psFullCorr;
};




class CPortsArrExcp : public std::string
{
public:
	CPortsArrExcp( CNetworkPorts ports, CPortState state );
	~CPortsArrExcp() {}
};




typedef std::pair<CNetworkPorts, CPortState> NwPortsState;


template <class T> class CPortsTArr : public std::map<NwPortsState, TFreqArr<T> >
{
public:
	typedef typename CPortsTArr<T>::iterator iterator;
	typedef typename CPortsTArr<T>::const_iterator const_iterator;

	CPortsTArr() {}
	CPortsTArr( const CPortsTArr &x ) : std::map<NwPortsState, TFreqArr<T> >(x) {}
	virtual ~CPortsTArr() {}
	CPortsTArr& operator=( const CPortsTArr &x ) {std::map<NwPortsState, TFreqArr<T> >::operator=(x); return *this;}

	void AddValue( CNetworkPorts ports, CPortState state, double freq, const T &x )
	{
        iterator p = this->find( NwPortsState(ports, state) );

        if ( p == this->end() )
			p = insert( p, std::pair<NwPortsState, TFreqArr<T> >(NwPortsState(ports, state), TFreqArr<T>()) );

        if ( p == this->end() )
			throw CPortsArrExcp( ports, state );

		p->second.push_back( freq, x );
	}
	const TFreqArr<T>& GetValueFArr( CNetworkPorts ports, CPortState state ) const
	{
        const_iterator p = this->find( NwPortsState(ports, state) );

        if ( p == this->end() )
			throw CPortsArrExcp( ports, state );
		else
			return p->second;
	}
	void GetValue( CNetworkPorts ports, CPortState state, double freq, T &sp ) const
	{
        const_iterator p = this->find( NwPortsState(ports, state) );
	
        if ( p == this->end() )
			throw CPortsArrExcp( ports, state );
		else
            sp = p->second.GetValue( freq );
	}
	T GetValue( CNetworkPorts ports, CPortState state, double freq ) const
	{
        const_iterator p = this->find( NwPortsState(ports, state) );
	
        if ( p == this->end() )
			throw CPortsArrExcp( ports, state );
		else
			return p->second.GetValue( freq );
	}
};




typedef TFreqArr<CComplex> CComplexFarr;
typedef CPortsTArr<CComplex> CPortsGammaArr;
typedef TFreqArr<CRFPower> CRFPowerFarr;
typedef CPortsTArr<CRFPower> CPortsRFPowerArr;






