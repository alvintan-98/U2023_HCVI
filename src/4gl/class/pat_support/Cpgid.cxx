
#include <Cpgid.hxx>
#include <PatternGroup.hxx>

#if defined(STAND_ALONE)
#else
#endif  // !defined(STAND_ALONE)


#if !defined(STAND_ALONE)

/************************************************************************/
/*									*/	
/************************************************************************/
EV_Cpgid EV_Cpgid::
Find (const EVP_PatternGroup &obj)
{
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  return List.Find ((BaseSharedObject&)obj);
}

/************************************************************************/
/*									*/	
/************************************************************************/
void EV_Cpgid::
Allocate (const char* group_name, const ev_ShmDebugInfo &debugInfo, boolean DMSD_Group)
{
  if (group_name == NULL) return;

  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  EVP_PatternGroup *pg = NULL;
  int num_groups = List.LargestDefined() +1;
  header_id = EVP_NULL_PGROUP_ID;
  for (int index = 0; index < num_groups && header_id == EVP_NULL_PGROUP_ID; index++)
    {
      EVP_PatternGroup *pg_inner = (EVP_PatternGroup*)List.GetCell(index);
      if (pg_inner != NULL && strcmp (group_name, EV_NS( pg_inner->GetName() )) == 0)
	header_id = index;								// found existing pattern group
    }
  
  if (header_id == EVP_NULL_PGROUP_ID)
    {
      pg = new(debugInfo) EVP_PatternGroup(group_name);			// create new pattern group
      header_id = List.Allocate ((BaseSharedObject&)*pg);
      pg->SetCpgid(header_id);
      pg->Status_Reserved();
    }
}


/************************************************************************/
/*									*/	
/************************************************************************/
void EV_Cpgid::
Deallocate ()
{
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  List.Deallocate ((int) header_id);
}

/************************************************************************/
/*									*/	
/************************************************************************/
EV_Cpgid::
EV_Cpgid (const EVP_PatternGroup &obj)
{
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  header_id = List.Find ((BaseSharedObject&)obj);		/* Only pattern groups create themselves with static Allocate */
}


/************************************************************************/
/*									*/	
/************************************************************************/
int EV_Cpgid::
AddDependent (const PatternLVPtr &load_var)
{
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  EVP_PatternGroup *pg = (EVP_PatternGroup*)List.GetCell (header_id);
  return pg->AddDependent (load_var);
}

/************************************************************************/
/*									*/	
/************************************************************************/
EVP_PatternGroup *EV_Cpgid::
GetPatternGroup (const EV_Cpgid &id)
{
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  return (EVP_PatternGroup*)List.GetCell ((int) id);
}


#endif  // !defined(STAND_ALONE)




/************************************************************************/
/*									*/	
/************************************************************************/
EVP_PatternGroup *EV_Cpgid::
GetPatternGroup () const
{
#if  !defined(STAND_ALONE)
  EV_GenericIDArray &List = EV_CURTP->Stage2()->GetPatternGroupList ();
  return (EVP_PatternGroup*)List.GetCell (header_id);
#else
  return SAC_TestProg::GetPatternGroup(header_id);
#endif  // !defined(STAND_ALONE)

}

/************************************************************************/
/*									*/	
/************************************************************************/
const char* EV_Cpgid::
GetName ()  const
  
{ return GetPatternGroup()->GetName(); }








