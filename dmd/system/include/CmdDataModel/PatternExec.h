#ifndef INCLUDE_CSCPatternExec_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCPatternExec_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include <limits>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

class CSCPatternExec : public CSCCmdResult
{
 public:


   CSCPatternExec &operator=(const CSCPatternExec &data);

    virtual std::string toString();
    virtual void marshal(DOMElement * rootElement);
    virtual void unmarshal(DOMElement * rootElement);
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

   // check if the var expression matches the current object.
    bool isMatch(CSCPatternExec *patternExec);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::PatternExec; }

   CSCPatternExec() :
      m_buffer(""),
      m_name(""),
      m_internal(false),
      m_timing(""),
      m_dcLevels(""),
      m_hdvivis(""), 
      m_hdvipas(""),
	  m_hdvi(""),
      m_timingOrder(-1),
      m_dcLevelsOrder(-1),
      m_ppmuOrder(-1),
      m_dpsOrder(-1),
      m_visOrder(-1),
      m_hdvivisOrder(-1),
      m_hdvipasOrder(-1),
	   m_hdviOrder(-1),
	  m_patternBurst(""),
      m_APGSteering(""),
      m_DSMConfig(""),
      m_apgCaptureConfig(""),
      m_dcmCaptureSet(""),
	  m_lineNumber(std::numeric_limits<unsigned int>::max())
   {
   }

   CSCPatternExec(const std::string &name):
      m_buffer(""), 
      m_name(name), 
      m_internal(false),
      m_timing(""),
      m_dcLevels(""),
      m_hdvivis(""), 
      m_hdvipas(""),
	  m_hdvi(""),
      m_timingOrder(-1),
      m_dcLevelsOrder(-1),
      m_ppmuOrder(-1),
      m_dpsOrder(-1),
      m_visOrder(-1),
      m_hdvivisOrder(-1),
      m_hdvipasOrder(-1),
	   m_hdviOrder(-1),
	  m_patternBurst(""),
      m_APGSteering(""),
      m_DSMConfig(""),
      m_apgCaptureConfig(""),
      m_dcmCaptureSet(""),
	  m_lineNumber(std::numeric_limits<unsigned int>::max())
   {
   }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setInternal(const bool flag) { m_internal = flag; }

   bool getInternal()const { return m_internal; }

   static bool compareVectors(std::vector<std::string> data1, std::vector<std::string> data2);

   const std::string& getTimingName() const { return m_timing; }
   int getTimingOrder() const { return m_timingOrder; }
   const std::string& getDCLevelsName() const { return m_dcLevels; }
   int getDCLevelsOrder() const { return m_dcLevelsOrder; }
   const std::string& getPatternBurst() const { return m_patternBurst; }
   std::vector<std::string> getCats() const { return m_cats; }
   std::vector<std::string> getSelectors() const { return m_selectors; }
   void setCats(std::vector<std::string>&cats) { 
       m_cats = cats;
   }
   void setSelectors(std::vector<std::string>&selectors) {
       m_selectors = selectors;
   }

   void setTimingName(const std::string &name) { m_timing = name; }
   void setTimingOrder(int order) { m_timingOrder = order; }
   void setDCLevelsName(const std::string &name) { m_dcLevels = name; }
   void setDCLevelsOrder(int order) { m_dcLevelsOrder = order; }
   void setPinPMUName(const std::string &name) { m_ppmu = name; }
   void setPinPMUOrder(int order) { m_ppmuOrder = order; }
   std::string getPinPMUName() const { return m_ppmu; }
   int getPinPMUOrder() const { return m_ppmuOrder; }
   void setDPSName(const std::string &name) { m_dps = name; }
   void setDPSOrder(int order) { m_dpsOrder = order; }
   std::string getDPSName() const { return m_dps; }
   int getDPSOrder() const { return m_dpsOrder; }
   void setVISName(const std::string &name) { m_vis = name; }
   void setVISOrder(int order) { m_visOrder = order; }
   std::string getVISName() const { return m_vis; }
   int getVISOrder() const { return m_visOrder; }
   void setHDVIVISOrder(int order) { m_hdvivisOrder = order; }
   int getHDVIVISOrder() const { return m_hdvivisOrder; }
   void setHDVIPASOrder(int order) { m_hdvipasOrder = order; }
   int getHDVIPASOrder() const { return m_hdvipasOrder; }
   void setPatternBurst(const std::string &name) { m_patternBurst  = name; }
   void addCat(const std::string &name) {
      m_cats.push_back(name);
   }
   void addSelector(const std::string &name) {
      m_selectors.push_back(name);
   }
   void setAPGSteeringName(const std::string &name) { m_APGSteering = name; }
   std::string getAPGSteeringName() const { return m_APGSteering; }

   void setHDVIVISName(const std::string &name) { m_hdvivis = name; }
   std::string getHDVIVISName() const { return m_hdvivis; }

   void setHDVIPASName(const std::string &name) { m_hdvipas = name; }
   std::string getHDVIPASName() const { return m_hdvipas; }
   void setDSMConfigName(const std::string &name) { m_DSMConfig = name; }
   std::string getDSMConfigName() const { return m_DSMConfig; }
   void setAPGCaptureConfigName(const std::string &name) { m_apgCaptureConfig = name; }
   std::string getAPGCaptureConfigName() const { return m_apgCaptureConfig; }
   void setDCMCaptureSetName(const std::string &name) { m_dcmCaptureSet = name; }
   std::string getDCMCaptureSetName() const { return m_dcmCaptureSet; }

	void setLineNumber(unsigned int lineNo) { m_lineNumber = lineNo; }
	unsigned int getLineNumber() const { return m_lineNumber; }
    
   virtual ~CSCPatternExec();

   virtual std::string toSTILString()const;

   void setHDVIName(const std::string &name) { m_hdvi = name; }
   std::string getHDVIName() const { return m_hdvi; }
   void setHDVIOrder(int order) { m_hdviOrder = order; }
   int getHDVIOrder() const { return m_hdviOrder; }

   private: 
    void copyData(const CSCPatternExec &inData);


   // output result buffer.
  
    std::string m_buffer;
    std::string m_name;
    bool m_internal;
    std::string m_timing;
    std::string m_dcLevels;
    std::string m_ppmu;
    std::string m_dps;
    std::string m_vis;
    std::string m_hdvivis;
    std::string m_hdvipas;
    std::string m_hdvi;
    int m_timingOrder;
    int m_dcLevelsOrder;
    int m_ppmuOrder;
    int m_dpsOrder;
    int m_visOrder;
    int m_hdvivisOrder;
    int m_hdvipasOrder;
    int m_hdviOrder;
    std::string m_patternBurst;
    std::vector<std::string> m_selectors;
    std::vector<std::string> m_cats;
    std::string m_APGSteering;
    std::string m_DSMConfig;
    std::string m_apgCaptureConfig;
    std::string m_dcmCaptureSet;
	unsigned int m_lineNumber;  // NOT supported in marsharl or serialize.
};

extern std::ostream& operator<<(std::ostream& stream, const CSCPatternExec&
  object);

#endif /* INCLUDE_CSCPatternExec_H_HEADER_INCLUDED_C0009D2C */
