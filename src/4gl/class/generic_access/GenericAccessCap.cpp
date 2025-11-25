/*************************************************************************\
 * (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "worker/driver/CapDriverCapability.h"
#include "worker/driver/CapFactoryCapability.h"
#include "GenericAccessCap.h"
#include <sstream>
#include "string.h"

// has to include derived UnisonBlock classes for the factory
#include "PatternBlock.h"
#include "TestProgBlock.h"


using namespace LTXC;
using namespace Cosmos;
using namespace GenericAccess;
using namespace Cap;
using namespace std;

//#define DEBUG_STANDALONE

namespace {
  
  Cosmos::CapImpl::CallbackToken tVerbose     ("Verbose",   "Turn on verbose messages for transactions.");
  Cosmos::CapImpl::CallbackToken tExecBusy    ("ExecBusy",   "simulate exec busy for transactions.");

  // invooke actions - are we going to use them?
  Cosmos::CapImpl::CallbackToken tpatinvokeDebug ("Pattern.invoke.debug", "internal debugging of objects" );
  Cosmos::CapImpl::CallbackToken tpatinvokeLoad ("pattern.invoke.load", "pattern load action" );
  Cosmos::CapImpl::CallbackToken tpatinvokeResize ("pattern.invoke.resize", "pattern resize action" );
  Cosmos::CapImpl::CallbackToken tpatinvokeScroll ("pattern.invoke.scroll", "pattern scroll action" );
  Cosmos::CapImpl::CallbackToken tpatinvokeUnload ("pattern.invoke.unload", "pattern unload action" );
  
  // unified digital pattern tokens   
  Cosmos::CapImpl::CallbackToken tpatAliasmapTbl ("pattern.aliasmap.table", "pattern aliasmap table");
  Cosmos::CapImpl::CallbackToken tpatAliasmapDef ("pattern.defaliasmap.item", "pattern aliasmap default map");

  Cosmos::CapImpl::CallbackToken tpatPinedPins ("pattern.pinlist.item", "pattern pin editor pinlist");
  Cosmos::CapImpl::CallbackToken tpatPinedUsageTbl ("pattern.pinusage.table", "pattern pin editor usage table");
  Cosmos::CapImpl::CallbackToken tpatPinedSubsetTbl ("pattern.pinsubset.table", "pattern pin editor subset table");
  Cosmos::CapImpl::CallbackToken tpatPinedBusTbl ("pattern.pinbus.table", "pattern pin editor bus table");
  Cosmos::CapImpl::CallbackToken tpatPinedRatioTbl ("pattern.pinratio.table", "pattern pin editor data ratio table");
  Cosmos::CapImpl::CallbackToken tpatPinedReportTbl ("pattern.pinreport.table", "pattern pin editor report table");
 
  Cosmos::CapImpl::CallbackToken tpatDsprefTbl ("pattern.dspref.table", "pattern dsp references table");
  Cosmos::CapImpl::CallbackToken tpatSyncrefTbl ("pattern.syncref.table", "pattern dsp references table");

  Cosmos::CapImpl::CallbackToken tpatDefaultsTbl ("pattern.defaults.table", "pattern default vector table");
  Cosmos::CapImpl::CallbackToken tpatDefaultsWft ("pattern.defwft.item", "pattern default wft ref");

  Cosmos::CapImpl::CallbackToken tpatScanPinsTbl ("pattern.scanpins.table", "pattern scan pins table");
  Cosmos::CapImpl::CallbackToken tpatScanBkgTbl ("pattern.scanbkg.table", "pattern scan background vector table");
  Cosmos::CapImpl::CallbackToken tpatScanBkgDef ("pattern.defbkg.item", "pattern scan default background vector");

  Cosmos::CapImpl::CallbackToken tpatMtdTbl ("pattern.mtd.table", "pattern multitime domain table"); // 152038

  Cosmos::CapImpl::CallbackToken tpatPatternEditTbl ("pattern.patedit.table", "pattern editor table");

  // start, end PatternBlock (object name)
  Cosmos::CapImpl::CallbackToken tpatLoad ("pattern.load.item", "pattern to load");
  Cosmos::CapImpl::CallbackToken tpatUnload ("pattern.unload.item", "pattern to unload");
  Cosmos::CapImpl::CallbackToken tpatDelete ("pattern.delete.item", "pattern to delete");
  Cosmos::CapImpl::CallbackToken tpatNew ("pattern.new.item", "create new pattern");
  Cosmos::CapImpl::CallbackToken tpatRename ("pattern.rename.item", "rename current pattern");
  Cosmos::CapImpl::CallbackToken tpatClone ("pattern.clone.item", "clone current pattern ");
  Cosmos::CapImpl::CallbackToken tpatComment ("pattern.comment.item", "comment for current pattern ");
  Cosmos::CapImpl::CallbackToken tpatRevert ("pattern.revert.item", "revert current pattern "); // sbadalya 151322 03-20-2015
  
  // test program service items
  Cosmos::CapImpl::CallbackToken tobjectFinder ("testprog.objectfinder.list", "unison object finder list");
  Cosmos::CapImpl::CallbackToken tobjectFinderSE ("testprog.objectfinder.item", "unison object finder selected item");

  Cosmos::CapImpl::CallbackToken tpinFinderAB ("testprog.pinfinderAB.item", "unison pin finder adapterboard");
  Cosmos::CapImpl::CallbackToken tpinFinderPN ("testprog.pinfinderPins.list", "unison pin finder pins");
  Cosmos::CapImpl::CallbackToken tpinFinderGR ("testprog.pinfinderGroups.list", "unison pin finder pins");
  Cosmos::CapImpl::CallbackToken tpinFinderSE ("testprog.pinfinder.item", "unison pin finder selection");
 
  Cosmos::CapImpl::CallbackToken tGeneralItem ("testprog.generalItem.item", "Access general item");
  Cosmos::CapImpl::CallbackToken tGeneralList ("testprog.generalList.list", "Access general list");
  Cosmos::CapImpl::CallbackToken tGeneralTable ("testprog.generalTable.table", "Access general table");

  // pull notification messages
  Cosmos::CapImpl::CallbackToken tnotifreg ("notify.register.item", "register tool for notifications");
  Cosmos::CapImpl::CallbackToken tnotifnum ("notify.num.item", "number of unread notifications");
  Cosmos::CapImpl::CallbackToken tnotifstr ("notify.string.item", "read a notification message");


  GenericAccessCapFactory _GenericAccessCapFactory;
}

GenericAccessCapFactory::GenericAccessCapFactory():
  CapFactory("GenericAccess"), _verbose(false), _execbusy(false) 
{
    // Factories main responsibilty is to register the tokens at instantiation time.
  
  add(new Cosmos::CapFactoryBCallback<GenericAccessCapFactory> (tVerbose, this,
								&GenericAccessCapFactory::setVerbose,
								NULL));
  add(new Cosmos::CapFactoryBCallback<GenericAccessCapFactory> (tExecBusy, this,
								&GenericAccessCapFactory::setExecBusy,
								NULL));

  add(new Cosmos::CapDriverInvokeCallback<GenericAccessCapDriver,GenericAccessCapFactory> ( tpatinvokeDebug,this,
											   &GenericAccessCapDriver::invokeAction ));
  add(new Cosmos::CapDriverInvokeCallback<GenericAccessCapDriver,GenericAccessCapFactory> ( tpatinvokeLoad,this,
											   &GenericAccessCapDriver::invokeAction ));
  add(new Cosmos::CapDriverInvokeCallback<GenericAccessCapDriver,GenericAccessCapFactory> ( tpatinvokeResize,this,
											   &GenericAccessCapDriver::invokeAction ));
  add(new Cosmos::CapDriverInvokeCallback<GenericAccessCapDriver,GenericAccessCapFactory> ( tpatinvokeScroll,this,
											   &GenericAccessCapDriver::invokeAction ));
  add(new Cosmos::CapDriverInvokeCallback<GenericAccessCapDriver,GenericAccessCapFactory> ( tpatinvokeUnload,this,
											   &GenericAccessCapDriver::invokeAction ));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatAliasmapTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatAliasmapDef,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedPins,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedUsageTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedSubsetTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedBusTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedRatioTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPinedReportTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatDsprefTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatSyncrefTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));


  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatScanPinsTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatScanBkgTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatScanBkgDef,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatDefaultsTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatDefaultsWft,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatMtdTbl,this,  // 152038
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatPatternEditTbl,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tobjectFinder,this,
										      &GenericAccessCapDriver::setObjectFinder,
										      &GenericAccessCapDriver::getObjectFinder));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tobjectFinderSE,this,
										      &GenericAccessCapDriver::setObjectFinder,
										      &GenericAccessCapDriver::getObjectFinder));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpinFinderAB,this,
										      &GenericAccessCapDriver::setPinFinder,
										      &GenericAccessCapDriver::getPinFinder));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpinFinderPN,this,
										      &GenericAccessCapDriver::setPinFinder,
										      &GenericAccessCapDriver::getPinFinder));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpinFinderGR,this,
										      &GenericAccessCapDriver::setPinFinder,
										      &GenericAccessCapDriver::getPinFinder));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpinFinderSE,this,
										      &GenericAccessCapDriver::setPinFinder,
										      &GenericAccessCapDriver::getPinFinder));


  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tGeneralItem,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tGeneralList,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));

  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tGeneralTable,this,
										      &GenericAccessCapDriver::setServant,
										      &GenericAccessCapDriver::getServant));
  
  
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatLoad, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatUnload, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatDelete, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatNew, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatRename, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatClone, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatComment, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern));
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tpatRevert, this,
										      &GenericAccessCapDriver::setPattern,
										      &GenericAccessCapDriver::getPattern)); // sbadalya 151322 03-20-2015

  // pull Notification system 
  add(new Cosmos::CapDriverSCallback<GenericAccessCapDriver,GenericAccessCapFactory>( tnotifstr, this,
										      NULL,
										      &GenericAccessCapDriver::getNotification));
  add(new Cosmos::CapDriverICallback<GenericAccessCapDriver,GenericAccessCapFactory>( tnotifnum, this,
										      NULL,
										      &GenericAccessCapDriver::numNotification));
  
  Cosmos::CapDriverAnyCallback<GenericAccessCapDriver,GenericAccessCapFactory> *regCb = NULL;
  add(regCb = new Cosmos::CapDriverAnyCallback<GenericAccessCapDriver,GenericAccessCapFactory >(tnotifreg,this));
  regCb->addLL( 0, 0, &GenericAccessCapDriver::regNotification, NULL );
  
  // std::cout<<"GenericAccessCapFactory::GenericAccessCapFactory() CapConnection is registered." << std::endl; 
}

GenericAccessCapFactory::~GenericAccessCapFactory() 
{ 

}

void GenericAccessCapFactory::setVerbose(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
  _verbose = val;
  
  if (_verbose )
    std::cout<<"GenericAccessCapFactory::setVerbose() "
	     << (_verbose?"enabled":"disabled") <<std::endl;	
}

void GenericAccessCapFactory::setExecBusy(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
  _execbusy = val;
  if (getVerbose())
    std::cout<<"GenericAccessCapFactory::setExecBusy( " 
	     << (_execbusy ?"enabled)":"disabled)") <<std::endl;	
}

GenericAccessCapDriver* GenericAccessCapFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack* ) 
{   
  GenericAccessCapDriver *dvr = static_cast<GenericAccessCapDriver*>( cxt.getDriver(this));
  if (!dvr)
    {
      cxt.setDriver(this, dvr = new GenericAccessCapDriver (*this));
      if (getVerbose())
	std::cout<< "GenericAccessCapFactory::driverTokenHandler() = "
		 << dvr << std::endl;
    }
  return dvr;
}

void GenericAccessCapFactory::doInit (Cosmos::CapContext&) 
{
  if (getVerbose())
    std::cout<<"GenericAccessCapFactory::doInit ()"<< std::endl;  
 
}

void GenericAccessCapFactory::doReset(Cosmos::CapContext&) 
{
  if (getVerbose())
    std::cout<<"GenericAccessCapFactory::doReset()"<<std::endl;
};

////////////////////////////////////////////////////////////////////////
//  UnisonBlockFactory
////////////////////////////////////////////////////////////////////////
 
UnisonBlockFactory::UnisonBlockFactory() { }
UnisonBlockFactory::~UnisonBlockFactory() { }
UnisonBlockBase* UnisonBlockFactory::CreateUnisonBlock ( const std::string &objtype, const std::string &objname ) 
{
  if ( objtype.compare( "pattern" ) == 0 )
    {
      return new PatternBlock(objname);
    }
  else if ( objtype.compare( "testprog" ) == 0 )
    {
      return new TestProgBlock(objname);
    }
  return NULL;
}


////////////////////////////////////////////////////////////////////////
// GenericAccessCapDriver
////////////////////////////////////////////////////////////////////////

GenericAccessCapDriver::GenericAccessCapDriver(GenericAccessCapFactory &parent ):
  CapDriver(parent),
  m_objfinder(),
  m_pinfinder(),
  m_block(NULL)
{ 
  // std::cout << "GenericAccessCapDriver::GenericAccessCapDriver()" << std::endl;
  // fprintf ( stderr, "GenericAccessCapDriver::GenericAccessCapDriver() = 0x%X\n", this );
}

GenericAccessCapDriver::~GenericAccessCapDriver()
{
}
 
void GenericAccessCapDriver::SetUnisonBlock ( UnisonBlockBase *foo ) 
{
  if ( getMyFactory().getVerbose())
    fprintf ( stderr, "GenericAccessCapDriver::SetUnisonBlock (%p) = %p\n", foo, this );

  m_block=foo; 
}

UnisonBlockBase *GenericAccessCapDriver::GetUnisonBlock() 
{
  return m_block; 
}

void GenericAccessCapDriver::RemoveUnisonBlock() 
{
   delete m_block;
   m_block = NULL;
}

 
// pattern intent
void GenericAccessCapDriver::setPattern(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool)
{ 
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::setPattern ("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") : "
	      <<  sVal << std::endl;
  
  if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.load.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat == NULL) // does not exist and we need it!
	{
	  // need a factory here to reduce the coupling in the system
	  // but for now, we'll add the include file and create it directly.
	  UnisonBlockFactory *facx = new UnisonBlockFactory;
	  if (facx) 
	    {
	      mypat = facx->CreateUnisonBlock( "pattern", sVal );  
	      if ( mypat ) 
		SetUnisonBlock (mypat);
	    }
	  delete facx;
	  facx = NULL;
	}
      mypat->LoadObject ( sVal );
    }
  if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.new.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat == NULL) // does not exist and we need it!
	{
	  // need a factory here to reduce the coupling in the system
	  // but for now, we'll add the include file and create it directly.
	  UnisonBlockFactory *facx = new UnisonBlockFactory;
	  if (facx) 
	    {
	      mypat = facx->CreateUnisonBlock( "pattern", sVal );  
	      if ( mypat) 
		SetUnisonBlock (mypat);
	    }
	  delete facx;
	  facx = NULL;
	}
      mypat->NewObject ( sVal );
    }
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.unload.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->UnloadObject();
      RemoveUnisonBlock();
    }
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.delete.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->DeleteObject();
      RemoveUnisonBlock();
    } 
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.rename.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->RenameObject( sVal ); 
    }
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.clone.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->CloneObject( sVal ); // sbadalya 151312 03-20-2015
    }
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.comment.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->CommentObject(sVal); 
    }
  // sbadalya 151322 03-20-2015
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.revert.item") == 0 ) 
    {
      UnisonBlockBase *mypat = GetUnisonBlock();
      if (mypat) mypat->RevertObject(); 
    }
}
 

void GenericAccessCapDriver::getPattern(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt)
{
  if (getMyFactory().getExecBusy())
    {
      sVal = "EXECBUSY";
      return;
    }
 
  sVal = "";
  std::string mystr; 
  UnisonBlockBase *mypat = GetUnisonBlock();
 
  // instead of a name resource, use the .load. to find the name of the loaded object   
  if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.pattern.load.item") == 0 ) 
    {
      if (mypat) mypat->GetObjectName (mystr);
      sVal = mystr;
    } 
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.comment.item") == 0 ) 
    {
      if (mypat) mypat->GetObjectComment(mystr); 
      sVal = mystr;
    }
  
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::getPattern(" 
	      <<  token.c_str() << ","
	      << cxt.getAreaName() << ") : " 
	      << sVal << std::endl;
}


 
void GenericAccessCapDriver::setServant(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool)
{
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::setServant("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") : "
	      <<  sVal << std::endl;

  UnisonBlockBase *mypat = GetUnisonBlock(); 
  if ( mypat )
    {
      mypat->SetServantS ( cxt.getAreaName(), sVal );
    }
}

void GenericAccessCapDriver::getServant(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt )
{
  if (getMyFactory().getExecBusy())
    {
      sVal = "EXECBUSY";
      return;
    }

  sVal = "NONE";  // preset 

  UnisonBlockBase *mypat = GetUnisonBlock(); 
  if ( mypat )
    {
      mypat->GetServantS ( cxt.getAreaName(), sVal );
    }

  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::getServant("
	      << token.c_str() << ","
	      << cxt.getAreaName() <<  ") : " 
	      << sVal << std::endl;
}


void GenericAccessCapDriver::invokeAction (const Cosmos::Token &token, Cosmos::CapContext &cxt)
{
  if (getMyFactory().getVerbose()) 
    std::cout<<" Driver: "<< this 
	     <<", GenericAccessCapDriver::invokeAction ("
	     <<  token.c_str() << ","
	     << cxt.getAreaName() 
	     << ")" <<std::endl;

  if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.pattern.invoke.debug") == 0 ) // route for this action
    {
      if (m_block)
	m_block->DebugDump("invoke" );
    }
}


void GenericAccessCapDriver::setPinFinder(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool)
{
  // m_pinfinder = sVal; // send down the current selection...	
  UnisonBlockBase *mypf = GetUnisonBlock();
  if (mypf == NULL) // does not exist and we need it!
    {
      // need a factory here to reduce the coupling in the system
      // but for now, we'll add the include file and create it directly.
      UnisonBlockFactory *facx = new UnisonBlockFactory;
      if (facx) 
	{
	  mypf = facx->CreateUnisonBlock( "testprog", "" );  
	  if (mypf) 
	    SetUnisonBlock (mypf);
	}
      delete facx;
      facx = NULL;
    }
  
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::setPinFinder ("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") : " 
	      <<  sVal << std::endl;
  
  if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.testprog.pinfinderAB.item") == 0 ) 
    {
      if ( mypf ) mypf->SetServantS ( cxt.getAreaName(), sVal );
      // this will be the cureently selected adapter board
    } 
  else if ( strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.testprog.pinfinderPins.list") == 0 ) 
    {
      if ( mypf ) mypf->SetServantS ( cxt.getAreaName(), sVal );
      // this will be seleted pins
    } 
  else if (strcasecmp ( cxt.getAreaName().c_str(), "GenericAccess.testprog.pinfinderGroups.list") == 0 )
    {
      if ( mypf ) mypf->SetServantS ( cxt.getAreaName(), sVal );
      // this will be selected groups
    }  
  else if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.testprog.pinfinder.item ") == 0 )  
    {
      if ( mypf ) mypf->SetServantS ( cxt.getAreaName(), sVal );
      // this will be the pin group expression
    }
}

 
void GenericAccessCapDriver::getPinFinder (const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt)
{
  if (getMyFactory().getExecBusy())
    {
      sVal = "EXECBUSY";
      return;
    }

  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::getPinFinder ("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") m_pinfinder = "
	      << m_pinfinder << std::endl;

  sVal = "NONE";
  UnisonBlockBase *mypf = GetUnisonBlock(); 
  if ( strcasecmp(cxt.getAreaName().c_str(),"GenericAccess.testprog.pinfinderAB.item") == 0 ) 
    {
      sVal = "pinfinderAB";
      if ( mypf ) mypf->GetServantS ( cxt.getAreaName(), sVal );
    } 
  else if ( strcasecmp (cxt.getAreaName().c_str(),"GenericAccess.testprog.pinfinderPins.list") == 0 ) 
    {
      sVal = "pinfinderPins";
      if ( mypf ) mypf->GetServantS ( cxt.getAreaName(), sVal );
    } 
  else if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.testprog.pinfinderGroups.list") == 0 )
    {
      sVal = "pinfinderGroups";
      if ( mypf ) mypf->GetServantS ( cxt.getAreaName(), sVal );
    }  
  else if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.Testprog.pinfinder.item") == 0 )  
    {
      sVal = "pinfinder";
      if ( mypf ) mypf->GetServantS ( cxt.getAreaName(), sVal );
    }

}
 

void GenericAccessCapDriver::setObjectFinder(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool)
{
  UnisonBlockBase *myof = GetUnisonBlock();
  if (myof == NULL) // does not exist and we need it!
    {
      // need a factory here to reduce the coupling in the system
      // but for now, we'll add the include file and create it directly.
      UnisonBlockFactory *facx = new UnisonBlockFactory;
      if (facx) 
	{
	  myof = facx->CreateUnisonBlock( "testprog", "" );  
	  if (myof) 
	    SetUnisonBlock (myof);
	}
      delete facx;
      facx = NULL;
    }
  
  if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.testprog.objectfinder.list") == 0 )
    {
      // m_objfinder = sVal;
      if ( myof )
	{
	  myof->SetServantS ( cxt.getAreaName(), sVal );
	}
    }

  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::setObjectFinder ("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") : " 
	      <<  sVal << std::endl;
}

void GenericAccessCapDriver::getObjectFinder (const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt)
{
  if (getMyFactory().getExecBusy())
    {
      sVal = "EXECBUSY";
      return;
    }

  sVal = "NONE";
  UnisonBlockBase *myof = GetUnisonBlock(); 
  if ( strcasecmp( cxt.getAreaName().c_str(), "GenericAccess.testprog.objectfinder.list") == 0 )
    {
      if ( myof ) myof->GetServantS ( cxt.getAreaName(), sVal );
    }
  
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::getObjectFinder ("
	      <<  token.c_str() << ","
	      << cxt.getAreaName() <<  ") : " 
	      << sVal << std::endl;
}



// doesnt care about execbusy
void GenericAccessCapDriver::getNotification(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt)
{
  sVal = "NONE";
   
  UnisonBlockBase *myof = GetUnisonBlock(); 
  if ( myof )
    myof->GetNotifyString( sVal );

  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::getNotification (" 
	      <<  token.c_str() << ","
	      << cxt.getAreaName() << ") = " 
	      << sVal << std::endl;
}

// doesnt care about execbusy
void GenericAccessCapDriver::numNotification(const Cosmos::Token &token, int& sVal, Cosmos::CapContext &cxt)
{
  sVal = 0;
  
  UnisonBlockBase *myof = GetUnisonBlock(); 
  if ( myof )
      sVal = myof->NumNotifyString();
  
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::numNotification (" 
	      <<  token.c_str() << ","
	      << cxt.getAreaName() << ") = " 
	      << sVal << std::endl;
}

// doesnt care about execbusy
void GenericAccessCapDriver::regNotification(const Cosmos::Token&token, 
					     const Cosmos::ConstArrayOfLongLong &warr,
					     int offs, 
					     int size, 
					     Cosmos::CapContext &cxt, 
					     bool )
{
  UnisonBlockBase *myof = GetUnisonBlock(); 
  if ( myof )
    {
      myof->ObtainNotify(); // factory it-ish
      myof->RegNotify((long)warr[0], reinterpret_cast<void *>(warr[1])); // and fill in the blanks
    }
  
  if ( getMyFactory().getVerbose())
    std::cout << "GenericAccessCapDriver::registerNotification (" 
	      <<  token.c_str() << ","
	      << cxt.getAreaName() << ") = " 
	      << warr[0] <<", " 
	      << warr[1]
	      << " offs= " << offs 
	      << " size= " << size << std::endl;
}
