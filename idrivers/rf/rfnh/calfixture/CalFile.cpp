#include "CalFile.h"
#include "MSVSDefs.h"


string CCalFile::m_strSectionID = "~~~ Section:";
string CCalFile::m_chrSeparator = "|";

bool CCalFile::IsOpen() const
{
#ifdef WIN32
	return m_File.m_pStream != 0;
#else
	return m_File.is_open();
#endif
}


void CCalFile::AppendSection( const string &title )
{
	if ( !IsOpen() )
		return;

	SeekToEnd();
	PutS( m_strSectionID );
	PutS( title );
}


bool CCalFile::FindSection( const string &title )
{
	if ( !IsOpen() )
		return false;

	unsigned long long pos = GetPosition();

	for ( unsigned int i = 0;  i < 2;  i++ )	// search from current position to the EOF
	{											// search from the beginning if not found
		string str;

		while ( ReadLine(str) )
		{
			if ( str.find( title ) != string::npos )
				return true;

			if ( i > 1  &&  GetPosition() > pos )	// do not double search
				break;
		}

		if ( i == 1 )
			SeekToBegin();	// "title" not found in the "pos"-EOF section of the file, search from the beginning
	}

	// "title" not found in the file, return to the position search started from
	Seek( static_cast<long long>(pos), CFile::begin );

	return false;
}


void CCalFile::AppendColumn( const string &title, unsigned int width, eColAlignment al ) const
{
	if ( !IsOpen() )
		return;

	unsigned int	padw = width - title.length() >= 0 ? width - title.length() : 0,
					padl = 0, padr = 0;
	string str;

	switch ( al ) {
	case caLeft:
		padr = padw;
		break;
	case caRight:
		padl = padw;
		break;
	default:
		padl = padr = padw/2;
		if ( padw%2 ) padl++;
	}

	str.append( padl, ' ' );
	str.append( title.begin(), title.end() );
	str.append( padr, ' ' );
	str += m_chrSeparator;

	m_File.Write( str.c_str(), str.length() );
}


// Reads next portion of text file from current position to first occurance of one of the delimiter characters.
// Appends that portion to "str" and leaves current file position at character next to the delimiter.
// Returns false if EOF is reached, true otherwise.
bool CCalFile::ReadUntil( string delimiters, string &str ) const
{
	if ( !IsOpen() )
		return false;

	char buf[2] = {0};
	str.erase();

	while ( m_File.Read(buf, 1) )
	{
		if ( delimiters.find(buf) != string::npos )
			return true;

		str += string( buf );
	}

	return false;
}


bool CCalFile::ReadLine( string &str ) const
{
	return ReadUntil( "\n", str );
}


bool CCalFile::ReadNextColumn( string &str ) const
{
	return ReadUntil( m_chrSeparator + "\n", str );
}


void CCalFile::AddNewLine() const
{
	m_File.Write( "\n", 1 );
}


void CCalFile::PutS( const string &str ) const
{
	m_File.WriteString( str.c_str() );

	if ( !str.length()  ||  str[str.length()-1] != '\n' )
		m_File.WriteString( "\n" );
}


void CCalFile::RowSeparator( unsigned int width ) const
{
	for ( unsigned int i = 0;  i < width;  i++ )
		m_File.Write( "-", 1 );

	AddNewLine();
}


unsigned long long CCalFile::Seek( long long lOff, UINT nFrom )
{
#ifdef WIN32
	return m_File.Seek( lOff, nFrom );
#else
	switch ( nFrom ) {
	case CFile::begin: m_File.seekg( lOff, std::ios::beg ); break;
	case CFile::current: m_File.seekg( lOff, std::ios::cur ); break;
	case CFile::end: m_File.seekg( lOff, std::ios::end ); break;
	}
	return GetPosition();
#endif
}

void CCalFile::SeekToBegin()
{
#ifdef WIN32
	m_File.SeekToBegin();
#else
	m_File.seekg( 0, std::ios::beg );
#endif
}

void CCalFile::SeekToEnd()
{
#ifdef WIN32
	m_File.SeekToEnd();
#else
	m_File.seekp( 0, std::ios::end );
#endif
}

unsigned long long CCalFile::GetPosition()
{
#ifdef WIN32
	return m_File.GetPosition();
#else
	return m_File.tellg();
#endif
}
