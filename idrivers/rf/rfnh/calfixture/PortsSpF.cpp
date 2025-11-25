#include "PortsSpF.h"
#include <math.h>

const std::string Int2Str( unsigned int x )
{
	char buf[32];
	sprintf( buf, "%u", x );
	return std::string( buf );
}




void CSp::Set( SpIndex i, const CComplex &x )
{
	iterator p = find( i );

	if ( p == end() )
		p = insert( p, value_type(i, x) );
	else
		p->second = x;

	if ( p == end() )
		throw std::string("std::map::insert failed in CSp::Set") + Int2Str(i);
}




const CComplex& CSp::Get( SpIndex i ) const
{
	const_iterator p = find( i );

	if ( p == end() )
		throw std::string("CSp::Get: element not found:") + Int2Str(i);

	return p->second;
}


CSp CSp::InterpolatePolar( const CSp& a, const CSp& b, double f1, double f2, double freq )
{ 
    CSp c;

    if ( a.size() != b.size() )
        throw std::string("CSp::InterpolatePolar: different sizes of s-parameter matrices");

    for ( const_iterator i1 = a.begin();  i1 != a.end();  i1++ )
    {
        const_iterator i2 = b.find( i1->first );
        c.Set( i1->first, CComplex::InterpolatePolar(i1->second, i2->second, f1, f2, freq) );
    }

    return c;
}


CSp& CSp::ReversePorts()
{
	if ( size() != 4 )
		throw std::string("CSp::ReversePorts: called for nonreciprocal network");

	iterator	s11 = find( 11 ),
				s12 = find( 12 ),
				s21 = find( 21 ),
				s22 = find( 22 );
	CComplex swap( s11->second );
	s11->second = s22->second;
	s22->second = swap;
	swap = s12->second;
	s12->second = s21->second;
	s21->second = swap;
	return *this;
}




bool CNetworkPorts::operator<( const CNetworkPorts &x ) const
{
	if ( size() < x.size() )
		return true;
	else if ( size() > x.size() )
		return false;

	const_iterator i1 = begin(), i2 = x.begin();

	for ( ;  i1 != end();  i1++, i2++ )
	{
		if ( *i1 < *i2 )
			return true;
		else if ( *i1 > *i2 )
			return false;
	}

	return false;
}




bool CNetworkPorts::FindPort( PortNumber p ) const
{
	const_iterator i = begin();

	for ( ;  i != end()  &&  *i != p;  i++ );

	if ( i == end() )
		return false;
	else
		return true;
}




bool CNetworkPorts::FindPortPair( PortNumber p1, PortNumber p2 ) const
{
    const_iterator ix;

    for (ix = begin(); ix != end(); ix++)
    {
        const_iterator jx;

        for (jx = begin(); jx != end(); jx++)
        {
            if ((*ix) == (*jx))
            {
                continue;
            }
            if (((*ix) == p1) && ((*jx) == p2))
            {
                return true;
            }
            if (((*ix) == p2) && ((*jx) == p1))
            {
                return true;
            }
        }
    }

    return false;
}




CNetworkPorts::operator std::string() const
{
    std::string retval("");
	char buf[16];
	const_iterator p = begin(), nxt = p;
	nxt++;

	if ( p == end() )
		return retval;

	do {
		sprintf( buf, "port%d", *p );
		retval += std::string( buf );
	
		if ( nxt == end() )
			break;

		retval += std::string( "-" );
		p = nxt++;
	} while ( true );

	return retval;
}




COneNetworkPort::COneNetworkPort( PortNumber a )
{
	push_back( a );
}




CTwoNetworkPorts::CTwoNetworkPorts( PortNumber a, PortNumber b )
{
	push_back( a );
	push_back( b );
}




const unsigned short CPortState::psSource = 1 << 8;
const unsigned short CPortState::psSrcCorr = 1 << 12;
const unsigned short CPortState::psMsrCorr = 2 << 12;
const unsigned short CPortState::psFullCorr = 3 << 12;




CPortState::operator std::string() const
{
	if ( m_uState == psSource )
		return "src";

	unsigned char	a = (m_uState >> 4) & 0xF,
					b = m_uState & 0xF,
					c = (m_uState >> 12) & 0xF;

    std::string retval;

	switch ( a )
	{
	case 1: retval = std::string("rfl"); break;
	case 2: retval = std::string("spl"); break;
	case 3: retval = std::string("pad"); break;
	case 4: retval = std::string("amp"); break;
	case 5: retval = std::string("fwd"); break;
	default: retval = std::string("unk");
	}

	switch ( b )
	{
	case 1: retval += std::string("-pad"); break;
	case 2: retval += std::string("-amp"); break;
	default: retval += std::string("-unk");
	}

	switch ( c )
	{
	case 1: retval += std::string("-srccorr"); break;
	case 2: retval += std::string("-msrcorr"); break;
	case 3: retval += std::string("-fullcorr"); break;
	}

	return retval;
}




CPortsArrExcp::CPortsArrExcp( CNetworkPorts ports, CPortState state ) :
	std::string( "No S-parameter data found for " )
{
	std::string::operator+=( ports );
	std::string::operator+=( "(" );
	std::string::operator+=( (std::string)state );
	std::string::operator+=( ") network" );
}




CPortsSpArr::const_iterator CPortsSpArr::FindPort( PortNumber port ) const
{
	const_iterator p = begin();
	for ( ;  p != end()  &&  !p->first.FindPort(port);  p++ );
	return p;
}




CPortsSpArr::const_iterator CPortsSpArr::FindPortPair( PortNumber p1, PortNumber p2 ) const
{
    const_iterator pit;
    for
    (
        pit = begin();
        (pit != end()) && !pit->first.FindPortPair(p1, p2);
        pit++ 
    );
    return pit;
}




void CPortsSpArr::AddPortsSp( const CNetworkPorts &ports, const CSpFarr& pspf )
{
	iterator p = find( ports );

	if ( p == end() )
		p = insert( p, value_type(ports, pspf) );

	if ( p == end() )
		throw std::string("std::map::insert failed in CPortsSpArr::AddPortsSp for ") + static_cast<std::string>(ports);
}




CSpFarr CPortsSpArr::GetSpArr( PortNumber port ) const
{
	const_iterator p = FindPort( port );
	
	if ( p == end() )
		throw std::string("CPortsSpArr::GetSpArr: element not found:") + Int2Str(port);

	const CSpFarr &spa = p->second;
	CSpFarr retval;

	for ( CSpFarr::const_iterator f = spa.begin();  f != spa.end();  f++ )
	{
		retval.push_back( *f );

		if ( p->first.size() > 1  &&  port != p->first[0] )
			retval.rbegin()->ReversePorts();
	}

	return retval;
}




CSpFarr CPortsSpArr::GetSpArr( PortNumber p1, PortNumber p2 ) const
{
    const_iterator pit = FindPortPair( p1, p2 );
    
    if ( pit == end() )
    {
        throw std::string("CPortsSpArr::GetSpArr: element not found: port1 ") +
        Int2Str(p1) +
        std::string(" port2 ") +
        Int2Str(p2);
    }

    // we found a map entry corresponding to our port pair
    // copy the data to a return structure, reversing the ports if needed

    const CSpFarr &spa = pit->second;
    CSpFarr retval;

    for ( CSpFarr::const_iterator f = spa.begin();  f != spa.end();  f++ )
    {
        retval.push_back( *f );

        if (p1 != pit->first[0] )
        {
            retval.rbegin()->ReversePorts();
        }
    }

    return retval;
}




/*
void CPortsSpArr::GetSp( PortNumber port, double freq, CSp &sp ) const
{
	const_iterator p = FindPort( port );

	sp = p->second.GetValue( freq );

	if ( port == p->first.second )
		sp.ReversePorts();
	else if ( port != p->first.first )
		throw 1;
}


CSp CPortsSpArr::GetSp( PortNumber port, double freq ) const
{
	const_iterator p = FindPort( port );

	if ( port == p->first.first )
		return p->second.GetValue( freq );
	else if ( port == p->first.second )
		return p->second.GetValue(freq).ReversePorts();
	else
		throw 1;
}
*/




/*
void CPortsGammaArr::AddPortGamma( PortNumber port, CPortState state, double freq, const CComplex &x )
{
	iterator p = find( PortNumberState(port, state) );

	if ( p == end() )
		p = insert( p, pair<PortNumberState, CComplexFarr>(PortNumberState(port, state), CComplexFarr()) );

	assert( p != end() );

	p->second.push_back( freq, x );
}

const CComplexFarr& CPortsGammaArr::GetGammaArr( PortNumber port, CPortState state ) const
{
	const_iterator p = find( PortNumberState(port, state) );
	return p->second;
}

void CPortsGammaArr::GetGamma( PortNumber port, CPortState state, double freq, CComplex &x ) const
{
	const_iterator p = find( PortNumberState(port, state) );
	x = p->second.GetValue( freq );
}

CComplex CPortsGammaArr::GetGamma( PortNumber port, CPortState state, double freq ) const
{
	const_iterator p = find( PortNumberState(port, state) );
	return p->second.GetValue( freq );
}
*/






