/*************************************************************************\    
* (c) Copyright 2009-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AllCommands.h" // Assure can build standalone
#include "cosmlib/string_util/OStreamFlags.h"
#include "cosmlib/xml/XmlParser.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/server/CapWorker.h"
#include "cosmos/cap/worker/server/RouteTree.h"
#include <string>
#include <iomanip>

using namespace LTXC;
using namespace Cosmos;
using namespace CapImpl;
//-------------------------------------------------------------------------------------------
namespace {
	// HelpCmds are on the ITA Common token tree.

	typedef std::set<std::string> StringSet;

	class HelpCmds : public Cosmos::CapDriver {

        bool _wasParsed;

		const CapRoute::Item *_item; // RouteTree item help requested on.
		const CapRoute::Node *_node; // RouteTree node help requested on.


		typedef double         (Cosmos::CapImpl::TokenSpec::*DSpec)(Cosmos::CapContext&) const;
		typedef Cosmos::long64 (Cosmos::CapImpl::TokenSpec::*LSpec)(Cosmos::CapContext&) const;

		void _accumMethodType(StringSet&, unsigned int mmask);

		double         _getDSpec(DSpec, Cosmos::CapContext&) const;
		Cosmos::long64 _getLSpec(LSpec, Cosmos::CapContext&) const;

		HelpCmds(Cosmos::CapFactory&);
		~HelpCmds() {}; // Only deletable by base-class destroy method.

		void getList (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getDescr(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void facDescr(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void exists  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void isNode  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void isLeaf  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void isArea  (const Cosmos::Token&, bool&, Cosmos::CapContext&);

		void hasParse(const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void hasIcept(const Cosmos::Token&, bool&, Cosmos::CapContext&);

		void getType(const Cosmos::Token&, std::string&,    Cosmos::CapContext&);
		void getToks(const Cosmos::Token&, std::string&,    Cosmos::CapContext&);
		void getMin (const Cosmos::Token&, double&,         Cosmos::CapContext&);
		void getMin (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
		void getMax (const Cosmos::Token&, double&,         Cosmos::CapContext&);
		void getMax (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
		void getLsb (const Cosmos::Token&, double&,         Cosmos::CapContext&);
		void getLsb (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);

		void setRoute(const Cosmos::CapRoute::Item *i, const Cosmos::CapRoute::Node *n) { 
			_item=i; _node=n; }

	public:
        class Factory : public Cosmos::CommonCapFactory {

            const Cosmos::CapRoute::Node *_helpRoot;

            HelpCmds *getDriver(Cosmos::CapContext&);

        public:
            Factory();
            ~Factory() {}

            const Cosmos::CapImpl::DriverDesc &getDescription() const;

            HelpCmds *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
            const Cosmos::CapRoute::Item *parsePath(Cosmos::Token&, const Cosmos::CapRoute::Node&, Cosmos::CapContext*);

        private: // Disallow any copies.
            Factory(const Factory&);
            Factory &operator=(const Factory&);
        };

	private: // Disallow any copies.
		HelpCmds(const HelpCmds&);
		HelpCmds &operator=(const HelpCmds&);
	};

	Cosmos::CapImpl::DriverDesc helpDescription("\
ITA Help driver: Register to the common tree so is available from any ItaArea.\n\
  It provides query of available tokens and type information, including min/max/lsb spec information.\n\
  Usage:  Help.<path.to.help>.<helpToken>");

	Cosmos::Token capRoot;
	Cosmos::Token commonRoot;
	
	Cosmos::Token    tHelpRoot  ("Help");
	Cosmos::CapImpl::CallbackToken tHelpList  ("Help.List",     "List of nodes (1 level down), '' if not a Node");
	Cosmos::CapImpl::CallbackToken tHelpDescr ("Help.Describe", "Full description string for the Node (XML format)");
	Cosmos::CapImpl::CallbackToken tFactDescr ("Help.Factory",  "CallBack Factory description (XML format)");

	Cosmos::CapImpl::CallbackToken tHelpExists("Help.Exists",         "Is a valid path in the routeTree");
	Cosmos::CapImpl::CallbackToken tHelpINode ("Help.IsNode",         "Further routing possible");
	Cosmos::CapImpl::CallbackToken tHelpICB   ("Help.IsCallback",     "Has callback capabilities");
	Cosmos::CapImpl::CallbackToken tHelpIArea ("Help.IsArea",         "Has area callback");

	Cosmos::CapImpl::CallbackToken tHelpHParse("Help.HasParsing",     "Has area supported custom parsing");
	Cosmos::CapImpl::CallbackToken tHelpHIcept("Help.HasIntercept",   "Has area interceptor");

	Cosmos::CapImpl::CallbackToken tHelpType  ("Help.Type",     "Type of callback: get/set[L,LL,D,B,O,S], '' if no callback");
	Cosmos::CapImpl::CallbackToken tHelpTokens("Help.Tokens",   "List of legal string values for setS type");
	Cosmos::CapImpl::CallbackToken tHelpMin   ("Help.Min",      "Min legal value, 0 if NA, for setL,LL,D,O types");
	Cosmos::CapImpl::CallbackToken tHelpMax   ("Help.Max",      "Max legal value, 0 if NA, for setL,LL,D,O types");
	Cosmos::CapImpl::CallbackToken tHelpLsb   ("Help.Lsb",      "Lsb value, 0 if NA, for setL,LL,D,O types");
	
    HelpCmds::Factory *self(0); // Instanciate (register) the calls.
}

//--------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void Cosmos::CapImpl::CapHelpCmdsInitialize() // Called from Dll at lib load time.
{
	self = new HelpCmds::Factory();
}

HelpCmds::Factory::Factory(): 
	CommonCapFactory("HelpCmds")	// HelpCommands are on the ITA Common token tree.
{
	capRoot    = Cosmos::Token(Cosmos::CapRoute::Node::getRootNode().getPath().c_str());
	commonRoot = Cosmos::Token(Cosmos::CapRoute::Node::getCommonNode().getPath().c_str());
	if (capRoot.empty())    capRoot    = Cosmos::Token("CAP");
	if (commonRoot.empty()) commonRoot = Cosmos::Token("Common");

	Cosmos::CapRoute::Node &node(Cosmos::CapRoute::Node::getCommonNode().createNode(tHelpRoot));
	node.registerParserCB(new Cosmos::CapRoute::TokenParser<Factory>(this, &Factory::parsePath));
	_helpRoot = &node;

	add(new Cosmos::CapDriverSCallback<HelpCmds,Factory>(tHelpList  ,this,0,&HelpCmds::getList ));
	add(new Cosmos::CapDriverSCallback<HelpCmds,Factory>(tHelpDescr ,this,0,&HelpCmds::getDescr));
	add(new Cosmos::CapDriverSCallback<HelpCmds,Factory>(tFactDescr ,this,0,&HelpCmds::facDescr));

	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpExists,this,0,&HelpCmds::exists ));
	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpINode ,this,0,&HelpCmds::isNode ));
	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpICB   ,this,0,&HelpCmds::isLeaf ));
	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpIArea ,this,0,&HelpCmds::isArea ));

	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpHParse,this,0,&HelpCmds::hasParse));
	add(new Cosmos::CapDriverBCallback<HelpCmds,Factory>(tHelpHIcept,this,0,&HelpCmds::hasIcept));

	add(new Cosmos::CapDriverSCallback<HelpCmds,Factory>(tHelpType  ,this,0,&HelpCmds::getType ));
	add(new Cosmos::CapDriverSCallback<HelpCmds,Factory>(tHelpTokens,this,0,&HelpCmds::getToks ));
	Cosmos::CapDriverAnyCallback<HelpCmds,Factory> *aCb;
	add(aCb = new Cosmos::CapDriverAnyCallback<HelpCmds,Factory>(tHelpMin,this));
	aCb->addLL(0, &HelpCmds::getMin);
	aCb->addD (0, &HelpCmds::getMin);
	add(aCb = new Cosmos::CapDriverAnyCallback<HelpCmds,Factory>(tHelpMax,this));
	aCb->addLL(0, &HelpCmds::getMax);
	aCb->addD (0, &HelpCmds::getMax);
	add(aCb = new Cosmos::CapDriverAnyCallback<HelpCmds,Factory>(tHelpLsb,this));
	aCb->addLL(0, &HelpCmds::getLsb);
	aCb->addD (0, &HelpCmds::getLsb);
}

HelpCmds *HelpCmds::Factory::getDriver(Cosmos::CapContext &cxt) 
{
	HelpCmds *dvr(static_cast<HelpCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new HelpCmds(*this));
    return dvr;
}

HelpCmds *HelpCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	HelpCmds *dvr(getDriver(cxt));
	if (!dvr->_wasParsed) dvr->setRoute(0, &cxt.getParentWorker().getRouter()); // Init to current location.
    else dvr->_wasParsed = false; // End of parse sequence, Clear for next access.
	return dvr;
}

const Cosmos::CapImpl::DriverDesc &HelpCmds::Factory::getDescription() const {
	return helpDescription;
}

const Cosmos::CapRoute::Item *HelpCmds::Factory::parsePath(Cosmos::Token &tok, 
                                                           const Cosmos::CapRoute::Node &rNode, Cosmos::CapContext *cxt)
{
	if (!cxt) return 0; // Cannot do anything without a context.

	std::string requestedPath, tstr;
	if (!tok.atEnd())
		for(; tok.more() || requestedPath.empty(); tok.next()) {
			if (!requestedPath.empty()) requestedPath += '.';
			requestedPath += tok.extractName(tstr);
		}
	const Cosmos::CapRoute::Item *helpItem(_helpRoot->findItem(tok, false, cxt));

	const Cosmos::CapRoute::Item *queryItem(0);
	const Cosmos::CapRoute::Node *queryNode(0);

	Cosmos::Token walker(requestedPath.c_str());
	if      (walker == capRoot) {
		queryNode = &Cosmos::CapRoute::Node::getRootNode();
		walker.next();
	}
	else if (walker == commonRoot) {
		queryNode = &Cosmos::CapRoute::Node::getCommonNode();
		walker.next();
	}
	else  // Start from current location.
		queryNode = &cxt->getParentWorker().getRouter();

	while(queryNode && !walker.atEnd()) {
		queryItem = queryNode->findItem(walker.extractName(tstr).c_str(), false, cxt);
		queryNode = (queryItem ? queryItem->node() : 0);
		if (queryItem) walker.next();
	}
	HelpCmds *dvr(getDriver(*cxt));
	dvr->setRoute(queryItem, queryNode);
    dvr->_wasParsed = true;

	if (helpItem &&
		(walker.atEnd() || // Good parse.
		 (tHelpExists == helpItem->getToken()))) // Exist check always returns.
		return helpItem;

	std::stringstream estr;
	if (!queryItem) {
		estr << "Unknown help path: "<<requestedPath<<std::endl;
		if (queryNode) {
			Cosmos::CapRoute::Node::StringSet sset;
			queryNode->listItems(sset);
			if (!sset.empty()) {
				estr<<"Valid nodes at: "<<queryNode->getPath()<<" =[ ";
				for(Cosmos::CapRoute::Node::StringSet::iterator itr(sset.begin()); itr != sset.end(); ++itr) {
					if (itr != sset.begin()) estr<<',';
					estr<<*itr;
				}
				estr<<" ]"<<std::endl;
			}
			else estr<<"Last valid node: "<<queryNode->getPath()<<std::endl;
		}
		else estr<<"Valid root nodes: [ "<<capRoot.str()<<','<<commonRoot.str()<<" ]"<<std::endl;
	}
	if (!helpItem) {
		if (!tok.empty()) estr << "Unrecognized help token: "<<tok.extractName(tstr)<<", available tokens: [ ";
		else estr << "Available help tokens: [ ";
		Cosmos::CapRoute::Node::StringSet sset;
		_helpRoot->listItems(sset);
		for(Cosmos::CapRoute::Node::StringSet::iterator itr(sset.begin()); itr != sset.end(); ++itr) {
			if (itr != sset.begin()) estr<<',';
			estr<<*itr;
		}
		estr<<" ]"<<std::endl
			<<"Help token usage: help.<path.to.describe>.<helpToken>"<<std::endl;
	}
	COSMOS_THROW(Cosmos::RuntimeError, "Unknown token", estr.str());
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
HelpCmds::HelpCmds(Cosmos::CapFactory &parent)
	: CapDriver(parent), _wasParsed(0), _item(0), _node(0)
{
}

//--------------------------------------------------------------------------------------------
double HelpCmds::_getDSpec(DSpec spec, Cosmos::CapContext &cxt) const 
{
	double val(0);
	if (_item) {
		const Cosmos::CapRoute::Capability &rCap(_item->getCap());
		if (rCap.getCB()) val = (rCap.getCB()->getSpec().*spec)(cxt);
	}
	return val;
}

//--------------------------------------------------------------------------------------------
Cosmos::long64 HelpCmds::_getLSpec(LSpec spec, Cosmos::CapContext &cxt) const
{
	Cosmos::long64 val(0);
	if (_item) {
		const Cosmos::CapRoute::Capability &rCap(_item->getCap());
		if (rCap.getCB()) val = (rCap.getCB()->getSpec().*spec)(cxt);
	}
	return val;
}

//--------------------------------------------------------------------------------------------
void HelpCmds::exists(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_node || _item);
}
void HelpCmds::isNode(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_node != 0);
}
void HelpCmds::isLeaf(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_item && (_item->getCap().getCB() != 0));
}
void HelpCmds::isArea(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_item && (_item->getCap().getCB() != 0));
}
//--------------------------------------------------------------------------------------------
void HelpCmds::hasParse(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_node && _node->getParser() != 0);
}
void HelpCmds::hasIcept(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = (_node && _node->getInterceptor() != 0);
}

//--------------------------------------------------------------------------------------------
void HelpCmds::getDescr(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt) {
	std::stringstream sstr;
	sstr<<Cosmos::OStreamFlags::xml;
	sstr<<"<Cosmos::CapRoute::Node";
	if(_item) sstr<<"=\""<<_item->getPath()<<"\"";
	sstr<<">"<<std::endl;

	if (_node) {
		sstr<<"<IsNode/>";
		if (_node->getParser() != 0)      sstr<<"<HasCustomParser/>";
		if (_node->getInterceptor() != 0) sstr<<"<HasTokenInterceptor/>";

		Cosmos::CapRoute::Node::StringSet sset;
		_node->listItems(sset);
		if (!sset.empty()) {
			sstr<<"<Cosmos::CapRoute::Items=\"";
			for(Cosmos::CapRoute::Node::StringSet::iterator itr(sset.begin()); itr != sset.end(); ++itr) {
				if (itr != sset.begin()) sstr<<',';
				sstr<<*itr;
			}
			sstr<<"\"/>"<<std::endl;
		}
	}

	const Cosmos::CapRoute::Capability emptyCap;
	const Cosmos::CapRoute::Capability &rCap(_item?_item->getCap():emptyCap);
	if (rCap.getCB()) {
		sstr<<"<AreaCB>";
		rCap.getCB()->describe(Cosmos::CapImpl::CallBack::TAll, sstr, "", cxt);
		sstr<<"</AreaCB>"<<std::endl;
	}
	sstr<<"</Cosmos::CapRoute::Node>"<<std::endl;
	
	std::string estr;
	Cosmos::XmlParser parseIt;
	Cosmos::XmlParser::IstreamWrapper istr(sstr,estr);
	Cosmos::XmlParser::TagSectionPtr xmlTree(parseIt.parseFile(istr));
	const Cosmos::XmlParser::ParseErrList &parseErrs(parseIt.getErrors());
	if (parseErrs.empty()) {
		std::stringstream ostr;
		xmlTree->printTree(ostr, 100, true);
		val = ostr.str(); // Return beautified Xml format if no errors.
	}
	else val = sstr.str(); // otherwise return raw output.
}

//--------------------------------------------------------------------------------------------
void HelpCmds::facDescr(const Cosmos::Token &t, std::string &val, Cosmos::CapContext &cxt) {
    std::stringstream sstr;
	if((_item != 0) && _item->getCap().anyCB()) {
        sstr<<Cosmos::OStreamFlags::xml;
        sstr<<"<Cosmos::CapRoute::FactoryDescription>"<<std::endl;
        _item->getCap().getCB()->getFactory().describe(sstr,cxt);
        sstr<<"</Cosmos::CapRoute::FactoryDescription>"<<std::endl;
        sstr<<"</Cosmos::CapRoute::Node>"<<std::endl;
	}
	
	std::string estr;
	Cosmos::XmlParser parseIt;
	Cosmos::XmlParser::IstreamWrapper istr(sstr,estr);
	Cosmos::XmlParser::TagSectionPtr xmlTree(parseIt.parseFile(istr));
	const Cosmos::XmlParser::ParseErrList &parseErrs(parseIt.getErrors());
	if (parseErrs.empty()) {
		std::stringstream ostr;
		xmlTree->printTree(ostr, 100, true);
		val = ostr.str(); // Return beautified Xml format if no errors.
	}
	else val = sstr.str(); // otherwise return raw output.
}

//--------------------------------------------------------------------------------------------
void HelpCmds::_accumMethodType(StringSet &sset, unsigned int mmask)
{
	for(unsigned int i=1; i != 0; i<<=1) 
		if ((i & mmask) != 0) 
			sset.insert(Cosmos::CapImpl::CallBack::getTypeName(i));
}

void HelpCmds::getType(const Cosmos::Token &, std::string &val, Cosmos::CapContext &cxt)
{
	val.clear();
	if (!_item) return;

	StringSet returnSet;
	const Cosmos::CapRoute::Capability &rCap(_item->getCap());
	if (rCap.getCB()) _accumMethodType(returnSet, rCap.getCB()->methodType());

	// Convert sorted token list back to comma separated list.
	for(StringSet::iterator itr(returnSet.begin()); itr != returnSet.end(); ++itr) {
		if (!val.empty()) val+=',';
		val+=*itr;
	}
}

//--------------------------------------------------------------------------------------------
void HelpCmds::getList(const Cosmos::Token &, std::string &val, Cosmos::CapContext &cxt)
{
	val.clear();
	Cosmos::CapRoute::Node::StringSet sset;
	if (_node) {
		_node->listItems(sset);
		if (!sset.empty()) {
			for(Cosmos::CapRoute::Node::StringSet::iterator itr(sset.begin()); itr != sset.end(); ++itr) {
				if (!val.empty()) val+=',';
				val+=*itr;
			}
		}
	}
	else if (!_item) {
		val = (capRoot.str()+ ',' +commonRoot.str());
	}
}

//--------------------------------------------------------------------------------------------
void HelpCmds::getToks(const Cosmos::Token &, std::string &val, Cosmos::CapContext &cxt)
{
	val.clear();
	if (!_item) return;

	const Cosmos::CapRoute::Capability &rCap(_item->getCap());
	if (rCap.getCB()) {
		const Cosmos::TokenCodeSet *tset(rCap.getCB()->getSpec().getTSet(&cxt));
		if (tset) val = tset->list();
		return;
	}
}

//--------------------------------------------------------------------------------------------
void HelpCmds::getMin(const Cosmos::Token &, double &val, Cosmos::CapContext &cxt) {
	val = _getDSpec(&Cosmos::CapImpl::TokenSpec::getDMin, cxt);
}

void HelpCmds::getMin(const Cosmos::Token &, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
	val = _getLSpec(&Cosmos::CapImpl::TokenSpec::getLMin, cxt);
}

void HelpCmds::getMax(const Cosmos::Token &, double &val, Cosmos::CapContext &cxt) {
	val = _getDSpec(&Cosmos::CapImpl::TokenSpec::getDMax, cxt);
}

void HelpCmds::getMax(const Cosmos::Token &, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
	val = _getLSpec(&Cosmos::CapImpl::TokenSpec::getLMax, cxt);
}

void HelpCmds::getLsb(const Cosmos::Token &, double &val, Cosmos::CapContext &cxt) {
	val = _getDSpec(&Cosmos::CapImpl::TokenSpec::getDLsb, cxt);
}

void HelpCmds::getLsb(const Cosmos::Token &, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
	val = _getLSpec(&Cosmos::CapImpl::TokenSpec::getLLsb, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
