//================================================================
// PatternBlock - this is the base class for 
// ui - object interface class. 
//================================================================

#include "TestProgBlock.h"
#include "string.h"
#include <char_list_xt.hxx>
#include "cajun_json.h"

TestProgBlock::TestProgBlock ( const std::string &name ) 
  : UnisonBlockBase (name)
{
}

TestProgBlock::~TestProgBlock () 
{
  m_servants.clear();
} 


int TestProgBlock::SetServantS ( std::string name, const std::string &str )
{
  BlockServant *bs = GetServantName ( name );  //lookup adapter by name, and throw str at it.
  if ( bs == NULL )
    {  
      TestProgServantFactory *fac = new TestProgServantFactory();
      if ( fac )    // we need to manufacture a servant here...
	{
	  bs = fac->CreateServant(name);
	  AddServant ( bs ); // give the name to the pattern servant factory
   // SPR 161384 Klocwork memory leak
   delete fac;
	}
    } 
  if ( bs ) 
    {
      bs->SetAdapterString (str);
      return 0;
    }
  return 1;
}


int TestProgBlock::GetServantS ( std::string name, std::string &str )
{
  BlockServant *bs = GetServantName ( name );  //lookup adapter by name, and get a str from it.
  if ( bs == NULL )
    {
      TestProgServantFactory *fac = new TestProgServantFactory;
      if ( fac )                             // we need to manufacture a servant here...
	{
	  bs = fac->CreateServant(name);
	  AddServant ( bs ); // give the name to the pattern servant factory
   // SPR 161384 Klocwork memory leak
   delete fac;
	}
    } 
  if ( bs ) 
    {
      bs->GetAdapterString(str);
      return 0;
    }
  return 1;
  
}

// report contents
void TestProgBlock::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "TestProgBlock::DebugDump(%s) this=%p\n", str.c_str(), this );
  fprintf ( stderr, "name = `%s`\n", m_name.c_str() );
  int nn=0;
  for ( nn=0; nn<m_servants.size(); nn++ )
    {
      fprintf ( stderr, "  Servant[%d]=", nn );
      m_servants[nn]->DebugDump("patblk");
    }
  fprintf ( stderr, "\n" );
}


// servant factory class
TestProgServantFactory::TestProgServantFactory() 
{
}

TestProgServantFactory::~TestProgServantFactory()
{
}

BlockServant* TestProgServantFactory::CreateServant ( const std::string &name )
{
  if ( strcasecmp ( name.c_str(), "GenericAccess.testprog.objectfinder.list") == 0 )
    {
      return new ObjectFinderServant (NULL,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.testprog.pinfinderAb.item") == 0 )
    {
      return new PinAbFinderServant (NULL,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.testprog.pinfinderPin.list") == 0 ) 
    {
      return new PinPinFinderServant (NULL,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.testprog.pinfinderGroup.list") == 0 ) 
    {
      return new PinGroupFinderServant (NULL,name); 
    }

  printf ( "TestProgServantFactory::CreateServant(%s) falls thru no Servant created\n", name.c_str() );
  return NULL;
}







 
PinAbFinderServant::PinAbFinderServant ( UnisonBlockBase *obj, const std::string &name )
  : BlockItemServant(obj, name)
{
}

PinAbFinderServant::~PinAbFinderServant () 
{
}

int PinAbFinderServant::SetAdapterString ( const std::string &str )
{
  return 0;
}

int PinAbFinderServant::GetAdapterString(std::string &str)
{
  str = GetName() + " PinAbFinderServant replies";
  return 0;
}

// report contents
void PinAbFinderServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "PinAbFinderServant::DebugDump(%s) this=%p\n", str.c_str(),   this );
  std::string rep;
  GetAdapterString (rep);
  fprintf ( stderr, "\tPinAbFinderServant `%s` value = %s\n",  m_name.c_str(), rep.c_str() );
}




ObjectFinderServant::ObjectFinderServant ( UnisonBlockBase *obj, const std::string &name )
  : BlockListServant(obj, name), m_object()
{
}

ObjectFinderServant::~ObjectFinderServant () 
{
}


// send down the requested type 
int ObjectFinderServant::SetAdapterString ( const std::string &str )
{
  m_object = str;
  return 0;
}


#include <TestProg_TRIL.hxx> // 152994 

// retrieve the list of objects
int ObjectFinderServant::GetAdapterString(std::string &str)
{
  if ( m_object.empty() ) str = ""; // nothing there
  else if ( m_object.compare("WFTRefHack") == 0 ) // 152994 hardcode a specific PWT non-evtype 
  {                                               // as if it were an evtype, to keep
    str = ""; // remove the "NONE" as object type name, this hack has no object type. 154249  
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!tryShmLock)  // a semi-seemless programming API
    {                                           // and a barnicle.
      str = "Semaphore is not available. Please hang up and try again.";
      return 1;
    }

    std::vector <std::string> rawwfts;
    int wftrefid = 0;
    int num_wftrefs = EV_CURTP->Stage2()->GetWFTNameLookup().IndexAllocated();
    for ( wftrefid = 0; wftrefid < num_wftrefs; wftrefid++)
      rawwfts.push_back( EV_NS(EV_CURTP->Stage2()->GetWFTNameLookup().GetName(wftrefid)) );  // get the names

    std::sort( rawwfts.begin(), rawwfts.end()); // sort them

    for ( wftrefid = 0; wftrefid < num_wftrefs; wftrefid++)  // build the returned string
    {
      str.append( rawwfts[wftrefid] );
      if ( wftrefid < num_wftrefs-1 ) 
        str.append( "," );
    }
  }
  else  // handle evtypes
  {
    ev_type objtype = ev_GetType( m_object.c_str() );  // turn type name into evType ...
    if (objtype > EV_BEGIN_TYPES && objtype < EV_END_TYPES )
    {
      str = "";
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (!tryShmLock)
      {
        str = "Semaphore is not available. Please hang up and try again.";
        return 1;
      }
      int num = TR_GetNumOfNames ( objtype );
      char_list_xt *Items = new char_list_xt ( num, 128 ); 
      TR_GetNameList ( Items->get_list(), num, 128, objtype );
      int nn = 0, len = Items->list_length();
      for( nn=0; nn<len; nn++)  // copy into sVal 
      {
        str.append( Items->get_entry(nn) );
        if (nn<len-1) 
          str.append( "," );
      }
      delete Items;
      Items = NULL;
    }
  }
  return 0;
}

// report contents
void ObjectFinderServant::DebugDump( const std::string &str ) // report
{
  fprintf ( stderr, "ObjectFinderServant ::DebugDump(%s) this=%p\n", str.c_str(),   this );
  std::string rep;
  GetAdapterString (rep);
  fprintf ( stderr, "\tObjectFinderServant `%s` value = %s\n",  m_name.c_str(), rep.c_str() );
}



PinPinFinderServant ::PinPinFinderServant ( UnisonBlockBase *obj, const std::string &name )
  : BlockListServant(obj, name)
{
}

PinPinFinderServant ::~PinPinFinderServant () 
{
}

int PinPinFinderServant::SetAdapterString ( const std::string &str )
{
  return 0;
}

int PinPinFinderServant::GetAdapterString(std::string &str)
{
  str = GetName() + " PinPinFinderServant  replies";
  return 0;
}

// report contents
void PinPinFinderServant::DebugDump( const std::string &str ) // report
{
  fprintf ( stderr, "PinPinFinderServant::DebugDump(%s) this=%p\n", str.c_str(), this );
  std::string rep;
  GetAdapterString (rep);
  fprintf ( stderr, "\t PinPinFinderServant `%s` value = %s\n",  m_name.c_str(), rep.c_str() );
}



PinGroupFinderServant::PinGroupFinderServant ( UnisonBlockBase *obj, const std::string &name )
  : BlockListServant(obj, name)
{
}

PinGroupFinderServant::~PinGroupFinderServant () 
{
}

int PinGroupFinderServant::SetAdapterString ( const std::string &str )
{
  return 0;
}

int PinGroupFinderServant::GetAdapterString(std::string &str)
{
  str = GetName() + " PinGroupFinderServant replies";
  return 0;
}

// report contents
void PinGroupFinderServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "PinGroupFinderServant::DebugDump(%s) this=%p\n", str.c_str(),   this );
  std::string rep;
  GetAdapterString (rep);
  fprintf ( stderr, "\tPinGroupFinderServant `%s` value = %s\n",  m_name.c_str(), rep.c_str() );
}

