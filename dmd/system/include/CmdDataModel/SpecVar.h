#ifndef INCLUDE_SHMOOENGINE_CSCSpecVar_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecVar_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"


// This is spec block collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBE0052
class CSCSpecVar : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC90134
   CSCSpecVar &operator=(CSCSpecVar &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC9013D
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC9013F
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC90149
    virtual void unmarshal(DOMElement * rootElement);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

   // check if the var expression matches the current object.
   //##ModelId=41B0ADC9017A
    bool isMatch(CSCSpecVar *specVar);


    //##ModelId=41B0ADC901C1
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecVar; }

    //##ModelId=41B0ADC901CA
   CSCSpecVar() :
      m_buffer(""),
      m_name(""),
      m_expr(""),
      m_minExpr(""),
      m_maxExpr(""),
      m_typExpr(""),
      m_measExpr(""),
      m_typValue(0),
      m_minValue(0),
      m_maxValue(0),
      m_measValue(0),
      m_srchStart(CSC::DMD::UNUSED_DOUBLE),
      m_srchStop(CSC::DMD::UNUSED_DOUBLE),
      m_srchResolution(CSC::DMD::UNUSED_DOUBLE),
      m_srchMethod(CSC::DMD::BINARY),
      m_srchMethodSet(false),
      m_shmooStart(CSC::DMD::UNUSED_DOUBLE),
      m_shmooStop(CSC::DMD::UNUSED_DOUBLE),
      m_shmooResolution(CSC::DMD::UNUSED_DOUBLE),
      m_stilOrder(0),
      m_block(""),
      m_cat("")
   {
	   m_srchStep = 50;
	   m_shmooStep = 50;
	   m_srchResult = 0;
   }

    //##ModelId=41B0ADC901CB
   CSCSpecVar(const std::string &name): 
      m_buffer(""),
      m_name(name),
      m_expr(""),
      m_minExpr(""),
      m_maxExpr(""),
      m_typExpr(""),
      m_measExpr(""),
      m_typValue(0),
      m_minValue(0),
      m_maxValue(0),
      m_measValue(0),
      m_srchStart(CSC::DMD::UNUSED_DOUBLE),
      m_srchStop(CSC::DMD::UNUSED_DOUBLE),
      m_srchResolution(CSC::DMD::UNUSED_DOUBLE),
      m_srchMethod(CSC::DMD::BINARY),
      m_srchMethodSet(false),
      m_shmooStart(CSC::DMD::UNUSED_DOUBLE),
      m_shmooStop(CSC::DMD::UNUSED_DOUBLE),
      m_shmooResolution(CSC::DMD::UNUSED_DOUBLE),
      m_stilOrder(0),
      m_block(""),
      m_cat("")
   {
	   m_srchStep = 50;
	   m_shmooStep = 50;
	   m_srchResult = 0;
   }
   CSCSpecVar(const std::string &name, const int stilOrder):
      m_buffer(""), 
      m_name(name), 
      m_expr(""), 
      m_minExpr(""), 
      m_maxExpr(""), 
      m_typExpr(""), 
      m_measExpr(""), 
      m_typValue(0), 
      m_minValue(0), 
      m_maxValue(0), 
      m_measValue(0),
      m_srchStart(CSC::DMD::UNUSED_DOUBLE),
      m_srchStop(CSC::DMD::UNUSED_DOUBLE),
      m_srchResolution(CSC::DMD::UNUSED_DOUBLE),
      m_srchMethod(CSC::DMD::BINARY),
      m_srchMethodSet(false),
      m_shmooStart(CSC::DMD::UNUSED_DOUBLE),
      m_shmooStop(CSC::DMD::UNUSED_DOUBLE),
      m_shmooResolution(CSC::DMD::UNUSED_DOUBLE),
      m_stilOrder(stilOrder),
      m_block(""),
      m_cat("")
   {
	   m_srchStep = 50;
	   m_shmooStep = 50;
	   m_srchResult = 0;
   }


   void setStilOrder(const int order) { m_stilOrder = order; }
   int getStilOrder() const { return m_stilOrder; }
    //##ModelId=41B0ADC901D3
   void setName(const std::string &name) { m_name = name; }
    
    //##ModelId=41B0ADC901DD
   std::string  getName() const { return m_name; }

   void setType(const std::string &type) { m_type = type; }
   const std::string& getType() const { return m_type; }

    //##ModelId=41B0ADC901DF
   void setExpr(const std::string &expr) { m_expr = expr; }

    //##ModelId=41B0ADC901E8
   std::string getExpr() const { return m_expr; }

    //##ModelId=41B0ADC901F1
   void setMinExpr(const std::string &expr) { m_minExpr = expr;
   }

    //##ModelId=41B0ADC901F3
   std::string getMinExpr() const { return m_minExpr;
   }
    //##ModelId=41B0ADC901FC
   void setMaxExpr(const std::string &expr) { m_maxExpr = expr; }

    //##ModelId=41B0ADC90206
   std::string getMaxExpr() const { return m_maxExpr; }

    //##ModelId=41B0ADC90210
   void setTypExpr(const std::string &expr) { m_typExpr = expr; }

    //##ModelId=41B0ADC90212
   std::string getTypExpr() const { return m_typExpr; }

    //##ModelId=41B0ADC9021B
   void setMeasExpr(const std::string &expr) { m_measExpr = expr; }

    //##ModelId=41B0ADC90224
   std::string getMeasExpr() const { return m_measExpr; }

    //##ModelId=41B0ADC90226
   void setTypValue(const double value, unsigned int site) { 
      if (! m_typValue ) {
         m_typValue = new CSCCmdValueSiteMap;
      }
      m_typValue->setValue(value, site);
   }
    //##ModelId=41B0ADC9022F
   double getTypValue(unsigned int site) const { 
      if ( m_typValue) {
         return m_typValue->getValue(site);
      }
      else {
         return 0;
      }
   }

   void setMinValue(const double value, unsigned int site) { 
      if ( !m_minValue ) {
         m_minValue = new CSCCmdValueSiteMap;
      }
      m_minValue->setValue(value, site) ;
   }
   double getMinValue(unsigned site) const {
      if ( m_minValue ) {
         return  ( m_minValue->getValue(site));
      }
      else return 0;
   }
   void setMaxValue(const double value,unsigned int site) {
      if ( !m_maxValue ) {
         m_maxValue = new CSCCmdValueSiteMap;
      }
      m_maxValue->setValue(value, site);
   }
   double getMaxValue(unsigned int site) const { 
      if (m_maxValue) {
         return (m_maxValue->getValue(site));
      }
      else {
        return 0; 
      }
   }
   void setMeasValue(const double value, unsigned int site) { 
      if ( !m_measValue ) {
         m_measValue = new CSCCmdValueSiteMap;
      }
      m_measValue->setValue(value, site); 
   }
   double getMeasValue(unsigned int site) const {  
      if ( m_measValue ) {
         return m_measValue->getValue(site);
      }
      else {
         return 0;
      }
   }

   void setValue(CSCCmdValueSiteMap * value, const CSC::DMD::CSCSpecValueType type) {
      switch ( type ) {
           case CSC::DMD::SPEC_TYP:
           default:
               m_typValue = value;
               break;
           case CSC::DMD::SPEC_MIN:
               m_minValue = value;
               break;
           case CSC::DMD::SPEC_MAX:
               m_maxValue = value;
               break;
           case CSC::DMD::SPEC_MEAS:
               m_measValue = value;
               break;
           }
      }
   CSCCmdValueSiteMap * getValue(const CSC::DMD::CSCSpecValueType type) {
      switch (type) {
         case CSC::DMD::SPEC_TYP:
         default: 
            return m_typValue; 
         case CSC::DMD::SPEC_MIN: 
            return m_minValue; 
         case CSC::DMD::SPEC_MAX: 
            return m_maxValue; 
         case CSC::DMD::SPEC_MEAS: 
            return m_measValue; 
      } 
   }

   void setSearchStart(const double start) { m_srchStart = start; }
   double getSearchStart() const { return m_srchStart; }
   void setSearchStop(const double stop) { m_srchStop = stop; }
   double getSearchStop() const { return m_srchStop; }
   void setSearchResolution(const double resolution) { m_srchResolution = resolution; }
   double getSearchResolution()const  { return m_srchResolution; }
   void setSearchMethod(const CSC::DMD::CSCSearchMethod method) {
   m_srchMethod = method;
   m_srchMethodSet = true;
  }
   bool isSearchMethodSet() const { return m_srchMethodSet; }
   CSC::DMD::CSCSearchMethod const getSearchMethod() const { return m_srchMethod; }
   void setShmooStart(const double start) { m_shmooStart = start; }
   double getShmooStart() const { return m_shmooStart; }
   void setShmooStop(const double stop) { m_shmooStop = stop; }
   double getShmooStop()const  { return m_shmooStop; }
   void setShmooResolution(const double resolution) { m_shmooResolution = resolution; }
   double getShmooResolution()const  { return m_shmooResolution; }
   void setSearchStartExpr(const std::string &startExpr) { m_srchStartExpr = startExpr; }
   std::string getSearchStartExpr()const  { return m_srchStartExpr; }
   void setSearchStopExpr(const std::string &stopExpr) { m_srchStopExpr = stopExpr; }
   std::string getSearchStopExpr()const  { return m_srchStopExpr; }
   void setSearchResolutionExpr(const std::string & resolutionExpr) { m_srchResolutionExpr = resolutionExpr; }
   std::string getSearchResolutionExpr()const  { return m_srchResolutionExpr; }
   void setShmooStartExpr(const std::string &startExpr) { m_shmooStartExpr = startExpr; }
   std::string getShmooStartExpr() const { return m_shmooStartExpr; }
   void setShmooStopExpr(const std::string & stopExpr) { m_shmooStopExpr = stopExpr; }
   std::string getShmooStopExpr() const { return m_shmooStopExpr; }
   void setShmooResolutionExpr(const std::string & resolutionExpr) { m_shmooResolutionExpr = resolutionExpr; }
   std::string getShmooResolutionExpr() const { return m_shmooResolutionExpr; }
   
   void setSpecBlock(const std::string &block) { m_block = block; }

   std::string getSpecBlock() { return m_block; }

   void setCat(const std::string &cat) { m_cat = cat; }

   std::string getCat() { return m_cat; }


    //##ModelId=41B0ADC90239
   virtual ~CSCSpecVar();

   virtual std::string toSTILString()const;
   
   // GEO
   std::string varUserKeywords() const;
   virtual std::vector<CSC::DMD::CSCSpecValueType> toUserKeywords() const;

   //------------------------------------------------------------------------------------
   void setValueType(CSC::DMD::CSCSpecValueType type) { m_valType = type; }
   CSC::DMD::CSCSpecValueType getValueType() const { return m_valType; }

   void setSelectorName(const std::string& name) { m_selectorName = name; }
   std::string getSelectorName() const { return m_selectorName; }

   void setSearchResult(CSCCmdValueSiteMap* siteMap) {
	   delete m_srchResult;
	   if (siteMap!=0) {
		   m_srchResult = new CSCCmdValueSiteMap;
		   *m_srchResult = *siteMap; 
	   }
	}
   CSCCmdValueSiteMap* getSearchResult() const { return m_srchResult; }


	unsigned int getSearchStep(){return m_srchStep;}


	unsigned int getShmooStep(){return m_shmooStep;}
	

private: 
    //##ModelId=41B0ADC9023B
    void clear();
    void copyData(CSCSpecVar &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC900D9
    std::string m_buffer;
   
    //##ModelId=41B0ADC900E3
   std::string m_name;
   std::string m_type;
   // this includes all expressions: min, max, typ.
   //##ModelId=41B0ADC900ED
    std::string m_expr; 
    //##ModelId=41B0ADC900F7
   std::string m_minExpr;
    //##ModelId=41B0ADC90101
   std::string m_maxExpr;
    //##ModelId=41B0ADC9010B
   std::string m_typExpr;
    //##ModelId=41B0ADC90115
   std::string m_measExpr;
    //##ModelId=41B0ADC9011F
   CSCCmdValueSiteMap *m_typValue;
   CSCCmdValueSiteMap *m_minValue;
   CSCCmdValueSiteMap *m_maxValue;
   CSCCmdValueSiteMap *m_measValue;
   double m_srchStart;
   double m_srchStop;
   double m_srchResolution;
   CSC::DMD::CSCSearchMethod m_srchMethod;

	//
	// Typical of Diamond enums, there is no "no value" value.  So m_srchMethod
	// is always BINARY or LINEAR regardless if it was set.  This makes
	// saving to STIL difficult because you only want to save value if it
	// was really set.  Hence, m_srchMethodSet.  Ugly, but necessary.
	//	
   bool m_srchMethodSet;  // NOT supported in marsharl or serialize.

   double m_shmooStart;
   double m_shmooStop;
   double m_shmooResolution;
   std::string m_srchStartExpr;
   std::string m_srchStopExpr;
   std::string m_srchResolutionExpr;
   std::string m_shmooStartExpr;
   std::string m_shmooStopExpr;
   std::string m_shmooResolutionExpr;
   int m_stilOrder;
   std::string m_block;
   std::string m_cat;

   CSC::DMD::CSCSpecValueType		m_valType;
   std::string						m_selectorName;
   unsigned int					m_srchStep;
   unsigned int					m_shmooStep;
   CSCCmdValueSiteMap				*m_srchResult;
};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecVar_H_HEADER_INCLUDED_C0009D2C */
