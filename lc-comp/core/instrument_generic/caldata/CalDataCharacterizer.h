#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "corelib/caldata/CalData.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/generic/Instrument.h"
#include <list>

namespace LTXC {
	namespace Core { // We are in the Core component.

		class InstrCal {
		public:
			// CalMode of calTable.  Runtime/Diag usage is readOnly.
			//  FactoryCal  is mode indicating Factory cal is being performed.
			//   it is also a cal data flag: Characterizer::getFlag(); 
			//   that indicates a subtree of calData to save to on-board eeprom.
			//   Only one subtree can be factoryCal enabled.
			//  Previous mode indicates usage with previous cal mode.
			//   It is defaulted to read only cal.
			enum {PREVIOUS_CALMODE = -1, READONLY_CAL = 0, FIELD_CAL = 0x1, FACTORY_CAL = 0x2, FACTORY_DEFAULT = 0x4};
			int getCalMode() { return _calMode; }
			static const Cosmos::PooledString &getCalModeName(int);

			// CalWarning and Error status and messages show up as configErrors.
			//  In the Instrument config status thru the available system gui's.
			enum { STATUS_OK =0, 
				   CONFIG_INFO_MASK     = 0x0000F,
				   CONFIG_WARNING_MASK  = 0x00FF0,
				   CONFIG_ERROR_MASK    = 0xFF000,

				   MARKED_FOR_RECAL     = 0x00010,
				   CAL_OUTOF_DATE       = 0x00020,
				   CAL_TEMP_SWITCH      = 0x00040,
				   USING_DEFAULT_VALUES = 0x00080,
				   CAL_CONFIG_CHANGE    = 0x00100,
				   UPDATE_ERR_MASK      = 0x001f0,

				   CALFILE_MISSING      = 0x01000,
				   CALFILE_CORRUPT      = 0x02000,
				   EEPROM_CORRUPT       = 0x04000,
				   UNINITIALIZED        = 0xFFFFF  };

			// Enum to return check status of displayHwCal
			enum CheckStatus { NullCheck = 0, // Starting condition, no Hw or Sw Cal
						 CheckFailed = 0x1,
						 CheckPassed = 0x2,
						 NoCheck = 0x4, // Returned if checkFlags input of displayHwCal is false  
						 CheckFlags = 0x0f, // Lower 4 bits are for Pass/Fail or NoCheck indication 
						 // Following bits are for check type, can be expanded as needed
						 CheckLimit = 0x10,
						 CheckFull = 0x20   };

			int getCalState() const { return _calState; }
			virtual std::string getCalStateString() const;
			void setRootAttribute(CalData::Attribute const &attr);
			virtual std::string getFilePath() const; 
			// Following method will append context to the cal path (for use with Focus Cal Objects)
			virtual std::string getFocusCalFilePath() const; 

			//-----------------------------------------------------------------
			// Common Attributes used to embellish the caltable for readablity
			//  and provide instrument instance resolution / matching.
			//-----------------------------------
			static const CalData::Attribute   &nullFormatAttr();
			static const Cosmos::KeyNameToken &getFormatAttrName();
			static const Cosmos::KeyNameToken &getRegAttrName();
			static const Cosmos::KeyNameToken &getSerialNumAttrName();
			static const Cosmos::KeyNameToken &getSlotAttrName();

			//-----------------------------------------------------------------
			// Helper classes for cal management.
			//-----------------------------------
			// HwProgrammer: (optional) used to write caldata to the HW.
			class HwProgrammer {
				const Cosmos::PooledString _progrName;
			public:
				HwProgrammer(const char *name): _progrName(name) {}
				virtual ~HwProgrammer() {}

				const Cosmos::PooledString &getName() const { return _progrName; }

				// Write default cal values to hw cal registers.
				// If there is no hw cal registers, this call is a noop and
				// idriver should pull caldata and set hw registers with corrected values.
				// Mostly used by checker tests.
				// Caldata tree would be out of sync with hw after this call.
				// writeDataToHw() shoud be called again to sync caldata and hw.
				virtual void writeDefaultsToHw(Core::HWContext&) = 0;

				// Writes cal values out to hw cal registers.
				// If there is no hw cal registers, this call is a noop and
				// idriver would pull caldata and set hw registers with corrected values.
				virtual void writeDataToHw(Core::HWContext&, const CalData::Element&) = 0;

                // Writes default cal values to hw cal registers.
                // Should only be called on a single-level element as Branch is not supported.
                // Mostly used for focus cal tasks
				// Caldata tree would be out of sync with hw after this call.
				// writeDataToHw() shoud be called again to sync caldata and hw.
                virtual void writeDefaultCalFactorToHw(Core::Register&, const CalData::Element&, unsigned) {}

				// Writes cal values out to hw cal registers.
                // Should only be called on a single-level element as Branch is not supported.
                // Mostly used for focus cal tasks
				// If there is no hw cal registers, this call is a noop and
				// idriver would pull caldata and set hw registers with corrected values.
                virtual void writeCalFactorToHw(Core::Register&, const CalData::Element&, unsigned) {}

				// Prints out the data stored in the cal data structure (cache) to the ostream object 
				// along with the register readbacks of the corresponding cal registers.
				// If checkFlags input is true, status checking is skipped,
				// and NoCheck is returned.
				virtual CheckStatus displayHwCal(std::ostream&, bool checkFlags, Core::HWContext&, const CalData::Element&) {return NoCheck;}

			private: // Disallow copies of any kind.
				HwProgrammer(const HwProgrammer&);
				HwProgrammer &operator=(const HwProgrammer&);
			};
			static HwProgrammer &nullProgrammer();

			//-----------------------------------------------------------------
			// Characterizer is a caldata handler for cal values.
			//  It can contain cal values for a single item, an entire channel, or anything in between.
			//  It's a layer on top of the CalData elements.
			//  It has additional functionality for caldata xml tree creation and hw cal register access.
			//  It uses a HwProgrammer subclass to program the HW for leaf nodes to having HW registers.
			class Characterizer {
			public:
				typedef std::vector<Characterizer*> List;

				Characterizer(List&, const Cosmos::Token &name, CalData::Element::ElemType, 
							  const Cosmos::PooledString &tableIndexNames = Cosmos::PooledString::nullStr());
				virtual ~Characterizer();

				virtual const List &getChildren() const; // Default is an empty list.

				//-------------------------------------------------
				// Cal data validity checks: 
				//   Marks all leaves in this branch for update.
				//   Marked items are only cleared when the associated CalData value is updated.
				//   Mark only allowed in cal mode.
				virtual void markForUpdate(int t=CalData::Element::UserRequest);

				//   Check for update, deep tranversal looking for update attribute.
				//    Returns first element found that needs calibration.
				virtual const Characterizer *needsUpdate(int t=CalData::Element::AnyValue) const;

				// Perform a deep traversal checking if cal data is valid.
				//  All sub-items are checked to assure valid items exist (no update marks exist).
				//  FieldCal also checks daylimit. Default is 100 years. Subclass to define element / branch limits.
				virtual unsigned int getDayLimit() const { return getParent().getDayLimit(); }
				virtual bool isValid() const { return !needsUpdate() && (isFactoryCal() || getElement().isValid(getDayLimit())); }

				//-------------------------------------------------
				// Resource control method use in programming HW.
				//  Called prior to using the HwProgrammer for the Characterizer.
				virtual const Core::ResourceId &getManagedRsrcs() const { return getInstrInfo().getManagedResources(); }
				virtual void maskToValidResources(Resource &rsrc) const { rsrc &= getManagedRsrcs(); }

				//-------------------------------------------------
				// Write default cal values to hw cal registers.
				// Mostly used by checker tests.
				// Caldata tree will be out of sync with hw after this call.
				// writeDataToHw() shoud be called again to sync caldata and hw.
				virtual void writeDefaultsToHw(Core::HWContext&, bool dfltFacCal =false) const;

				// Writes cal values out to hw cal registers.
				virtual void writeDataToHw(Core::HWContext&) const;
				
				// Prints cal values stored in the cal data structure (cache) and the 
				// corresponding cal registers
				virtual CheckStatus displayHwCal(std::ostream&, bool checkFlags, Core::HWContext&) const;

				//-------------------------------------------------
				const Cosmos::PooledString &getNodeName() const { return _nodeName; }
				const Cosmos::PooledString &getNodePath() const { return _nodePath; }

				//-------------------------------------------------
				// Cal data access methods:
				const CalData::Element &getElement() const; // Read access to cal data, throws exception if not available.
				CalData::Element &accessElement() const; // Write access to cal data, throws exception if not available or not in calmode.

				// Parent access methods.
				virtual const Characterizer        &getParent() const; // Exception if parent not set.
				virtual       InstrCal             &getInstrCal()     const { return getParent().getInstrCal(); }
				virtual const Core::InstrumentInfo &getInstrInfo()    const { return getInstrCal().getInstrInfo(); }

				// Indication that item is in a FactoryCal branch of the tree.
				//  NOTE:: FactoryCal branches can only exist at the treeRoot level.
				virtual bool isFactoryCal() const { return getParent().isFactoryCal(); }

				// Revision change can be implemented on an elemnent / branch basis.
				virtual double getCalDataRevision() const { return getParent().getCalDataRevision(); }

				// Generic flags interface, usable user defined flag hierarchical support.
				virtual unsigned int getFlags() const { return getParent().getFlags(); }

				virtual void displayInfo(std::ostream&, bool deep=false, const std::string &offs="") const;

				// Used in construction. Adds parent reference.  Exception if called once parent is set.
				virtual void finalizeConstruction(Characterizer &par);
				virtual void verifyConstruction(const Characterizer&, std::string&); // Check FactoryCal hiearchy and builds full pathName.
				
                // Leaf node required methods to write the HW.
				//  Instrument must provide specialized HwProgrammed in the CharacterizerT types to program hw.
				//  If there is no hw cal registers, this call is a noop and
				//  idriver should pull caldata and set hw registers with corrected values.
				virtual HwProgrammer &getProgrammer() const { return nullProgrammer(); }

			protected:
				// Creates the given node XML subtree and
				// loads default (nominal) cal values if it is not already set.
				void initXML(CalData::Element&);
				void doInitXML(Characterizer *child, CalData::Element &elem) { if (child) child->initXML(elem); }
					
				// Clear operation dereferences calData for initialized data.
				//  Used when clearing out for a fresh init: load(mode = FACTORY_CAL only);
				virtual void _clearCalData();
				void doClearData(Characterizer *child) { if (child) child->_clearCalData(); }

				// Creates the given leaf node of the caldata xml tree and
				// loads its default (nominal) cal values if it is not already set.
				virtual void _initXML(CalData::Element&) = 0;

				// Internal access for usage at instantiation and initXML (building) time, by subclass members.
				CalData::Element &buildElement();

			private:
				Characterizer *_parent;	// Reference to our parent characterizer object.
				Cosmos::PooledString _nodePath;
				CalData::Element::ElemType _nodeType;
				const Cosmos::PooledString _nodeName;
				const Cosmos::PooledString _tableIndexNames;
				CalData::ElementPtr        _element;

				// Create a new element, and use recursive XML tree traversal to place it
				// at the bottom of the sub-tree specified by the vector of names.
				CalData::Element &_growNode(CalData::Element &node, Cosmos::Token &token);

				// Disallow copies of any kind.
				Characterizer(const Characterizer&);
				Characterizer &operator=(const Characterizer&);
			};
				
			//-------------------------------------------
			class Branch : public Characterizer {
			public:
				Branch(Characterizer::List&, const Cosmos::Token &name);
				virtual ~Branch() {}

				virtual void displayInfo(std::ostream&, bool deep=false, const std::string &offs="") const;
				virtual const Characterizer *needsUpdate(int t=CalData::Element::AnyValue) const;

				const List &getChildren() const { return _characterizers; }

				void writeDefaultsToHw(Core::HWContext&, bool dfltFacCal =false) const;
				void writeDataToHw    (Core::HWContext&) const;
				CheckStatus displayHwCal(std::ostream&, bool checkFlags, Core::HWContext&) const;

				void finalizeConstruction(Characterizer &par);

			protected:
				List &branchList() { return _characterizers; }

				void _initXML(CalData::Element&);
				virtual void _clearCalData();

			private:
				Characterizer::List _characterizers; // Branch elements.

				// Disallow copies of any kind.
				Branch(const Branch&);
				Branch &operator=(const Branch&);
			};

			//-----------------------------------------------
			//- Helper template for creating characterizers -
			template<typename TValue, CalData::Element::ElemType valType, typename TDefValue = TValue const &>
			class CharacterizerT : public Characterizer {
			public:
				// Single value interface, Type follows template valType.
				CharacterizerT(List &plist, const Cosmos::Token &name, TDefValue valDefault, 
							   HwProgrammer &hwProg= nullProgrammer()):
					Characterizer(plist, name, valType, Cosmos::PooledString::nullStr()),
					_valDefaultPerOuterDim(0), _idxOuter(0), _valDefault(valDefault), _programmer(hwProg),
					_valSizeInner(1), _aFormatInner(nullFormatAttr()), _valSizeOuter(0), _aFormatOuter(nullFormatAttr()) {
				}
				// One dimension table interface [valSizeInner].
				CharacterizerT(List &plist, const Cosmos::Token &name, TDefValue valDefault,
							   const CalData::Attribute &aFormatInner, int valSizeInner,
							   HwProgrammer &hwProg= nullProgrammer(), 
							   const Cosmos::PooledString &tblIdxNames= Cosmos::PooledString::nullStr()):
					Characterizer(plist, name, CalData::Element::Table, tblIdxNames),
					_valDefaultPerOuterDim(0), _idxOuter(0), _valDefault(valDefault), _programmer(hwProg),
					_valSizeInner(valSizeInner), _aFormatInner(aFormatInner), _valSizeOuter(0), _aFormatOuter(nullFormatAttr()) {
				}
				// Two dimension table interface [valSizeOuter][valSizeInner].
				CharacterizerT(List &plist, const Cosmos::Token &name, TDefValue valDefault,
							   const CalData::Attribute &aFormatInner,  int valSizeInner,
							   const CalData::Attribute &aFormatOuter, int valSizeOuter,
							   HwProgrammer &hwProg= nullProgrammer(), 
							   const Cosmos::PooledString &tblIdxNames= Cosmos::PooledString::nullStr(),
							   const Cosmos::PooledString &tblIdxNamesOuter= Cosmos::PooledString::nullStr()):
					Characterizer(plist, name, CalData::Element::Table, tblIdxNames),
					_valDefaultPerOuterDim(0), _idxOuter(0), _valDefault(valDefault), _programmer(hwProg), _valSizeInner(valSizeInner), _aFormatInner(aFormatInner),
					_valSizeOuter(valSizeOuter), _aFormatOuter(aFormatOuter), _tableIndexNames1(tblIdxNamesOuter) {
				}
				// Two dimension table interface [valSizeOuter][valSizeInner] with Defaults per outer dimension.
				CharacterizerT(List &plist, const Cosmos::Token &name, TValue const *const valDefaultPerOuterDim,
							   const CalData::Attribute &aFormatInner,  int valSizeInner,
							   const CalData::Attribute &aFormatOuter, int valSizeOuter,
							   HwProgrammer &hwProg= nullProgrammer(),
							   const Cosmos::PooledString &tblIdxNames= Cosmos::PooledString::nullStr(),
							   const Cosmos::PooledString &tblIdxNamesOuter= Cosmos::PooledString::nullStr()):
					Characterizer(plist, name, CalData::Element::Table, tblIdxNames),
					_valDefaultPerOuterDim(valDefaultPerOuterDim), _idxOuter(0), _valDefault(valDefaultPerOuterDim[0]), _programmer(hwProg), _valSizeInner(valSizeInner), _aFormatInner(aFormatInner),
					_valSizeOuter(valSizeOuter), _aFormatOuter(aFormatOuter), _tableIndexNames1(tblIdxNamesOuter) {
				}
				virtual ~CharacterizerT() {}
				
				virtual void selectDefault(unsigned idxOuter) { if (_valDefaultPerOuterDim) _idxOuter = idxOuter; }
				virtual TValue const &getDefault(int idxInner = 0) const { return (_valDefaultPerOuterDim) ? _valDefaultPerOuterDim[_idxOuter] : _valDefault; }
				
                HwProgrammer &getProgrammer() const { return _programmer; }

			protected:
				void _initXML(CalData::Element &node) {
					t_initXML(node, _aFormatOuter, _valSizeOuter, _tableIndexNames1, (&_programmer == &nullProgrammer()) ? Cosmos::PooledString::nullStr() : _programmer.getName());
				}

				void t_initXML(CalData::Element &node,
								   const CalData::Attribute &aFormatOuter = nullFormatAttr(), int valSizeOuter = 0,
								   const Cosmos::PooledString &tblIdxNamesOuter = Cosmos::PooledString::nullStr(), const Cosmos::PooledString &regName = Cosmos::PooledString::nullStr()) {

					const CalData::Attribute &aFormatl((valSizeOuter) ? aFormatOuter : _aFormatInner);
					if (!aFormatl.empty()) node.setAttribute(aFormatl);
					if (!regName.empty()) node.setAttribute(getRegAttrName(), regName);

					if (valSizeOuter) { // extra array dim
						for (int odx(0); odx < valSizeOuter; ++odx) {
							selectDefault(odx);
							t_initXML(node.create(odx, CalData::Element::Table, tblIdxNamesOuter));
						}
						selectDefault(0); // restore
					}
					else
						switch (node.elemType()) {
						case CalData::Element::Table:
							for (int idx(0); idx < _valSizeInner; ++idx)
								node.create(idx, valType).setDefault(getDefault(idx));
							break;
						default:
							node.setDefault(_valDefault);
							break;
						}
				}
				
			private:
				TValue const *const        _valDefaultPerOuterDim;
				unsigned                   _idxOuter;
				TDefValue                  _valDefault;
				HwProgrammer              &_programmer;
				const int                  _valSizeInner;
				const CalData::Attribute   _aFormatInner;
				const int                  _valSizeOuter;
				const CalData::Attribute   _aFormatOuter;
				const Cosmos::PooledString _tableIndexNames1;

				// Disallow copies of any kind.
				CharacterizerT(const CharacterizerT&);
				CharacterizerT &operator=(const CharacterizerT&);
			};
			typedef CharacterizerT<int,    CalData::Element::IValue, int> Integer;
			typedef CharacterizerT<double, CalData::Element::DValue, double> Double;
			typedef CharacterizerT<Cosmos::ConstArrayOfInt,    CalData::Element::IArray> IArray;
			typedef CharacterizerT<Cosmos::ConstArrayOfDouble, CalData::Element::DArray> DArray;

			//-------------------------------------------------------------------------------
			//- Common // Polynomial coeffient table used for most cal entries. -------------
			enum { // C0*x + C1*x^1 + C2*x^2 + C3*x^3
				COEFF_C0 = 0, // 1st order: offset
				COEFF_C1 = 1, // 2nd order: gain
				COEFF_C2 = 2, // 3rd order
				COEFF_C3 = 3, // 4th order
				COEFF_MAX, COEFF_GO_MAX = 2, // 2 coeffs max
			};

			//-------------------------------------------------------------------------------
			//- Common SystemSlotValue:Double with Slot=#, RefSlot=#, SlotsUsed=### attributes.
			class SystemSlotValue : public Double {
			public:
				SystemSlotValue(Core::InstrCal::Characterizer::List &parent, const Cosmos::Token &name, double dflt, HwProgrammer &hwProg = nullProgrammer());
				~SystemSlotValue() {}

				const CalData::Attribute &getSlotAttr() const;
				const CalData::Attribute &getRefSlotAttr() const;
				const CalData::Attribute &getSlotsUsedAttr() const;

				int getSlotId() const;
				int getRefSlotId() const;
				Cosmos::BitMask getSlotsUseds() const;

				void setSlotId(int slotId); // These cause an exception if not in calMode.
				void setRefSlotId(int slotId);
				void setSlotsUsed(const Cosmos::BitMask&);

			protected:
				void _initXML(CalData::Element&); // Normal init, with extra attributes added.

			private: // Disallow copies of any kind.
				SystemSlotValue(const SystemSlotValue&);
				SystemSlotValue &operator=(const SystemSlotValue&);
			};

			//---------------------------------------------------
			// User must provide a revision of the cal Data Definition.  
			//  This is attached to the calFile(dateStamp) when updated.
			// The value this returns needs to change with the revision of the structure.
			//  The XML nature of the data (eeprom and file) should isolate issues transparently
			//   however if revision mapping is needed at "load/save" time, the develper can create a
			//   Core::CalData::RevHandler for the associated cal element to provide translation.
			virtual double getCalDataRevision() const = 0;

			// Optionally the cal generator can provide a revision.
			//  This is attached to the calFile(dateStamp) when updated.
			virtual double getGeneratorRevision() const { return 0.0; }

			//---------------------------------------------------
			// Cal data validity checks:
			//   Marks all elements of the caltable update.
			//   Marked items are only cleared when the associated CalData value is updated.
			virtual void markForUpdate(int t=CalData::Element::UserRequest);

			// This function informs the caller if the data has been marked 
			//  for calibration at some earlier point in time.
			virtual bool needsUpdate(int t=CalData::Element::AnyValue) const;

			// This function informs the caller whether the calibration data is valid.
			//  This checks the calData to assure all data is valid (no update marks) and meets dayLimits.
			virtual bool isValid() const;

			//-------------------------------------------------

			const InstrumentInfo      &getInstrInfo() const { return _iInfo; }
			const Branch              &getRoot()      const { return _treeRoot; } // Only usable for (readOnly) access.
			const Characterizer::List &getChildren()  const { return _treeRoot.getChildren(); }

			virtual void save(); 
			// Following method will append context name to the saved calfile (for use with Focus Cal Objects)
			virtual void saveFocusCal();

			// Following method will load the calfile with the context name appended (for use with Focus Cal Objects)
			virtual void loadFocusCal();

			// These directly deligate to the Characterizer Tree, passing in the current cal Mode.
			// Iterate through all Characterizers to write default cal values to hw cal registers.
			//  Mostly used by checker tests.
			//  Caldata tree would be out of sync with hw after this call.
			//  Defaults for FactoryCal is not overwritten unless in Factory Cal mode.
			// writeDataToHw() shoud be called again to sync caldata and hw.
			void writeDefaultsToHw(Core::HWContext&);

			// Iterate through all Characterizers to write the whole caldata tree to hw cal registers.
			// If there is no hw cal registers, this call is a noop and
			// idriver should pull caldata and set hw registers with corrected values.
			// Mostly called by system reset/init and cal tasks.
			//  CalValues for all elements are written, given a HwProgrammer is provided.
			void writeDataToHw(Core::HWContext&);
			
			// Iterates through all Characterizers to print the caldata stored in the cal data
			// structure and the register readbacks of the corresponding cal registers
			// If there is no hw cal registers, this call is a no-op
			// Mostly used for debug purposes
			CheckStatus displayHwCal(std::ostream&, bool checkFlags, Core::HWContext&);
			
			virtual void displayInfo(std::ostream&, bool deep=false, const std::string &offs="") const; 

			//------------------------------------------------------------
			// Returns an instance (reference) to the system cal object for the given slot.
			static InstrCal *findCalTable(int slotId);
			
			// Returns an instance (reference) to the focus cal object for the given slot.
			static InstrCal *findFocusCalTable(int slotId, const std::string& context);

		protected:
			int       _calState;

			//-----------------------------------------------------------------
			// Top-level cal object provides management of the XML cal data.
			//  It reads / saves the file.
			//  Factory Cal data is saved to the instrument Eeprom.
			InstrCal(const InstrumentInfo&, const std::string& appStr = ""); 
			
			// Following ctor is intended for use with Focus Cal objects only
			InstrCal(const std::string& context, const InstrumentInfo&);

			void finalizeConstruction();  // To be called once all elements are defined.
			virtual ~InstrCal();

			// Used for construction 
			Characterizer::List &branchList() { return _treeRoot.getList(); }

			virtual void load(int calMode); 
			void loadFromFile(std::string const & fileName);

			// InstrCal::Branches marked as Factory cal are loaded/saved in eeprom by default.
			//  Subclass this to return Eeprom::nullEeprom() for no-eeprom
			//  or subdivide (using Eeprom::Section) to change default storage space.
			virtual Core::Eeprom &getFactoryCalEeprom() { return getInstrInfo().getInstr().getCalStorage(); }

			const CalData &calData() const;

		private:
			const InstrumentInfo &_iInfo;
			int _calMode;
			std::string _appendStr; 
			std::string _context; 

			//------------------------------------------------------------
			class TreeRoot : public Branch {
			public:
				TreeRoot(InstrCal&);
				~TreeRoot() {}

				void finalizeConstruction(Characterizer&); // To be called once all elements are defined.
				void verifyConstruction(const Characterizer&, std::string&); // Determines Factory Cal mode.

				void doInitXML(CalData::Element&); // Used to trigger tree initialization by InstrCal manager.
				void clearCalData() { _clearCalData(); } // access to protected Branch clear method.

				void markForUpdate(int);
				bool isValid() const;
				int getCalState() const;

				bool hasFactoryCal() const { return _hasFacCal; }

				List &getList() { return branchList(); }

				const Characterizer &getParent() const { return *this; } // Returns self as signal of root.
				InstrCal          &getInstrCal() const { return _iCalParent; }
				unsigned int          getFlags() const { return 0; } // Default is no special assignments.
				bool              isFactoryCal() const { return false; } // Root is never factory cal.
				unsigned int       getDayLimit() const { return 365*100; } // Default = 100 years.
				double      getCalDataRevision() const { return _iCalParent.getCalDataRevision(); }

				void displayInfo(std::ostream&, bool deep=false, const std::string &offs="") const;

			private:
				InstrCal &_iCalParent;

				bool _hasFacCal; // Indication factory cal branch(s) exist.

				// Disallow copies of any kind.
				TreeRoot(const TreeRoot&);
				TreeRoot &operator=(const TreeRoot&);
			};  // TreeRoot
			CalData *_calData; // CalData is a pointer it can be deleted when rebuild is required.
			TreeRoot _treeRoot;
			//------------------------------------------------------------
			bool readFacCalEeprom(CalData::Element&);
			bool writeFacCalEeprom(CalData::Element&);

			// Disallow copies of any kind.
			InstrCal(const InstrCal&);
			InstrCal &operator=(const InstrCal&);
		};   // InstrCal
	}
}
