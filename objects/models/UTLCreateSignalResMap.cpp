#include <string>
#include <vector>
#include <map> 
#include "TestProg.hxx"
#include "utl_PinML.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "dev/UTLSystem.h"
#include "dev/UTLSysSupport.h"
#include "include/dev/UTLDelayManager.h"
#include "include/dev/UTLDriverCommon.h"
#include "include/dev/UTLProperty.h"
#include "include/dev/UnisonResourceManager.h"
#include "include/dev/PinSupport.h"

using namespace LTXC;

namespace {
	const Core::Resource::AttributeMap _nullAtMap;

	void mapAdapterBoardSitesAndNamesToTesterBus(const utl_PinDriverCache *cache) {

		// Map the pins to the testerBus area and properly establish the site mapping showing overlaps.
		Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
		rsrcMgr.initResourceAssignment();

		typedef std::map<const std::string, Cosmos::BitMask> PinSitesMap;
		typedef std::map<Core::ResourceItem*, PinSitesMap> RItemPinSitesMap;
		RItemPinSitesMap rItemMap;

		Cosmos::BitMask siteMask;
		for(int sidx(0); sidx < cache->GetNumSites(); ++sidx)
			for(int pidx(0); pidx < cache->GetNumPins(); ++pidx) {
				const utl_PinSRec &pinSRec(cache->GetPinRec((UTL::SITE)(sidx + UTL::SITE_1), pidx));

				siteMask += pinSRec.GetSite(); // Build up list of user defined sites.

				const Core::ResourceItem &constRItem(pinSRec.GetTesterBusResourceItem());
				if (constRItem.getMask().any()) {
					// Convert to an editable resourceItem so we can set the DUT pin name and site#.
					Core::ResourceItem &rItem(rsrcMgr.getResourceItem(constRItem.getRsrcNum()));

					EV_Pgid Pgid(pinSRec.GetPgid());
					const char *pgidName(Pgid.GetName());
					if (Pgid.IsPin() && (pgidName != 0)) {
						std::stringstream pname;
						pname <<pgidName<<".site"<<pinSRec.GetSite();
						rsrcMgr.setResourceInfo(rItem, pname.str(), pinSRec.GetSite(), _nullAtMap);
                        utl_PinSRec::defineRsrcItemLookup(constRItem, pinSRec);
					}
					else {
						rsrcMgr.setResourceSite(rItem, pinSRec.GetSite()); // Set site only if no user name exists.
						pgidName = "";
					}
					rItemMap[&rItem][pgidName] += pinSRec.GetSite();

					Cosmos::ThreadTagger tagger;
					if (tagger) {
						tagger<<"PinSRec:"<<&pinSRec
							  <<", Pgid="<<std::setw(4)<<(int)pinSRec.GetPgid() 
							  <<", Idx="<<std::setw(3)<<(int)pinSRec.GetPinIndex()
							  <<", Site="<<(int)pinSRec.GetSite()
							  <<", Res="<<std::setw(5)<<(int)pinSRec.GetResource()
							  <<", Slot="<<std::setw(2)<<(int)pinSRec.GetBoardSlot()
							  <<", Chan="<<std::setw(2)<<(int)pinSRec.GetBoardChannel()
							  <<", Instance="<<std::setw(3)<<(int)pinSRec.GetInstance()
							  <<std::hex
							  <<", Ptid="<<(int)pinSRec.GetPinTypeID()
							  <<", HTyp="<<(int)pinSRec.GetHardwareType()
							  <<std::dec;
						
						if (Pgid.IsPin())
							tagger<<", Name="<<(Pgid.GetName()!=0?Pgid.GetName():"");

						const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(pinSRec.GetResource()));
						if (rsrcName != NULL)
							tagger<<", RNam="<<rsrcName;

						tagger<<", Rsrc="<<constRItem
							  <<std::endl;
					}
				}
			}

		typedef std::set<std::string> StringSet;
		typedef std::map<StringSet, int> StrSetCount;
		StrSetCount countShared;  // Create resource to cache the shared resources of user adapterboard
        const Core::ResourceId &shareGrp(rsrcMgr.createResourceGroup("SharedAdapterBoardResources", Cosmos::BitMask()));

		// Look for shared resources to update name.
		for(RItemPinSitesMap::const_iterator ritr(rItemMap.begin()), ertr(rItemMap.end()); ritr != ertr; ++ritr) 
			if ((ritr->second.size() > 1) || (ritr->second.begin()->second.isMulti())) {
				Cosmos::BitMask sMask;
				StringSet pNames;
				for(PinSitesMap::const_iterator mitr(ritr->second.begin()), 
						emtr(ritr->second.end()); mitr != emtr; ++mitr) {
					pNames.insert(mitr->first);
					sMask += mitr->second;
				}
				std::pair<StrSetCount::iterator, bool> key(countShared.insert(StrSetCount::value_type(pNames, 1)));
				std::string id;
				for(int cnt(key.second ? 0 : key.first->second++); cnt >= 0; cnt -=26)
					id += ('A'+cnt);

				// Mixed  == RsrcItem used by more than 1 PinM.
				// Shared == RsrcItem used on 1 PinM for multiple sites.
				std::string rName;
				if (pNames.size() > 1)
					rName += "MixedPin" + id + '.';

				rName += *pNames.begin();
				if (pNames.size() > 1)
					rName += "_Xxx";
				else
					rName += ".SiteShared" + id;

				int site(sMask.isMulti() ? 0 : sMask.first()); // Set site# to 0 if mixed sites also.
				rsrcMgr.setResourceInfo(*ritr->first, rName, site, _nullAtMap);
                rsrcMgr.growResourceGroup("SharedAdapterBoardResources", ritr->first->getMask());

				Cosmos::ThreadTagger tagger;
				if (tagger) {
					tagger<<"Shared RsrcItem: "<<*ritr->first;
					if (sMask.isMulti())
						tagger<<", Sites="<<sMask;
					if (pNames.size() > 1) {
						tagger <<", PinMs=";
						const char *sep="";
						for(StringSet::const_iterator intr(pNames.begin()), entr(pNames.end()); intr != entr; ++intr, sep=",")
							tagger<<sep<<*intr;
					}
					tagger<<std::endl;
				}
			}
		
		std::vector<Cosmos::BitMask> threadSiteTbl;
		threadSiteTbl.push_back(siteMask); // Unison only supports 1 user-level thread. 
		rsrcMgr.freezeResourceModifications(threadSiteTbl); // Lock resource mappings.

        // Inform the IPinML support area of any shared pins utilized by the testProgram.
        utl_IPinML::HasRsrcSharedPins(shareGrp);
	}
}

UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model);

// create signal map.
void UTL_CreateSignalResMap(const BaseSymbol *id)
{
	static bool DoNotExecute = false;
	if (DoNotExecute)			// this is not dumb code, the value get set below so don't delete it.
		return;

	Adapterboard myAdapter = (id != NULL) ? Adapterboard::Find(id->GetName()) : UTL_VOID;
	if ((id != NULL) && myAdapter.Valid()) {
		PinML pins = myAdapter.GetPinList();
		utl_IPinML iPinML = UTL_GetInternalPinML(pins);	

		mapAdapterBoardSitesAndNamesToTesterBus(iPinML.GetCache());

		static UTL_PROPERTY_MANAGER *PMan = NULL;
		if ( !PMan ) {
			PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINMAP);
			if (PMan == NULL) {
			    	DoNotExecute = true;
			    	return;
			}
		}
		const std::string adaptName(id->GetName());
		UTLResMapStruct value(iPinML, adaptName);
		PMan->WriteProperty(UTL::SYSTEM_PR_ADAPTERBOARD, value);
	}
}
