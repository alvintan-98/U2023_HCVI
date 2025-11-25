#ifndef _XDB_REGISTER_TYPEINFO_H_
#define _XDB_REGISTER_TYPEINFO_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  XDB Register type information.
 *   XDB = Xml DataBase of instrument registers
 * 
*/
/*
Acknowledgments: Concepts and datatypes copied from XTOS and Unison RDB system SW.
*/

#include "cosmlib/bitmask/BitMask.h"
#include <map>
#include <set>
#include <string>
#include <vector>

// Type used for all register string value type definitions.
#ifdef _WINDOWS
#define XDB__REG_STRING_TYPE static const char * 
#else
#define XDB__REG_STRING_TYPE static __attribute__((unused)) const char *
#endif


namespace LTXC
{
	namespace XDB {

		// Type used for all register addresses.
		typedef unsigned int REG_ADDR_TYPE;

		// Type used for all register bitfield mask definitions.
		typedef unsigned int REG_MASK_TYPE;

                typedef unsigned int REGTEST_MIN_FPGA_REV;
                typedef unsigned int REGTEST_WR_MASK;
                typedef unsigned int REGTEST_WE_MASK;
                typedef unsigned int REGTEST_RD_MASK;
                typedef unsigned int REGTEST_FMT;
                

		//------------------------------------------------------------------
		// Register Write control bits.
		//  We support upto 16 control bits with 16 data bits in a 32bit register.
		class RWBitControl { // [ WE bit ] = field bits. 
			struct _CCtl { REG_MASK_TYPE cType, affectedBits; } _ctlTable[32];
			REG_MASK_TYPE _controlBits; // Sum of all controlBits.
			REG_MASK_TYPE _managedBits; // Sum of all controlled & affected Bits.
			void _stuff(const char *ctype, REG_MASK_TYPE control, REG_MASK_TYPE affected); 
		public:
			RWBitControl(const char *ctype, REG_MASK_TYPE ctrlBit, REG_MASK_TYPE affectBits, 
						 const char *cterm=0, ...);
			~RWBitControl();

			REG_MASK_TYPE allControl() const { return _controlBits; }
			REG_MASK_TYPE allManaged() const { return _managedBits; }
			REG_MASK_TYPE calcEffect(REG_MASK_TYPE cBits, REG_MASK_TYPE data, REG_MASK_TYPE &mask) const;

			// Used to display bit control table.
			const char     *getControlType(REG_MASK_TYPE bit) const;
			REG_MASK_TYPE getControlAffect(REG_MASK_TYPE bit) const;

		private: // Disallow copies of any kind.
			RWBitControl(const RWBitControl&);
			RWBitControl &operator=(const RWBitControl&);
		};

		//------------------------------------------------------------------
		// MemHydrant address pointer information.
		class MemHydrant {
			REG_ADDR_TYPE _hydPtrReg; // Register address of Hydrant pointer.
			REG_MASK_TYPE _addrField; // Field mask of memory address.
			unsigned int _simDepth; 
		public:
			MemHydrant(unsigned int depth, REG_ADDR_TYPE regAddr, REG_MASK_TYPE addrField);
			~MemHydrant();

			unsigned int   getDepth() const { return _simDepth; }
			REG_ADDR_TYPE hydPtrReg() const { return _hydPtrReg; }
			REG_MASK_TYPE addrField() const { return _addrField; }

		private: // Disallow copies of any kind.
			MemHydrant(const MemHydrant&);
			MemHydrant &operator=(const MemHydrant&);
		};

		//------------------------------------------------------------------
		// Defined register within a PCI bar space.
		class RegisterInfo {
			friend std::ostream &operator<<(std::ostream&, const RegisterInfo&);
			const std::string      _name;
			const REG_ADDR_TYPE    _func;
			const Cosmos::BitMask &_rsrcs;
			const REG_MASK_TYPE    _controlableBits;  // SW controllable (has read affect) bits.

			friend class RegisterTable; // RegTable can stuff RegWEControl and MemHydrant.
			const MemHydrant   *_memHyd;
			const RWBitControl *_bitCtl; // A default direct access object is provided.

		public:
			RegisterInfo(const char *name, REG_ADDR_TYPE func, 
						 const char *rsrcList, REG_MASK_TYPE cBits=~0);
			~RegisterInfo();

			static const RegisterInfo &nullReg();

			const Cosmos::BitMask &getRsrcs() const { return _rsrcs; }
			const std::string      &getName() const { return _name; }
			REG_ADDR_TYPE           getFunc() const { return _func; }
			REG_MASK_TYPE   controlableBits() const { return _controlableBits; }
			const RWBitControl  &bitControl() const { return *_bitCtl; } // bitContol is always valid.
			const MemHydrant    *memHydrant() const { return _memHyd; } // Null indicates normal register.

			unsigned int calcReadExpect(unsigned int data, unsigned int &mask) const;

		private: // Disallow copies of any kind.
			RegisterInfo(const RegisterInfo&);
			RegisterInfo &operator=(const RegisterInfo&);
		};

		//------------------------------------------------------------------
		// Table of defined registers, with hiearchical levels (nesting).
		class RegisterTable {
			const std::string _name;
			const bool _warnCollisions;

			struct regFuncCmp : 
				public std::binary_function<RegisterInfo*, RegisterInfo*, void> {
				public: bool operator() (const RegisterInfo*, const RegisterInfo*) const;
			};
			typedef std::set<const RegisterInfo*, regFuncCmp> RegFuncTable; // Sorted by func#.

			struct regNameCmp : 
				public std::binary_function<RegisterInfo*, RegisterInfo*, void> {
				public: bool operator() (const RegisterInfo*, const RegisterInfo*) const;
			};
			typedef std::set<const RegisterInfo*, regNameCmp> RegNameTable; // Sorted by name.

			struct tblNameCmp : 
				public std::binary_function<RegisterTable*, RegisterTable*, void> {
				public: bool operator() (const RegisterTable*, const RegisterTable*) const;
			};
			typedef std::set<RegisterTable*, tblNameCmp> NestedLevels; // Sorted by name.

			RegisterTable *_root;  // Root parent, null if we are root.
			RegFuncTable _funcTbl; // Sorted by func#.
			RegNameTable _nameTbl; // Sorted by name.
			NestedLevels _nest;	   // Sorted by name.
			std::vector<const RegisterTable*> _mergeList; // back is primary.
		public:
			RegisterTable(const char *name, RegisterTable *root=0);
			RegisterTable(const char *name, void (*installRegTable)(RegisterTable *), bool collisionsAreWarnings = false);
			~RegisterTable();

			static const RegisterTable &nullTable();
			bool empty() const;

			//------------------------------------
			// Construction routines:
			RegisterTable &addLevel(const char *name); // Returns existing name if already exists.

			// Add exceptions if register name / func# already assigned.
			//  Func# is checked across all nested levels.
			//  MemHydrant defines the address pointer for a Hydrant dataport register.
			//  RegFieldWE defines Write-Enable bits and controlled fields.
			void add(RegisterInfo*, MemHydrant*, RWBitControl *b=0);
			void add(RegisterInfo*, RWBitControl *b=0);

			// Validate the tree.  At the leaf level, does nothing since add validates.
			// At rootNode, verifies all branched elements are unique (name & function).
			//  Required as a tree represents an individual PCI memMapped space.
			//void validate();

			//------------------------------------
			// Merge interface to merge const register tables.
			//  Merge can only add(merge) other const branches.
			//  Merge tree has no ownership of the contained items memory so cannot delete.
			//  Adding registers / levels to a merge tree is an exception.
			RegisterTable(const RegisterTable &primary, const RegisterTable &sec); // Merge interface.
			bool merge(const RegisterTable &alt); // Merge an alternate level.

			//------------------------------------
			// Runtime access routines:
			const std::string &getName() const { return _name; }

			// Finds return null if not found.
			const RegisterInfo  *findReg(const char   *name, std::string *path=0) const;
			const RegisterInfo  *findReg(REG_ADDR_TYPE func, std::string *path=0) const;
			const RegisterTable *findLevel(const char *name) const; 

			// Gets exception if not found.
			const RegisterInfo  &getReg(REG_ADDR_TYPE) const;
			const RegisterInfo  &getReg(const char *) const;
			const RegisterInfo &operator[](REG_ADDR_TYPE f) const { return getReg(f); }
			const RegisterInfo &operator[](const char  *n)  const { return getReg(n); }

			// Return a list of registers / levels for given node.
			// If goDeep is true, accumulates across levels.
			typedef std::set<REG_ADDR_TYPE> FuncSet;
			typedef std::set<std::string>   NameSet;
			void listRegFuncs(FuncSet&, bool goDeep=false) const;
			void listRegNames(NameSet&, bool goDeep=false) const;
			
			void displayTable(std::ostream&, bool detail=true, std::string offs="") const;

		private:
			void _accumRegs(NameSet&, std::string path, bool goDeep) const;
			void _accumLevs(NameSet&, std::string path) const;
			const RegisterInfo *_findByFunc(const RegisterInfo&, std::string *path=0) const;
			const RegisterInfo *_findByName(const char*, std::string*) const;
			const RegisterTable *_findLevel(RegisterTable&) const; 
			void _listRegFuncs(FuncSet&, bool goDeep=false) const;
			void _listRegNames(NameSet&, bool goDeep=false) const;
			void _listLevels(NameSet&) const;
			void _displayTable(std::ostream&, bool, std::string, FuncSet&) const;

			// Disallow copies of any kind.
			RegisterTable(const RegisterTable&); 
			RegisterTable &operator=(const RegisterTable&);
		};
		//------------------------------------------------------------------
	}
}

#endif //_XDB_REGISTER_TYPEINFO_H_
