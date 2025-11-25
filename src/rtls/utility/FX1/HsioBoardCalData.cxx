//
// HsioBoardCalData.cxx
// Kurt R. Bunce
// November 23, 2009
// 
// The classes declared here provide access to the calibration data
// for one HSIO board through the Unison XML infrastructure
// 

//use of TesterBusIf
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

#include "HsioBoardCalData.hxx"
#include "corelib/caldata/CalFile.h"
#include "VFile.hxx"
#include <tm_globals.hxx>
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include <IDrivers.h> 



extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

int HsioBoardCalData::Index (int tcn)
{
    if (tcn >= HSIOTX1P)
        tcn -= HSIOTX1P;
    return tcn & 0x1f;
}

const HsioBoardCalData::elem &HsioBoardCalData::branch (granularity gran, int tcn)
{
    int ix = Index (tcn);

    switch (gran)
    {
    case fmt001: return root()["fmt001"][ix]; 
    case fmt002: return root()["fmt002"][ix >> 1]; 
    case fmt004: return root()["fmt004"][ix >> 2]; 
    case fmt008: return root()["fmt008"][ix >> 3]; 
    case fmt016: return root()["fmt016"][ix >> 4]; 
    case fmt032: return root()["fmt032"];
    }
    return root()["fmt001"][ix];
}
HsioBoardCalData::elem &HsioBoardCalData::wr_branch (granularity gran, int tcn)
{
   int ix = Index(tcn);

    switch (gran)
    {
    case fmt001: return writeAccess()["fmt001"][ix]; 
    case fmt002: return writeAccess()["fmt002"][ix >> 1]; 
    case fmt004: return writeAccess()["fmt004"][ix >> 2]; 
    case fmt008: return writeAccess()["fmt008"][ix >> 3]; 
    case fmt016: return writeAccess()["fmt016"][ix >> 4]; 
    case fmt032: return writeAccess()["fmt032"];
    }
    return writeAccess()["fmt001"][ix];
}
void HsioBoardCalData::loadFile (EV_Pgid pin)
{
    LoadFileTcn(pin.GetTCNum());
}
void HsioBoardCalData::LoadFileTcn(int tcn)
{
    std::string fname = FilePath(tcn);
    FILE *fp = fopen(fname.c_str(), "r");
    if (fp)
    {
        fclose (fp);
        setContainer(new LTXC::Core::CalFile(fname));
        load();
    }
    else if (EVt_CONNECTED_TO_TESTER)
    {
        UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
        int slot, ch;

       if (tcn < HSIOTX1P)
         tcn += HSIOTX1P;
 
        utl->GetSlotAndChannel(tcn, slot, ch);
        ch++; // the pins should be 1 based

        std::cout << "Unable to read the HSIO calibration file:" << std::endl 
            << fname << std::endl 
            << "for slot: " << slot << std::endl;
    }
    loadDefault(false);
}

void HsioBoardCalData::saveFile (int tcn)
{
	setContainer(new LTXC::Core::CalFile(FilePath(tcn)));
	save();
}

std::string HsioBoardCalData::FilePath (int tcn)
{
    char path[1060];
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    StiFlashHeader eeprom;
    std::ostringstream os;
	const char* sn ;
    int slot, ch;
	
	LTXC::Core::TesterBusIf testerBusIf;
    
	//get slot #
	if (tcn < HSIOTX1P)
        tcn += HSIOTX1P;
    utl->GetSlotAndChannel(tcn, slot, ch);


    calpath(path);
    if (EVt_CONNECTED_TO_TESTER ){
		//use slot to get InstrumentTable to get InstrumentId which gets the serial number
		LTXC::Core::TesterBus::InstrumentTable	&instTable = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
		LTXC::Core::InstrumentId const &instID = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot)->getId();
		sn = instID.serialNum().c_str();
        os << path << "/HsioXsn_" <<  sn << ".xml" ;
    }
	else
       os << path << "/HsioXslot_" << slot << ".xml";
    return os.str();
}
void HsioBoardCalData::start_hw_up (int &tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
    inhibit (tcn, 0x3);
}
void HsioBoardCalData::shut_hw_down (int tcn)
{
    HsioDcvPoll 
        (BPEST, tcn, 
           ( 1 << 11) // Fifo Not empty
         | ( 1 << 9 ) // PMU Busy
         | ( 1 << 5 ) // SD Busy
         | ( 1 << 2 ), // DAC Busy
         0, 50E-3, "BIBB FIFO will Not Empty");
    inhibit (tcn, 0x2);
}
void HsioBoardCalData::inhibit (int tcn, int dat)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
   tr_write_int (SLVLCTRL, ~tcn,    dat, 0);
   tr_write_int (SLVLCTRL, ~( tcn + 16), dat, 0);
   tr_write_int (BPEINH,   ~tcn,    dat, 0);
}
void HsioBoardCalData::defaultRegisters (int tcn)
{
    full_list list;
    Adjuster **ptr, **ending;

    start_hw_up(tcn);
    for (ptr = list.adj_list (ending); ptr != ending; ++ptr)
    {
        Adjuster &adj = **ptr;
        int j, step = gran2step (adj.GetGran());

        HsioDcvPoll (BPEST, tcn, 1 << 11, 0, 50E-3, "BIBB FIFO will Not Empty");
        for (j = 0; j <32; j += step)
            adj.SetHardware((tcn + j));
    }
    shut_hw_down (tcn);
}
void HsioBoardCalData::setRegisters (int tcn)
{
    LoadFileTcn(tcn);
    start_hw_up(tcn);

    full_list list;
    Adjuster **ptr, **ending;

    for (ptr = list.adj_list (ending); ptr != ending; ++ptr)
    {
        Adjuster &adj = **ptr;
        granularity gran = adj.GetGran();
        int step = gran2step(gran), j;  

        HsioDcvPoll (BPEST, tcn, 1 << 11, 0, 50E-3, "BIBB FIFO will Not Empty");
        for (j = 0; j <32; j += step)
        {
            adj.GetXML(branch(gran, tcn + j));
            adj.SetHardware((tcn + j));
        }
    }
    shut_hw_down (tcn);
}
int HsioBoardCalData::gran2step (granularity gran)
{
    switch (gran)
    {
    case fmt001: return  1; 
    case fmt002: return  2; 
    case fmt004: return  4; 
    case fmt008: return  8; 
    case fmt016: return 16; 
    case fmt032: return 32; 
    }
    return 1;
}
void HsioBoardCalData::loadDefault (bool writeable)
{
    Characterizer **ptr, **ending;
    full_list list;

    elem &root = writeAccess();

    for (ptr = list.char_list(ending); ptr != ending; ++ptr)
    {
        Characterizer &czr = **ptr;
        int j;

        switch (czr.GetGran())
        {
        case fmt001: 
            for (j = 0; j < 32; ++j) 
                czr.SetDefault(root.create("fmt001", elem::Table).create(j)); 
            break; 
        case fmt002: 
            for (j = 0; j < 16; ++j) 
                czr.SetDefault(root.create("fmt002", elem::Table).create(j)); 
            break; 
        case fmt004: 
            for (j = 0; j < 8; ++j)  
                czr.SetDefault(root.create("fmt004", elem::Table).create(j)); 
            break; 
        case fmt008: 
            for (j = 0; j < 4; ++j)  
                czr.SetDefault(root.create("fmt008", elem::Table).create(j)); 
            break; 
        case fmt016: 
            for (j = 0; j < 2; ++j)  
                czr.SetDefault(root.create("fmt016", elem::Table).create(j)); 
            break; 
        case fmt032: 
            czr.SetDefault(root.create("fmt032")); 
            break;
        }
    }
}
bool HsioBoardCalData::checkCalBlockExist(std::string branch, int channel, std::string fullName, int subChannel)
{
	bool doesExist(false);

	//Check if specific section exist in the calfile one label at a time.
	doesExist = root().find(branch.c_str());
	if (doesExist)
		doesExist = root().find(branch.c_str())->find(channel);
	if (doesExist)
		doesExist = root().find(branch.c_str())->find(channel)->find(fullName.c_str());
	if (doesExist)
		doesExist = root().find(branch.c_str())->find(channel)->find(fullName.c_str())->find(subChannel);

	return doesExist;
}
void HsioBoardCalData::markUnusedCalAsInvalid (void)
{
	//PlutoDAC branch is unused
	for (int ch = 0; ch < 4; ++ch) {

		if (!checkCalBlockExist("fmt008", ch, "plutoDAC"))
			continue;

		writeAccess()["fmt008"][ch]["plutoDAC"].markForUpdate(LTXC::Core::CalData::Element::Inactive);
	}
	//Ppmu MI rg8ua branch is unused for Xseries.
	std::string systemType(LTXC::Core::TesterBusIf().getSystemTypeName());

	if (systemType != "VTAP" && systemType != "Diamondx") //VTAP and Diamondx are the names of DxV and DMDx systems.
		for (int ch = 0; ch < 32; ++ch) {

			if (!checkCalBlockExist("fmt001", ch, "Ppmu.MI.rg8ua"))
				continue;

			writeAccess()["fmt001"][ch]["Ppmu.MI.rg8ua"].markForUpdate(LTXC::Core::CalData::Element::Inactive);
		}
}
//
// the levels adjusters form a hierarchy with a final node for each kind
// of level.  Vih is different from the others because it has two dimensional
// cal data. Most of the other  specialization 
// is in the constructors to handle different default values.
// 
void HsioBoardCalData::levelBase::DfltArray 
    (LvlArray &dat, double min, double max)
{
    double step = (max - min) / 16;

    for (int j = 0; j < 17; ++j)
    {
        dat[j] = min;
        min += step;
    }
}
HsioBoardCalData::levelBase::levelBase
    (const char *name, reg_names reg, elem::ElemType etype)
: Adjuster("level",fmt004,etype)
{
    m_reg = reg;
    grow_tree (name);
}
HsioBoardCalData::levelOneDim::levelOneDim
    (const char *name, reg_names reg, double min, double max)
: levelBase(name,reg,elem::DArray)
{
    DfltArray(m_val,min,max);
}
HsioBoardCalData::levelVswing::levelVswing(void)
:levelOneDim("Vswing",  BDRSCAL,   -1.5,  0)
{
}
HsioBoardCalData::levelVcTerm::levelVcTerm(void)
:levelOneDim("VcTerm",  BVCTRMCAL, 0,     1.5)
{
}
HsioBoardCalData::levelVoda::levelVoda(void)
:levelOneDim("Voda",    BDCRHCAL,  -1.5,  1.5)
{
}
HsioBoardCalData::levelVshift::levelVshift(const char *name, reg_names reg)
:levelOneDim(name, reg, -1.5,  0.0)
{
}
HsioBoardCalData::levelVshiftp::levelVshiftp (void)
:levelVshift("Vshiftp", BVSFTPCAL)
{
}
HsioBoardCalData::levelVshiftn::levelVshiftn (void)
:levelVshift("Vshiftn", BVSFTNCAL)
{
}
HsioBoardCalData::levelVih::levelVih
    (const char *name, double min, double max)
: levelBase(name, BDRHCAL, elem::Table)
{
    for (int j = 0; j < 17; ++j)
         DfltArray(m_val[j], min, max);
}
HsioBoardCalData::levelVihA::levelVihA (void)
:levelVih("vih1V8", 0, 1.8)
{
}
HsioBoardCalData::levelVihB::levelVihB (void)
:levelVih("vih", 0, 1.5)
{
}
void HsioBoardCalData::levelOneDim::OnSetDefault (elem      &root)
{
    LTXC::Cosmos::ConstArrayOfDouble cad(m_val, 17, false);

    root.setDefault(cad);
}
void HsioBoardCalData::levelVih::OnSetDefault (elem &root)
{
    for (int j = 0; j < 17; ++j)
    {
        LTXC::Cosmos::ConstArrayOfDouble cad(m_val[j], 17, false);

        root.create(j, elem::DArray).setDefault(cad);
    }
}
void HsioBoardCalData::levelOneDim::OnGetXML (const elem &root)
{
    GetX(m_val,root);
}
void HsioBoardCalData::levelVih::OnGetXML (const elem &root)
{
    for (int j = 0; j < 17; ++j)
        GetX(m_val[j],root[j]);
}
void HsioBoardCalData::levelBase::GetX(LvlArray &dat, const elem &root)
{
    for (int k = 0; k < 17; ++k)
        dat[k] = root.getD(k);
}
void HsioBoardCalData::levelOneDim::OnSetXML (elem &root) const
{
    LTXC::Cosmos::ConstArrayOfDouble cad(m_val, 17, false);

    root.setDArray(cad);
}
void HsioBoardCalData::levelVih::OnSetXML (elem &root) const
{
    for (int j = 0; j < 17; ++j)
    {
        LTXC::Cosmos::ConstArrayOfDouble cad(m_val[j], 17, false);

        root[j].setDArray(cad);
    }
}
void HsioBoardCalData::levelOneDim::OnSetHardware(int tcn)
{
    SetHw(m_val, tcn);
}
void HsioBoardCalData::levelVih::OnSetHardware(int tcn)
{
    if (tcn >= HSIOTX1P)
       tcn -= HSIOTX1P;
    HsioDcvPoll (BPEST, tcn, 1 << 11, 0, 50E-3, "BIBB FIFO will Not Empty");
    for (int j = 0; j < 17; ++j)
    {
        tr_write_int(BPESWINGIX, ~tcn, j, 0);
        SetHw(m_val[j], tcn);
    }
}
void HsioBoardCalData::levelBase::SetHw(LvlArray &dat, int tcn)
{
    if (tcn >= HSIOTX1P)
       tcn -= HSIOTX1P;
    tr_write_int(BPECALSEL, ~tcn, 1 << 5, 0);
    for (int k = 0; k < 17; ++k)
        tr_write_float(m_reg, ~tcn, dat[k], 0);
}
//
// The Characterizer is a base class that
//  maintains data that is nevr applied to hardware.
// It is maintained in the XML system so that caling software can get it.
// 
HsioBoardCalData::Characterizer::Characterizer 
    (const char *node, granularity gran, elem::ElemType etype)
{
    m_gran = gran;
    m_etype = etype;
    m_full_name = node;
    m_name_vec.push_back (node);
}
HsioBoardCalData::elem &HsioBoardCalData::Characterizer::grown_node 
    (elem &root, std::vector<const char *>::iterator it)
{
    const char *name = *it++;
    if (m_name_vec.end() == it)
        return root.create(name, m_etype);
    else
        return grown_node(root.create(name), it);
}
void HsioBoardCalData::Characterizer::grow_tree (const char *name)
{
    m_full_name += '.';
    m_full_name += name;
    m_name_vec.push_back(name);
}
void HsioBoardCalData::Characterizer::SetDefault (elem &root)
{
    OnSetDefault(grown_node(root,m_name_vec.begin()));
}
void HsioBoardCalData::Characterizer::GetXML (const elem &root)
{
    OnGetXML(root[m_full_name.c_str()]);
}
void HsioBoardCalData::Characterizer::SetXML (elem &root) const
{
    OnSetXML(root[m_full_name.c_str()]);
}
void HsioBoardCalData::Adjuster::SetHardware(int tcn)
{
    OnSetHardware (tcn);
}
HsioBoardCalData::granularity HsioBoardCalData::Characterizer::GetGran (void) const
{
    return m_gran;
}
void HsioBoardCalData::GetXML (int tcn, Characterizer &czr)
{
    czr.GetXML(branch(czr.GetGran(), tcn));
}
void HsioBoardCalData::SetXML (int tcn, const Characterizer &czr)
{
    czr.SetXML(wr_branch(czr.GetGran(),tcn));
}
//
// The adjuster adds to the characterizer by providing the ability to
// apply its contents to the hardware.
// 
HsioBoardCalData::Adjuster::Adjuster 
    (const char *node, granularity gran, elem::ElemType etype)
: Characterizer (node,gran,etype)
{
}
HsioBoardCalData::xferCal::xferCal (void)
: Characterizer ("xferCal", fmt032, elem::Branch)
{ 
    r32ma      = 63.67;
    r8ma       = 255.0;
    r2ma       = 1e3;
    r500ua     = 3.9e3;
    adc_gain   = 1.0;
    adc_offset = 0.0;
}
void HsioBoardCalData::xferCal::OnSetDefault (elem &root)
{
    root.create("Resistor").create("r32ma", elem::DValue).setDefault(r32ma ); //64.0);
    root.create("Resistor").create("r8ma",  elem::DValue).setDefault(r8ma ); //250.0);
    root.create("Resistor").create("r2ma",  elem::DValue).setDefault(r2ma ); //1e3);
    root.create("Resistor").create("r500ua", elem::DValue).setDefault(r500ua ); //4e3);
    root.create("Gain",     elem::DValue).setDefault(adc_gain ); //1.0);
    root.create("Offset",   elem::DValue).setDefault(adc_offset ); //0.0);
}
void HsioBoardCalData::xferCal::OnSetXML (elem &root) const
{
    root["Resistor.r32ma"].setD(r32ma ); //64.0);
    root["Resistor.r8ma" ].setD(r8ma ); //250.0);
    root["Resistor.r2ma" ].setD(r2ma ); //1e3);
    root["Resistor.r500ua"].setD(r500ua ); //4e3);
    root["Gain"         ].setD(adc_gain ); //1.0);
    root["Offset"       ].setD(adc_offset ); //0.0);
}
void HsioBoardCalData::xferCal::OnGetXML (const elem &root)
{
    r32ma      = root["Resistor.r32ma" ].getD(); //64.0);
    r8ma       = root["Resistor.r8ma"  ].getD(); //250.0);
    r2ma       = root["Resistor.r2ma"  ].getD(); //1e3);
    r500ua     = root["Resistor.r500ua" ].getD(); //4e3);
    adc_gain   = root["Gain"          ].getD(); //1.0);
    adc_offset = root["Offset"        ].getD(); //0.0);
}
void HsioBoardCalData::xferCal::store_tpa (int pin) const
{
    EVk_hsio_cal_t tpa_cal;
    tpa_cal.m_gain = adc_gain;
    tpa_cal.m_offset = adc_offset;
    evK_load_std_cal(EVk_HSIO_KEY, pin, &tpa_cal, sizeof(EVk_hsio_cal_t));
}
void HsioBoardCalData::plutoDAC::OnSetDefault(elem &root)
{
    LTXC::Cosmos::ConstArrayOfInt cal(m_val, 5, false);

    root.setDefault(cal);
}
void HsioBoardCalData::plutoDAC::OnSetXML(elem &root) const
{
    LTXC::Cosmos::ConstArrayOfInt cal(m_val, 5, false);

    root.setIArray(cal);
}
void HsioBoardCalData::plutoDAC::OnGetXML(const elem &root)
{
    for (int j = 0; j < 5; ++j)
        m_val[j] = root.getI(j);
}
void HsioBoardCalData::plutoDAC::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
    int x, *pt = m_val;

    x  = convert (*pt++, 1) << 9;
    x |= convert (*pt++, 2) << 5;
    x |= convert (*pt++, 3);
    tr_write_int(BPMUMDCAL, ~tcn, x, 0);

    x  = convert (*pt++, 4) << 7;
    x |= convert (*pt, 5);
    tr_write_int(BPMUUDCAL, ~tcn, x, 0);
}
int HsioBoardCalData::plutoDAC::convert (int val, int bits)
{
    int 
        sign = 1 << bits,
        we = sign << 1,
        mask = sign - 1;

    if (val < 0)
        return we | sign | (mask & -val);
    else
        return we | (mask & val);
}
HsioBoardCalData::plutoDAC::plutoDAC(void)
: Adjuster("plutoDAC", fmt008, elem::IArray)
{
    for (int j = 0; j < 5; ++j)
        m_val[j] = 0;
}
//
// Lapis LVDS
// 
void HsioBoardCalData::lapisLvds::OnSetHardware(int tcn)
{
	EVk_hsio_lvdsCal_t tpa_lvdsCal;

	// no need to load to HW, the runtime will do it after Freq is set.
    //HsioSDFpga::lvds90PhaseSetByRsrc_o( tcn, m_out); 
	// HsioSDFpga::lvds90PhaseSetByRsrc_i( tcn, m_in);

    tpa_lvdsCal.m_LvdsIn = m_in;
     tpa_lvdsCal.m_LvdsOut = m_out;
    tpa_lvdsCal.m_LvdsIn64G = m_in64G;
    tpa_lvdsCal.m_LvdsOut64G = m_out64G;
     evK_load_std_cal(EVk_HSIO_LVDS_KEY, tcn, &tpa_lvdsCal, sizeof(EVk_hsio_lvdsCal_t));

}
void HsioBoardCalData::lapisLvds::OnSetDefault(elem &root)  
{
    root.create("EyeIn" ,elem::IValue).setDefault((int)m_in);
    root.create("EyeOut",elem::IValue).setDefault((int)m_out);
    root.create("EyeIn64G" ,elem::IValue).setDefault((int)m_in64G);
    root.create("EyeOut64G",elem::IValue).setDefault((int)m_out64G);
}
void HsioBoardCalData::lapisLvds::OnGetXML(const elem &root)
{
    m_in  = root["EyeIn" ].getI();
    m_out = root["EyeOut"].getI();
    m_in64G  = root["EyeIn64G" ].getI();
    m_out64G = root["EyeOut64G"].getI();
}
void HsioBoardCalData::lapisLvds::OnSetXML(elem &root) const
{
    root["EyeIn" ].setI(m_in );
    root["EyeOut"].setI(m_out);
    root["EyeIn64G" ].setI(m_in64G );
    root["EyeOut64G"].setI(m_out64G);
}
HsioBoardCalData::lapisLvds::lapisLvds (void)
: Adjuster("lapisLvds", fmt016, elem::Branch)
{
    m_in = 115;
	m_out = 135;
    m_in64G = 168;
    m_out64G = 205;
}
//
// ppmu overides
// 

void HsioBoardCalData::ppmuVclamp::OnSetHardware(int tcn)
{
   
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
//    HsioDcvPoll (BPEST, pin, 1 << 11, 0, 50E-3, "BIBB FIFO will Not Empty");
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//need to set fv mode/need to set current range as well(8uA)
   tr_write_float(BPMUCLCALG, ~tcn, m_lo.m_gain, 0 );
   tr_write_float(BPMUCLCALO, ~tcn, m_lo.m_offset, 0 );
   tr_write_float(BPMUCHCALG, ~tcn, m_hi.m_gain, 0 );
   tr_write_float(BPMUCHCALO, ~tcn, m_hi.m_offset, 0 );
   tr_write_int(BPMUMD, ~tcn, 0x1A, 0 );//need to set fv mode/need to set current range as well(8mA)
   tr_write_float(BPMUCLCALG, ~tcn, m_lo.m_gain, 0 );
   tr_write_float(BPMUCLCALO, ~tcn, m_lo.m_offset, 0 );
   tr_write_float(BPMUCHCALG, ~tcn, m_hi.m_gain, 0 );
   tr_write_float(BPMUCHCALO, ~tcn, m_hi.m_offset, 0 );
   tr_write_int(BPMUMD, ~tcn, 0x1E, 0 );//need to set fv mode/need to set current range as well(32mA)
   tr_write_float(BPMUCLCALG, ~tcn, m_lo.m_gain, 0 );
   tr_write_float(BPMUCLCALO, ~tcn, m_lo.m_offset, 0 );
   tr_write_float(BPMUCHCALG, ~tcn, m_hi.m_gain, 0 );
   tr_write_float(BPMUCHCALO, ~tcn, m_hi.m_offset, 0 );
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuVclamp::OnSetDefault(elem &root)  
{
    m_hi.SetDef(root.create("Hi"));
    m_lo.SetDef(root.create("Lo"));
}
void HsioBoardCalData::ppmuVclamp::OnGetXML(const elem &root)
{
    m_hi.GetX(root["Hi"]);
    m_lo.GetX(root["Lo"]);
}
void HsioBoardCalData::ppmuVclamp::OnSetXML(elem &root) const
{
    m_hi.SetX(root["Hi"]);
    m_lo.SetX(root["Lo"]);
}
void HsioBoardCalData::ppmuIclamp::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
   //8ma
   tr_write_int(BPMUMD, ~tcn, 0x1B, 0 );//need to set irange and fi mode
   tr_write_float(BPMUCHCALG, ~tcn, m_8ma.m_hi.m_gain, 0 );
   tr_write_float(BPMUCHCALO, ~tcn, m_8ma.m_hi.m_offset, 0 );
   tr_write_float(BPMUCLCALG, ~tcn, m_8ma.m_lo.m_gain, 0 );
   tr_write_float(BPMUCLCALO, ~tcn, m_8ma.m_lo.m_offset, 0 );
   //32ma
   tr_write_int(BPMUMD, ~tcn, 0x1F, 0 );//need to set irange and fi mode
   tr_write_float(BPMUCHCALG, ~tcn, m_32ma.m_hi.m_gain, 0 );
   tr_write_float(BPMUCHCALO, ~tcn, m_32ma.m_hi.m_offset, 0 );
   tr_write_float(BPMUCLCALG, ~tcn, m_32ma.m_lo.m_gain, 0 );
   tr_write_float(BPMUCLCALO, ~tcn, m_32ma.m_lo.m_offset, 0 );
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuIclamp::OnSetDefault(elem &root)  
{
     m_8ma.m_hi.SetDef(root.create("rg8ma" ).create("Hi"));
     m_8ma.m_lo.SetDef(root.create("rg8ma" ).create("Lo"));
    m_32ma.m_hi.SetDef(root.create("rg32ma").create("Hi"));
    m_32ma.m_lo.SetDef(root.create("rg32ma").create("Lo"));
}
void HsioBoardCalData::ppmuIclamp::OnGetXML(const elem &root)
{
     m_8ma.m_hi.GetX(root["rg8ma.Hi" ]);
     m_8ma.m_lo.GetX(root["rg8ma.Lo" ]);
    m_32ma.m_hi.GetX(root["rg32ma.Hi"]);
    m_32ma.m_lo.GetX(root["rg32ma.Lo"]);
}
void HsioBoardCalData::ppmuIclamp::OnSetXML(elem &root) const
{
     m_8ma.m_hi.SetX(root["rg8ma.Hi" ]);
     m_8ma.m_lo.SetX(root["rg8ma.Lo" ]);
    m_32ma.m_hi.SetX(root["rg32ma.Hi"]);
    m_32ma.m_lo.SetX(root["rg32ma.Lo"]);
}
void HsioBoardCalData::ppmuFV::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;

   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//need to set fv mode/need to set current range as well(8uA)
   tr_write_float(BPMUFCALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUFCALO, ~tcn, m_go.m_offset, 0 );  
   tr_write_int(BPMUMD, ~tcn, 0x1A, 0 );//need to set fv mode/need to set current range as well(8mA)
   tr_write_float(BPMUFCALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUFCALO, ~tcn, m_go.m_offset, 0 );  
   tr_write_int(BPMUMD, ~tcn, 0x1E, 0 );//need to set fv mode/need to set current range as well(32mA)
   tr_write_float(BPMUFCALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUFCALO, ~tcn, m_go.m_offset, 0 );  
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuFV::OnSetDefault(elem &root)  
{
    m_go.SetDef(root);
}
void HsioBoardCalData::ppmuFV::OnGetXML(const elem &root)
{
    m_go.GetX(root);
}
void HsioBoardCalData::ppmuFV::OnSetXML(elem &root) const
{
    m_go.SetX(root);
}
void HsioBoardCalData::ppmuMV::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;

   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//need to set fv mode/need to set current range as well(8uA)
   tr_write_float(BPMUACALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_go.m_offset, 0 ); 
   tr_write_int(BPMUMD, ~tcn, 0x1A, 0 );//need to set fv mode/need to set current range as well(8mA)
   tr_write_float(BPMUACALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_go.m_offset, 0 ); 
   tr_write_int(BPMUMD, ~tcn, 0x1E, 0 );//need to set fv mode/need to set current range as well(32mA)
   tr_write_float(BPMUACALG, ~tcn, m_go.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_go.m_offset, 0 ); 
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuMV::OnSetDefault(elem &root)  
{
    m_go.SetDef(root);
}
void HsioBoardCalData::ppmuMV::OnGetXML(const elem &root)
{
    m_go.GetX(root);
}
void HsioBoardCalData::ppmuMV::OnSetXML(elem &root) const
{
    m_go.SetX(root);
}
void HsioBoardCalData::ppmuFI::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;
 
   /// Check BIBB Firmware Mode - in LegacyMode the PPMU FI internal gain is set to 1.0, otherwise it's 1.125.
    boolean bibbLegacyMode = FALSE;

    int32 bibbRev = tr_read_int(TPA_0, BREVHS, ~tcn, 0);//read bibb rev
    int32 majorRev = bibbRev & 0xFF;
    int32 minorRev = bibbRev & 0xFF00;

    bibbRev = (majorRev<<8) | (minorRev>>8);

    if(bibbRev < 0x0406)  bibbLegacyMode = TRUE;
  
    if( !bibbLegacyMode )  bibbLegacyMode = !(BIT_0 & (tr_read_int(TPA_0, BSWMODE, ~tcn, 0)));//check bibb cal mode
 //8ma
    tr_write_int(BPMUMD, ~tcn, 0x1B, 0 );//need to set irange and fi mode
    if(bibbLegacyMode){
       tr_write_float(BPMUFCALG, ~tcn, m_8ma.m_pos.m_gain*1.125, 0 );
       tr_write_float(BPMUFCALO, ~tcn, m_8ma.m_pos.m_offset*1.125, 0 );
    }else{    
   tr_write_float(BPMUFCALG, ~tcn, m_8ma.m_pos.m_gain, 0 );
   tr_write_float(BPMUFCALO, ~tcn, m_8ma.m_pos.m_offset, 0 );
       }
   //32ma
   tr_write_int(BPMUMD, ~tcn, 0x1F, 0 );//need to set irange and fi mode
   if(bibbLegacyMode){
      tr_write_float(BPMUFCALG, ~tcn, m_32ma.m_pos.m_gain*1.125, 0 );
      tr_write_float(BPMUFCALO, ~tcn, m_32ma.m_pos.m_offset*1.125, 0 ); 
   }else{
   tr_write_float(BPMUFCALG, ~tcn, m_32ma.m_pos.m_gain, 0 );
   tr_write_float(BPMUFCALO, ~tcn, m_32ma.m_pos.m_offset, 0 ); 
   }
   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuFI::OnSetDefault(elem &root)  
{
     m_8ma.m_pos.SetDef(root.create("rg8ma" ).create("Pos"));
     m_8ma.m_neg.SetDef(root.create("rg8ma" ).create("Neg"));
    m_32ma.m_pos.SetDef(root.create("rg32ma").create("Pos"));
    m_32ma.m_neg.SetDef(root.create("rg32ma").create("Neg"));
}
void HsioBoardCalData::ppmuFI::OnGetXML(const elem &root)
{
     m_8ma.m_pos.GetX(root["rg8ma.Pos" ]);
     m_8ma.m_neg.GetX(root["rg8ma.Neg" ]);
    m_32ma.m_pos.GetX(root["rg32ma.Pos"]);
    m_32ma.m_neg.GetX(root["rg32ma.Neg"]);
}
void HsioBoardCalData::ppmuFI::OnSetXML(elem &root) const
{
     m_8ma.m_pos.SetX(root["rg8ma.Pos" ]);
     m_8ma.m_neg.SetX(root["rg8ma.Neg" ]);
    m_32ma.m_pos.SetX(root["rg32ma.Pos"]);
    m_32ma.m_neg.SetX(root["rg32ma.Neg"]);
}
void HsioBoardCalData::ppmuMI::OnSetHardware(int tcn)
{
   if (tcn >= HSIOTX1P)
      tcn -= HSIOTX1P;

   //without common mode
   //8ua
   tr_write_int(BPMUMD, ~tcn, 0x13, 0 );//need to set irange and current mode
   tr_write_float(BPMUACALG, ~tcn, m_8ua.m_pos.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_8ua.m_pos.m_offset, 0 );
   tr_write_float(BPMUACALCM, ~tcn, m_8ua.m_cmrr.m_offset, 0 );
   //8ma
   tr_write_int(BPMUMD, ~tcn, 0x1B, 0 );//need to set irange and current mode
   tr_write_float(BPMUACALG, ~tcn, m_8ma.m_pos.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_8ma.m_pos.m_offset, 0 );
   tr_write_float(BPMUACALCM, ~tcn, m_8ma.m_cmrr.m_offset, 0 );
   //32ma
   tr_write_int(BPMUMD, ~tcn, 0x1F, 0 );//need to set irange and current mode
   tr_write_float(BPMUACALG, ~tcn, m_32ma.m_pos.m_gain, 0 );
   tr_write_float(BPMUACALO, ~tcn, m_32ma.m_pos.m_offset, 0 ); 
   tr_write_float(BPMUACALCM, ~tcn, m_32ma.m_cmrr.m_offset, 0 );

   tr_write_int(BPMUMD, ~tcn, 0x12, 0 );//reset bits
}
void HsioBoardCalData::ppmuMI::OnSetDefault(elem &root)  
{
     m_8ua.m_pos.SetDef (root.create("rg8ua" ).create("Pos"));
     m_8ua.m_neg.SetDef (root.create("rg8ua" ).create("Neg"));
     m_8ua.m_cmrr.SetDef(root.create("rg8ua" ).create("Cmrr"));
     m_8ma.m_pos.SetDef (root.create("rg8ma" ).create("Pos"));
     m_8ma.m_neg.SetDef (root.create("rg8ma" ).create("Neg"));
     m_8ma.m_cmrr.SetDef(root.create("rg8ma" ).create("Cmrr"));
    m_32ma.m_pos.SetDef (root.create("rg32ma").create("Pos"));
    m_32ma.m_neg.SetDef (root.create("rg32ma").create("Neg"));
    m_32ma.m_cmrr.SetDef(root.create("rg32ma").create("Cmrr"));
}
void HsioBoardCalData::ppmuMI::OnGetXML(const elem &root)
{
     m_8ua.m_pos.GetX (root["rg8ua.Pos"  ]);
     m_8ua.m_neg.GetX (root["rg8ua.Neg"  ]);
     m_8ua.m_cmrr.GetX(root["rg8ua.Cmrr" ]);
     m_8ma.m_pos.GetX (root["rg8ma.Pos"  ]);
     m_8ma.m_neg.GetX (root["rg8ma.Neg"  ]);
     m_8ma.m_cmrr.GetX(root["rg8ma.Cmrr" ]);
    m_32ma.m_pos.GetX (root["rg32ma.Pos" ]);
    m_32ma.m_neg.GetX (root["rg32ma.Neg" ]);
    m_32ma.m_cmrr.GetX(root["rg32ma.Cmrr"]);
}
void HsioBoardCalData::ppmuMI::OnSetXML(elem &root) const
{
     m_8ua.m_pos.SetX(root ["rg8ua.Pos"  ]);
     m_8ua.m_neg.SetX(root ["rg8ua.Neg"  ]);
     m_8ua.m_cmrr.SetX(root["rg8ua.Cmrr" ]);
     m_8ma.m_pos.SetX(root ["rg8ma.Pos"  ]);
     m_8ma.m_neg.SetX(root ["rg8ma.Neg"  ]);
     m_8ma.m_cmrr.SetX(root["rg8ma.Cmrr" ]);
    m_32ma.m_pos.SetX(root ["rg32ma.Pos" ]);
    m_32ma.m_neg.SetX(root ["rg32ma.Neg" ]);
    m_32ma.m_cmrr.SetX(root["rg32ma.Cmrr"]);
}
//
// ppmu constructors
// 
HsioBoardCalData::ppmuFV::ppmuFV(void) 
: ppmuBase ("FV")
{
}
HsioBoardCalData::ppmuMV::ppmuMV(void) 
: ppmuBase ("MV")
{
}
HsioBoardCalData::ppmuFI::ppmuFI(void) 
: ppmuBase ("FI")
{
}
HsioBoardCalData::ppmuMI::ppmuMI(void) 
: ppmuBase ("MI")
{
}
HsioBoardCalData::ppmuVclamp::ppmuVclamp(void) 
: ppmuBase ("Vclamp")
{
}
HsioBoardCalData::ppmuIclamp::ppmuIclamp(void) 
: ppmuBase ("Iclamp")
{
}
HsioBoardCalData::ppmuBase::ppmuBase(const char *name)
: Adjuster("Ppmu", fmt001, elem::Branch)
{
    grow_tree(name);
}
//
// ppmu member class methods
// 
// void HsioBoardCalData::ppmuBase::current::SetDef(elem &root)
// {
//     m_8ma.SetDef (root.create("rg8ma" ));
//     m_32ma.SetDef(root.create("rg32ma"));
// }
// void HsioBoardCalData::ppmuBase::current::GetX(const elem &root)
// {
//     m_8ma.GetX (root["rg8ma" ]);
//     m_32ma.GetX(root["rg32ma"]);
// }
// void HsioBoardCalData::ppmuBase::current::SetX(elem &root) const
// {
//     m_8ma.SetX (root["rg8ma" ]);
//     m_32ma.SetX(root["rg32ma"]);
// }
void HsioBoardCalData::ppmuBase::gainOff::SetDef(elem &root)
{
    root.create("Gain"  , elem::DValue).setDefault(m_gain  );
    root.create("Offset", elem::DValue).setDefault(m_offset);
}
void HsioBoardCalData::ppmuBase::gainOff::GetX(const elem &root)
{
    m_gain = root["Gain"].getD();
    m_offset = root["offset"].getD();
}
void HsioBoardCalData::ppmuBase::gainOff::SetX(elem &root) const
{
    root["Gain"  ].setD(m_gain  );
    root["Offset"].setD(m_offset);
}
// HsioBoardCalData::ppmuBase::current::current(void)
// {
// }
HsioBoardCalData::ppmuBase::gainOff::gainOff(void)
{
    m_gain = 1;
    m_offset = 0;
}
HsioBoardCalData::full_list::full_list(void)
{
    m_ch_end  = m_ch_list ;
    m_adj_end = m_adj_list;
    *m_ch_end++ = &m_xfer    ;
    *m_ch_end++ = *m_adj_end++ = &m_VihB    ;
    *m_ch_end++ = *m_adj_end++ = &m_VihA    ;
    *m_ch_end++ = *m_adj_end++ = &m_Vswing  ;
    *m_ch_end++ = *m_adj_end++ = &m_VcTerm  ;
    *m_ch_end++ = *m_adj_end++ = &m_Voda    ;
    *m_ch_end++ = *m_adj_end++ = &m_Vshiftp ;
    *m_ch_end++ = *m_adj_end++ = &m_Vshiftn ;
    *m_ch_end++ = *m_adj_end++ = &m_plDA    ;
    *m_ch_end++ = *m_adj_end++ = &m_lapis   ;
    *m_ch_end++ = *m_adj_end++ = &m_ppFV    ;
    *m_ch_end++ = *m_adj_end++ = &m_ppMV    ;
    *m_ch_end++ = *m_adj_end++ = &m_ppFI    ;
    *m_ch_end++ = *m_adj_end++ = &m_ppMI    ;
    *m_ch_end++ = *m_adj_end++ = &m_ppVcl   ;
    *m_ch_end++ = *m_adj_end++ = &m_ppIcl   ;
}
HsioBoardCalData::full_list::~full_list(void)
{
}
HsioBoardCalData::Adjuster **HsioBoardCalData::full_list::adj_list(Adjuster **&ending)
{
    ending = m_adj_end;
    return m_adj_list;
}
HsioBoardCalData::Characterizer **HsioBoardCalData::full_list::char_list (Characterizer **&ending)
{
    ending = m_ch_end;
    return   m_ch_list;
}
bool HsioBoardCalData::HsioDcvPoll (reg_names reg, int tcn, int mask, int expect, double timeout, const char *msg)
{
    double too_long = 1 + clock() + CLOCKS_PER_SEC * timeout; 
    int ct = 1000;
    while ((mask & tr_read_int(TPA_0, reg, ~tcn, 0)) != expect)
        if (! ct--)
        {
            if (clock() > too_long)
            {
                std::cout << "Timeout waiting for " << msg << std::endl;
                return false;
            }
            ct = 1000;
        }
    return true;
}

