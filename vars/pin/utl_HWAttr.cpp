/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "dev/PinSupport.h" // 1st include to assure can build standalone
#include "cosmlib/thread_support/ThreadTagger.h"
#include "testerbus/resource/ResourceManager.h"
#include <iomanip>

/* ****************************** Unison ***************************************
 * utl_HWAttr.cpp
 *
 * implementation for utl_HWAttr 
 *                and utl_HWAttrArr
 *
 * Provides the code (.cpp) implementation of the HWAttr, 
 *  removing the code from the header file.
 *
 */

using namespace UTL;
using namespace LTXC;

namespace {
	typedef std::vector<int> IntVector;
	const utl_HWAttr _nullHWAttr;

	Cosmos::Mutex _lclMutex(__FILE__);
	typedef std::map<utl_HWAttr, Core::Resource> AttToTbusRsrc;
	AttToTbusRsrc _tbusRsrcTbl;
	std::vector <const Core::ResourceId *> _hwTypeTbusRsrcId;
}

const utl_HWAttr &utl_HWAttr::NullHWAttr() { return _nullHWAttr; }
int         utl_HWAttr::MaxType()    { return (NUM_HWATTR_TYPES - 1); }

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
utl_HWAttr::utl_HWAttr(int hw_type)
{
	Clear();
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] |= ((int64_t)1 << (hw_type & 0x3F));
}

utl_HWAttr::utl_HWAttr(const std::vector<int> &hw_types) 
{
	Clear();
	for (IntVector::const_iterator it1(hw_types.begin()), etr(hw_types.end()); it1 != etr; ++it1)
		if ((*it1 >= 0) && (*it1 < NUM_HWATTR_TYPES))
			Arr[(*it1) >> 6] |= ((int64_t)1 << ((*it1) & 0x3F));
}

utl_HWAttr::utl_HWAttr(const utl_HWAttr &rhs)
{
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		Arr[ii] = rhs.Arr[ii];
}

utl_HWAttr::~utl_HWAttr()
{
}

//---------------------------------------------------
// Unary operators
utl_HWAttr utl_HWAttr::operator + (int hw_type) const
{
	utl_HWAttr temp(*this);
	temp += hw_type;
	return temp;
}

utl_HWAttr utl_HWAttr::operator + (const utl_HWAttr &rhs) const
{
	utl_HWAttr temp(*this);
	temp += rhs;
	return temp;
}

utl_HWAttr utl_HWAttr::operator | (int hw_type) const
{
	utl_HWAttr temp(*this);
	temp |= hw_type;
	return temp;
}

utl_HWAttr utl_HWAttr::operator | (const utl_HWAttr &rhs) const
{
	utl_HWAttr temp(*this);
	temp |= rhs;
	return temp;
}

utl_HWAttr utl_HWAttr::operator - (int hw_type) const
{
	utl_HWAttr temp(*this);
	temp -= hw_type;
	return temp;
}

utl_HWAttr utl_HWAttr::operator - (const utl_HWAttr &rhs) const
{
	utl_HWAttr temp(*this);
	temp -= rhs;
	return temp;
}

utl_HWAttr utl_HWAttr::operator * (int hw_type) const
{
	utl_HWAttr temp(*this);
	temp *= hw_type;
	return temp;
}

utl_HWAttr utl_HWAttr::operator * (const utl_HWAttr &rhs) const
{
	utl_HWAttr temp(*this);
	temp *= rhs;
	return temp;
}

utl_HWAttr utl_HWAttr::operator & (int hw_type) const
{
	utl_HWAttr temp(*this);
	temp &= hw_type;
	return temp;
}

utl_HWAttr utl_HWAttr::operator & (const utl_HWAttr &rhs) const
{
	utl_HWAttr temp(*this);
	temp &= rhs;
	return temp;
}

//---------------------------------------------------
// Comparison operators
bool utl_HWAttr::operator == (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return true;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] != rhs.Arr[ii])
			return false;

	return true;
}

bool utl_HWAttr::operator != (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return false;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] != rhs.Arr[ii])
			return true;
	return false;
}

bool utl_HWAttr::operator < (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return false;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] < rhs.Arr[ii])
			return true;
		else if (Arr[ii] > rhs.Arr[ii])
			return false; 
	// equal falls thru to next level.

	return false; // To get here we are equal which is not LT.
}

bool utl_HWAttr::operator <= (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return true;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] < rhs.Arr[ii])
			return true;
		else if (Arr[ii] > rhs.Arr[ii])
			return false; 
	// equal falls thru to next level.

	return true; // To get here we are equal.
}

bool utl_HWAttr::operator > (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return false;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] > rhs.Arr[ii])
			return true;
		else if (Arr[ii] < rhs.Arr[ii])
			return false; 
	// equal falls thru to next level.

	return false; // To get here we are equal which is not GT.
}

bool utl_HWAttr::operator >= (const utl_HWAttr &rhs) const
{
	if (this == &rhs) return true;

	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] > rhs.Arr[ii])
			return true;
		else if (Arr[ii] < rhs.Arr[ii])
			return false; 
	// equal falls thru to next level.

	return true; // To get here we are equal.
}

//--------------------------------------------------------
// hw_type versions are all a make-from temp copy compare.
bool utl_HWAttr::operator == (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp == *this;
}

bool utl_HWAttr::operator != (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp != *this;
}

bool utl_HWAttr::operator < (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp < *this;
}

bool utl_HWAttr::operator <= (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp <= *this;
}

bool utl_HWAttr::operator > (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp > *this;
}

bool utl_HWAttr::operator >= (int hw_type) const
{
	utl_HWAttr temp(hw_type);
	return temp >= *this;
}

//---------------------------------------------------
// Assignment operators
utl_HWAttr &utl_HWAttr::operator = (int hw_type) 
{
	Clear();
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] |= ((int64_t)1 << (hw_type & 0x3F));
	return *this;
}

utl_HWAttr &utl_HWAttr::operator = (const utl_HWAttr &rhs)
{
	if (this != &rhs) 
		for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
			Arr[ii] = rhs.Arr[ii];
	return *this;
}

utl_HWAttr &utl_HWAttr::operator |= (int hw_type)
{
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] |= ((int64_t)1 << (hw_type & 0x3F));
	return *this;
}

utl_HWAttr &utl_HWAttr::operator |= (const utl_HWAttr &rhs)
{
	if (this != &rhs) 
		for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
			Arr[ii] |= rhs.Arr[ii];
	return *this;
}

utl_HWAttr &utl_HWAttr::operator += (int hw_type)
{
	*this |= hw_type;
	return *this;
}

utl_HWAttr &utl_HWAttr::operator += (const utl_HWAttr &rhs)
{
	if (this != &rhs) 
		*this |= rhs;
	return *this;
}

utl_HWAttr &utl_HWAttr::operator -= (int hw_type)
{
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] &= ~((int64_t)1 << (hw_type & 0x3F));
	return *this;
}

utl_HWAttr &utl_HWAttr::operator -= (const utl_HWAttr &rhs)
{
	if (this == &rhs) Clear();
	else
		for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
			Arr[ii] &= ~(rhs.Arr[ii]);

	return *this;
}

utl_HWAttr &utl_HWAttr::operator &= (int hw_type)
{
	if (Contains(hw_type))
		*this = hw_type;
	else
		Clear();

	return *this;
}

utl_HWAttr &utl_HWAttr::operator &= (const utl_HWAttr &rhs)
{
	if (this != &rhs) 
		for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
			Arr[ii] &= rhs.Arr[ii];

	return *this;
}

utl_HWAttr &utl_HWAttr::operator *= (int hw_type)
{
	*this &= hw_type;
	return *this;
}

utl_HWAttr &utl_HWAttr::operator *= (const utl_HWAttr &rhs)
{
	if (this != &rhs) 
		*this &= rhs;

	return *this;
}

//---------------------------------------------------
// Services
bool utl_HWAttr::empty() const
{
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] != 0) return false;
	return true;
}

// bool utl_HWAttr::Contains(int hw_type) const **  Implemented in header file

bool utl_HWAttr::Contains(const utl_HWAttr &rhs) const
{
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] & rhs.Arr[ii])
			return true;

	return false;
}

void utl_HWAttr::Add(int hw_type)
{
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] |= ((int64_t)1 << (hw_type & 0x3F));
}

void utl_HWAttr::Remove(int hw_type)
{
	if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
		Arr[hw_type >> 6] &= ~((int64_t)1 << (hw_type & 0x3F));
}

void utl_HWAttr::DisableInvalidPins()
{
	Remove(utl_PinSRec::MaxHWType);
}

void utl_HWAttr::EnableInvalidPins()
{
	Add(utl_PinSRec::MaxHWType);
}
bool utl_HWAttr::ContainsInvalidPins() const
{
	return Contains(utl_PinSRec::MaxHWType);
}
bool utl_HWAttr::IsInvalidPinSelected(int hw_type) const
{
	if (hw_type != utl_PinSRec::MaxHWType) return false;
	return Contains(utl_PinSRec::MaxHWType);
}

int utl_HWAttr::GetNumHWTypes() const
{
	int ret = 0;
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		if (Arr[ii] != 0)
			ret += UTL_CountBits(Arr[ii]);
	return ret;
}

int utl_HWAttr::StuffHWTypes(std::vector<int> &hw_types) const
{
	hw_types.clear();
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii) {
		if (Arr[ii] != 0) {
			int base = ii * (sizeof(Arr[0]) * 8);
			for (int zz = 0; zz < (sizeof(Arr[0]) * 8); ++zz) {
				if (Arr[ii] & ((int64_t)1 << zz))
					hw_types.push_back(base + zz);
			}
		}
	}
	return hw_types.size();
}

void utl_HWAttr::Clear()
{
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		Arr[ii] = 0;
}

void utl_HWAttr::SetAll()
{
	for (int ii = 0; ii < NUM_HWATTR_WORDS; ++ii)
		Arr[ii] = -1;
}

std::ostream &operator<<(std::ostream &ostr, const utl_HWAttr &rhs)
{
	Cosmos::BitMask pmsk;
	for(int ii(0), offs(0); ii < utl_HWAttr::NUM_HWATTR_WORDS; ++ii, offs+=64)
		pmsk.insert(offs, rhs.Arr[ii]);
	ostr<<std::dec<<pmsk;
	return ostr;
}

//----------------------------------------------------------------------------------------
void utl_HWAttr::initTesterBusLookupTable()
{
	Cosmos::Mutex::Lock lock(_lclMutex);

	Core::ResourceManager &tbusRMgr(Core::ResourceManager::Reference());
	const Core::ResourceId &nullId(tbusRMgr.getNullResourceGroup());
	_tbusRsrcTbl.clear();
	_hwTypeTbusRsrcId.reserve(NUM_HWATTR_TYPES);
	for(int i(0); i < NUM_HWATTR_TYPES; ++i)
		_hwTypeTbusRsrcId.push_back(&nullId); // Fill in all valid entries with an empty ResourceId.

	typedef std::map<int, Cosmos::BitMask> BuildTbl;
	BuildTbl buildTbl;
	UTL_RESOURCE_MANAGER &utlRMgr(*UTL_RESOURCE_MANAGER::instance());
	for(int di(0), ndesc(utlRMgr.GetDescriptorNum()); di < ndesc; ++di) {
		UTL_RESOURCE_DESCRIPTOR *desc(utlRMgr.GetDescriptorByIndex(di));
		if ((desc != NULL) && !desc->HasPinlessHardwareType()) 
			for(int ii(0), numr(desc->GetResourceNum()); ii < numr; ++ii) {
				int res(desc->GetResource(ii));
				if (res >= 0) {
					const char *rsrcName(utlRMgr.GetResourceName(res));
					int hwtype(utlRMgr.GetHardwareType(res));
					if ((rsrcName != 0) && (hwtype >= 0)) 
						buildTbl[hwtype] |= tbusRMgr.getResourceId(rsrcName).getMask();
				}
			}
	}
	for(BuildTbl::const_iterator itr(buildTbl.begin()), etr(buildTbl.end()); itr != etr; ++itr) {
		std::stringstream htName;
		htName<<"UTL_HwType"<<itr->first;
		const char *n(utlRMgr.GetHardwareTypeName(itr->first));
		if (n!=0) htName<<"_"<<n;

		// Create the testerBus ResourceGroup for this Unison HwType.
		const Core::ResourceId &grpId(tbusRMgr.createResourceGroup(htName.str().c_str(), itr->second));
		_hwTypeTbusRsrcId[itr->first] = &grpId;

		Cosmos::ThreadTagger tagger;
		if (tagger)
        {
			if (grpId.getMask().empty())
                tagger<<htName.str()<<" == "<<grpId<<std::endl;
			else
				tagger<<grpId<<std::endl;
        }
	}
}

const Core::Resource &utl_HWAttr::getTesterBusResource() const
{
	Cosmos::Mutex::Lock lock(_lclMutex);

	if (_hwTypeTbusRsrcId.empty()) // Crash protection.
	    initTesterBusLookupTable();

	AttToTbusRsrc::const_iterator itr(_tbusRsrcTbl.find(*this));
	if (itr != _tbusRsrcTbl.end())
		return itr->second;

	// need to build a new entry.
	Core::Resource &tblEntry(_tbusRsrcTbl[*this]); // Make a new entry which will be empty.
	for(int ii(0); ii < utl_HWAttr::NUM_HWATTR_WORDS; ++ii)
		for(int64_t msk(Arr[ii]), bit=(1), cnt=(0); cnt < 64; ++cnt, bit <<= 1)
			if (msk & bit)
				tblEntry |= *_hwTypeTbusRsrcId[ii*64+cnt];

	Cosmos::ThreadTagger tagger;
	if (tagger) {
		std::stringstream name;
		name<<"utl_HWAttr[0x"<<std::hex<<std::setfill('0');
		for(int ii(NUM_HWATTR_WORDS); --ii >= 0; name<<std::setw(16))
			name<<Arr[ii];
		name<<std::dec<<std::setfill(' ');
		tagger<<name.str()<<"]="<<tblEntry<<std::endl;
	}

	return tblEntry;
}

//----------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------
utl_HWAttrArray::utl_HWAttrArray(int size)
{
	Resize(size);
}

utl_HWAttrArray::utl_HWAttrArray(int size, const utl_HWAttr &init)
{
	Resize(size, init);
}

utl_HWAttrArray::utl_HWAttrArray(const utl_HWAttrArray &rhs) :
	Arr(rhs.Arr)
{
}

utl_HWAttrArray::~utl_HWAttrArray()
{
}

//-------------------------------------------------
// Special operators
utl_HWAttr &utl_HWAttrArray::operator [] (int index)
{
	return Arr.at(index);
}

const utl_HWAttr &utl_HWAttrArray::operator [] (int index) const
{
	return Arr.at(index);
}
                                                        // Comparison operators (standard STL std::vector)
bool utl_HWAttrArray::operator == (const utl_HWAttrArray &rhs) const
{
	return Arr == rhs.Arr;
}

bool utl_HWAttrArray::operator != (const utl_HWAttrArray &rhs) const
{
	return Arr != rhs.Arr;
}

bool utl_HWAttrArray::operator < (const utl_HWAttrArray &rhs) const
{
	return Arr < rhs.Arr;
}

bool utl_HWAttrArray::operator <= (const utl_HWAttrArray &rhs) const
{
	return Arr <= rhs.Arr;
}

bool utl_HWAttrArray::operator > (const utl_HWAttrArray &rhs) const
{
	return Arr > rhs.Arr;
}

bool utl_HWAttrArray::operator >= (const utl_HWAttrArray &rhs) const
{
	return Arr >= rhs.Arr;
}

//---------------------------------------------------------------------
// Assignment operators
utl_HWAttrArray &utl_HWAttrArray::operator = (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) = hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator = (const utl_HWAttrArray &rhs)
{
	Arr = rhs.Arr;
	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator += (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) += hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator += (const utl_HWAttrArray &rhs)
{
	if (Arr.size() == rhs.Arr.size()) {
		int cnt = 0;
		for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
			(*it1) += rhs.Arr[cnt++];
	}
	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator -= (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) -= hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator -= (const utl_HWAttrArray &rhs)
{
	if (Arr.size() == rhs.Arr.size()) {
		int cnt = 0;
		for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
			(*it1) -= rhs.Arr[cnt++];
	}
	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator *= (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) *= hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator *= (const utl_HWAttrArray &rhs)
{
	if (Arr.size() == rhs.Arr.size()) {
		int cnt = 0;
		for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
			(*it1) *= rhs.Arr[cnt++];
	}
	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator |= (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) |= hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator |= (const utl_HWAttrArray &rhs)
{
	if (Arr.size() == rhs.Arr.size()) {
		int cnt = 0;
		for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
			(*it1) |= rhs.Arr[cnt++];
	}
	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator &= (int hw_type)
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1) &= hw_type;

	return *this;
}

utl_HWAttrArray &utl_HWAttrArray::operator &= (const utl_HWAttrArray &rhs)
{
	if (Arr.size() == rhs.Arr.size()) {
		int cnt = 0;
		for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
			(*it1) &= rhs.Arr[cnt++];
	}
	return *this;
}

//---------------------------------------------------------------------
// Assignment operators
int utl_HWAttrArray::GetSize() const
{
	return Arr.size();
}

void utl_HWAttrArray::Clear()
{
	for (std::vector<utl_HWAttr>::iterator it1 = Arr.begin(); it1 != Arr.end(); ++it1)
		(*it1).Clear();
}

void utl_HWAttrArray::Resize(int size)
{
	if (size > 0)
		Arr.resize(size);
	else
		Arr.clear();
}

void utl_HWAttrArray::Resize(int size, const utl_HWAttr &init)
{
	if (size > 0)
		Arr.resize(size, init);
	else
		Arr.clear();
}

//---------------------------------------------------------------------
