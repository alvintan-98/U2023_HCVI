/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Armen Khachatryan
// Module: UTILS_Inventory_Check.cpp
// Created: Feb 16, 2011
// Description:
//             Definition of class related to UTILS Inventory Check
//
// History:
//            2012/12/11  Lew - SPR143389 Use Testerbus directly (bypass CAP).
//            2012/01/09  -armkhach- SPR 139763 Add FPGA revision levels
//            2011/11/05  -armkhach- Changed code to get inventory information from TesterBus
//            2011/02/16  -armkhach- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "DCVBase.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "Sba/SbaBoard.h"
#include "IDriver.h"
#include <string>

#include "CapArea.h"

#include <sstream>

#include <cassert>


using namespace LTXC;

DiagRegistry UTILS_utl_Registry[]
= {
   // Title                     First  Last+1
   // -----------------------   -----  ------
   { "UTILS Inventory Check",      0,      1 }, // empty range disables DLog()
   { "", 0, 0 } // Array terminator
};

using namespace LTXC;
using namespace std;

class UTILS_Inventory_Check : public DCVBase
{
public :

    virtual void InitParams() { };
    virtual void TaskSetup() { };
    virtual void TaskCleanup(bool /*is_reset*/) { };
    virtual void DCVTaskExecute();
    virtual void UpdateCharParams() { };

private:

	void PrintInstrBasicInfo(int slot, const Core::Instrument &Instrument);

    void PrintInstrFpgaInfo(const Core::Instrument &Instrument);

    void InventorySsbi();
   
    std::string PrettifyRevFormat(unsigned int RevNumber);

	std::string m_testerType;

    bool isTestableBoard(const std::string& strInstrName);

	void redetectTesterLoadboards();

};

UDSTASK_CLASS(UTILS_Inventory_Check)

void UTILS_Inventory_Check::redetectTesterLoadboards()
{
	int num_LoadBoardHandlers;
	string ResourceName="LoadBoardHandler";

	Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
	Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
	Resource->setS( "Name" , ResourceName);
	Resource->getI("NumItems",num_LoadBoardHandlers);

	if(num_LoadBoardHandlers)
	{
		Cosmos::CapArea::Pointer lbitr(Resource->getArea("SlotRsrcIter"));
		bool valid;
		for (lbitr->getB("IsValid",valid); valid; lbitr->getB("IncNext",valid)) 
		{
			bool dummyB, hasLbrd;
			lbitr->getB("CAP.AdapterBoard.ReDetect", dummyB);
			lbitr->getB("CAP.AdapterBoard.IsPresent", hasLbrd);
		}
	}
}

bool UTILS_Inventory_Check::isTestableBoard(const std::string& strInstrName)
{
	if(m_testerType== "PHX") 
	{
		if( !strInstrName.compare("LTXC_ImaBackplane"))
			return false;
		if( !strInstrName.compare("LTXC_PHX_LoadBoardHandler"))
			return false;
		return true;
	}

	if(m_testerType== "DMD") 
	{
		return true;
	}


	// Assume it's one of the Xseries types
	{
		if ( !strInstrName.compare("LTXC_CX_SBC"))
			return false;
#if 0
		if ( !strInstrName.compare("LTXC_DVM_CHCD"))
			return false;
#endif /* 0 */

#if 0
		// now check that if the instrument name contains _TESTHEAD or _BACKPLANE

		if (strInstrName.find("_TESTHEAD") != std::string::npos)
			return false;
		if (strInstrName.find("_BACKPLANE") != std::string::npos)
			return false;
#endif /* 0 */
		return true;
	}
}

void UTILS_Inventory_Check::DCVTaskExecute()
{
    m_dlog->useRegistry(UTILS_utl_Registry);
    m_dlog->DLogTestTitle("UTILS Inventory Check");

    try
    {
		m_testerType = Core::TesterBusIf().getSystemConfiguratorName();

		m_dlog->DLogTestMessage( 1, "\nSystem Type: %s", Core::TesterBusIf().getSystemTypeName().c_str());

		redetectTesterLoadboards();

		Core::Resource allSystemResources("AllSystemResources");

		for (Core::SlotRsrcIter slotIter(allSystemResources); !slotIter.atEnd(); ++slotIter)
		{
			int slot = slotIter.getSlotId();
			const Core::Instrument &instr(slotIter.getInstrument());
            std::string InstrFullName(instr.getId().getFullName());

            if(!isTestableBoard(InstrFullName)) 
                continue;

            PrintInstrBasicInfo(slot, instr);

            PrintInstrFpgaInfo(instr);
            if (InstrFullName == "LTXC_STEPBUSII_ADAP_NEW" && slot == SBASLOT)
                InventorySsbi();                
        }
    }
    catch (Cosmos::RuntimeError& err)
    {
        m_dlog->DLogTestMessage( 1, "TesterBus Error: %s", err.getErrorData().getDetail().c_str());
        TaskPass = false;
    }
    catch (...) 
    {
        m_dlog->DLogTestMessage( 1, "TesterBus Error: Can not get data from TesterBus!\n");
        TaskPass = false;
    }
    m_dlog->DLogPassMessage( -1, -1, 0, "Inventory complete", "");

} 

//Prints instrument  serial , part numbers,..
void UTILS_Inventory_Check::PrintInstrBasicInfo(int slot, const Core::Instrument &Instrument)
{
    std::string const &InstrName(Instrument.getName());

    const Core::InstrumentId &InstrId(Instrument.getId());
    std::string partNum(InstrId.partNum());
    std::string Variation(InstrId.variationId());
    std::string Revision(InstrId.revisionId());
    std::string SerialNum(InstrId.serialNum());

    m_dlog->DLogTestMessage( 1,
		"\nSlot %-3d Part Number: %-8s Ver: %-2s Rev: %-2s SN# %-8s %s", 
		slot,
		partNum.empty() ? "?" : partNum.c_str(),
		Variation.empty() ? "?" : Variation.c_str(),
		Revision.empty() ? "?" : Revision.c_str(),
		SerialNum.empty() ? "?" : SerialNum.c_str(),
		InstrName.empty() ? "?" : InstrName.c_str());
}

void UTILS_Inventory_Check::PrintInstrFpgaInfo(const Core::Instrument &instr)
{
	const Core::Instrument::InstrModList &listModules(instr.getModules());
    
    for (int modNum = 0; modNum < listModules.size(); ++modNum)
    {
		Core::FpgaList modFpgaList(listModules[modNum]->getFpgaList());
		Core::FpgaList::const_iterator fpgaIter;
		for(fpgaIter = modFpgaList.begin(); fpgaIter != modFpgaList.end(); fpgaIter++)
		{
			Core::Fpga *fpga(*fpgaIter);
            std::string FpgaName(fpga->getName());
            int DesignRev(fpga->getDesignRev());

            m_dlog->DLogTestMessage( 1, "         Fpga name: %s, design revision: %s\n", FpgaName.c_str(), (PrettifyRevFormat(DesignRev)).c_str());
        }
    }
}

void UTILS_Inventory_Check::InventorySsbi()
{
//---------------------------------------------------------------------------
// Check EEProm information, calibration state, and bus interface FPGA REV.
//---------------------------------------------------------------------------
    char ssbiMessage[256];
    char message[256];

    StiSsbaBoard* board = (StiSsbaBoard*) StiIDriver::GetBaseBoard(SBASLOT);
    if (board)
    {
        const StiFlashHeader& eeprom = board->GetSsbiEEProm();

       snprintf(ssbiMessage, sizeof(ssbiMessage), "%-8s Ssbi PartNumber: %s Version: %s Revision: %s Serial#: %s",
          "", eeprom.GetPartNumber(), 
          eeprom.GetBoardVersion(), eeprom.GetBoardRevision(), eeprom.GetSerialNumber());

       m_dlog->DLogTestMessage(1, ssbiMessage);

       int fpgaRev = board->GetSsbiFPGARev();
       snprintf(message, sizeof(message), "%-8s Bus Interface FPGA %d",
          "", fpgaRev);
       m_dlog->DLogTestMessage(1, message);
       if (board->IsEXBaseBoardPresent())
       {
           const StiFlashHeader& eeprom = board->GetEXBaseBoardEEProm();
           
           snprintf(ssbiMessage, sizeof(ssbiMessage), "%-8s EX Base Board PartNumber: %s Version: %s Revision: %s Serial#: %s",
              "", eeprom.GetPartNumber(), 
              eeprom.GetBoardVersion(), eeprom.GetBoardRevision(), eeprom.GetSerialNumber());

           m_dlog->DLogTestMessage(1, ssbiMessage);
       }  // if (board->IsEXBaseBoardPresent())

    }  // if (board)
}

//FW rev to be displayed Major.Minor.Rev (byte.byte.byte)
std::string UTILS_Inventory_Check::PrettifyRevFormat(unsigned int RevNumber)
{
    unsigned int major_mask = 0x00ff0000;
    unsigned int minor_mask = 0x0000ff00;
    unsigned int rev_mask = 0x000000ff;

    stringstream str ;

    str <<  ((major_mask & RevNumber) >> 16 /* shift 2 byte*/);

    str << "." << ((minor_mask & RevNumber) >> 8 /* shift 1 byte*/ );

    str << "." << (rev_mask & RevNumber);

    return  str.str();
}

