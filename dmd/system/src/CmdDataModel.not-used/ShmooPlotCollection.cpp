#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "ShmooPlotCollection.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.
string CSCShmooPlotCollection::toString()
{
	return "";
}

//
//put command name in XML doc.
//<ShmooPlotCollection>
//    <Plot Name = 'myPlot' >
//        <ShmooSetupCollection>
//             <ShmooSetup> 
//             ......
//             <\ShmooSetup>
//         <\ShmooSetupCollection>
//    <\Plot>
//</ShmooPlotCollection>        
void CSCShmooPlotCollection::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooPlotCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
	setDataName("Shmoo Plot");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
	
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCShmooPlot *>::iterator pos;
    if ( !m_plots.empty() ) {
		for ( pos = m_plots.begin(); pos != m_plots.end(); ++pos ) {
	   		CSCShmooPlot myPlot;
	    	std::string name = nodeFactory->getObjName(myPlot.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(*pos)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the command name. 
// <ShmooPlotCollection>
//   <ShmooSetupCollection>
//     <Setup name = "mySetup">
//          <Xparam name = "Period" start = "10.0e-9" stop = "100.0e-9" >
//              <Period Timing = "myTiming" Signal = "mySig"\>
//          <\Xparam>
//          <Yparam name = "Vih" start = "1.0" stop = "5.0" >
//              <Vih DCName = "myDC" Signal = "mySig" \>
//          <\Yparam>
//     <\Setup>
//   <\ShmooSetupCollection>
// <\ShmooPlotCollection>                 
void CSCShmooPlotCollection::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooPlotCollection::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);

    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *) subchild);
		if (dynamic_cast<CSCShmooPlot *>(param) != 0 ) {
            addPlot((CSCShmooPlot *)param);
		}
        XMLString::release(&name);
    }
}


CSCShmooPlotCollection::CSCShmooPlotCollection()
{
	m_plots.clear();
}

CSCShmooPlotCollection::~CSCShmooPlotCollection()
{
    vector <CSCShmooPlot *>::iterator pos;
    for ( pos = m_plots.begin(); pos != m_plots.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
	    }
    }
    m_plots.clear();
}

void CSCShmooPlotCollection::copyData(const CSCShmooPlotCollection &inData)
{
    vector <CSCShmooPlot *>::iterator pos;
    vector <CSCShmooPlot *> plots = inData.getPlot();
    CSCShmooPlot * myPlot;
    m_plots.clear();
    for ( pos = plots.begin(); pos != plots.end(); ++pos ) {
        myPlot = new CSCShmooPlot;
        *myPlot = *(*pos);
        addPlot(myPlot);
    }
}


CSCShmooPlotCollection &CSCShmooPlotCollection::operator=(const CSCShmooPlotCollection &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
