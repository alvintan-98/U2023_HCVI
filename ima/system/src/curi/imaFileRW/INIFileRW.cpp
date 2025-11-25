#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
//#include <locale>

#include "INIFileRW.h"
#include <ostream>

using namespace std;

INIFileRW::INIFileRW( const std::string &file )
{
    m_file = file;
    m_changed = false;
    m_valid = false;

    parseFile();
}

INIFileRW::~INIFileRW()
{
    flushFile();
}


string INIFileRW::getValue( const string &section, const string &key, const string &defaultValue )
{
    if( section.empty() || key.empty() )
        return defaultValue;

    list<INISection>::iterator targetSection = getSection( section );
    if( targetSection == m_sections.end() )
        return defaultValue;

    string value;
    if( targetSection->getLineValue( key, value ) )
        return value;
    else
        return defaultValue;
}

std::list<INISection>::iterator INIFileRW::getSection( std::string section )
{
    transform( section.begin(), section.end(), section.begin(), ::toupper );
    string posSection;

    list<INISection>::iterator pos;
    for( pos=m_sections.begin(); pos!=m_sections.end(); ++pos )
    {
        posSection = pos->getSectionName();
        transform( posSection.begin(), posSection.end(), posSection.begin(), ::toupper );

        if( posSection == section )
        {
            return pos;
        }
    }

    return pos;
}

INISection::INISection( const std::string &sectionName, bool addNameLine )
{
    m_sectionName = sectionName; 

    if( addNameLine )
    {
        string line;
        line = "[" + m_sectionName + "]";
        INILine newLine( line );
        addLine( newLine );    
    }
}

bool INISection::getLineValue( const std::string &key, std::string &value )
{
    if( key.empty() )
        return false;

    list<INILine>::iterator targetLine = getLine( key );
    if( targetLine == m_sectionLines.end() )
        return false;

    value = targetLine->getValue();
    return true;
}


std::list<INILine>::iterator INISection::getLine( std::string key )
{
    transform( key.begin(), key.end(), key.begin(), ::toupper );
    string posKey;

    list<INILine>::iterator pos;
    for( pos=m_sectionLines.begin(); pos!=m_sectionLines.end(); ++pos )
    {
        posKey = pos->getKey();
        transform( posKey.begin(), posKey.end(), posKey.begin(), ::toupper );

        if( posKey == key )
        {
            return pos;
        }
    }

    return pos;
}

void INIFileRW::parseFile()
{
    ifstream file( m_file.c_str() );

    if( !file ) 
    {
        return;
    }

    m_valid = true;

    INISection beforeFirstSection( "" );
    m_sections.push_back( beforeFirstSection );

    bool duplicateSection = false;
    std::string line;
    while( getline( file, line ) ) 
    {       
        INILine newLine( line );

        if( newLine.isSection() )
        {
            duplicateSection = false;
            list<INISection>::iterator targetSection = getSection( newLine.getSectionName() );
            if( targetSection == m_sections.end() )
                m_sections.push_back( INISection( newLine.getSectionName() ) );
            else
                duplicateSection = true;
        }

        if( !duplicateSection )
        {
            string value;
            if( !m_sections.back().getLineValue( newLine.getKey(), value ) )
                m_sections.back().addLine( newLine );
        }
    }

}

bool INIFileRW::isValid() const
{
    return m_valid;
}

bool INIFileRW::flushFile()
{
    if( !m_changed )
        return false;

    ofstream file( m_file.c_str() );

    if( !file ) 
    {
        return false;
    }

    list<INISection>::const_iterator pos;
    for( pos=m_sections.begin(); pos!=m_sections.end(); ++pos ) 
    {
        file << *pos;
    }

    return true;
}

std::ostream& operator<<( std::ostream& outputStream, const INILine& instance )
{
    return outputStream << instance.m_beforeKey
                        << instance.m_key
                        << instance.m_betweenKeyValue
                        << instance.m_value
                        << instance.m_afterValue
                        << endl;
}

std::ostream& operator<<( std::ostream& outputStream, const INISection& instance )
{
    std::list<INILine>::const_iterator pos;
    for( pos=instance.m_sectionLines.begin(); pos!=instance.m_sectionLines.end(); ++pos ) 
    {
        outputStream << *pos;
    }

    return outputStream;
}

void INILine::parseLine( const std::string& line )
{
    IniLinePosType posType = INI_BEFORE_KEY;
    size_t count = line.length();
    for( size_t i=0; i<count; i++ )
    {
        char ch = line[i];
        if( ch == ';' )
            posType = INI_COMMENT;

        switch( posType ) 
        {
        case INI_BEFORE_KEY:
            if( ch == '[' )
            {
                posType = INI_SECTION;
                m_beforeKey.push_back( ch );
            }
            else if( isspace( ch ) )
                m_beforeKey.push_back( ch );
            else
            {
                posType = INI_KEY;
                m_key.push_back( ch );
            }
        break;
        case INI_KEY:
            if( isspace( ch ) )
            {
                posType = INI_BEFORE_EQ_SIGN;
                m_betweenKeyValue.push_back( ch );
            }
            else if( ch == '=' )
            {
                posType = INI_AFTER_EQ_SIGN;
                m_betweenKeyValue.push_back( ch );
            }
            else
                m_key.push_back( ch );
        break;
        case INI_BEFORE_EQ_SIGN:
            if( ch == '=' )
                posType = INI_AFTER_EQ_SIGN;
            m_betweenKeyValue.push_back( ch );
        break;
        case INI_AFTER_EQ_SIGN:
            if( isspace( ch ) )
                m_betweenKeyValue.push_back( ch );
            else
            {
                posType = INI_VALUE;
                m_value.push_back( ch );
            }
        break;
        case INI_VALUE:
            m_value.push_back( ch );
            m_lineType = INI_LINE_VALUE;
        break;
        case INI_COMMENT:
            m_afterValue.push_back( ch );
        break;
        case INI_SECTION:
            if( ch == ']' )
            {
                posType = INI_COMMENT;
                m_afterValue.push_back( ch );
                m_lineType = INI_LINE_SECTION;
            }
            else
                m_value.push_back( ch );
        break;
        default:
            ;
        }        
    }

    size_t validLength = m_value.length();
    while( validLength && isspace( m_value[validLength-1] ) )
        validLength--;
    if( validLength != m_value.length() )
    {
        m_afterValue = m_value.substr( validLength ) + m_afterValue;
        m_value.erase( validLength );
    }
}

std::string INILine::getSectionName() 
{
    if( m_lineType == INI_LINE_SECTION )
        return m_value;
    else
        return string();
}

std::string INILine::getKey() 
{
    if( m_lineType == INI_LINE_VALUE )
        return m_key;
    else
        return string();
}

std::string INILine::getValue()
{
    if( m_lineType == INI_LINE_VALUE )
        return m_value;
    else
        return string();
}
