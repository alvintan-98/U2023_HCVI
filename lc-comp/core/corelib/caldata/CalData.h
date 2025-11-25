/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*!
 * @defgroup CalData LTXC Cal management facility
 * @brief A calibration data management mechanism to support tester related
 *  HW calibration needs, providing data protection and validity checking.
 *
 * @file
 * @brief Defines xml based CalData object.
 * @ingroup Caldata
 *
 * @class LTXC::Core::CalData
 * @brief A CalData object that overlays an Xml structure used for data storage.
 *
 *  Implemented around objects:
 *
 * @verbatim
 *         CalData {
 *             Helper objects:
 *                Context
 *                RevHandler::<UserSubClass>
 *           
 *             Main data elements:
 *                Element -+--> DateStamp
 *                   |     +--> Container::<UserSubClass>
 *                   |     +--> Attributes
 *                   V
 *            <<Data/Branch>> :: Hidden private object types.
 *         }
 * @endverbatim
 *
 *  The CalData object provides oversight to the cal-data which is 
 *   hierarchical structure of Element objects made up of 
 *   branches and leaves containing the CalData contents.
 *   Every Element refers to a DateStamp, Container, and various 
 *   Attributes (token=value pairs).
 *
 *   The Container is where the data is read / written to.  It is 
 *    a pure virtual object and must be subClassed and registered to
 *    the CalData object to allow access to the data storage.
 *   
 *   The Context is a helper object used during parsing and printing 
 *    to maintain the current calDate stamp and Container information.
 *
 *   The RevHandler is a helper object that is used at Load and Save time.
 *    It is a pure virtual object and must be subClassed.  There are
 *    multiple RevHandlers allowed / expected.  One for each major section
 *    of CalData.  The RevHandler is used at cal data load and save times
 *    to validate the calData and provide up/down/default rev data 
 *    conversions as needed for the data.
 *
 ******************************************************
 *
 * @par
 * <B>Example xml file:</B>
 * @verbatim
 *      <HSIOInstrument PartNum='absd' SerialNum='xyz'>
 *        <Pmu>
 *          <Date Rev='1.0' Gen='2.1' Temp='23.5C'>
 *            <SwVer>UnisonRelease XyZ</SwVer>
 *            2009-10-22 19:34:15 UTC
 *		    </Date>
 *          <Gain>4082</Gain>
 *          <Offset>4082</Offset>
 *        </Pmu>
 *        <Tmu>
 *          <Date>2009-10-22 19:34:15 UTC</Date>
 *          <Gain   IArr='4'>4082,12089,48208,1083082</Gain>
 *          <Offset IArr='4'>4082,12089,48208,1083082</Gain>
 * @endverbatim
 *    
 ******************************************************
*/
/*
Acknowledgments: BAFritzsche: Initial creation 2009.
*/

#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/numeric/AccumValues.h"
#include <ostream>
#include "cosmlib/string_util/PooledString.h"
#include <map>
#include <iostream>
#include "cosmlib/token/Token.h"
#include "cosmlib/xml/XmlParser.h"

namespace LTXC
{
	namespace Core { // We are in the Core component.

		class CalData {
		public:

			//-----------------------------------------------------------------------
			// Forward defines.
			class Context;		// Parse / Print context.
			class Element;		// The main caldata object.
			class Container;	// Where data came from / was written to.
			//-----------------------------------------------------------------------
			class DateStamp {
				friend std::ostream &operator<<(std::ostream&, const DateStamp&);
				// DataStamp is refCounted since it can be referenced by others.
				mutable Cosmos::AtomicCounter _refCount; 

				const Cosmos::long64 _utcTimeVal; // UTC time in seconds since EPOCH
				const double         _dataRev;
				const double         _calTemp;
				const double         _genRev;
				Cosmos::PooledString _swVerId;

				~DateStamp(); // Only deletable by destroy method.
			public:
				void incRefCount() const { _refCount.inc(); }
				void destroy()     const { if (_refCount.dec()) delete this; }

				// If created with no reference, current time is used.
				DateStamp(Cosmos::long64 tval=0, double dataRev=0, double temp=0, 
						  double genRev=0, const Cosmos::PooledString &swVer=Cosmos::PooledString::nullStr());

				static Cosmos::long64 utcTime(Cosmos::long64 ref, unsigned int dayOffs);

				Cosmos::long64      utcTimeVal() const { return _utcTimeVal; }
				double          calTemperature() const { return _calTemp; }
				const Cosmos::PooledString &swVersionId() const { return _swVerId; }
				double            generatorRev() const { return _genRev; }
				double                 dataRev() const { return _dataRev; }

				bool             hasExpired(unsigned int daylimit) const; // Day limit of 0 is no limit.
				Cosmos::long64 timeToExpire(unsigned int daylimit) const; // Returns 0 if expired, 0x7fffffff for no limit.

				bool operator==(const DateStamp&) const;
				bool operator!=(const DateStamp &rhs) const { return !(*this == rhs); }
				bool operator<(const DateStamp&) const;

				//----------------------------------
				// matching parse and print methods
				void xmlPrint(std::ostream&, Context&, int offs=0, int maxLen=0) const;
				static DateStamp *parseDate(const Cosmos::XmlParser::TagSection*, Context&);

			private: // Disallow copies of any kind.
				DateStamp(const DateStamp&);
				DateStamp &operator=(const DateStamp&);
			};
			typedef Cosmos::ManagedObjectPointer<const DateStamp> DateStampPtr;
			typedef Cosmos::ManagedObjectPointer<const Container> ContainerPtr;

			//--------------------------------------------------------------------
			class Attribute {
				const Cosmos::KeyNameToken *_key; // Key remains constant.
				int _plen;		// Print length.
				union {
					struct _big {
						Cosmos::ulong64 isSm;
						const char* ps;	// Large attributes use PooledString storage.
					} big;
					char sm[sizeof(struct _big)]; // Simple attributes contain own data.
				} _val;
			public:
				Attribute(const Cosmos::KeyNameToken&,const char *v=0);
				Attribute(const Cosmos::KeyNameToken&,Cosmos::PooledString);
				Attribute(const Attribute&);
				~Attribute();
				Attribute &operator=(const Attribute&);
				bool operator<(const Attribute&) const; // Allows usage in sets.
				bool operator==(const Attribute&) const;
				bool updateValue(const Attribute&); // Returns true if value changed.
				const Cosmos::KeyNameToken &key() const;
				const char *value() const;
				int printLen() const;
				bool empty() const;
				void checkStructure(bool) const;
			};
			typedef std::vector<Attribute> Attributes;
			//--------------------------------------------------------------------
			typedef Cosmos::ManagedObjectPointer<Element> ElementPtr;
			class Element {
				friend std::ostream &operator<<(std::ostream&, const Element&);

				// Element is refCounted since it can be referenced by others.
				mutable Cosmos::AtomicCounter _refCount; 

				const Cosmos::KeyToken &_key;
				Attributes   _attribs;   // This elements attributes.

				unsigned int _updateCnt; // Update count increments on each change.
				unsigned int _saveCnt;   // Update count last time saved.

				DateStampPtr _dateStamp; // DateStamp we are created with. Cleared on cal data change,
				                         // and set when the CalData object is saved.
				                         // Any element with a null (empty) DateStamp
				                         // will point to the parent element's
				                         // DateStamp.  At runtime within a cal
				                         // session, if the dateStamp is empty, the
				                         // data has been modified in the current
				                         // session.
				ContainerPtr _container; // Our container, where created / last saved from.
				ElementPtr   _predessor; // Link data of same type.

				Cosmos::XmlParser::TagSectionPtr _comment;

			protected:
				virtual ~Element();	// Only deletable by baseclass destroy method.
				Element(const Cosmos::KeyToken&, const Attributes&); // Only createable by subclass objects

				// Helper routine to determine if default value is needed. 
				bool needsDefault();
				void defaultSet();

				// Fill open token, returns required close token length.
				unsigned int tokenLen(bool hasContent) const;

				//----------------------------------------------------------------
				class TypeItr {
				public:
					TypeItr() {}
					virtual ~TypeItr() {}
					virtual void           next() =0; // Only supports increment.
					virtual bool          atEnd() const =0;
					virtual const Element *elem() const =0;
				private: // Disallow copies of any kind.
					TypeItr(const TypeItr&);
					TypeItr &operator=(const TypeItr&);
				};
				virtual TypeItr *getIter() const =0;

			public:
				//----------------------------------------------------------------
				class const_iterator { // Simple iteration for fast walk thru data,
					TypeItr *_theIter;
				public:
					const_iterator(const Element&); // Type (specific) Itr is obtained from Element.
					~const_iterator();
					bool atEnd() const;
					const_iterator &operator++(); // Only support pre-increment.
					const Element &operator*() const; // Access when atEnd is an exception.
				private: // Disallow copies of any kind.
					const_iterator(const const_iterator&);
					const_iterator &operator=(const const_iterator&);
				};

				//----------------------------------------------------------------
				void incRefCount() const { _refCount.inc(); }
				void destroy()     const { if (_refCount.dec()) delete this; }

				//----------------------------------------------------------------
				//----------------------------------------------------------------
				// Main access interface:
				//-----------------------
				const Cosmos::KeyToken &keyToken() const { return _key; }
				const std::string          &name() const { return keyToken().getName(); }

				const DateStamp   *dateStamp() const { return _dateStamp;  }
				const Container   *container() const { return _container; }
				const Element  *getPredessor() const { return _predessor; }
				const Attributes &attributes() const { return _attribs; }

				// Attribute access as a set or directly to specific item.
				const Attribute &getAttribute(const Cosmos::NameToken&) const;

				const Cosmos::XmlParser::TagSection *comment() const { return _comment; }

				double revision() const; // Revision obtained from attached datestamp.

				typedef enum { IValue, IArray, DValue, DArray, Branch, Table, Map } ElemType;
				virtual ElemType elemType() const =0;
				static const std::string &typeName(ElemType);

				// Returns number of Table[] items for an element.
				virtual unsigned int numItems() const { return 0; }

				//----------------------------------------------------
				// Tree Traversal:
				//----------------
				// Branch access: Returns [key] within this element.
				// Table  access: Returns [idx] within this element.
				//  Find returns null if not present, both Branch/Table versions.
				//  Branch/Table access guarantee's return, issuing exception if not there.
				//   Access to element "" returns self, always.
				//   Table access to element 0 of non-table items returns self.
				const Element &operator[](const Cosmos::Token&) const;
				const Element &operator[](unsigned int idx) const;
				virtual const Element *find(const Cosmos::Token&) const;
				virtual const Element *find(unsigned int idx) const;

				// Non-const versions return write-able objects.
				//  [] operators throw exception when elements don't exists.
				Element &operator[](const Cosmos::Token&);
				Element &operator[](unsigned int idx);
				virtual Element *find(const Cosmos::Token&);
				virtual Element *find(unsigned int idx);

				//----------------------------------------------------
				// Runtime Data access: (readOnly)
				//--------------------------------
				//  Usage on a non-data element (!isDataElement()) will issue exception.
				virtual bool isDataElement() const =0;
				virtual unsigned int numVals() const { return 0; }
				//  Single value items ignore index.
				virtual int    getI(int index=0) const;
				virtual double getD(int index=0) const;
				//  An array of 1 is returned from a single value.
				virtual Cosmos::ConstArrayOfInt    getIArray() const;
				virtual Cosmos::ConstArrayOfDouble getDArray() const;

				//----------------------------------------------------------------
				// Data modification area:
				//------------------------
				// Usage on a non-data element (!isElement()) will issue exception.
				virtual void setI(   int val, int index=0);
				virtual void setD(double val, int index=0);
				virtual void setIArray(const Cosmos::ConstArrayOfInt&);
				virtual void setDArray(const Cosmos::ConstArrayOfDouble&);
				//-------------------------------------------
				// Reference array for save operations, without ownership.
				// ** USER must assure referenced data outlives the CalData object.
				virtual void refIArray(const Cosmos::ConstArrayOfInt&);
				virtual void refDArray(const Cosmos::ConstArrayOfDouble&);
				//-------------------------------------------
				// Take array, takes ownership of contained data buffer.
				// ** USER must assure taken data outlives the CalData object.
				// ** Only one take is allowed per object. Any others will issue exception.
				virtual Cosmos::ArrayOfInt &takeIArray();
				virtual Cosmos::ArrayOfDouble &takeDArray();

				// If set with an empty string, the token is removed from the table.
				void setAttribute(const Cosmos::NameToken&, const std::string&);
				void setAttribute(const Cosmos::KeyNameToken&, Cosmos::PooledString);
				virtual void setAttribute(const Attribute&);

				void stuffComment(Cosmos::XmlParser::TagSection*);

				//----------------------------------------------------------------
				// Cal data update request interface:
				//-----------------------------------
				//   Update state is handled as an attribute on the leaf DataElements
				//   The attribute is automatically cleared when the data 
				//   is changed via a setX interface on the leaf.

				//   Marking for update modifies the CalData tree indicating an update 
				//    request, this marks the CalData as modified but does not change 
				//    the date stamp so the marked data can remain valid.
				//    Glossary:
				//    InitData     - element has been created in the cal struct, but not yet
				//                   calibrated (it has default values).
				//    UserRequest  - The user in this case is the DCV code.  If an
				//                   element is marked with this attribute, needsUpdate
				//                   will return true until new cal data have been
				//                   saved.
				//    OutOfDate    - this mark will be set by the cal data handler if the
				//                   timestamp on the element is older than getDayLimit().
				//                   Note that Unison DCV code uses a different mechanism
				//                   to set and check the cal interval.
				//    TempRequest  - indicates that temperature has changed beyond the
				//                   allowed cal drift range.  The DCV code needs to
				//                   set this if needed; the cal data handler does not
				//                   currently manage temperature tracking.
				//    ConfigChange - this mark is set by the CalData class if the
				//                   tester config has changed, e.g. if the current slot
				//                   != the slot where calibration was run.
				//    Inactive     - element is defined in the cal data struct, but not
				//                   used by the cal program (e.g. reserved for future use).
				//    AnyValue     - Used when checking, not stored in the calfile.  If
				//                   mark has been set (i.e. mark != 0), then needsUpdate
				//                   will return true.
				enum { NoMark=0, InitData, UserRequest, OutOfDate, TempRequest, ConfigChange,
					Inactive, AnyValue };
				//   Marks all leaves in this branch for update.
				virtual void markForUpdate(int t=UserRequest);

				//   Check for update, deep tranversal looking for update attribute.
				//    Return first element detect with matching update attribute.
				virtual const Element *needsUpdate(int t= AnyValue) const;
				int getUpdateMark(bool goDeep=false) const; // Returns update mark on element or tree(goDeep=true).
				static std::string getUpdateMarkName(int); // Returns string value of updateMark name.

				// Perform a deep traversal checking if cal data is valid for day limit.
				virtual bool isValid(unsigned int dayLimit) const;

				//----------------------------------------------------------------
				// Hierachy creation / setting default values:
				//--------------------------------------------
				//  Create returns existing or creates new item.
				//   An exception is throw if existing item is of wrong type.
				//   Only operates on an individual token basis. 
				//     Will issue exception if multi-value token given.
				//   DataElements are marked as update needed.
				virtual Element &create(const Cosmos::Token&, ElemType etype=Branch, char const *tableIndexNames = 0);
				virtual Element &create(unsigned int        , ElemType etype=Branch, char const *tableIndexNames = 0);

				// Default routines, only apply values to newly created objects.
				//  They are a no-op on existing elements.
				//  They return true if value was defaulted.
				virtual bool setDefault(   int val); // For IValue elements
				virtual bool setDefault(double val); // For DValue elements
				virtual bool setDefault(const Cosmos::ConstArrayOfInt&); //    For IArray elements
				virtual bool setDefault(const Cosmos::ConstArrayOfDouble&); // For DArray elements

				//----------------------------------------------------------------
				// Debug / analysis interface:
				//----------------------------
				// Delta with given element returning a delta Element tree.
				virtual Element *delta(const Element *rhs) const =0;
				// Helper method used with delta statistics.
				virtual void accumValues(Cosmos::AccumValues&) const =0;

				// Display usefull debug information about the contents. depth: -vals stop vals from bottom.
				virtual void displayInfo(std::ostream &ostr, int depth=1, const std::string &offs="") const;
				virtual unsigned int memSize(bool goDeep=true) const;
				typedef struct {
					unsigned int memSize, dataSize, attSize, commSize;
					unsigned int numAtts, numPred, numBranch, numTable;
					unsigned int numIVal, numDVal, numIArr, numDArr;
					unsigned int maxBSize, maxTSize, maxTDim, maxArrLen;
				} DataInfo;
				typedef std::set<DateStampPtr> UniqueDates;
				virtual unsigned int accumInfo(unsigned int depth, DataInfo&, UniqueDates&) const;

				// Returns the list of contained tokens.
				typedef std::set<Cosmos::KeyToken::Index> KeySet;
				virtual void getKeys(KeySet&) const {}

				// Returns a set of contained attributes.
				typedef std::set<Attribute> AttributeSet;
				virtual void getAttributes(AttributeSet&) const;

				//----------------------------------------------------------------
				//----------------------------------------------------------------
				// System / handler access methods.
				//---------------------------------
				// See if any changes are present.
				//  Non-const version remembers update state.
				//  Const version does a deep check (with short circuit) if to see if modified.
				virtual bool hasChange() const;
				virtual bool hasChange() { return ((const Element*) this)->hasChange(); }
				void dataChange(); // Clears datestamp and marks change.
				void markChange();

				// Sets Date and Container info as needed, clearing change state.
				bool updateState(const DateStamp*, const Container*);

				// Merge, updates position [element.key] to reference given section data.
				//  existing entry becomes a predessor of the merged element.
				virtual void merge(Element*);

				// Prunes (destroys) the selected section located at [name] / [idx],
				//  along with any attached predessor information.
				//  Throws exception if section does not match referenced position.
				virtual void prune(Element&, const Cosmos::Token&);
				virtual void prune(Element&, unsigned int idx);

				// Predessor is a back linked list of associated CalData::Elements.
				//  Without any sorting it is simply ordered by instantiation order.
				void setPredessor(Element*);
				Element *getPredessor() { return _predessor; }

				//----------------------------------------------------------------
				// Writes the data in XML format to the given stream.
				virtual void printXmlTree(std::ostream&, Context&, int maxLength=0, 
										  bool addCR=false, int offs=0) const =0;
				virtual unsigned int printLen(Context&, unsigned int offs, int maxLen) const =0;

				//----------------------------------------------------------------
				// Creation interfaces.  Xml make matches print format.
				static Element *makeElement(const Cosmos::KeyToken&, ElemType);
				static Element *makeElement(const Cosmos::XmlParser::TagSection&, 
											const Attributes&, Context&);

				virtual void mergeIndexNames(char const *tableIndexNames);

			private: // Disallow copies of any kind.
				Element(const Element&);
				Element &operator=(const Element&);
			};

			//--------------------------------------------------------------------
			// BuildupBuffer used for save operations of Xml OpenTag and dataContent.
			//  Provides a common buffer to stop re-allocation operations.
			class BuildupBuffer : public std::streambuf {
				char *_buf;
				unsigned int _bufSize;
				unsigned int _curPos;
				unsigned int _leadOffs;
				std::ostream _ostream;
				// All methods are called via the base std::streambuf class.
				int sync();
				int_type overflow(int_type c = traits_type::eof());
			public:
				BuildupBuffer();
				~BuildupBuffer();
				std::ostream &OStr() { return _ostream; }
				unsigned int printLen();  // Return data print length.
				std::ostream &printData(std::ostream&, int offs=0); // Print contained data to given ostream.
				void insertOffs(int); // Insert leading offset to data.
				void clearData(); // Clears contained data, resets pointers.
			private: // Disallow copies of any kind.
				BuildupBuffer(const BuildupBuffer&);
				BuildupBuffer &operator=(const BuildupBuffer&);
			};

			//--------------------------------------------------------------------
			// Context helper object used for load/save operations.
			//  Provides the stack based context for handling datestamps.
			//  On load it also provides the converter error list.
			class Context {
				ContainerPtr _container;
				DateStampPtr _dateStamp;
				std::vector<std::string> _errList;
				BuildupBuffer _openTagBuff;
				BuildupBuffer _contentBuff;
				BuildupBuffer _dstampBuff;
				void setDateStamp(const DateStamp *d) { _dateStamp = d; }
			public:
				Context(const Container *c): _container(c) {}
				~Context() {}
				void accumError(const std::string &s) { _errList.push_back(s); }
				const Container *container() const { return _container.get(); }
				const DateStamp *dateStamp() const { return _dateStamp.get(); }
				const std::vector<std::string> &getErrors() const { return _errList; }

				BuildupBuffer &openTagBuf() { return _openTagBuff; }
				BuildupBuffer &contentBuf() { return _contentBuff; }
				BuildupBuffer &dstampBuf()  { return _dstampBuff; }

				class DateStampPusher {
					Context &_cxt;
					DateStampPtr _prev;
				public:
					DateStampPusher(Context &c, const DateStamp *d):
						_cxt(c), _prev(c.dateStamp()) { if (d != 0) _cxt.setDateStamp(d); }
					~DateStampPusher() { _cxt.setDateStamp(_prev); }
				private:
					DateStampPusher(const DateStampPusher&);
					DateStampPusher &operator=(const DateStampPusher&);
				};
			private: // Disallow copies of any kind.
				Context(const Context&);
				Context &operator=(const Context&);
			};

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			// Pure virtual object used to uprev / down rev the cal files.
			class RevHandler {
			public:
				RevHandler();
				virtual ~RevHandler();

				//--------------------------------------------------------------
				// See if converter handles this section.
				virtual bool handlesElement(const Element&) = 0;
				virtual            double dataRev() = 0;
				virtual            double temperature() = 0;
				virtual            double generatorRev() = 0;
				virtual const Cosmos::PooledString &releaseName() = 0;

				//--------------------------------------------------------------
				// If converter handles section, let it figure out how to do it.
				//  Create current is called when down rev data is detected at load time.
				//  Downrev used when saving data where old Rev SW is running.
				virtual Element *createCurrRev(const Element&) =0;
				virtual Element *createDownRev(const Element&, double rev) =0;

				virtual Element *createDefault(const Cosmos::Token&, unsigned int idx=0) =0;

				virtual void processForLoad(Element*) = 0;
				virtual void processForSave(Element*) = 0;

			private: // Disallow copies of any kind.
				RevHandler(const RevHandler&);
				RevHandler &operator=(const RevHandler&);
			};

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			// Pure virtual object where CalData::Element data is located.
			class Container {
				mutable Cosmos::AtomicCounter _refCount; 
			protected:
				virtual ~Container(); // Only deletable by baseclass destroy method.
			public:
				void incRefCount() const { _refCount.inc(); }
				void destroy()     const { if (_refCount.dec()) delete this; }

				Container();

				virtual std::string getName() const =0; // Used for error / info messages.
				virtual std::string getFileName() const { return ""; }  // Empty name for non-file container.

				// User takes ownership and needs to
				//  close & delete objects when complete.
				virtual Cosmos::XmlParser::InFile *openInFile() =0;
				virtual std::ostream *openOutFile() = 0;

			private: // Disallow copies of any kind.
				Container(const Container&);
				Container &operator=(const Container&);
			};

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			CalData();
			virtual ~CalData();

			//--------------------------------------------------------------------
			// DataManagement interface:
			//---------------------------------------------
			const Element &root() const; // Const access for typical runtime usage.

			// Set the container for our data, write/read.
			//  Container can be an eeprom or file.
			void setContainer(Container*);
			Container *getContainer() const; // Returns null if no container set.
			// Load performs up-rev of data to current rev.
			// Save performs down-rev of latest data for any prior revData contained.
			virtual void load(bool printStats=false); // Loads all caldata found in given container.
			virtual bool save(DateStampPtr p=0); // Saves all contained caldata to given container.

			// Set the DateStamp for all modified data elements.
			//  This is to be used in the cal process where sub-sections are cal'd
			//  with seperate time-marks to help assure consistent date dependencies.
			//  If there are modified elements, this has a side-effect to clear 
			//   the container reference in all elements, assuring the elements
			//   are marked to be saved.
			virtual bool setDate(DateStampPtr);

			// Full write access, used at startup time.
			//   Config uses write access to merge separate calData trees together
			//    and do revision/temperature pruning.  No data is changed.
			//  Given name is used when creating a new(empty) calData element.
			//  If loaded from a file, the top-level block is returned with write access,
			//   named as defined in the xml-file.
			Element &writeAccess(const std::string &newTreeMainBlockName="Instr");

			// Prune the cal data to the release matching revision with the 
			//  most valid date-stamp (accounting for temperature where needed).
			//  The registered RevHandlers are used to determine the current Rev.
			//    If no RevHandler is registered, the latest rev is preserved.
			//  The registered DateStamp is used for the dateStamp sorting. 
			//    If it provides temperature sorting, this is used for pruning.
			//  When complete the calTree has all Element predessors cleared.
			virtual void pruneRev(); // Prunes prior rev data from tree.

			static bool backupCalFile(const std::string &file_path);

			//--------------------------------------------------------------------
		protected:
			Cosmos::ManagedObjectPointer<Container> _currContainer;
			ElementPtr   _calData;

			//--------------------------------------------------------------------
			// Recursively called for each element in the tree.
			//  Done here since the RevHandler and DateSorting is separate
			//   from the CalData::Element tree itself.
			void pruneToValidEntries(Element*,Element*,int);

			// Recursively called for each element in the tree.
			//  Done prior to xml print to set the dateStamps in the Elements.
			bool updateDateStamp(Element*,Context&);

			// Recursively called for each Xml section to extract the caldata.
			Element *extractData(const Cosmos::XmlParser::TagSection*, Context&);

			RevHandler *findRevHandler(const Cosmos::Token&) const;

			//--------------------------------------------------------------------
		private: // Disallow construction of any type.
			CalData(const CalData&);
			CalData &operator=(const CalData&);
		};
	}
}
