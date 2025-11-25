#ifndef INCLUDE_SHMOOENGINE_CSCShmooPlotCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooPlotCollection_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "ShmooPlot.h"

// This is shmoo plot collection class. 
class CSCShmooPlotCollection : public CSCCmdResult
{
 public:


   CSCShmooPlotCollection &operator=(const CSCShmooPlotCollection &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooPlotCol; }

   CSCShmooPlotCollection(); 

   void addPlot(CSCShmooPlot* plot) { m_plots.push_back(plot); }
   std::vector <CSCShmooPlot *> getPlot() const  { return m_plots; }

   virtual ~CSCShmooPlotCollection();

  private:
    void copyData(const CSCShmooPlotCollection &inData);
   // output result buffer.
   std::string m_buffer;
   std::vector <CSCShmooPlot*> m_plots;
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooPlotCollection_H_HEADER_INCLUDED_C0009D2C */
