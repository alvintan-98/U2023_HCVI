/*************************************************************************\    
* (c) Copyright 2008-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CalData.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <unistd.h>         // for getpid
#include <sys/types.h>
#include <sys/stat.h>
#include <cstddef>
#include <iomanip>

//-----------------------------------------------------------------------------
using namespace LTXC;
using Core::CalData;	  // Our deliverable is the CalData mechanism.

//-------------------------------------------------------------------------------------------
namespace {
	//-------------------------------------------------------------------
	// Locals constants 
	const std::string         _emptyString;
	const std::string _sTimeFormat("%Y-%m-%d %H:%M:%S UTC");
	const Cosmos::KeyNameToken &_tIValue     (Cosmos::KeyNameToken::get("IVal",   true));
	const Cosmos::KeyNameToken &_tIArray     (Cosmos::KeyNameToken::get("IArr",   true));
	const Cosmos::KeyNameToken &_tDValue     (Cosmos::KeyNameToken::get("DVal",   true));
	const Cosmos::KeyNameToken &_tDArray     (Cosmos::KeyNameToken::get("DArr",   true));
	const Cosmos::KeyNameToken &_tIndex      (Cosmos::KeyNameToken::get("Idx",    true));
	const Cosmos::KeyNameToken &_tIndexNames (Cosmos::KeyNameToken::get("IdxNames", true));
	const Cosmos::KeyNameToken &_tDimension  (Cosmos::KeyNameToken::get("Dim",    true));
	const Cosmos::KeyNameToken &_tMap        (Cosmos::KeyNameToken::get("Map",    true));
	const Cosmos::KeyNameToken &_tNeedsUpdate(Cosmos::KeyNameToken::get("Upd",    true));
	const Cosmos::KeyNameToken &_tDateStamp  (Cosmos::KeyNameToken::get("Date",   true));
	const Cosmos::KeyNameToken &_tRevision   (Cosmos::KeyNameToken::get("Rev",    true));
	const Cosmos::KeyNameToken &_tTemperature(Cosmos::KeyNameToken::get("Temp",   true));
	const Cosmos::KeyNameToken &_tGenerator  (Cosmos::KeyNameToken::get("Gen",    true));
	const Cosmos::KeyNameToken &_tSwVersion  (Cosmos::KeyNameToken::get("SwVer",  true));
	const std::string _sBranch("Branch");
	const std::string _sTable ("Table");

	// UpdateType strings used with Upd attribute
	const CalData::Attribute  _nullAtt(Cosmos::KeyNameToken::get("",false));
	const CalData::Attribute  _atUpdClr (_tNeedsUpdate);
	const CalData::Attribute  _atUpdInit(_tNeedsUpdate,"Init");
	const CalData::Attribute  _atUpdUser(_tNeedsUpdate,"User");
	const CalData::Attribute  _atUpdDate(_tNeedsUpdate,"Date");
	const CalData::Attribute  _atUpdTemp(_tNeedsUpdate,"Temp");
	const CalData::Attribute  _atUpdCnfg(_tNeedsUpdate,"Config");
	const CalData::Attribute  _atUpdInact(_tNeedsUpdate,"Inactive");
	const CalData::Attribute  _atDim1   (_tDimension,"1");
	const CalData::Attribute  _atIVal1  (_tIValue,"1");
	const CalData::Attribute  _atDVal1  (_tDValue,"1");
	const CalData::Attribute  _atIArr0  (_tIArray,"0");
	const CalData::Attribute  _atDArr0  (_tDArray,"0");
	const CalData::Attribute  _atIValClr(_tIValue);
	const CalData::Attribute  _atDValClr(_tDValue);
	const CalData::Attribute  _atIArrClr(_tIArray);
	const CalData::Attribute  _atDArrClr(_tDArray);
	const CalData::Attributes _emptyAttribs;

	//-------------------------------------------------------------------
	// Local helper routines.
#ifdef _WINDOWS
	Cosmos::long64 convertTmToGmt(struct tm *tag) {
		return _mkgmtime(tag);
	}
	bool convertGmtToTm(struct tm *tag, const time_t *tval) {
		return (gmtime_s(tag, tval) == 0);
	}
#else
	Cosmos::long64 convertTmToGmt(struct tm *tag) {
		return timegm(tag);
	}
	bool convertGmtToTm(struct tm *tag, const time_t *tval) {
		return (gmtime_r(tval, tag) != 0);
	}
#endif

	std::string iToString(int val) {
		std::stringstream ss;
		ss<<val;
		return ss.str();
	}
	const char *findSep(const char *sptr, const char *eptr, bool more) {
		if (!sptr) return 0;
		for(const char *cptr(sptr); true; ) {
			if (cptr < eptr) {
				char c = *cptr++;
				if (c == 0) return more ? sptr : 0;
				if (!isspace(c)) {
					if (more && c == ',') return cptr;
					return sptr; // Unexpected condition.
				}
			}
			else if (more) return sptr;	// Bad condition, end if string detected.
			else return 0;		// Expected end found.
		}
	}
	const CalData::Attribute &getAttVal(const CalData::Attributes &atts, const Cosmos::NameToken &t) {
		for(int i(0); i < atts.size(); ++i) 
			if (atts[i].key() == t)
				return atts[i];
		return _nullAtt;
	}

	typedef std::map<Cosmos::KeyNameToken::KeyType, const Cosmos::KeyToken*> KeyNameMap;
	KeyNameMap _keyNameLookup; // Only do conversion once.
	const Cosmos::KeyToken &convertKey(const Cosmos::KeyNameToken &nk) {
		KeyNameMap::iterator itr(_keyNameLookup.find(nk.key()));
		if (itr == _keyNameLookup.end()) // Only do conversion once.
			itr = _keyNameLookup.insert(KeyNameMap::value_type
										(nk.key(), &Cosmos::KeyToken::get(nk.getName().c_str(), true))).first;
		return *itr->second;
	}

	std::string makeErrStr(const Cosmos::XmlParser::TagSection &t, const std::string &what) {
		std::stringstream sstr;
		sstr<<"ConvertErr in "<<t<<", at:"<<t.start()<<", for "<<what;
		return sstr.str();
	}
	int createXmlTag(std::ostream &ostr, const std::string &name, 
					 bool hasContent, const CalData::Attributes &atts) {
		ostr<<"<"<<name;
		int closeLen = name.size() +3;
		for(CalData::Attributes::const_iterator itr(atts.begin()); itr != atts.end(); ++itr)
			if (!itr->empty())	// Do not print empty attributes.
				ostr<<" "<<itr->key().getName()<<"='"<<itr->value()<<"'";

		if (hasContent) {
			ostr<<">";
			return closeLen;
		}
		ostr<<"/>";
		return 0; // No extra close token needed.
	}
	std::ostream &printOffs(std::ostream &ostr, int offs) {
		for(int i(0); i < offs; ++i) ostr.put(' ');
		return ostr;
	}

	//-------------------------------------------------------------------
	//-------------------------------------------------------------------
	// BranchElem is the hiearchy member of the CalData element.
	//  it structures the data as a std::map< token, Element >;
	//  The std::map is wrapped by the ManagedObject for 
	//   auto-magic memory management of the CalData::Element.
	class BranchElem : public CalData::Element {
		typedef Cosmos::ManagedObjectMap<Cosmos::KeyToken::Index, CalData::Element> ElemMap;
		const std::string _miscContent; // Contents saved to allow unknown future items to be saved.
		ElemMap _elemMap;

		~BranchElem() {}	// Only deletable by baseclass destroy method.

		ElemType  elemType() const { return CalData::Element::Branch; }
		bool isDataElement() const { return false; }

		//------------------------------------------
		class BranchItr : public TypeItr {
			ElemMap::const_iterator _itr;
			const ElemMap::const_iterator _etr;
		public:
			BranchItr(const BranchElem &elem):
				_itr(elem._elemMap.begin()), _etr(elem._elemMap.end()) { }
			~BranchItr() { }
			void                    next()       { if (!atEnd()) ++_itr; }
			bool                   atEnd() const { return _itr == _etr; }
			const CalData::Element *elem() const { return atEnd() ? 0 : _itr->second; }
		private: // Disallow copies of any kind.
			BranchItr(const BranchItr&);
			BranchItr &operator=(const BranchItr&);
		};
		virtual TypeItr *getIter() const { return new BranchItr(*this); }

		//------------------------------------------
		bool hasChange() const {
			if (Element::hasChange()) return true;
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr!=eitr; ++itr)
				if ((itr->second != 0) && itr->second->hasChange())
					return true; // Return as soon as we see a change.
			return false;		// If we got here there are no changes.
		}
		bool hasChange() { // Non const version remembers change flag.
			if (Element::hasChange()) return true;
			if (((const BranchElem*)this)->hasChange()) markChange();
			return Element::hasChange();
		}

		// Update request is only in leaves.
		void markForUpdate(int t) {
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) 
					itr->second->markForUpdate(t);
		}
		const CalData::Element *needsUpdate(int t) const {
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) {
					const CalData::Element *found(itr->second->needsUpdate(t));
					if (found) return found; // Return as soon as we see a need.
				}
			return 0;
		}
		bool isValid(unsigned int dayLimit) const {
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr!=eitr; ++itr)
				if ((itr->second != 0) && !itr->second->isValid(dayLimit))
					return false; // Return as soon as we see a non-valid entry.
			return true;
		}

		//------------------------------------------
		unsigned int memSize(bool goDeep) const {
			unsigned int size(Element::memSize());
			size += (_elemMap.size() * sizeof(ElemMap::value_type));
			size += _miscContent.size();
			if (!goDeep) return size;
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0)
					size += itr->second->memSize();
			return size;
		}
		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			int max(Element::accumInfo(depth, dInfo, uDates));
			dInfo.numBranch++; 
			if (_elemMap.size() > dInfo.maxBSize) dInfo.maxBSize = _elemMap.size();
			depth++;
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) {
					int x(itr->second->accumInfo(depth,dInfo,uDates));
					if (x > max) max = x;
				}
			return max;
		}
		void displayInfo(std::ostream &ostr, int dive, const std::string &offs) const {
			Element::displayInfo(ostr,dive,offs);
			if (--dive >= 0)
				for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
					if (itr->second != 0)
						itr->second->displayInfo(ostr, dive, offs);
		}
		void getKeys(CalData::Element::KeySet &keys) const {
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr != eitr; ++itr) 
				if (itr->second != 0)
					keys.insert(itr->first);
		}
		void getAttributes(CalData::Element::AttributeSet &atts) const {
			Element::getAttributes(atts); // Accum self atts.
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr != eitr; ++itr) 
				if (itr->second != 0) 
					itr->second->getAttributes(atts);
		}

		//-----------------------------------------------
		// Local object interface, returning a non-const (does not change self)
		//  element from a const interface.
		Element *_getElem(Cosmos::Token t) const {
			const BranchElem *node(this);
			for(; node != 0; t.next()) {
				Element *elem(node->_elemMap.find(Cosmos::KeyToken::SearchIndex(t)));
				if (!t.more()) return elem;	// No more tokens, return current.
				if (!elem) return 0; // No element, done.
				if (elem->elemType() != Branch) return 0; // Cannot traverse thru a nonBranch point.
				node = static_cast<BranchElem*>(elem);
			}
			return 0;
		}
		//------------------------------------------
		// Const and non-const find. Return type matches const'ness.
		const Element *find(const Cosmos::Token &loc) const {
			if (loc.empty()) return this;
			return _getElem(loc);
		}
		Element *find(const Cosmos::Token &loc) {
			if (loc.empty()) return this;
			return _getElem(loc);
		}

		//----------------------------------------------------------------------
		// Create element of specified type.  (Returns existing).
		Element &create(const Cosmos::Token &t, ElemType etype, char const *tableIndexNames) {
			if (t.more()) {
				std::ostringstream detail;
				detail<<"Multi value tokens not supported for creation. Token="<<t.c_str();
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "CalData:BranchElem:create() bad token", detail.str());
			}
			Element *elem(_elemMap.find(Cosmos::KeyToken::SearchIndex(t)));
			if (elem) {
				if (elem->elemType() == etype) {
					if (Table == etype)
						elem->mergeIndexNames(tableIndexNames);
					return *elem; // Return existing element.
				}

				std::ostringstream detail;
				detail<<"Element ["<<t.str()<<"] exist as " <<typeName(elem->elemType())
					  <<" requested "<<typeName(etype);
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "CalData:BranchElem:create() data type mis-match", detail.str());
			}
			// New entry needed, create and add it.
			elem = makeElement(Cosmos::KeyToken::get(t,false),etype);
			if (etype == Table) {
				elem->setAttribute(_atDim1);
				elem->mergeIndexNames(tableIndexNames);
			}
			merge(elem);		// Insert value in table.
			return *elem;		//  and return reference to it.
		}

		//----------------------------------------------------------------------
		void merge(Element *rhs) {
			if (!rhs) return;	// Never merge in an empty item.
			markChange();
			Element *pre(_elemMap.find(rhs->keyToken()));
			if (pre) rhs->setPredessor(pre);
			_elemMap.insert(rhs->keyToken(),rhs);
		}

		//----------------------------------------------------------------------
		void prune(Element &elem, const Cosmos::Token &loc) {
			Element *node(0);
			BranchElem *parent(this);
			Cosmos::Token t(loc);
			for(; parent != 0; t.next()) {
				node = parent->_elemMap.find(Cosmos::KeyToken::SearchIndex(t));
				if (!node || !t.more()) break; // No node, no more tokens, stop traverse.
				if (node->elemType() == Branch)
					parent = static_cast<BranchElem*>(node); // Set for next iteration.
				else {
					node =0; // Cannot traverse thru a nonBranch point.
					break;
				}
			}
			CalData::ElementPtr pre(node); // Save in ptr so will stay till end of method.
			if (!pre.valid() || (pre.get() != &elem))
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:BranchElem access error",
							 "prune(key) element mis-match");
			markChange();
			parent->_elemMap.insert(Cosmos::KeyToken::SearchIndex(t),0); // De-reference current entry.
		}

		//----------------------------------------------------------------------
		// Delta / statistics handling, recursively walk the tree.
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			BranchElem *diff (new BranchElem(keyToken(),attributes())); // Create a branch for the delta.
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr != eitr; ++itr) 
				if (itr->second != 0) // If we have a valid element, build up delta.
					diff->merge(itr->second->delta(rhs->find(itr->first.get())));
			return diff;
		}
		void accumValues(Cosmos::AccumValues &stats) const {
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr != eitr; ++itr)
				if (itr->second != 0)
					itr->second->accumValues(stats);
		}

		//----------------------------------------------------------------------
		// Print self and all children in condensed format.
		//  MaxLen < 0: output on 1 line.
		//  MaxLen = 0: 1 tag per line, with content on separate line
		void printXmlTree(std::ostream &out, CalData::Context &cxt, int maxLen, bool addCr, int offs) const
		{
			const CalData::DateStamp *calDate(dateStamp());
			if (calDate && cxt.dateStamp() && (*calDate == *cxt.dateStamp()))
				calDate=0; // Same as parent, use parents.

			bool forceMulti = (calDate != 0) || !_miscContent.empty();
			bool hasContent = !_elemMap.empty() || forceMulti;
			cxt.openTagBuf().clearData();
			createXmlTag(cxt.openTagBuf().OStr(), name(), hasContent, attributes());

			int myLen = (forceMulti     ? maxLen+1 : // CalDate/content forces multi-line.
						 (maxLen  <  0) ? maxLen   : // -1 prints all all on 1 line.
						 (!maxLen)      ? 1        : printLen(cxt, offs, maxLen));
			if (myLen <= maxLen) {
				cxt.openTagBuf().printData(out,offs);
				if (!_elemMap.empty()) {
					CalData::Context::DateStampPusher pusher(cxt, calDate);
					for(ElemMap::const_iterator itr(_elemMap.begin()), 
							eitr(_elemMap.end()); itr != eitr; ++itr)
						if (itr->second != 0)
							itr->second->printXmlTree(out,cxt,-1);

					out <<"</"<<name()<<">";
				}
				if (addCr) out <<std::endl;
				return;
			}
			// Print on separate lines,  L1:Open, L2+:content, End:Close
			cxt.openTagBuf().printData(out,offs)<<std::endl;
			if (hasContent) {
				int subOffs(offs+2);
				if (calDate) calDate->xmlPrint(out,cxt,subOffs,maxLen);
				if (!_elemMap.empty()) {
					CalData::Context::DateStampPusher pusher(cxt, calDate);
					for(ElemMap::const_iterator itr(_elemMap.begin()), 
							eitr(_elemMap.end()); itr != eitr; ++itr)
						if (itr->second != 0)
							itr->second->printXmlTree(out,cxt,maxLen,true,subOffs);

					if (!_miscContent.empty())
						printOffs(out,offs)<<_miscContent<<std::endl;
					printOffs(out,offs)<<"</"<<name()<<">"<<std::endl;
				}
			}
			if (getPredessor() != 0) // Recurse into predessor (if any) for printing.
				getPredessor()->printXmlTree(out, cxt, maxLen, addCr, offs);
		}
		// Calc print length, breaking out when limit is reached.
		unsigned int printLen(CalData::Context &cxt, unsigned int offs, int max) const {
			if (max < 1) return 1;
			if (!_miscContent.empty()) 
				return max+1; 	// Misc content triggers multi-line print.
			const CalData::DateStamp *calDate(dateStamp());
			if (calDate && (!cxt.dateStamp() || (*calDate != *cxt.dateStamp())))
				return max+1; 	// Datestamp print triggers multi-line print.
			if (getPredessor() != 0)
				return max+1; 	// Predessor data triggers multi-line print.

			unsigned int len = offs;
			len += tokenLen(!_elemMap.empty());
			if ((int)len > max) return len; // Break out as soon as limit reached.

			CalData::Context::DateStampPusher pusher(cxt, calDate);
			for(ElemMap::const_iterator itr(_elemMap.begin()), 
					eitr(_elemMap.end()); itr != eitr; ++itr)
				if (itr->second != 0) {
					len += itr->second->printLen(cxt,0,max-len);
					if ((int)len > max) return len; // Break out as soon as limit reached.
				}
			return len;
		}

		//----------------------------------------------------------------------
	public:
		BranchElem(const Cosmos::KeyToken &k, const CalData::Attributes &a, const char *s=""):
			Element(k,a), _miscContent(s) {
		}

	private: // Disallow copies of any kind.
		BranchElem(const BranchElem&);
		BranchElem &operator=(const BranchElem&);
	};

	//-------------------------------------------------------------------
	// TableElem is the index member of the CalData element.
	//  it structures the data as a std::vector< Element >;
	//  The std::vector is wrapped by the ManagedObject for 
	//   auto-magic memory management of the CalData::Element.
	class TableElem : public CalData::Element {
		// cannot use KeyToken which does not accept numeric.
		typedef Cosmos::ManagedObjectMap<Cosmos::PooledString, CalData::Element> ElemMap;
		ElemMap _elemMap;
		std::string _tokName; // Includes dimension.
		typedef std::vector<Cosmos::PooledString> IndexNameList;
		IndexNameList indexNames;

		~TableElem() {}	// Only deletable by baseclass destroy method.

		ElemType  elemType() const { return CalData::Element::Table; }
		bool isDataElement() const { return false; }

		//------------------------------------------
		class TableItr : public TypeItr {
			ElemMap::const_iterator _itr;
			const ElemMap::const_iterator _etr;
		public:
			TableItr(const TableElem &elem):
				_itr(elem._elemMap.begin()), _etr(elem._elemMap.end()) { }
			~TableItr() { }
			void                    next()       { if (!atEnd()) ++_itr; }
			bool                   atEnd() const { return _itr == _etr; }
			const CalData::Element *elem() const { return atEnd() ? 0 : _itr->second; }
		private: // Disallow copies of any kind.
			TableItr(const TableItr&);
			TableItr &operator=(const TableItr&);
		};
		virtual TypeItr *getIter() const { return new TableItr(*this); }

		//------------------------------------------
		bool hasChange() const {
			if (Element::hasChange()) return true;
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if ((itr->second != 0) && itr->second->hasChange())
					return true; // Return as soon as we see a change.
			return false;		// If we got here there are no changes.
		}
		bool hasChange() { // Non const version remembers change flag.
			if (Element::hasChange()) return true;
			if (((const TableElem*)this)->hasChange()) markChange();
			return Element::hasChange();
		}

		// Update request is only in leaves.
		void markForUpdate(int t) {
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) 
					itr->second->markForUpdate(t);
		}
		const Element *needsUpdate(int t) const {
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) {
					const CalData::Element *found(itr->second->needsUpdate(t));
					if (found) return found; // Return as soon as we see a need.
				}
			return 0;
		}
		bool isValid(unsigned int dayLimit) const {
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0 && !itr->second->isValid(dayLimit))
					return false; // Return as soon as we see a non-valid entry.
			return true;
		}
		void getAttributes(AttributeSet &atts) const {
			Element::getAttributes(atts); // Accum self atts.
			for(ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr != eitr; ++itr) 
				if (itr->second != 0) 
					itr->second->getAttributes(atts);
		}

		//------------------------------------------
		unsigned int memSize(bool goDeep) const {
			unsigned int size(Element::memSize());
			size += (_elemMap.size() * sizeof(ElemMap::value_type));
			size += _tokName.size();
			if (!goDeep) return size;
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0)
					size += itr->second->memSize();
			return size;
		}
		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			int max(Element::accumInfo(depth, dInfo, uDates));
			dInfo.numTable++; 
			if (_elemMap.size() > dInfo.maxTSize) dInfo.maxTSize = _elemMap.size();
			unsigned int dim(dimension());
			if (dim > dInfo.maxTDim) dInfo.maxTDim = dim;
			depth++;
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
				if (itr->second != 0) {
					int x(itr->second->accumInfo(depth,dInfo,uDates));
					if (x > max) max = x;
				}
			return max;
		}
		void displayInfo(std::ostream &ostr, int dive, const std::string &offs) const {
			Element::displayInfo(ostr,dive,offs);
			if (--dive >= 0)
				for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
					if (itr->second != 0)
						itr->second->displayInfo(ostr, dive, offs);
		}

		unsigned int numItems() const { return _elemMap.size(); }

		//------------------------------------------
		// Const and non-const find. Return type matches const'ness.
		const Element *find(const Cosmos::Token &loc) const {
			if (loc.empty()) return this;
			if (loc.more()) {
				std::ostringstream detail;
				detail<<"Multi value tokens not supported for creation. Token="<<loc.c_str();
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:TableElem:find() bad token", detail.str());
			}
			return _elemMap.find(Cosmos::PooledString(loc.c_str()));
		}
		Element *find(const Cosmos::Token &loc) {
			if (loc.empty()) return this;
			if (loc.more()) {
				std::ostringstream detail;
				detail<<"Multi value tokens not supported for creation. Token="<<loc.c_str();
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:TableElem:find() bad token", detail.str());
			}
			return _elemMap.find(Cosmos::PooledString(loc.c_str()));
		}
		const Element *find(unsigned int idx) const {
			return _elemMap.find(iToIndexName(idx));
		}
		Element *find(unsigned int idx) { // Non-const returns non-const value.
			return _elemMap.find(iToIndexName(idx));
		}

		//----------------------------------------------------------------------
		Element &create(Cosmos::Token const &t, ElemType etype, char const *tableIndexNames) {
			if (t.more()) {
				std::ostringstream detail;
				detail<<"Multi value tokens not supported for creation. Token="<<t.c_str();
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:TableElem:create() bad token", detail.str());
			}
			Element *elem(_elemMap.find(Cosmos::PooledString(t.c_str())));
			if (elem) {
				if (elem->elemType() == etype) {
					if (Table == etype)
						elem->mergeIndexNames(tableIndexNames);
					return *elem; // Return existing element.
				}

				std::ostringstream detail;
				detail<<"Element ["<<t.str()<<"] exist as " <<typeName(elem->elemType())
					  <<" requested "<<typeName(etype);
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "CalData:TableElem:create() data type mis-match", detail.str());
			}
			// New entry needed, create and add it.
			elem = makeElement(Cosmos::KeyToken::get(t,false),etype);
			if (etype == Table) {
				elem->setAttribute(_atDim1);
				elem->mergeIndexNames(tableIndexNames);
			}
			merge(elem);		// Insert value in table.
			return *elem;		//  and return reference to it.
		}

		Element &create(unsigned int idx, ElemType etype, char const *tableIndexNames) {
			Cosmos::PooledString const key(iToIndexName(idx));
			Element *elem(_elemMap.find(key));
			if (elem) {
				if (elem->elemType() == etype) {
					if (Table == etype)
						elem->mergeIndexNames(tableIndexNames);
					return *elem; // Return existing element.
				}

				std::ostringstream detail;
				detail<<"Element ["<<idx<<"] exist as " <<typeName(elem->elemType())
					  <<" requested "<<typeName(etype);
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "CalData:TableElem:create() data type mis-match", detail.str());
			}
			// New entry needed, create and add it.
			//  Table entries copy parent name to lower level.
			elem = makeElement(keyToken(),etype);
			elem->setAttribute(CalData::Attribute(_tIndex, key.cString()));
			if (etype == Table) { // Increase dimension for nested tables.
				elem->setAttribute(CalData::Attribute(_tDimension,iToString(dimension()+1).c_str()));
				elem->mergeIndexNames(tableIndexNames);
			}
			merge(elem);		// Insert value in table.
			return *elem;		//  and return reference to it.
		}
		unsigned int dimension() const {
			return strtol(getAttribute(_tDimension).value(),0,0);
		}

		//----------------------------------------------------------------------
		void merge(Element *rhs) {
			if (!rhs) return;	// Never merge in an empty item.
			markChange();
			char const *const indexStr(rhs->getAttribute(_tIndex).value());
			unsigned int index(strtol(indexStr,0,0));
			// index != 0 : index = int -> call iToIndexName
			// index == 0 : index = str or int 0 -> str: reuse; O: call iToIndexName
			Cosmos::PooledString const key((isdigit(*indexStr)) ? iToIndexName(index) : indexStr);
			if (isdigit(*indexStr) && !indexNames.empty())
				rhs->setAttribute(CalData::Attribute(_tIndex, key.cString()));
			rhs->setPredessor(_elemMap.find(key));
			_elemMap.insert(key,rhs);
		}

		//----------------------------------------------------------------------
		void prune(Element &elem, unsigned int idx) {
			Cosmos::PooledString const key(iToIndexName(idx));
			CalData::ElementPtr pre(_elemMap.find(key)); // Save in ptr so will stay till end of method.
			if (!pre.valid() || (pre.get() != &elem))
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:TableElem access error",
							 "prune(idx) element mis-match");
			markChange();
			_elemMap.insert(key,0); // De-reference current entry.
		}

		//----------------------------------------------------------------------
		// Delta / statistics handling, recursively walk the tree.
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			TableElem *diff (new TableElem(keyToken(),attributes())); // Create a branch for the delta.
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr) {
				Element const *elem(itr->second);
				if (elem) // If we have a valid element diff, merge to parent.
					diff->merge(elem->delta(static_cast<TableElem const *>(rhs)->find(itr->first)));
			}
			return diff;
		}
		void accumValues(Cosmos::AccumValues &stats) const {
			for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr != eitr; ++itr)
				if (itr->second != 0)
					itr->second->accumValues(stats);
		}
		void setAttribute(const CalData::Attribute &att) {
			Element::setAttribute(att);
			if(att.key() == _tDimension) {
				std::stringstream tbuff;
				tbuff<<name()<<".D"<<att.value();
				_tokName= tbuff.str();
			}
		}

		//----------------------------------------------------------------------
		// Print all children in multi-line format.
		void printXmlTree(std::ostream &out, CalData::Context &cxt, int maxLen, bool addCr, int offs) const {
			cxt.openTagBuf().clearData();
			createXmlTag(cxt.openTagBuf().OStr(), _tokName, true, attributes());

			const CalData::DateStamp *calDate(dateStamp());
			if (calDate && cxt.dateStamp() && (*calDate == *cxt.dateStamp()))
				calDate=0; // Same as parent, use parents.

			cxt.openTagBuf().printData(out,offs)<<std::endl;
			{
				int subOffs(offs+2);
				if (calDate) calDate->xmlPrint(out,cxt,subOffs,maxLen);
				CalData::Context::DateStampPusher pusher(cxt, calDate);
				for (ElemMap::const_iterator itr(_elemMap.begin()), eitr(_elemMap.end()); itr!=eitr; ++itr)
					if (itr->second != 0)
						itr->second->printXmlTree(out,cxt,maxLen,true,subOffs);
			}
			printOffs(out,offs)<<"</"<<_tokName<<">"<<std::endl;

			if (getPredessor() != 0) // Recurse into predessor (if any) for printing.
				getPredessor()->printXmlTree(out, cxt, maxLen, addCr, offs);
		}
		unsigned int printLen(CalData::Context &cxt, unsigned int offs, int max) const {
			if (max < 1) return 1;
			return max+1;	// Tables always print in multi-line mode.
		}

		Cosmos::PooledString const iToIndexName(unsigned int idx) const {
			if (!indexNames.empty() && idx >= indexNames.size()) {
				std::ostringstream detail;
				detail<<"Index names \""<<getAttribute(_tIndexNames).value()<<"\" are used: "<<idx<<" must be less than "<<indexNames.size();
				COSMOS_THROW(Cosmos::RuntimeError, "CalData:TableElem:iToIndexName() index out of bound", detail.str());
			}
			return (indexNames.empty()) ? Cosmos::PooledString(iToString(idx).c_str()) : indexNames.at(idx);
		}

	protected:
		const Element *find(Cosmos::PooledString const &loc) const {
			return _elemMap.find(loc);
		}
		Element *find(Cosmos::PooledString const &loc) {
			return _elemMap.find(loc);
		}

		//----------------------------------------------------------------------
	public:
		TableElem(const Cosmos::KeyToken &k, const CalData::Attributes &a):
			Element(k,a), _tokName(name()) {
			const CalData::Attribute &dim(getAttVal(a,_tDimension));
			if (!dim.empty()) {
				std::stringstream tbuff;
				tbuff<<name()<<".D"<<dim.value();
				_tokName= tbuff.str();
			}
			CalData::Attribute const &aIndexNames(getAttVal(a,_tIndexNames));
			if (!aIndexNames.empty()) //no case !indexNames.empty() because in ctor indexNames is always empty
				for (Cosmos::TokenParser tdx(aIndexNames.value(),","); !tdx.atEnd(); tdx.next())
					indexNames.push_back(Cosmos::PooledString(Cosmos::KeyToken::get(tdx, false).c_str()));
		}

		void mergeIndexNames(char const *tableIndexNames) {
			if (!tableIndexNames)
				return;

			IndexNameList oldIndexNames;
			if (!indexNames.empty() && strcmp(getAttribute(_tIndexNames).value(), tableIndexNames)) {
				std::copy(indexNames.begin(), indexNames.end(), std::back_inserter(oldIndexNames));
				indexNames.clear();
			}
			setAttribute(CalData::Attribute(_tIndexNames, tableIndexNames)); // does not list deprecated names
			for (Cosmos::TokenParser tdx(tableIndexNames,","); !tdx.atEnd(); tdx.next()) {
				Cosmos::PooledString key(Cosmos::KeyToken::get(tdx, false).c_str());
				indexNames.push_back(key);
				IndexNameList::iterator itr(std::find(oldIndexNames.begin(), oldIndexNames.end(), key));
				if (itr != oldIndexNames.end())
					oldIndexNames.erase(itr);
			}
			indexNames.insert(indexNames.end(), oldIndexNames.begin(), oldIndexNames.end());
		}

	private: // Disallow copies of any kind.
		TableElem(const TableElem&);
		TableElem &operator=(const TableElem&);
	};

	//-------------------------------------------------------------------
	//-------------------------------------------------------------------
	class DataElement : public CalData::Element {

		TypeItr *getIter() const { 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("CalData:DataElement: Iteration object not available."), 
						 ("DataElement:"+name()));
		}

		bool isDataElement() const { return true; }

		// Fill string with contents, return true if multi-line mode.
		bool fillContents(CalData::Context &cxt, int maxlen, int offs) const {
			int lineStart(-offs); // Account for offset to be added on first line.
			bool multiLine(false);
			cxt.contentBuf().clearData();
			setPrecision(cxt.contentBuf().OStr());
			for(unsigned int i(0); i<numVals(); ++i) {
				if (i>0) cxt.contentBuf().OStr()<<','; // Add comma between entries.
				if ((maxlen > 1) && (cxt.contentBuf().printLen()-lineStart+8 > maxlen)) {
					if(!multiLine) { // Put leader on existing content.
						cxt.contentBuf().insertOffs(offs);
						multiLine = true;
					}
					cxt.contentBuf().OStr()<<'\n'; // Add line break.
					lineStart = cxt.contentBuf().printLen();
					printOffs(cxt.contentBuf().OStr(),offs); // Add leader.
				}
				valOutput(cxt.contentBuf().OStr(),i);
			}
			return multiLine;
		}

		// Print in condensed format.
		//  MaxLen < 0: output on 1 line.
		//  MaxLen = 0: 1 tag per line, with content on separate line
		void printXmlTree(std::ostream &out, CalData::Context &cxt, int maxLen, bool addCr, int offs) const {
			cxt.openTagBuf().clearData();
			int closeLen = createXmlTag(cxt.openTagBuf().OStr(), name(), true, attributes());

			const CalData::DateStamp *calDate(dateStamp());
			if (calDate && cxt.dateStamp() && (*calDate == *cxt.dateStamp()))
				calDate=0; // Same as parent, use parents.

			int subOffs(offs+2);
			bool multiLine = fillContents(cxt, maxLen, subOffs);

			if (!calDate && !multiLine) { // Try to output on given line.
				int myLen = (maxLen < 0) ? maxLen : (!maxLen) ? 1 : 
					(int) (offs + cxt.contentBuf().printLen() + cxt.openTagBuf().printLen() + closeLen);
				if (myLen <= maxLen) {
					cxt.openTagBuf().printData(out,offs);
					cxt.contentBuf().printData(out,0);
					out <<"</"<<name()<<">";
					if (addCr) out <<std::endl;
					return;
				}
			}
			// Print on separate lines,  L1:Open, L+:content, Ln:Close
			cxt.openTagBuf().printData(out,offs)<<std::endl;
			if (calDate) calDate->xmlPrint(out,cxt,subOffs,maxLen);
			if (multiLine) subOffs=0; // Multi-line already includes offset.
			cxt.contentBuf().printData(out,subOffs)<<std::endl;
			printOffs(out,offs)<<"</"<<name()<<">"<<std::endl;

			if (getPredessor() != 0) // Recurse into predessor (if any) for printing.
				getPredessor()->printXmlTree(out, cxt, maxLen, addCr, offs);
		}
		// Calc print length using 8 chars per value.
		unsigned int printLen(CalData::Context &cxt, unsigned int offs, int max) const {
			const CalData::DateStamp *calDate(dateStamp());
			if (calDate && (!cxt.dateStamp() || (*calDate != *cxt.dateStamp())))
				return max+1;	// calDate triggers multi-line print.
			if (getPredessor() != 0)
				return max+1; 	// Predessor data triggers multi-line print.

			unsigned len = offs + tokenLen(true) + numVals()*8;
			return len;
		}

	protected:
		// A data value can have 1 comment, last one wins.
		Cosmos::XmlParser::TagSectionPtr _comment;

		virtual ~DataElement() {} // Only deletable by baseclass destroy method.
		DataElement(const Cosmos::KeyToken &k, const CalData::Attributes &a): Element(k,a) {
			setAttribute(_atIValClr); // Assure our datatypes start out clean.
			setAttribute(_atIArrClr);
			setAttribute(_atDValClr);
			setAttribute(_atDArrClr);
		}
		virtual void valOutput(std::ostream&, int index) const =0;
		virtual void setPrecision(std::ostream&) const { }

		void indexError(const std::string &dname, int index, int max) const {
			std::stringstream detail;
			detail<<"Index="<<index<<", range=0.."<<max-1<<", element:"<<name();
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("CalData:"+dname+"() index out of range."), detail.str());
		}

		bool hasNestedStructure(const Cosmos::XmlParser::TagList &tagList) {
			if (tagList.empty() || tagList.back()->isAttrib()) 
				return false;
			// Verify only nesting is for a comment or DateStamp.
			Cosmos::XmlParser::TagList::const_iterator tItr(tagList.begin()), tEnd(tagList.end());
			for(; (tItr != tEnd); ++tItr)
				if (!(*tItr)->isAttrib() &&
					((*tItr)->sectionType() != Cosmos::XmlParser::Comment) &&
					((*tItr)->keyToken()    != _tDateStamp)) return true;
			return false;				// No extra structure exists.
		}

	private: // Disallow copies of any kind.
		DataElement(const DataElement&);
		DataElement &operator=(const DataElement&);
	};

	//-------------------------------------------------------------------
	//-------------------------------------------------------------------
	class IValueData : public DataElement {
		int _iVal;
		~IValueData() {}  // Leaf class type, only deletable by baseclass destroy method.
		unsigned int              numVals() const { return 1; }
		ElemType                 elemType() const { return IValue; }
		void valOutput(std::ostream &ostr, int) const { ostr<<_iVal; }
		Cosmos::ConstArrayOfInt getIArray() const { 
			return Cosmos::ConstArrayOfInt(&_iVal, 1, false);
		}
		void setIArray(const Cosmos::ConstArrayOfInt &arr) {
			if (arr.size() > 1) indexError("IValue:setIArray", arr.size()-1, 1);
			if (arr.size() > 0) _iVal = arr[0];
			dataChange();
		}
		int getI(int index) const { 
			if (index != 0) indexError("IValue:getI", index, 1);
			return _iVal;
		}
		double getD(int index) const { 
			if (index != 0) indexError("IValue:getD", index, 1);
			return _iVal;
		}
		void setI(int val, int index) { 
			if (index != 0) indexError("IValue:setI", index, 1);
			_iVal = val;
			dataChange();
		}
		bool setDefault(int val) { 
			if (!needsDefault()) return false;
			_iVal = val;
			defaultSet();
			return true;
		}

		void accumValues(Cosmos::AccumValues &stats) const { 
			stats += _iVal; 
		}
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			IValueData *diff(new IValueData(keyToken(),attributes()));
			diff->setI(_iVal - rhs->getI(0), 0);
			return diff;
		}

		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			dInfo.numIVal++;
			dInfo.dataSize += sizeof(_iVal);
			return Element::accumInfo(depth, dInfo, uDates);
		}

	public:
		IValueData(const Cosmos::KeyToken &k, const CalData::Attributes &a): 
			DataElement(k,a), _iVal(0) {
			// IValue is the default type with no attribute setting.
			setAttribute(_atUpdInit);
		} 
		IValueData(const Cosmos::XmlParser::TagSection &t, 
				   const CalData::Attributes &a, CalData::Context &cxt):
			DataElement(convertKey(t.keyToken()),a), _iVal(0) {
			for(int i(0); i < a.size(); ++i) 
				if ((a[i].key() == _tDValue) ||
					(a[i].key() == _tIArray) ||
					(a[i].key() == _tDArray)) {
					cxt.accumError(makeErrStr(t, "IValue element type inconsistency"));
					break;
				}

			if (hasNestedStructure(t.tagList()))
				cxt.accumError(makeErrStr(t, "IVal unexpected structure present"));

			if (!t.contents().empty()) {
				const char *cptr(t.contents().c_str());
				const char *eptr(&cptr[t.contents().size()]);
				char *nptr;
				_iVal = strtol(cptr, &nptr, 0);
				if (nptr != cptr)
					cptr = findSep(nptr,eptr,false);
				if (cptr == nptr) 
					cxt.accumError(makeErrStr(t, "parsing IValue data"));
				else			// Mark as valid data.
					updateState(cxt.dateStamp(), cxt.container());
			}
			else setAttribute(_atUpdInit);
		} 

	private: // Disallow copies of any kind.
		IValueData(const IValueData&);
		IValueData &operator=(const IValueData&);
	};
	//-------------------------------------------------------------------
	class IArrayData : public DataElement {
		Cosmos::ConstArrayOfInt _constIArr; // Const Array reference always viable.
		Cosmos::ArrayOfInt _iArr; // Modifiable version.
		~IArrayData() {}  // Leaf class type, only deletable by baseclass destroy method.

		unsigned int             numVals() const { return _constIArr.size(); }
		ElemType                 elemType() const { return IArray; }
		void valOutput(std::ostream &ostr, int index) const { ostr<<getI(index); }
		Cosmos::ConstArrayOfInt getIArray() const { return _constIArr; }
		Cosmos::ArrayOfInt    &takeIArray()       { return _iArr; }
		int getI(int index) const { 
			if ((index < 0) || (index >= _constIArr.size()))
				indexError("IArray:getI", index, _constIArr.size());
			return _constIArr[index];
		}
		double getD(int index) const { 
			if ((index < 0) || (index >= _constIArr.size()))
				indexError("IArray:getD", index, _constIArr.size());
			return _constIArr[index];
		}
		void refIArray(const Cosmos::ConstArrayOfInt &arr) { 
			_iArr.clear(); // Assure modifiable array is zero'd
			_constIArr.clear();
			_constIArr.setBuffer(arr.getBuffer(), arr.size(), false);
			setAttribute(CalData::Attribute(_tIArray,iToString(_constIArr.size()).c_str()));
			dataChange();
		}
		void setIArray(const Cosmos::ConstArrayOfInt &arr) { 
			_iArr = arr; // Make copy of given array.
			_constIArr.clear();
			_constIArr.setBuffer(_iArr.getBuffer(), _iArr.size(), false);
			setAttribute(CalData::Attribute(_tIArray,iToString(_constIArr.size()).c_str()));
			dataChange();
		}
		void setI(int val, int index) { 
			if ((index < 0) || (index >= _constIArr.size())) 
				indexError("IArray:setI", index, _constIArr.size());
			if (_iArr.size() != _constIArr.size()) {
				_iArr = _constIArr; // Convert reference to local copy for change.
				_constIArr.setBuffer(_iArr.getBuffer(), _iArr.size(), false);
			}
			_iArr[index] = val;
			dataChange();
		}
		bool setDefault(const Cosmos::ConstArrayOfInt &arr) {
			if (!needsDefault()) return false;
			_iArr = arr;
			_constIArr.setBuffer(_iArr.getBuffer(), _iArr.size(), false);
			setAttribute(CalData::Attribute(_tIArray,iToString(_constIArr.size()).c_str()));
			defaultSet();
			return true;
		}

		void accumValues(Cosmos::AccumValues &stats) const {
			for(int i(0); i<_constIArr.size(); ++i)
				stats += _constIArr[i];
		}
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			IArrayData *diff(new IArrayData(keyToken(),attributes())); // Size to smaller of lhs/rhs.
			Cosmos::ArrayOfInt arr(numVals()<=rhs->numVals() ? numVals() : rhs->numVals());
			for(int i(0); i<arr.size(); ++i)
				arr[i] = getI(i) - rhs->getI(i);
			diff->setIArray(arr);
			return diff;
		}

		unsigned int memSize(bool goDeep) const {
			unsigned int size(Element::memSize());
			if (_iArr.ownsBuffer())	// Only include owned memory size.
				size += (_iArr.size() * sizeof(int));
			return size;
		}
		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			dInfo.numIArr++;
			if (_iArr.ownsBuffer())	// Only include owned memory size.
				dInfo.dataSize += (_iArr.size() * sizeof(int));
			if (_constIArr.size() > dInfo.maxArrLen)
				dInfo.maxArrLen = _constIArr.size();
			return Element::accumInfo(depth, dInfo, uDates);
		}

	public:
		IArrayData(const Cosmos::KeyToken &k, const CalData::Attributes &a): 
			DataElement(k,a) {
			setAttribute(_atIArr0);
			setAttribute(_atUpdInit);
		} 
		IArrayData(const Cosmos::XmlParser::TagSection &t,
				   const CalData::Attributes &a, CalData::Context &cxt):
			DataElement(convertKey(t.keyToken()),a) {
			for(int i(0); i < a.size(); ++i) 
				if ((a[i].key() == _tIValue) ||
					(a[i].key() == _tDValue) ||
					(a[i].key() == _tDArray)) {
					cxt.accumError(makeErrStr(t, "IArray element type inconsistency"));
					break;
				}

			if (hasNestedStructure(t.tagList()))
				cxt.accumError(makeErrStr(t, "IArray unexpected structure present"));

			int i, numVals = strtol(getAttVal(a,_tIArray).value(),0,0);
			_iArr.resize(numVals);
			_constIArr.setBuffer(_iArr.getBuffer(), _iArr.size(), false);
			setAttribute(CalData::Attribute(_tIArray,iToString(_iArr.size()).c_str()));

			if (!t.contents().empty()) {
				const char *cptr(t.contents().c_str());
				const char *eptr(&cptr[t.contents().size()]);
				char *nptr;
				for(i=0; i<numVals; ++i) {
					int iVal = strtol(cptr, &nptr, 0);
					if (nptr == cptr)
						break; // Invalid parse.
					_iArr[i] = iVal;	// Set value and scan for separator.
					cptr = findSep(nptr,eptr,i<numVals-1);
					if (nptr == cptr)
						break; // Invalid parse.
				}
				if (i == numVals) // Mark as valid data.
					updateState(cxt.dateStamp(), cxt.container());
				else
					cxt.accumError(makeErrStr(t, "parsing IArray data"));
			}
			else setAttribute(_atUpdInit);
		} 
	private: // Disallow copies of any kind.
		IArrayData(const IArrayData&);
		IArrayData &operator=(const IArrayData&);
	};
	//-------------------------------------------------------------------
	class DValueData : public DataElement {
		double _dVal;
		~DValueData() {}  // Leaf class type, only deletable by baseclass destroy method.
		unsigned int               numVals() const { return 1; }
		ElemType                  elemType() const { return DValue; }
		void setPrecision(std::ostream &ostr) const { ostr.precision(16); }
		void valOutput(std::ostream &ostr, int) const { ostr<<_dVal; }
		Cosmos::ConstArrayOfDouble getDArray() const {
			return Cosmos::ConstArrayOfDouble(&_dVal, 1, false);
		}
		void setDArray(const Cosmos::ConstArrayOfDouble &arr) {
			if (arr.size() > 1) indexError("DValue:setDArray", arr.size()-1, 1);
			if (arr.size() > 0) _dVal = arr[0];
			dataChange();
		}
		double getD(int index) const { 
			if (index != 0) indexError("DValue:getD", index, 1);
			return _dVal;
		}
		void setD(double val, int index) { 
			if (index != 0) indexError("DValue:setD", index, 1);
			_dVal = val;
			dataChange();
		}
		void setI(int val, int index) { 
			if (index != 0) indexError("DValue:setI", index, 1);
			_dVal = val;
			dataChange();
		}
		bool setDefault(double val) { 
			if (!needsDefault()) return false;
			_dVal = val;
			defaultSet();
			return true;
		}
		bool setDefault(int val) { // Take a int as default also.
			if (!needsDefault()) return false;
			_dVal = val;
			defaultSet();
			return true;
		}

		void accumValues(Cosmos::AccumValues &stats) const {
			stats += _dVal; 
		}
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			DValueData *diff(new DValueData(keyToken(),attributes()));
			diff->setD(_dVal - rhs->getD(),0);
			return diff;
		}

		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			dInfo.numDVal++;
			dInfo.dataSize += sizeof(double);
			return Element::accumInfo(depth, dInfo, uDates);
		}

	public:
		DValueData(const Cosmos::KeyToken &k, const CalData::Attributes &a): 
			DataElement(k,a), _dVal(0) {
			setAttribute(_atDVal1);
			setAttribute(_atUpdInit);
		}
		DValueData(const Cosmos::XmlParser::TagSection &t,
				   const CalData::Attributes &a, CalData::Context &cxt):
			DataElement(convertKey(t.keyToken()),a), _dVal(0) {
			for(int i(0); i < a.size(); ++i) 
				if ((a[i].key() == _tIValue) ||
					(a[i].key() == _tIArray) ||
					(a[i].key() == _tDArray)) {
					cxt.accumError(makeErrStr(t, "DValue element type inconsistency"));
					break;
				}

			if (hasNestedStructure(t.tagList()))
				cxt.accumError(makeErrStr(t, "DValue unexpected structure present"));

			setAttribute(_atDVal1); // Assure our attributes are set correctly.

			if (!t.contents().empty()) {
				const char *cptr(t.contents().c_str());
				const char *eptr(&cptr[t.contents().size()]);
				char *nptr;
				_dVal = strtod(cptr, &nptr);
				if (nptr != cptr)
					cptr = findSep(nptr,eptr,false);
				if (nptr == cptr) 
					cxt.accumError(makeErrStr(t, "parsing DValue data"));
				else			// Mark as valid data.
					updateState(cxt.dateStamp(), cxt.container());
			}
			else setAttribute(_atUpdInit);
		} 

	private: // Disallow copies of any kind.
		DValueData(const DValueData&);
		DValueData &operator=(const DValueData&);
	};
	//-------------------------------------------------------------------
	class DArrayData : public DataElement {
		Cosmos::ConstArrayOfDouble _constDArr; // Const Array reference always viable.
		Cosmos::ArrayOfDouble _dArr; // Modifiable version.
		~DArrayData() {} // Leaf class type, only deletable by baseclass destroy method.
		unsigned int               numVals() const { return _constDArr.size(); }
		void setPrecision(std::ostream &ostr) const { ostr.precision(16); }
		void valOutput(std::ostream &ostr, int index) const { ostr<<getD(index); }
		ElemType                    elemType() const { return DArray; }
		Cosmos::ConstArrayOfDouble getDArray() const { return _constDArr; }
		Cosmos::ArrayOfDouble    &takeDArray()       { return _dArr; }
		void refDArray(const Cosmos::ConstArrayOfDouble &arr) {
			_dArr.clear();	// Assure modifiable array is zero'd.
			_constDArr.clear();
			_constDArr.setBuffer(arr.getBuffer(), arr.size(), false);
			setAttribute(CalData::Attribute(_tDArray,iToString(_constDArr.size()).c_str()));
			dataChange();
		}
		void setDArray(const Cosmos::ConstArrayOfDouble &arr) {
			_dArr = arr;	// Take ownership of data.
			_constDArr.clear();
			_constDArr.setBuffer(_dArr.getBuffer(), _dArr.size(), false);			
			setAttribute(CalData::Attribute(_tDArray,iToString(_constDArr.size()).c_str()));
			dataChange();
		}
		double getD(int index) const { 
			if ((index < 0) || (index >= _constDArr.size())) 
				indexError("DArray:getD", index, _constDArr.size());
			return _constDArr[index];
		}
		void setD(double val, int index) { 
			if ((index < 0) || (index >= _constDArr.size())) 
				indexError("DArray:setD", index, _constDArr.size());
			if (_dArr.size() != _constDArr.size()) {
				_dArr = _constDArr; // Convert reference to local copy for change.
				_constDArr.setBuffer(_dArr.getBuffer(), _dArr.size(), false);
			}
			_dArr[index] = val;
			dataChange();
		}
		void setI(int val, int index) { 
			if ((index < 0) || (index >= _constDArr.size())) 
				indexError("DArray:setI", index, _constDArr.size());
			if (_dArr.size() != _constDArr.size()) {
				_dArr = _constDArr; // Convert reference to local copy for change.
				_constDArr.setBuffer(_dArr.getBuffer(), _dArr.size(), false);
			}
			_dArr[index] = val;
			dataChange();
		}
		bool setDefault(const Cosmos::ConstArrayOfDouble &arr) {
			if (!needsDefault()) return false;
			_dArr = arr;
			_constDArr.setBuffer(_dArr.getBuffer(), _dArr.size(), false);
			setAttribute(CalData::Attribute(_tDArray,iToString(_constDArr.size()).c_str()));
			defaultSet();
			return true;
		}

		void accumValues(Cosmos::AccumValues &stats) const {
			for(int i(0); i<_constDArr.size(); ++i)
				stats += _constDArr[i];
		}
		Element *delta(const Element *rhs) const {
			if (!rhs || (rhs->keyToken() != keyToken())) return 0; // Mis-match, nothing to diff.
			DArrayData *diff(new DArrayData(keyToken(),attributes())); // Size to smaller of lhs/rhs.
			Cosmos::ArrayOfDouble arr(numVals()<=rhs->numVals() ? numVals() : rhs->numVals());
			for(int i(0); i<arr.size(); ++i)
				arr[i] = getD(i) - rhs->getD(i);
			diff->setDArray(arr);
			return diff;
		}

		unsigned int memSize(bool goDeep) const {
			unsigned int size(Element::memSize());
			if (_dArr.ownsBuffer())	// Only include owned memory size.
				size += (_dArr.size() * sizeof(double));
			return size;
		}
		unsigned int accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
							   CalData::Element::UniqueDates &uDates) const {
			dInfo.numDArr++;
			if (_dArr.ownsBuffer())	// Only include owned memory size.
				dInfo.dataSize += (_dArr.size() * sizeof(double));
			if (_constDArr.size() > dInfo.maxArrLen)
				dInfo.maxArrLen = _constDArr.size();
			return Element::accumInfo(depth, dInfo, uDates);
		}

	public:
		DArrayData(const Cosmos::KeyToken &k, const CalData::Attributes &a): 
			DataElement(k,a) {
			setAttribute(_atDArr0);
			setAttribute(_atUpdInit);
		}
		DArrayData(const Cosmos::XmlParser::TagSection &t, 
				   const CalData::Attributes &a, CalData::Context &cxt):
			DataElement(convertKey(t.keyToken()),a) {
			for(int i(0); i < a.size(); ++i) 
				if ((a[i].key() == _tIValue) ||
					(a[i].key() == _tDValue) ||
					(a[i].key() == _tIArray)) {
					cxt.accumError(makeErrStr(t, "DArray element type inconsistency"));
					break;
				}

			if (hasNestedStructure(t.tagList()))
				cxt.accumError(makeErrStr(t, "DArray unexpected structure present"));

			int i, numVals = strtol(getAttVal(a,_tDArray).value(),0,0);
			_dArr.resize(numVals);
			_constDArr.setBuffer(_dArr.getBuffer(), _dArr.size(), false);
			setAttribute(CalData::Attribute(_tDArray,iToString(_constDArr.size()).c_str()));

			if (!t.contents().empty()) {
				const char *cptr(t.contents().c_str());
				const char *eptr(&cptr[t.contents().size()]);
				char *nptr;
				for(i=0; i<numVals; ++i) {
					double dVal = strtod(cptr, &nptr);
					if (nptr == cptr)
						break; // Invalid parse.
					_dArr[i] = dVal;	// Set value and scan for separator.
					cptr = findSep(nptr,eptr,i<numVals-1);
					if (nptr == cptr)
						break; // Invalid parse.
				}
				if (i == numVals) // Mark as valid data.
					updateState(cxt.dateStamp(), cxt.container());
				else
					cxt.accumError(makeErrStr(t, "parsing DArray data"));
			}
			else setAttribute(_atUpdInit);
		} 
	private: // Disallow copies of any kind.
		DArrayData(const DArrayData&);
		DArrayData &operator=(const DArrayData&);
	};

	//-------------------------------------------------------------------
}


//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::CalData()
{
}

CalData::~CalData()
{
}

//-------------------------------------------------------------------------------------------
// Tree access methods simply return the root of the tree.
const CalData::Element &CalData::root() const
{
	if (!_calData.valid()) 
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:calRoot() config error", "no caldata exist");

	return *_calData.get();
}

CalData::Element &CalData::writeAccess(const std::string &blockName)
{
	if (!_calData.valid()) {
		const Cosmos::KeyToken &eKey(Cosmos::KeyToken::get(blockName.c_str(),true));
		_calData = new BranchElem(eKey, _emptyAttribs);
	}

	return *_calData.get();
}

//-------------------------------------------------------------------------------------------
// Set the container used for all load/save operations for our contained data.
void CalData::setContainer(CalData::Container *container)
{
	if (_currContainer.valid() && _calData.valid() && container && 
		_currContainer->getName() != container->getName())
		_calData->markChange();	// Mark change so it will be saved if needed.

	_currContainer = container;
}

CalData::Container *CalData::getContainer() const
{
	return _currContainer;
}

namespace {
	std::string procStatName;
	void dispVMemSize(std::ostream &ostr, const char *name) {
		if (procStatName.empty()) {
			std::stringstream pnam;
			pnam<<"/proc/"<<getpid()<<"/status";
			procStatName = pnam.str();
		}
		char linebuf[256];
		std::ifstream infile(procStatName.c_str());
		ostr<<name;
		while (infile) {
			infile.getline(linebuf,sizeof(linebuf));
			const char *mptr("VmSize:"), *lptr(linebuf);
			char c,d;
			while(((c = *lptr++) != 0) && 
				  ((d = *mptr++) != 0) && (c == d));
			if (d == 0) ostr<<linebuf<<std::endl;
		}
	}
}

// Loads all caldata found in given container.
void CalData::load(bool printStats)
{
	if (!_currContainer.valid())
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:load() config error", "cal container not setup");

	Cosmos::CpuTickTime startTime;
	_calData =0;				// De-reference existing data (will auto-delete).
	Cosmos::XmlParser::InFile *calFile(_currContainer->openInFile());
	if (!calFile) 
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:load() file access error", _currContainer->getName());

	{
		Cosmos::XmlParser myParser;
		std::stringstream _beginSize;
		std::stringstream _parseSize;
		if (printStats)
			dispVMemSize(_beginSize, "Starting Xml parse, ");
		Cosmos::CpuTickTime parseTime; // Get the data from the container (xml format).
		Cosmos::XmlParser::TagSectionPtr xmlData(myParser.parseFile(*calFile));
		Cosmos::CpuTickTime closeTime;
		delete calFile;				// Done with file, close it.
		if (printStats) {
			dispVMemSize(_parseSize, "Done with Xml parse, ");
			_parseSize<<"  "; Cosmos::PooledString::displayPoolStats(_parseSize);
		}
		Cosmos::CpuTickTime convertTime;
		Context cvtContext(_currContainer.get());
		_calData = extractData(xmlData, cvtContext); // Walk the tree and extract the data.
		Cosmos::CpuTickTime endTime;

		const Cosmos::XmlParser::ParseErrList &parseErrs(myParser.getErrors());
		if (printStats) {
			std::cout << _beginSize.str();
			std::cout <<" Full time: " <<Cosmos::SecondsValue(    endTime.time(startTime))
					  <<", Open: "     <<Cosmos::SecondsValue(  parseTime.time(startTime))
					  <<", Parse: "    <<Cosmos::SecondsValue(  closeTime.time(parseTime))
					  <<", Close: "    <<Cosmos::SecondsValue(convertTime.time(closeTime))
					  <<", Convert: "  <<Cosmos::SecondsValue(  endTime.time(convertTime))
					  <<", ParseErrs= "<<parseErrs.size()
					  <<", ConvertErrs= "<<cvtContext.getErrors().size()
					  <<", "<<(myParser.getHeaders().empty()?"**NoHeader**":"hasHeader");
			if (myParser.getRecursionCount()) 
				std::cout <<", #Recursions= "<<myParser.getRecursionCount();
			if (myParser.getCommentCount()) 
				std::cout <<", #Comments= "<<myParser.getCommentCount();
			if (myParser.getCDataCount()) 
				std::cout <<", #CData= "<<myParser.getCDataCount();
			std::cout<<std::endl;
			if (xmlData.valid())
				xmlData->displayInfo(std::cout, false, "  ");
			else 
				std::cout<<"Warning:**** Empty file / non-xml file"<<std::endl;

			std::cout << _parseSize.str();
			dispVMemSize(std::cout, "Done with CalData extraction, ");
			std::cout<<"  "; Cosmos::PooledString::displayPoolStats(std::cout);
		}
		else if (!xmlData.valid())
			std::cout<<"Warning:**** Empty file / non-xml file"<<std::endl;

		if (printStats) {
		}

		if (!parseErrs.empty()) {
			std::cout<<"***** Xml Parse Errors detected, calData extraction questionable. *****"<<std::endl;
			for(unsigned int i = 0; i < parseErrs.size(); ++i)
				std::cout<<"  "<<*parseErrs[i]<<std::endl;			
		}
		if (!cvtContext.getErrors().empty()) {
			std::cout<<"***** CalData Conversion Errors detected. *****"<<std::endl;
			for(unsigned int i = 0; i < cvtContext.getErrors().size(); ++i)
				std::cout<<"  "<<cvtContext.getErrors()[i]<<std::endl;			
		}
	}
}

// Tree management (recursive) helper routines.
CalData::Element *CalData::extractData(const Cosmos::XmlParser::TagSection *xmlData, CalData::Context &cxt)
{
	if (!xmlData) return 0;		// No data, no element to return.
	if (xmlData->sectionType() != Cosmos::XmlParser::Tag) {
		cxt.accumError(makeErrStr(*xmlData, "Xml Tag section expected"));
		return 0;
	}

	// Get the taglist and iterators.
	const Cosmos::XmlParser::TagList &tagList(xmlData->tagList());
	Cosmos::XmlParser::TagList::const_iterator tItr(tagList.begin()), tEnd(tagList.end());

	Attributes atts;			// First extract Attributes into local list.
	atts.reserve(4);
	for(; (tItr != tEnd) && (*tItr)->isAttrib(); ++tItr)
		atts.push_back(CalData::Attribute((*tItr)->keyToken(),(*tItr)->contents().c_str()));

	Element *node(Element::makeElement(*xmlData, atts, cxt));  // Create our node, then

	DateStampPtr calDate;
	if ((tItr != tEnd) && ((*tItr)->keyToken() == _tDateStamp)) {
		calDate = DateStamp::parseDate(*tItr, cxt);
		++tItr; // Step past the datestamp.
	}
	Context::DateStampPusher pusher(cxt, calDate);
	for(; tItr != tEnd; ++tItr) { // Walk the tree and extract the data.
		Cosmos::XmlParser::TagSection *nextTag(*tItr);
		if (nextTag->sectionType() == Cosmos::XmlParser::Comment)
			node->stuffComment(nextTag); // Stuff comment into node.
		else
			node->merge(extractData(nextTag,cxt));
	}
								// Mark as valid data.
	node->updateState(cxt.dateStamp(), cxt.container());
	return node;
}

//-------------------------------------------------------------------------------------------
// Sets the dateStamp on all modified data to the current time-mark.
bool CalData::setDate(CalData::DateStampPtr ds)
{
	if (!_calData.valid())
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:setDate() cal update error", "no caldata exist");

	if (!_calData->hasChange())
		return 0;					// No change, nothing to do.

	Context context(0);		  // Create a context without a container.
	{   // Establish the current time as the cal time for any data we are updating.
		if (!ds.valid()) ds = new DateStamp;
		Context::DateStampPusher pusher(context, ds);
		updateDateStamp(_calData, context);
	}
	return 0;
}



bool CalData::backupCalFile(const std::string &file_path) 
{
	struct stat stbuf;
	std::string temp = file_path;

	//No backups created if calfile does not exist
	if (stat(file_path.c_str(), &stbuf) == -1)
	    return false;

	temp += ".bak.1";
	std::string temp2;
	int len = temp.size();
	for (int rev = 5; rev > 0; rev--) {
	    temp[len - 1] =  char('0' + rev);
	    if (stat(temp.c_str(), &stbuf) != -1) {
	        if (rev == 5)
	            remove(temp.c_str());
	        else {
	            temp2 = temp;
	            temp2[len - 1] = char('0' + (rev + 1));
	            rename(temp.c_str(), temp2.c_str());
	        }
	    }
	}

	temp2 = file_path + ".bak.1";
	rename(file_path.c_str(), temp2.c_str());

	return true;
}

// Saves all contained caldata to given container.
//  The underlying objects do all the work.
bool CalData::save(CalData::DateStampPtr ds)
{
	if (!_calData.valid())
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:save() cal update error", "no caldata exist");

	if (!_currContainer.valid())
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:save() config error", "cal container not setup");

	if (!_calData->hasChange()) {
		std::cout<< "++ CalData update not needed."<<std::endl;
		return 0;
	}

	Context context(_currContainer); // Create a context with the container we are saving to.
	{   // Establish the current time as the cal time for any data we are updating.
		if (!ds.valid()) ds = new DateStamp;
		Context::DateStampPusher pusher(context, ds);
		updateDateStamp(_calData, context);
	}

	if (!findRevHandler(_calData->keyToken())) {
		_calData->dataChange();  // If top level does not have a handler, clear out it's DateStamp.
		_calData->updateState(0, context.container());
	}

	CalData::backupCalFile(_currContainer->getFileName());
	
	std::ostream *ostr(_currContainer->openOutFile());
	if (!ostr) 
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:save() invalid stream", _currContainer->getName());
	if (!(*ostr))
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:save() access error", _currContainer->getName());

	(*ostr)<<"<?xml version=\"1.0\"?>"<<std::endl;
	_calData->printXmlTree(*ostr, context, 120);
	ostr->flush();			 // Assure everything is pushed to output.
	if (!(*ostr))
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:save() write error", _currContainer->getName());
	delete ostr;			 // Done with output, delete stream (it auto-closes).

	return 0;
}

// Recursive updater
bool CalData::updateDateStamp(CalData::Element *node, CalData::Context &cxt)
{
	if (!node) return false;

	RevHandler *handler(findRevHandler(node->keyToken()));
	DateStampPtr revDate;
	if (handler) {
		// Let the handler process the node for saving.
		//  This should entail updating any attached down-rev segments.
		handler->processForSave(node);

								// Take date of start of write for our update time.
		revDate = new DateStamp((cxt.dateStamp()?cxt.dateStamp()->utcTimeVal():0),
								handler->dataRev(), handler->temperature(), 
								handler->generatorRev(), handler->releaseName());
	}
	Context::DateStampPusher pusher(cxt, revDate);

	int numUpd(0), numElem(0);
	CalData::Element::KeySet keys;
	node->getKeys(keys);		// Then walk our items and prune them.
	for(CalData::Element::KeySet::iterator itr(keys.begin()); itr != keys.end(); ++itr, ++numElem)
		if (updateDateStamp(node->find(itr->get()),cxt))
			++numUpd;

	for (int i(0), mnum(node->numItems()); i<mnum; ++i, ++numElem)
		if (updateDateStamp(node->find(i),cxt))
			++numUpd;

	if (numUpd > numElem/2)	// More than half of children had the date updated,
		node->dataChange();		//  force our date to be updated also.

	return node->updateState(cxt.dateStamp(), cxt.container());
}

//-------------------------------------------------------------------------------------------
// Tree management exposed interface.
void CalData::pruneRev()
{
	if (!_calData.valid())
		COSMOS_THROW(Cosmos::RuntimeError, "CalData:pruneRev() cal update error", "no caldata exist");
	
	pruneToValidEntries(0,_calData.get(),-1);
}

namespace {

	//- Element sort by datestamp if same name & type.
	struct ElementComp : public std::binary_function<CalData::ElementPtr, CalData::ElementPtr, void> {
	public:
		//! Less than operator for comparing two elements by content and DateStamp
		bool operator()(const CalData::ElementPtr &lhs, const CalData::ElementPtr &rhs) const {
			return (*(lhs->dateStamp()) < *(rhs->dateStamp()));
		}
	};
	typedef std::set<CalData::ElementPtr, ElementComp> ElementSorter;
}

// Recursive pruner.
void CalData::pruneToValidEntries(CalData::Element *parent, CalData::Element *node, int idx)
{
	if (!node) return;

	if (parent && node->getPredessor()) {
		Cosmos::ManagedObjectVector<Element> _badList;
		ElementSorter esorter;
		// XXXXX Expand unique table.
	}

	node->setPredessor(0);		// Next eliminate our predessors.

	CalData::Element::KeySet keys;
	node->getKeys(keys);		// Then walk our branches and prune them.
	for(CalData::Element::KeySet::iterator itr(keys.begin()); itr != keys.end(); ++itr)
		pruneToValidEntries(node, node->find(itr->get()), -1);

								// Then walk our table items and prune them.
	for (int i(0), mnum(node->numItems()); i<mnum; ++i)
		pruneToValidEntries(node, node->find(i), i);
}

//-------------------------------------------------------------------------------------------
CalData::RevHandler *CalData::findRevHandler(const Cosmos::Token &t) const
{
	return 0;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::RevHandler::RevHandler() 
{
}

CalData::RevHandler::~RevHandler() 
{
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::Container::Container() 
{
}

CalData::Container::~Container() 
{
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::BuildupBuffer::BuildupBuffer():
	_buf(0), _bufSize(0), _curPos(0), _leadOffs(0), _ostream(this)
{
	setp(0,0);
}

CalData::BuildupBuffer::~BuildupBuffer()
{
	delete[] _buf;
}

int CalData::BuildupBuffer::sync()
{
	return 0;
}

int CalData::BuildupBuffer::overflow(int_type c)
{
	unsigned int prev(_bufSize);
	_bufSize += 4096; // Grow in 4K chunks.
	char *newbuf(new char[_bufSize]);
	if (prev) {
		memcpy(newbuf, _buf, prev);
		delete[] _buf;
	}
	_buf = newbuf;
	setp(&_buf[prev], &_buf[_bufSize]);
	return sputc(c);
}

unsigned int CalData::BuildupBuffer::printLen()
{
	return _leadOffs+(ptrdiff_t)(pptr() - pbase());
}

void CalData::BuildupBuffer::clearData()
{
	_leadOffs = 0; 
	setp(_buf, &_buf[_bufSize]);
}

void CalData::BuildupBuffer::insertOffs(int offs)
{
	_leadOffs += offs;
}

std::ostream &CalData::BuildupBuffer::printData(std::ostream &out, int offs)
{
	printOffs(out,offs+_leadOffs);
	if (pptr() > pbase()) {
		sputc(0);		// Assure buffer is null terminated.
		out<<_buf;
	}
	return out;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::DateStamp::DateStamp(Cosmos::long64 utime, double drev, double temp, 
							  double grev, const Cosmos::PooledString &swId):
	_utcTimeVal(utcTime(utime,0)),
	_dataRev(drev),
	_calTemp(temp),
	_genRev(grev),
	_swVerId(swId)
{
}

CalData::DateStamp::~DateStamp()
{
}

Cosmos::long64 CalData::DateStamp::utcTime(Cosmos::long64 utime, unsigned int dayOffs)
{
	dayOffs *= 24 * 60 * 60;
	if (!utime) utime = time(0); // Get current time.
	return utime + dayOffs;
}

bool CalData::DateStamp::hasExpired(unsigned int dayLimit) const
{
	return timeToExpire(dayLimit) == 0;
}

Cosmos::long64 CalData::DateStamp::timeToExpire(unsigned int dayLimit) const
{
	if (!dayLimit) return 0x7fffffff; // No limit, max time to expire.
	Cosmos::long64 expireTime(utcTime(_utcTimeVal,dayLimit));
	Cosmos::long64 currTime(utcTime(0,0));
	if (currTime >= expireTime) return 0; // Limit expired.
	return expireTime - currTime; // Return remaining delta in seconds.
}

//----------------------------------------------------------------------
bool CalData::DateStamp::operator==(const CalData::DateStamp &rhs) const
{
	if (this == &rhs) return true;
	return ((_utcTimeVal == rhs._utcTimeVal) &&
			(_swVerId    == rhs._swVerId)    && 
			(_dataRev >= rhs._dataRev-0.001) && (_dataRev <= rhs._dataRev+0.001) &&
			(_calTemp >= rhs._calTemp-0.001) && (_calTemp <= rhs._calTemp+0.001) &&
			(_genRev  >= rhs._genRev -0.001) && (_genRev  <= rhs._genRev +0.001));
}

bool CalData::DateStamp::operator<(const CalData::DateStamp &rhs) const
{
	if (this == &rhs) return false;
	return ((_dataRev < rhs._dataRev) || 
			((_dataRev == rhs._dataRev) && 
			 ((_genRev < rhs._genRev) ||
			  ((_genRev == rhs._genRev) && 
			   (_utcTimeVal < rhs._utcTimeVal)))));
}

//----------------------------------------------------------------------
namespace { // Simple Int extractor for date parsing.
	// Windows does not have lib method so need to do ourselves.
	//  We use the same routine in both windows and linux.
	const char *getTval(int &val, const char *cptr, char term) {
		if (!cptr) return 0;
		char c;
		while ((c = *cptr++) != 0) {
			if     (isdigit(c)) { val *= 10; val += c-'0'; }
			else if (c == term) return cptr;
			else break;			// Unexpected terminating char.
		}
		return 0;				// Bad parse.
	}
	const char *cmpStr(const char *rptr, const char *cptr) {
		if (!rptr || !cptr) return 0;
		char c;
		while (((c = *cptr++) != 0) && (c == *rptr)) rptr++;
		if (c!=0) return 0;
		if (*rptr) return 0;
		return --cptr;
	}
}

CalData::DateStamp *CalData::DateStamp::parseDate(const Cosmos::XmlParser::TagSection *dtag, Context &cxt)
{
	double drev(0);				// Extract DataRevision.
	double temp(0);				//         CalTemperature.
	double grev(0);				//         Generator revision.
	Cosmos::PooledString swId;	//         SwVersion.
	for(Cosmos::XmlParser::TagList::const_iterator tItr(dtag->tagList().begin()), 
			tEnd(dtag->tagList().end()); tItr != tEnd; ++tItr) {
		const Cosmos::NameToken &key((*tItr)->keyToken());
		if (!(*tItr)->contents().empty()) {
			const char *cbuf((*tItr)->contents().c_str());
			if ((*tItr)->isAttrib()) {
				if      (key == _tRevision)    drev = strtod(cbuf,0);
				else if (key == _tGenerator)   grev = strtod(cbuf,0);
				else if (key == _tTemperature) temp = strtod(cbuf,0);
			}
			else 
				if (key == _tSwVersion) swId = Cosmos::PooledString(cbuf);
		}
	}
	struct tm tagTime;
	memset(&tagTime,0,sizeof(tagTime));
	const char *cptr(dtag->contents().c_str());
	cptr = getTval(tagTime.tm_year,cptr,'-');
	if (cptr) tagTime.tm_year -= 1900;
	cptr = getTval(tagTime.tm_mon, cptr,'-');
	if (cptr) tagTime.tm_mon -= 1; // Normalize for 0-11.
	cptr = getTval(tagTime.tm_mday,cptr,' ');
	cptr = getTval(tagTime.tm_hour,cptr,':');
	cptr = getTval(tagTime.tm_min, cptr,':');
	cptr = getTval(tagTime.tm_sec, cptr,' ');
	cptr = cmpStr ("UTC", cptr);
	Cosmos::long64 calTime = convertTmToGmt(&tagTime);
	if (!cptr || (calTime<=0) || (cptr != &dtag->contents().c_str()[dtag->contents().size()]))
		cxt.accumError(makeErrStr(*dtag, "parsing DateStamp time value"));

	return new DateStamp(calTime,drev,temp,grev,swId);
}

void CalData::DateStamp::xmlPrint(std::ostream &out, CalData::Context &cxt, int offs, int maxLen) const
{
	// DateStamp always prints in multi-line mode, we simply need to see if we
	//  print as much as possible on each line or one token per line format.

	cxt.dstampBuf().clearData();
	cxt.dstampBuf().OStr()<<"<"<<_tDateStamp.getName();
	int lineLen = _tDateStamp.getName().size() +3; // Closing token length.
	cxt.dstampBuf().OStr().precision(2);
	if (_genRev  > 0.0000001) cxt.dstampBuf().OStr()<<" "<<_tGenerator  .getName()<<"='"<<_genRev <<"'";
	if (_dataRev > 0.0000001) cxt.dstampBuf().OStr()<<" "<<_tRevision   .getName()<<"='"<<_dataRev<<"'";
	if (_calTemp > 0.0000001) cxt.dstampBuf().OStr()<<" "<<_tTemperature.getName()<<"='"<<_calTemp<<"'";
	cxt.dstampBuf().OStr()<<">";
	if (maxLen > 1) 
		lineLen += cxt.dstampBuf().printLen() + _sTimeFormat.size();

	cxt.dstampBuf().printData(out,offs); // Print the open dateStamp tag.

	if (!_swVerId.empty()) {
		lineLen = maxLen +1;   // Having the SwID always forces multi-line print.
		int swLen = _tSwVersion.length()*2 + offs + strlen(_swVerId) + 5;
		if (swLen > maxLen) { 
			out<<std::endl;		// Print on separate lines.
			printOffs(out,offs)<<"  "<<"<"<<_tSwVersion.getName()<<">"<<std::endl;
			printOffs(out,offs)<<"    "<<_swVerId<<std::endl;
			printOffs(out,offs)<<"  "<<"</"<<_tSwVersion.getName()<<">";
		}
		else {
			out<<std::endl;		// Print on single line.
			printOffs(out,offs)<<"  "<<"<"<<_tSwVersion.getName()<<">"
							   <<_swVerId<<"</"<<_tSwVersion.getName()<<">";
		}
	}
	if (lineLen > maxLen) {// If DateStamp only, print on 1 line if possible. 
		out<<std::endl;
		printOffs(out,offs+2);
	}

	char buff[128];				// Now format and print the UTC date value.
	struct tm tagTime;
	time_t ttval(_utcTimeVal);

	if (convertGmtToTm(&tagTime, &ttval))
		if (strftime(buff, sizeof(buff), _sTimeFormat.c_str(), &tagTime) != 0)
			out<<buff;

	if (lineLen > maxLen) {
		out<<std::endl;
		printOffs(out,offs);
	}
	out<<"</"<<_tDateStamp.getName()<<">"
	   <<std::endl;				// Always terminate the DateStamp with a newline.
}

//-------------------------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const CalData::DateStamp &rhs) {
		char buff[128];
		struct tm tagTime;
		time_t ttval(rhs._utcTimeVal);

		if (convertGmtToTm(&tagTime, &ttval))
			if (strftime(buff, sizeof(buff), _sTimeFormat.c_str(), &tagTime) != 0)
				str<<buff;

		std::streamsize const precision(str.precision());
		str.precision(2);
		if (rhs._dataRev > 0.0000001) // Print Data Rev with 2 digits of presicion.
			str<<", Rev="<<rhs._dataRev;
		if (rhs._calTemp > 0.0000001) // Print temp with 2 digits of presicion.
			str<<", Temp="<<rhs._calTemp;
		if (rhs._genRev > 0.0000001) // Print generator Rev with 2 digits of presicion.
			str<<", GenRev="<<rhs._genRev;
		if (!rhs._swVerId.empty())
			str<<", SwID="<<rhs._swVerId;
		str.precision(precision);

		return str;
	}
}}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::Attribute::Attribute(const Cosmos::KeyNameToken &k, const char *val):
	_key(&k), _plen(0)
{
	// Initialize the _val.big.isSm/ps. Otherwize will get valgrind issue
	// of uninitialized condition in CalData::Attribute::value() "if (_val.big.isSm)"
	_val.big.isSm = 0;
	_val.big.ps   = _emptyString.c_str();

	if ((val == 0) || (*val == 0)) {
		_val.big.isSm = 0;
		_val.big.ps   = _emptyString.c_str();
		return;
	}
	int len=strlen(val);
	if ((len+1) > sizeof(_val.big)) {
		_val.big.isSm = 0;
		_val.big.ps = Cosmos::PooledString(val);
	}
	else strcpy(_val.sm,val); // Copy to local including null terminator.

	_plen = len + _key->getName().size() +3; // Account for t='v'
}

CalData::Attribute::Attribute(const Cosmos::KeyNameToken &k, Cosmos::PooledString ps):
	_key(&k), _plen(0), _val()
{
	_val.big.isSm = 0;
	_val.big.ps   = ps;
	int len=strlen(ps);
	_plen = len + _key->getName().size() +3; // Account for t='v'
}

CalData::Attribute::Attribute(const CalData::Attribute &rhs):
	_key(rhs._key), _plen(rhs._plen)
{
	// Initialize the _val.big.isSm/ps. Otherwize will get valgrind issue
	// of uninitialized condition in CalData::Attribute::value() "if (_val.big.isSm)"
	_val.big.isSm = 0;
	_val.big.ps   = _emptyString.c_str();
	_val.big = rhs._val.big;
}

CalData::Attribute::~Attribute()
{
}

CalData::Attribute &CalData::Attribute::operator=(const CalData::Attribute &rhs)
{
	if (this != &rhs) {
		_key  = rhs._key;
		_plen = rhs._plen;
		_val.big = rhs._val.big;
	}
	return *this;
}

bool CalData::Attribute::operator<(const CalData::Attribute &rhs) const
{
	if (this == &rhs) return false;
	if (_key <  rhs._key) return true;
	if (_key == rhs._key) return false;
	if (_plen <  rhs._plen) return true;
	if (_plen == rhs._plen) return false;
	if (_val.big.isSm <  rhs._val.big.isSm) return true;
	if (_val.big.isSm == rhs._val.big.isSm) return false;
	return (_val.big.ps < rhs._val.big.ps);
}

bool CalData::Attribute::operator==(const CalData::Attribute &rhs) const
{
	return (this == &rhs) || ((_key == rhs._key) && (_plen == rhs._plen) && 
							  (_val.big.isSm == rhs._val.big.isSm) && (_val.big.ps == rhs._val.big.ps));
}

bool CalData::Attribute::updateValue(const CalData::Attribute &rhs)
{
	if ((this != &rhs) && ((_plen != rhs._plen) || 
						   (_val.big.isSm != rhs._val.big.isSm) || (_val.big.ps != rhs._val.big.ps))) {
		_plen = rhs._plen;
		_val.big = rhs._val.big;
		return true;
	}
	return false;
}

const Cosmos::KeyNameToken &CalData::Attribute::key() const 
{
	return *_key;
}

const char *CalData::Attribute::value() const 
{
	if (_val.big.isSm) return _val.sm;
	return _val.big.ps;
}

int CalData::Attribute::printLen() const
{
	return _plen;
}

bool CalData::Attribute::empty() const
{
	return _plen == 0;
}

// Defend against future compiler or processor changes.  Print an error
// message if the size of the structure members is not what we expect.
void CalData::Attribute::checkStructure(bool forcePrint) const
{
    bool err(false);
    err |= sizeof(_val) != sizeof(_val.big);
    err |= sizeof(_val) != sizeof(_val.sm);
    err |= sizeof(_val) != (sizeof(_val.big.isSm) + sizeof(_val.big.ps)); 
    if (forcePrint || err) {
        if (err) std::cout<<" **ERROR**";
        std::cout<<" att:"<<this<<" sizeof: "<<sizeof(_val)<<" "<<sizeof(_val.big)<<" "<<sizeof(_val.sm)
                 <<"== ("<<sizeof(_val.big.isSm)<<"+"<<sizeof(_val.big.ps)
                 <<") : 0x"<<std::setfill('0')<<std::hex
                 <<std::setw(4)<<_val.big.isSm<<" "
                 <<std::setw(8)<<((Cosmos::ulong64)_val.big.ps)
                 <<std::setfill(' ')<<std::dec
                 <<" == "<<value()
                 <<std::endl;
    }
}

//-------------------------------------------------------------------------------------------
CalData::Element::const_iterator::const_iterator(const CalData::Element &rhs):
	_theIter(rhs.getIter())
{
}

CalData::Element::const_iterator::~const_iterator()
{
}

bool CalData::Element::const_iterator::atEnd() const
{
	return (!_theIter) ? false : _theIter->atEnd();
}

CalData::Element::const_iterator &CalData::Element::const_iterator::operator++() 
{
	if (_theIter) _theIter->next();
	return *this;
}

const CalData::Element &CalData::Element::const_iterator::operator*() const
{
	if (!atEnd()) return *_theIter->elem();
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element:const_iterator End of iteration", "Element not available");
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalData::Element::Element(const Cosmos::KeyToken &k, const CalData::Attributes &a):
	_key(k), _updateCnt(1), _saveCnt(0)
{
	if (!a.empty()) _attribs.reserve(a.size());
	for(int i(0); i < a.size(); ++i)
		if (!a[i].empty())
			_attribs.push_back(a[i]);
}

CalData::Element::~Element()
{
}

const std::string &CalData::Element::typeName(CalData::Element::ElemType etype) 
{
	switch (etype) {
	case CalData::Element::IValue: return _tIValue.getName();
	case CalData::Element::IArray: return _tIArray.getName();
	case CalData::Element::DValue: return _tDValue.getName();
	case CalData::Element::DArray: return _tDArray.getName();
	case CalData::Element::Map:    return _tMap.getName();
	case CalData::Element::Table:  return _sTable;
	default: return _sBranch;
	}
}

//-------------------------------------------------------------------------------------------
// Main traversal interface:
const CalData::Element &CalData::Element::operator[](const Cosmos::Token &t) const
{
	const Element *elem(find(t));
	if (elem) return *elem;
	std::stringstream detail;
	detail<<"Element ["<<t.str()<<"] does not exist";
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element(const) not found", detail.str());
}

const CalData::Element &CalData::Element::operator[](unsigned int idx) const
{
	const Element *elem(find(idx));
	if (elem) return *elem;
	std::stringstream detail;
	detail<<"Element ["<<idx<<"] does not exist";
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element(const) not found", detail.str());
}

CalData::Element &CalData::Element::operator[](const Cosmos::Token &t)
{
	Element *elem(find(t));
	if (elem) return *elem;
	std::stringstream detail;
	detail<<"Element "<<t.str()<<"] does not exist";
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element not found", detail.str());
}

CalData::Element &CalData::Element::operator[](unsigned int idx)
{
	Element *elem(find(idx));
	if (elem) return *elem;
	std::stringstream detail;
	detail<<"Element ["<<idx<<"] does not exist";
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element not found", detail.str());
}

double CalData::Element::revision() const
{
	return _dateStamp.valid() ? _dateStamp->dataRev() : 0;
}

bool CalData::Element::hasChange() const
{
	return _saveCnt != _updateCnt;
}

void CalData::Element::markChange()
{
	++_updateCnt;
}

void CalData::Element::dataChange()
{   // Clear out dateStamp since data has changed.
	// Will take on date when saved so all changed data gets same time mark. 
	// Also removes update needed indication.
	_dateStamp = 0; 
	setAttribute(_atUpdClr);
	markChange();
}

void CalData::Element::defaultSet()
{					   // Mark data change but leave update attribute.
	_dateStamp = 0;	
	setAttribute(_atUpdInit);
	markChange();
}

bool CalData::Element::needsDefault()
{								// See if save is at initialized value
	if (_saveCnt > 0) return false;
	_saveCnt = 1;			// _saveCnt sets to 1 or larger once set.
	return true;
}


void CalData::Element::markForUpdate(int utype) 
{								// Set the update state to requested. (non-empty value).
	switch (utype) {
	case CalData::Element::InitData:    setAttribute(_atUpdInit); return;
	case CalData::Element::OutOfDate:   setAttribute(_atUpdDate); return;
	case CalData::Element::TempRequest: setAttribute(_atUpdTemp); return;
	case CalData::Element::ConfigChange:setAttribute(_atUpdCnfg); return;
	case CalData::Element::Inactive:    setAttribute(_atUpdInact); return;
	default: setAttribute(_atUpdUser); return;
	}
}

const CalData::Element *CalData::Element::needsUpdate(int utype) const 
{
	const Attribute &updAt(getAttribute(_tNeedsUpdate));
	// If the "inactive" attribute is set for this Element, then by definition
	// it does not need update, and the cal data are valid, even if the
	// caller specifies "AnyValue".
	if (updAt == _atUpdInact)
		return 0;

	if (utype == AnyValue) return (!updAt.empty() ? this : 0);
	switch (utype) {
	case CalData::Element::InitData:    return ((updAt == _atUpdInit) ? this : 0);
	case CalData::Element::UserRequest: return ((updAt == _atUpdUser) ? this : 0);
	case CalData::Element::OutOfDate:   return ((updAt == _atUpdDate) ? this : 0);
	case CalData::Element::TempRequest: return ((updAt == _atUpdTemp) ? this : 0);
	case CalData::Element::ConfigChange:return ((updAt == _atUpdCnfg)? this : 0);
	default: return 0;
	}
}

int CalData::Element::getUpdateMark(bool goDeep) const
{
	const CalData::Element *elem(goDeep ? needsUpdate(AnyValue) : 0);
	if (!elem) return NoMark;
	const Attribute &updAt(elem->getAttribute(_tNeedsUpdate));
	if (updAt.empty()) return NoMark;
	if (updAt == _atUpdInit) return InitData;
	if (updAt == _atUpdUser) return UserRequest;
	if (updAt == _atUpdDate) return OutOfDate;
	if (updAt == _atUpdTemp) return TempRequest;
	if (updAt == _atUpdCnfg) return ConfigChange;
	if (updAt == _atUpdInact) return Inactive;
	return AnyValue;
}

std::string CalData::Element::getUpdateMarkName(int utype)
{
	switch (utype) {
	case CalData::Element::NoMark:      return "NoMark";
	case CalData::Element::InitData:    return "Using default data";
	case CalData::Element::UserRequest: return "User Cal request";
	case CalData::Element::OutOfDate:   return "Out of date";
	case CalData::Element::TempRequest: return "Temperature change";
	case CalData::Element::ConfigChange:return "Configuration change";
	case CalData::Element::Inactive:    return "Inactive";
	default: 
		std::stringstream str;
		str<<"Unknown reason:"<<utype;
		return str.str();
	}
}

bool CalData::Element::isValid(unsigned int dayLimit) const 
{
	// Do not check the DateStamp if the element is marked as Inactive
	// (i.e.  the Element should be skipped for cal expiration checking).
	const Attribute &updAt(getAttribute(_tNeedsUpdate));
	if (updAt == _atUpdInact)
		return true;

	if (!_dateStamp.valid()) return false; // Cannot be valid if no date-stamp.
	return !_dateStamp->hasExpired(dayLimit);
}

bool CalData::Element::updateState(const DateStamp *d, const Container *c)
{
	bool changed(d && !_dateStamp.valid());
	if (changed)
		_dateStamp = d;			// Only update datestamp if orig is cleared.

	if (_container != c) {
		changed = true;
		_container = c;			// Always update to latest container. 
	}
	if (changed) ++_updateCnt;	// Update change count.

	_saveCnt   = _updateCnt;	// Mark as saved.

	return (d != 0) && (*dateStamp() == *d); // Return true if matches new datestamp.
}

void CalData::Element::setPredessor(CalData::Element *pre)
{							  // Null value eliminates predessor link.
	if (pre) {
		if (elemType() != pre->elemType())
			COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element access error",
						 ("setPredessor() element type mis-match, "+typeName(elemType())+
						  " / "+typeName(pre->elemType())+" not compatible for node: "+name()));

		if (pre != _predessor.get()) 
			pre->setPredessor(_predessor);
	}
	if (pre != _predessor.get()) {		
		markChange();
		_predessor = pre;
	}
}

const CalData::Attribute &CalData::Element::getAttribute(const Cosmos::NameToken &t) const
{
	return getAttVal(_attribs,t);
}

void CalData::Element::setAttribute(const Cosmos::NameToken &t, const std::string &v) 
{
	setAttribute(CalData::Attribute(Cosmos::KeyNameToken::get(t,true), v.c_str()));
}

void CalData::Element::setAttribute(const Cosmos::KeyNameToken &t, Cosmos::PooledString ps) 
{
	setAttribute(CalData::Attribute(t, ps));
}

void CalData::Element::setAttribute(const CalData::Attribute &att)
{
	static bool checkOnce(true);
	if (checkOnce) {
			att.checkStructure(false);
			checkOnce = false;
	}
	bool hasEmpty(false);
	for(int i(0); i<_attribs.size(); ++i) 
		if (_attribs[i].key() == att.key()) {
			if (_attribs[i].updateValue(att))   // Update value.
				markChange(); // Value changed, mark it.
			return; // Done.
		}
		else hasEmpty |= _attribs[i].empty();

	if (att.empty())
		return;	   // Clear of non-existent attribute == nochange.

	if (!hasEmpty) 
		_attribs.push_back(att);
	else
		for(int i(0); i<_attribs.size(); ++i) 
			if (_attribs[i].empty()) {
				_attribs[i] = att; // Set to new info.
				break;
			}

	markChange();
}

void CalData::Element::getAttributes(CalData::Element::AttributeSet &atts) const
{
	for(int i(0); i<_attribs.size(); ++i) 
		if (!_attribs[i].empty()) 
			atts.insert(_attribs[i]);
}

void CalData::Element::stuffComment(Cosmos::XmlParser::TagSection *c)
{
	if (_comment.get() == c) return; // no change.
	_comment = c;
	markChange();
}

// Calc print length of open/close token which includes attributes.
unsigned int CalData::Element::tokenLen(bool hasContent) const
{
	unsigned int len = name().size() + 3;
	if (hasContent) len += (name().size() +2);
	for(Attributes::const_iterator itr(_attribs.begin()); itr != _attribs.end(); ++itr)
		len += itr->printLen()+1;
	return len;
}

unsigned int CalData::Element::memSize(bool goDeep) const
{
	unsigned int size(sizeof(*this) + (_attribs.size() * sizeof(Attribute)));
	if (_comment.valid())   size += _comment->memSize();
	if (goDeep &&
		_predessor.valid()) size += _predessor->memSize();
	return size;
}

unsigned int CalData::Element::accumInfo(unsigned int depth, CalData::Element::DataInfo &dInfo, 
										 CalData::Element::UniqueDates &uDates) const
{
	int max(depth+1);
	dInfo.memSize += memSize(false);
	dInfo.attSize += (_attribs.size() * sizeof(Attribute));
	dInfo.numAtts += _attribs.size();
	if (_dateStamp.valid()) uDates.insert(_dateStamp);
	if (_comment.valid())   dInfo.commSize += _comment->memSize();
	if (_predessor.valid()) {
		dInfo.numPred++; // Predessor's live at same depth, so only look for multi-level predessors.
		int x(_predessor->accumInfo(depth, dInfo, uDates));
		if (x > max) max = x;
	}
	return max;
}

void CalData::Element::displayInfo(std::ostream &ostr, int dive, const std::string &offs) const
{
	CalData::Element::UniqueDates uDates;
	CalData::Element::DataInfo dInfo;
	memset(&dInfo,0,sizeof(dInfo));
	accumInfo(0, dInfo, uDates);
	ostr<<offs<<*this<<", #Branches:"<<dInfo.numBranch;
	if (dInfo.maxBSize) ostr<<" maxLen="<<dInfo.maxBSize;
	ostr<<", #Tables:"<<dInfo.numTable;
	if (dInfo.maxTDim) ostr<<" maxDim="<<dInfo.maxTDim;
	if (dInfo.maxTSize) ostr<<" maxLen="<<dInfo.maxTSize;
	ostr<<", memSize:"<<dInfo.memSize<<", attSize:"<<dInfo.attSize
		<<", #Dates:"<<uDates.size()
		<<", #Predessors:"<<dInfo.numPred;
	if (dInfo.commSize) ostr<<", comments="<<dInfo.commSize;
	ostr<<std::endl<<offs<<"  #IVal:"<<dInfo.numIVal<<", #DVal:"<<dInfo.numDVal
		<<", #IArr:"<<dInfo.numIArr<<", #DArr:"<<dInfo.numDArr
		<<", maxArrLen="<<dInfo.maxArrLen<<", dataSize:"<<dInfo.dataSize
		<<std::endl;
	/*
	ostr<<std::endl
		<<offs<<"  sizes:"
		<<" Attribute:"<<sizeof(CalData::Attribute)
		<<" Date:"<<sizeof(CalData::DateStamp)
		<<" Element:"<<sizeof(CalData::Element)
		<<" DatePtr:"<<sizeof(CalData::DateStampPtr)
		<<" KeyIndex:"<<sizeof(Cosmos::KeyToken::Index)
		<<std::endl<<offs<<"  "
		<<" Branch:"<<sizeof(BranchElem)
		<<" Table:"<<sizeof(TableElem)
		<<" IValue:"<<sizeof(IValueData)
		<<" IArray:"<<sizeof(IArrayData)
		<<" DValue:"<<sizeof(DValueData)
		<<" DArray:"<<sizeof(DArrayData)
		<<std::endl;
	*/
}

//-------------------------------------------------------------------------------------------
// From scratch creater
CalData::Element *CalData::Element::makeElement(const Cosmos::KeyToken &key, ElemType etype)
{
	switch(etype) {
	case CalData::Element::IValue: return new IValueData(key,_emptyAttribs);
	case CalData::Element::IArray: return new IArrayData(key,_emptyAttribs);
	case CalData::Element::DValue: return new DValueData(key,_emptyAttribs);
	case CalData::Element::DArray: return new DArrayData(key,_emptyAttribs);
	case CalData::Element::Table:  return new TableElem (key,_emptyAttribs);
	default:                       return new BranchElem(key,_emptyAttribs);
	}
}
// From xml creater
CalData::Element *CalData::Element::makeElement(const Cosmos::XmlParser::TagSection &tag,
												const CalData::Attributes &atts, CalData::Context &cxt)
{
								// Scan attributes once looking for Element type.
	for(Attributes::const_iterator itr(atts.begin()), 
			eitr(atts.end()); itr != eitr; ++itr) {
		if (itr->key() == _tDimension) 
			return new TableElem(convertKey(tag.keyToken()),atts);
		if (itr->key() == _tIValue) return new IValueData(tag,atts,cxt);
		if (itr->key() == _tIArray) return new IArrayData(tag,atts,cxt);
		if (itr->key() == _tDValue) return new DValueData(tag,atts,cxt);
		if (itr->key() == _tDArray) return new DArrayData(tag,atts,cxt);
	}

	const char *cbuf(tag.contents().c_str());
	char c(0);
	for(unsigned int i(0), mnum(tag.contents().size()); i<mnum; ++i)
		if (!isspace(c=cbuf[i])) break; // Find first non-ws char

	if (isdigit(c) || (c == '-')) // Default to IValue if looks like an int value
		return new IValueData(tag,atts,cxt);

	return new BranchElem(convertKey(tag.keyToken()),atts,cbuf);
}

//-------------------------------------------------------------------------------------------
// Exception default interfaces.
const CalData::Element *CalData::Element::find(const Cosmos::Token &t) const
{ 
	if (t.empty()) return this;
	return NULL;
	/*
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("const find(token) not supported for "+typeName(elemType())+" element type")); 
	*/
}
const CalData::Element *CalData::Element::find(unsigned int idx) const
{ 
	if (idx==0) return this;
	return NULL;
	/*
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("const find(idx) not supported for "+typeName(elemType())+" element type")); 
	*/
}
CalData::Element *CalData::Element::find(const Cosmos::Token &t)
{ 
	if (t.empty()) return this;
	return NULL;
	/*
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("find(token) not supported for "+typeName(elemType())+" element type")); 
	*/
}
CalData::Element *CalData::Element::find(unsigned int idx)
{ 
	if (idx==0) return this;
	return NULL;
	/*
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("find(idx) not supported for "+typeName(elemType())+" element type")); 
	*/
}

CalData::Element &CalData::Element::create(const Cosmos::Token&, ElemType, char const *tableIndexNames)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("create(token) not supported for "+typeName(elemType())+" element type"));
}

CalData::Element &CalData::Element::create(unsigned int, ElemType, char const *tableIndexNames)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("create(token) not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::prune(CalData::Element&, const Cosmos::Token&) 
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("prune(token) not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::prune(CalData::Element&, unsigned int) 
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("prune(idx) not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::merge(CalData::Element*)
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("merge() not supported for "+typeName(elemType())+" element type"));
}

Cosmos::ConstArrayOfInt CalData::Element::getIArray() const
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("getIArray() not supported for "+typeName(elemType())+" element type"));
}
Cosmos::ArrayOfInt &CalData::Element::takeIArray()
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("takeIArray() not supported for "+typeName(elemType())+" element type"));
}

Cosmos::ConstArrayOfDouble CalData::Element::getDArray() const
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("getDArray() not supported for "+typeName(elemType())+" element type"));
}
Cosmos::ArrayOfDouble &CalData::Element::takeDArray()
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("takeDArray() not supported for "+typeName(elemType())+" element type"));
}

int CalData::Element::getI(int index) const
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("getI() not supported for "+typeName(elemType())+" element type"));
}

double CalData::Element::getD(int index) const
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("getD() not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::refIArray(const Cosmos::ConstArrayOfInt &arr) {
	setIArray(arr);				// Make copy by default.
}
void CalData::Element::setIArray(const Cosmos::ConstArrayOfInt&)
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setIArray() not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::refDArray(const Cosmos::ConstArrayOfDouble &arr) {
	setDArray(arr);				// Make copy by default.
}
void CalData::Element::setDArray(const Cosmos::ConstArrayOfDouble&)
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setDArray() not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::setI(int val, int index)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setI() not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::setD(double val, int index)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setD() not supported for "+typeName(elemType())+" element type"));
}

bool CalData::Element::setDefault(const Cosmos::ConstArrayOfInt&)
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setDefault(IArray) not supported for "+typeName(elemType())+" element type"));
}

bool CalData::Element::setDefault(const Cosmos::ConstArrayOfDouble&)
{
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setDefault(DArray) not supported for "+typeName(elemType())+" element type"));
}

bool CalData::Element::setDefault(int)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setDefault(int) not supported for "+typeName(elemType())+" element type"));
}

bool CalData::Element::setDefault(double)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("setDefault(double) not supported for "+typeName(elemType())+" element type"));
}

void CalData::Element::mergeIndexNames(char const *)
{ 
	COSMOS_THROW(Cosmos::RuntimeError, "CalData:Element Access error", 
				 ("mergeIndexNames() not supported for "+typeName(elemType())+" element type"));
}

//-------------------------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const CalData::Element &rhs) {
		str<<CalData::Element::typeName(rhs.elemType())<<"::"<<rhs.name();
		return str;
	}
}}

//-------------------------------------------------------------------------------------------
