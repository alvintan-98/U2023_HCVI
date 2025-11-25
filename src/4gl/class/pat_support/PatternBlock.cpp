//================================================================
// PatternBlock - this is the base class for 
// ui - object interface class. 
//================================================================
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
#include "PatternBlock.h"
#include "PatSetup.hxx"
#include "cosmlib/exception/Exceptions.h"
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Note: Debug bits for various classes.
// $ shmem +C?? bits EV_SID_SPARE1 0x????????
//       bit #         Interface Class    CAP identifier name          Dialog name
//       ------        -----------------  --------------------------- ---------------------
// Where BIT_0  is for DefaliasServant    (pattern.defaliasmap.item)  AliasMap editor
//       BIT_1  is for AliasTableServant  (pattern.aliasmap.table)    AliasMap editor
//       BIT_2  is for DSPTableServant    (pattern.dspref.table)      DSP Reference editor
//       BIT_3  is for SyncTableServant   (pattern.syncref.table)     Sync Reference editor
//       BIT_4  is for DefwftServant      (pattern.defwft.item)       Defaults editor (Non-Scan)
//       BIT_5  is for DefsTableServant   (pattern.defaults.table)    Defaults editor (Non-Scan)
//       BIT_6  is for DefbkgServant      (pattern.defbkg.item)       Scan Setup editor
//       BIT_7  is for ScanPTableServant  (pattern.scanpins.table)    Scan Setup editor
//       BIT_8  is for ScanBTableServant  (pattern.scanbkg.table)     Scan Setup editor
//       BIT_9  is for PinlistServant     (pattern.pinlist.item)      Pins editor
//       BIT_10 is for UsageTableServant  (pattern.pinusage.table)    Pins editor
//       BIT_11 is for SubsetTableServant (pattern.pinsubset.table)   Pins editor
//       BIT_12 is for BusTableServant    (pattern.pinbus.table)      Pins editor
//       BIT_13 is for RatioTableServant  (pattern.pinratio.table)    Pins editor
//       BIT_14 is for ReportTableServant (pattern.pinreport.table)   Pins editor
//       BIT_15 is for EditorTableServant (pattern.patedit.table)     Pattern editor
//       BIT_16 is for debug of UpdateDigitalTypesCache()
//       BIT_17 is for debug of UpdateSubsetPinsCache()
//       BIT_18 is for debug of UpdateBusCache()
//       BIT_19
//       BIT_20 is for debug of GetVectorInformation()
//       BIT_21 is for MTDSetupServant    (pattern.mtd.table)         Multi Time Domain Setup
//       BIT_22 is for PatternItemServant                             Base class of DefaliasServant, DefbkgServant, DefwftServant, PinlistServant, PatternItemServant
//       BIT_23 is for PatternTableServant                            Base class of AliasTableServant, DSPTableServant, BusTableServant, RatioTableServant, ReportTableServant, SubsetTableServant, UsageTableServant, ScanPTableServant, SyncTableServant, MTDSetupServant
//       BIT_24 is for PatternEditorServant                           Base class of DefsTableServant, ScanBTableServant, EditorTableServant
//       BIT_25
//       BIT_26
//       BIT_27 is for debug of PatternBlock object
//       BIT_28
//       BIT_29
//       BIT_30
//       BIT_31

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Typedefs of commonly used types
typedef std::vector<int>::const_iterator IntVecConstIter;
typedef std::vector<std::string>::const_iterator StdStringVecConstIter;

namespace {

    bool ConvertPinListToPins(const char* pin_list, IntVec& pins)
    {
        bool status = false;
        pins.clear();
        if (pin_list != NULL) {
            static Expr* ee = NULL;
            if (ee == NULL) {
                ee = new(BASE_SHARED_SHMINFO) Expr();
                ee -> FixType (EXPR_PIN);
            }
            if (ee->Change(pin_list)) {
                status = true;
                EV_Pgid pgid = ee->GetPgid();
                int num_pins = pgid.NumPins();
                pins.resize(num_pins);
                for (int pin_index = 0; pin_index < num_pins; ++pin_index) {
                    pins[pin_index] = (int)(pgid.GetPin(pin_index));
                }
            }
        }
        return (status);
    }

    bool ValidateAliasMapEntry (const char* aliasMapName)
    {
        bool valid = true;
        if ((aliasMapName != NULL) && (aliasMapName[0] != '\0')) {
            SharedMemory::lock shmLock;
            BaseSymbol* aliasMapPtr = TR_FindSymbol(aliasMapName, EV_ALIAS_MAP);
            if (aliasMapPtr == NULL) {
                valid = false;
                std::ostringstream ostrm;
                ostrm << "Unable to find AliasMap object named: " << aliasMapName << ". Expect valid AliasMap name.";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            }
        }
        return (valid);
    }

    bool ValidatePins (const char* pins)
    {
        bool valid = true;
        if ((pins != NULL) && (pins[0] != '\0')) {
            IntVec pinsArray;
            valid = ConvertPinListToPins(pins, pinsArray);
        }
        return (valid);
    }

    bool ValidateDspRefTypeName (const char* dspRefTypeName)
    {
        bool valid = true;
        if ((dspRefTypeName != NULL) && (dspRefTypeName[0] != '\0')) {
            valid = false;
            std::string validDspTypes;
            int num_dsp_type_choices = PatternLV::GetNumPinReferenceTypeNames();
            for (int nn = 0; nn < num_dsp_type_choices; ++nn) {
                if (nn > 0) {
                    validDspTypes += ", ";
                }
                validDspTypes += PatternLV::GetPinReferenceTypeNameByIndex(nn);
                if ((valid == false) && (strcmp(dspRefTypeName, PatternLV::GetPinReferenceTypeNameByIndex(nn)) == 0)) {
                    valid = true;
                }
            }
            if (valid == false) {
                std::ostringstream ostrm;
                ostrm << "Unable to find DSP Reference type: " << dspRefTypeName << ". Valid DSP Reference types are: " << validDspTypes << ".";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            }
        }
        return (valid);
    }

    bool ValidateRadixTypeName (const char* radixTypeName)
    {
        bool valid = true;
        if ((radixTypeName != NULL) && (radixTypeName[0] != '\0')) {
            valid = false;
            std::string validRadixTypes;
            int num_radix_choices = PatternLV::GetNumRadixNames();
            for (int nn = 0; nn < num_radix_choices; ++nn) {
                if (nn > 0) {
                    validRadixTypes += ", ";
                }
                validRadixTypes += PatternLV::GetRadixNameByIndex(nn);
                if ((valid == false) && (strcmp(radixTypeName, PatternLV::GetRadixNameByIndex(nn)) == 0)) {
                    valid = true;
                }
            }
            if (valid == false) {
                std::ostringstream ostrm;
                ostrm << "Unable to find Radix type: " << radixTypeName << ". Valid Radix types are: " << validRadixTypes << ".";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            }
        }
        return (valid);
    }

    bool ValidateRatio (const char* ratio)
    {
        bool valid = true;
        if ((ratio != NULL) && (ratio[0] != '\0')) {
            if (atoi(ratio) > 0) {
                valid = true;
            }
            else {
                valid = false;
                std::ostringstream ostrm;
                ostrm << "Invalid ratio value: " << ratio << ". Valid Ratio values are >= 1.";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            }
        }
        return (valid);
    }

    bool ValidateChainLength (const char* chainLength)
    {
        bool valid = true;
        if ((chainLength != NULL) && (chainLength[0] != '\0')) {
            if (atoi(chainLength) > 0) {
                valid = true;
            }
            else {
                valid = false;
                std::ostringstream ostrm;
                ostrm << "Invalid Scan length value: " << chainLength << ". Valid Scan length values are >= 1.";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            }
        }
        return (valid);
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// more concise accessors, returns true if successful, fail is false
// we have to convert in a try block because it throws on a type mismatch
// sheesh.
int JSONInt ( const json::Object &myobj, const std::string &name, int *num )
{
  json::Object::const_iterator itj = myobj.Find( name );  
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj; 
      try 
	{
 	  const json::Number &wasnum = foo.element;
	  *num = (int)wasnum;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}

int JSONString ( const json::Object &myobj, const std::string &name, std::string &str )
{
  json::Object::const_iterator itj = myobj.Find( name );  
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj; 
      try 
	{
 	  const json::String &wass = foo.element;
	  str = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}

int JSONObject ( const json::Object &myobj, const std::string &name, json::Object &obj ) 
{
  json::Object::const_iterator itj = myobj.Find( name );  
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj; 
      try 
	{
 	  const json::Object &wass = foo.element;
	  obj = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}

int JSONArray ( const json::Object &myobj, const std::string &name, json::Array &arry ) 
{
  json::Object::const_iterator itj = myobj.Find( name );  
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj; 
      try 
	{
 	  const json::Array &wass = foo.element;
	  arry = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false; 
}


bool isJSON ( const std::string &str )
{
  if (str.empty()) return false;
  if (str[0] == '{' ) return true;
  return false;
}
 
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PatternBlock::PatternBlock ( const std::string &name ) 
  : UnisonBlockBase (name),
    m_pattern(NULL)
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::PatternBlock(%s)", name.c_str() );
}

PatternBlock::~PatternBlock () 
{
  TR_DEBUG0(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::~PatternBlock()");
  m_pattern = NULL;
  ClearServants();
} 

EVO_TIPattern *PatternBlock::GetPattern() 
{ 
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetPattern() = %X", m_pattern );
  return m_pattern; 
}

int PatternBlock::NewObject(const std::string &name )
{
  SharedMemory::lock shmLock; 
  m_pattern = new(BASE_SHMINFO) EVO_TIPattern ( name.c_str() );
  TR_DEBUG2(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::NewObject(%s) = %X", name.c_str(), m_pattern );
  return 0;
}

int PatternBlock::LoadObject( const std::string &name )
{
  SharedMemory::lock shmLock; 
  m_pattern = (EVO_TIPattern*)TR_FindSymbol( name.c_str(), EV_TI_PATTERN );
  TR_DEBUG2(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::LoadObject(%s) = %X", name.c_str(), m_pattern );


//   if ( TR_DEBUG ( EV_SID_SPARE1, BIT_31, 0 ))
//     {
//       DebugDump ( "LoadObject" );
//     }
  
  return 0;
}

// sbadalya 151312 03-20-2015
int PatternBlock::CloneObject( const std::string &cloneName) 
{
  TR_DEBUG2(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::CloneObject(%s) = %X", cloneName.c_str(), m_pattern );
  if (m_pattern) 
    {
      SharedMemory::lock shmLock; 
      bool status = EVO_TIPattern::ClonePattern(m_pattern->GetName(), cloneName.c_str());
      return (status == true) ? 0 : 1;
    }
  
  return 1;
}

int PatternBlock::UnloadObject()
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::UnloadObject() = %X", m_pattern );
  if (m_pattern) 
    {
      m_pattern = NULL;
      return 0;
    }
  return 1;
}



COSMOS_DEFINE_EXCEPTION( PatDidntDelete, LTXC::Cosmos::OutOfBounds)

int PatternBlock::DeleteObject()
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::DeleteObject() = %X", m_pattern );
  if (m_pattern) 
    {
      // unhook notifyobject
      
      SharedMemory::lock shmLock;
      BaseStatusObj *ancestor = NULL;
      bool removed = false;
      int num_ancs = m_pattern->NumAncestors();
      for (int ii = 0; ii < num_ancs; ii++) {
	  ancestor = m_pattern->GetAncestor(ii);
	  if (ancestor != NULL)  {
	      if (ancestor->GetType() == EV_PAT_SETUP) {
		  EVO_PatSetup* patsetup = (EVO_PatSetup*)ancestor;
		  if (patsetup->IsLocallyDefined(m_pattern) == true)
		  {
		      removed = patsetup->RemovePatternRow(m_pattern);
		      
		      // tasatrya, SPR166698
		      if (removed)
                      {
		          // here the pattern is already deleted, so we can exit the loop
                          break;
                      }
		  }
	      }
	  }
      }

      if (removed) {
	  m_pattern = NULL;
	  return 0;
      }
      
      //try that!
      std::string message;
      message.append ( m_pattern->GetName()?m_pattern->GetName():"" );
      COSMOS_USER_THROW( PatDidntDelete, "Pattern not deleted", message.c_str() );

    }
  return 1;
}

int PatternBlock::RenameObject( const std::string &name )
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::RenameObject() = %s", name.c_str() );
  if (m_pattern) 
    {
      SharedMemory::lock shmLock; 
      m_pattern->Rename( name.c_str());
      return 0;
    }
  return 1;
}

int PatternBlock::CommentObject( const std::string &str )
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::CommentObject() = %s", str.c_str() );
  if (m_pattern) 
    {
      SharedMemory::lock shmLock; 
      m_pattern->SetDomainComment(0, str.c_str());
      return 0;
    }
  return 1;
}

int PatternBlock::GetObjectComment( std::string &name ) 
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectComment() for pattern object = %X", m_pattern );
  name = "";
  if (m_pattern) 
    {
      SharedMemory::lock shmLock; 
      if (m_pattern->GetDomainComment(0)) // dont stuff a NULL into a std string
	name = m_pattern->GetDomainComment(0);
      TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectComment() = `%s`", name.c_str() );
      return 0;
    }
  return 1; // failed to get comment
}

int PatternBlock::GetObjectType( std::string &name ) 
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectType() object = %X", m_pattern );
  name = "Invalid"; // initialize
  if (m_pattern) 
    {
      EVO_TIPattern *ti_pattern_ptr = (EVO_TIPattern *) m_pattern;
      if (ti_pattern_ptr == NULL)  return 1;  // no tipat, fail
      else
        {
          SharedMemory::lock shmLock; 
          EV_PatternType ptx = ti_pattern_ptr->GetPatternType();
          name = ptx.GetPatternTypeName(); // real pat, real name
        }
      TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectType() = %s", name.c_str() );
      return 0;
    }
  return 1;
}

// sbadalya 151322 03-20-2015
int PatternBlock::RevertObject()
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::RevertObject() = %X", m_pattern );
  if (m_pattern) 
    {
      SharedMemory::lock shmLock;
      bool status = m_pattern->RevertPattern() ? 0 : 1;
      return (status == true) ? 0 : 1;
    }

  return 1; // failed
}

int PatternBlock::GetObjectName( std::string &name ) 
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectName() object = %X", m_pattern );
  name = "";
  if (m_pattern) 
    {
      SharedMemory::lock shmLock; 
      if (m_pattern->GetName())  // dont stuff a NULL into a std string
        name = m_pattern->GetName();
      TR_DEBUG1(EV_SID_SPARE1, BIT_27, 0, "Enter PatternBlock::GetObjectName() = %s", name.c_str() );
      return 0;
    }
   return 1;
}


int PatternBlock::SetServantS ( std::string name, const std::string &str )
{
  BlockServant *bs = GetServantName ( name );  //lookup adapter by name, and throw str at it.
  if ( bs == NULL )
    {  
      PatternServantFactory *fac = new PatternServantFactory(this);
      if ( fac ) // we need to manufacture a servant here...
	{
	  bs = fac->CreateServant(name);
	  AddServant ( bs ); // give the name to the pattern servant factory
	}
      delete fac;
    } 
  if ( bs && m_pattern ) 
    {
      bs->SetAdapterString (str);
      return 0;
    }
  return 1;
}


int PatternBlock::GetServantS ( std::string name, std::string &str )
{
  BlockServant *bs = GetServantName ( name );  //lookup adapter by name, and get a str from it.
  if ( bs == NULL )
    {
      PatternServantFactory *fac = new PatternServantFactory(this);
      if ( fac )                             // we need to manufacture a servant here...
	{
	  bs = fac->CreateServant(name);
	  AddServant ( bs ); // give the name to the pattern servant factory
	}
      delete fac;
    } 
  if ( bs && m_pattern ) // if there is no pattern loaded, dont talk to the servants
    {
      bs->GetAdapterString(str);
      return 0;
    }
  return 1;
  
}

// report contents
void PatternBlock::DebugDump( const std::string &str ) const   // report
{
  fprintf ( stderr, "PatternBlock::DebugDump(%s) this=%p\n", str.c_str(), this );
  fprintf ( stderr, "name = `%s`\n", m_name.c_str() );
  int nn=0;
  for ( nn=0; nn<m_servants.size(); nn++ )
    {
      fprintf ( stderr, "  Servant[%d]=", nn );
      m_servants[nn]->DebugDump("patblk");
    }
  fprintf ( stderr, "\n" );
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// servant factory class
PatternServantFactory::PatternServantFactory( UnisonBlockBase *obj ) 
  : m_object(obj)
{
}

PatternServantFactory::~PatternServantFactory()
{
}

BlockServant* PatternServantFactory::CreateServant ( const std::string &name )
{
  if ( strcasecmp ( name.c_str(), "GenericAccess.pattern.defaliasmap.item") == 0 )
    {
      return new DefaliasServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.defbkg.item") == 0 )
    {
      return new DefbkgServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.defwft.item") == 0 )
    {
      return new DefwftServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.pinlist.item") == 0 )
    {
      return new PinlistServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.aliasmap.table") == 0 )
    {
      return new AliasTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.defaults.table") == 0 )
    {
      return new DefsTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.dspref.table") == 0 )
    {
      return new DSPTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.patedit.table") == 0 )
    {
      return new EditorTableServant (m_object,name); 
    }
  else if (strcasecmp (name.c_str(), "GenericAccess.pattern.pinbus.table") == 0 )
    {
      return new BusTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.pinratio.table") == 0 )
    {
      return new RatioTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.pinreport.table") == 0 )
    {
      return new ReportTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.pinsubset.table") == 0 )
    {
      return new SubsetTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.pinusage.table") == 0 )
    {
      return new UsageTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.scanbkg.table") == 0 )
    {
      return new ScanBTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.scanpins.table") == 0 )
    {
      return new ScanPTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.syncref.table") == 0 )
    {
      return new SyncTableServant (m_object,name); 
    }
  else if ( strcasecmp (name.c_str(), "GenericAccess.pattern.mtd.table") == 0 )
    {
      return new MTDSetupServant (m_object,name); 
    }

  printf ( "PatternServantFactory::CreateServant(%s) falls thru no Servant created\n", name.c_str() );
  return NULL;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PatternItemServant::PatternItemServant ( UnisonBlockBase *obj, const std::string &name ) :
    BlockItemServant(obj, name),
    m_domain_index(0)
{
 
}

PatternItemServant::~PatternItemServant () 
{
}


// convert an attr to a json object
void PatternItemServant::JSONAttr ( UIAttr *pattr, json::Object &jobj )
{
  if (pattr)
    { 
#if 0
      fprintf ( stderr, "JSONAttr(%X) h%d,t%d,a%d,j%d,o%d,m%d,g%d,f%d,b%d,c%d,s%d\n",
		pattr, pattr->getHandle(),
		pattr->getType(),
		pattr->getAlign(),
		pattr->getJustify(),
		pattr->getOrientation(),
		pattr->getMarker(),
		pattr->getTypeArg(),
		pattr->getForeground(),
		pattr->getBackground(),
		pattr->getMarkerColor(),
		pattr->getSpan() );
#endif
      jobj["h"] = json::Number ( pattr->getHandle() );
      //if the values are not the default, encode them 
      if ( pattr->getType() != uiText ) jobj["t"] = json::Number ((int)pattr->getType() );
      if ( pattr->getAlign() != uiBottom ) jobj["a"] = json::Number ((int)pattr->getAlign() );
      if ( pattr->getJustify() != uiLeft ) jobj["j"] = json::Number ((int)pattr->getJustify() );
      if ( pattr->getOrientation() != uiHorizontal ) jobj["o"] = json::Number ((int)pattr->getOrientation() );
      if ( pattr->getMarker() != uiNoMarker ) jobj["m"] = json::Number ((int)pattr->getMarker() );
      if ( pattr->getTypeArg() != 0 ) jobj["g"] = json::Number ((int)pattr->getTypeArg() );
      if ( pattr->getForeground() != 0 ) jobj["f"] = json::Number ((int)pattr->getForeground() );
      if ( pattr->getBackground() != 0 ) jobj["b"] = json::Number ((int)pattr->getBackground() );
      if ( pattr->getMarkerColor() != 0 ) jobj["c"] = json::Number ((int)pattr->getMarkerColor() );
      if ( pattr->getSpan() != 0 ) jobj["s"] = json::Number ((int)pattr->getSpan() ); 
    }
}

//convert a combo to a json object
void PatternItemServant::JSONCombo (UIChoice* pcombo, json::Object &jobj )
{
  if (pcombo) 
    {
      int nn=0;
      json::Array foo;
      for (nn=0; nn<pcombo->num(); nn++)
	{
	  std::string nco;
	  pcombo->getChoice(nn, nco);
	  foo.Insert( json::String (nco) ); 
	}
      jobj[pcombo->getName()] = foo; 
    }
}

// convert a cell to json object
void PatternItemServant::JSONCell ( json::Object &cell ) 
{
  int nn=0, got=0;
  
  if ( m_item_attr != 0 ) 
    cell["a"] = json::Number ( m_item_attr );
  if (m_selected != 0  ) // "s": <int>,   // selected?
    cell["s"] = json::Number ( m_selected );
  if ( m_enabled != 0  ) // "e": <int>,   // enable 0,1,?
    cell["e"] = json::Number ( m_enabled );
  if ( m_warn  != 0 ) // "w": <int>,   // warn 0,1,?
    cell["w"] = json::Number ( m_warn );
  if ( !m_string.empty() ) 
    cell["d"] = json::String ( m_string );
  if ( !m_expr.empty() ) 
    cell["v"] = json::String ( m_expr );
  if ( !m_tip.empty() ) 
    cell["t"] = json::String ( m_tip );
// need to implement this or assume its 0 for a single item
//   if (   > -1 ) //  "c" = choice index, 0 or greater
//     cell["c"] = json::Number (   );  
}

void PatternItemServant::generate_response ( const std::string &str ) 
{
  PatternBlock *pb = (PatternBlock*)GetParent();   
  TR_DEBUG3(EV_SID_SPARE1, BIT_22, 0, " PatternItemServant::generate_response (%s) 0x%X %s", str.c_str(), pb, m_name.c_str() );
  if ( str.compare("Initialize") == 0 )
    {
      json::Object obj;
      obj["command"] = json::String("Initialize");
      obj["resource"] = json::String( m_name.c_str() );
      obj["view"] = json::Number (GetHandle());
      obj["rows"] = json::Number (0);
      obj["cols"] = json::Number (0);
      obj["domain"] = json::Number (GetDomainIndex());

      try 
	{
	  std::stringstream stream;
	  json::Writer::Write(obj, stream);
	  m_response = stream.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear(); // call passed, clear message
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL PatternItemServant::generate_response() " << e.what() << std::endl;
	}
      catch (...)
	{
	}
    }
  else if ( str.compare("Read") == 0 )
    {
      int nn = 0;
      
      json::Object readee;
      readee["command"] = json::String("Read");
      readee["resource"] = json::String( m_name.c_str() );
      readee["view"] = json::Number (GetHandle());
      readee["domain"] = json::Number (GetDomainIndex());
      if (NumAttrs() > 0)
	{
	  json::Array attrs;
	  for( nn=0; nn<NumAttrs(); nn++) 
	    {
	      UIAttr *ja = GetAttr(nn);  
	      if (ja)
		{
		  json::Object atn;
		  JSONAttr( ja, atn);
		  attrs.Insert(atn);
		}
	    }
	  readee["attrs"] = attrs;
	}
      if (NumChoices() > 0 ) 
	{
	  json::Array combos;
	  for( nn=0; nn<NumChoices(); nn++) 
	    {
	      UIChoice *jc = GetChoice (nn);  
	      if (jc)
		{
		  json::Object cbm;
		  JSONCombo (jc, cbm);
		  combos.Insert(cbm);
		}
	    }
	  readee["combos"] = combos;
	}
      // only got one cell
      {
	json::Array cells;
	json::Object cx;
	JSONCell(cx);
	cells.Insert(cx);
	readee["cells"] = cells;
      }

      try 
	{
	  std::stringstream stream;
	  json::Writer::Write(readee, stream);
	  m_response = stream.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear();
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL PatternItemServant::generate_response() " << e.what() << std::endl;
	}
      catch (...)
	{
	  m_response.clear();
	} 
    }
  else if ( str.compare("Update") == 0 ) // 149542
    {
      json::Object obju;
      obju["command"] = json::String("Update");
      obju["resource"] = json::String( m_name.c_str() );
      obju["view"] = json::Number (GetHandle());
      obju["onchange"] = json::String( GetOnChange() ); // 149542
      obju["domain"] = json::Number (GetDomainIndex());
      try 
	{
	  std::stringstream streamu;
	  json::Writer::Write(obju, streamu);
	  m_response = streamu.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear(); // call passed, clear message
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL PatternItemServant::generate_response() " << e.what() << std::endl;
	}
      catch (...)
	{
	}  
    }
}


// these are the json strings representing the directives to the servant.
int PatternItemServant::SetAdapterString ( const std::string &str )
{
  if ( !isJSON(str) ) return 1; // we shouldnt be sending crap to the servants

  try
    {
      json::Object directive;
      std::istringstream myiss( str );
      json::Reader::Read( directive, myiss );
      
      //  find out what was sent and do something about it 
      int domain_index = 0;
      if ( JSONInt(directive, "domain", &domain_index) )  // get target domain from message 
	SetDomainIndex(domain_index);                   // ack really!
      int rdint = 0;
      if (JSONInt( directive, "view", &rdint))  // view handle is needed to identify servants of the same type
	SetHandle(rdint);
      TR_DEBUG2(EV_SID_SPARE1, BIT_22, 0, "PatternItemServant::SetAdapterString() setting view %d domain_index to %d", GetHandle(), GetDomainIndex() );

      std::string mycmd;
      if ( JSONString ( directive, "command", mycmd ) )
	{
	  if ( mycmd.compare ("Initialize") == 0 ) CommandInit(directive); 
	  if ( mycmd.compare ("Read") == 0 ) CommandRead(directive); 
	  if ( mycmd.compare ("Update") == 0 ) CommandUpdate(directive); 
 	  
	  // decide what these actions are and build up a response
	  // which will either wait for a GetAdapterString() or
	  // be sent out immediately by a notifier object
	  generate_response ( mycmd );
 	}
    }
  catch ( json::Reader::ParseException& ee )
    {
      std::cout << "FAILED JSON reading command for " << m_name << std::endl;
      return 1;
    }
  catch (exception& e)
    {
      std::cout << "FAIL Item SetAdapterString() `"
		<< str << "` = "
		<< e.what() << std::endl;
      return 1;
    }

  return 0;
}

int PatternItemServant::GetAdapterString(std::string &str) const
{
  str = m_response;
  // m_response.clear();
  return 1;
}

// report contents
void PatternItemServant::DebugDump( const std::string &str ) const   // report
{
  fprintf ( stderr, "PatternItemServant::DebugDump(%s) `%s` this = %p\n", str.c_str(), m_name.c_str(), this );
  fprintf ( stderr, "\tm_domain_index = %d", m_domain_index);
  fprintf ( stderr, "\tenabled=%d, warn=%d", m_enabled, m_warn); // warnings
  fprintf ( stderr, "\tstr=%s, expr=%s,tip=%s\n", m_string.c_str(), m_expr.c_str(), m_tip.c_str() );
  std::string rep;
  GetAdapterString (rep);
  fprintf ( stderr, "\tvalue = %s\n", rep.c_str() );
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.defaliasmap.item" 
DefaliasServant::DefaliasServant(UnisonBlockBase* obj, const std::string& name) :
    PatternItemServant(obj, name),
    m_readonly_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "DefaliasServant::DefaliasServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.defaliasmap.item"); // 149542
    UIAttr *readonly_attr = new UIAttr();
    if (readonly_attr != NULL) {
        readonly_attr->setType(uiReadOnly ); 
    }
    // Add an attrs to dictionary
    m_readonly_attr_handle = AddAttr ( readonly_attr );
}

DefaliasServant::~DefaliasServant() 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "DefaliasServant::~DefaliasServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// initialize command with args
void DefaliasServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Enter DefaliasServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // assign initial value(s)

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view); 

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "DefaliasServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Exit  DefaliasServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void DefaliasServant::CommandRead(const json::Object& jsonobj )
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Enter DefaliasServant::CommandRead(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and call SetItemString();
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_0, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const char* def_aliasmap_name = gen_patlv_ptr->GetDefaultAliasMapName();
    TR_DEBUG2(EV_SID_SPARE1, BIT_0, 0, "    %s: SetItemString(%s)", GetName().c_str(), (def_aliasmap_name != NULL) ? def_aliasmap_name : "");
    SetItemString((def_aliasmap_name != NULL) ? def_aliasmap_name : "");
    if (!(gen_patlv_ptr->HeaderFieldsEditable()))
    {
        SetItemAttr(m_readonly_attr_handle);
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Exit  DefaliasServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void DefaliasServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Enter DefaliasServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and use the new input and set it in TIPattern
    // Update only if change is there
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_0, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            std::string cstr;
            JSONString(cellx, "d", cstr); // display string
            // do something with the changed data
            TR_DEBUG2(EV_SID_SPARE1, BIT_0, 0, "    %s: gen_patlv_ptr->SetDefaultAliasMapNameIncremental(%s)", GetName().c_str(), cstr.c_str());
            ValidateAliasMapEntry (cstr.c_str());
            gen_patlv_ptr->SetDefaultAliasMapNameIncremental(cstr.c_str());
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_0, 0, "Exit  DefaliasServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void DefaliasServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "DefaliasServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    PatternItemServant::DebugDump(str);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.defbkg.item"
DefbkgServant::DefbkgServant(UnisonBlockBase* obj, const std::string& name) :
    PatternItemServant(obj, name)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "DefbkgServant::DefbkgServant(name = %s)", GetName().c_str());
  SetOnChange ("Read,GenericAccess.pattern.defbkg.item"); // 149542
}

DefbkgServant::~DefbkgServant() 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "DefbkgServant::~DefbkgServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// initialize command with args
void DefbkgServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Enter DefbkgServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // assign initial value(s)

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view); 

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "DefbkgServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Exit  DefbkgServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void DefbkgServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Enter DefbkgServant::CommandRead(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and call SetItemString();
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_6, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
//     const char* def_background_vec_reference = gen_patlv_ptr->GetDefaultBackgroundReference();
//     SetItemString((def_background_vec_reference != NULL) ? def_background_vec_reference : "");
//     SetItemExpr((def_background_vec_reference != NULL) ? def_background_vec_reference : "");  // UDIG, HELP : Not needed
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Exit  DefbkgServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void DefbkgServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Enter DefbkgServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and use the new input and set it in TIPattern
    // Update only if change is there
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_6, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            std::string cstr;

            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            fprintf (stderr,"CommandUpdate(%s) = %s\n", GetName().c_str(), cstr.c_str());
//             gen_patlv_ptr->SetDefaultBackgroundReference(cstr.c_str());
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_6, 0, "Exit  DefbkgServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void DefbkgServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "DefbkgServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    PatternItemServant::DebugDump(str);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.defwft.item"
DefwftServant::DefwftServant(UnisonBlockBase* obj, const std::string& name) :
    PatternItemServant(obj, name)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "DefwftServant::DefwftServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.defwft.item"); // 149542   
}

DefwftServant::~DefwftServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "DefwftServant::~DefwftServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// initialize command with args
void DefwftServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Enter DefwftServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // assign initial value(s)

    int view = 0;
    if( JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
       SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "DefwftServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Exit  DefwftServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void DefwftServant::CommandRead(const json::Object& jsonobj )
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Enter DefwftServant::CommandRead(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and call SetItemString();
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_4, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const char* def_waveform_reference = gen_patlv_ptr->GetDefaultWaveformRef();
    TR_DEBUG2(EV_SID_SPARE1, BIT_4, 0, "    %s: SetItemString(%s)", GetName().c_str(), (def_waveform_reference != NULL) ? def_waveform_reference : "");
    SetItemString((def_waveform_reference != NULL) ? def_waveform_reference : "");
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Exit  DefwftServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void DefwftServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Enter DefwftServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and use the new input and set it in TIPattern
    // Update only if change is there
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index);  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_4, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            std::string cstr;

            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG2(EV_SID_SPARE1, BIT_4, 0, "    %s: gen_patlv_ptr->SetDefaultWaveformRef(%s)", GetName().c_str(), cstr.c_str());
            gen_patlv_ptr->SetDefaultWaveformRef(cstr.c_str());
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_4, 0, "Exit  DefwftServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void DefwftServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "DefwftServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    PatternItemServant::DebugDump(str);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinlist.item"
PinlistServant::PinlistServant(UnisonBlockBase* obj, const std::string& name) :
    PatternItemServant(obj, name) 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "PinlistServant::PinlistServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.pinlist.item"); // 149542   
}

PinlistServant::~PinlistServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "PinlistServant::~PinlistServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// initialize command with args
void PinlistServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Enter PinlistServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // assign initial value(s)

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "PinlistServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Exit  PinlistServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void PinlistServant::CommandRead(const json::Object& jsonobj )
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Enter PinlistServant::CommandRead(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and call SetItemString();
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_9, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pin_support_data = gen_patlv_ptr->AllocatePinSupportData();
    if (pin_support_data == NULL) return;
    const char* def_pinlist = pin_support_data->GetDefaultPinList();
    TR_DEBUG2(EV_SID_SPARE1, BIT_9, 0, "    %s: SetItemString(%s)", GetName().c_str(), (def_pinlist != NULL) ? def_pinlist : "");
    SetItemString((def_pinlist != NULL) ? def_pinlist : "");
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Exit  PinlistServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void PinlistServant::CommandUpdate(const json::Object& jsonobj)
{

    std::ostringstream ostrm;
    ostrm << "Modifying the PinList is not currently supported.";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
    return;


    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Enter PinlistServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern and call SetItemString();
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_9, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pin_support_data = gen_patlv_ptr->AllocatePinSupportData();
    if (pin_support_data == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            std::string cstr;
            JSONString(cellx, "d", cstr); // display string
            // do something with the changed data
            TR_DEBUG2(EV_SID_SPARE1, BIT_9, 0, "    %s: pin_support_data->SetDefaultPinList(%s)", GetName().c_str(), cstr.c_str());
            ValidatePins(cstr.c_str());
            pin_support_data->SetDefaultPinList(cstr.c_str());
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_9, 0, "Exit  PinlistServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void PinlistServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "PinlistServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    PatternItemServant::DebugDump(str);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//
// PatternTableServant - base for all pattern tables
// 
PatternTableServant::PatternTableServant ( UnisonBlockBase *ubb, const std::string &css ) :
    BlockTableServant(ubb,css),
    m_domain_index(0),
    current_x(0), current_y(0), current_z(0), // current location
    cache_width(20), cache_height(20)  // caching dimensions
{
}


PatternTableServant::~PatternTableServant()
{
}


// convert an attr to a json object
void PatternTableServant::JSONAttr ( UIAttr *pattr, json::Object &jobj )
{
  if (pattr)
    { 
#if 0
      fprintf ( stderr, "JSONAttr(%X) h%d,t%d,a%d,j%d,o%d,m%d,g%d,f%d,b%d,c%d,s%d\n",
		pattr, pattr->getHandle(),
		pattr->getType(),
		pattr->getAlign(),
		pattr->getJustify(),
		pattr->getOrientation(),
		pattr->getMarker(),
		pattr->getTypeArg(),
		pattr->getForeground(),
		pattr->getBackground(),
		pattr->getMarkerColor(),
		pattr->getSpan()  );
#endif
      jobj["h"] = json::Number ( pattr->getHandle() );
      //if the values are not the default, encode them 
      if ( pattr->getType() != uiText ) jobj["t"] = json::Number ((int)pattr->getType() );
      if ( pattr->getAlign() != uiBottom ) jobj["a"] = json::Number ((int)pattr->getAlign() );
      if ( pattr->getJustify() != uiLeft ) jobj["j"] = json::Number ((int)pattr->getJustify() );
      if ( pattr->getOrientation() != uiHorizontal ) jobj["o"] = json::Number ((int)pattr->getOrientation() );
      if ( pattr->getMarker() != uiNoMarker ) jobj["m"] = json::Number ((int)pattr->getMarker() );
      if ( pattr->getTypeArg() != 0 ) jobj["g"] = json::Number ((int)pattr->getTypeArg() );
      if ( pattr->getForeground() != 0 ) jobj["f"] = json::Number ((int)pattr->getForeground() );
      if ( pattr->getBackground() != 0 ) jobj["b"] = json::Number ((int)pattr->getBackground() );
      if ( pattr->getMarkerColor() != 0 ) jobj["c"] = json::Number ((int)pattr->getMarkerColor() );
      if ( pattr->getSpan() != 0 ) jobj["s"] = json::Number ((int)pattr->getSpan() ); 
    }
}

//convert a combo to a json object
void PatternTableServant::JSONCombo (UIChoice* pcombo, json::Object &jobj )
{
  if (pcombo) 
    {
      int nn=0;
      json::Array foo;
      for (nn=0; nn<pcombo->num(); nn++)
	{
	  std::string nco;
	  pcombo->getChoice(nn, nco);
	  foo.Insert( json::String (nco) ); 
	}
      jobj[ pcombo->getName()] = foo; 
    }
}

// convert a cell to json object
void PatternTableServant::JSONCell ( int row, int col, json::Object &cell ) 
{
  int nn=0, got=0;
  
  cell["x"] = json::Number ( row );
  cell["y"] = json::Number ( col );
  // "z": <int>,   // another dimension 
  got = IndexRCAttr ( row, col ); // returns the HANDLE to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) 
    cell["a"] = json::Number ( got ); // it returns the handle now
  got = IndexRCSelection ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "s": <int>,   // selected?
    cell["s"] = json::Number ( m_selected[got].value );
  got = IndexRCEnable ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "e": <int>,   // enable 0,1,?
    cell["e"] = json::Number ( m_enabled[got].value );
  got = IndexRCWarn ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "w": <int>,   // warn 0,1,?
    cell["w"] = json::Number ( m_warn[got].value );
  got = IndexRCString ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "d": "",      // displayed value/expr/multivalue/multirange str?
    if ( !m_strings[got].string.empty() ) 
      cell["d"] = json::String ( m_strings[got].string );
  got = IndexRCExpr ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "v": ""       // value expr str
    if ( !m_exprs[got].string.empty() ) 
      cell["v"] = json::String ( m_exprs[got].string );
  got = IndexRCTip ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) // "t": "",      // tooltip str
    if ( !m_tips[got].string.empty() ) 
      cell["t"] = json::String ( m_tips[got].string );
  got = IndexRCCombo ( row, col ); // returns the index to the target r,c, -1 if it doesnt exist
  if ( got > -1 ) //  "c" = choice index, 0 or greater
    cell["c"] = json::Number ( got );
}
 



void PatternTableServant::generate_response ( const std::string &str )
{
  PatternBlock *pb = (PatternBlock*)GetParent();   
  TR_DEBUG3(EV_SID_SPARE1, BIT_23, 0,  "PatternTableServant::generate_response (%s) 0x%X %s", str.c_str(), pb, m_name.c_str() );
  //  std::cout << "*** " << m_name << " gen a response for " << str << std::endl;
  if ( str.compare("Initialize") == 0 )
    {
      json::Object obj;
      obj["command"] = json::String("Initialize");
      obj["resource"] = json::String( GetName() );
      obj["view"] = json::Number ( GetHandle() );
      obj["rows"] = json::Number ( GetNumberRows() );
      obj["cols"] = json::Number ( GetNumberCols() );
      obj["domain"] = json::Number ( GetDomainIndex() );
      try 
	{
	  std::stringstream stream;
	  json::Writer::Write( obj, stream);
	  m_response = stream.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		  m_response.clear();
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL generate_response() " << e.what() << std::endl;
	  m_response.clear();
	}
      catch (...)
	{
	  m_response.clear();
	}  
    }
 
  if ( str.compare("Read") == 0 )
    {
      // fetch/ed attr,combo,cells from "object"
      int nn = 0;

      json::Object readee;
      readee["command"] = json::String("Read");
      readee["resource"] = json::String(  GetName() );
      readee["view"] = json::Number ( GetHandle() );
      readee["rows"] = json::Number ( GetNumberRows() );
      readee["cols"] = json::Number ( GetNumberCols() );
      readee["domain"] = json::Number ( GetDomainIndex() );
      if (NumAttrs()> 0)
	{
	  json::Array attrs;
	  for( nn=0; nn<NumAttrs(); nn++) 
	    {
	      UIAttr *ja = GetAttr(nn);  
	      if (ja)
		{
		  json::Object atn;
		  JSONAttr( ja, atn);
		  attrs.Insert(atn);
		}
	    }
	  readee["attrs"] = attrs;
	}
      
      if (NumChoices() > 0 )
	{
	  json::Array combos;
	  for( nn=0; nn<NumChoices(); nn++) 
	    {
	      UIChoice *jc = GetChoice (nn);  
	      if (jc)
		{
		  json::Object cbm;
		  JSONCombo (jc, cbm);
		  combos.Insert(cbm);
		}
	    }
	  readee["combos"] = combos;
	}

       if (GetNumberRows() > 0 && GetNumberCols() > 0 )
	{
	  json::Array cells;
	  int rr=0, cc=0;
	  for( rr=0; rr<GetNumberRows(); rr++) 
	    {
	      for( cc=0; cc<GetNumberCols(); cc++) 
		{
		  json::Object cx;
		  JSONCell(rr,cc,cx);
		  cells.Insert(cx);
		}
	    }
	  readee["cells"] = cells;
	}
      try 
	{
	  std::stringstream stream;
	  json::Writer::Write(readee, stream);
	  m_response = stream.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear(); 
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL table generate_response() " << e.what() << std::endl;
	  m_response.clear();
 	}
      catch (...)
	{
	  m_response.clear();
	}  
    }
  else if ( str.compare("Update") == 0 ) // 149542
    {
      json::Object obju;
      obju["command"] = json::String("Update");
      obju["resource"] = json::String( m_name.c_str() );
      obju["view"] = json::Number (GetHandle());
      obju["onchange"] = json::String( GetOnChange() ); // 149542
      obju["domain"] = json::Number ( GetDomainIndex() );
      try 
	{
	  std::stringstream streamu;
	  json::Writer::Write(obju, streamu);
	  m_response = streamu.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  TR_DEBUG2(EV_SID_SPARE1, BIT_23, 0,  "PatternTableServant::generate_response (%s) Update as %s", str.c_str(), m_response.c_str() );
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear(); // call passed, clear message
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL table generate_response() " << e.what() << std::endl;
	}
      catch (...)
	{
	}  
    }
  else if ( str.compare("Delete") == 0 ) // 148983 supply delete response to tool
    {
      json::Object objd;
      objd["command"] = json::String("Delete");
      objd["resource"] = json::String( m_name.c_str() );
      objd["view"] = json::Number (GetHandle());
      objd["onchange"] = json::String( GetOnChange() ); // 149542 send the list of dependent items to update
      objd["domain"] = json::Number ( GetDomainIndex() );
      try 
	{
	  std::stringstream streamd;
	  json::Writer::Write(objd, streamd);
	  m_response = streamd.str();
	  if (pb)
	    {
	      BlockNotify *bn = pb->GetNotify(); 
	      if ( bn )
		{
		  TR_DEBUG2(EV_SID_SPARE1, BIT_23, 0,  "PatternTableServant::generate_response (%s) Delete as %s", str.c_str(), m_response.c_str() );
		  if ( bn->NotifyString (BLOCK_MESSAGE_START, -1,-1,-1, m_response ) == 1 )
		    m_response.clear(); // call passed, clear message
		}
	    }
	}
      catch (exception& e)
	{
	  std::cout << "FAIL table generate_response() " << e.what() << std::endl;
	}
      catch (...)
	{
	}  
    }
} 


int PatternTableServant::SetAdapterString ( const std::string &str )
{  
  if ( !isJSON(str) ) return 1; // we shouldnt be sending crap to the servants
  try
    {
      json::Object directive;
      std::istringstream myiss( str );
      json::Reader::Read( directive, myiss );
      
      //  find out what was sent and do something about it 
      int domain_index = 0;
      if ( JSONInt(directive, "domain", &domain_index) )  // get target domain from message 
	SetDomainIndex(domain_index);                   // ack really!
      int rdint = 0;
      if (JSONInt( directive, "view", &rdint))  // view handle is needed to identify servants of the same type
	SetHandle(rdint);
      TR_DEBUG2(EV_SID_SPARE1, BIT_23, 0, "PatternTableServant::SetAdapterString() setting view %d domain_index to %d", GetHandle(), GetDomainIndex() );

      std::string mycmd;
      if ( JSONString ( directive, "command", mycmd ) )
	{
	  if ( mycmd.compare ("Initialize") == 0 ) CommandInit(directive); 
	  if ( mycmd.compare ("Read") == 0 ) CommandRead(directive); 
	  if ( mycmd.compare ("Update") == 0 ) CommandUpdate(directive); 
	  if ( mycmd.compare ("Delete") == 0 ) CommandDelete(directive); // 148983 add delete message handling
	  
	  //decide what these actions are 
	  // some will be a command of action, which require no response
	  // and some are a request for information and will need to form
	  // a response (which in the future will be sent by the notifier object )
	  // which will need to be read.
 	  generate_response ( mycmd );
	}
    }
  catch ( json::Reader::ParseException& ee )
    {
      std::cout << "FAIL JSON reading command for " << m_name << std::endl;
      return 1;
    }
  catch (exception& e)
    {
      std::cout << "FAIL table SetAdapterString() `"
		<< str << "` = "
		<< e.what() << std::endl;
    }
  return 0;
}

int PatternTableServant::GetAdapterString(std::string &str) const
{
  str = m_response;
  // m_response.clear();
  return 1;
}

// report contents
void PatternTableServant::DebugDump( const std::string &str ) const  // report
{
    fprintf ( stderr, "PatternTableServant::DebugDump(%s), this = %p\n", str.c_str(), this );
    fprintf ( stderr, "\tm_domain_index = %d", m_domain_index );
    fprintf ( stderr, "\tcurrent_x = %d, current_y = %d, current_z = %d", current_x, current_y, current_z );
    fprintf ( stderr, "\tcache_width = %d, cache_height = %d", cache_width, cache_height );
    std::string rep;
    GetAdapterString(rep);
    fprintf ( stderr, "\tPatternTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.aliasmap.table"
AliasTableServant::AliasTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant (obj, name),
    m_header_attr_handle(-1),
    m_obj_attr_handle(-1),
    m_readonly_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "AliasTableServant::AliasTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.aliasmap.table"); // 149542   

    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *obj_attr = new UIAttr();
    if (obj_attr != NULL) {
        obj_attr->setType(uiObject);
        obj_attr->setTypeArg(EV_ALIAS_MAP);
    }
    UIAttr *readonly_attr = new UIAttr();
    if (readonly_attr != NULL) {
        readonly_attr->setType(uiReadOnly ); 
    }
    // Add an attrs to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_obj_attr_handle = AddAttr( obj_attr );
    m_readonly_attr_handle = AddAttr ( readonly_attr );

    TR_DEBUG3(EV_SID_SPARE1, BIT_1, 0, "AliasTableServant::AliasTableServant(name = %s)  attr1 = %d, attr2 = %d ",
              GetName().c_str(), m_header_attr_handle, m_obj_attr_handle );
}

AliasTableServant::~AliasTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "AliasTableServant::~AliasTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_obj_attr_handle = -1;
}

// return number of rows (include the header row, if present)
int AliasTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    // Add number of PinAliasMapRecords
    num_rows += gen_patlv_ptr->GetNumPinAliasMapRecords();
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "Exit  AliasTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int AliasTableServant::GetNumberCols() const
{
    // Return 3, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : PinAliasMapName
    // Column 2 : PinAliasMapPins
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "Enter/Exit AliasTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 3);
    return (3);
}

// initialize command with args
void AliasTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "AliasTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    // Get the TIPattern.
    // 1. Define row, column header for the table
    // 2. Define attributes for the table (header and/or cell for both row and column)
    // SetTableColAttr(0, col0_handle);
    // SetTableRowAttr(0, row0_handle);
    // 3. Fill up the table
    // For Row 0 fill the fixed header
    // For rest of the rows get the data from TIPattern PinAliasMap
    // SetTableCellString(rowm col, std::string);
    
    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);
    SetTableColAttr(1, m_obj_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Exit  AliasTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void AliasTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_1, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
	      if ( row == 0 && col == 0 && !(gen_patlv_ptr->HeaderFieldsEditable()) )  //15356 signal intent to have a this sheet be readonly
		     SetTableCellAttr(row, col, m_readonly_attr_handle);
	          else
		    SetTableCellAttr(row, col, m_header_attr_handle );
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_1, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "AliasMap");
                    SetTableCellString(row, col, "AliasMap");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_1, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
            }
            else if (col == 1) {
                const char* pin_aliasmap_name = gen_patlv_ptr->GetPinAliasMapName(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_1, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (pin_aliasmap_name != NULL) ? pin_aliasmap_name : "");
                SetTableCellString(row, col, (pin_aliasmap_name != NULL) ? pin_aliasmap_name : "");
            }
            else if (col == 2) {
                const char* pin_aliasmap_pins = gen_patlv_ptr->GetPinAliasMapPins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_1, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (pin_aliasmap_pins != NULL) ? pin_aliasmap_pins : "");
                SetTableCellString(row, col, (pin_aliasmap_pins != NULL) ? pin_aliasmap_pins : "");
            }
            if (row > 0 && col > 0 && !(gen_patlv_ptr->HeaderFieldsEditable()))
            {
                SetTableCellAttr(row, col, m_readonly_attr_handle);
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Exit  AliasTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void AliasTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_1, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_1, 0, "    %s: gen_patlv_ptr->SetPinAliasMapNameIncremental(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidateAliasMapEntry(cstr.c_str());
		if (cstr.empty()) // empty == delete 149542
		  gen_patlv_ptr->DeletePinAliasMapRecIncremental(xrow - 1);
		else
		  gen_patlv_ptr->SetPinAliasMapNameIncremental(xrow - 1, cstr.c_str());
            }
            else if (ycol == 2) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_1, 0, "    %s: gen_patlv_ptr->SetPinAliasMapPinsIncremental(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidatePins(cstr.c_str());
                gen_patlv_ptr->SetPinAliasMapPinsIncremental(xrow - 1, cstr.c_str());
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Exit  AliasTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void AliasTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;
    
    if (JSONInt(jsonobj, "delstart", &tf))  // x = starting row
      row1 = tf;
    if (JSONInt(jsonobj, "delend", &tf))   // y = ending row, or -1 for a single row
      row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_1, 0, "Enter AliasTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2);

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    // delete the aliasmap row here, the row numbers are the rows in the spreadsheet, so the 1st number will
    // be 1, since the header occupies row 0. if one row is selected, the "delend" number will be -1 or equal
    // to the "delstart" number. if multiple rows are selected, the "delstart" will be the first row to delete,
    // and the "delend" will be the last row to delete. If there are multiple rows, it will always be a 
    // contigious range of rows.  
    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: gen_patlv_ptr->DeletePinAliasMapRecIncremental(%d)", GetName().c_str(), row1-1);
        int status = gen_patlv_ptr->DeletePinAliasMapRecIncremental(row1-1);
        if (status == -1) return;
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: gen_patlv_ptr->DeletePinAliasMapRecIncremental(%d)", GetName().c_str(), row_index-1);
            int status = gen_patlv_ptr->DeletePinAliasMapRecIncremental(row_index-1);
            if (status == -1) return;
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_1, 0, "Exit  AliasTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void AliasTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "AliasTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    PatternTableServant::DebugDump(str);
    fprintf(stderr, "\tm_header_attr_handle = %d, m_obj_attr_handle = %d\n", m_header_attr_handle, m_obj_attr_handle);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.defaults.table"
DefsTableServant::DefsTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternEditorServant (obj, name) 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::DefsTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.defaults.table"); // 149542   
}

DefsTableServant::~DefsTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::~DefsTableServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// return number of rows (include the header row, if present)
int DefsTableServant::GetNumberRows() const
{
    // Return 1, since number of rows do not change for this table.
    // Header row not counted as a vector
    // Row 0 : Default vector alias row
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "Enter/Exit DefsTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), 2);
    return (1);
}

// initialize command with args
void DefsTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Enter DefsTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

//     // Fill up the table with initial values
//     CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Exit  DefsTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void DefsTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Enter DefsTableServant::CommandRead(%s)", GetName().c_str());
     SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandRead(%s): parentPatternBlockPtr = %X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandRead(%s): ti_pattern_ptr = %X", GetName().c_str(), ti_pattern_ptr);
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandRead(%s): gen_patlv_ptr = %X", GetName().c_str(), gen_patlv_ptr);
    if (gen_patlv_ptr == NULL) return;

    readobj.Clear();  // clear it out for re-use, nen encode heading info
    readobj["command"] = json::String("Read");
    readobj["resource"] = json::String(GetName());
    readobj["view"] = json::Number(GetHandle());
    readobj["rows"] = json::Number(GetNumberRows());
    readobj["hdrs"] = json::Number(GetNumberHeaders());
    readobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
    readobj["domain"] = json::Number(GetDomainIndex());
    readobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id
    
    // UDIG, HELP: Need to fill the alias character
    // changed class to a pattereditorservant, use vector api...
    // FIXME: UDIG-HELP, Niraj - Confirm with Val what is needed here. (Refer to EditorTableServant::CommandRead())
    if (gen_patlv_ptr) {  // if there is no object, there will be no pattern section
        json::Object apat;  // the pattern container object,
        m_wrvec.Clear(); // remove old content
        readobj["pattern"] = apat; // get the description of what to read

        std::string emptyStr, vectorAliasStr;
        if (gen_patlv_ptr->GetDefaultVectorAliases(vectorAliasStr)) {
            EV_HeaderId defSignalHeaderId = gen_patlv_ptr->GetDefaultHeaderId();
            TR_DEBUG3(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandRead(%s): SetVec(0, %d, \"Default Vector\", %s, ...)", GetName().c_str(), (int)defSignalHeaderId, vectorAliasStr.c_str());
            SetVec(0, (int)defSignalHeaderId, "Default Vector:", vectorAliasStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr);
        }

        apat["vecters"] = m_wrvec;
        readobj["pattern"] = apat;
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Exit  DefsTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void DefsTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Enter DefsTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate(%s): parentPatternBlockPtr = %X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate(%s): ti_pattern_ptr = %X", GetName().c_str(), ti_pattern_ptr);
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate(%s): gen_patlv_ptr = %X", GetName().c_str(), gen_patlv_ptr);
    if (gen_patlv_ptr == NULL) return;

    json::Object apat;
    if ( JSONObject( jsonobj, "pattern", apat) )  // open the pattern container
    {

        // changed class to a pattereditorservant, use vector api...
        if (JSONArray ( apat, "vecters", m_rdvec ) )
        {
            TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, 
                      "    DefsTableServant::CommandUpdate() there are %d vectors to update, utid=%d, uptn=%d, umax=%d",
                      QueryVecNum() /* , m_upd_id, m_upd_n, m_upd_max */ );

            int indx=0, shid=0, chg=0;
            std::string lbstr, vecstr, wftstr, ucdstr, dspstr, synstr, c1, c2, c3;

            for (int nn = 0; nn < QueryVecNum(); ++nn) {
                QueryVec(nn,     // which number in block
                         &indx,  // returned index
                         &shid,  // returned signal header id
                         lbstr,  // ptr to label string
                         vecstr, // ptr to vector string
                         wftstr, // ptr to wtfref string
                         ucdstr, // ptr to microinstruction string
                         dspstr, // ptr to dspref string
                         synstr, // ptr to syncref string
                         c1,     // ptr to comment string
                         c2,     // ptr to comment after string
                         c3,     // ptr to comment before string
                         &chg);  // return what fields changed  

                //  test code
                //              
                TR_DEBUG12(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate() vec[%d] = ^%d^%d^%s^%s^%s^%s^%s^%s^%s^%s^%s^", nn, indx, shid, lbstr.c_str(), vecstr.c_str(), wftstr.c_str(), ucdstr.c_str(), dspstr.c_str(), synstr.c_str(), c1.c_str(), c2.c_str(), c3.c_str());
                TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate() chg=0x%08x", chg);
                gen_patlv_ptr->SetDefaultVectorAliases(vecstr);
            } // for ( nn=0; ...)
        } // if (JSONArray ( apat, "vecters", m_rdvec ) )

        // add validate support
        json::Array aval;
        if ( JSONArray ( apat, "validate", aval ) )
        {
            clear_validation_results(); // clear the results object
            int hh=0, vv=0, ff=0, conv=0;
            std::string str;
            for (int nn = 0; nn < aval.Size(); ++nn) {
                const json::Object aaa = aval[nn];
                if ( JSONInt( aaa, "n", &conv ))  // "n" = myhandle number int
                    vv = conv;
                if ( JSONInt( aaa, "h", &conv ))  // "h" = headerid int
                    hh = conv;
                if ( JSONInt( aaa, "f", &conv ))  // "f" = field int
                    ff = conv;
                JSONString( aaa, "s", str);       //  "s" = check string
                TR_DEBUG5(EV_SID_SPARE1, BIT_5, 0, "    DefsTableServant::CommandUpdate() validate[%d] %d,%d,%d,`%s`", nn, vv, hh, ff, str.c_str() );
                ValidateVec( vv, hh, (PTField)ff, str.c_str() ); // and the checks will be done
            }
            submit_validation_results(); // and the results are sent back to the tool
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_5, 0, "Exit  DefsTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void DefsTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "DefsTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tDefsTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
}


void DefsTableServant::ValidateVec ( int myhandle, int headerid, PTField field, const char *string ) // custom validate for default vector
{
    TR_DEBUG4(EV_SID_SPARE1, BIT_5, 0, "Enter  DefsTableServant::ValidateVec (%d,%d,%d,`%s`)",
  	     myhandle, headerid, (int)field, string?string:"NULL" );
 
    SharedMemory::lock shmLock;
    PatternLV* gen_patlv_ptr = NULL;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::ValidateVec(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr ) {
	EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
	TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::ValidateVec(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
	if (ti_pattern_ptr) {
	    int domain_index = GetDomainIndex();
	    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
	    gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
	    TR_DEBUG2(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::ValidateVec(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
	}
    }

    std::string str(string);
    bool valid = false;
    if (gen_patlv_ptr != NULL) {
    switch ( field ) // validation is only needed for these items 
      {
      case PTF_VECTOR: {       // 10 Vector Data field
	   EV_HeaderId headerId(headerid);
	   valid = gen_patlv_ptr->ValidateVectorAliases(headerId, str);
	   TR_DEBUG3(EV_SID_SPARE1, BIT_5, 0, "DefsTableServant::ValidateVec() hdr=%d,`%s` = %s",
		     (int)headerid, str.c_str(), valid?"Pass":"Fail" );
          }
	break;
      default : break;
      }
    }
    
    ValidateResults ((valid == false)?1:0 , myhandle, field, str.c_str(), -1 );
}



// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.dspref.table"
DSPTableServant::DSPTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1),
    m_choice_attr_handle(-1),
    m_dsp_type_choice_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "DSPTableServant::DSPTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.dspref.table, Reload, GenericAccess.pattern.patedit.table"); // 149542

    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *choice_attr = new UIAttr();
    if ( choice_attr != NULL) {
         choice_attr->setType(uiCombobox);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_choice_attr_handle = AddAttr(choice_attr);
    // Create and configure the choice / combo-box selection
    UIChoice *dsp_type_choice = new UIChoice();
    dsp_type_choice->setName("DSP Reference Types");
    int num_dsp_type_choices = PatternLV::GetNumPinReferenceTypeNames();
    for (int nn = 0; nn < num_dsp_type_choices; ++nn) {
        dsp_type_choice->addChoice(PatternLV::GetPinReferenceTypeNameByIndex(nn));
    }
    // Add an choice to dictionary
    m_dsp_type_choice_handle = AddChoice(dsp_type_choice);
}

DSPTableServant::~DSPTableServant ()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "DSPTableServant::~DSPTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_choice_attr_handle = -1;
    m_dsp_type_choice_handle = -1;
}

// return number of rows (include the header row, if present)
int DSPTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_1, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    // Add number of PinAliasMapRecords
    num_rows += gen_patlv_ptr->GetNumPinReferences();
    TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "Exit  DSPTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int DSPTableServant::GetNumberCols() const
{
    // Return 4, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : DSP Reference Name
    // Column 2 : DSP Reference Type
    // Column 3 : DSP Reference Pins
    TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "Enter/Exit DSPTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 4);
    return (4);
}

// initialize command with args
void DSPTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "DSPTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    //these two call waill crash, uncomment to debug it
    // SetTableColAttr(2, m_choice_attr_handle);
    // SetTableColCombo(2, m_dsp_type_choice_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Exit  DSPTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void DSPTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_2, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Name");
                    SetTableCellString(row, col, "Name");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Type");
                    SetTableCellString(row, col, "Type");
                }
                if (col == 3) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
            }
            else if (col == 1) {
                const char* dsp_name = gen_patlv_ptr->GetPinReferenceName(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (dsp_name != NULL) ? dsp_name : "");
                SetTableCellString(row, col, (dsp_name != NULL) ? dsp_name : "");
            }
            else if (col == 2) {
                const char* dsp_type_name = gen_patlv_ptr->GetPinReferenceTypeName(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (dsp_type_name != NULL) ? dsp_type_name : "");
                SetTableCellString(row, col, (dsp_type_name != NULL) ? dsp_type_name : "");
                SetTableCellAttr(row, col, m_choice_attr_handle);
                SetTableCellCombo(row, col, m_dsp_type_choice_handle);
            }
            else if (col == 3) {
                const char* dsp_pins = gen_patlv_ptr->GetPinReferencePins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (dsp_pins != NULL) ? dsp_pins : "");
                SetTableCellString(row, col, (dsp_pins != NULL) ? dsp_pins : "");
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Exit  DSPTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void DSPTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_2, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            // Submit the DSP Reference change data to pattern
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_2, 0, "    %s: gen_patlv_ptr->SetPinReferenceName(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
		if ( cstr.empty() ) // empty == delete 149542
		  gen_patlv_ptr->DeletePinReference (xrow - 1 );
		  else
                gen_patlv_ptr->SetPinReferenceName(xrow - 1, cstr.c_str());
            }
            else if (ycol == 2) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_2, 0, "    %s: gen_patlv_ptr->SetPinReferenceTypeName(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidateDspRefTypeName(cstr.c_str());
                gen_patlv_ptr->SetPinReferenceTypeName(xrow - 1, cstr.c_str());
            }
            else if (ycol == 3) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_2, 0, "    %s: gen_patlv_ptr->SetPinReferencePins(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidatePins(cstr.c_str());
                gen_patlv_ptr->SetPinReferencePins(xrow - 1, cstr.c_str());
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Exit  DSPTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void DSPTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_2, 0, "Enter DSPTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2);

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "    %s: gen_patlv_ptr->DeletePinReference(%d)", GetName().c_str(), row1-1);
        int status = gen_patlv_ptr->DeletePinReference(row1-1);
        if (status == -1) return;
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_2, 0, "    %s: gen_patlv_ptr->DeletePinReference(%d)", GetName().c_str(), row_index-1);
            int status = gen_patlv_ptr->DeletePinReference(row_index-1);
            if (status == -1) return;
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_2, 0, "Exit DSPTableServant::CommandDelete(name = %s)", GetName().c_str());
}


// report contents
void DSPTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "DSPTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString(rep);
    fprintf(stderr, "\tDSPTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
    fprintf(stderr, "\tm_choice_attr_handle = %d\n", m_choice_attr_handle);
    fprintf(stderr, "\tm_dsp_type_choice_handle = %d\n", m_dsp_type_choice_handle);
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinbus.table"
BusTableServant::BusTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1),
    m_choice_attr_handle(-1),
    m_radix_choice_handle(-1),
    m_readonly_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "BusTableServant::BusTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.pinbus.table, Read,GenericAccess.pattern.pinreport.table, Reload,GenericAccess.pattern.patedit.table"); // 149542

    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *choice_attr = new UIAttr();
    if ( choice_attr != NULL) {
         choice_attr->setType(uiCombobox);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_choice_attr_handle = AddAttr(choice_attr);
    // Create and configure the choice / combo-box selection
    UIChoice *radix_choice = new UIChoice();
    radix_choice->setName("Bus Radix");
    int num_radix_choices = PatternLV::GetNumRadixNames();
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: GetNumRadixNames() = %d", GetName().c_str(), num_radix_choices);
    for (int nn = 0; nn < num_radix_choices; ++nn) {
        TR_DEBUG3(EV_SID_SPARE1, BIT_12, 0, "    %s: GetRadixNameByIndex(%d) = %s", GetName().c_str(), nn, PatternLV::GetRadixNameByIndex(nn));
        radix_choice->addChoice(PatternLV::GetRadixNameByIndex(nn));
    }
    // Add an choice to dictionary
    m_radix_choice_handle = AddChoice(radix_choice);
    
    // Add an attrs to dictionary
    UIAttr *readonly_attr = new UIAttr();
    if (readonly_attr != NULL)
    {
        readonly_attr->setType(uiReadOnly);
    }
    m_readonly_attr_handle = AddAttr(readonly_attr); 
}

BusTableServant::~BusTableServant ()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "BusTableServant::~BusTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_choice_attr_handle = -1;
    m_radix_choice_handle = -1;
}

int BusTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return (num_rows);
    // Add number of Buses
    num_rows += pinSupDataPtr->GetNumBuses();
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "Exit  BusTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

int BusTableServant::GetNumberCols() const
{
    // Return 4, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : Bus Name
    // Column 2 : Bus Pins
    // Column 3 : Bus Radix
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "Enter/Exit BusTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 4);
    return (4);
}

// initialize command with args
void BusTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "BusTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Exit  BusTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void BusTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_12, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
	      if ( row == 0 && col == 0 && (gen_patlv_ptr->GetPatternSize() > 0))  //signal intent to have this sheet be readonly
                  SetTableCellAttr(row, col, m_readonly_attr_handle);
              else
                  SetTableCellAttr(row, col, m_header_attr_handle );

                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Name");
                    SetTableCellString(row, col, "Name");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
                if (col == 3) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Radix");
                    SetTableCellString(row, col, "Radix");
                }
            }
            else if (col == 1) {
                const char* bus_name = pinSupDataPtr->GetBusName(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (bus_name != NULL) ? bus_name : "");
                SetTableCellString(row, col, (bus_name != NULL) ? bus_name : "");
            }
            else if (col == 2) {
                const char* bus_pins = pinSupDataPtr->GetBusPins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (bus_pins != NULL) ? bus_pins : "");
                SetTableCellString(row, col, (bus_pins != NULL) ? bus_pins : "");
            }
            else if (col == 3) {
                int bus_radix = pinSupDataPtr->GetBusRadix(row - 1);
                char bus_radix_string[128];
                sprintf(bus_radix_string, "%s", PatternLV::GetRadixNameByValue(bus_radix));
                if (PatternLV::GetRadixValueByName(bus_radix_string) == 0) {
                    bus_radix_string[0] = '\0';
                }
                TR_DEBUG5(EV_SID_SPARE1, BIT_12, 0, "    %s: SetTableCellString(%d, %d, %d = %s)", GetName().c_str(), row, col, bus_radix, bus_radix_string);
                SetTableCellString(row, col, bus_radix_string);
                SetTableCellAttr(row, col, m_choice_attr_handle);
                SetTableCellCombo(row, col, m_radix_choice_handle);
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Exit  BusTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void BusTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        bool lPinSupDataNeedsResync = false;
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            // Submit the Bus change data to pattern
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_12, 0, "    %s: pinSupDataPtr->SetBusNameIncremental(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
		if (cstr.empty())  // empty string == delete bus name 149542
		  pinSupDataPtr->DeleteBus(xrow - 1);
 		else
		  {
		  pinSupDataPtr->SetBusNameIncremental(xrow - 1, cstr.c_str());
		    pinSupDataPtr->SetBusRadixIncremental(xrow - 1,  1 );  // 151301 add default ASCII radix instead of no radix
		  }
                lPinSupDataNeedsResync = true;
            }
            else if (ycol == 2) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_12, 0, "    %s: pinSupDataPtr->SetBusPinsIncremental(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidatePins(cstr.c_str());
                pinSupDataPtr->SetBusPinsIncremental(xrow - 1, cstr.c_str());
                lPinSupDataNeedsResync = true;
            }
            else if (ycol == 3) {
                TR_DEBUG4(EV_SID_SPARE1, BIT_12, 0, "    %s: pinSupDataPtr->SetBusRadixIncremental(%d, %s = %d)", GetName().c_str(), xrow - 1, cstr.c_str(), PatternLV::GetRadixValueByName(cstr.c_str()));
                ValidateRadixTypeName(cstr.c_str());
                pinSupDataPtr->SetBusRadixIncremental(xrow - 1, PatternLV::GetRadixValueByName(cstr.c_str()));
                lPinSupDataNeedsResync = true;
            }
        }
        if (lPinSupDataNeedsResync == true) {
            pinSupDataPtr->ResyncPinListData(domain_index);
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Exit  BusTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void BusTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_12, 0, "Enter BusTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2);

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    bool status = true;
    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: pinSupDataPtr->DeleteBus(%d)", GetName().c_str(), row1-1);
        status = pinSupDataPtr->DeleteBus(row1-1);
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_12, 0, "    %s: pinSupDataPtr->DeleteBus(%d)", GetName().c_str(), row_index-1);
            status = pinSupDataPtr->DeleteBus(row_index-1);
            if (status == false) break;
        }
    }
    if (status == true) {
        pinSupDataPtr->ResyncPinListData(domain_index);
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_12, 0, "Exit BusTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void BusTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "BusTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tBusTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
    fprintf(stderr, "\tm_choice_attr_handle = %d\n", m_choice_attr_handle);
    fprintf(stderr, "\tm_radix_choice_handle = %d\n", m_radix_choice_handle);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinratio.table"
RatioTableServant::RatioTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "RatioTableServant::RatioTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.pinratio.table, Read, GenericAccess.pattern.pinreport.table, Reload, GenericAccess.pattern.patedit.table"); // 149542

    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
}

RatioTableServant::~RatioTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "RatioTableServant::~RatioTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
}

// return number of rows (include the header row, if present)
int RatioTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return (num_rows);
    // Add number of Ratio
    num_rows += pinSupDataPtr->GetNumDataRatios();
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "Exit  RatioTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int RatioTableServant::GetNumberCols() const
{
    // Return 3, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : Data Ratio
    // Column 2 : Ratio Pins
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "Enter/Exit RatioTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 3);
    return (3);
}
 
// initialize command with args
void RatioTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle( view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "RatioTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Exit RatioTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void RatioTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_13, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_13, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Data Ratio");
                    SetTableCellString(row, col, "Data Ratio");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_13, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
            }
            else if (col == 1) {
                int data_ratio = pinSupDataPtr->GetDataRatioValue(row - 1);
                char data_ratio_string[128];
                sprintf(data_ratio_string, "%d", data_ratio);
                TR_DEBUG4(EV_SID_SPARE1, BIT_13, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, data_ratio_string);
                SetTableCellString(row, col, data_ratio_string);
            }
            else if (col == 2) {
                const char* ratio_pins = pinSupDataPtr->GetDataRatioPins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_13, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (ratio_pins != NULL) ? ratio_pins : "");
                SetTableCellString(row, col, (ratio_pins != NULL) ? ratio_pins : "");
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Exit  RatioTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void RatioTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        bool lPinSupDataNeedsResync = false;
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_13, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            // Submit the Ratio change data to pattern
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_13, 0, "    %s: pinSupDataPtr->SetDataRatioValue(%d, %s)", GetName().c_str(), xrow - 1, atoi(cstr.c_str()));
                ValidateRatio(cstr.c_str());
		if ( cstr.empty() ) // empty == delete 149542
		  pinSupDataPtr->DeleteDataRatio(xrow - 1);
		else
		  pinSupDataPtr->SetDataRatioValue(xrow - 1, atoi(cstr.c_str()));
                lPinSupDataNeedsResync = true;
            }
            else if (ycol == 2) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_13, 0, "    %s: pinSupDataPtr->SetDataRatioPins(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidatePins(cstr.c_str());
                pinSupDataPtr->SetDataRatioPins(xrow - 1, cstr.c_str());
                lPinSupDataNeedsResync = true;
            }
        }
        if (lPinSupDataNeedsResync == true) {
            pinSupDataPtr->ResyncPerPinData();
            pinSupDataPtr->ResyncPinListData(domain_index);
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Exit  RatioTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void RatioTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_13, 0, "Enter RatioTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2);

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    bool status = true;
    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: pinSupDataPtr->DeleteDataRatio(%d)", GetName().c_str(), row1-1);
        status = pinSupDataPtr->DeleteDataRatio(row1-1);
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_13, 0, "    %s: pinSupDataPtr->DeleteDataRatio(%d)", GetName().c_str(), row_index-1);
            status = pinSupDataPtr->DeleteDataRatio(row_index-1);
            if (status == false) break;
        }
    }
    if (status == true) {
        pinSupDataPtr->ResyncPerPinData();
        pinSupDataPtr->ResyncPinListData(domain_index);
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_13, 0, "Exit RatioTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void RatioTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "RatioTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tRatioTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static void Bool2dVecDebugDump(const char* message, const Bool2dVec& b2dvec)
{
    std::cout << "Bool2dVecDebugDump - Message: " << message << std::endl;
    int num_rows = b2dvec.size();
    std::cout << "NumRows = " << num_rows << std::endl;
    for (int row = 0; row < num_rows; row++) {
        const BoolVec &b1dvec = b2dvec[row];
        std::cout << "Row [" << row << "].size = " << b1dvec.size() << ", Data = ";
        for (int col = 0; col < b1dvec.size(); col++) {
            std::cout << b1dvec[col] << ", ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

static void IntVecDebugDump(const char* message, const IntVec& intvec)
{
    std::cout << "IntVecDebugDump - Message: " << message << std::endl;
    int vec_size = intvec.size();
    std::cout << "Size = " << vec_size << std::endl;
    std::cout << "    [ ";
    for (int ii = 0; ii < vec_size; ++ii) {
        std::cout << intvec[ii] << ", ";
        if ((ii % 16) == 15) {
            std::cout << std::endl << "      ";
        }
    }
    std::cout << " ]" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinreport.table"
ReportTableServant::ReportTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1),
    m_readonly_attr_handle(-1),
    m_num_lv_pins(0),
    m_largest_lv_pin(-1),
    m_lv_pins_array(),
    m_ratio_array(),
    m_start_digital_type_column(-1),
    m_stop_digital_type_column(-1),
    m_unique_digital_type_array(),
    m_digital_type_2d_usage_array(),
    m_start_subsetpins_column(-1),
    m_stop_subsetpins_column(-1),
    m_subsetpins_2d_usage_array(),
    m_start_bus_column(-1),
    m_stop_bus_column(-1),
    m_bus_2d_usage_array()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "ReportTableServant::ReportTableServant(name = %s)", GetName().c_str());
    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *readonly_attr = new UIAttr();
    if (readonly_attr != NULL) {
        readonly_attr->setType(uiReadOnly ); 
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_readonly_attr_handle = AddAttr(readonly_attr);
}

ReportTableServant::~ReportTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "ReportTableServant::~ReportTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_readonly_attr_handle = -1;
    m_num_lv_pins = 0;
    m_largest_lv_pin = -1;
    m_lv_pins_array.clear(),
    m_ratio_array.clear();
    m_start_digital_type_column = -1;
    m_stop_digital_type_column = -1;
    m_unique_digital_type_array.clear();
    m_digital_type_2d_usage_array.clear();
    m_start_subsetpins_column = -1;
    m_stop_subsetpins_column = -1;
    m_subsetpins_2d_usage_array.clear();
    m_start_bus_column = -1;
    m_stop_bus_column = -1;
    m_bus_2d_usage_array.clear();
}

int ReportTableServant::GetNumPins() const
{
    return (m_num_lv_pins);
}

int ReportTableServant::GetLargestPin() const
{
    return (m_largest_lv_pin);
}

int ReportTableServant::GetStartDigitalTypeCol() const
{
    return (m_start_digital_type_column);
}

int ReportTableServant::GetStopDigitalTypeCol() const
{
    return (m_stop_digital_type_column);
}

int ReportTableServant::GetStartSubsetPinsCol() const
{
    return (m_start_subsetpins_column);
}

int ReportTableServant::GetStopSubsetPinsCol() const
{
    return (m_stop_subsetpins_column);
}

int ReportTableServant::GetStartBusCol() const
{
    return (m_start_bus_column);
}

int ReportTableServant::GetStopBusCol() const
{
    return (m_stop_bus_column);
}

int ReportTableServant::GetLVPin(int pin_index) const
{
    int pgid = -1;
    if ((pin_index >= 0) && (pin_index < m_lv_pins_array.size())) {
        pgid = m_lv_pins_array[pin_index];
    }
    return (pgid);
}

int ReportTableServant::GetRatio(int pin_index) const
{
    int ratio = 1;
    if ((pin_index >= 0) && (pin_index < m_ratio_array.size())) {
        ratio = m_ratio_array[pin_index];
    }
    return (ratio);
}

bool ReportTableServant::GetDigitalTypeUsage(int index, int pin_index)
{
    bool usage = false;
    if ((index >= 0) && (index < m_digital_type_2d_usage_array.size())) {
        BoolVec &DigitalTypeUsageArray = m_digital_type_2d_usage_array[index];
        if ((pin_index >= 0) && (pin_index < DigitalTypeUsageArray.size())) {
            usage = DigitalTypeUsageArray[pin_index];
        }
    }
    return (usage);
}

bool ReportTableServant::GetSubsetPinUsage(int index, int pin_index)
{
    bool usage = false;
    if ((index >= 0) && (index < m_subsetpins_2d_usage_array.size())) {
        BoolVec &SubPinsCache = m_subsetpins_2d_usage_array[index];
        if ((pin_index >= 0) && (pin_index < SubPinsCache.size())) {
            usage = SubPinsCache[pin_index];
        }
    }
    return (usage);
}

bool ReportTableServant::GetBusUsage(int index, int pin_index)
{
    bool usage = false;
    if ((index >= 0) && (index < m_bus_2d_usage_array.size())) {
        BoolVec &BusCache = m_bus_2d_usage_array[index];
        if ((pin_index >= 0) && (pin_index < BusCache.size())) {
            usage = BusCache[pin_index];
        }
    }
    return (usage);
}

void ReportTableServant::UpdateAllCache()
{
    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    // Do the initialization of the cache
    // Step 1: Build the pins array
    UpdatePinsCache(pinSupDataPtr);
    // Step 2: Build the ratio array
    UpdateRatioCache(pinSupDataPtr);
    // Step 3: Update for number of unique digital types
    UpdateDigitalTypesCache(pinSupDataPtr);
    // Step 4: Update for number of SubsetPins
    UpdateSubsetPinsCache(pinSupDataPtr);
    // Step 5: Update for number of Buses
    UpdateBusCache(pinSupDataPtr);
}

void ReportTableServant::UpdatePinsCache(const EVP_PinSupportData* pinSupDataPtr)
{
    m_num_lv_pins = 0;
    m_largest_lv_pin = -1;
    m_lv_pins_array.clear();
    if (pinSupDataPtr != NULL) {
        const char* def_pinlist = pinSupDataPtr->GetDefaultPinList();
        ConvertPinListToPins(def_pinlist, m_lv_pins_array);
        m_num_lv_pins = m_lv_pins_array.size();
        TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "    PinList: \"%s\" contains %d pins", EV_NS(def_pinlist), m_num_lv_pins);
        m_largest_lv_pin = -1; // Could also be done using *(std::max_element(m_lv_pins_array.begin(), m_lv_pins_array.end()));
        for (IntVecConstIter it = m_lv_pins_array.begin(); it != m_lv_pins_array.end(); ++it) {
            int pin_pgid = (*it);
            TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "        %d (%s)", pin_pgid, EV_Pgid(pin_pgid).GetName());
            if (m_largest_lv_pin == -1) {
                m_largest_lv_pin = pin_pgid;
            }
            else if (m_largest_lv_pin < pin_pgid) {
                m_largest_lv_pin = pin_pgid;
            }
        }
    }
}

void ReportTableServant::UpdateRatioCache(const EVP_PinSupportData* pinSupDataPtr)
{
    m_ratio_array.clear();
    if (pinSupDataPtr != NULL) {
        int num_ratios = pinSupDataPtr->GetNumDataRatios();
        TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "    NumDataRatios(): %d", num_ratios);
        m_ratio_array.resize(GetLargestPin() + 1, 1); // Default to have have ratio of 1
        for (int ratio_index = 0; ratio_index < num_ratios; ++ratio_index) {
            int data_ratio = pinSupDataPtr->GetDataRatioValue(ratio_index);
            TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "    [%d] data_ratio: %d", ratio_index, data_ratio);
            if (data_ratio != 1) {
                const char* ratio_pin_list = pinSupDataPtr->GetDataRatioPins(ratio_index);
                TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "        ratio_pin_list: %s", ratio_pin_list);
                IntVec ratio_pins;
                ConvertPinListToPins(ratio_pin_list, ratio_pins);
                for (IntVecConstIter it = ratio_pins.begin(); it != ratio_pins.end(); ++it) {
                    m_ratio_array[*it] = data_ratio;
                    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "            m_ratio_array[%d] = %d", *it, data_ratio);
                }
            }
        }
    }
}

void ReportTableServant::UpdateDigitalTypesCache(const EVP_PinSupportData* pinSupDataPtr)
{
    m_unique_digital_type_array.clear();
    m_digital_type_2d_usage_array.clear();
    if (pinSupDataPtr != NULL) {
        int num_pin_usage_rows = pinSupDataPtr->GetNumPinUsages();
        TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "    NumPinUsages(): %d", num_pin_usage_rows);
        for (int pur_index = 0; pur_index < num_pin_usage_rows; ++pur_index) {
            const char* pin_usage_type = pinSupDataPtr->GetPinUsageDigitalType(pur_index);
            if (pin_usage_type != NULL) {
                int unique_digital_type_index = -1;
                StdStringVecConstIter scit = find(m_unique_digital_type_array.begin(), m_unique_digital_type_array.end(), pin_usage_type);
                if (scit == m_unique_digital_type_array.end()) {
                    // new digital type
                    m_unique_digital_type_array.push_back(pin_usage_type); // add the new digital_type
                    BoolVec NewBoolVec(GetLargestPin() + 1, false);
                    m_digital_type_2d_usage_array.push_back(NewBoolVec);
                    unique_digital_type_index = m_digital_type_2d_usage_array.size() - 1;
                    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "      New DigitalType: %s added at %d", pin_usage_type, unique_digital_type_index);
                }
                else {
                    // existing digital type
                    unique_digital_type_index = scit - m_unique_digital_type_array.begin();
                    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "      Existing DigitalType: %s found at %d", pin_usage_type, unique_digital_type_index);
                }
                // Update the DigitalTypeUsage array with Pins information
                BoolVec &DigitalTypeUsageArray = m_digital_type_2d_usage_array[unique_digital_type_index];
                const char* pin_usage_pins = pinSupDataPtr->GetPinUsagePins(pur_index);
                IntVec usage_pgids;
                ConvertPinListToPins(pin_usage_pins, usage_pgids);
                for (IntVecConstIter it = usage_pgids.begin(); it != usage_pgids.end(); ++it) {
                    DigitalTypeUsageArray[*it] = true;
                    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "            DigitalTypeUsageArray[%d] = true", *it);
                }
            }
            if (TR_DEBUG(EV_SID_SPARE1, BIT_16, 0)) {
                Bool2dVecDebugDump(">>UpdateDigitalTypesCache<<", m_digital_type_2d_usage_array);
            }
        }
    }
    m_start_digital_type_column = 3;
    m_stop_digital_type_column = m_start_digital_type_column + m_unique_digital_type_array.size();
}

void ReportTableServant::UpdateSubsetPinsCache(const EVP_PinSupportData* pinSupDataPtr)
{
    m_subsetpins_2d_usage_array.clear();
    if (pinSupDataPtr != NULL) {
        // Add number of subset pins (as they are shown in unique column each)
        int num_subsetpins_rows = pinSupDataPtr->GetNumSubsetPins();
        TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "    NumSubsetPins(): %d", num_subsetpins_rows);
        m_subsetpins_2d_usage_array.resize(num_subsetpins_rows);
        for (int ssp_index = 0; ssp_index < num_subsetpins_rows; ++ssp_index) {
            const char* subset_pin_list = pinSupDataPtr->GetSubsetPinPins(ssp_index);
            IntVec subset_pins;
            ConvertPinListToPins(subset_pin_list, subset_pins);
            TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "        Updating SubSetPins at index %d", ssp_index);
            BoolVec &SubPinsCache = m_subsetpins_2d_usage_array[ssp_index];
            SubPinsCache.resize(GetLargestPin() + 1, false);
            for (IntVecConstIter it = subset_pins.begin(); it != subset_pins.end(); ++it) {
                SubPinsCache[*it] = true;
                TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "            SubPinsCache[%d] = true", *it);
            }
            if (TR_DEBUG(EV_SID_SPARE1, BIT_17, 0)) {
                Bool2dVecDebugDump(">>UpdateSubsetPinsCache<<", m_subsetpins_2d_usage_array);
            }
        }
    }
    m_start_subsetpins_column = GetStopDigitalTypeCol();
    m_stop_subsetpins_column = m_start_subsetpins_column + m_subsetpins_2d_usage_array.size();
}

void ReportTableServant::UpdateBusCache(const EVP_PinSupportData* pinSupDataPtr)
{
    m_bus_2d_usage_array.clear();
    if (pinSupDataPtr != NULL) {
        // Add number of buses (as they are shown in unique column each)
        int num_buses = pinSupDataPtr->GetNumBuses();
        TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "    NumBuses(): %d", num_buses);
        m_bus_2d_usage_array.resize(num_buses);
        for (int bus_index = 0; bus_index < num_buses; ++bus_index) {
            const char* bus_pin_list = pinSupDataPtr->GetBusPins(bus_index);
            IntVec bus_pins;
            ConvertPinListToPins(bus_pin_list, bus_pins);
            if (TR_DEBUG(EV_SID_SPARE1, BIT_14, 0)) {
                std::string pgid_buffer;
                for (IntVecConstIter it = bus_pins.begin(); it != bus_pins.end(); ++it) {
                    char pin_string[80];
                    sprintf(pin_string, "%d, ", *it);
                    pgid_buffer += pin_string;
                }
                TR_DEBUG3(EV_SID_SPARE1, BIT_14, 0, "    [%d] bus_pin_list: %s, Pgid: %s", bus_index, bus_pin_list, pgid_buffer.c_str());
            }
            TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "        Updating BusCache at index %d", bus_index);
            BoolVec &BusCache = m_bus_2d_usage_array[bus_index];
            BusCache.resize(GetLargestPin() + 1, false);
            for (IntVecConstIter it = bus_pins.begin(); it != bus_pins.end(); ++it) {
                BusCache[*it] = true;
                TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "            BusCache[%d] = true", *it);
            }
            if (TR_DEBUG(EV_SID_SPARE1, BIT_18, 0)) {
                Bool2dVecDebugDump(">>UpdateBusCache<<", m_bus_2d_usage_array);
            }
        }
    }
    m_start_bus_column = GetStopSubsetPinsCol();
    m_stop_bus_column = m_start_bus_column + m_bus_2d_usage_array.size();
}

// return number of rows (include the header row, if present)
int ReportTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Enter ReportTableServant::GetNumberRows(name = %s)", GetName().c_str());
    int num_rows = 1; // 1 for header
    // Add the number of pins
    num_rows += GetNumPins();
    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "Exit  ReportTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int ReportTableServant::GetNumberCols() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Enter ReportTableServant::GetNumberCols(name = %s)", GetName().c_str());
    int num_cols = 3; // 1 for header, 1 for pin names, 1 for ratio
    num_cols += (GetStopDigitalTypeCol() - GetStartDigitalTypeCol());
    num_cols += (GetStopSubsetPinsCol() - GetStartSubsetPinsCol());
    num_cols += (GetStopBusCol() - GetStartBusCol());
    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "Exit  ReportTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), num_cols);
    return (num_cols);
}

// initialize command with args
void ReportTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Enter ReportTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if( JSONInt(jsonobj, "view", &view) )  // view handle is needed to identify servants of the same type
      SetHandle(view);

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    SetTableAttr(m_readonly_attr_handle);

    // Update the domain index, before calling UpdateAllCache()
    int domain_index = 0;
    if (JSONInt(jsonobj, "domain", &domain_index))
	SetDomainIndex(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);

    // Update various caches of ReportTableServant
    UpdateAllCache();

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Exit  ReportTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void ReportTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Enter ReportTableServant::CommandRead(name = %s)", GetName().c_str());
    // UDIG, HELP: Pending
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_14, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_14, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pin Name");
                    SetTableCellString(row, col, "Pin Name");
                }
                else if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Ratio");
                    SetTableCellString(row, col, "Ratio");
                }
                else if ((col >= GetStartDigitalTypeCol()) && (col < GetStopDigitalTypeCol())) {
                    const char* digital_type_name = m_unique_digital_type_array[col - GetStartDigitalTypeCol()].c_str();
                    TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (digital_type_name != NULL) ? digital_type_name : "");
                    SetTableCellString(row, col, (digital_type_name != NULL) ? digital_type_name : "");
                }
                else if ((col >= GetStartSubsetPinsCol()) && (col < GetStopSubsetPinsCol())) {
                    const char* subset_pins_name = pinSupDataPtr->GetSubsetPinName(col - GetStartSubsetPinsCol());
                    TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (subset_pins_name != NULL) ? subset_pins_name : "");
                    SetTableCellString(row, col, (subset_pins_name != NULL) ? subset_pins_name : "");
                }
                else if ((col >= GetStartBusCol()) && (col < GetStopBusCol())) {
                    const char* bus_name = pinSupDataPtr->GetBusName(col - GetStartBusCol());
                    TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (bus_name != NULL) ? bus_name : "");
                    SetTableCellString(row, col, (bus_name != NULL) ? bus_name : "");
                }
            }
            else if (col == 1) { // pin name
                const char* pin_name = EV_Pgid(GetLVPin(row - 1)).GetName();
                TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (pin_name != NULL) ? pin_name : "");
                SetTableCellString(row, col, (pin_name != NULL) ? pin_name : "");
            }
            else if (col == 2) { // ratio
                int pin_ratio = GetRatio(GetLVPin(row - 1)); // pinSupDataPtr->GetPinDataRatio(row_pgid);
                char data_ratio_string[128];
                sprintf(data_ratio_string, "%d", pin_ratio);
                TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, data_ratio_string);
                SetTableCellString(row, col, data_ratio_string);
            }
            else if ((col >= GetStartDigitalTypeCol()) && (col < GetStopDigitalTypeCol())) { // DigitalType
                bool digital_type_usage = GetDigitalTypeUsage(col - GetStartDigitalTypeCol(), GetLVPin(row - 1));
                TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (digital_type_usage == true) ? "X" : "");
                SetTableCellString(row, col, (digital_type_usage == true) ? "X" : "");
            }
            else if ((col >= GetStartSubsetPinsCol()) && (col < GetStopSubsetPinsCol())) {
                bool subsetpin_usage = GetSubsetPinUsage(col - GetStartSubsetPinsCol(), GetLVPin(row - 1));
                TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (subsetpin_usage == true) ? "X" : "");
                SetTableCellString(row, col, (subsetpin_usage == true) ? "X" : "");
            }
            else if ((col >= GetStartBusCol()) && (col < GetStopBusCol())) {
                bool bus_usage = GetBusUsage(col - GetStartBusCol(), GetLVPin(row - 1));
                TR_DEBUG4(EV_SID_SPARE1, BIT_14, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (bus_usage == true) ? "X" : "");
                SetTableCellString(row, col, (bus_usage == true) ? "X" : "");
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Exit  ReportTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void ReportTableServant::CommandUpdate(const json::Object& /* jsonobj */)
{
    // This should not be called, since the table is read-only
    TR_DEBUG1(EV_SID_SPARE1, BIT_14, 0, "Enter/Exit ReportTableServant::CommandUpdate(name = %s), WARNING: Unknown event", GetName().c_str());
}

// report contents
void ReportTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "ReportTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tReportTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
    fprintf(stderr, "\tm_readonly_attr_handle = %d\n", m_readonly_attr_handle);

    fprintf(stderr, "\tm_largest_lv_pin = %d\n", m_largest_lv_pin);
    fprintf(stderr, "\tm_num_lv_pins = %d\n", m_num_lv_pins);
    for (int pin_index = 0; pin_index < m_num_lv_pins; ++pin_index) {
        int pin_pgid = GetLVPin(pin_index);
        fprintf(stderr, "\t    [%d]: %d (Name: %s), Ratio: %d\n", pin_index, pin_pgid, EV_Pgid(pin_pgid).GetName(), GetRatio(pin_pgid));
    }
    IntVecDebugDump("m_lv_pins_array:", m_lv_pins_array);
    IntVecDebugDump("m_ratio_array:", m_ratio_array);

    fprintf(stderr, "\tm_start_digital_type_column = %d\n", m_start_digital_type_column);
    fprintf(stderr, "\tm_stop_digital_type_column = %d\n", m_stop_digital_type_column);
    for (int type_index = 0; type_index < m_unique_digital_type_array.size(); ++type_index) {
        const char* digital_type_name = m_unique_digital_type_array[type_index].c_str();
        fprintf(stderr, "\t    [%d]: %s\n", type_index, m_unique_digital_type_array[type_index].c_str());
    }
    Bool2dVecDebugDump("m_digital_type_2d_usage_array:", m_digital_type_2d_usage_array);

    fprintf(stderr, "\tm_start_subsetpins_column = %d\n", m_start_subsetpins_column);
    fprintf(stderr, "\tm_stop_subsetpins_column = %d\n", m_stop_subsetpins_column);
    Bool2dVecDebugDump("m_subsetpins_2d_usage_array:", m_subsetpins_2d_usage_array);

    fprintf(stderr, "\tm_start_bus_column = %d\n", m_start_bus_column);
    fprintf(stderr, "\tm_stop_bus_column = %d\n", m_stop_bus_column);
    Bool2dVecDebugDump("m_bus_2d_usage_array:", m_bus_2d_usage_array);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinsubset.table"
SubsetTableServant::SubsetTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "SubsetTableServant::SubsetTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.pinsubset.table, Read, GenericAccess.pattern.pinreport.table, Reload, GenericAccess.pattern.patedit.table"); // 149542
    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
} 

SubsetTableServant::~SubsetTableServant ()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "SubsetTableServant::~SubsetTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
}

// return number of rows (include the header row, if present)
int SubsetTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return (num_rows);
    // Add number of SubsetPins
    num_rows += pinSupDataPtr->GetNumSubsetPins();
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "Exit  SubsetTableServant::GetNumberRows(name = %s)", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int SubsetTableServant::GetNumberCols() const
{
    // Return 3, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : SubsetPins Name
    // Column 2 : SubsetPins Pins
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "Enter/Exit SubsetTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 3);
    return (3);
}

// initialize command with args
void SubsetTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "SubsetTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Exit  SubsetTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void SubsetTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_11, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_11, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Name");
                    SetTableCellString(row, col, "Name");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_11, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
            }
            else if (col == 1) {
                const char* subsetpins_name = pinSupDataPtr->GetSubsetPinName(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_11, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (subsetpins_name != NULL) ? subsetpins_name : "");
                SetTableCellString(row, col, (subsetpins_name != NULL) ? subsetpins_name : "");
            }
            else if (col == 2) {
                const char* subsetpins_pins = pinSupDataPtr->GetSubsetPinPins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_11, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (subsetpins_pins != NULL) ? subsetpins_pins : "");
                SetTableCellString(row, col, (subsetpins_pins != NULL) ? subsetpins_pins : "");
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Exit  SubsetTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void SubsetTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        bool lPinSupDataNeedsResync = false;
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_11, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            // Submit the SubsetPins change data to pattern
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_11, 0, "    %s: pinSupDataPtr->SetSubsetPinName(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
		if ( cstr.empty() ) // empty == delete 149542
		  pinSupDataPtr->DeleteSubsetPin(xrow - 1);
		else
		  pinSupDataPtr->SetSubsetPinName(xrow - 1, cstr.c_str());
                lPinSupDataNeedsResync = true;
            }
            else if (ycol == 2) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_11, 0, "    %s: pinSupDataPtr->SetSubsetPinPins(%d, %s)", GetName().c_str(), xrow - 1, cstr.c_str());
                ValidatePins(cstr.c_str());
                pinSupDataPtr->SetSubsetPinPins(xrow - 1, cstr.c_str());
                lPinSupDataNeedsResync = true;
            }
        }
        if (lPinSupDataNeedsResync == true) {
            pinSupDataPtr->ResyncPinListData(domain_index);
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Exit  SubsetTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void SubsetTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_11, 0, "Enter SubsetTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2);

    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    bool status = true;
    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: pinSupDataPtr->DeleteSubsetPin(%d)", GetName().c_str(), row1-1);
        status = pinSupDataPtr->DeleteSubsetPin(row1-1);
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_11, 0, "    %s: pinSupDataPtr->DeleteSubsetPin(%d)", GetName().c_str(), row_index-1);
            status = pinSupDataPtr->DeleteSubsetPin(row_index-1);
            if (status == false) break;
        }
    }
    if (status == true) {
        pinSupDataPtr->ResyncPinListData(domain_index);
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_11, 0, "Exit SubsetTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void SubsetTableServant::DebugDump(const std::string &str) const
{
    fprintf(stderr, "SubsetTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tSubsetTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.pinusage.table"
UsageTableServant::UsageTableServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant (obj, name),
    m_header_attr_handle(-1),
    m_choice_attr_handle(-1),
    m_digital_type_choice_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "UsageTableServant::UsageTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.pinusage.table, Read,GenericAccess.pattern.pinreport.table"); // 149542
    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *choice_attr = new UIAttr();
    if ( choice_attr != NULL) {
         choice_attr->setType(uiCombobox);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_choice_attr_handle = AddAttr(choice_attr);
    // Create and configure the choice / combo-box selection
    UIChoice *digital_type_choice = new UIChoice();
    digital_type_choice->setName("Digital Types");
    EVD_SymbolLookup& digital_ids = EV_CURTP->Stage2()->GetDigitalIdLookup();
    int num_digital_type_choices = digital_ids.IndexAllocated();
    for (int nn = 0; nn < num_digital_type_choices; ++nn) {
        EVP_DigitalId digital_id(nn);
        const char* idName = digital_id.GetName();
        if (idName != NULL) {
            digital_type_choice->addChoice(idName);
        }
    }
    // Add an choice to dictionary
    m_digital_type_choice_handle = AddChoice(digital_type_choice);
} 

UsageTableServant::~UsageTableServant () 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "UsageTableServant::~UsageTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_choice_attr_handle = -1;
    m_digital_type_choice_handle = -1;
}

// return number of rows (include the header row, if present)
int UsageTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Enter UsageTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return (num_rows);
    // Add number of Ratio
    num_rows += pinSupDataPtr->GetNumPinUsages();
    TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "Exit  UsageTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int UsageTableServant::GetNumberCols() const
{
    // Return 4, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : Digital Type
    // Column 2 : Pins
    // Column 3 : Attributes
    TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "Enter/Exit UsageTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 4);
    return (4);
}

// initialize command with args
void UsageTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Enter UsageTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "UsageTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // these two calls will crash, uncomment to debug it
    // SetTableColAttr(1, m_choice_attr_handle);
    // SetTableColCombo(1, m_digital_type_choice_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Exit  UsageTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void UsageTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Enter UsageTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_10, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->GetPinSupportData();
    if (pinSupDataPtr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Digital Type");
                    SetTableCellString(row, col, "Digital Type");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Pins");
                    SetTableCellString(row, col, "Pins");
                }
                if (col == 3) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Attributes");
                    SetTableCellString(row, col, "Attributes");
                }
            }
            else if (col == 1) {
                const char* digital_type = pinSupDataPtr->GetPinUsageDigitalType(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (digital_type != NULL) ? digital_type : "");
                SetTableCellString(row, col, (digital_type != NULL) ? digital_type : "");
                SetTableCellAttr(row, col, m_choice_attr_handle);
                SetTableCellCombo(row, col, m_digital_type_choice_handle);
            }
            else if (col == 2) {
                const char* pin_usage_pins = pinSupDataPtr->GetPinUsagePins(row - 1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (pin_usage_pins != NULL) ? pin_usage_pins : "");
                SetTableCellString(row, col, (pin_usage_pins != NULL) ? pin_usage_pins : "");
            }
            else if (col == 3) {
                SetTableCellString(row, col, "");
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Exit  UsageTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void UsageTableServant::CommandUpdate(const json::Object& jsonobj)
{


    std::ostringstream ostrm;
    ostrm << "Modifying the PinUsage is not currently supported.";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
    return;
}

// delete command with args 148983
void UsageTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Enter UsageTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1, domain_index = 0;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    if (JSONInt(jsonobj, "domain", &tf))  // get target domain from message
        domain_index = tf;
    TR_DEBUG4(EV_SID_SPARE1, BIT_10, 0, "Enter UsageTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d, domain_index = %d", GetName().c_str(), row1, row2, domain_index);

    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_PinSupportData* pinSupDataPtr = gen_patlv_ptr->AllocatePinSupportData();
    if (pinSupDataPtr == NULL) return;

    bool status = true;
    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "    %s: pinSupDataPtr->DeletePinUsage(%d)", GetName().c_str(), row1-1);
        status = pinSupDataPtr->DeletePinUsage(row1-1);
        if (status == false) return;
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_10, 0, "    %s: pinSupDataPtr->DeletePinUsage(%d)", GetName().c_str(), row_index-1);
            status = pinSupDataPtr->DeletePinUsage(row_index-1);
            if (status == false) return;
        }
    }
    if (status == true) {
        pinSupDataPtr->ResyncPerPinData();
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_10, 0, "Exit UsageTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void UsageTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "UsageTableServant::DebugDump(%s) this=%p\n", str.c_str(), this );
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tUsageTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str() );
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
    fprintf(stderr, "\tm_choice_attr_handle = %d\n", m_choice_attr_handle);
    fprintf(stderr, "\tm_digital_type_choice_handle = %d\n", m_digital_type_choice_handle);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.scanbkg.table"
ScanBTableServant::ScanBTableServant(UnisonBlockBase *obj, const std::string &name) :
    PatternEditorServant (obj, name)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::ScanBTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.scanbkg.table, Reload, GenericAccess.pattern.patedit.table"); // 149542
}

ScanBTableServant::~ScanBTableServant() 
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::~ScanBTableServant(name = %s)", GetName().c_str());
    // Intentionally left blank
}

// return number of rows (include the header row, if present)
int ScanBTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Enter ScanBTableServant::GetNumberRows(name = %s)", GetName().c_str());
    int num_rows = 0;  
    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return num_rows;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return num_rows;
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return num_rows;
    num_rows = gen_patlv_ptr->GetNumBackgroundIds();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "Exit  ScanBTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// initialize command with args
void ScanBTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Enter ScanBTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

//     // Fill up the table with initial values
//     CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Exit  ScanBTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void ScanBTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Enter ScanBTableServant::CommandRead(name = %s)", GetName().c_str());

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): parentPatternBlockPtr = %X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): ti_pattern_ptr = %X", GetName().c_str(), ti_pattern_ptr);
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): gen_patlv_ptr = %X", GetName().c_str(), gen_patlv_ptr);
    if (gen_patlv_ptr == NULL) return;
    const EVP_ScanSupportData* scan_support = gen_patlv_ptr->GetScanSupportData();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): scan_support = %X", GetName().c_str(), scan_support);
    if (scan_support == NULL) return;

    readobj.Clear();  // clear it out for re-use, nen encode heading info
    readobj["command"] = json::String("Read");
    readobj["resource"] = json::String(GetName());
    readobj["view"] = json::Number(GetHandle());
    readobj["rows"] = json::Number(GetNumberRows());
    readobj["hdrs"] = json::Number(GetNumberHeaders());
    readobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
    readobj["domain"] = json::Number(GetDomainIndex());
    readobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id

    if (gen_patlv_ptr) {  // if there is no object, there will be no pattern section
        json::Object apat;  // the pattern container object,
        m_wrvec.Clear(); // remove old content
        readobj["pattern"] = apat; // get the description of what to read

        EV_HeaderId defSignalHeaderId = gen_patlv_ptr->GetDefaultHeaderId();
        std::string emptyStr, bgVectorId, vectorAliasStr;
	// Step 1: Add the user defined background vectors
        int num_bg_ids = gen_patlv_ptr->GetNumBackgroundIds();
        TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): num_bg_ids = %d", GetName().c_str(), num_bg_ids);
        for (int bgIdx = 0; bgIdx < num_bg_ids; ++bgIdx) {
            gen_patlv_ptr->GetBackgroundVectorId(bgIdx, bgVectorId);
            gen_patlv_ptr->GetBackgroundVectorAliases(bgIdx, vectorAliasStr);
	    // Step 1a. install barnicle for __Default__ name of 1st vector, change it to a user friendly "Default"
	    if (bgIdx == 0 ) bgVectorId = "Default";
            TR_DEBUG5(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandRead(%s): SetVec(%d, %d, \"%s\", %s, ...)",  GetName().c_str(), bgIdx, (int)defSignalHeaderId, bgVectorId.c_str(), vectorAliasStr.c_str());
            SetVec(bgIdx, (int)defSignalHeaderId, bgVectorId, vectorAliasStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr, emptyStr);
        }
        apat["vecters"] = m_wrvec;
        readobj["pattern"] = apat;
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Exit  ScanBTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void ScanBTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Enter ScanBTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate(%s): parentPatternBlockPtr = %X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate(%s): ti_pattern_ptr = %X", GetName().c_str(), ti_pattern_ptr);
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate(%s): gen_patlv_ptr = %X", GetName().c_str(), gen_patlv_ptr);
    if (gen_patlv_ptr == NULL) return;

    json::Object apat;
    if ( JSONObject( jsonobj, "pattern", apat) )  // open the pattern container
    {
        // changed class to a pattereditorservant, use vector api...
        if (JSONArray ( apat, "vecters", m_rdvec ) )
        {
            TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0,
                      "    ScanBTableServant::CommandUpdate() there are %d vectors to update, utid=%d, uptn=%d, umax=%d",
                      QueryVecNum() /* , m_upd_id, m_upd_n, m_upd_max */ );

            int indx=0, shid=0, chg=0;
            std::string lbstr, vecstr, wftstr, ucdstr, dspstr, synstr, c1, c2, c3;

            for (int nn = 0; nn < QueryVecNum(); ++nn) {
                QueryVec(nn,     // which number in block
                         &indx,  // returned index
                         &shid,  // returned signal header id
                         lbstr,  // ptr to label string
                         vecstr, // ptr to vector string
                         wftstr, // ptr to wtfref string
                         ucdstr, // ptr to microinstruction string
                         dspstr, // ptr to dspref string
                         synstr, // ptr to syncref string
                         c1,     // ptr to comment string
                         c2,     // ptr to comment after string
                         c3,     // ptr to comment before string
                         &chg);  // return what fields changed

                //  test code
                //
                TR_DEBUG12(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate() vec[%d] = ^%d^%d^%s^%s^%s^%s^%s^%s^%s^%s^%s^", nn, indx, shid, lbstr.c_str(), vecstr.c_str(), wftstr.c_str(), ucdstr.c_str(), dspstr.c_str(), synstr.c_str(), c1.c_str(), c2.c_str(), c3.c_str());
                TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate() chg=0x%08x", chg);
 
		// User defined background ids are getting udpated
		if (chg & ( 1 <<  PTF_LABEL )) {
		  TR_DEBUG3(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate() SetBackgroundVectorId(%d, %s) chg=%d name" , indx - 1, vecstr.c_str(), chg);
		  if ( indx > 0 )  // barnicle for __Default__ name which can not be changed.
		  gen_patlv_ptr->SetBackgroundVectorId(indx, lbstr);
		}
		if (chg & ( 1 <<  PTF_VECTOR )) {
		  TR_DEBUG3(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate() SetBackgroundVectorAliases(%d, %s) chg=%d vector", indx - 1, vecstr.c_str(), chg);
		  gen_patlv_ptr->SetBackgroundVectorAliases(indx, vecstr);
		}
                
            } // for ( nn=0; ...)
        } // if (JSONArray ( apat, "vecters", m_rdvec ) )

        // add validate support
        json::Array aval;
        if ( JSONArray ( apat, "validate", aval ) )
        {
            clear_validation_results(); // clear the results object
            int hh=0, vv=0, ff=0, conv=0;
            std::string str;
            for (int nn = 0; nn < aval.Size(); ++nn) {
                const json::Object aaa = aval[nn];
                if ( JSONInt( aaa, "n", &conv ))  // "n" = myhandle number int
                    vv = conv;
                if ( JSONInt( aaa, "h", &conv ))  // "h" = headerid int
                    hh = conv;
                if ( JSONInt( aaa, "f", &conv ))  // "f" = field int
                    ff = conv;
                JSONString( aaa, "s", str);       //  "s" = check string
                TR_DEBUG5(EV_SID_SPARE1, BIT_8, 0, "    ScanBTableServant::CommandUpdate() validate[%d] %d,%d,%d,`%s`", nn, vv, hh, ff, str.c_str() );
                ValidateVec( vv, hh, (PTField)ff, str.c_str() ); // and the checks will be done
            }
            submit_validation_results(); // and the results are sent back to the tool
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_8, 0, "Exit  ScanBTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// report contents
void ScanBTableServant::DebugDump(const std::string& str) const
{
    fprintf ( stderr, "ScanBTableServant::DebugDump(%s) this=%p\n", str.c_str(), this );
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tScanBTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
}

void ScanBTableServant::ValidateVec ( int myhandle, int headerid, PTField field, const char *string ) // custom validate for background vectors
{
    TR_DEBUG4(EV_SID_SPARE1, BIT_8, 0, "Enter ::ValidateVec (%d,%d,%d,`%s`)",
  	     myhandle, headerid, (int)field, string?string:"NULL" );
 
    SharedMemory::lock shmLock;
    PatternLV* gen_patlv_ptr = NULL;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::ValidateVec(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr ) {
	EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
	TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::ValidateVec(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
	if (ti_pattern_ptr) {
	    int domain_index = GetDomainIndex();
	    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
	    gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
	    TR_DEBUG2(EV_SID_SPARE1, BIT_8, 0, "ScanBTableServant::ValidateVec(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
	}
    }

    std::string str(string);
    bool valid = false;
    if (gen_patlv_ptr != NULL) {
    switch ( field ) // validation is only needed for these items 
      {
      case PTF_LABEL: {       //  Vector names
	     valid = true;  // what sort of validation should be done???
          }
	break;
      case PTF_VECTOR: {       // 10 Vector Data field
             EV_HeaderId headerId(headerid);
             valid = gen_patlv_ptr->ValidateVectorAliases(headerId, str);
          }
	break;
      default : break;
      }
    }
   
    ValidateResults ((valid == false)?1:0 , myhandle, field, str.c_str(), -1 );
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.scanpins.table"
ScanPTableServant::ScanPTableServant(UnisonBlockBase* obj, const std::string &name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1),
    m_readonly_attr_handle(-1),  // 151701 magic cell support
    m_row_to_record_index(),
    m_row_to_sub_record_index()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "ScanPTableServant::ScanPTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.scanpins.table, Reload, GenericAccess.pattern.patedit.table"); // 149542
    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *readonly_attr = new UIAttr();  // 151701 magic cell support
    if (readonly_attr != NULL) {
        readonly_attr->setType(uiReadOnly); 
    }
    // Add an attrs to dictionary
    m_header_attr_handle = AddAttr(header_attr);
    m_readonly_attr_handle = AddAttr(readonly_attr);  // 151701 magic cell support
}

ScanPTableServant::~ScanPTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "ScanPTableServant::~ScanPTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_readonly_attr_handle = -1;  // 151701 magic cell support
    m_row_to_record_index.clear();
    m_row_to_sub_record_index.clear();
}

// Note: Return value includes the last magic row (along with per record sub-magic rows)
int ScanPTableServant::GetNumRecordRows() const
{
    // NOTE: Should be same as m_row_to_sub_record_index.size()
    return (m_row_to_record_index.size());
}

bool ScanPTableServant::GetRecordRowData(int row, int& record_index, int& sub_record_index) const
{
    bool status = false;
    record_index = -1;
    sub_record_index = -1;
    if ((row >= 0) && (row < GetNumRecordRows())) {
        status = true;
        record_index = m_row_to_record_index[row];
        sub_record_index = m_row_to_sub_record_index[row];
    }
    return (status);
}

void ScanPTableServant::UpdateAllCache()
{
    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_ScanSupportData* scan_support = gen_patlv_ptr->GetScanSupportData();
    // Do the initialization of the cache
    // Step 1: Build the row to record_index and sub_record_index lookup array
    UpdateRecordRowLookup(scan_support);
}

void ScanPTableServant::UpdateRecordRowLookup(const EVP_ScanSupportData* scan_support)
{
    m_row_to_record_index.clear();
    m_row_to_sub_record_index.clear();
    int num_scan_subset_records = 0;
    if (scan_support != NULL) {
        num_scan_subset_records = scan_support->GetNumScanSubsetRecords();
        TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "    num_scan_subset_records = %d", num_scan_subset_records);
        for (int rec_index = 0; rec_index < num_scan_subset_records; ++rec_index) {
            int num_scan_subset_pin_records = scan_support->GetNumScanSubsetPinRecords(rec_index);
            if (num_scan_subset_pin_records > 0) {
                for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
                    m_row_to_record_index.push_back(rec_index);
                    m_row_to_sub_record_index.push_back(sub_rec_index);
                    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "        m_row_to_record_index.push_back(%d), m_row_to_sub_record_index.push_back(%d)\n", rec_index, sub_rec_index);
                }
            }
            // Add additional sub-magic row for each record
            m_row_to_record_index.push_back(rec_index);
            m_row_to_sub_record_index.push_back(num_scan_subset_pin_records);
            TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "        Adding sub-magic row: m_row_to_record_index.push_back(%d), m_row_to_sub_record_index.push_back(%d)\n", rec_index, num_scan_subset_pin_records);
        }
    }
    // Add additional magic row for addition of new Scan SubsetPins
    m_row_to_record_index.push_back(num_scan_subset_records);
    m_row_to_sub_record_index.push_back(0);
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "        Adding magic row: m_row_to_record_index.push_back(%d), m_row_to_sub_record_index.push_back(%d)\n", num_scan_subset_records, 0);
}

// return number of rows (include the header row, if present)
int ScanPTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::GetNumberRows(name = %s)", GetName().c_str());
    int num_rows = 1; // 1 for header
    num_rows += (GetNumRecordRows() - 1);  // To remove the last magic row
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "Exit  ScanPTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int ScanPTableServant::GetNumberCols() const
{
    // Return 6, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : Name
    // Column 2 : Scan Pins
    // Column 3 : Length
    // Column 4 : Fill
    // Column 5 : Alias
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "Enter/Exit ScanPTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 6);
    return (6);
}

// initialize command with args
void ScanPTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // Update the domain index, before calling UpdateAllCache()
    int domain_index = 0;
    if (JSONInt(jsonobj, "domain", &domain_index))
	SetDomainIndex(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);

    // Update various caches of ScanPTableServant
    UpdateAllCache();

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Exit  ScanPTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void ScanPTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_7, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    const EVP_ScanSupportData* scan_support = gen_patlv_ptr->GetScanSupportData();

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();

    const int aoffset = 2;  // 151701 number of predefinded attrs
    UIAttr *span_attr = NULL;      // note: there will already be an attr[0], for the headers, and attr[1], so skip these indexes
    for (int row = 1; row < num_rows; ++row) { // make span attrs, num_row is over kill, but always correct, should be number of blocks
        span_attr = GetAttr(aoffset + (row - 1));  // get attr by index
        if (span_attr == NULL) {  // not there, add it to database
            span_attr = new UIAttr();  // make a new one
            if (span_attr != NULL) {
                span_attr->setType(uiUser1); // app specific attr type
                span_attr->setSpan(row);     // make the span number
            }
            // Add an attr to dictionary, well use the handle later
            AddAttr(span_attr);
        }
        else {
            span_attr->setType(uiUser1); // app specific attr type
            span_attr->setSpan(row);     // remake the span number
      }
    }

    vector <int> index_maxes;  // 151701 we need to do this because the GetRecordRowData cache does not return the max subindex
    int iindex = -1, subindex = -1, lastindex = -1, lsubindex = -1;
    for (int row = 0; row < num_rows; ++row) 
      {
	GetRecordRowData(row, iindex, subindex);
 	if ( row == 0 ) { lastindex = iindex; lsubindex = subindex; }
	if ( lastindex != iindex )
	  {
	    index_maxes.push_back ( lsubindex );  // get the max subindex
	    lastindex = iindex; 
	  }
	lsubindex = subindex;
    }
    
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {  // Name
                    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Name");
                    SetTableCellString(row, col, "Name");
                }
                if (col == 2) {  // Scan Pins
                    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Scan Pins");
                    SetTableCellString(row, col, "Scan Pins");
                }
                if (col == 3) {  // Length
                    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Length");
                    SetTableCellString(row, col, "Length");
                }
                if (col == 4) {  // Fill mode
                    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Fill");
                    SetTableCellString(row, col, "Fill");
                }
                if (col == 5) {  // Fill Alias
                    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Alias");
                    SetTableCellString(row, col, "Alias");
                }
            }
            else if (scan_support != NULL) {
                if (col == 1) {  // Name
                    int record_index = -1, sub_record_index = -1;
                    GetRecordRowData(row - 1, record_index, sub_record_index);
                    const char* scan_record_name = scan_support->GetScanSubsetRecordName(record_index);
                    TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d [%d.%d], %d, %s)", GetName().c_str(), row, record_index, sub_record_index, col, (scan_record_name != NULL) ? scan_record_name : "");
                    SetTableCellString(row, col, (scan_record_name != NULL) ? scan_record_name : "");
                    span_attr = GetAttr(aoffset + record_index); // get attr by (block) index + attr offset 
		    if (span_attr) // its there 
			SetTableCellAttr( row, col, span_attr->getHandle() ); // assign a span attribute
                }
                else if (col == 2) {  // Scan Pins
                    int record_index = -1, sub_record_index = -1;
                    GetRecordRowData(row - 1, record_index, sub_record_index);
                    const char* scan_record_pin_name = scan_support->GetScanSubsetPinRecordPins(record_index, sub_record_index);
                    TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d [%d.%d], %d, %s)", GetName().c_str(), row, record_index, sub_record_index, col, (scan_record_pin_name != NULL) ? scan_record_pin_name : "");
                    SetTableCellString(row, col, (scan_record_pin_name != NULL) ? scan_record_pin_name : "");
                }
                else if (col == 3) {  // Length
                    int record_index = -1, sub_record_index = -1;
                    GetRecordRowData(row - 1, record_index, sub_record_index);
                    int scan_record_pin_length = scan_support->GetScanSubsetPinRecordLength(record_index, sub_record_index);
                    char scan_record_pin_length_string[128];
                    sprintf(scan_record_pin_length_string, "%d", scan_record_pin_length);
                    TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d [%d.%d], %d, %s)", GetName().c_str(), row, record_index, sub_record_index, col, (scan_record_pin_length != -1) ? scan_record_pin_length_string : "");
                    SetTableCellString(row, col, (scan_record_pin_length != -1) ? scan_record_pin_length_string : "");
		    if ( index_maxes[record_index] == sub_record_index ) SetTableCellAttr(row, col, m_readonly_attr_handle ); // 151701 magic cell support 
		    else SetTableCellAttr(row, col, -1 ); // else use default attr
		    
                }
                else if (col == 4) {  // Fill mode
                    int record_index = -1, sub_record_index = -1;
                    GetRecordRowData(row - 1, record_index, sub_record_index);
                    SignalHeaderScanFillMode scan_record_pin_fillmode = scan_support->GetScanSubsetPinRecordFillMode(record_index, sub_record_index);
                    TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d [%d.%d], %d, %s)", GetName().c_str(), row, record_index, sub_record_index, col, (scan_record_pin_fillmode == SCAN_PREFILL) ? "Pre" : ((scan_record_pin_fillmode == SCAN_POSTFILL) ? "Post" : ""));
                    SetTableCellString(row, col, (scan_record_pin_fillmode == SCAN_PREFILL) ? "Pre" : ((scan_record_pin_fillmode == SCAN_POSTFILL) ? "Post" : ""));
		    if ( index_maxes[record_index] == sub_record_index )  SetTableCellAttr(row, col, m_readonly_attr_handle ); // 151701 magic cell support 
		    else SetTableCellAttr(row, col, -1 ); // else use default attr
                }
                else if (col == 5) {  // Fill Alias
                    int record_index = -1, sub_record_index = -1;
                    GetRecordRowData(row - 1, record_index, sub_record_index);
                    const char* scan_record_pin_fillalias = scan_support->GetScanSubsetPinRecordFillAlias(record_index, sub_record_index);
                    TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: SetTableCellString(%d [%d.%d], %d, %s)", GetName().c_str(), row, record_index, sub_record_index, col, (scan_record_pin_fillalias != NULL) ? scan_record_pin_fillalias : "");
                    SetTableCellString(row, col, (scan_record_pin_fillalias != NULL) ? scan_record_pin_fillalias : "");
		    if ( index_maxes[record_index] == sub_record_index ) SetTableCellAttr(row, col, m_readonly_attr_handle ); // 151701 magic cell support 
		    else SetTableCellAttr(row, col, -1 ); // else use default attr
                }
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Exit  ScanPTableServant::CommandRead(name = %s)", GetName().c_str());
}

// update command with args
void ScanPTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_ScanSupportData* scan_support = gen_patlv_ptr->AllocateScanSupportData();
    if (scan_support == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            int record_index = -1, sub_record_index = -1;
            GetRecordRowData(xrow - 1, record_index, sub_record_index);
            TR_DEBUG6(EV_SID_SPARE1, BIT_7, 0, "    %s: (%d [%d.%d], %d) = %s", GetName().c_str(), xrow, record_index, sub_record_index, ycol, cstr.c_str());

	    if (scan_support->ScanSubsetRemovable(record_index) == false) {
		const char* scan_name = scan_support->GetScanSubsetRecordName(record_index);
		std::ostringstream ostrm;
		ostrm << "Cannot modify ScanSubset " << scan_name << " it is used by the pattern vectors";
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
		return;
	    }


            // Submit the Scan SubsetPin change data to pattern
            if (ycol == 1) {  // Name
                TR_DEBUG3(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->SetScanSubsetRecordName(%d, %s)", GetName().c_str(), record_index, cstr.c_str());
                scan_support->SetScanSubsetRecordName(record_index, cstr.c_str());
            }
            else if (ycol == 2) {  // Scan Pins
                TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->SetScanSubsetPinRecordPins(%d, %d, %s)", GetName().c_str(), record_index, sub_record_index, cstr.c_str());
                ValidatePins(cstr.c_str());
                scan_support->SetScanSubsetPinRecordPins(record_index, sub_record_index, cstr.c_str());
            }
            else if (ycol == 3) {  // Length
                int new_length_value = (cstr.empty() == false) ? atoi(cstr.c_str()) : -1;
                TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->SetPinUsageAttributes(%d, %d, %d)", GetName().c_str(), record_index, sub_record_index, new_length_value);
                ValidateChainLength(cstr.c_str());
                scan_support->SetScanSubsetPinRecordLength(record_index, sub_record_index, new_length_value);
            }
            else if (ycol == 4) {  // Fill mode
                SignalHeaderScanFillMode new_fillmode_value = (SignalHeaderScanFillMode)-1;
                if (cstr.compare("Pre") == 0) {
                    new_fillmode_value = SCAN_PREFILL;
                }
                else if (cstr.compare("Post") == 0) {
                    new_fillmode_value = SCAN_POSTFILL;
                }
                else if (cstr.length() > 0) {
                    std::ostringstream ostrm;
                    ostrm << "Invalid scan Fill mode: " << cstr << ". Valid scan Fill modes are: Pre, Post.";
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
                }
                TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->SetPinUsageAttributes(%d, %d, %d)", GetName().c_str(), record_index, sub_record_index, new_fillmode_value);
                scan_support->SetScanSubsetPinRecordFillMode(record_index, sub_record_index, new_fillmode_value);
            }
            else if (ycol == 5) {  // Fill Alias
                TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->SetPinUsageAttributes(%d, %d, %s)", GetName().c_str(), record_index, sub_record_index, cstr.c_str());
                scan_support->SetScanSubsetPinRecordFillAlias(record_index, sub_record_index, cstr.c_str());
            }
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Exit  ScanPTableServant::CommandUpdate(name = %s)", GetName().c_str());
}

// delete command with args 148983
void ScanPTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1, dkind = 1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    if (JSONInt(jsonobj , "delkind", &tf)) // 148983 what is being deleted: 0=cell, 1=row, 2=block, 3=column, 4=everything
         dkind = tf;
    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "Enter ScanPTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d kind = %d", GetName().c_str(), row1, row2, dkind );

    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;
    EVP_ScanSupportData* scan_support = gen_patlv_ptr->AllocateScanSupportData();
    if (scan_support == NULL) return;

    // do something with the changed data
    bool status = true;
    int record_index1 = -1, sub_record_index1 = -1;
    GetRecordRowData(row1 - 1, record_index1, sub_record_index1);
    TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: (%d [%d.%d])", GetName().c_str(), row1, record_index1, sub_record_index1);
    if (row2 == -1) {
        if (dkind == 1) { // row delete
            // Delete of single record at row1
            TR_DEBUG3(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->DeleteScanSubsetPinsRecord(%d, %d)", GetName().c_str(), record_index1, sub_record_index1);

	    if (scan_support->ScanSubsetRemovable(record_index1)) {
		status = scan_support->DeleteScanSubsetPinsRecord(record_index1, sub_record_index1);
	    }
	    else {
		const char* scan_name = scan_support->GetScanSubsetRecordName(record_index1);
		std::ostringstream ostrm;
		ostrm << "Cannot modify ScanSubset " << scan_name << " it is used by the pattern vectors";
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
		status = false;
	    }
            if (status == false) return;
        }
        else if (dkind == 2) { // block delete
            // Remove the whole record_index (including all its sub-records)
	    if (scan_support->ScanSubsetRemovable(record_index1)) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->DeleteScanSubsetRecord(%d)", GetName().c_str(), record_index1);
            status = scan_support->DeleteScanSubsetRecord(record_index1);
	    }
	    else {
		const char* scan_name = scan_support->GetScanSubsetRecordName(record_index1);
		std::ostringstream ostrm;
		ostrm << "Cannot delete ScanBloc " << scan_name << " it is used by the pattern";
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
		status = false;
	    }
            if (status == false) return;
        }
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        int record_index2 = -1, sub_record_index2 = -1;
        GetRecordRowData(row2 - 1, record_index2, sub_record_index2);
        TR_DEBUG4(EV_SID_SPARE1, BIT_7, 0, "    %s: (%d [%d.%d]", GetName().c_str(), row2, record_index2, sub_record_index2);
        if (record_index2 != record_index1) {
            std::ostringstream ostrm;
            ostrm << "Deletion of multiple entries spanning multiple scan definition block is not supported. Multiple entries deletion is supported only within single scan definition block.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
            return;
        }

        int num_scan_subset_pin_records = scan_support->GetNumScanSubsetPinRecords(record_index1);
        TR_DEBUG3(EV_SID_SPARE1, BIT_7, 0, "    %s: num_scan_subset_pin_records=%d, (sub_record_index2 - sub_record_index1)=%d", GetName().c_str(), num_scan_subset_pin_records, (sub_record_index2 - sub_record_index1));
        if ((sub_record_index2 - sub_record_index1) == (num_scan_subset_pin_records + 1)) {
            // Remove the whole record_index (including all its sub-records)
	    if (scan_support->ScanSubsetRemovable(record_index1)) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->DeleteScanSubsetRecord(%d)", GetName().c_str(), record_index1);
            status = scan_support->DeleteScanSubsetRecord(record_index1);
	    }
	    else {
		const char* scan_name = scan_support->GetScanSubsetRecordName(record_index1);
		std::ostringstream ostrm;
		ostrm << "Cannot delete ScanBloc " << scan_name << " it is used by the pattern";
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
		status = false;
	    }
            if (status == false) return;
        }
        else {
            // Remove the identified sub-rows from the record_index (do not remove the main record)
	    status = true;
            for (int sub_record_index = sub_record_index2; sub_record_index >= sub_record_index1 && status == true; --sub_record_index) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_7, 0, "    %s: scan_support->DeleteScanSubsetPinsRecord(%d, %d)", GetName().c_str(), record_index1, sub_record_index);
		if (scan_support->ScanSubsetRemovable(record_index1)) {
		    status = scan_support->DeleteScanSubsetPinsRecord(record_index1, sub_record_index1);
		}
		else {
		    const char* scan_name = scan_support->GetScanSubsetRecordName(record_index1);
		    std::ostringstream ostrm;
		    ostrm << "Cannot modify ScanSubset " << scan_name << " it is used by the pattern vectors";
		    UTL_ReportError(UTL_ERR_GENERIC_WARNING, ostrm.str().c_str());
		    status = false;
		}

                if (status == false) return;
            }
        }
    }
    if (status == true) {
        scan_support->ResyncScanSignalHeaders(domain_index);
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_7, 0, "Exit ScanPTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void ScanPTableServant::DebugDump(const std::string& str) const
{
    fprintf ( stderr, "ScanPTableServant::DebugDump(%s) this=%p\n", str.c_str(), this );
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tScanPTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
    IntVecDebugDump("m_row_to_record_index", m_row_to_record_index);
    IntVecDebugDump("m_row_to_sub_record_index", m_row_to_sub_record_index);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.syncref.table"
SyncTableServant::SyncTableServant(UnisonBlockBase* obj, const std::string& name) :
  PatternTableServant(obj, name), 
  m_header_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "SyncTableServant::SyncTableServant(name = %s)", GetName().c_str());
    SetOnChange ("Read,GenericAccess.pattern.syncref.table, Reload, GenericAccess.pattern.patedit.table"); // 149542

    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    // Add an attr to dictionary
    m_header_attr_handle = AddAttr(header_attr);
}

SyncTableServant::~SyncTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "SyncTableServant::~SyncTableServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
}

    // return number of rows (include the header row, if present)
int SyncTableServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of SyncRef records.
    // Return NumSyncRefs;
    int num_rows = 1;  // header row
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (num_rows);
    // Add number of SyncRefRecords
    num_rows += gen_patlv_ptr->GetNumTriggerRefs();
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "Exit  SyncTableServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int SyncTableServant::GetNumberCols() const
{
    // Return 2, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : SyncRef names
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "Enter/Exit SyncTableServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 1);
    return 2;
}

// initialize command with args
void SyncTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::CommandInit(name = %s)", GetName().c_str());
    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "SyncTableServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Exit  SyncTableServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void SyncTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_3, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_3, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Name");
                    SetTableCellString(row, col, "Name");
                }
            }
            else if (col == 1) {
                const char* syncref_name = gen_patlv_ptr->GetTriggerRefName(row-1);
                TR_DEBUG4(EV_SID_SPARE1, BIT_3, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (syncref_name != NULL) ? syncref_name : "");
                SetTableCellString(row, col, (syncref_name != NULL) ? syncref_name : "");
            }
        }
    }
}

// update command with args
void SyncTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::CommandUpdate(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    const json::Object::const_iterator itl = jsonobj.Find("cells");    //decode changed cell(s) here
    if (itl != jsonobj.End()) {
        const json::Object::Member& foox = *itl; 
        const json::Array& cells = foox.element;
        for (int nn = 0; nn < cells.Size(); ++nn) {
            const json::Object cellx = cells[nn];
            int xrow = -1, ycol = -1;
            int tf = 0;
            std::string cstr;

            if (JSONInt(cellx, "x", &tf))  // x/row
                xrow = tf;
            if (JSONInt(cellx, "y", &tf)) // y/col
                ycol = tf;
            JSONString(cellx, "d", cstr); // display string

            // do something with the changed data
            TR_DEBUG4(EV_SID_SPARE1, BIT_3, 0, "    %s: (%d, %d) = %s", GetName().c_str(), xrow, ycol, cstr.c_str());
            if (ycol == 1) {
                TR_DEBUG3(EV_SID_SPARE1, BIT_3, 0, "    %s: gen_patlv_ptr->SetTriggerRefName(%d, %s)", GetName().c_str(), xrow -1, cstr.c_str());
                if (cstr.empty()) // empty == delete 149542
                    gen_patlv_ptr->DeleteTriggerRef(xrow - 1);
                else
                    gen_patlv_ptr->SetTriggerRefName(xrow - 1, cstr.c_str());
            }
        }
    }
}

// delete command with args 148983
void SyncTableServant::CommandDelete(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::CommandDelete(name = %s)", GetName().c_str());
    int row1 = -1, row2 = -1;
    int tf = 0;

    if (JSONInt( jsonobj, "delstart", &tf))  // x = starting row
        row1 = tf;
    if (JSONInt(jsonobj , "delend", &tf)) // y = ending row, or -1 for a single row
        row2 = tf;
    TR_DEBUG3(EV_SID_SPARE1, BIT_3, 0, "Enter SyncTableServant::CommandDelete(name = %s) row1 = %d, row2 = %d", GetName().c_str(), row1, row2 );

    SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = 0;
    JSONInt(jsonobj, "domain", &domain_index );  // get target domain from message
    TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    SetDomainIndex(domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return;

    if (row2 == -1) {
        // Delete of single record at row1
        TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: gen_patlv_ptr->DeleteTriggerRef(%d)", GetName().c_str(), row1-1);
        int status = gen_patlv_ptr->DeleteTriggerRef(row1-1);
        if (status == -1) return;
    }
    else {
        // Delete of number of records from row1 to row2.
        // Note: Delete is done backward from row2 to row1, since deletion of row moves that index and moves rest of the rows up
        for (int row_index = row2; row_index >= row1; --row_index) {
            TR_DEBUG2(EV_SID_SPARE1, BIT_3, 0, "    %s: gen_patlv_ptr->DeleteTriggerRef(%d)", GetName().c_str(), row_index-1);
            int status = gen_patlv_ptr->DeleteTriggerRef(row_index-1);
            if (status == -1) return;
        }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_3, 0, "Exit SyncTableServant::CommandDelete(name = %s)", GetName().c_str());
}

// report contents
void SyncTableServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "SyncTableServant::DebugDump(%s) this=%p\n", str.c_str(), this );
    std::string rep;
    GetAdapterString (rep);
    fprintf(stderr, "\tSyncTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str() );
}




// -----------------------------------------------------------------------------
//  PatternEditorServant : Pattern editor servant base class for pattern editors 
// -----------------------------------------------------------------------------
//  
PatternEditorServant::PatternEditorServant(UnisonBlockBase* obj, const std::string& name) :
  BlockServant (obj, name),  // base class 
    readobj(),    // json object for reads
    m_headers(0), // how many signal headers are in the pattern
    m_vec(0),     // how many vectors there are in the pattern
    m_vrange(33), // set a default range for the number of vectors in range operation
    m_rdvec(),    // json object to read vectors
    m_wrvec(),    // json object to write vectors
    m_wrval(),    // json object to write validation results
    m_ScanHdrIdMap(),  // Map by HeaderId, contains bool flag indicating ScanHeader(=true) or NonScanHeader(=false)
    m_domain_index(0), // pattern domain index
    m_txvec(), // 153271 json object to write vector translation results  
    m_status(false),      // true -> search string was found or replace was done.
    m_matchVec(0),       // vector offset where the string was found
    m_matchField(0),     // field where the string was found
    m_matchIndex(0),     // index with-in the field that points to the start of the string.
    m_matchLength(0),    // number of characters in the match string
    m_numOccurrences(0)  // number of occurrences replaced when replaceMode is ReplaceAll

{
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::PatternEditorServant(%x, %s)", obj, name.c_str());   
}

PatternEditorServant::~PatternEditorServant()
{
    TR_DEBUG0(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::~PatternEditorServant()");
}

// get the flatten vector of domain names and return the count of names
int PatternEditorServant::GetDomainNames ( std::vector <std::string> &names,  // 152038 for domain name encoding
					   std::vector <int> &groupnum,       // 152653 groupnums 
					   std::vector <int> &ratios )        // 152653 ratios 
{
  SharedMemory::lock shmLock;
  PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
  if (parentPatternBlockPtr == NULL) return 0;
  EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
  if (ti_pattern_ptr == NULL) return 0;
  
  int num_domains = ti_pattern_ptr->GetNumDomains();
  if (num_domains < 2 ) return 0;  // dont do this work unless there are real domains
  names.clear(); // play nice
  groupnum.clear();
  ratios.clear();

  int num_domain_groups = ti_pattern_ptr->GetNumDomainGroups();   
  int nn=0, ii=0;
  for ( nn=0; nn < num_domain_groups; nn++) 
    {
      int sub_domains = ti_pattern_ptr->GetNumDomainGroupDomains(nn);
      for ( ii=0; ii < sub_domains; ii++) 
	{
	  const char* domain_name = ti_pattern_ptr->GetDomainGroupDomainName(nn, ii);
	  names.push_back ( domain_name ? domain_name :"UnNamed" );  // encode domain names
	  groupnum.push_back(nn); // encode group number
          ratios.push_back ( ti_pattern_ptr->GetDomainGroupDomainRatio(nn, ii) );
	}
    }
  return names.size();
}

int PatternEditorServant::GetNumberRows() const
{
    return (m_vec);
}

int PatternEditorServant::GetNumberHeaders() const
{
    return (m_headers);
}

int PatternEditorServant::SetAdapterString(const std::string& str)
{
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::SetAdapterString(%s) `%s` ", GetName().c_str(), str.c_str());
    if (!isJSON(str)) return 1; // we shouldnt be sending crap to the servants   
    try {
        json::Object directive;
        std::istringstream myiss(str);
        json::Reader::Read(directive, myiss);

        //  find out what was sent and do something about it 

	int domain_index = 0;
	if ( JSONInt(directive, "domain", &domain_index) )  // get target domain from message 
	  SetDomainIndex(domain_index);                   // ack really!
	int rdint = 0;
	if (JSONInt( directive, "view", &rdint))  // view handle is needed to identify servants of the same type
	  SetHandle(rdint);

	TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::SetAdapterString() setting view %d domain_index to %d", GetHandle(), GetDomainIndex() );	

        std::string mycmd;
        if (JSONString(directive, "command", mycmd)) {
            if (mycmd.compare("Initialize") == 0 ) CommandInit(directive); 
            if (mycmd.compare("Read")       == 0 ) CommandRead(directive); 
            if (mycmd.compare("Update")     == 0 ) CommandUpdate(directive); 
            if (mycmd.compare("FindReplace")== 0 ) CommandFindReplace(directive); 

            generate_response(mycmd);
        }
    }
    catch (json::Reader::ParseException& ee) {
        std::cout << "FAILED JSON reading command for " << m_name << std::endl;
        return 1;
    }
    catch (exception& e) {
        std::cout << "FAIL SetAdapterString () " << e.what() << std::endl;
    }
    return 0;
}

int PatternEditorServant::GetAdapterString(std::string &str) const
{
    str = m_response;
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::GetAdapterString(%s) `%s` ", GetName().c_str(), str.c_str());
    return 0;  
}

void PatternEditorServant::generate_response(const std::string &str)
{
    TR_DEBUG4(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::generate_response(%s) `%s` handle %x, domain %d", GetName().c_str(), str.c_str(), GetHandle(), GetDomainIndex());
    PatternBlock *pb = (PatternBlock*)GetParent();
    //  std::cout << "*** " << m_name << " gen a response for " << str << std::endl;
    if (str.compare("Initialize") == 0) {
        json::Object initobj;
        initobj["command"] = json::String("Initialize");
        initobj["resource"] = json::String(GetName());
        initobj["view"] = json::Number(GetHandle());
        initobj["rows"] = json::Number(GetNumberRows());
        initobj["hdrs"] = json::Number(GetNumberHeaders());
        initobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
        initobj["domain"] = json::Number(GetDomainIndex());
        initobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id
	std::vector <std::string> dnames;  // 152038 stuff the flat list of domain names inro the message header
	std::vector <int>gnums; // 152653 group numbers
	std::vector <int>rats;  // 152653 ratios
	int nd = GetDomainNames ( dnames, gnums, rats );
	if ( nd > 0 )
	  {
	    json::Array dnm;
	    int nn=0;
	    for ( nn=0; nn<nd; nn++) dnm.Insert( json::String (dnames[nn]) ); 
	    initobj["domnames"] = dnm;
	    json::Array gnm;
	    for ( nn=0; nn<nd; nn++) gnm.Insert( json::Number ( gnums[nn]) ); 
	    initobj["domnums"] = gnm; // 152653
	    json::Array raa;
	    for ( nn=0; nn<nd; nn++) raa.Insert( json::Number ( rats[nn]) ); 
	    initobj["domrats"] = raa; // 152653
	  }
        if (pb) 
          {
            std::string typname;
            if (pb->GetObjectType(typname)==0 ) 
              initobj["type"] = json::String(typname);  // what type of pattern 
          }

        try {
            std::stringstream stream;
            json::Writer::Write( initobj, stream);
            m_response = stream.str();
            TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::generate_response(%s) initd `%s` pb=%x ", GetName().c_str(), m_response.c_str(), pb);
            if (pb) {
                BlockNotify *bn = pb->GetNotify(); 
                if (bn) {
                    if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                        m_response.clear();
                }
            }
        }
        catch (exception& e) {
            std::cout << "FAIL generate_response() " << e.what() << std::endl;
            m_response.clear();
            TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::generate_response(%s) initd failed why=%s", GetName().c_str(), e.what());
        }
        catch (...) {
            TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::generate_response(%s) initd failed", GetName().c_str());
            m_response.clear();
        }  
    }
    else if (str.compare("Read") == 0) {
        try {
            std::stringstream stream;
            json::Writer::Write(readobj, stream);  // use prefilled readobj
            m_response = stream.str();
            TR_DEBUG4(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::generate_response(%s) readd %d bytes as `%s`, pb=%x ", GetName().c_str(),  m_response.length(), m_response.c_str(), pb);
            if (pb) {
                BlockNotify *bn = pb->GetNotify(); 
                if (bn) {
                    if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                        m_response.clear(); 
                }
            }
        }
        catch (exception& e) {
            std::cout << "FAIL table generate_response() " << e.what() << std::endl;
            m_response.clear();
        }
        catch (...) {
            m_response.clear();
        }
    }
    else if (str.compare("Update") == 0) {


    }
    else if (str.compare("FindReplace") == 0)
    {
        try {
            json::Object findreplaceobj;
            findreplaceobj["command"] = json::String("FindReplaceRespond");
            findreplaceobj["domain"] = json::Number(GetDomainIndex());
            findreplaceobj["resource"] = json::String(GetName());
            findreplaceobj["view"] = json::Number(GetHandle());
            findreplaceobj["status"] = json::Number(m_status);
            findreplaceobj["matchVec"] = json::Number(m_matchVec);
            findreplaceobj["matchField"] = json::Number(m_matchField);
            findreplaceobj["matchIndex"] = json::Number(m_matchIndex);
            findreplaceobj["matchLength"] = json::Number(m_matchLength);
            findreplaceobj["numOccurrences"] = json::Number(m_numOccurrences);
            std::stringstream stream;
            json::Writer::Write(findreplaceobj, stream);
            m_response = stream.str();
            if (pb) {
                BlockNotify *bn = pb->GetNotify(); 
                if (bn) {
                    if (bn->NotifyStringCustom(2016, -1, -1, -1, 0, 0, 2016, 0, m_response) == 1)
                        m_response.clear(); 
                }
            }
        }
        catch (exception& e) {
            std::cout << "FAIL Find/Replace results generate " << e.what() << std::endl;
            m_response.clear();
        }
        catch (...) {
            m_response.clear();
        }
    }
}

// report contents
void PatternEditorServant::DebugDump(const std::string &str) const   // report
{
    fprintf (stderr, "PatternEditorServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    fprintf (stderr, "\tm_headers = %d", m_headers);
    fprintf (stderr, "\tm_vec = %d", m_vec);
    fprintf (stderr, "\tm_vrange = %d", m_vrange);
    fprintf (stderr, "\tm_domain_index = %d", m_domain_index);
    std::string rep;
    GetAdapterString (rep);
    fprintf (stderr, "\tPatternEditorServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
}

// initialize command with args
void PatternEditorServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::CommandInit(%s)", GetName().c_str());
    int rdint = 0;
    if (JSONInt(jsonobj, "view", &rdint))  // view handle is needed to identify servants of the same type
        SetHandle(rdint);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandInit() : handle = %x, domain_index = %d", GetHandle(), GetDomainIndex() );

    if (JSONInt(jsonobj, "vecrange", &rdint)) // may have sent down new range
        m_vrange = rdint;

//     // Fill up the table with initial values
//     CommandRead(jsonobj);
}
 
// read command with args
void PatternEditorServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::CommandRead(%s) header %x, domain %d", GetName().c_str(), GetHandle(), GetDomainIndex());

    readobj.Clear();  // clear it out for re-use, nen encode heading info
    m_rdvec.Clear();

    readobj["command"] = json::String("Read");
    readobj["resource"] = json::String(GetName());
    readobj["view"] = json::Number( GetHandle());
    readobj["rows"] = json::Number(GetNumberRows());
    readobj["hdrs"] = json::Number(GetNumberHeaders());
    readobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
    readobj["domain"] = json::Number(GetDomainIndex());
    readobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id

    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () view=%d", GetHandle());
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () rows=%d", GetNumberRows());
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () hdrs=%d", GetNumberHeaders());
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () scan =%d", GetPatVar(POV_SCAN));
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () domain=%d", GetDomainIndex());
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () defhdr =%d", GetPatVar(POV_DHDR));

    int rdint = 0;
    int readheader = -2; // -2 = unspecified, -1 means all, 0-n is the header number
    int onevec = -2;     // if 0-n, return only this vector, if -1, read a range
    int vecstart = -2;   // if 0-n, read n + m_vec_range vectors

    if (JSONInt(jsonobj, "hdr", &rdint)) // we want to read header(s)
        readheader = rdint;
    if (JSONInt(jsonobj, "vec", &rdint)) // we want to read a vector
        onevec = rdint;
    if (JSONInt(jsonobj, "vecstart", &rdint)) // we want to read a range of vectors
        vecstart = rdint;
    if (JSONInt(jsonobj, "vecrange", &rdint)) 
        m_vrange = rdint;

    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () hdr=%d", readheader);
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () vec=%d", onevec);
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () vecstart=%d", vecstart);
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandRead () vecrange=%d", m_vrange );

}

// update command with args
void PatternEditorServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::CommandUpdate(%s) header %x, domain %d",GetName().c_str(), GetHandle(), GetDomainIndex() );
    int rdint = 0;
    int readheader = -1; // -1 means all, 0-n is the header number
    int onevec = -1;     // if 0-n, return only this vector, if -1, read a range
    int vecstart = -1;   // if 0-n, read n + m_vec_range vectors

    //int isscan = 0;
    int domain = 0;
    //int defhdr = 0;

    if ( JSONInt(jsonobj, "scan", &rdint ))  // read any headers ?
         /*isscan = rdint*/;
    if ( JSONInt(jsonobj, "domain", &rdint ))  // read any headers ?
        domain   = rdint;
    if ( JSONInt(jsonobj, "defhdr", &rdint ))  // read any headers ?
         /*defhdr = rdint*/;
      
    if ( JSONInt(jsonobj, "hdr", &rdint ))  // read any headers ?
        readheader = rdint;
    if ( JSONInt(jsonobj, "vec", &rdint )) // one vector
        onevec = rdint;
    if ( JSONInt(jsonobj, "vecstart", &rdint ))  // vectors
        vecstart = rdint;
    if ( JSONInt(jsonobj, "vecrange", &rdint ))
        m_vrange = rdint;
 
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandUpdate() domain=%d", domain );
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandUpdate() hdr=%d", readheader );
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandUpdate() vec=%d", onevec );
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandUpdate() vecstart=%d", vecstart );
    TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::CommandUpdate() vecrange=%d", m_vrange );

    if (readheader > -1 ) {  // we want something
        // get the header changes
    }
    if ((onevec > -1) || (vecstart> -1)) {  // we want something
      // get the vector changes
    }
    
    json::Object apat;
    if ( JSONObject( jsonobj, "pattern", apat) )
      {

        if (JSONArray ( apat, "vecters", m_rdvec ) )
          {
            TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, 
                      "PatternEditorServant::CommandUpdate() there are %d vector(s) to update", QueryVecNum() );
            
            // read out the information with :
            //    virtual int QueryVecNum() const;  // how many vectors are in querylist
            // int QueryVec( int ) const; // returns vector number from querylist at index 
            // int QueryVecHeaderId ( int ) const;  // returns headerid for querylist index
            // int QueryVecFieldNum( int ) const; // number of changed fields
            // int QueryVecFieldIndex( int, int ) const; // get a changed field number for index at querylist index 
            // const char *QueryVecField ( int, int ); // returns field string for query field number, querylist index
          }

        json::Array aval;
        if ( JSONArray ( apat, "validate", aval ) )
          {
            TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, 
                      "PatternEditorServant::CommandUpdate() there are %d validate(s) to process",
                      aval.Size() );

            clear_validation_results(); // clear the results object

            int nn=0, hh=0, vv=0, ff=0, conv=0;
            std::string str;
            for ( nn=0; nn< aval.Size(); nn++)
              {
                const json::Object aaa = aval[nn];
                if ( JSONInt( aaa, "n", &conv ))  // "n" = myhandle number int
                  vv = conv;
                if ( JSONInt( aaa, "h", &conv ))  // "h" = headerid int
                  hh = conv;
                if ( JSONInt( aaa, "f", &conv ))  // "f" = field int
                  ff = conv;
                JSONString( aaa, "s", str);       //  "s" = check string
                TR_DEBUG5(EV_SID_SPARE1, BIT_24, 0, 
                          "PatternEditorServant::CommandUpdate() validate[%d] %d,%d,%d,`%s` ",
                          nn, vv, hh, ff, str.c_str() );

                ValidateVec ( vv, hh, (PTField)ff, str.c_str() ); // and the checks will be done
              }  

              submit_validation_results(); // and the results are sent back to the tool
          }

       json::Array atxv;
        if ( JSONArray ( apat, "translation", atxv ) )  // 153271 vector alias translation
          {
            TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, 
                      "PatternEditorServant::CommandUpdate() there are %d translation(s) to process",
                      atxv.Size() );
	    
            clear_translation_results (); // clear the results object
	    
            int nn=0, xx=0, hh=0, ff=0, conv=0;
            std::string vstr,wstr;
            for ( nn=0; nn< atxv.Size(); nn++)
              {
                const json::Object aaa = atxv[nn];
                if ( JSONInt( aaa, "x", &conv ))  // "x" = myhandle number int
                  xx = conv;
                if ( JSONInt( aaa, "n", &conv ))  // "n" = headerid int
                  hh = conv;
		JSONString( aaa, "w", wstr);      //  "w" = wftid anme
		JSONString( aaa, "v", vstr);      //  "v" = vector string
		if ( JSONInt( aaa, "f", &conv ))  //  "f" = headerid to convert to
                  ff = conv;
                TR_DEBUG5(EV_SID_SPARE1, BIT_24, 0, 
                          "PatternEditorServant::CommandUpdate() translation of [%d] %d,%d,`%s`,`%s`,%d",
			  xx, nn, wstr.c_str(), vstr.c_str(), ff );
 		TxVec( xx, hh, wstr.c_str(), vstr.c_str(), ff ); // send off to pattern-land for conversion
              }  
	    submit_translation_results(); // and the results are sent back to the tool
          }
      }
}

void PatternEditorServant::CommandFindReplace(const json::Object& jsonobj)
{
    std::string searchString = "";
    std::string replaceString = "";
    int startField = -1;
    int searchField = -1;
    int startVec = -1;
    int endVec = -1;
    int startIndex = -1;
    int endIndex = -1;
    bool caseSensitive = false;
    bool regExpression = false;
    int replaceMode = UTLPatReplaceNone;
    bool vertical = false;

    std::string tmpStr;
    int rdint;
    if (JSONString(jsonobj, "search_string", tmpStr))
        searchString.assign(tmpStr);

    if (JSONString(jsonobj, "replace_string", tmpStr))
        replaceString.assign(tmpStr);

//    if (JSONString(jsonobj, "resource", tmpStr))
//        m_name.assign(tmpStr);

    if (JSONInt(jsonobj, "start_field", &rdint))
        startField = rdint;

    if (JSONInt(jsonobj, "search_field", &rdint))
        searchField = rdint;

    if (JSONInt(jsonobj, "start_vector", &rdint))
        startVec = rdint;

    if (JSONInt(jsonobj, "end_vector", &rdint))
        endVec = rdint;

    if (JSONInt(jsonobj, "start_index", &rdint))
        startIndex = rdint;

    if (JSONInt(jsonobj, "end_index", &rdint))
        endIndex = rdint;

    if (JSONInt(jsonobj, "case_sensitive", &rdint))
        caseSensitive = rdint == 0 ? false : true;

    if (JSONInt(jsonobj, "reg_expression", &rdint))
        regExpression = rdint == 0 ? false : true;

    if (JSONInt(jsonobj, "replace_mode", &rdint))
        replaceMode = rdint;

    if (JSONInt(jsonobj, "vertical", &rdint))
        vertical = rdint == 0 ? false : true;

    FindReplaceVector(searchString, replaceString, startField, searchField, startVec, endVec, startIndex, 
                      endIndex, caseSensitive, regExpression, replaceMode, vertical);
}

/// convert signal header to json object
void PatternEditorServant::JSONHeader(json::Object &container, EVO_SignalHeader *sh, PatternLV* patlv)
{
    TR_DEBUG4(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::JSONHeader (sh=%x, patlv=%x) handle %x, domain %d", sh, patlv, GetHandle(), GetDomainIndex()  );
    if (sh) {
        json::Object mysh;

        // HELP dont know how to encode these values
//      mysh["f"] = json::String ( "formaterrstring" );  // "f" = string, format err string  
//      mysh["h"] = json::String ( "hiddenchars" );      // "h" = string, hidden chars  

        int vectorSize = 0; // do it the way HeaderData::UpdateHeader() does in the tool
        int include_separators = true;
        int isScanHeader = sh->ContainsScanPins();
        int headerId = sh->GetHeaderId();
        m_ScanHdrIdMap[headerId] = (bool)isScanHeader;
        if ( isScanHeader ) include_separators = FALSE;
        int nSignals = sh->InitHeaderSearch(vectorSize, include_separators);
        int hasInitialSep = sh->ContainsSeparator(0);
        int nColumns = vectorSize - ((hasInitialSep && isScanHeader == FALSE) ? 1 : 0);
        int nVisCols = nColumns;

        //encode direct values first
        mysh["a"] = json::Number(headerId);             // "a" = int, header id/handle (from EV_HeaderId?)
        mysh["s"] = json::Number(isScanHeader);         // "s" = int, is scan header
        mysh["d"] = json::String(sh->GetUserName()); // "d" = string, display string for header name
        mysh["n"] = json::Number(nSignals);             // "n" = int, num signals      
        mysh["v"] = json::Number(nVisCols);             // "v" = int, visible cols after hiding
        mysh["c"] = json::Number(nColumns);             // "c" = int, num columns before hiding
      
        // then encode the signals/buses
        // "cells" = [ (array of cell) ], signals list
        int nn=0,  busi=0, bus=0;
        BaseSignalHeaderRec *shrec = NULL;
        json::Array sigx;
        json::Array busx;
        for ( nn=0; nn< sh->GetNumSignals(); nn++ ) {
            json::Object cell;
            shrec = sh->GetSignalHeaderRec(nn);
            if (shrec) {
                if ((shrec->GetType() == EV_SIGNAL_HEADER_PIN_REC) || (shrec->GetType() == EV_SIGNAL_HEADER_BUS_REC) || (shrec->GetType() == EV_SIGNAL_HEADER_SCAN_REC)) {
                    cell["a"] = json::Number(shrec->GetWSIndex());         // "a" = int, sh pin (pgid?)
                    cell["d"] = json::String(shrec->GetSignalName());      // "d" = string, sh signal name 
                    cell["e"] = json::Number(shrec->SignalHidden());       // "e" = int, sh hidden 
                    cell["s"] = json::Number(shrec->ContainsSeparator());  // "s" = int, sh hasSep
                    cell["x"] = json::Number(nn);                          // "x" = int, sh signal index??
                    cell["y"] = json::Number(shrec->GetDataRatio());       // "y" = int, sh number of chars
                }
                if (shrec->GetType() == EV_SIGNAL_HEADER_BUS_REC) {
                    SignalHeaderBusRec *brec = (SignalHeaderBusRec *)shrec;
                    // encode bus into own arrays
                    json::Object mybus;
                    const EV_Pgid mypgid = brec->GetPgid(); 
                    mybus["a"] = json::Number(nn);                         // "a" = int, signal number 149475
                    mybus["w"] = json::Number(shrec->GetWSIndex());        // "w" = int, workspace start column
		    // mybus["d"] = json::Number();                        // "d" = int, data start column?
                    mybus["f"] = json::Number(shrec->GetDisplayRadix());   // "f" = int, from radix
                    mybus["t"] = json::Number(shrec->GetDisplayRadix());   // "t" = int, to radix
                    mybus["n"] = json::Number(mypgid.NumPins());           // "n" = int number of pins in the bus
                    mybus["r"] = json::Number(shrec->GetDisplayInfo());    // "r" = int radix information (ascii,binary,hex) for header spacing, 149475
                    json::Array buspins, busnames;
                    int ii= 0;
                    for ( ii = 0; ii < mypgid.NumPins(); ++ii) {
                        buspins[ii] = json::Number(mypgid.GetPin(ii));
			busnames[ii] = json::String( EV_Pgid::PgidToName(mypgid.GetPin(ii)) );  //149475
                    }
                    mybus["pins"] = buspins;                               // "pins" = [ (array of int) ], array of pin pgids in the bus
                    mybus["names"] = busnames;                             // "names" = [ (array of string) ], array of pinnmaes in the bus
                    busx.Insert(mybus);                                    // and insert bus into array

                    cell["r"] = json::Number(shrec->GetDisplayRadix());    // "r" = int, sh radix
                    cell["y"] = json::Number(shrec->GetDataRatio());          // "y" = int, sh nchars
                    cell["c"] = json::Number(busi);                           // "c" = int, sh bus index/handle
                    busi++;
                }
                if ( shrec->GetType() == EV_SIGNAL_HEADER_SCAN_REC ) {
                    SignalHeaderScanRec *srec = (SignalHeaderScanRec*)shrec;
                    cell["v"] = json::String(srec->GetFillAlias());        // "v" = string, sh scan fill alias
                    cell["f"] = json::Number(srec->GetFillMode());         // "f" = int, sh scan fill
                    cell["z"] = json::Number(srec->GetChainLength());      // "z" = int, sh scan chain len 
                }
            }
            sigx.Insert(cell); // insert it into the array
        }
        mysh["cells"] = sigx; // and stuff it into mysh 

        // and see how the busses panned out, since we unraveled them
        mysh["b"] = json::Number(busi);                                    // "b" = int, num busses
        mysh["bus"] = busx;                                                // "busses" = [ (array of bus) ], bus list
      
        //encode dsp reference names
        if (patlv->GetNumPinReferences() > 0) {
            json::Array dspref;
            int num_dsp_refs = patlv->GetNumPinReferences();
            for (int nn = 0; nn < num_dsp_refs; ++nn) {
                dspref.Insert(json::String(patlv->GetPinReferenceName(nn)));
            }
            mysh["dsp"] = dspref;                                          // "dsp" = [ (array of string) ], dspref names
        }

        //encode sync reference names
        if (patlv->GetNumTriggerRefs() > 0) {
            json::Array syncref;
            for (int nn = 0; nn < patlv->GetNumTriggerRefs(); ++nn) {
                syncref.Insert(json::String(patlv->GetTriggerRefName(nn)));
            }
            mysh["sync"] = syncref;                                        // "sync" = [ (array of string) ], syncref names
        }

        json::Array &shx = container["headers"];
        shx.Insert(mysh);

        // housekeep it
        // json::Array shx;
        // json::Object::iterator fheader = container.Find( "headers" ); // check to see if we already created it
        // if ( fheader != container.End() ) // yes we did
        // {
        //    shx = *fheader;   // get the array
        //          shx.Insert(mysh); // and insert it
        // }
        // else
        // {
        //    shx.Insert(mysh);  // insert in array
        //    container["headers"] = shx; // and put the array in the pattern 
        // }
    }
}

bool PatternEditorServant::IsScanHeaderId(int headerId) const
{
    bool isScanHeader = false;  // defaults to non-scan header
    std::map<int, bool>::const_iterator hdrIter = m_ScanHdrIdMap.find(headerId);
    if (hdrIter != m_ScanHdrIdMap.end()) {
        isScanHeader = hdrIter->second;
    }
    return isScanHeader;
}

void PatternEditorServant::JSONVec( json::Object &container, ///< json container
                                    int indx,           ///< index
                                    int shid,           ///< signal header id
                                    const std::string &lab,    ///< label string
                                    const std::string &vec,    ///< vector string
                                    const std::string &wft,    ///< wtfref string
                                    const std::string &micro,  ///< microinstruction string
                                    const std::string &dsp,    ///< dspref string
                                    const std::string &syc,    ///< syncref string
                                    const std::string &cmt,    ///< comment string
                                    const std::string &aftc,   ///< comment after string
                                    const std::string &befc )  ///< comment before string
{
  
  TR_DEBUG11(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::JSONVec  (%d,%d, `%s`,`%s`,`%s`,`%s`, `%s`,`%s`,`%s`,`%s`, `%s`)",
            indx, shid, 
            lab.c_str(), vec.c_str(), wft.c_str(), micro.c_str(), 
            dsp.c_str(), syc.c_str(), cmt.c_str(), aftc.c_str(),
            befc.c_str() );
  
  container["n"] = json::Number (shid);            //  "n" = int,    SignalHeader handle
  container["x"] = json::Number (indx);            //  "x" = int,    Index number  
  if (!aftc.empty()) container["a"] = json::String (aftc.c_str()); //  "a" = string, after vecter comment string  
  if (!befc.empty()) container["b"] = json::String (befc.c_str()); //  "b" = string, before vecter comment string 
  if (!cmt.empty()) container["c"] = json::String (cmt.c_str());   //  "c" = string, vecter comment string 
  if (!dsp.empty()) container["d"] = json::String (dsp.c_str());   //  "d" = string, DSP Ref string  
  if (!lab.empty()) container["l"] = json::String (lab.c_str());   //  "l" = string, Label(s) string 
  if (!micro.empty()) container["m"] = json::String (micro.c_str());  //  "m" = string, Microinstruction string 
  if (!syc.empty()) container["s"] = json::String (syc.c_str());   //  "s" = string, Sync Ref string 
  if (!vec.empty()) container["v"] = json::String (vec.c_str());   //  "v" = string, Vector string
  if (!wft.empty()) container["w"] = json::String (wft.c_str());   //  "w" = string, Waveform Ref string 
  // fyi, "q" is a string which describes which fields have changed 

#if 0 // debug 
  std::stringstream streamy;
  json::Writer::Write( container, streamy); 
  std::string mystr = streamy.str();
  TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::JSONVec() = `%s`",  mystr.c_str() );
#endif
}
 
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


// read vector updates 

// how many vectors are in querylist
int PatternEditorServant::QueryVecNum() const {  
  return m_rdvec.Size();
}

// returns vector number from querylist index 
int PatternEditorServant::QueryVec( int nn ) const {
  json::Object qvec = m_rdvec[nn];
  int vnum=0, got=0;
  if ( JSONInt( qvec, "x", &got )) // fish out "x" = int, Index number 
    vnum = got;
  return vnum;
}

// returns headerid for querylist index
int PatternEditorServant::QueryVecHeaderId ( int nn ) const {
  json::Object qvec = m_rdvec[nn];
  int vsh=-1, got=0;
  if ( JSONInt( qvec, "n", &got )) // fish out "n" = int, SignalHeader handle 
    vsh = got;
  return vsh;
}

// number of changed fields
int PatternEditorServant::QueryVecFieldNum( int nn ) const {
  int num=0, got=0;
  std::string junk;
  json::Object qvec = m_rdvec[nn];

  if (JSONString( qvec, "q", junk)) //  "q" = string, list of letters/fields that changed 
    {
      num = junk.length(); // just count chars
    }
  return num;
}

// get a changed field number for index at querylist index 
int PatternEditorServant::QueryVecFieldIndex( int nn, int ff ) const {
  
  int num=0, got=0;
  std::string junk;
  json::Object qvec = m_rdvec[nn];
  
  if (JSONString( qvec, "q", junk)) //  "q" = string, list of letters/fields that changed 
    {
      if ( junk.at(ff) == 'n' ) return PTF_HEADER; // "n" = int, SignalHeader handle 
      if ( junk.at(ff) == 'l' ) return PTF_LABEL;  // "l" = string, Label(s) string 
      if ( junk.at(ff) == 'v' ) return PTF_VECTOR;  // "v" = string, Vector string
      if ( junk.at(ff) == 'w' ) return PTF_WFREF; // "w" = string, Waveform Ref string 
      if ( junk.at(ff) == 'm' ) return PTF_MICRO; // "m" = string, Microinstruction string 
      if ( junk.at(ff) == 'd' ) return PTF_DSP; // "d" = string, DSP Ref string  
      if ( junk.at(ff) == 's' ) return PTF_SYNC; // "s" = string, Sync Ref string 
      if ( junk.at(ff) == 'c' ) return PTF_COMMENT; // "c" = string, vecter comment string 
      if ( junk.at(ff) == 'a' ) return PTF_COMMENT_AFTER; // "a" = string, after vecter comment string  
      if ( junk.at(ff) == 'b' ) return PTF_COMMENT_BEFORE; // "b" = string, before vecter comment string
    }  
  return -1;
}
  

// returns field string for query field number, querylist index
const char *PatternEditorServant::QueryVecField ( int nn, int findex ) {
  int num=0, got=0;
  std::string junk;
  json::Object qvec = m_rdvec[nn];
  static char bitoa[32];
  switch ( findex ) // get index
    {
      case PTF_HEADER : {
        if (JSONInt( qvec, "n", &got))  // fish out "n" = int, SignalHeader handle 
          { 
            sprintf (bitoa, "%d", got); //convert to ascii...
            return ( (const char*) bitoa );
          }
        return NULL;
      } break;
      case PTF_LABEL : {
        if (JSONString( qvec, "l", junk)) //  "l" = string, Label(s) string 
          return junk.c_str();
      } break;
      case PTF_VECTOR : {
        if (JSONString( qvec, "v", junk)) //  "v" = string, Vector string
          return junk.c_str();
      } break;
      case PTF_WFREF : {
        if (JSONString( qvec, "w", junk))  //  "w" = string, Waveform Ref string 
          return junk.c_str();
      } break;
      case PTF_MICRO : {
        if (JSONString( qvec, "m", junk))  //  "m" = string, Microinstruction string 
          return junk.c_str();
      } break;
      case PTF_DSP : {
        if (JSONString( qvec, "d", junk))  //  "d" = string, DSP Ref string  
          return junk.c_str();
      } break;
      case PTF_SYNC : {
        if (JSONString( qvec, "s", junk))  //  "s" = string, Sync Ref string 
          return junk.c_str();
     } break;
      case PTF_COMMENT  : {
        if (JSONString( qvec, "c", junk))  //  "c" = string, vecter comment string 
          return junk.c_str();
      } break;
      case PTF_COMMENT_AFTER : {
        if (JSONString( qvec, "a", junk))  //  "a" = string, after vecter comment string  
          return junk.c_str();
      } break;
      case PTF_COMMENT_BEFORE : {
        if (JSONString( qvec, "b", junk))  //  "b" = string, before vecter comment string 
          return junk.c_str();
      } break;
    }
  return NULL;
}

void PatternEditorServant::QueryVec( int num,            // which number in block
                                     int *indx,          // returned index
                                     int *shid,          // returned signal header id
                                     std::string &lab,   // label string
                                     std::string &vec,   // vector string
                                     std::string &wft,   // wtfref string
                                     std::string &micro, // microinstruction string
                                     std::string &dsp,   // dspref string
                                     std::string &syc,   // syncref string
                                     std::string &cmt,   // comment string
                                     std::string &aftc,  // comment after string
                                     std::string &befc,  // comment before string
                                     int *changed        // returned what fields changed 
                                     ) 
{
  // clear strings before filling
  lab.clear();
  vec.clear();
  wft.clear();
  micro.clear();
  dsp.clear();
  syc.clear();
  cmt.clear();
  aftc.clear();
  befc.clear();


  int got=0;
  std::string junk;
  json::Object qvec = m_rdvec[num];
 
  if ( JSONInt( qvec, "x", &got))  // "x" = int,  index
    *indx = got; else *indx = -1;
  
  if ( JSONInt( qvec, "n", &got))  //  "n" = int, SignalHeader handle 
    *shid = got; else *shid = -1;
  
  if (JSONString( qvec, "l", junk)) //  "l" = string, Label(s) string 
    lab = junk.c_str(); 
  
  if (JSONString( qvec, "v", junk)) //  "v" = string, Vector string
    vec = junk.c_str();
  
  if (JSONString( qvec, "w", junk))  //  "w" = string, Waveform Ref string 
    wft = junk.c_str();
  
  if (JSONString( qvec, "m", junk))  //  "m" = string, Microinstruction string 
    micro = junk.c_str();
  
  if (JSONString( qvec, "d", junk))  //  "d" = string, DSP Ref string  
    dsp = junk.c_str();
  
  if (JSONString( qvec, "s", junk))  //  "s" = string, Sync Ref string 
    syc = junk.c_str();
  
  if (JSONString( qvec, "c", junk))  //  "c" = string, vecter comment string 
    cmt = junk.c_str();
  
  if (JSONString( qvec, "a", junk))  //  "a" = string, after vecter comment string  
    aftc = junk.c_str();
  
  if (JSONString( qvec, "b", junk))  //  "b" = string, before vecter comment string 
    befc = junk.c_str();

#if 0  
  if (JSONString( qvec, "q", junk)) //  "q" = string, list of letters/fields that changed 
    {
      got=0;
      for ( int nn=0; nn<junk.length(); nn++ )
        {
          if ( junk.at(nn) == 'n' ) got |= ( 1 <<  PTF_HEADER ); // "n" = int, SignalHeader handle 
          if ( junk.at(nn) == 'l' ) got |= ( 1 <<  PTF_LABEL);   // "l" = string, Label(s) string 
          if ( junk.at(nn) == 'v' ) got |= ( 1 <<  PTF_VECTOR);  // "v" = string, Vector string
          if ( junk.at(nn) == 'w' ) got |= ( 1 <<  PTF_WFREF);   // "w" = string, Waveform Ref string 
          if ( junk.at(nn) == 'm' ) got |= ( 1 <<  PTF_MICRO);   // "m" = string, Microinstruction string 
          if ( junk.at(nn) == 'd' ) got |= ( 1 <<  PTF_DSP);     // "d" = string, DSP Ref string  
          if ( junk.at(nn) == 's' ) got |= ( 1 <<  PTF_SYNC);    // "s" = string, Sync Ref string 
          if ( junk.at(nn) == 'c' ) got |= ( 1 <<  PTF_COMMENT); // "c" = string, vecter comment string 
          if ( junk.at(nn) == 'a' ) got |= ( 1 <<  PTF_COMMENT_AFTER);  // "a" = string, after vecter comment string  
          if ( junk.at(nn) == 'b' ) got |= ( 1 <<  PTF_COMMENT_BEFORE); // "b" = string, before vecter comment string
        }
      *changed = got;
    }
#else
  if ( JSONInt( qvec, "q", &got))  // "q" = int,  changed fields
    *changed = got; else *changed = -1;
#endif
      

}

// write vectors
void PatternEditorServant::SetVec( int indx,          // index
                                   int shid,          // signal header id
                                   const std::string &lab,   // label string
                                   const std::string &vec,   // vector string
                                   const std::string &wft,   // wtfref string
                                   const std::string &micro, // microinstruction string
                                   const std::string &dsp,   // dspref string
                                   const std::string &syc,   // syncref string
                                   const std::string &cmt,   // comment string
                                   const std::string &aftc,  // comment after string
                                   const std::string &befc)  // comment before string
{ 
  json::Object myvec;
  JSONVec( myvec, indx, shid, lab, vec, wft, micro, dsp, syc, cmt, aftc, befc);  
  m_wrvec.Insert( myvec );
}

// 153271 translate vector from one signal header format to another
void PatternEditorServant::TxVec( int handle,                 // handle for vector ( tool vector number )
				  int oldshid,                // old signal header id
				  const std::string &wftref,  // wtfid for vector
				  const std::string &oldvec,  // old vector string
				  int newshid )               // new signal header id
{
  TR_DEBUG5(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::TxVec (%d, %d, %s,  %s, %d)", 
            handle, oldshid,  wftref.c_str(), oldvec.c_str(), newshid );  
  // do the pattern stuff, pass on the results as specified...
  
  // get the current pattern
  SharedMemory::lock shmLock;
  PatternLV* gen_patlv_ptr = NULL;
  PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
  TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::TxVec(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
  if (parentPatternBlockPtr ) {
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::TxVec(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
    if (ti_pattern_ptr) {
      int domain_index = GetDomainIndex();
      TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
      gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
      TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::TxVec(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
    }
  }
  
  //  pattern system : convert alias string and then give back the results
  std::string newvec;
  //--------------------------------------------------------------------------------------------------
  // Translates the contents of the a vector from one SignalHeader to another without
  // saving the cellids into the workspace. The return result will be true upon success
  // and false if there was an error with the conversion. If the new header has more
  // pins than the current header, the pins will be filled with the DefaultVector contents.
  //-------------------------------------------------------------------------------------------------------
  bool got = gen_patlv_ptr->SubsetPinTranslateVector( oldvec,   //  const std::string& currVectorStr,
						      oldshid,  // const EV_HeaderId& currHeaderId,
						      wftref,   // const std::string& currWFTRefName,
						      newshid,  // const EV_HeaderId& newHeaderId,
						      newvec ); // std::string& newVectorStr);
  
  TR_DEBUG4(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::TxVec () conversion = %d, data = %d,%d,`%s`", 
	    got,  handle, newshid, newvec.c_str() );
  TxVecResult ( handle, newshid, newvec );  
}

void PatternEditorServant::TxVecResult( int handle,  // 153271 handle for vector ( tool vector number )
					int shid,    // new signal header id
					const std::string &vec ) // new vector string
{
  TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::TxVecResult (%d, %d, `%s` )", 
            handle, shid, vec.c_str() );  
  int found = false;
  // iterate thru array, look in object for ["n"] == myhandle just in case someone cant handle the handle
  json::Array::iterator its( m_txvec.Begin()), ite( m_txvec.End());
  for ( ; its != ite; ++its)
    {
      json::Object& obji = *its;
      if ( obji["x"] == json::UnknownElement(json::Number(handle)) )    // "x" is the index in the tool
        {
	  obji["n"] = json::Number(shid);         // "n" = int, signal header number
	  obji["v"] = json::String( vec );  // "v" = string, Vector string
	  found = true; // no more encoding necessary
	}
    }
  // if the object is not found, create an object and encode the stuff
  if (!found)
    {
      json::Object myobject; // make an object
      myobject["x"] = json::Number(handle);      // "x" = vector number in the tool
      myobject["n"] = json::Number(shid);        // "n" = int, signal header number
      myobject["v"] = json::String( vec ); // "v" = string, Vector string
      m_txvec.Insert(myobject);  // and insert it into the array 
    }
}

void PatternEditorServant::clear_translation_results()  // 153271 clears the json::array of translations
{
  TR_DEBUG0(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::clear_translation_results()" );  
  m_txvec.Clear();
}

void PatternEditorServant::submit_translation_results() // 153271 sends the json::array back to caller
{
  TR_DEBUG1(EV_SID_SPARE1, BIT_24, 0,
            "Enter PatternEditorServant::submit_translation_results() for %d entries",
	    m_txvec.Size() );
  
  if ( m_txvec.Size() > 0 )  // take m_wrval, wrap it in a pattern object ( if nec )
    {                        // and send it down the line
      PatternBlock *pb = (PatternBlock*)GetParent();   
      json::Object updobj;  // the message object
      json::Object pattrn;  // the pattern container object
      
      updobj["command"] = json::String("Update");
      updobj["resource"] = json::String(GetName());
      updobj["view"] = json::Number(GetHandle());
      updobj["rows"] = json::Number(GetNumberRows());
      updobj["hdrs"] = json::Number(GetNumberHeaders());
      updobj["scan"] = json::Number(GetPatVar(POV_SCAN)); // is this a scan pattern
      updobj["domain"] = json::Number(GetDomainIndex());
      updobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id
      pattrn["translation"] = m_txvec; // assign the post translation array
      updobj["pattern"] = pattrn;      // assign pattern block
      try
        {
          std::stringstream stream;
          json::Writer::Write(updobj, stream); 
          m_response = stream.str();
          TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, 
                    "PatternEditorServant::submit_translation_results(%s) `%s`, pb=%X",
                    GetName().c_str(), m_response.c_str(), pb );
          if (pb)
            {
              BlockNotify *bn = pb->GetNotify(); 
              if (bn) 
                {
                  if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                    {
                      TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, 
                                "PatternEditorServant::submit_translation_results (%s), pb=%X, sent `%s` ",
                                GetName().c_str(), pb, m_response.c_str()  );
                      m_response.clear(); 
                      clear_validation_results();  // clean up some
                    }
                }
            }
        }
      catch (exception& e) {
        std::cout << "FAIL table submit_translation_results() " << e.what() << std::endl;
        m_response.clear();
      }
      catch (...) {
        std::cout << "FAIL table submit_translation_results() for " << m_response  << std::endl;
        m_response.clear();
      }
    }
} 

// directive to insert vectors into the pattern
void PatternEditorServant::InsertVec( int at, int how_many ) {
  TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::InsertVec(%d, %d)", at, how_many );
}

// directive to delete vectors from the pattern
void PatternEditorServant::DeleteVec( int at, int how_many ) {
  TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::DeleteVec(%d, %d)",  at, how_many  );
}

// API to validate a vector string
// headerid is the header being used by the vector
// myvector is the vector number that the tool believes the vector is in the edit buffer,
//    the object doesnt care, the only thing it should do is pass it back.
// field is the specific field to check
// string is the current string to validate 
void PatternEditorServant::ValidateVec ( int myhandle, int headerid, PTField field, const char *string ) 
{
    TR_DEBUG6(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::ValidateVec (%d,%d,%d,`%s`) handle %x, domain %d",
             myhandle, headerid, (int)field, string?string:"NULL", GetHandle(), GetDomainIndex()  );
 
    SharedMemory::lock shmLock;
    PatternLV* gen_patlv_ptr = NULL;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::ValidateVec(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
    if (parentPatternBlockPtr ) {
        EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
        TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::ValidateVec(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
        if (ti_pattern_ptr) {
            int domain_index = GetDomainIndex();
            TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
            gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
            TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "PatternEditorServant::ValidateVec(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
        }
    }

    std::string str(string?string:"");
    bool valid = false;
    int labelatvector = -2;  // 152895  label validation support
    if (gen_patlv_ptr != NULL) {
    switch ( field ) // validation is only needed for these items 
      {
      case PTF_LABEL:          // 1 Label data field 
	{
	  // valid = gen_patlv_ptr->ValidateLabel(str);  -- stop doing this, the tool needs more information.
	  if (str.empty()) valid = false; // check #1 - is the string empty
	  if ( !str.empty() )  // check #2 - is there a label of this name somewhere?
	    { // these calls do not handle multiple labels per vector - fyi.
	      int phase = 0; 
	      labelatvector = gen_patlv_ptr->GetLabelLoc(str.c_str(), phase);
	      if (labelatvector > -1 )  valid = false; // mark it as fail, the tool will be checking it
	    }
	} 
	break;
      case PTF_WFREF:          // 3 WFRef data field
	  {                    // 155094 move WFREF validation to servant
	      if ( str.empty() && gen_patlv_ptr->GetDefaultWaveformRef() == NULL) valid = false;  // this is the old rule, and will need to change
	      else valid = true; 
	  }
	  break;
      case PTF_MICRO: {        // 4 Microinstructions data field
          if (IsScanHeaderId(headerid) == false) {
              valid = gen_patlv_ptr->ValidateMicroInstruction(str);
          }
          else {
              // For scan pattern, the micro-instruction contains background vector id
              valid = gen_patlv_ptr->IsValidBackgroundId(((string == NULL) || (*string == '\0')) ? NULL : string);
          }
      }
      break;
      case PTF_DSP:            // 5 DSPRef data field
          valid = true; break;
      case PTF_SYNC:           // 6 SyncRef data field 
          valid = true; break;
      case PTF_VECTOR: {       // 10 Vector Data field
          EV_HeaderId headerId(headerid);
          valid = gen_patlv_ptr->ValidateVectorAliases(headerId, str);

          // if the headerid is -1
          //
          if ( headerid == -1 )
	    ValidateResults ( 1, myhandle, field, str.c_str(), -1 );
        }
	break;
      case PTF_COMMENT :        // 153058 handle the creation of a comment as a 
      case PTF_COMMENT_BEFORE:  // passing condition, instead of a failure
      case PTF_COMMENT_AFTER :
          valid = true; break;
      default : break;
      }
    }
    if (valid == false) {
      ValidateResults ( 1, myhandle, field, str.c_str(), labelatvector );
    }
}

void PatternEditorServant::ValidateResults ( int passfail, int myhandle, PTField field, const char *string, int labelat ) // 152895
{ 
  TR_DEBUG6(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::ValidateResults (%d, %d,%d,`%s`,%d) sz=%d", passfail, myhandle, (int)field, string?string:"NULL", labelat, m_wrval.Size() );

  int found = false;
  
  // iterate thru array, look in object for ["n"] == myhandle so 
  // multiple fail states can be in a single vector
  json::Array::iterator its( m_wrval.Begin()), ite(m_wrval.End());
  for ( ; its != ite; ++its)
    {
      json::Object& obji = *its;
      if ( obji["n"] == json::UnknownElement(json::Number(myhandle)) ) // is the value == myhandle
        {
          found = true;  // and then encode the arg information
	  obji["f"] = json::Number(passfail); // "f" = vector failed int   1=fail,0=pass
	  obji["x"] = json::Number(field); // "x" = field number that was programmed
          switch ( field ) // validation reporting is different for some fields. 
            {
            case PTF_LABEL:          // 1 Label data field 
	      {
              obji["l"] = json::Number(1); // "l" = Label failed int 
	      if ( labelat > -1 )  // barnicle for label
		{
		  obji["a"] = json::Number(labelat); // "a" = label exists at vector 152895
		  obji["y"] = json::String(string?string:""); // "y" == typed label string
		}
	      }
              break;
            case PTF_WFREF:          // 3 WFRef data field  
              obji["w"] = json::Number(1); // "w" = Waveform Ref failed int
              break;
            case PTF_MICRO:          // 4 Microinstructions data field
              obji["m"] = json::Number(1); // "m" = Microinstruction failed int
              break;
            case PTF_DSP:            // 5 DSPRef data field
              obji["d"] = json::String(string?string:""); // "d" = string, DSP Ref string   
              break;
            case PTF_SYNC:           // 6 SyncRef data field 
              obji["s"] = json::String(string?string:""); // "s" = string, Sync Ref string 
              break;
            case PTF_VECTOR:         // 10 Vector Data field
              obji["v"] = json::String(string?string:""); // "v" = string, Vector string
              break;
            default : break;
            }
          TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0,
                    "PatternEditorServant::ValidateFailed() apply handle[%d], processed field[%d] `%s`",
                    myhandle, (int)field, string?string:"NULL" );         
          break;
        }
    }
  
  // if the object is not found, create an object and encode ["n"] and ["f"]
  if (!found)
    {
      json::Object myobject; // make an object
      myobject["n"] = json::Number(myhandle); // "n" = myvector number int  
      myobject["f"] = json::Number(passfail);   // "f" = vector failed int, 0=pass,1=fail   
      myobject["x"] = json::Number(field); // "x" = field number that was programmed
      // and then encode the arg information
      switch ( field ) // validation reporting is different for some fields. 
        {
        case PTF_LABEL:          // 1 Label data field 
	  {
	    myobject["l"] = json::Number(1); // "l" = Label failed int 
	    if (labelat > -1)
	      {
		myobject["a"] = json::Number(labelat); // "a" = label exists at vector 152895
		myobject ["y"] = json::String(string?string:""); // "y" == typed label string
	      }
	  }
          break;
        case PTF_WFREF:          // 3 WFRef data field  
          myobject["w"] = json::Number(1); // "w" = Waveform Ref failed int
          break;
        case PTF_MICRO:          // 4 Microinstructions data field
          myobject["m"] = json::Number(1); // "m" = Microinstruction failed int
          break;
        case PTF_DSP:            // 5 DSPRef data field
          myobject["d"] = json::String(string?string:""); // "d" = string, DSP Ref string   
          break;
        case PTF_SYNC:           // 6 SyncRef data field 
          myobject["s"] = json::String(string?string:""); // "s" = string, Sync Ref string 
          break;
        case PTF_VECTOR:         // 10 Vector Data field
          myobject["v"] = json::String(string?string:""); // "v" = string, Vector string
          break;
        default : break;
        }
      m_wrval.Insert(myobject);  // and insert it into the array 
    }
  TR_DEBUG6(EV_SID_SPARE1, BIT_24, 0, 
           "PatternEditorServant::ValidateFailed (%d,%d,`%s`,%d) %s done, sz=%d",
            myhandle, (int)field, string?string:"NULL", labelat, found?"set":"create", m_wrval.Size() );
}    

void PatternEditorServant::clear_validation_results()   // clears the json::array of failures
{
  TR_DEBUG0(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::clear_validation_results()" );
  m_wrval.Clear();
}

void PatternEditorServant::submit_validation_results()  // sends the json::array back to caller
{
  TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0,
            "Enter PatternEditorServant::submit_validation_results() for %d entries, handle %x, domain %d",
            m_wrval.Size(), GetHandle(), GetDomainIndex() );
  
  if ( m_wrval.Size() > 0 )  // take m_wrval, wrap it in a pattern object ( if nec )
    {                        // and send it down the line
      PatternBlock *pb = (PatternBlock*)GetParent();   
      json::Object updobj;  // the message object
      json::Object pattrn;  // the pattern container object

      updobj["command"] = json::String("Update");
      updobj["resource"] = json::String(GetName());
      updobj["view"] = json::Number(GetHandle());
      updobj["rows"] = json::Number(GetNumberRows());
      updobj["hdrs"] = json::Number(GetNumberHeaders());
      updobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
      updobj["domain"] = json::Number(GetDomainIndex());
      updobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id
      pattrn["validate"] = m_wrval; // assign the post validation array
      updobj["pattern"] = pattrn;   // assign pattern block
      try
        {
          std::stringstream stream;
          json::Writer::Write(updobj, stream); 
          m_response = stream.str();
          TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, 
                    "PatternEditorServant::submit_validation_results(%s) `%s`, pb=%X",
                    GetName().c_str(), m_response.c_str(), pb );
          if (pb)
            {
              BlockNotify *bn = pb->GetNotify(); 
              if (bn) 
                {
                  if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                    {
                      TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, 
                                "PatternEditorServant::submit_validation_results(%s), pb=%X, sent `%s` ",
                                GetName().c_str(), pb, m_response.c_str()  );
                      m_response.clear(); 
                      clear_validation_results();  // clean up some
                    }
                }
            }
        }
      catch (exception& e) {
        std::cout << "FAIL table submit_validation_results() " << e.what() << std::endl;
        m_response.clear();
      }
      catch (...) {
        std::cout << "FAIL table submit_validation_results() for " << m_response  << std::endl;
        m_response.clear();
      }
    }
}


//
// API get pattern object variable values VG
//
int PatternEditorServant::GetPatVar ( PO_VAR var ) const  
{
  TR_DEBUG3(EV_SID_SPARE1, BIT_24, 0, "Enter PatternEditorServant::GetPatVar(%d) handle %x, domain %d", (int)var, GetHandle(), GetDomainIndex()  );
  SharedMemory::lock shmLock;
  int value = -1;
  
  PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
  if (parentPatternBlockPtr == NULL) return (value);
  
  EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
  if (ti_pattern_ptr == NULL) return (value);
  
  int domain_index = GetDomainIndex();
  TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
  PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
  if (gen_patlv_ptr == NULL) return (value);
  
  switch(var)
    {
    case POV_ROWS: value = gen_patlv_ptr->GetPatternSize(); break;   // number of rows/vectors
    case POV_NHDR: value = gen_patlv_ptr->GetNumSignalHeadersDefined(); break;  // number of headers
    case POV_DHDR: value = gen_patlv_ptr->GetDefaultHeaderId();  break;  // default header
    case POV_SCAN: value = gen_patlv_ptr->IsScanPattern(); break;  // is scan pattern
    case POV_MDOM: value = ti_pattern_ptr->GetNumDomains(); break; // max pattern domain number 
    case POV_LAST: break;  // last enum 
    }
  
  TR_DEBUG2(EV_SID_SPARE1, BIT_24, 0, "Exit PatternEditorServant::GetPatVar(%d) = %d",(int)var, value  );
  return (value);
}    

void PatternEditorServant::FindReplaceVector(std::string& searchString, std::string& replaceString, int startField,
       int searchField, int startVec, int endVec, int startIndex, int endIndex, bool caseSensitive,
       bool regExpression, int replaceMode, bool vertical)
{
	SharedMemory::lock shmLock;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;
    int domain_index = GetDomainIndex();

    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(GetDomainIndex());
    if (gen_patlv_ptr)
    {
        if (vertical)
        {
            m_status = gen_patlv_ptr->SearchReplaceVert(searchString, replaceString, (UTLPatReplaceMode)replaceMode, startVec, endVec, 
                                                        startIndex, endIndex, caseSensitive, regExpression,
                                                        m_matchVec, m_matchIndex, m_matchLength, m_numOccurrences);
        }
        else
        {
            m_status = gen_patlv_ptr->SearchReplaceHorz(searchString, replaceString, (UTLPatReplaceMode)replaceMode, startField, searchField, 
                                                        startVec, endVec, startIndex, endIndex, caseSensitive, regExpression, m_matchVec,
                                                        m_matchField, m_matchIndex, m_matchLength, m_numOccurrences);
        }
    }
    //    cout << "status = " << m_status << ", matchFiled = " << m_matchField << ", matchVector = " << m_matchVec << endl;
}




// ---------------------------------------------------------------------------
// EditorTableServant "pattern.patedit.table"
// ---------------------------------------------------------------------------
EditorTableServant::EditorTableServant(UnisonBlockBase* obj, const std::string& name) :
  PatternEditorServant(obj, name),
  m_upd_id(0), 
  m_upd_n(0), 
  m_upd_max(0) // update id, n and max vars

{
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::EditorTableServant(%x, %s)", obj, name.c_str());
    // Intentionally left blank
}

EditorTableServant::~EditorTableServant()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::~EditorTableServant()", GetName().c_str());
    // Intentionally left blank
}

int EditorTableServant::GetNumberRows() const
{
   TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::GetNumberRows (%s) domain %d ", GetName().c_str(), GetDomainIndex());
    SharedMemory::lock shmLock;
    // Get the source pattern. Get the size of the pattern.
    EditorTableServant* non_const_this = (EditorTableServant*)this;
    non_const_this->m_vec = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (m_vec);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (m_vec);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (m_vec);
    non_const_this->m_vec = gen_patlv_ptr->GetPatternSize();
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Exit  EditorTableServant::GetNumberRows (%s) = %d", GetName().c_str(), m_vec);
    return (m_vec);
}

int EditorTableServant::GetNumberHeaders() const
{
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::GetNumberHeaders (%s) domain %d ",GetName().c_str(), GetDomainIndex() );
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of SignalHeader records.
    EditorTableServant* non_const_this = (EditorTableServant*)this;
    non_const_this->m_headers = 0;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (m_headers);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (m_headers);
    int domain_index = GetDomainIndex();
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
    PatternLV* gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
    if (gen_patlv_ptr == NULL) return (m_headers);
    non_const_this->m_headers = gen_patlv_ptr->GetNumSignalHeadersDefined();
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Exit  EditorTableServant::GetNumberHeaders (%s) = %d",GetName().c_str(), m_headers);
    return (m_headers);
}

// int EditorTableServant::SetAdapterString(const std::string& str)
// {
//     TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::SetAdapterString(%s) `%s` ", GetName().c_str(), str.c_str());
//     if (!isJSON(str)) return 1; // we shouldnt be sending crap to the servants   
//     try {
//         json::Object directive;
//         std::istringstream myiss(str);
//         json::Reader::Read(directive, myiss);

//         //  find out what was sent and do something about it 
//         std::string mycmd;
//         if (JSONString(directive, "command", mycmd)) {
//             if (mycmd.compare("Initialize") == 0 ) CommandInit(directive); 
//             if (mycmd.compare("Read")       == 0 ) CommandRead(directive); 
//             if (mycmd.compare("Update")     == 0 ) CommandUpdate(directive); 

//             generate_response(mycmd);
//         }
//     }
//     catch (json::Reader::ParseException& ee) {
//         std::cout << "FAILED JSON reading command for " << m_name << std::endl;
//         return 1;
//     }
//     catch (exception& e) {
//         std::cout << "FAIL SetAdapterString () " << e.what() << std::endl;
//     }
//     return 0;
// }

// int EditorTableServant::GetAdapterString(std::string &str) const
// {
//     str = m_response;
//     TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::GetAdapterString(%s) `%s` ", GetName().c_str(), str.c_str());
//     return 0;  
// }

void EditorTableServant::generate_response(const std::string &str)
{
    TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::generate_response(%s) `%s` domain %d ", GetName().c_str(), str.c_str(), GetDomainIndex() );
    PatternBlock *pb = (PatternBlock*)GetParent();
    //  std::cout << "*** " << m_name << " gen a response for " << str << std::endl;
    if (str.compare("Initialize") == 0) {
        json::Object initobj;
        initobj["command"] = json::String("Initialize");
        initobj["resource"] = json::String(GetName());
        initobj["view"] = json::Number(GetHandle());
        initobj["rows"] = json::Number(GetNumberRows());
        initobj["hdrs"] = json::Number(GetNumberHeaders());
        initobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
        initobj["domain"] = json::Number(GetDomainIndex());
        initobj["defhdr"] = json::Number(GetPatVar(POV_DHDR) ); // what is the default header id
	std::vector <std::string> dnames;  // 152038 stuff the flat list of domain names inro the message header
	std::vector <int>gnums; // 152653 group numbers
	std::vector <int>rats; // 152653 ratios
	int nd = GetDomainNames ( dnames, gnums, rats );
	if ( nd > 0 )
	  {
	    json::Array dnm;
	    int nn=0;
	    for ( nn=0; nn<nd; nn++) dnm.Insert( json::String (dnames[nn]) ); 
	    initobj["domnames"] = dnm;
	    json::Array gnm;
	    for ( nn=0; nn<nd; nn++) gnm.Insert( json::Number ( gnums[nn]) ); 
	    initobj["domnums"] = gnm; // 152653
	    json::Array raa;
	    for ( nn=0; nn<nd; nn++) raa.Insert( json::Number ( rats[nn]) ); 
	    initobj["domrats"] = raa; // 152653
	  }
        if (pb) 
          {
            std::string typname;
            if ( pb->GetObjectType(typname)==0 ) 
              initobj["type"] = json::String(typname);  // what type of pattern 
          }

        try {
            std::stringstream stream;
            json::Writer::Write( initobj, stream);
            m_response = stream.str();
            TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::generate_response(%s) initd `%s` pb=%x ", GetName().c_str(), m_response.c_str(), pb);
            if (pb) {
                BlockNotify *bn = pb->GetNotify(); 
                if (bn) {
                    if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                        m_response.clear();
                }
            }
        }
        catch (exception& e) {
            std::cout << "FAIL generate_response() " << e.what() << std::endl;
            m_response.clear();
            TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::generate_response(%s) initd failed why=%s", GetName().c_str(), e.what());
        }
        catch (...) {
            TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::generate_response(%s) initd failed", GetName().c_str());
            m_response.clear();
        }  
    }
    else if (str.compare("Read") == 0) {
        try {
            std::stringstream stream;
            json::Writer::Write(readobj, stream);  // use prefilled readobj
            m_response = stream.str();
            TR_DEBUG4(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::generate_response(%s) pb=%x, readd %d bytes as `%s`", GetName().c_str(), pb, m_response.length(), m_response.c_str() );
            if (pb) {
                BlockNotify *bn = pb->GetNotify(); 
                if (bn) {
                    if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
                        m_response.clear(); 
                }
            }
        }
        catch (exception& e) {
            std::cout << "FAIL table generate_response() " << e.what() << std::endl;
            m_response.clear();
        }
        catch (...) {
            m_response.clear();
        }
    }
    else if (str.compare("Update") == 0) {

      json::Object updobj;
      updobj ["command"] = json::String("Update");
      updobj ["resource"] = json::String(GetName());
      updobj ["view"] = json::Number(GetHandle());
      updobj ["rows"] = json::Number(GetNumberRows());
      updobj ["hdrs"] = json::Number(GetNumberHeaders());
      updobj ["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
      updobj["domain"] = json::Number(GetDomainIndex());
      updobj["defhdr"] = json::Number(GetPatVar(POV_DHDR) ); // what is the default header id

      if ( m_upd_id > 0 ) // update mess if update id  > 0 and  n==max
        {
          updobj ["utid"] = json::Number(m_upd_id);
          updobj ["uptn"] = json::Number(m_upd_n);
          updobj ["umax"] = json::Number(m_upd_max);
        } 

      try {
        std::stringstream stream;
        json::Writer::Write(updobj, stream);  // use prefilled readobj
        m_response = stream.str();
        TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::generate_response(%s) updated `%s` pb=%x ", GetName().c_str(), m_response.c_str(), pb);
        if (pb) {
          BlockNotify *bn = pb->GetNotify(); 
          if (bn) {
            if (bn->NotifyString(BLOCK_MESSAGE_START, -1, -1, -1, m_response) == 1)
              m_response.clear(); 
          }
        }
      }
      catch (exception& e) {
        std::cout << "FAIL table generate_response() " << e.what() << std::endl;
        m_response.clear();
      }
      catch (...) {
        m_response.clear();
      }

    }
}

// report contents
void EditorTableServant::DebugDump(const std::string &str) const   // report
{
    fprintf (stderr, "EditorTableServant::DebugDump(%s) this=%p\n", str.c_str(), this);
    std::string rep;
    GetAdapterString (rep);
    fprintf (stderr, "\tEditorTableServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
}

// initialize command with args
void EditorTableServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::CommandInit(%s)", GetName().c_str());
    int rdint = 0;
    if (JSONInt(jsonobj, "view", &rdint))  // view handle is needed to identify servants of the same type
        SetHandle(rdint);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandInit() : handle %x domain_index = %d", GetHandle(), GetDomainIndex() );

    if (JSONInt(jsonobj, "vecrange", &rdint)) // may have sent down new range
        m_vrange = rdint;

//     // Fill up the table with initial values
//     CommandRead(jsonobj);
}

bool EditorTableServant::GetVectorInformation(PatternLV* patternPtr, int vectorNum, int& signalHeaderId, std::string& vectorLabelStr, std::string& vectorAliasStr, std::string& vectorWFTRefStr, std::string& vectorMicroInstrStr, std::string& vectorDSPRefStr, std::string& vectorSyncRefStr, std::string& vectorBeforeCommentStr, std::string& vectorCommentStr, std::string& vectorAfterCommentStr)
{
    bool status = false;
    if ((patternPtr != NULL) && (vectorNum >= 0)) {
        status = true;
        // Step 0: Init all the return pointer to NULL
        signalHeaderId = -1;

        // step 0 dont fetch past the end of the pattern VG
        if ( vectorNum >= patternPtr->GetPatternSize() )
            return false;

        // Step 1: Get vector label information
        patternPtr->GetLabel(vectorNum, vectorLabelStr);
        // Step 2, 3: Get vector alias, WFTRef and signal header information
        signalHeaderId = (int)(patternPtr->GetSignalHeaderId(vectorNum));
        patternPtr->GetVectorAliases(vectorNum, vectorAliasStr);
        patternPtr->GetWFRef(vectorNum, vectorWFTRefStr);
        // Step 4: Get micro-instruction information
        if (IsScanHeaderId(signalHeaderId) == false) {
            patternPtr->GetMicroInstruction(vectorNum, vectorMicroInstrStr);
        }
        else {
            // Scan pattern do not have micro-instructions, instead place background vector in vectorMicroInstrStr
            const char *bkVecId = patternPtr->GetVectorBackgroundId(vectorNum);
            vectorMicroInstrStr = (bkVecId != NULL) ? bkVecId : "";
        }
        // Step 5: Get vector dsp information
        patternPtr->GetPinReferences(vectorNum, vectorDSPRefStr);
        // Step 6: Get vector sync reference information
        patternPtr->GetSyncRefs(vectorNum, vectorSyncRefStr);
        // Step 7: Get before vector comment, vector comment and after vector comment
        patternPtr->GetComment(vectorNum, EV_COMMENT_BEFORE_VECTOR, vectorBeforeCommentStr);
        if (!vectorBeforeCommentStr.empty()) vectorBeforeCommentStr += "\n";
        patternPtr->GetComment(vectorNum, EV_COMMENT_AT_VECTOR,     vectorCommentStr);
        if (!vectorCommentStr.empty()) vectorCommentStr += "\n";
        patternPtr->GetComment(vectorNum, EV_COMMENT_AFTER_VECTOR,  vectorAfterCommentStr);
        if (!vectorAfterCommentStr.empty()) vectorAfterCommentStr += "\n";
    }
    TR_DEBUG12(EV_SID_SPARE1, BIT_20, 0, "GetVectorInformation(PatPtr=%X,Vector=%d): HeaderId: %d, Label: <%s>, Vector: <%s>, WFTRef: <%s>, MicroInstr: <%s>, DSPRef: <%s>, SyncRef: <%s>, Comments: <%s> <%s> <%s>", patternPtr, vectorNum, signalHeaderId, (vectorLabelStr.c_str() != NULL) ? vectorLabelStr.c_str() : "NULL", (vectorAliasStr.c_str() != NULL) ? vectorAliasStr.c_str() : "NULL", (vectorWFTRefStr.c_str() != NULL) ? vectorWFTRefStr.c_str() : "NULL", (vectorMicroInstrStr.c_str() != NULL) ? vectorMicroInstrStr.c_str() : "NULL", (vectorDSPRefStr.c_str() != NULL) ? vectorDSPRefStr.c_str() : "NULL", (vectorSyncRefStr.c_str() != NULL) ? vectorSyncRefStr.c_str() : "NULL", (vectorBeforeCommentStr.c_str() != NULL) ? vectorBeforeCommentStr.c_str() : "NULL", (vectorCommentStr.c_str() != NULL) ? vectorCommentStr.c_str() : "NULL", (vectorAfterCommentStr.c_str() != NULL) ? vectorAfterCommentStr.c_str() : "NULL");
    return (status);
}

// read command with args
void EditorTableServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::CommandRead(%s) handle %x, domain %d", GetName().c_str(), GetHandle(), GetDomainIndex());

    readobj.Clear();  // clear it out for re-use, nen encode heading info

    readobj["command"] = json::String("Read");
    readobj["resource"] = json::String(GetName());
    readobj["view"] = json::Number(GetHandle());
    readobj["rows"] = json::Number(GetNumberRows());
    readobj["hdrs"] = json::Number(GetNumberHeaders());
    readobj["scan"] = json::Number(GetPatVar(POV_SCAN));   // is this a scan pattern
    readobj["domain"] = json::Number(GetDomainIndex());
    readobj["defhdr"] = json::Number(GetPatVar(POV_DHDR)); // what is the default header id


    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () view=%d", GetHandle());
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () rows=%d", GetNumberRows());
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () hdrs=%d", GetNumberHeaders());
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () scan =%d", GetPatVar(POV_SCAN));
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () domain=%d", GetDomainIndex());
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () defhdr =%d", GetPatVar(POV_DHDR));

    int rdint = 0;
    int readheader = -2; // -2 = unspecified, -1 means all, 0-n is the header number
    int onevec = -2;     // if 0-n, return only this vector, if -1, read a range
    int vecstart = -2;   // if 0-n, read n + m_vec_range vectors

    if (JSONInt(jsonobj, "hdr", &rdint)) // we want to read header(s)
        readheader = rdint;
    if (JSONInt(jsonobj, "vec", &rdint)) // we want to read a vector
        onevec = rdint;
    if (JSONInt(jsonobj, "vecstart", &rdint)) // we want to read a range of vectors
        vecstart = rdint;
    if (JSONInt(jsonobj, "vecrange", &rdint)) 
        m_vrange = rdint;

    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () hdr=%d", readheader);
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () vec=%d", onevec);
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () vecstart=%d", vecstart);
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead () vecrange=%d", m_vrange );

    PatternLV* gen_patlv_ptr = NULL;
 
    if ((readheader > -2) || (onevec > -2) || (vecstart> -2)) {  // we want something, get the pattern pointer
        SharedMemory::lock shmLock;
        PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
        TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
        if (parentPatternBlockPtr ) {
            EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
            TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
            if (ti_pattern_ptr) {
                int domain_index = GetDomainIndex();
                TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
                gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
                TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
            }
        }
    }

    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);

    if (gen_patlv_ptr) {  // if there is no object, there will be no pattern section
        json::Object apat;  // the pattern container object, 
        m_wrvec.Clear(); // remove old content
        readobj["pattern"] = apat; // get the description of what to read 

        if (readheader > -2) {  // we want to read header(s)
            SharedMemory::lock shmLock;
            TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead (%x) hdr=%d", gen_patlv_ptr, readheader);
            for (int nn = 0; nn < m_headers; ++nn) {
                EV_HeaderId headerid = gen_patlv_ptr->GetSignalHeadersId(nn);
                if ((readheader != -1) && (readheader != (int)headerid)) {
                    continue; // with next for (int nn = 0; ...)
                }
                EVO_SignalHeader *tmpHdr = headerid.GetHeader();
                TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) tmpHdr[%d]=%X", GetName().c_str(), nn, tmpHdr);
                JSONHeader(apat, tmpHdr, gen_patlv_ptr);
            }
        }

        if ((onevec > -2) || (vecstart > -2)) {  // the ui wants some vectors
            SharedMemory::lock shmLock;  
            if (onevec > -1) {  // only one vector is requested
                // encode vec[onevec]
                int signalHeaderId = -1;
                std::string vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorBeforeCommentStr, vectorCommentStr, vectorAfterCommentStr;
                if (GetVectorInformation(gen_patlv_ptr, onevec, signalHeaderId, vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorBeforeCommentStr, vectorCommentStr, vectorAfterCommentStr) == true) {
                    SetVec( onevec, signalHeaderId, vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorCommentStr, vectorAfterCommentStr, vectorBeforeCommentStr);
                }
            }
            else if (vecstart > -1) {  // a range of vectors is requested
                // encode vec[vecstart - vecstart + m_vrange]
                for (int vectorIndex = vecstart; vectorIndex < (vecstart + m_vrange); ++vectorIndex) {
                    // encode vec[vecstart] to vec[vecstart+m_vrange]
                    int signalHeaderId = -1;
                    std::string vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorBeforeCommentStr, vectorCommentStr, vectorAfterCommentStr;
                    if (GetVectorInformation(gen_patlv_ptr, vectorIndex, signalHeaderId, vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorBeforeCommentStr, vectorCommentStr, vectorAfterCommentStr) == true) {
                        SetVec( vectorIndex, signalHeaderId, vectorLabelStr, vectorAliasStr, vectorWFTRefStr, vectorMicroInstrStr, vectorDSPRefStr, vectorSyncRefStr, vectorCommentStr, vectorAfterCommentStr, vectorBeforeCommentStr);
                        TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandRead(%s) vec[%d] encoded ", GetName().c_str(),  vectorIndex);
                    }
                }
            }
            apat["vecters"] = m_wrvec;
        }
        readobj["pattern"] = apat;
     }
}

// update command with args
void EditorTableServant::CommandUpdate(const json::Object& jsonobj)
{
    TR_DEBUG3(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::CommandUpdate(%s) handle %x, domain %d",GetName().c_str(), GetHandle(), GetDomainIndex());
    int rdint = 0;
    int readheader = -1; // -1 means all, 0-n is the header number
    int onevec = -1;     // if 0-n, return only this vector, if -1, read a range
    int vecstart = -1;   // if 0-n, read n + m_vec_range vectors
    //int isscan = 0;
    int domain = 0;
    //int defhdr = 0;

    if ( JSONInt(jsonobj, "scan", &rdint ))  // read any headers ?
         /*isscan = rdint*/;
    if ( JSONInt(jsonobj, "domain", &rdint ))  // read any headers ?
        domain   = rdint;
    if ( JSONInt(jsonobj, "defhdr", &rdint ))  // read any headers ?
         /*defhdr = rdint*/;
      
    if ( JSONInt(jsonobj, "hdr", &rdint ))  // read any headers ?
        readheader = rdint;
    if ( JSONInt(jsonobj, "vec", &rdint )) // one vector
        onevec = rdint;
    if ( JSONInt(jsonobj, "vecstart", &rdint ))  // vectors
        vecstart = rdint;
    if ( JSONInt(jsonobj, "vecrange", &rdint ))
        m_vrange = rdint;
    
    if ( JSONInt(jsonobj, "utid", &rdint )) // update workspace transaction id 
      m_upd_id  = rdint;
    else m_upd_id = 0; // if not read, clear it.

    if ( JSONInt(jsonobj, "uptn", &rdint )) // transaction block n
      m_upd_n  = rdint;
    if ( JSONInt(jsonobj, "umax", &rdint )) // transaction blocks max
      m_upd_max  = rdint;
    
    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() domain=%d vs %d", domain, GetDomainIndex() );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() hdr=%d", readheader );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() vec=%d", onevec );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() vecstart=%d", vecstart );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() vecrange=%d", m_vrange );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() utid=%d", m_upd_id );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() uptn=%d", m_upd_n );
    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() umax=%d", m_upd_max );

    PatternLV* gen_patlv_ptr = NULL;
    std::set<int> insertLocations;
 
    if ((readheader > -2) || (onevec > -2) || (vecstart> -2)) {  // we want something, get the pattern pointer
        SharedMemory::lock shmLock;
        PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
        TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate(%s) get parentPatternBlockPtr=%X", GetName().c_str(), parentPatternBlockPtr);
        if (parentPatternBlockPtr ) {
            EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
            TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate(%s) get ti_pattern_ptr=%X", GetName().c_str(), ti_pattern_ptr);
            if (ti_pattern_ptr) {
                int domain_index = GetDomainIndex();
                TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "    %s: domain_index = %d", GetName().c_str(), domain_index);
                gen_patlv_ptr = ti_pattern_ptr->GetGenericPatternLVI(domain_index);
                TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate(%s) get gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);
            }
        }
    }

    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate(%s) gen_patlv_ptr=%X", GetName().c_str(), gen_patlv_ptr);

    if (readheader > -1 ) {  // we want something
        // get the header changes
    }
    if ((onevec > -1) || (vecstart> -1)) {  // we want something
      // get the vector changes
    }

    json::Object apat;
    if ( JSONObject( jsonobj, "pattern", apat) )  // open the pattern container
      {
        SharedMemory::lock shmLock;
        json::Array ahdr;
        if (JSONArray ( apat, "headers", ahdr  ) )  // update headers
          {
            // none defined for this servant yet, done in other servants ...
          }

        json::Array amap;
	int istatus = 0;
        if (JSONArray ( apat, "maps", amap  ) )  // updateworkspace ins/del map
          {
            TR_DEBUG4(EV_SID_SPARE1, BIT_15, 0, 
                      "EditorTableServant::CommandUpdate() there are %d ins/dels to process, utid=%d, uptn=%d, umax=%d",
                      amap.Size(), m_upd_id, m_upd_n, m_upd_max );
            
            int nn=0, dd=0, ii=0, num=0, conv=0;
            for ( nn=0; nn< amap.Size(); nn++)
              {
                dd = -1; 
                ii = -1;
                const json::Object aaa = amap[nn];
                if ( JSONInt( aaa, "n", &conv ))  // "n" = number of items
                  num = conv;
                if ( JSONInt( aaa, "d", &conv ))  // "d" = delete at vector 
                  dd = conv;
                if ( JSONInt( aaa, "i", &conv ))  // "i" = insert at vector 
                  ii = conv;
                // and preform the service now.
                if ( dd > -1 ) {
                    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::DeleteVector(%d, %d)", dd, num );
                    istatus = gen_patlv_ptr->DeleteVector(dd, num);
                }
                else if ( ii > -1 ) {
                    TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "Enter EditorTableServant::InsertVector(%d, %d)", ii, num );
		    
		    for (int index = 0; index < num; index++) {
			insertLocations.insert(ii+index);
		    }
                    istatus = gen_patlv_ptr->InsertVector(ii, num);
                }
              }  
          }
        
        if (istatus == 0 && JSONArray ( apat, "vecters", m_rdvec ) )
          {
            TR_DEBUG4(EV_SID_SPARE1, BIT_15, 0, 
                      "EditorTableServant::CommandUpdate() there are %d vectors to update, utid=%d, uptn=%d, umax=%d",
                      QueryVecNum(), m_upd_id, m_upd_n, m_upd_max );
            
            // read out the information with :
            //    virtual int QueryVecNum() const;  // how many vectors are in querylist
            // int QueryVec( int ) const; // returns vector number from querylist at index 
            // int QueryVecHeaderId ( int ) const;  // returns headerid for querylist index
            // int QueryVecFieldNum( int ) const; // number of changed fields
            // int QueryVecFieldIndex( int, int ) const; // get a changed field number for index at querylist index 
            // const char *QueryVecField ( int, int ); // returns field string for query field number, querylist index

            int nn=0;
            int indx=0, shid=0, chg=0;
            std::string lbstr, vecstr, wftstr, ucdstr, dspstr, synstr;
            std::string c1, c2, c3;
            
            for ( nn=0; nn<QueryVecNum(); nn++)
              {
                QueryVec( nn,     // which number in block
                          &indx,  // returned index
                          &shid,  // returned signal header id
                          lbstr,  // ptr to label string
                          vecstr, // ptr to vector string
                          wftstr, // ptr to wtfref string
                          ucdstr, // ptr to microinstruction string
                          dspstr, // ptr to dspref string
                          synstr, // ptr to syncref string
                          c1,     // ptr to comment string
                          c2,     // ptr to comment after string
                          c3,     // ptr to comment before string
                          &chg ); // return what fields changed         
                
                TR_DEBUG12(EV_SID_SPARE1, BIT_15, 0, 
                          "EditorTableServant::CommandUpdate() vec[%d] = ^%d^%d^%s^%s^%s^%s^%s^%s^%s^%s^%s^",
                          nn, indx, shid, 
                           lbstr.c_str(),
                          vecstr.c_str(),  
                          wftstr.c_str(),  
                          ucdstr.c_str(),  
                          dspstr.c_str(), 
                          synstr.c_str(),  
                          c1.c_str(),     
                          c2.c_str(),     
                          c3.c_str());
                TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() QueryVec() chg flag = 0x%08x", chg);
		
		int op_action = false;

                if (gen_patlv_ptr != NULL) {
		  if (chg & ( 1 <<  PTF_HEADER )) {
		     op_action = gen_patlv_ptr->SetSignalHeaderId(indx, shid);
                  }
                  if (chg & ( 1 <<  PTF_LABEL )) {
		    op_action =  gen_patlv_ptr->SetLabel(indx, lbstr);
		  }
		  if (chg & ( 1 <<  PTF_VECTOR )) {
		     std::set<int>::iterator insertIter = insertLocations.find(indx);
		     if (insertIter == insertLocations.end())
                op_action = gen_patlv_ptr->SetVectorAliases(indx, vecstr);
		     else
                op_action = (gen_patlv_ptr->ChangeWaveformRef(indx, vecstr.c_str(), wftstr.c_str()) == 0) ? true : false;
		  }
		  if (chg & ( 1 <<  PTF_WFREF )) {
		    op_action =  gen_patlv_ptr->SetWFTRef(indx, wftstr);
		  }
		  if (chg & ( 1 <<  PTF_MICRO )) {
		    if (IsScanHeaderId(shid) == false) {
		       op_action = gen_patlv_ptr->SetMicroInstruction(indx, ucdstr);
		    }
		    else {
		      // For scan vectors, micro instruction field contains background vector id
		      op_action =  gen_patlv_ptr->SetVectorBackgroundId(indx, ucdstr.c_str());
		    }
                  }
                  if (chg & ( 1 <<  PTF_DSP )) {
                     op_action = gen_patlv_ptr->SetPinReferences(indx, dspstr);
		  }
		  if (chg & ( 1 <<  PTF_SYNC )) {
		     op_action = gen_patlv_ptr->SetSyncRefs(indx, synstr);
		  }
		  if (chg & ( 1 <<  PTF_COMMENT )) {
		     op_action = gen_patlv_ptr->SetComment(indx, EV_COMMENT_AT_VECTOR, c1);
                  }
                  if (chg & ( 1 <<  PTF_COMMENT_AFTER )) {
		     op_action = gen_patlv_ptr->SetComment(indx, EV_COMMENT_AFTER_VECTOR, c2);
                  }
		  if (chg & ( 1 <<  PTF_COMMENT_BEFORE )) {
		     op_action = gen_patlv_ptr->SetComment(indx, EV_COMMENT_BEFORE_VECTOR, c3);
                  }
                }
		TR_DEBUG2(EV_SID_SPARE1, BIT_15, 0, "EditorTableServant::CommandUpdate() QueryVec() chg flag = 0x%08x, op_action = %d", chg, op_action );
              }
          }

        json::Array aval;
        if (istatus == 0 && JSONArray ( apat, "validate", aval ) )
          {
            TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, 
                      "EditorTableServant::CommandUpdate() there are %d validates to process",
                      aval.Size() );

            clear_validation_results(); // clear the results object

            int nn=0, hh=0, vv=0, ff=0, conv=0;
            std::string str;
            for ( nn=0; nn< aval.Size(); nn++)
              {
                const json::Object aaa = aval[nn];
                if ( JSONInt( aaa, "n", &conv ))  // "n" = myhandle number int
                  vv = conv;
                if ( JSONInt( aaa, "h", &conv ))  // "h" = headerid int
                  hh = conv;
                if ( JSONInt( aaa, "f", &conv ))  // "f" = field int
                  ff = conv;
                JSONString( aaa, "s", str);       //  "s" = check string
                TR_DEBUG5(EV_SID_SPARE1, BIT_15, 0, 
                          "EditorTableServant::CommandUpdate() validate[%d] %d,%d,%d,`%s`",
                          nn, vv, hh, ff, str.c_str() );

                ValidateVec ( vv, hh, (PTField)ff, str.c_str() ); // and the checks will be done
              }
              submit_validation_results(); // and the results are sent back to the tool
          }

	json::Array atxv;
	if ( JSONArray ( apat, "translation", atxv ) )  // 153271 vector alias translation
	  {
	    TR_DEBUG1(EV_SID_SPARE1, BIT_15, 0, 
		      "EditorTableServant::CommandUpdate() there are %d translation(s) to process",
		      atxv.Size() );
	    clear_translation_results (); // clear the results object
	
	    int nn=0, xx=0, hh=0, ff=0, conv=0;
	    std::string vstr,wstr;
	    for ( nn=0; nn< atxv.Size(); nn++)
	      {
		const json::Object aaa = atxv[nn];
		if ( JSONInt( aaa, "x", &conv ))  // "x" = myhandle number int
		  xx = conv;
		if ( JSONInt( aaa, "n", &conv ))  // "n" = headerid int
		  hh = conv;
		JSONString( aaa, "w", wstr);       //  "w" = wftid anme
		JSONString( aaa, "v", vstr);       //  "v" = vector string
		if ( JSONInt( aaa, "f", &conv ))  // "f" = headerid to convert to
		  ff = conv;
		TR_DEBUG5(EV_SID_SPARE1, BIT_15, 0, 
			  "EditorTableServant::CommandUpdate() translation of [%d] %d, `%s`,`%s`, %d",
			  xx, nn, wstr.c_str(), vstr.c_str(), ff );
		TxVec( xx, hh, wstr.c_str(), vstr.c_str(), ff ); // send off to pattern-land for conversion
	      }  
	    submit_translation_results(); // and the results are sent back to the tool
	  }

      }
}
 
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// "pattern.mtd.table"
MTDSetupServant::MTDSetupServant(UnisonBlockBase* obj, const std::string& name) :
    PatternTableServant(obj, name),
    m_header_attr_handle(-1),
    m_readonly_attr_handle(-1)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "MTDSetupServant::MTDSetupServant(name = %s)", GetName().c_str());

    // Create and configure unique attributes for use
    UIAttr *header_attr = new UIAttr();
    if (header_attr != NULL) {
        header_attr->setType(uiHeader);
    }
    UIAttr *readonly_attr = new UIAttr();
    if (readonly_attr != NULL) {
        readonly_attr->setType(uiReadOnly); 
    }
    m_header_attr_handle = AddAttr(header_attr);
    m_readonly_attr_handle = AddAttr(readonly_attr);
}

MTDSetupServant::~MTDSetupServant ()
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "MTDSetupServant::~MTDSetupServant(name = %s)", GetName().c_str());
    m_header_attr_handle = -1;
    m_readonly_attr_handle = -1;
}

// return number of rows (include the header row, if present)
int MTDSetupServant::GetNumberRows() const
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "Enter MTDSetupServant::GetNumberRows(name = %s)", GetName().c_str());
    SharedMemory::lock shmLock;
    // Get the TIPattern. Get number of PinAliasMap records.
    // Return NumPinAliasMap + 1 (for header);
    int num_rows = 1;
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return (num_rows);
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return (num_rows);
    // Add number of Domains
    num_rows += ti_pattern_ptr->GetNumDomains();
    TR_DEBUG2(EV_SID_SPARE1, BIT_21, 0, "Exit  MTDSetupServant::GetNumberRows(name = %s) = %d", GetName().c_str(), num_rows);
    return (num_rows);
}

// return number of columns (include the header column, if present)
int MTDSetupServant::GetNumberCols() const
{
    // Return 5, since number of columns do not change for this table.
    // Column 0 : Header column
    // Column 1 : Domain Group column
    // Column 2 : Period Ratio column
    // Column 3 : Domain Name column
    // Column 4 : Domain Ratio column
    TR_DEBUG2(EV_SID_SPARE1, BIT_21, 0, "Enter/Exit MTDSetupServant::GetNumberCols(name = %s) = %d", GetName().c_str(), 5);
    return (5);
}

// initialize command with args
void MTDSetupServant::CommandInit(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "Enter MTDSetupServant::CommandInit(name = %s)", GetName().c_str());
    // IMPORTANT: get the passed view handle and assign it to this servant
    // create attributes (if necessary)
    // create combos (if  necessary)
    // at least assign all header strings
    // assign initial values, if present

    int view = 0;
    if (JSONInt(jsonobj, "view", &view))  // view handle is needed to identify servants of the same type
      SetHandle(view);

    int domain_index = 0;
    if ( JSONInt(jsonobj, "domain", &domain_index) )  // get target domain from message
      SetDomainIndex(domain_index);
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "MTDSetupServant::CommandInit() : domain_index = %d", GetDomainIndex() );

    SetTableRowAttr(0, m_header_attr_handle);
    SetTableColAttr(0, m_header_attr_handle);
    SetTableAttr(m_readonly_attr_handle);

    // Fill up the table with initial values
    CommandRead(jsonobj);
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "Exit  MTDSetupServant::CommandInit(name = %s)", GetName().c_str());
}

// read command with args
void MTDSetupServant::CommandRead(const json::Object& jsonobj)
{
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "Enter MTDSetupServant::CommandRead(name = %s)", GetName().c_str());
    int got=0, tr=0, br=0, lc=0, rc=0;
    if ( JSONInt ( jsonobj, "tr", &got)) tr=got;
    if ( JSONInt ( jsonobj, "br", &got)) br=got;
    if ( JSONInt ( jsonobj, "lc", &got)) lc=got;
    if ( JSONInt ( jsonobj, "rc", &got)) rc=got;

    // assign values to send to ui in this region
    TR_DEBUG5(EV_SID_SPARE1, BIT_21, 0, "    %s: tr=%d, br=%d, lc=%d, rc=%d", GetName().c_str(), tr, br, lc, rc);
    // UDIG, HELP: WARNING, Ignoring tr (top row), br (bottom row), lc (left column), rc (right column) since they are always 0!!!

    SharedMemory::lock shmLock;
    // Fill in the data based from r1 to r2 and c1 to c2.
    PatternBlock* parentPatternBlockPtr = (PatternBlock*)GetParent();
    if (parentPatternBlockPtr == NULL) return;
    EVO_TIPattern *ti_pattern_ptr = parentPatternBlockPtr->GetPattern();
    if (ti_pattern_ptr == NULL) return;

    int num_domains = ti_pattern_ptr->GetNumDomains();
    int num_domain_groups = ti_pattern_ptr->GetNumDomainGroups();
    std::vector<int> domain_group_index;
    std::vector<int> domain_group_sub_index;
    domain_group_index.resize(num_domains);
    domain_group_sub_index.resize(num_domains);
    for (int dgi = 0, di = 0; dgi < num_domain_groups; ++dgi) {
        int num_group_domains = ti_pattern_ptr->GetNumDomainGroupDomains(dgi);
        for (int gdi = 0; gdi < num_group_domains; ++gdi, ++di) {
            domain_group_index[di] = dgi;
            domain_group_sub_index[di] = gdi;
        }
    }

    // Fill up the table with initial values
    int num_rows = GetNumberRows();
    int num_cols = GetNumberCols();
    UIAttr *span_attr = NULL;      // note: there will already be an attr[0], for the headers, so skip this index
    for (int row = 1; row < num_rows; ++row) { // make span attrs, num_row is over kill, but always correct, should be number of blocks
        int row_domain_group_index = domain_group_index[row - 1];
        for (int col = 1; col < 3; ++col) {
            span_attr = GetAttr(2 + row_domain_group_index*2 + col);  // get attr by index
            if (span_attr == NULL) {  // not there, add it to database
                span_attr = new UIAttr();  // make a new one
                if (span_attr  != NULL) {
                    span_attr->setType(uiUser2); // app specific attr type
                    span_attr->setSpan(row_domain_group_index*2 + col);     // make the span number
		    span_attr->setTypeArg(row_domain_group_index);  // 152653 for group coloring intent
                }
                // Add an attr to dictionary, well use the handle later
                AddAttr(span_attr);
            }
            else {
                span_attr->setType(uiUser2); // app specific attr type
                span_attr->setSpan(row_domain_group_index*2 + col);     // remake the span number
		span_attr->setTypeArg(row_domain_group_index);  // 152653
            }
        }
    }

    for (int col = 0; col < num_cols; ++col) {
        for (int row = 0; row < num_rows; ++row) {
            if ((row == 0) || (col == 0)) { // header row
                if (col == 1) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Domain Group");
                    SetTableCellString(row, col, "Domain Group");
                }
                if (col == 2) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Period Ratio");
                    SetTableCellString(row, col, "Period Ratio");
                }
                if (col == 3) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Domain Name");
                    SetTableCellString(row, col, "Domain Name");
                }
                if (col == 4) {
                    TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, "Domain Ratio");
                    SetTableCellString(row, col, "Domain Ratio");
                }
            }
            // SPR 155394
            else 
            {
              int row_domain_group_index = domain_group_index[row - 1];
              int row_domain_group_sub_index = domain_group_sub_index[row - 1];
              if (col == 1) {
                const char* dgname = ti_pattern_ptr->GetDomainGroupName(row_domain_group_index);
                TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (dgname != NULL) ? dgname : "");
                SetTableCellString(row, col, (dgname != NULL) ? dgname : "");
                span_attr = GetAttr(2 + row_domain_group_index*2 + col);
                if (span_attr) {
                    SetTableCellAttr(row, col, span_attr->getHandle()); // assign a span attribute
                }
            }
            else if (col == 2) {
                int dg_period_ratio = ti_pattern_ptr->GetDomainGroupPeriodRatio(row_domain_group_index);
                char period_ratio_string[128];
                sprintf(period_ratio_string, "%d", dg_period_ratio);
                TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, period_ratio_string);
                SetTableCellString(row, col, period_ratio_string);
                span_attr = GetAttr(2 + row_domain_group_index*2 + col);
                if (span_attr) {
                    SetTableCellAttr(row, col, span_attr->getHandle()); // assign a span attribute
                }
            }
            else if (col == 3) {
                const char* domain_name = ti_pattern_ptr->GetDomainGroupDomainName(row_domain_group_index, row_domain_group_sub_index);
                TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, (domain_name != NULL) ? domain_name : "");
                SetTableCellString(row, col, (domain_name != NULL) ? domain_name : "");
            }
            else if (col == 4) {
                int domain_ratio = ti_pattern_ptr->GetDomainGroupDomainRatio(row_domain_group_index, row_domain_group_sub_index);
                char domain_ratio_string[128];
                sprintf(domain_ratio_string, "%d", domain_ratio);
                TR_DEBUG4(EV_SID_SPARE1, BIT_21, 0, "    %s: SetTableCellString(%d, %d, %s)", GetName().c_str(), row, col, domain_ratio_string);
                SetTableCellString(row, col, domain_ratio_string);
            }
        }
      }
    }
    TR_DEBUG1(EV_SID_SPARE1, BIT_21, 0, "Exit  MTDSetupServant::CommandRead(name = %s)", GetName().c_str());
}

// report contents
void MTDSetupServant::DebugDump(const std::string& str) const
{
    fprintf(stderr, "MTDSetupServant::DebugDump(%s) this=0x%tX\n", str.c_str(), (uintptr_t)this);//32_to_64 porting
    std::string rep;
    GetAdapterString(rep);
    fprintf(stderr, "\tMTDSetupServant `%s` value = %s\n", m_name.c_str(), rep.c_str());
    fprintf(stderr, "\tm_header_attr_handle = %d\n", m_header_attr_handle);
}
 
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
