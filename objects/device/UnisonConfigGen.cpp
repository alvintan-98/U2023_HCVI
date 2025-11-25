#include "UnisonConfigGen.h"
#include "Device.hxx"
#include "TestProg.hxx"
#include "UTLErrorHandlerSA.hxx"
#include <sstream>
//
// This is a map from instrument types that might show up in the
// adapterboard instrument field and the slot entries in unison config
// that would satisfy them. Some instruments have different board entries
// for DMD and PHX. These are the PHX entries.
std::map <std::string, std::string> InstrumentToTestHeadMap = 
{
    { "OVICBIT", "OCTAL_VI, 974-122-00-?-?, ovi" },
    { "HCOVICBIT", "HCOVI, 974-1014-02-FA-?, n/a" },
    { "AWGHRCLK", "AWGHR, 974-239-03-56-?, awghr" },
    { "AWGHSBCLK", "AWGHSB, 974-1157-00-00-?, awghsb" },
    { "DIGHRCLK", "DIGHR, 974-240-00-01-?, dighr" },
    { "DIGHSBCLK", "DIGHSB, 974-1004-03-?-?, dighsb" },
    { "RFNHCLK", "NIGHTHAWK, 979-1455-02-?-?," },
    { "DPIN96", "PHX_DD1096_64, 982-7419-50-?-?, n/a" },
    { "GX1", "PHX_GX1, 979-1597-51-CC-88880051, n/a" },
    { "MP1", "PHX_MP1, 979-1469-00-?-? , n/a" },
    { "FX1", "TH_PECFX, 974-1008-04-?-?, n/a" },
    { "FX2", "TH_PECFX2, 974-1061-04-?-?, ovi" },
    { "FXHS", "TH_PECHS, 974-1060-02-GB-?, n/a" },
    { "FXHV", "TH_PECHV, 974-1062-01-GA-?, n/a" },
    { "AWGHR", "AWGHR, 974-239-03-56-?, awghr" },
    { "AWGHSB", "AWGHSB, 974-1157-00-00-?, awghsb" },
    { "AWGNH", "NIGHTHAWK, 979-1455-02-?-?," },
    { "DIGHR", "DIGHR, 974-240-00-01-?, dighr" },
    { "DIGHSB", "DIGHSB, 974-1004-03-?-?, dighsb" },
    { "DIGNH", "NIGHTHAWK, 979-1455-02-?-?," },
    { "DIGHB", "DIGHB, 974-1616-03-DA-?, n/a" },
    { "CARDINAL", "CARDINAL, 979-1695-00-?-?" },
    { "RAVEN", "RAVEN, 979-1773-00-?-?" },
    { "RF32", "RF32_BRICK, 979-1259-50-?-?" },
    { "RFNH,", "NIGHTHAWK, 979-1455-02-?-?," },
    { "HSIO", "PHX_HSIO, 979-1363-00-?-?, n/a" },
    { "AWGMW", "PHX_MULTIWAVE, 982-7540-35-ZB-?, n/a"},
    { "DIGMW", "PHX_MULTIWAVE, 982-7540-35-ZB-?, n/a"},
    { "QTMU", "QTMU, 974-1111-00-?-?, qtmu" },
    { "HCOVI", "HCOVI, 974-1014-02-FA-?, n/a" },
    { "HVVI", "HVVI, 974-259-01-05-?, hvvi" },
    { "OVI", "OCTAL_VI, 974-122-00-?-?, ovi" },
    { "QFVI", "QFVI, 974-1073-03-AA-?, ovi" },
    { "VI16B", "HEX_VIB, 974-1025-02-CA-?, n/a" },
    { "VI16", "HEX_VI, 974-230-00-?-?, ovi" },
    { "VS1K", "VS1K, 974-1309-00-?-?, ovi" },
    { "PSM1", "PHX_PSM1, 969-1660-00-EF-?" },
    { "PSM5", "PHX_PSM5, 974-1799-00-EF-?" },
    { "PSM7", "PHX_PSM7, 969-2015-00-EF-?" },
    { "PSM8", "PHX_PSM8, 969-2016-00-EF-?" },
    { "UCST", "PHX_UCST, 979-1642-07-EF-?" },
    { "VIS16", "PHX_VIS16, 982-6194-35-ZB-?, n/a" },
    { "VIS72", "PHX_VIS72, 974-1534-00-?-?" },
    { "DPS16", "PHX_DPS16, 982-6136-35-ZB-?, n/a" },
    { "HDVI", "PHX_HDVI, 982-7642-35-ZB-?, n/a" },
    { "TUXEDO", "PHX_TUXEDO, 979-1640-07-EF-?" },
    { "PHX_SDU", "PHX_SDU, 974-1300-00-BA-?, n/a"},
    { "PHX_THCTL", "PHX_THCTL, 974-1297-01-BA-?, n/a"},
    { "PHX_THCTL3", "PHX_THCTL, 974-1784-01-BA-?, n/a"},
    { "DMD_DIBU", "DMD_DIBU, 671-7045-09-?-?, n/a"},
    { "EX_BACKPLANE_FX1", "EX_BACKPLANE_FX1, 956-249-01-?-?" },
    { "STEPBUSII_ADAP_NEW", "STEPBUSII_ADAP_NEW, 974-26-01-06-?, ovi" },
    { "TH_TMBDFX_DIR_TMP_REFCLK", "TH_TMBDFX_DIR_TMP_REFCLK, 974-1110-00-AA-?, ovi" }
};

std::map <std::string, std::string> InstrumentToRackMap = 
{
    { "DMM345A", "HP3458A, 874-5193-00-?-?, ovi" },
    { "DMM34401A", "HP34401A, 610-0042-00-?-? , n/a" }
};

// This is a list of instruments that would force us to generate an FX simulation
std::set <std::string> FX_Instruments = {
    "FX1",
    "FX2",
    "FXHS",
    "FXHV"
};

// This is a list of instruments that would force us to generate a DMD simulation
std::set <std::string> DMD_Instruments = {
};

UnisonConfigGen* UnisonConfigGen::
Instance()
{
    static UnisonConfigGen* instance = new UnisonConfigGen();
    return instance;
}

//
// Take the input vector of pin requirements which was generated from the
// adapterboard definition and compile a list of per slot instrument requirements
void UnisonConfigGen::
GenerateHWRequirementsMap(const Loadboard* lbd)
{
    SiteToRequirementsMap.clear();

    int NumberOfPins = lbd->NumOfPins();
    for (int ii = 0; ii < NumberOfPins; ii++)
    {
        const PackagePin *lp = lbd->GetPin(ii);
        if (!lp) continue;

        EVO_PinType *pt = (EVO_PinType *)lp->GetPinTypePtr();
        ev_RTLS_pin_type pin_type = pt ? pt->GetType() : NULL_PIN;
        if (pin_type == NULL_PIN || pin_type == GROUND_PIN) 
            continue;

        Connection *conn = lp->GetConnection();
        int numInstruments = conn->GetNumInstruments();
        InstrumentSet instrumentNames;
        for (int i = 0; i < numInstruments; i++)
            instrumentNames.insert(EV_NS(conn->GetInstrumentName(i)));

        ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            if (site > conn->GetMaxTCSite())
                continue;
            string tstr = EV_NS(conn->GetAsciiTCStr(site));
            int slotNumber = -1;
            bool atSyntax = (tstr[0] == '@');
            string slot = tstr.substr((atSyntax ? 1 : 0), tstr.find('.'));
            sscanf (slot.c_str(), "Slot%d", &slotNumber);
            if (slotNumber == -1) continue; // Skip resources without slot numbers
            if (atSyntax)
                slotNumber |= AtSlotFlag; // flag to indicate @Slot syntax
            SiteToRequirementsMap[site][slotNumber].insert(instrumentNames.begin(), instrumentNames.end());
        }
    }
}

std::vector<std::pair<std::string, std::string> > UnisonConfigGen::
GetSiteRequirements(int site)
{
    std::vector<std::pair<std::string, std::string> > rval;
    const SlotToInstrumentSetMap& slotToInstrumentsMap = SiteToRequirementsMap[site];
    for (auto slotToInstrumentsMapIter = slotToInstrumentsMap.begin(); 
          slotToInstrumentsMapIter != slotToInstrumentsMap.end(); slotToInstrumentsMapIter++)
    {
        int slot = slotToInstrumentsMapIter->first;
        bool atSyntax = (slot & AtSlotFlag);
        if (atSyntax) slot &= ~AtSlotFlag;

        ostringstream slotStr;
        slotStr << (atSyntax ? "@Slot" : "Slot") << slot;
        ostringstream instrumentStr;
        const InstrumentSet &instrumentSet = slotToInstrumentsMapIter->second;
        for (auto instrumentSetIter = instrumentSet.begin(); instrumentSetIter != instrumentSet.end(); instrumentSetIter++)
            instrumentStr << ((instrumentSetIter != instrumentSet.begin()) ? ", " : "") << *instrumentSetIter;
        rval.push_back (make_pair (slotStr.str(), instrumentStr.str()));
    }
    return rval;
}

//
// Generate a unison_config file which will hopefully load the adapterboard
// This is limited in several ways:
// - It doesn't support @slot syntax
// - It doesn't check for conflicts of any kind, the last definition for a slot wins
// - It always uses the first instrument type in the list if there is more than one
// - The board definitions per instrument type are hard coded
void UnisonConfigGen::UnisonConfigFileGen(ostream& out)
{
    m_slotRequirements.clear();
    //
    // First, merge the requirements from the different sites.
    for (auto SiteToRequirementsMapIter = SiteToRequirementsMap.begin(); 
          SiteToRequirementsMapIter != SiteToRequirementsMap.end(); 
          SiteToRequirementsMapIter++)
    {
        SlotToInstrumentSetMap& siteRequirements = SiteToRequirementsMapIter->second;
        for (auto siteRequirementsIter = siteRequirements.begin(); 
              siteRequirementsIter != siteRequirements.end(); siteRequirementsIter++)
        {
            int slot = siteRequirementsIter->first;
            InstrumentSet &instruments = siteRequirementsIter->second;
            if (slot & AtSlotFlag)
            {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Automatic config file gen is not supported for adapterboards using @slot syntax.");
                continue;
            }
            // Add instrument set to the merged map. Note that if there was already an entry
            // in the map it will be overwritten. If we have the same slot used in multiple places
            // with different instruments sets then it will use the last one.
            m_slotRequirements[slot] = *(instruments.begin());
        }
    }
    //
    // Iterate over the requirements, looking for boards which would force us to generate a particular
    // kind of simulator. The default is DMDx
    enum { XseriesHeader, DmdHeader, PhxHeader };
    int headerType = PhxHeader;
    for (auto m_slotRequirementsIter = m_slotRequirements.begin();
         m_slotRequirementsIter != m_slotRequirements.end(); m_slotRequirementsIter++)
    {
        if (FX_Instruments.count(m_slotRequirementsIter->second) == 1)
        {
            headerType = XseriesHeader;
            break;
        }
        if (DMD_Instruments.count(m_slotRequirementsIter->second) == 1)
        {
            headerType = DmdHeader;
            break;
        }
    }
    //
    // Output a header for the simulator. Also generate the requirements
    // for slots that always need to be there.
    switch (headerType)
    {
    case XseriesHeader:
        GenXseriesHeader(out); break;
    case DmdHeader:
        GenDmdHeader(out); break;
    case PhxHeader:
        GenPhxHeader(out); break;
    }
    //
    // Output rack and testhead inventory entries
    GenRackInventory(out);
    GenTestHeadInventory(out);
}

//
// Generate a header for a DMDx system.
// Add in required slots
// Substitute DMDx specific boards for instruments
void UnisonConfigGen::GenPhxHeader(ostream& out)
{
    int lastSlot = m_slotRequirements.rbegin()->first;
    out << "[infrastructure]" << endl;
    out << "type = DMDx" << endl;
    out << "variation = DMDx" << endl << endl;
    m_slotRequirements[0] = "PHX_SDU";
    m_slotRequirements[30] = "PHX_THCTL";
    if (lastSlot > 30)
    {
        m_slotRequirements[32] = "PHX_SDU";
        m_slotRequirements[62] = "PHX_THCTL";
    }
    // Substitute phx specific board types
    InstrumentToTestHeadMap["DPIN96"] = "PHX_DD1096_64, 982-7419-50-?-?, n/a";
    InstrumentToTestHeadMap["DPS16"] = "PHX_DPS16, 982-6136-35-ZB-?, n/a";
    InstrumentToTestHeadMap["VIS16"] = "PHX_VIS16, 982-6194-35-ZB-?, n/a";
    InstrumentToTestHeadMap["HDVI"] = "PHX_HDVI, 982-7642-35-ZB-?, n/a";
    InstrumentToTestHeadMap["AWGMW"] = "PHX_MULTIWAVE, 982-7540-35-ZB-?, n/a";
    InstrumentToTestHeadMap["DIGMW"] = "PHX_MULTIWAVE, 982-7540-35-ZB-?, n/a";
}

//
// Generate a header for a DMD system.
// Add in required slots
// Substitute DMD specific boards for instruments
void UnisonConfigGen::GenDmdHeader(ostream& out)
{
    int lastSlot = m_slotRequirements.rbegin()->first;
    out << "[infrastructure]" << endl;
    out << "type = DMD" << endl;
    out << "variation = D10" << endl << endl;
    m_slotRequirements[9] = "DMD_DIBU";
    if (lastSlot > 9)
        m_slotRequirements[19] = "DMD_DIBU";
    if (lastSlot > 19)
        m_slotRequirements[29] = "DMD_DIBU";

    // Substitute dmd specific board types
    InstrumentToTestHeadMap["DPIN96"] = "DMD_DD1096_64, 671-7419-50-AA-?, n/a";
    InstrumentToTestHeadMap["DPS16"] = "DMD_DPS16, 672-6136-06-?-?";
    InstrumentToTestHeadMap["VIS16"] = "DMD_VIS16, 672-6194-07-CC-?, n/a";
    InstrumentToTestHeadMap["HDVI"] = "DMD_HDVI, 671-7642-07-CC-?, n/a";
    InstrumentToTestHeadMap["AWGMW"] = "DMD_MULTIWAVE, 671-7540-30-?-?, n/a";
    InstrumentToTestHeadMap["DIGMW"] = "DMD_MULTIWAVE, 671-7540-30-?-?, n/a";
}

//
// Generate a header for a FX system.
// Add in required slots
void UnisonConfigGen::GenXseriesHeader(ostream& out)
{
    int lastSlot = m_slotRequirements.rbegin()->first;
    out << "[Baselines]" << endl;
    out << "DigitalBaseline=0" << endl << endl;
    m_slotRequirements[0] = "EX_BACKPLANE_FX1";
    m_slotRequirements[1] = "STEPBUSII_ADAP_NEW";
    m_slotRequirements[17] = "TH_TMBDFX_DIR_TMP_REFCLK";
    if (lastSlot > 31)
    {
        m_slotRequirements[32] = "EX_BACKPLANE_FX1";
        m_slotRequirements[33] = "STEPBUSII_ADAP_NEW";
        m_slotRequirements[49] = "TH_TMBDFX_DIR_TMP_REFCLK";
    }
    if (lastSlot > 63)
    {
        m_slotRequirements[64] = "EX_BACKPLANE_FX1";
        m_slotRequirements[65] = "STEPBUSII_ADAP_NEW";
        m_slotRequirements[81] = "TH_TMBDFX_DIR_TMP_REFCLK";
    }
    if (lastSlot > 95)
    {
        m_slotRequirements[96] = "EX_BACKPLANE_FX1";
        m_slotRequirements[97] = "STEPBUSII_ADAP_NEW";
        m_slotRequirements[113] = "TH_TMBDFX_DIR_TMP_REFCLK";
    }
}

//
// Output the RackInventory section of a config file
void UnisonConfigGen::GenRackInventory(ostream& out)
{
    out << "[RackInventory]" << endl;
    for (auto m_slotRequirementsIter = m_slotRequirements.begin();
         m_slotRequirementsIter != m_slotRequirements.end(); m_slotRequirementsIter++)
    {
        int slot = m_slotRequirementsIter->first;
        string& instrument = m_slotRequirementsIter->second;
        auto InstrumentToRackMapIter = InstrumentToRackMap.find(instrument);
        if (InstrumentToRackMapIter != InstrumentToRackMap.end())
            out << "S" << slot << " = " << InstrumentToRackMapIter->second << endl;
    }
    out << endl;
}

//
// Output the TestHeadInventory section of a config file
void UnisonConfigGen::GenTestHeadInventory(ostream& out)
{
    out << "[TestHeadInventory]" << endl;
    for (auto m_slotRequirementsIter = m_slotRequirements.begin();
         m_slotRequirementsIter != m_slotRequirements.end(); m_slotRequirementsIter++)
    {
        int slot = m_slotRequirementsIter->first;
        string& instrument = m_slotRequirementsIter->second;
        auto InstrumentToTestHeadMapIter = InstrumentToTestHeadMap.find(instrument);
        if (InstrumentToTestHeadMapIter != InstrumentToTestHeadMap.end())
            out << "S" << slot << " = " << InstrumentToTestHeadMapIter->second << endl;
    }
    out << endl;
}


