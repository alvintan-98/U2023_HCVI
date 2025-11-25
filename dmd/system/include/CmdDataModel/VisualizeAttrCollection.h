/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       VisializeAttrCollection.h
\par        Project:
               D-Panel Prototype  
\brief      Generic Visulize and Panel Interface
\author     B.Heibler
\par        $Date: 2007-04-11 11:42:28 +0200 (Wed, 11 Apr 2007) $
\version    1.0
\par        $Revision: 1912 $
\par        $URL: http://lux/repos/rd40/trunk/dmd/system/include/CmdDataModel/VisualizeAttrCollection.h $
\par        $Id: VisualizeAttrCollection.h 1912 2007-04-11 09:42:28Z bheibler $
 

This file contains the classes necessary to store the attributes of
the visilize classes in a generic way. Every attribute is accessed by a simple
tag. For faster access also a integer can be used as a reference. The
attributes also can be read and set as a string the conversion from to the
string is done by the attribute class. This makes the panels and the visulize
tool very simple. 

******************************************************************************
*/
 

 
#ifndef VISUALIZE_ATTR_COLLECTION_H
#define VISUALIZE_ATTR_COLLECTION_H
 
/*****************************************************************************
 **  Includes
 ****************************************************************************/

#include <string>
#include <map>
#include "xercesc/dom/DOMAttr.hpp"
#include "VisualizeCommonDef.h" 
 
/*****************************************************************************
 ****************************************************************************/

 
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 

 
/*****************************************************************************
 **
 **  Class Definition
 **
 ****************************************************************************/
 
/**
\brief Brief class description

Detailed description of the type

*/   

class CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversion(const std::string &name);
      virtual ~CSCVisualizeEnumConversion();
      virtual signed int stringToLong(const std::string &enumString);
      virtual std:: string longToString(signed int enumLong);
      void addPair(signed int valueLong, const std::string &valueString);
   private:
      std::string  m_name;
      std::map<signed int,std::string>  m_longMap;
      std::map<std::string,signed int>  m_stringMap;
};

/**
\brief Brief class description

Detailed description of the type

*/  

class CSCVisualizeEnumConversionGateControl : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionGateControl();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeEnumConversionConnectStatus : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionConnectStatus();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeEnumConversionMeasMode : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionMeasMode();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeEnumConversionSampleMode : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionSampleMode();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeEnumConversionSlewRateSetting : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionSlewRateSetting();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeEnumConversionCompensationSetting : public CSCVisualizeEnumConversion
{
   public:
      CSCVisualizeEnumConversionCompensationSetting();  
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeAttr
{
   public:
      CSCVisualizeAttr(const std::string &name, signed int parnum);
      virtual ~ CSCVisualizeAttr();   
      virtual std::string getValue() const = 0;
      virtual bool setValue(const std::string &value) = 0;
      virtual std::string toString() const = 0;
      virtual bool setValue(double value);
      virtual bool setValue(signed int value);   
      virtual bool setValue(unsigned int value);            
      virtual double getDouble() const;
      virtual signed int getLong() const;
      virtual unsigned int getULong() const;      
      signed int getParnum() { return m_parnum; };
      virtual CSCVisualizeAttr* clone() = 0;
      
   protected:
      std::string     m_name;
      signed int            m_parnum;
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeAttrDbl : public CSCVisualizeAttr
{
   public:
      CSCVisualizeAttrDbl(const std::string &name, signed int parnum, double defaultValue, const std::string &unit, short precission);
   
      std::string getValue() const;
      bool setValue(const std::string &value);
      std::string toString() const;
      
      bool setValue(double value);
      double getDouble() const;      

      virtual CSCVisualizeAttr* clone();   
                       
   private:
      double          m_value;
      std::string     m_unit;
      short           m_precission;
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeAttrLong : public CSCVisualizeAttr
{
   public:


      std::string getValue() const;
      bool setValue(const std::string &value);
      std::string toString() const;
      
      bool setValue(signed int value);
      signed int getLong() const;      

      virtual CSCVisualizeAttr* clone();   
                       
   private:
      signed int          m_value;
};

/**
\brief Brief class description

Detailed description of the type

*/  
class CSCVisualizeAttrULong : public CSCVisualizeAttr
{
   public:

      CSCVisualizeAttrULong(const std::string &name, signed int parnum, unsigned int defaultValue);
   
      std::string getValue() const;
      bool setValue(const std::string &value);
      std::string toString() const;
      
      bool setValue(unsigned int value);
      unsigned int getULong() const;      

      virtual CSCVisualizeAttr* clone();   
                       
   private:
      unsigned int          m_value;
};

/**
\brief Attribute to store enum value

*/ 
class CSCVisualizeAttrEnum : public CSCVisualizeAttr
{
   public:
      CSCVisualizeAttrEnum(const std::string &name, signed int parnum, signed int defaultValue, CSCVisualizeEnumConversion * converion );
   
      std::string getValue() const;
      bool setValue(const std::string &value);
      std::string toString() const;
      
      bool setValue(signed int value);
      signed int getLong() const;      

      virtual CSCVisualizeAttr* clone();   
                       
   private:
      signed int                       m_value;
      CSCVisualizeEnumConversion *m_conversion;
};

/**
\brief Attribute to store string value

*/ 
class CSCVisualizeAttrString : public CSCVisualizeAttr
{
   public:
      CSCVisualizeAttrString(const std::string &name, signed int parnum, const std::string &defaultValue);
   
      std::string getValue() const;
      bool setValue(const std::string &value);
      std::string toString() const;
  
      virtual CSCVisualizeAttr* clone();   
                       
   private:
      std::string        m_value;
};


/**
\brief Generic Container to store attributes in Visialize Data Handling Classes

*/ 
class CSCVisualizeAttrCollection
{
   public:
      CSCVisualizeAttrCollection();
      virtual ~CSCVisualizeAttrCollection();
      void clear();
            
      void addDoubleAttr(const std::string &name, signed int parnum, double defaultValue, const std::string &unit, short precission);


      void addULongAttr(const std::string &name, signed int parnum, unsigned int defaultValue);
      void addEnumAttr(const std::string &name, signed int parnum, signed int defaultValue, CSCVisualizeEnumConversion * conversion);
      void addStringAttr(const std::string &name, signed int parnum, const std::string &defaultValue);
        
      const CSCVisualizeAttr * operator[](const std::string &name) const;
      CSCVisualizeAttr * operator[](const std::string &name);
      const CSCVisualizeAttr * operator[](signed int parnum) const;
      CSCVisualizeAttr * operator[](signed int parnum);
       
      void toXml(xercesc_2_7::DOMElement *parent);
      
      CSCVisualizeAttrCollection& operator=(const CSCVisualizeAttrCollection& source);
      
   private:
      std::map<std::string,CSCVisualizeAttr*> m_attrs;
      std::map<signed int,CSCVisualizeAttr*> m_attrsLong;
};

 
  
/*****************************************************************************
 ****************************************************************************/ 
#endif
