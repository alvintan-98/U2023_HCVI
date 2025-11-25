//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: GlobalTriggerRefId.cxx
// Created: May 12, 2006
// Description:
//

#include <TriggerRefId.hxx>
#include <PatternGroup.hxx>

#if !defined(STAND_ALONE)

//=====================================================================
// GlobalTriggerRefId: This class contains an integer which represents
// the TriggerRefId and Cpgid combination. The object creates a unique
// integer value (starting at GlobalTriggerRedStartValue) based on the
// two integer values passed to it. This class is used by the Pattern
// system to support the Mixed Signal Trigger use model.
//=====================================================================



//--------------------------------------------------------------
// Constructor : create a GlobalTriggerRefId from the TriggerRef
// Name and the EVP_Cpgid.
//--------------------------------------------------------------
GlobalTriggerRefId::
GlobalTriggerRefId (const char* trigger_ref_name, int domain_id):
    TrigRefId(TrigerRefId_INVALID)
  
{
    TriggerRefId trigrefid = TriggerRefId(trigger_ref_name);
    TrigRefId = (int)trigrefid;
    if (domain_id >= 0 ) {

	EVP_DomainId newDomainId(domain_id, EVP_ID_DOMAIN_ID);
	int newDomainNameId = -1;
	EV_Cpgid newCpgid;
	newDomainId.GetData(newDomainNameId, newCpgid);

	int orig_domainNameid = EV_CURTP->Stage2()->GetSyncRefDomainId(trigrefid);
	if (orig_domainNameid >=0)  {
	    
	    
	    if (orig_domainNameid >=0 && newDomainNameId != orig_domainNameid) {
		// error this SyncRef already exists for a different domainid.
		TrigRefId = TrigerRefId_INVALID;
		return;
	    }
	}
	else {
	    // tell the system the domainid for this syncrefid.
	    EV_CURTP->Stage2()->SetSyncRefDomainId(trigrefid, newDomainNameId);
	}
    }
}

//--------------------------------------------------------------
//--------------------------------------------------------------
GlobalTriggerRefId::
GlobalTriggerRefId (int trigger_refid, int domain_id):
    TrigRefId(trigger_refid)

{

    if (domain_id >= 0) {

	EVP_DomainId newDomainId(domain_id, EVP_ID_DOMAIN_ID);
	int newDomainNameId = -1;
	EV_Cpgid newCpgid;
	newDomainId.GetData(newDomainNameId, newCpgid);

	int orig_domainNameid = EV_CURTP->Stage2()->GetSyncRefDomainId(trigger_refid);
	if (orig_domainNameid >=0)  {

	    if (orig_domainNameid >=0 && newDomainNameId != orig_domainNameid) {
		// error this SyncRef already exists for a different domainid.
		TrigRefId  = TrigerRefId_INVALID;
		return;
	    }
	}
	else {
	    // tell the system the domainid for this syncrefid.
	    EV_CURTP->Stage2()->SetSyncRefDomainId(trigger_refid, newDomainNameId);
	}
    }
}


//--------------------------------------------------------------
// Returns the TriggerRefId represented in this object.
//--------------------------------------------------------------
TriggerRefId GlobalTriggerRefId::
GetTriggerRefId() const
  
{
  TriggerRefId trigrefid = TriggerRefId(TrigRefId);
  return trigrefid;
}

//--------------------------------------------------------------
// Returns the EV_CPGid represented in this object.
//--------------------------------------------------------------
int GlobalTriggerRefId::
GetDomainId(int cpgid) const
 
{

	    

  int DomainNameId = EV_CURTP->Stage2()->GetSyncRefDomainId(TrigRefId);
  if (DomainNameId ==0)
      // only one default segment
      cpgid =0;
  EVP_DomainId domainId(DomainNameId, cpgid);
  int DomainId = domainId.GetIdIndex();

  return DomainId;
}



  //--------------------------------------------------------------
  // Returns the TriggerRef name that is represented by this 
  // GlobalTriggerRefId.
  //--------------------------------------------------------------
const char* GlobalTriggerRefId::
GetTriggerRefName() const
  
{
    TriggerRefId trigid  = GetTriggerRefId();
    return (trigid.Valid()) ? GetTriggerRefId().GetName() : NULL;
}


#endif // !defined(STAND_ALONE)


//=====================================================================
// TriggerRefId - This class is used to convert between a TriggerRef
// Name and an integer value which represents that name. From the 
// TriggerRefId object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// Mixed Signal trigger use model.
//=====================================================================


//--------------------------------------------------------------
// Constructor - creates TriggerRefId from a TriggerRefName.
//--------------------------------------------------------------
TriggerRefId::
TriggerRefId(const char* name): id (TrigerRefId_INVALID)

{
#if !defined(STAND_ALONE)
  EVD_StateDataId state_id = EV_CURTP->Stage2()->GetTriggerRefNameLookup().Find(name);
  if (state_id.Valid() == FALSE)
    state_id = EV_CURTP->Stage2()->GetTriggerRefNameLookup().Insert(name);
  id = (int)state_id;

#else
  EVD_StateDataId state_id = SAC_TestProg::GetTriggerRefLookup()->Find(name);
  if (state_id.Valid() == FALSE)
    state_id = SAC_TestProg::GetTriggerRefLookup()->Insert(name);
  id = (int)state_id;
#endif
}


//--------------------------------------------------------------
// Returns the name that corresponds to the TriggerRefId.
//--------------------------------------------------------------
const char* TriggerRefId::GetName() const 

{  
#if !defined(STAND_ALONE)
return EV_CURTP->Stage2()->GetTriggerRefNameLookup().GetName(id);
#else
return SAC_TestProg::GetTriggerRefLookup()->GetName(id);
#endif // !defined(STAND_ALONE)
}



//====================================================================
// PinReferenceId - This class is used to convert between a PinReference
// Name and an integer value which represents that name. From the 
// PinReferenceId object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// Mixed Signal trigger use model.
//=====================================================================

//--------------------------------------------------------------
// Constructor - creates PinReferenceId from a PinReferenceName.
//--------------------------------------------------------------
PinReferenceId::
PinReferenceId(const char* pin_ref_name)
{
#if !defined(STAND_ALONE)
  EVD_StateDataId state_id = EV_CURTP->Stage2()->GetPinReferenceNameLookup().Find(pin_ref_name);
  if (state_id.Valid() == FALSE)
    state_id = EV_CURTP->Stage2()->GetPinReferenceNameLookup().Insert(pin_ref_name);
  id = (int)state_id;

#else
  EVD_StateDataId state_id = SAC_TestProg::GetPinReferenceLookup()->Find(pin_ref_name);
  if (state_id.Valid() == FALSE)
    state_id = SAC_TestProg::GetPinReferenceLookup()->Insert(pin_ref_name);
  id = (int)state_id;
#endif
}



//--------------------------------------------------------------
// Returns the name that corresponds to the PinReferenceId.
//--------------------------------------------------------------
const char* PinReferenceId::
GetName() const
{
#if !defined(STAND_ALONE)
return EV_CURTP->Stage2()->GetPinReferenceNameLookup().GetName(id);
#else
return SAC_TestProg::GetPinReferenceLookup()->GetName(id);
#endif // !defined(STAND_ALONE)
}


//--------------------------------------------------------------
// Returns the PinReferenceId if it exists. If it does not an
// invalid id is returned.
//--------------------------------------------------------------
int PinReferenceId::
GetId(const char* pin_ref_name)
{
  int retid = PinReferenceId_INVALID;
#if !defined(STAND_ALONE)
  EVD_StateDataId state_id = EV_CURTP->Stage2()->GetPinReferenceNameLookup().Find(pin_ref_name);
#else
  EVD_StateDataId state_id = SAC_TestProg::GetPinReferenceLookup()->Find(pin_ref_name);
#endif // !defined(STAND_ALONE)

  if (state_id.Valid())
    retid = (int)state_id;

  return retid;
}


//=====================================================================
// EVP_DigitalId - This class is used to convert between a digital
// sub sytem name and an integer value which represents that name. From the 
// EVP_DigitalId  object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// pattern compile, translate and load for unison.
//=====================================================================

//--------------------------------------------------------------
// Constructor - creates EVP_DigitalId from the digital sub system
// name.
//--------------------------------------------------------------
EVP_DigitalId::
EVP_DigitalId(const char* digital_name)
{
    id = EVP_DigitalId_INVALID;
#if !defined(STAND_ALONE)
	EVD_StateDataId state_id = EV_CURTP->Stage2()->GetDigitalIdLookup().Find(digital_name);
    if (state_id.Valid())
	id = (int)state_id;
    
#else
    EVD_StateDataId state_id = SAC_TestProg::GetDigitalIdLookup()->Find(digital_name);
    if (state_id.Valid())
	id = (int)state_id;
#endif
}

//--------------------------------------------------------------
// Constructor - creates EVP_DigitalId from the digital sub system
// name.
//--------------------------------------------------------------
EVP_DigitalId::
EVP_DigitalId(const char* digital_name, bool installed)
{
#if !defined(STAND_ALONE)
   EVD_StateDataId state_id = EV_CURTP->Stage2()->GetDigitalIdLookup().Find(digital_name);
   if (state_id.Valid() == FALSE) {
    state_id = EV_CURTP->Stage2()->GetDigitalIdLookup().Insert(digital_name);
   }

   if (installed)
       EV_CURTP->Stage2()->SetDriverInstalled((int)state_id);
   else
       EV_CURTP->Stage2()->MarkDriverUninstalled((int)state_id);
  id = (int)state_id;

#else
  EVD_StateDataId state_id = SAC_TestProg::GetDigitalIdLookup()->Find(digital_name);
  if (state_id.Valid() == FALSE)
    state_id = SAC_TestProg::GetDigitalIdLookup()->Insert(digital_name);
  id = (int)state_id;
#endif
}


//--------------------------------------------------------------
// Returns the name that corresponds to the EVP_DigitalId.
//--------------------------------------------------------------
const char* EVP_DigitalId::
GetName() const
{
#if !defined(STAND_ALONE)
return EV_CURTP->Stage2()->GetDigitalIdLookup().GetName(id);
#else
return SAC_TestProg::GetDigitalIdLookup()->GetName(id);
#endif // !defined(STAND_ALONE)
}


//--------------------------------------------------------------
// Returns the EVP_DigitalId if it exists. If it does not an
// invalid id is returned.
//--------------------------------------------------------------
int EVP_DigitalId::
GetId(const char* digital_name)
{
  int retid = EVP_DigitalId_INVALID;
#if !defined(STAND_ALONE)
  EVD_StateDataId state_id = EV_CURTP->Stage2()->GetDigitalIdLookup().Find(digital_name);
#else
  EVD_StateDataId state_id = SAC_TestProg::GetDigitalIdLookup()->Find(digital_name);
#endif // !defined(STAND_ALONE)

  if (state_id.Valid())
    retid = (int)state_id;

  return retid;
}

//--------------------------------------------------------------
// Returns true if the digital type represented by this Id is 
// installed (driver is installed for translation/etc.).
//--------------------------------------------------------------
bool EVP_DigitalId::
IsInstalled()
{
#if !defined(STAND_ALONE)
    return EV_CURTP->Stage2()->IsDriverInstalled(id);
#else
    return true;
#endif // !defined(STAND_ALONE)
}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:




