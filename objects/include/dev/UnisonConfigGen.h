#pragma once
#include <map>
#include <set>
#include <ostream>
#include <vector>

class Loadboard;
//
// Utility to generate a unison config file.
typedef std::set<std::string> InstrumentSet;
typedef std::map<int, InstrumentSet > SlotToInstrumentSetMap;
typedef std::map<InstrumentSet, std::set<int> > InstrumentSetToSlotSetMap;

// Singleton class. 
// This class is used to compile the board slot requirement for an adapterboard
class UnisonConfigGen
{
public:
    static UnisonConfigGen* Instance();
    void GenerateHWRequirementsMap(const Loadboard* lbd);
    std::vector<std::pair<std::string, std::string> > GetSiteRequirements(int site);
    void UnisonConfigFileGen(std::ostream &out);

private:
    // A special flag to add to slot numbers to indicate an @Slot
    static const int AtSlotFlag = 0x8000;
    std::map <int, SlotToInstrumentSetMap > SiteToRequirementsMap;
    std::map<int, std::string> m_slotRequirements; // slot->Instrument map for the adapterboard
    UnisonConfigGen() {}; // private constructor  
    void GenXseriesHeader(std::ostream& out);
    void GenDmdHeader(std::ostream& out);
    void GenPhxHeader(std::ostream& out);
    void GenRackInventory(std::ostream& out);
    void GenTestHeadInventory(std::ostream& out);
};
