#include <math.h>
#include <float.h>
#include <stdio.h>
#include <algorithm>
#include "NFCalData.h"
#include "CalFile.h"
#include "StiArchive.h"


CFreqEnrPair::CFreqEnrPair( const CFreqEnrPair &x )
{
	first = x.first;
	second = x.second;
}


CFreqEnrPair& CFreqEnrPair::operator=( const CFreqEnrPair &x )
{
	first = x.first;
	second = x.second;
	return *this;
}


void CFreqEnrPair::Serialize( CArchive &ar )
{
	if ( ar.IsStoring() )
	{
		ar << first;
		ar << second;
	} else
	{
		ar >> first;
		ar >> second;
	}
}


CPortNFCalValue::CPortNFCalValue( const CPortNFCalValue &x )
{
	*this = x;
}


CPortNFCalValue::CPortNFCalValue( double f, double enr, const double pData[], unsigned int sz ) :
	CFreqEnrPair(f, enr)
{
	if ( sz )
		memcpy( m_dData, pData, sz*sizeof(m_dData[0]) );

	if ( sz < m_iSz )
		memset( &m_dData[sz], 0, (m_iSz-sz)*sizeof(m_dData[0]) );
}


CPortNFCalValue& CPortNFCalValue::operator=( const CPortNFCalValue &x )
{
	CFreqEnrPair::operator=(x);
	memcpy( m_dData, x.m_dData, sizeof(m_dData) );
	return *this;
}


bool CPortNFCalValue::operator==( const CPortNFCalValue &x ) const
{
	return GetFreq() == x.GetFreq();
}


void CPortNFCalValue::Serialize( CArchive &ar )
{
	CFreqEnrPair::Serialize( ar );

	if ( ar.IsStoring() )
	{
		ar << m_iSz;
		for ( unsigned char i = 0;  i < m_iSz;  i++ )
			ar << m_dData[i];
	} else
	{
		unsigned char nd;
		ar >> nd;

		for ( unsigned char i = 0;  i < nd;  i++ )
			ar >> m_dData[i];
	}
}


void CPortNFCalTable::AddValue( const CPortNFCalValue &x )
{
	push_back( x );
}


void CPortNFCalTable::GetAllFreqs( LstDbl &lstFreq ) const
{
	LstDbl::iterator pF = lstFreq.begin();
	cpPortNFCalValue calv = begin();

	for ( ;  calv != end();  calv++ )
	{
		double F = calv->GetFreq();

		if ( pF == lstFreq.end()  ||  F < *pF )
			pF = lstFreq.insert( pF, F );
		else if ( F > *pF )
		{
			while ( ++pF != lstFreq.end()  &&  F > *pF );

			if ( pF == lstFreq.end()  ||  F < *pF )
				pF = lstFreq.insert( pF, F );
		}
	}
}


const CPortNFCalValue* CPortNFCalTable::GetCalValByFreq( double freq ) const
{
	cpPortNFCalValue it = std::find( begin(), end(), CPortNFCalValue(freq) );

	if ( it != end() )
		return &(*it);
	else
		return 0;
}


void CPortNFCalTable::Serialize( CArchive &ar )
{
	if ( ar.IsStoring() )
	{
		StiWriteTag(ar,"PortNFCalTable");
		ar << size();
	}
	else
	{
		unsigned int sz, result;
		result=StiFindTag(ar,"PortNFCalTable");
		if (result==STITAG_EOF)
			{
//				MakeFileError ("Rf16 Board Calibration PortNFCalTable EOF", 1,  1);
				return;
			}
		ar >> sz;
		resize( sz );
	}

	for ( pPortNFCalValue i = begin();  i != end();  i++ )
		i->Serialize( ar );
}



char CPortsNFCalData::m_strSectionID[] = "Noise figure calibration data";

CPortsNFCalData::CPortsNFCalData()
{
	m_DataFields[fFreq].name = "Frequency";
	m_DataFields[fFreq].width = strlen( m_DataFields[fFreq].name ) + 2;
	m_DataFields[fPcold].name = "Pcold, W";
	m_DataFields[fPcold].width = 11;
	m_DataFields[fPhot].name = "Phot, W";
	m_DataFields[fPhot].width = 11;
	m_DataFields[fNFsys].name = "NFsys,dB";
	m_DataFields[fNFsys].width = 9;
	m_DataFields[fENR].name = "ENR, dB";
	m_DataFields[fENR].width = 9;
	m_DataFields[fPort].name = "Port %2d";
	m_DataFields[fPort].width = 0;
	for ( unsigned int fn = fPcold;  fn < fTermination;  m_DataFields[fPort].width += m_DataFields[fn++].width + 1 );
	m_DataFields[fPort].width--;
}

	
bool CPortsNFCalData::Save( CStdioFile &file ) const
{
	CCalFile cf( file );
	bool retval = true;
	unsigned int fn, pn;
	LstDbl lstFreq;
	char buf[512] = {0};

	// write title string in the following format:
	// Noise figure calibration data
	//  Frequency |                   Port  1                 |                   Port  2                 |                   Port 11                 |...
	//     (Hz)   |  Pcold, W |  Phot, W  | NFsys,dB| ENR, dB | Pcold,  W |  Phot, W  | NFsys,dB| ENR, dB | Pcold,  W |  Phot, W  | NFsys,dB| ENR, dB |...
	// ------------------------------------------------------------------------------------------------------------------------------------------------...


	cf.AppendSection( m_strSectionID );

	//  Frequency |                   Port  1                 |                   Port  2                 |                   Port 11                 |...
	cf.AppendColumn( m_DataFields[fFreq].name, m_DataFields[fFreq].width );

	for ( pn = 0;  pn < size();  pn++ )
	{
		sprintf( buf, m_DataFields[fPort].name, pn+1 );
		cf.AppendColumn( buf, m_DataFields[fPort].width );
		(*this)[pn].GetAllFreqs( lstFreq );
	}

	cf.AddNewLine();


	//     (Hz)   |  Pcold, W |  Phot, W  | NFsys,dB| ENR, dB | Pcold,  W |  Phot, W  | NFsys,dB| ENR, dB | Pcold,  W |  Phot, W  | NFsys,dB| ENR, dB |...
	cf.AppendColumn( "(Hz)", m_DataFields[fFreq].width );

	for ( pn = 0;  pn < size();  pn++ )
		for ( fn = fPcold;  fn < fTermination;  fn++ )
			cf.AppendColumn( m_DataFields[fn].name, m_DataFields[fn].width );

	cf.AddNewLine();


	// ------------------------------------------------------------------------------------------------------------------------------------------------...
	unsigned int TotalWidth = 0;
	for ( fn = 0;  fn < fTermination;  TotalWidth += m_DataFields[fn++].width + 1 );
	cf.RowSeparator( TotalWidth - 1 );
	

	for ( LstDbl::const_iterator fr = lstFreq.begin();  fr != lstFreq.end();  fr++ )
	{
		sprintf( buf, "%*.0lf", m_DataFields[fFreq].width-1, *fr );
		cf.AppendColumn( buf, m_DataFields[fFreq].width, CCalFile::caRight );
	
		for ( pn = 0;  pn < size();  pn++ )
		{
			const CPortNFCalValue *pCv = (*this)[pn].GetCalValByFreq( *fr );
			fn = fPcold;

			if ( pCv )
			{
				sprintf( buf, "%*.3e", m_DataFields[fn].width-1, pCv->GetPcold() );
				cf.AppendColumn( buf, m_DataFields[fn++].width, CCalFile::caRight );

				sprintf( buf, "%*.3e", m_DataFields[fn].width-1, pCv->GetPhot() );
				cf.AppendColumn( buf, m_DataFields[fn++].width, CCalFile::caRight );

				sprintf( buf, "%*.5lf", m_DataFields[fn].width-1, pCv->GetF() > 0.0 ? 10*log10(pCv->GetF()) : DBL_MIN );
				cf.AppendColumn( buf, m_DataFields[fn++].width, CCalFile::caRight );

				sprintf( buf, "%*.5lf", m_DataFields[fn].width-1, pCv->GetENR() > 0.0 ? 10*log10(pCv->GetENR()) : DBL_MIN );
				cf.AppendColumn( buf, m_DataFields[fn++].width, CCalFile::caRight );
			}
			
			for ( ;  fn < fTermination;  fn++ )
				cf.AppendColumn( "", m_DataFields[fn].width );
		}

		cf.AddNewLine();
	}

	cf.AddNewLine();

	return retval;
}


bool CPortsNFCalData::Load( CStdioFile &file )
{
	CCalFile cf( file );

	if ( !cf.FindSection(m_strSectionID) )
		return false;

	const string strPort = "Port";
	const size_t strlenPort = strPort.length();
	unsigned int max_port = 0;
	typedef std::pair<unsigned int, unsigned int> IntInt;
	typedef std::list<IntInt> LstIntInt;
	LstIntInt lstPortCol;
	bool bNotEOF;
	string str;

	// read port column titles and find conformity between data columns and port numbers
	do {
		unsigned int prt;
		bNotEOF = cf.ReadNextColumn( str );

		string::size_type index = str.find( strPort );	// find "Port" substring

		if ( index != string::npos )
		{
			if ( sscanf(&(str.c_str()[index + strlenPort]), "%u", &prt) )	// get port number  //SPR 161389
			{
				lstPortCol.push_back( IntInt(prt,0) );	// remember that this column represents port 'prt'

				if ( prt > max_port )
					max_port = prt;
			}
		}
	} while ( bNotEOF  &&  !str.empty() );	// read columns until the end of line

	resize( max_port );


	LstIntInt::iterator iprt = lstPortCol.end();
	unsigned int n_cols = 0;

	// read cal data column titles and count number of data subcolumns for every port column
	do {
		bNotEOF = cf.ReadNextColumn( str );

		if ( str.find(m_DataFields[fPcold].name) != string::npos )	// see if this is first subcolumn
		{
			if ( iprt == lstPortCol.end() )	// very first port column
				iprt = lstPortCol.begin();
			else {							// next port column
				iprt->second = n_cols;		// remember number of cal data subcolumns for this port
				iprt++;						// go to next port
			}
				
			n_cols = 0;
		}

		n_cols++;

	} while ( bNotEOF  &&  !str.empty() );	// read columns until the end of line

	// set number of columns for last port
	if ( iprt != lstPortCol.end() )
		iprt->second = n_cols-1;

	cf.ReadLine( str );	// read row delimiter "--------------..."

	// By this point 'lstPortCol' contains information of what ports is stored in the file and
	// how many subcolumns of data are there under every port column.

	// read cal data
	while ( bNotEOF )
	{
		bNotEOF = cf.ReadNextColumn( str );
		double F;

		if ( !bNotEOF  ||  !sscanf(str.c_str(), "%lf", &F) )	// read frequency
			break;

		for ( iprt = lstPortCol.begin();  iprt != lstPortCol.end()  &&  bNotEOF;  iprt++ )	// go through all port columns
		{
			const unsigned int nColsExpected = 4;
			double data[nColsExpected] = {0};
			unsigned int FieldsRead = 0;

			for ( n_cols = 0;  n_cols < iprt->second;  n_cols++ )	// go through all data subcolumns for this port
			{
				bNotEOF = cf.ReadNextColumn( str );

				if ( !bNotEOF )
					break;
				
				if ( n_cols < nColsExpected )
					FieldsRead += sscanf( str.c_str(), "%lf", &data[n_cols] );
			}

			if ( FieldsRead )	// there is cal data for this port at this frequency
			{
				data[2] = pow( 10.0, 0.1*data[2] );
				(*this)[iprt->first-1].AddValue( CPortNFCalValue(F, pow(10.0, 0.1*data[3]), data, nColsExpected-1) );
			}
		}

		bNotEOF = cf.ReadLine( str );
	}

	return true;
}


void CPortsNFCalData::Serialize( CArchive &ar )
{
	if ( ar.IsStoring() )
	{
		ar << size();
	}
	else
	{
		unsigned int sz;
		ar >> sz;
		resize( sz );
	}

	for ( pPortNFCalTable i = begin();  i != end();  i++ )
	{
		i->Serialize( ar );
	}
}


///////////////////////////////////////////////////////////////
//
//	New Noise Measurement inspired by work done for DragonRF
//
///////////////////////////////////////////////////////////////
//


CPortNewNFCalValue::CPortNewNFCalValue( const CPortNewNFCalValue &x )
{
	*this = x;
}


CPortNewNFCalValue::CPortNewNFCalValue( double f, double enr, const double pData[], unsigned int sz ) : CFreqEnrPair( f, enr )
{
	if ( sz )
		memcpy( m_dData, pData, sz * sizeof( m_dData[ 0 ] ) );

	if ( sz < m_iSz )
		memset( &m_dData[ sz ], 0, ( m_iSz - sz ) * sizeof( m_dData[ 0 ] ) );
}


CPortNewNFCalValue& CPortNewNFCalValue::operator=( const CPortNewNFCalValue &x )
{
	CFreqEnrPair::operator=( x );
	memcpy( m_dData, x.m_dData, sizeof( m_dData ) );
	return *this;
}


bool CPortNewNFCalValue::operator==( const CPortNewNFCalValue &x ) const
{
	return GetFreq() == x.GetFreq();
}


void CPortNewNFCalValue::Serialize( CArchive &ar )
{
	CFreqEnrPair::Serialize( ar );

	if ( ar.IsStoring() )
	{
		ar << m_iSz;
		for ( unsigned char idx = 0;  idx < m_iSz;  idx++ )
		{
			ar << m_dData[ idx ];
		}
	} else
	{
		unsigned char nd;
		ar >> nd;

		for ( unsigned char idx = 0;  idx < nd;  idx++ )
		{
			ar >> m_dData[ idx ];
		}
	}
}


void CPortNewNFCalTable::AddValue( const CPortNewNFCalValue &x )
{
	push_back( x );
}


void CPortNewNFCalTable::GetAllFreqs( LstDbl &lstFreq ) const
{
	LstDbl::iterator pF = lstFreq.begin();
	cpPortNewNFCalValue calv = begin();

	for ( ;  calv != end();  calv++ )
	{
		double F = calv->GetFreq();

		if ( (pF == lstFreq.end())  ||  (F < *pF) )
		{
			pF = lstFreq.insert( pF, F );
		}
		else if ( F > *pF )
		{
			while ( (++pF != lstFreq.end())  &&  (F > *pF) )
				;

			if ( (pF == lstFreq.end())  ||  (F < *pF) )
			{
				pF = lstFreq.insert( pF, F );
			}
		}
	}
}


const CPortNewNFCalValue* CPortNewNFCalTable::GetCalValByFreq( double freq ) const
{
	cpPortNewNFCalValue it = std::find( begin(), end(), CPortNewNFCalValue(freq) );

	if ( it != end() )
		return &(*it);
	else
		return 0;
}


void CPortNewNFCalTable::Serialize( CArchive &ar )
{
	const char *tableName = "PortNFCalTableRevised";
	if ( ar.IsStoring() )
	{
		StiWriteTag(ar, tableName );
		ar << size();
	}
	else
	{
		unsigned int sz, result;
		result = StiFindTag(ar, tableName );
		if ( result == STITAG_EOF )
		{
//			MakeFileError ("Rf16 Board Calibration PortNewNFCalTable EOF", 1,  1);
			return;
		}
		ar >> sz;
		resize( sz );
	}

	for ( pPortNewNFCalValue pCalVal = begin();  pCalVal != end();  pCalVal++ )
	{
		pCalVal->Serialize( ar );
	}
}



char CPortsNewNFCalData::m_strSectionID[] = "Revised Noise Figure Calibration Data";

CPortsNewNFCalData::CPortsNewNFCalData()
{
	m_DataFields[ fFreq ]	.name	= "Frequency";
	m_DataFields[ fFreq ]	.width	= strlen( m_DataFields[ fFreq ].name ) + 2;

	m_DataFields[ fEnrDb ]	.name	= "Enr, dB";
	m_DataFields[ fEnrDb ]	.width	= 11;

	m_DataFields[ fDsa ]	.name	= "SourceCold";
	m_DataFields[ fDsa ]	.width	= 12;

	m_DataFields[ fEnrRx ]	.name	= "Rx hot, W ";
	m_DataFields[ fEnrRx ]	.width	= 11;

	m_DataFields[ fCold ]	.name	= "Rx cold, W";
	m_DataFields[ fCold ]	.width	= 12;

	m_DataFields[ fGBw ]	.name	= "GainBW, Hz";
	m_DataFields[ fGBw ]	.width	= 12;

	m_DataFields[ fYcal ]	.name	= "Rx Ycal";
	m_DataFields[ fYcal ]	.width	= 11;

	m_DataFields[ fNFsys ]	.name	= "NFsys,dB";
	m_DataFields[ fNFsys ]	.width	= 11;

	m_DataFields[ fPort ]	.name	= "Port %2d";
	m_DataFields[ fPort ]	.width	= 0;

	for ( unsigned int fn = fEnrDb;  fn < fTermination;  m_DataFields[ fPort ].width += m_DataFields[ fn++ ].width + 1 )
		;

	m_DataFields[ fPort ].width--;
}

	
bool CPortsNewNFCalData::Save( CStdioFile &file ) const
{
	CCalFile		cf( file );
	bool			retval = true;
	unsigned int	fn, pn;
	LstDbl			lstFreq;
	char			 buf[512] = {0};

	// write title string in the following format:
	// Revised Noise figure calibration data
	//  Frequency |                                Port  1                                               |                                Port  2                                               | ...
	//     (Hz)   |  Enr, DB  | SourceCold | SourceHot | Rx cold, W | GainBW, Hz |  Rx Ycal  | NFsys, dB |  Enr, DB  | SourceCold | SourceHot | Rx cold, W | GainBW, Hz |  Rx Ycal  | NFsys, dB | ...
	// ------------------------------------------------------------------------------------------------------------------------------------------------...

	cf.AppendSection( m_strSectionID );

	//  Frequency |                   Port  1                 |                   Port  2                 |                   Port 11                 |...
	cf.AppendColumn( m_DataFields[fFreq].name, m_DataFields[fFreq].width );

	for ( pn = 0;  pn < size();  pn++ )
	{
		sprintf( buf, m_DataFields[ fPort ].name, pn + 1 );
		cf.AppendColumn( buf, m_DataFields[ fPort ].width );
		(*this)[pn].GetAllFreqs( lstFreq );
	}

	cf.AddNewLine();


	//     (Hz)   |  Enr, DB  | SourceCold | SourceHot  | Rx cold, W | GainBW, Hz |  Rx Ycal  | NFsys, dB |  Enr, DB  | Source DSA | EnrRx, dB | Rx cold, W | GainBW, Hz |  Rx Ycal  | NFsys, dB | ...
	cf.AppendColumn( "(Hz)", m_DataFields[ fFreq ].width );

	for ( pn = 0;  pn < size();  pn++ )
	{
		for ( fn = fEnrDb;  fn < fTermination;  fn++ )
		{
			cf.AppendColumn( m_DataFields[fn].name, m_DataFields[fn].width );
		}
	}

	cf.AddNewLine();


	// ------------------------------------------------------------------------------------------------------------------------------------------------...
	unsigned int TotalWidth = 0;
	for ( fn = 0;  fn < fTermination;  TotalWidth += m_DataFields[ fn++ ].width + 1 )
		;

	cf.RowSeparator( TotalWidth - 1 );
	

	for ( LstDbl::const_iterator fr = lstFreq.begin();  fr != lstFreq.end();  fr++ )
	{
		sprintf( buf, "%*.0lf", m_DataFields[ fFreq ].width - 1, *fr );
		cf.AppendColumn( buf, m_DataFields[ fFreq ].width, CCalFile::caRight );
	
		for ( pn = 0;  pn < size();  pn++ )
		{
			const CPortNewNFCalValue *pCv = (*this)[ pn ].GetCalValByFreq( *fr );
			fn = fEnrDb;

			if ( pCv )
			{
#if 0
				sprintf( buf, "%*.5lf", m_DataFields[ fn ].width - 1, pCv->GetEnrPortDb() > 0.0 ? 10.0 * log10( pCv->GetEnrPortDb() ) : DBL_MIN );
#else
				sprintf( buf, "%*.5lf", m_DataFields[ fn ].width - 1, pCv->GetEnrPortDb() );
#endif
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

				sprintf( buf, "%*.3e", m_DataFields[ fn ].width - 1, pCv->GetSourceCold() );
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

#if 0
				sprintf( buf, "%*.5le", m_DataFields[ fn ].width - 1, pCv->GetSourceHot() > 0.0 ? 10.0 * log10( pCv->GetSourceHot() ) : DBL_MIN );
#else
				sprintf( buf, "%*.5le", m_DataFields[ fn ].width - 1, pCv->GetSourceHot() );
#endif
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

				sprintf( buf, "%*.3e", m_DataFields[ fn ].width - 1, pCv->GetRxNoiseColdPower() );
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

				sprintf( buf, "%*.3e", m_DataFields[ fn ].width - 1, pCv->GetReceiverGainBandwidth() );
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

				sprintf( buf, "%*.3e", m_DataFields[ fn ].width - 1, pCv->GetRxYcal() );
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );

#if 0
				sprintf( buf, "%*.5lf", m_DataFields[ fn ].width - 1, pCv->GetNFSysDb() > 0.0 ? 10.0 * log10( pCv->GetNFSysDb() ) : DBL_MIN );
#else
				sprintf( buf, "%*.5lf", m_DataFields[ fn ].width - 1, pCv->GetNFSysDb() > 0.0 ? pCv->GetNFSysDb() : DBL_MIN );
#endif
				cf.AppendColumn( buf, m_DataFields[ fn++ ].width, CCalFile::caRight );
			}
			
			for ( ;  fn < fTermination;  fn++ )
			{
				cf.AppendColumn( "", m_DataFields[ fn ].width );
			}
		}

		cf.AddNewLine();
	}

	cf.AddNewLine();

	return retval;
}


bool CPortsNewNFCalData::Load( CStdioFile &file )
{
	CCalFile cf( file );

	if ( ! cf.FindSection( m_strSectionID ) )
	{
		return false;
	}

	const	string		strPort = "Port";
	const	size_t		strlenPort = strPort.length();
	unsigned int		max_port = 0;

	typedef std::pair< unsigned int, unsigned int > IntInt;
	typedef std::list< IntInt >						LstIntInt;

	LstIntInt	lstPortCol;
	bool		bNotEOF;
	string		str;

	// read port column titles and find conformity between data columns and port numbers
	do 
	{
		unsigned int prt;
		bNotEOF = cf.ReadNextColumn( str );

		string::size_type index = str.find( strPort );	// find "Port" substring

		if ( index != string::npos )
		{
			if ( sscanf(&(str.c_str()[index + strlenPort]), "%u", &prt) )	// get port number  //SPR 161389
			{
				lstPortCol.push_back( IntInt(prt,0) );	// remember that this column represents port 'prt'

				if ( prt > max_port )
				{
					max_port = prt;
				}
			}
		}
	} while ( bNotEOF  &&  !str.empty() );	// read columns until the end of line

	resize( max_port );


	LstIntInt::iterator iprt = lstPortCol.end();
	unsigned int n_cols = 0;

	// read cal data column titles and count number of data subcolumns for every port column
	do 
	{
		bNotEOF = cf.ReadNextColumn( str );

		if ( str.find(m_DataFields[ fCold ].name) != string::npos )	// see if this is first subcolumn
		{
			if ( iprt == lstPortCol.end() )	// very first port column
			{
				iprt = lstPortCol.begin();
			}
			else 
			{								// next port column
				iprt->second = n_cols;		// remember number of cal data subcolumns for this port
				iprt++;						// go to next port
			}
				
			n_cols = 0;
		}

		n_cols++;

	} while ( bNotEOF  &&  !str.empty() );	// read columns until the end of line

	// set number of columns for last port
	if ( iprt != lstPortCol.end() )
	{
		iprt->second = n_cols-1;
	}

	cf.ReadLine( str );	// read row delimiter "--------------..."

	// By this point 'lstPortCol' contains information of what ports is stored in the file and
	// how many subcolumns of data are there under every port column.

	// read cal data
	while ( bNotEOF )
	{
		bNotEOF = cf.ReadNextColumn( str );
		double F;

		if ( !bNotEOF  ||  !sscanf(str.c_str(), "%lf", &F) )	// read frequency
		{
			break;
		}

		for ( iprt = lstPortCol.begin();  iprt != lstPortCol.end()  &&  bNotEOF;  iprt++ )	// go through all port columns
		{
			const unsigned int	nColsExpected = 4;
			double				data[nColsExpected] = {0};
			unsigned int		FieldsRead = 0;

			for ( n_cols = 0;  n_cols < iprt->second;  n_cols++ )	// go through all data subcolumns for this port
			{
				bNotEOF = cf.ReadNextColumn( str );

				if ( !bNotEOF )
				{
					break;
				}
				
				if ( n_cols < nColsExpected )
				{
					FieldsRead += sscanf( str.c_str(), "%lf", &data[n_cols] );
				}
			}

			if ( FieldsRead )	// there is cal data for this port at this frequency
			{
				data[2] = pow( 10.0, 0.1 * data[2] );
				(*this)[ iprt->first - 1 ].AddValue( CPortNewNFCalValue(F, pow(10.0, 0.1 * data[ 3 ]), data, nColsExpected - 1) );
			}
		}

		bNotEOF = cf.ReadLine( str );
	}

	return true;
}


void CPortsNewNFCalData::Serialize( CArchive &ar )
{
	if ( ar.IsStoring() )
	{
		ar << size();
	}
	else
	{
		unsigned int sz;
		ar >> sz;
		resize( sz );
	}

	for ( pPortNewNFCalTable pCalTbl = begin();  pCalTbl != end();  pCalTbl++ )
	{
		pCalTbl->Serialize( ar );
	}
}






