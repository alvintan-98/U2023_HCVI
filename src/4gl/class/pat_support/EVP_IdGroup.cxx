//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_IdGroup.cxx
// Created: Nov 15, 2001
// Description: 
//
//   Contains the EVP_IdGroup class. This class is used by the MultiState/MuxMode
//   user model for patterns.  The EVP_IdGroup class contains a unique integer that
//   represents multiple integers. It is used by the EVP_GCellId and EVP_VectorId classes.




#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif


#endif // !defined (STAND_ALONE)


#define EVP_IdTypeBit 0x80000000
#define EVP_IdTypeDataMask 0x7FFFFFFF



#if !defined (STAND_ALONE)



//==============================================================================
// class EVP_DomainId - DomainId
//==============================================================================
// Default constructor
EVP_DomainId::
EVP_DomainId(): EVP_BaseID()
{
}

// Constructor base of the full ID (index and type encoded)
EVP_DomainId::
EVP_DomainId(int id_value): EVP_BaseID(id_value, EVP_ID_DOMAIN_ID)     
{
}

// Construct based of the index and type
EVP_DomainId::
EVP_DomainId(int index, EVP_ID_Type type) : EVP_BaseID(index, type)     
{
}


// Destructor
EVP_DomainId::
~EVP_DomainId()
    
{
}


// Constructor with the content
EVP_DomainId::
EVP_DomainId(int domain_name_id, int cpgid)
{
    EVP_IDLookupTable* domain_id_table = GetIdLookupTable();
    const EVP_BaseID& domainid = domain_id_table->Submit(domain_name_id, cpgid);
    ID = domainid.GetID();
}


// special Constructor with the content and lookup table used
// when domainid is being created during constrution of TestProg_Stage2
EVP_DomainId::
EVP_DomainId(int domain_name_id, int cpgid, EVP_IDLookupTable* domainid_lookup_table)
{
    const EVP_BaseID& domainid = domainid_lookup_table->Submit(domain_name_id, cpgid);
    ID = domainid.GetID();
}


// ---------------------------------------------------------------------------
// Returns the contents of the data that was stored in this DomainId (the domain_name_id,
// and the cpgid.
// ---------------------------------------------------------------------------
void EVP_DomainId::
GetData (int& domain_name_id, EV_Cpgid& cpgid) const
    
{
    EVP_IDLookupTable* domain_id_table = GetIdLookupTable();
    unsigned32 cpgidv, dnv;
    int status = domain_id_table->GetData(*this, dnv, cpgidv);
    cpgid = EV_Cpgid(cpgidv);
    domain_name_id = dnv;
}

// ---------------------------------------------------------------------------
// Returns the DomainName that this Id represents.
// ---------------------------------------------------------------------------
const char* EVP_DomainId::
GetDomainName() const
    
{
    int domain_name_id = -1;
    EV_Cpgid cpgid;
    GetData(domain_name_id, cpgid);
    const char* domain_name = EV_CURTP->Stage2()->GetDomainName(domain_name_id);
    return domain_name;
}


void EVP_DomainId::
DebugDump(FILE *fp, int indent) const
    
{
    EVP_ID_Type type = GetType();
    
    if (type != EVP_ID_DOMAIN_ID)
	fprintf(fp, "%sDomainId %d is Invalid \n", EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index);
    else {
	int domain_name_id = -1;
	EV_Cpgid cpgid;
	GetData(domain_name_id, cpgid);
	const char* domain_name = GetDomainName();
	const char* pattern_group_name = cpgid.GetName();
	fprintf(fp, "%sDomainID %d = ( %s, %s [%d, %d]) \n", EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index,
		domain_name, pattern_group_name, domain_name_id, (int)cpgid);

    }
}

//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. 
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_DomainId::
GetIdLookupTable()
    
{
    return &EV_CURTP->Stage2()->GetDomainIdTable();
}




#endif // !defined (STAND_ALONE)

















// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


