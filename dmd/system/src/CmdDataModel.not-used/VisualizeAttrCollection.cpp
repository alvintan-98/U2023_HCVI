/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       myNewCFile.cc
\par        Project:
               D-Panel Prototype  
\brief      Generic Visulize and Panel Interface
\author     Author
\par        $Date: 2007-04-11 11:42:28 +0200 (Wed, 11 Apr 2007) $
\version    1.0
\par        $Revision: 1912 $
\par        $URL: http://lux/repos/rd40/trunk/dmd/system/src/CmdDataModel/VisualizeAttrCollection.cpp $
\par        $Id: VisualizeAttrCollection.cpp 1912 2007-04-11 09:42:28Z bheibler $
 

This file contains the classes necessary to store the attributes of
the visilize classes in a generic way. Every attribute is accessed by a simple
tag. For faster access also a integer can be used as a reference. The
attributes also can be read and set as a string the conversion from to the
string is done by the attribute class. This makes the panels and the visulize
tool very simple. 

The problem are the enumes. Since no global enum type exists we need a helper
class to convert the enums for every enum. I really don't like this. I would
prever to have one enum that can be automatically converted by using a script
that generates the conversion tables by parsing the header file for this 
enum.

******************************************************************************
*/
 


 
/*****************************************************************************
 **  Includes
 ****************************************************************************/

#include <xercesc/util/XMLString.hpp>
#include <CmdNodeFactory.h>
#include <CscDmdApi.h>
#include <CSCGenericException.h>
#include "CFatalException.h"
#include <VisualizeAttrCollection.h>

/*****************************************************************************
 ****************************************************************************/
 
using namespace CSC::DMD;
using namespace std;
  
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 
 
 

 
/*****************************************************************************
 **  Global Variables
 ****************************************************************************/
 
 
/*****************************************************************************
 ****************************************************************************/ 

 
 
 
/*****************************************************************************
 ** Public Methods
 ****************************************************************************/  


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/

#include <sstream>
#include <iostream>
#include <iomanip>

using namespace CSC::DMD;
using namespace std;


CSCVisualizeAttr::CSCVisualizeAttr(const std::string &name, signed int parnum) :
        m_name(name) , m_parnum(parnum)
{
    
}

CSCVisualizeAttr::~CSCVisualizeAttr()
{
    
}


bool CSCVisualizeAttr::setValue(double value)
{
  std::cerr << "CSCVisualizeAttr::setValue:  double not supported for " << m_name << std::endl;
  return false;  
}

bool CSCVisualizeAttr::setValue(signed int value)
{
  std::cerr << "CSCVisualizeAttr::setValue:  long not supported for " << m_name << std::endl;
  return false;  
}

bool CSCVisualizeAttr::setValue(unsigned int value)
{
  std::cerr << "CSCVisualizeAttr::setValue: unsigned int not supported for " << m_name << std::endl;
  return false;  
}

double CSCVisualizeAttr::getDouble() const
{
  std::cerr << "CSCVisualizeAttr::getDouble: Not supported for " << m_name << std::endl;
  return 0;    
} 

signed int CSCVisualizeAttr::getLong() const
{
  std::cerr << "CSCVisualizeAttr::getLong: Not supported for " << m_name << std::endl;
  return 0;    
} 

unsigned int CSCVisualizeAttr::getULong() const
{
  std::cerr << "CSCVisualizeAttr::getULong: Not supported for " << m_name << std::endl;
  return 0;    
} 


CSCVisualizeAttr* CSCVisualizeAttrLong::clone()
{
    return new CSCVisualizeAttrLong(*this);
}


std::string CSCVisualizeAttrLong::toString() const
{
   ostringstream sstream;    

   sstream << m_value; 
   
   return(sstream.str());   
}

std::string CSCVisualizeAttrLong::getValue() const
{
   return(toString());   
}


bool CSCVisualizeAttrLong::setValue(const std::string &value)
{
   istringstream sstream;
   
   sstream.str(value); 
   
   sstream >> m_value;
   
   return true;
}


bool CSCVisualizeAttrLong::setValue(signed int value)
{
    m_value = value;
    return true;
}

signed int CSCVisualizeAttrLong::getLong() const
{
    return m_value;
}

CSCVisualizeAttrULong::CSCVisualizeAttrULong(const std::string &name, signed int parnum, unsigned int defaultValue) :
        CSCVisualizeAttr(name, parnum),  m_value(defaultValue)
{
    
}

CSCVisualizeAttr* CSCVisualizeAttrULong::clone()
{
    return new CSCVisualizeAttrULong(*this);
}


std::string CSCVisualizeAttrULong::toString() const
{
   ostringstream sstream;    

   sstream << m_value; 
   
   return(sstream.str());   
}

std::string CSCVisualizeAttrULong::getValue() const
{
   return(toString());   
}


bool CSCVisualizeAttrULong::setValue(const std::string &value)
{
   istringstream sstream;
   
   sstream.str(value); 
   
   sstream >> m_value;
   
   return true;
}


bool CSCVisualizeAttrULong::setValue(unsigned int value)
{
    m_value = value;
    return true;
}

unsigned int CSCVisualizeAttrULong::getULong() const
{
    return m_value;
}


CSCVisualizeAttrDbl::CSCVisualizeAttrDbl(const std::string &name, signed int parnum, double defaultValue, const std::string &unit, short precission) :
           CSCVisualizeAttr(name, parnum),  m_value(defaultValue), m_unit(unit), m_precission(precission)
{
    
}
    

CSCVisualizeAttr* CSCVisualizeAttrDbl::clone()
{
    return new CSCVisualizeAttrDbl(*this);
}

std::string CSCVisualizeAttrDbl::toString() const
{
   ostringstream sstream;    
   sstream << std::setprecision(15);
   
   sstream << m_value; 
   
   return(sstream.str());   
}

std::string CSCVisualizeAttrDbl::getValue() const
{
  ostringstream sstream;
  double dblVal = m_value;
  bool   isNegative = false;  
  int 	 exp = 5;  
  
  if (dblVal < 0.0)
  {
    dblVal    = -dblVal;
    isNegative =  true;
  }
  
  while (dblVal >= 1000.0)
  {
    dblVal /= 1000.0;
    exp ++;
  }
  
  if( dblVal == 0.0 )
     exp = 5;
  else
  {
     while (dblVal < 1.0)
     {
		dblVal *= 1000.0;
        exp --;
     }
  }
  
  if (isNegative)
  {
    	dblVal = -dblVal;
  }  
  
  if (exp < 0 || exp > 9)  // out of range 
  {
      sstream << std::scientific << std::setprecision(m_precission);
      sstream << m_value << " " << m_unit;
  }
  else
  {
      sstream << std::setprecision(m_precission) << std::fixed;
      sstream << dblVal << " ";
      
      switch(exp)
      {
       	case 0:
          sstream << "f"; break;
        case 1:
          sstream << "p"; break;
        case 2:
          sstream << "n"; break;
        case 3:
          sstream << "u"; break;
        case 4:
          sstream << "m"; break;
        case 6:
          sstream << "k";  break;
        case 7:
          sstream << "M";  break;
        case 8:
          sstream << "G";  break;
        case 9:
          sstream << "T";  break;
                    
      }
      
      sstream << m_unit;      
  }
        
  return(sstream.str());
}

bool CSCVisualizeAttrDbl::setValue(const std::string &value)
{
   istringstream sstream;
   std::string  unitString;
   double		dblVal, factor = 1.0;
   
   sstream.str(value); 
   
   sstream >> dblVal;
   sstream >> unitString;
   
   if(unitString != m_unit && unitString.size() > 0)
   {
     if (unitString[0] == 'f')
       factor = 1e-15;          
     if (unitString[0] == 'p')
       factor = 1e-12;       
     if (unitString[0] == 'n')
       factor = 1e-9;        
     if (unitString[0] == 'u')
       factor = 1e-6;       
     if (unitString[0] == 'm')
       factor = 1e-3;
     if (unitString[0] == 'k')
       factor = 1e3;
     if (unitString[0] == 'K')
       factor = 1e3;  
     if (unitString[0] == 'M')
       factor = 1e6;     
     if (unitString[0] == 'G')
       factor = 1e9;
     if (unitString[0] == 'T')
       factor = 1e12;     
   }
       
   
   m_value = dblVal * factor;
   
   return true;
}




bool CSCVisualizeAttrDbl::setValue(double value)
{
    m_value = value;
    return true;
}

double CSCVisualizeAttrDbl::getDouble() const
{
    return m_value;
}


CSCVisualizeAttrString::CSCVisualizeAttrString(const std::string &name, signed int parnum, const std::string &defaultValue) :
        CSCVisualizeAttr(name, parnum),  m_value(defaultValue)
{
    
}


CSCVisualizeAttr* CSCVisualizeAttrString::clone()
{
    return new CSCVisualizeAttrString(*this);
}


std::string CSCVisualizeAttrString::toString() const
{
   return(m_value);    
}

std::string CSCVisualizeAttrString::getValue() const
{
   return(m_value);    
}


bool CSCVisualizeAttrString::setValue(const std::string &value)
{
   m_value = value;
   return true;
}


CSCVisualizeAttrEnum::CSCVisualizeAttrEnum(const std::string &name, signed int parnum, signed int defaultValue, CSCVisualizeEnumConversion *conversion ) :
        CSCVisualizeAttr(name, parnum),  m_value(defaultValue), m_conversion(conversion)
{
    
}


CSCVisualizeAttr* CSCVisualizeAttrEnum::clone()
{
    return new CSCVisualizeAttrEnum(*this);
}


std::string CSCVisualizeAttrEnum::toString() const
{
   ostringstream sstream;    

   sstream << m_value; 
   
   return(sstream.str());    
}

std::string CSCVisualizeAttrEnum::getValue() const
{
   return (m_conversion->longToString(m_value));      
}


bool CSCVisualizeAttrEnum::setValue(const std::string &value)
{
   m_value = m_conversion->stringToLong(value);

   return true;
}


bool CSCVisualizeAttrEnum::setValue(signed int value)
{
    m_value = value;
    return true;
}

signed int CSCVisualizeAttrEnum::getLong() const
{
    return m_value;
}




CSCVisualizeAttrCollection::CSCVisualizeAttrCollection()
{
    
}

CSCVisualizeAttrCollection::~CSCVisualizeAttrCollection()
{
    clear();
}
     

void CSCVisualizeAttrCollection::clear()
{
	map<string, CSCVisualizeAttr*>::iterator it = m_attrs.begin();
    
    while (it != m_attrs.end()) 
    {
        delete (*it).second;
        ++it;
    }     
    
    m_attrs.clear();
    m_attrsLong.clear();
}
 
 
void CSCVisualizeAttrCollection::addDoubleAttr(const std::string &name, signed int parnum, double defaultValue, const std::string &unit, short precission)
{
   m_attrs[name] = new CSCVisualizeAttrDbl(name, parnum, defaultValue, unit, precission);
   m_attrsLong[parnum] =  m_attrs[name];
}

   
void CSCVisualizeAttrCollection::addULongAttr(const std::string &name, signed int parnum, unsigned int defaultValue)
{
   m_attrs[name] = new CSCVisualizeAttrULong(name, parnum, defaultValue);
   m_attrsLong[parnum] =  m_attrs[name];   
}
   

void CSCVisualizeAttrCollection::addEnumAttr(const std::string &name, signed int parnum, signed int defaultValue, CSCVisualizeEnumConversion *conversion)
{
   m_attrs[name] = new CSCVisualizeAttrEnum(name, parnum, defaultValue, conversion);
   m_attrsLong[parnum] =  m_attrs[name];   
}

void CSCVisualizeAttrCollection::addStringAttr(const std::string &name, signed int parnum, const std::string &defaultValue)
{
   m_attrs[name] = new CSCVisualizeAttrString(name, parnum, defaultValue);
   m_attrsLong[parnum] =  m_attrs[name];   
}


CSCVisualizeEnumConversion::CSCVisualizeEnumConversion(const std::string &name)
{
	m_name = name;    
}

CSCVisualizeEnumConversion::~CSCVisualizeEnumConversion()
{
    
}

signed int CSCVisualizeEnumConversion::stringToLong(const std::string &enumString)
{
   map<std::string, signed int>::iterator pos;
   pos = m_stringMap.find(enumString);
   if(pos != m_stringMap.end()) {
       return (*pos).second;
   } else {
	   istringstream sstream;
	   signed int value;   
	   sstream.str(enumString); 
	   sstream >> value;
       return value;
   }      
}

std:: string CSCVisualizeEnumConversion::longToString(signed int enumLong)
{
    
   map<signed int, std::string>::iterator pos;
   pos = m_longMap.find(enumLong);
   if(pos != m_longMap.end()) {
       return (*pos).second;
   } else {
        ostringstream sstream;    
	    sstream << enumLong; 
	    return(sstream.str()); 
   }    
            
}


void CSCVisualizeEnumConversion::addPair(signed int valueLong, const std::string &valueString)
{
    m_longMap[valueLong] = valueString;
    m_stringMap[valueString] = valueLong;
}


CSCVisualizeEnumConversionGateControl::CSCVisualizeEnumConversionGateControl() : CSCVisualizeEnumConversion("GateControl")
{
   addPair(GATE_NOCHANGE, "GATE_NOCHANGE");
   addPair(GATE_ON, "GATE_ON");
   addPair(GATE_OFF, "GATE_OFF");
   addPair(GATE_EXTERNAL, "GATE_EXTERNAL");
   addPair(GATE_TIMER, "GATE_TIMER");
   addPair(GATE_EXTERNAL_INVERTED, "GATE_EXTERNAL_INVERTED");
   addPair(GATE_TIMER_INVERTED, "GATE_TIMER_INVERTED");
}

CSCVisualizeEnumConversionConnectStatus::CSCVisualizeEnumConversionConnectStatus() : CSCVisualizeEnumConversion("ConnectStatus")
{
   addPair(DISCONNECT, "DISCONNECT");
   addPair(CONNECT, "CONNECT");
   addPair(CONNECT_PATTERN, "CONNECT_PATTERN");
   addPair(UNKNOWN_CONNECTSTATUS, "UNKNOWN_CONNECTSTATUS"); 
}

CSCVisualizeEnumConversionMeasMode::CSCVisualizeEnumConversionMeasMode() : CSCVisualizeEnumConversion("MeasMode")
{
   addPair(MEAS_VOLTAGE, "MEAS_VOLTAGE");
   addPair(MEAS_CURRENT, "MEAS_CURRENT");
   addPair(MEAS_DIFF_V, "MEAS_DIFF_V");
   addPair(MEAS_BUS, "MEAS_BUS");
   addPair(MEAS_TEMP, "MEAS_TEMP");         
   addPair(MEAS_METER, "MEAS_METER");      
}

CSCVisualizeEnumConversionSampleMode::CSCVisualizeEnumConversionSampleMode() : CSCVisualizeEnumConversion("SampleMode")
{
   addPair(SAMPLE_AVERAGE, "SAMPLE_AVERAGE");
   addPair(SAMPLE_CAPTURE, "SAMPLE_CAPTURE");
}

CSCVisualizeEnumConversionSlewRateSetting::CSCVisualizeEnumConversionSlewRateSetting() : CSCVisualizeEnumConversion("SlewRateSetting")
{
   addPair(SLEW_SLOW,   "SLEW_SLOW");
   addPair(SLEW_NORMAL, "SLEW_NORMAL");
   addPair(SLEW_FAST, "SLEW_FAST");   
}
   
CSCVisualizeEnumConversionCompensationSetting::CSCVisualizeEnumConversionCompensationSetting() : CSCVisualizeEnumConversion("CompensationSetting")
{
   addPair(COMP_VERY_SLOW,   "COMP_VERY_SLOW");
   addPair(COMP_SLOW,   "COMP_SLOW");
   addPair(COMP_NORMAL,   "COMP_NORMAL");
   addPair(COMP_FAST,   "COMP_FAST");
   addPair(COMP_VERY_FAST,   "COMP_VERY_FAST");
}  

CSCVisualizeAttr * CSCVisualizeAttrCollection:: operator[](const std::string &name)
{
   map<string, CSCVisualizeAttr*>::iterator pos;
   pos = m_attrs.find(name);
   if(pos != m_attrs.end()) {
       return (*pos).second;
   } else {
       std::cerr << "CSCVisualizeAttrCollection:: operator[] No attribute with name " << name << std::endl;
       return 0;
   }
}
   

const CSCVisualizeAttr * CSCVisualizeAttrCollection:: operator[](const std::string &name) const
{
   map<string, CSCVisualizeAttr*>::const_iterator pos;
   pos = m_attrs.find(name);
   if(pos != m_attrs.end()) {
       return (*pos).second;
   } else {
       std::cerr << "CSCVisualizeAttrCollection:: operator[] No attribute with name " << name << std::endl;       
       return 0;
   }
}


CSCVisualizeAttr * CSCVisualizeAttrCollection:: operator[](signed int parNum)
{
   map<signed int, CSCVisualizeAttr*>::iterator pos;
   pos = m_attrsLong.find(parNum);
   if(pos != m_attrsLong.end()) {
       return (*pos).second;
   } else {
       std::cerr << "CSCVisualizeAttrCollection:: operator[] No attribute with id " << parNum << std::endl;
       return 0;
   }
}
   

const CSCVisualizeAttr * CSCVisualizeAttrCollection:: operator[](signed int parNum) const
{
   map<signed int, CSCVisualizeAttr*>::const_iterator pos;
   pos = m_attrsLong.find(parNum);
   if(pos != m_attrsLong.end()) {
       return (*pos).second;
   } else {
       std::cerr << "CSCVisualizeAttrCollection:: operator[] No attribute with id " << parNum << std::endl;       
       return 0;
   }
}

void CSCVisualizeAttrCollection::toXml(DOMElement *parent)
{
    map<string, CSCVisualizeAttr*>::iterator it = m_attrs.begin();
    
    while (it != m_attrs.end()) 
    {
	    parent->setAttribute(X((*it).first.c_str()) ,  X((*it).second->toString().c_str()));
        ++it;
    }
}

CSCVisualizeAttrCollection& CSCVisualizeAttrCollection::operator=(const CSCVisualizeAttrCollection& source)
{
    if(&source == this)
        return *this;
    
    clear();
    
    map<string, CSCVisualizeAttr*>::const_iterator it = source.m_attrs.begin();
    
    while (it != source.m_attrs.end()) 
    {  
        
	   CSCVisualizeAttr *attr = (*it).second->clone();        
       m_attrs[(*it).first] = attr;
       m_attrsLong[attr->getParnum()] = attr;
	   ++it;
    }         
    
    return *this;
}


/*****************************************************************************
 ****************************************************************************/


/*****************************************************************************
 ** Protected Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/




/*****************************************************************************
 ** Private Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/
