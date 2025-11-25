#if _MSC_VER > 1000
#pragma once
#endif
#ifndef CALFILLE_H_INCLUDED
#define CALFILLE_H_INCLUDED

#include <string>
using std::string;
class CStdioFile;

class CCalFile
{
	static string m_strSectionID;
	static string m_chrSeparator;
	CStdioFile	&m_File;

	unsigned long long Seek( long long lOff, unsigned int nFrom );
	void SeekToBegin();
	void SeekToEnd();
	unsigned long long GetPosition();

public:
	CCalFile( CStdioFile &file ) : m_File(file) {}
	virtual ~CCalFile() {}

	typedef enum eColAlignment {caLeft, caRight, caCenter } eColAlignment;

	bool IsOpen() const;
	void AppendSection( const string &title );
	bool FindSection( const string &title );
	void AppendColumn( const string &title, unsigned int width, eColAlignment al = caCenter ) const;
	bool ReadUntil( string delimiters, string &str ) const;
	bool ReadLine( string &str ) const;
	bool ReadNextColumn( string &str ) const;
	void RowSeparator( unsigned int width ) const;
	void AddNewLine() const;
	void ReadNewLine() const;
	void PutS( const string &str ) const;
};

#endif // CALFILLE_H_INCLUDED
