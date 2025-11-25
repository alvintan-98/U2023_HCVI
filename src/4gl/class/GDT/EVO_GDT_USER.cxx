////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val  Greene (val)
// Module:      EVO_GDT_USER.cxx
// Created:     Thursday August 17, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/17/06       Initial implementation, val_PMOS_109143
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#if defined(PHASE_EXEC_LIB)

#ifndef GHOST_EXEC_HXX
#endif
#ifndef EV_BUFF_HXX
#endif
#ifndef PIN_GROUP_ID_HXX
#endif
#ifndef PINGROUPEXPR_HXX
#endif
#ifndef DEVICE_HXX
#endif
#ifndef EVO_GDT_HXX
#include "stdio.h"
#include "memory.h"
#include "string.h"
#include "ctype.h"
#include "symtab.hxx"
#include "GDT_Instrument.hxx"
#endif
#include <tester_struct.h>  //for ev_ts
#include <map>
#include <set>
#include <sys/types.h>
#include <linux/unistd.h>
#include <unistd.h>

// Centos 6 does not define _syscall<N>, so we have to define it manually if CENTOS6 is defined

#define _syscall0(type,name) \
type name(void) \
{\
return syscall(__NR_##name);\
}


_syscall0(pid_t,gettid);

extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;
#include "dev/UTLDriver.h"


using namespace UTL;
using namespace LTXC;
//*****************************************************************************
//*****************************************************************************
//========================================================================
// EVD_GdtManager : The runtime GDT manager only exists in the EVRT/UTRT process.
//========================================================================
namespace {
	int initCount(0);
	int initFlags(0);
	int shutdownCount(0);
	int shutdownFlags(0);

	const std::string unKnownGdtName("UNKNOWNGDT");
	Cosmos::Mutex gdtMutex;

	typedef std::map<const std::string, int> GdtNameMap;
	typedef std::map<int, const std::string*> GdtIdMap;
	typedef std::map<int, EVD_GDTInstrument*> GdtTable;
	typedef std::map<int, std::set<int> > GdtRsrcMap;

	GdtNameMap _gdtNameMap;
	GdtIdMap   _gdtIdMap;
	GdtTable   _gdtTable;		// GDT Instrument table.
	GdtRsrcMap _gdtRsrcMap;
	std::set<int> _systemGdts;  // Index to GDTs that are System (non-pin) based GDTs.
	int _gdtAssigner(256);
	bool _haveEvisionGdts(false);	// set if envision (old style GDTs exist).

	// **************************************************
	// **All external calls are locked so cannot call one-another.
	// **************************************************
	// these Private calls are Non locking calls for nested usage by others.
	const std::string &_getName(int idx) {
		GdtIdMap::const_iterator itr(_gdtIdMap.find(idx));
		if (itr != _gdtIdMap.end())
			return *itr->second;
		return unKnownGdtName;
	}
	int _getIndex(const std::string &name) {
		GdtNameMap::const_iterator itr(_gdtNameMap.find(name));
		if (itr != _gdtNameMap.end())
			return itr->second;
		return EVD_GDT_LAST_INSTRUMENT;
	}
	EVD_GDTInstrument *_findGdt(int idx) {
		GdtTable::const_iterator itr(_gdtTable.find(idx));
		if (itr != _gdtTable.end())
			return itr->second;
		return NULL;
	}
	void _stuffUtlGdt(UTL_GDT_INSTRUMENT *gdt, const std::set<int> &rsrcSet, bool isGlobal)
	{
        std::string name;
		UTL_DRIVER_MANAGER *dMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        UTL_RESOURCE_MANAGER *rMgr(UTL_RESOURCE_MANAGER::instance());
        UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *htyp(dMgr->GetHardwareType( gdt->GetHardwareType(), gdt ));
        // for system types, name needs to match the resource manager's hardware type name, because that's
        // what the tool will ask for. For non-system types, name just needs to be unique for a given
        // hardware type / driver.
        if (isGlobal)
            name = rMgr->GetHardwareTypeName (gdt->GetHardwareType() );
        else
            name = gdt->GetName() + "_" + htyp->hardware_type;

		int gidx(_getIndex(name));

		if (gidx == EVD_GDT_LAST_INSTRUMENT) {
			gidx = _gdtAssigner++; // New name, assign an Id to it.
			_gdtIdMap[gidx] =
				&_gdtNameMap.insert(GdtNameMap::value_type(name, gidx)).first->first;
		}
		else {
			GdtTable::const_iterator titr(_gdtTable.find(gidx));
			if ((titr != _gdtTable.end()) &&
				(titr->second != gdt)) { // replacing existing GDT.
				//delete _gdtTable[gidx];
				_gdtRsrcMap[gidx].clear();
			}
		}
		_gdtTable[gidx] = gdt;
		_gdtRsrcMap[gidx].insert(rsrcSet.begin(), rsrcSet.end());
		if (isGlobal) _systemGdts.insert(gidx);
	}

	class RuntimeManager : public EVD_GdtManager {
		void initEnvisionHardCodeData() {
			/** 
             ***************************************************************
			 **DEPRECIATED: In Unison the GDT instrument is a registered item handled by NAME.
			 ** The EVD_GDT_TYPE is carried forward for legacy Envison support only.
			 **************************************************************
			 This array must be changed if new elements are added
			 to EVD_GDT_TYPE in /vobs/src/include/GDT_Instrument.hxx
			*/
			_gdtNameMap["FirstInstrument"] =     EVD_GDT_FIRST_INSTRUMENT;  ///<   0
			_gdtNameMap["GDT_TM_SYS_GPIB"] =     GDT_TM_SYS_GPIB;           ///<  =1,    /*- sys_gpib     -*/
			_gdtNameMap["GDT_TM_USER_GPIB"] =    GDT_TM_USER_GPIB;          ///<  =2,    /*- gpib         -*/
			_gdtNameMap["GDT_TM_PACEMAKER"] =    GDT_TM_PACEMAKER;          ///<  =3,    /*- pm           -*/
			_gdtNameMap["GDT_TM_SYNC_PANEL"] =   GDT_TM_SYNC_PANEL;         ///<  =5,    /*- sync         -*/
			_gdtNameMap["GDT_CAGE"] =            GDT_SBA;                   ///<   6     /* SBA placeholder */
			_gdtNameMap["GDT_SSBA"] =            GDT_SSBA;                  ///<   7     /* SSBA placeholder */
			_gdtNameMap["GDT_CBITS"] =           GDT_TM_CBITS;              ///<  =8,    /*- cbits        -*/
			_gdtNameMap["GDT_TM_TH_MATRIX"] =    GDT_TM_TH_MATRIX;          ///<  =10,   /*- th_matrix    -*/ /* multiple TM */
			_gdtNameMap["GDT_TM_TH_MATRIX_01"] = GDT_TM_TH_MATRIX_01;       ///<  =11,   /*- th_matrix_01 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_02"] = GDT_TM_TH_MATRIX_02;       ///<  =12,   /*- th_matrix_02 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_03"] = GDT_TM_TH_MATRIX_03;       ///<  =13,   /*- th_matrix_03 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_04"] = GDT_TM_TH_MATRIX_04;       ///<  =14,   /*- th_matrix_04 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_05"] = GDT_TM_TH_MATRIX_05;       ///<  =15,   /*- th_matrix_05 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_06"] = GDT_TM_TH_MATRIX_06;       ///<  =16,   /*- th_matrix_06 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_07"] = GDT_TM_TH_MATRIX_07;       ///<  =17,   /*- th_matrix_07 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_08"] = GDT_TM_TH_MATRIX_08;       ///<  =18,   /*- th_matrix_08 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_09"] = GDT_TM_TH_MATRIX_09;       ///<  =19,   /*- th_matrix_09 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_10"] = GDT_TM_TH_MATRIX_10;       ///<  =20,   /*- th_matrix_10 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_11"] = GDT_TM_TH_MATRIX_11;       ///<  =21,   /*- th_matrix_11 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_12"] = GDT_TM_TH_MATRIX_12;       ///<  =22,   /*- th_matrix_12 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_13"] = GDT_TM_TH_MATRIX_13;       ///<  =23,   /*- th_matrix_13 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_14"] = GDT_TM_TH_MATRIX_14;       ///<  =24,   /*- th_matrix_14 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_15"] = GDT_TM_TH_MATRIX_15;       ///<  =25,   /*- th_matrix_15 -*/
			_gdtNameMap["GDT_TM_TH_MATRIX_16"] = GDT_TM_TH_MATRIX_16;       ///<  =26,   /*- th_matrix_16 -*/
			_gdtNameMap["GDT_TM_LASER"] = 		 GDT_TM_LASER;              ///<        =27,   /*- laser        -*/
			_gdtNameMap["GDT_TM_TMUX"] = 		 GDT_TM_TMUX;               ///<          =28,   /*- tmux         -*/
			_gdtNameMap["GDT_TM_AWS"] = 		 GDT_TM_AWS;                ///<           =29,   /*- aws          -*/
			_gdtNameMap["GDT_TM_SMS_DIST"] = 	 GDT_TM_SMS_DIST;        	///<      =30,   /*- sms_dist     -*/
			_gdtNameMap["GDT_TM_MCLK"] = 		 GDT_TM_MCLK;             	///<       =31,   /*- mclk         -*/
			_gdtNameMap["GDT_TM_AWS_2K"] = 	     GDT_TM_AWS_2K;           	///<       =32,   /*- aws2000      -*/
			_gdtNameMap["GDT_OVI"] = 			 GDT_TM_EXTM_01;          	///<       =33,   /*- extm_01      -*/
			_gdtNameMap["GDT_AWG"] = 			 GDT_TM_EXTM_02;          	///<       =34,   /*- extm_02      -*/
			_gdtNameMap["GDT_RF"] = 			 GDT_TM_EXTM_03;         	///<       =35,   /*- extm_03      -*/
			_gdtNameMap["GDT_DDP"] = 			 GDT_TM_EXTM_04;         	///<       =36,   /*- extm_04      -*/
			_gdtNameMap["GDT_TESTER"] = 	     GDT_TESTER;                ///<       =37,   /*- extm_05 cx tester -*/
			_gdtNameMap["GDT_PVVI"] = 			 GDT_TM_EXTM_06;         	///<       =38,   /*- extm_06      -*/
			_gdtNameMap["GDT_DIGHS"] = 		     GDT_TM_EXTM_07;         	///<       =39,   /*- extm_07      -*/
			_gdtNameMap["GDT_AWGHS"] = 		     GDT_TM_EXTM_08;         	///<       =40,   /*- awghs        -*/
			_gdtNameMap["GDT_HVVI"] = 			 GDT_TM_EXTM_09;         	///<       =41,   /*- hvvi         -*/
			_gdtNameMap["GDT_FCS"] = 			 GDT_TM_EXTM_10;         	///<       =42,   /*- fcs          -*/
			_gdtNameMap["GDT_VX_GDT"] = 		 GDT_TM_EXTM_11;         	///<       =43,   /*- vx_gto       -*/
			_gdtNameMap["GDT_DCTM"] = 			 GDT_TM_EXTM_12;         	///<       =44,   /*- dctm         -*/
			_gdtNameMap["GDT_DIGITAL"] = 		 GDT_DIGITAL;            	///<       =45,   /*- digital      -*/
			_gdtNameMap["GDT_DIGHR"] = 		     GDT_TM_EXTM_14;         	///<       =46,   /*- dighr        -*/
			_gdtNameMap["GDT_AWGHR"] = 		     GDT_TM_EXTM_15;         	///<       =47,   /*- awghr        -*/
			_gdtNameMap["GDT_HSS"] = 			 GDT_TM_EXTM_16;         	///<       =48,   /*- hss          -*/
			_gdtNameMap["GDT_TM_EXTM_17"] = 	 GDT_TM_EXTM_17;         	///<       =49,   /*- extm_op1     -*/
			_gdtNameMap["GDT_DPRO"] = 			 GDT_TM_EXTM_18;         	///<       =50,   /*- dpro         -*/
			_gdtNameMap["GDT_FX1"] = 			 GDT_TM_EXTM_19;         	///<       =51,   /*- fx1          -*/
			_gdtNameMap["GDT_SIA"] = 			 GDT_TM_EXTM_20;         	///<       =52,   /*- sia          -*/
			_gdtNameMap["GDT_QTMU"] = 			 GDT_TM_EXTM_21;         	///<       =53,   /*- qtmu         -*/
			_gdtNameMap["GDT_PP"] = 			 GDT_TM_EXTM_22;         	///<       =54,   /*- pp           -*/
			_gdtNameMap["GDT_PS"] = 			 GDT_TM_EXTM_23;         	///<       =55,   /*- ps           -*/
			_gdtNameMap["GDT_GTO_M"] = 		     GDT_TM_EXTM_24;         	///<       =56,   /*- gto_m        -*/
			_gdtNameMap["GDT_HCOVI"] = 		     GDT_TM_EXTM_25;         	///<       =57,   /*- hcovi        -*/
			_gdtNameMap["GDT_DIGHSB"] = 		 GDT_TM_EXTM_26;         	///<       =58,   /*- dighsb       -*/
			_gdtNameMap["GDT_AWGHSB"] = 		 GDT_TM_EXTM_27;         	///<       =59,   /*- awghsb       -*/
			_gdtNameMap["GDT_SRC"] = 			 GDT_TM_EXTM_28;         	///<       =60,   /*- src          -*/
			_gdtNameMap["GDT_MSR"] = 			 GDT_TM_EXTM_29;         	///<       =61,   /*- msr          -*/
			_gdtNameMap["GDT_FX1_TMU"] = 		 GDT_TM_EXTM_30;            ///<       =62,   /*- fx1_tmu       -*/
			_gdtNameMap["GDT_QFVI"] = 			 GDT_TM_EXTM_31;            ///<       =63,   /*- qfvi		    -*/
			_gdtNameMap["GDT_CBITS_MS"] = 	     GDT_TM_CBITS_MS;           ///<       =64,   /*- cbit multisite - for cbit compatiblity driver   -*/
			_gdtNameMap["GDT_TM_EXTM_33"] = 	 GDT_TM_EXTM_33;         	///<       =65,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_34"] = 	 GDT_TM_EXTM_34;         	///<       =66,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_35"] = 	 GDT_TM_EXTM_35;         	///<       =67,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_36"] = 	 GDT_TM_EXTM_36;         	///<       =68,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_37"] = 	 GDT_TM_EXTM_37;         	///<       =69,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_38"] = 	 GDT_TM_EXTM_38;         	///<       =70,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_39"] = 	 GDT_TM_EXTM_39;         	///<       =71,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_40"] = 	 GDT_TM_EXTM_40;         	///<       =72,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_41"] = 	 GDT_TM_EXTM_41;         	///<       =73,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_42"] = 	 GDT_TM_EXTM_42;         	///<       =74,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_43"] = 	 GDT_TM_EXTM_43;         	///<       =75,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_44"] = 	 GDT_TM_EXTM_44;         	///<       =76,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_45"] = 	 GDT_TM_EXTM_45;         	///<       =77,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_46"] = 	 GDT_TM_EXTM_46;         	///<       =78,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_47"] = 	 GDT_TM_EXTM_47;         	///<       =79,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_48"] = 	 GDT_TM_EXTM_48;         	///<       =80,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_49"] = 	 GDT_TM_EXTM_49;         	///<       =81,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_50"] = 	 GDT_TM_EXTM_50;         	///<       =82,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_51"] = 	 GDT_TM_EXTM_51;         	///<       =83,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_52"] = 	 GDT_TM_EXTM_52;         	///<       =84,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_53"] = 	 GDT_TM_EXTM_53;         	///<       =85,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_54"] = 	 GDT_TM_EXTM_54;         	///<       =86,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_55"] = 	 GDT_TM_EXTM_55;         	///<       =87,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_56"] = 	 GDT_TM_EXTM_56;         	///<       =88,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_57"] = 	 GDT_TM_EXTM_57;         	///<       =89,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_58"] = 	 GDT_TM_EXTM_58;         	///<       =90,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_59"] = 	 GDT_TM_EXTM_59;         	///<       =91,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_60"] = 	 GDT_TM_EXTM_60;         	///<       =92,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_61"] = 	 GDT_TM_EXTM_61;         	///<       =93,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_62"] = 	 GDT_TM_EXTM_62;         	///<       =94,   /*- available    -*/
			_gdtNameMap["GDT_TM_EXTM_63"] = 	 GDT_TM_EXTM_63;         	///<       =95,   /*- available    -*/
			                                                                                      /*- 96? available    -*/
			_gdtNameMap["VI16"] = 			 GDT_VI16_TYPE;                 ///<       =97,
			_gdtNameMap["GDT_DIGITAL_HS"] = 	 GDT_DIGITAL_HS;         	///<       =98,
			_gdtNameMap["GDT_DIGITAL_HV"] = 	 GDT_DIGITAL_HV;         	///<       =99 , 
			_gdtNameMap["GDT_DIGITAL_FX2"] = 	 GDT_DIGITAL_FX2;        	///<      =100,
			_gdtNameMap["LastInstrument"] = 	 EVD_GDT_LAST_INSTRUMENT;	///< last EVD_GDT_INSTRUMENT
			_gdtNameMap["NoGDT"] = 			     EVD_GDT_NONE;             	///<    resource has no GDT
			_gdtNameMap["Example"] = 			 EVD_GDT_EXAMPLE;          	///< EVD_GDT_EXAMPLE
			_gdtNameMap["Example1"] = 			 EVD_GDT_EXAMPLE1;       	///< add new instruments here

			// NameMap stuffed, create reverse index map.
			for(GdtNameMap::iterator itr(_gdtNameMap.begin()); itr != _gdtNameMap.end(); ++itr)
				if (itr->second >= 0)
					_gdtIdMap[itr->second] = &itr->first;

			// Now, add in alias name lookups with alternate 
			//  capitalizations to match legacy support model.
			_gdtNameMap["Cage"]       = GDT_SBA;
			_gdtNameMap["GDT_Cage"]   = GDT_SBA;
			_gdtNameMap["SBA"]        = GDT_SBA;
			_gdtNameMap["GDT_SBA"]    = GDT_SBA;
			_gdtNameMap["Tester"]     = GDT_TESTER;
			_gdtNameMap["GDT_Tester"] = GDT_TESTER;
		}

		// Resource to GDT mapping defintion, for envision hard-coded resource/Gdt mapping.
		int lookupEnvisionGdt(int ab_resource) const {
			TR_DEBUG1( GDT, BIT_18, 0, "envisionGdtFromResource (%d)", ab_resource );
			// if (ab_resource < 32 ) return EVD_GDT_EXAMPLE;
			//   return EVD_GDT_EXAMPLE1;

			if (EV_IS_VALID_OVI(ab_resource))    return GDT_TM_EXTM_01;
			if (EV_IS_VALID_HCOVI(ab_resource))  return GDT_TM_EXTM_25;
			if (EVx_DPInstance(ab_resource) != EV_NULL_RESOURCE) {
				switch (ev_ts->TesterHWConfig.tester_config.FX_BoardChan_Map[ab_resource]) {
				case EVb_PECFX2:  return GDT_DIGITAL_FX2;
				case EVb_PECHS:   return GDT_DIGITAL_HS;
				case EVb_PECFXHV: return GDT_DIGITAL_HV;
				default:          return GDT_DIGITAL;
				}
			}
			if (EV_IS_VALID_VI16(ab_resource) ||
				EV_IS_VALID_VI16B(ab_resource))  return GDT_VI16_TYPE;
			if (EV_IS_VALID_AWG(ab_resource))    return GDT_TM_EXTM_02;  // shared with digstd
			if (EV_IS_VALID_AWGHS(ab_resource))  return GDT_TM_EXTM_08;
			if (EV_IS_VALID_AWGHR(ab_resource))  return GDT_TM_EXTM_15;
			if (EV_IS_VALID_DIGHR(ab_resource))  return GDT_TM_EXTM_14;
			if (EV_IS_VALID_DIGHS(ab_resource))  return GDT_TM_EXTM_07;     // droth spr119757 
			if (EV_IS_VALID_RF16(ab_resource))   return GDT_TM_EXTM_03;
			if (EV_IS_VALID_HVVI(ab_resource))   return GDT_TM_EXTM_09;
			if (EV_IS_VALID_PPVI(ab_resource))   return GDT_TM_EXTM_06;
			if (EV_IS_VALID_DCTM(ab_resource))   return GDT_TM_EXTM_12;
			if (EV_IS_VALID_FXTMU(ab_resource))  return GDT_TM_EXTM_30;
			if (EV_IS_VALID_QFVI(ab_resource))   return GDT_TM_EXTM_31;
			if (EV_IS_VALID_QTMU(ab_resource))   return GDT_TM_EXTM_21;        
			if (EV_IS_VALID_DIGHSB(ab_resource)) return GDT_TM_EXTM_26;
			if (EV_IS_VALID_AWGHSB(ab_resource)) return GDT_TM_EXTM_27;
			if (EV_IS_VALID_CBIT(ab_resource))   return GDT_TM_CBITS_MS;
			if (EV_IS_VALID_HSIO(ab_resource))
			{
			    int iHsioType = ab_resource - HSIOTX1P;
			    if(iHsioType & 2) //HSIORX P/N
				return GDT_TM_EXTM_34; //HSIORX GDT 
			    else //HSIOTX P/N
				return GDT_TM_EXTM_33; //HSIOTX GDT
			}	
			return EVD_GDT_NONE; // we failed to match the resource type
		} 

		int _rNumDesc;
		int _rNumTypes;
		int _dNumDrvrs;
		int _dNumTypes;

	public:
		RuntimeManager(): 
			_rNumDesc(0), _rNumTypes(0), _dNumDrvrs(0), _dNumTypes(0)
		{ 
			initCount++;
			if (initCount > 1)
				std::cerr<<"**** Error:: EVD_GdtManager multiple Init detected: "
						 <<initCount<<", flgs: "<<initFlags<<std::endl;

			initEnvisionHardCodeData();
			//Cosmos::ThreadTagger(__FILE__)<<0<<":GdtManager::Instantiated():"<<std::endl;
		}

		~RuntimeManager() { 
			shutdownCount++;
			if (shutdownCount > 1)
				std::cerr<<"**** Error:: EVD_GdtManager multiple Shutdown detected: "
						 <<shutdownCount<<", flgs: "<<shutdownFlags<<std::endl;
		}

		bool samePanel(UTL_GDT_PANEL *p1, UTL_GDT_PANEL *p2) {
			if (!p1 || !p1->get_tab() ||
				!p2 || !p2->get_tab() ||
				strcmp(p1->get_tab(), p2->get_tab()) != 0) return false;
			return true;
		}

		void doConfigProbe() {
			Cosmos::Mutex::Lock lock(gdtMutex);
			UTL_RESOURCE_MANAGER *rMgr(UTL_RESOURCE_MANAGER::instance());
			UTL_DRIVER_MANAGER *dMgr(UTL_DRIVER_MANAGER::GetDriverManager());
			if (!rMgr || !dMgr) return;
			bool changed = ((_rNumDesc  != rMgr->GetDescriptorNum())   ||
							(_rNumTypes != rMgr->GetHardwareTypeNum()) ||
							(_dNumDrvrs != dMgr->GetDriversNum()) ||
							(_dNumTypes != dMgr->GetHardwareTypeNum()));
			if (!changed) return;

			_rNumDesc  = rMgr->GetDescriptorNum();
			_rNumTypes = rMgr->GetHardwareTypeNum();
			_dNumDrvrs = dMgr->GetDriversNum();
			_dNumTypes = dMgr->GetHardwareTypeNum();

			//------------------------------------------------------------
			// Overall goal is to map all gdt's to the defined resources.
			//  and find which GDT's are pinless (system global).
			// All the other mappings are simply used to assist in this build up.
			std::map<UTL_GDT_INSTRUMENT*, std::set<int> > gdtToRsrcs;
			std::map<UTL_GDT_INSTRUMENT*, std::set<int> > gdtToHwTypeSum;
			std::set<UTL_GDT_INSTRUMENT*> pinlessGdts;

			// Before anything else, first have driverManager formulate hwType
			//  gdt mappings.  This will force population of generic to physical
			//  mapping for drivers which do not define there own gdt panels.
			// NOTE: _dNumTypes is not numHwTypes, it is larger, but safe to use.
			std::map<int, std::set<UTL_GDT_INSTRUMENT*> > hwTypeToGdt;
			for(int i(0); i <= _dNumTypes; ++i) {
				std::vector<UTL_GDT_INSTRUMENT*> tbl;
				dMgr->GetGDTInstrument(i, tbl);
				for(int j(0); (j < tbl.size()); ++j) {
					hwTypeToGdt[i].insert(tbl[j]);
					gdtToHwTypeSum[tbl[j]].insert(i);
				}
			}

			// Find generic to driver mappings, along with available resources.
			//  Resources from physical drivers are accumulated by the generic
			//  driver to span the physical drivers.
			//  Also find the generic / physical driver to gdt assignments,
			//   along with the driver to hwType assignments.
			std::vector<UTL_DRIVER*> genericOrder; // Generic order user for printing.
			std::map<UTL_DRIVER*, int> drvrToIdx; // Drvr to idx used for printing.
			std::map<UTL_GDT_INSTRUMENT*, std::set<UTL_DRIVER*> > gdtToDriver;
			std::map<UTL_DRIVER*, std::set<UTL_DRIVER*> > genericToDriver;
			std::map<UTL_DRIVER*, std::set<int> > dvrToHwType;
			std::map<UTL_DRIVER*, std::set<int> > dvrToRsrcs;
			std::map<int, std::set<int> > hwTypeToRsrcs;
			for(int i(0); i < _dNumDrvrs; ++i) {
				UTL_DRIVER *dvr(dMgr->GetDriver(i));
				if (!dvr) continue;
				// Force entry creation for generic driver name.
				UTL_DRIVER *gen(dMgr->GetDriver(dvr->GetGenericName()));
				if (genericToDriver.find(gen) == genericToDriver.end())
					genericOrder.push_back(gen);
				if (dvr != gen)
					genericToDriver[gen].insert(dvr);
				else 
					genericToDriver[gen].size(); // force empty item creation for generic driver.
				drvrToIdx[dvr]=i;
				for(int j(0); j < dvr->GetResourceDescriptorsNum(); ++j) {
					const UTL_RESOURCE_DESCRIPTOR *dsc(dvr->GetResourceDescriptor(j));
					if (dsc) {
						std::set<int> &genRsrcs(dvrToRsrcs[gen]);
						std::set<int> &dvrRsrcs(dvrToRsrcs[dvr]);
						int rmax(dsc->GetFirstResource()+dsc->GetResourceNum()+1);
						for(int j(dsc->GetFirstResource()); j<rmax; ++j) {
							int htyp(dsc->GetHardwareType(j));
							if(htyp != UTL_INVALID_HARDWARE_TYPE) {
								dvrToHwType[dvr].insert(htyp);
								hwTypeToRsrcs[htyp].insert(j);
								genRsrcs.insert(j);
								if (&genRsrcs != &dvrRsrcs) {
									dvrRsrcs.insert(j);
									dvrToHwType[gen].insert(htyp);
								}
							}
						}
					}
				}
			}
			// Fill in hwType to resources and gdt to HwTypes maintained by the 
			//  driver manager itself.  Also find HwType to GDT Panel mapping.
			std::map<int, std::set<int> > hwTypeToTidx; // Used for printing only.
								// Panel order is critial.  First is the generic where applicable.
			std::map<UTL_GDT_INSTRUMENT*, std::vector<UTL_GDT_PANEL*> > gdtPanels;
			for(int i(0); i < _dNumTypes; ++i) {
				UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *htyp(dMgr->GetHardwareType(i));
				if (!htyp) continue;
				hwTypeToTidx[htyp->hardware_type_id].insert(i);
// PAR 9/20/2010 - cannot see the reason for adding resources to the hwTypeToRrscs array based on the driver lookup.
//       We have already added them based on the hardware type at this point, and doing it based on the driver
//       incorrectly adds resources of other hw types that use the same driver (e.g. Digital_DD1096_16 and Digital_DD1096_32
//       both use the digital driver. Not deleting this just yet in case there's some side effect I'm not seeing.
// 				if (htyp->driver) {
// 					std::set<int> &rsrcs(dvrToRsrcs[htyp->driver]);
// 					hwTypeToRsrcs[htyp->hardware_type_id].insert(rsrcs.begin(), rsrcs.end());
// 				}
				if (htyp->PtrGDTInstrument) {
					gdtToHwTypeSum[htyp->PtrGDTInstrument].insert(htyp->hardware_type_id);
					gdtToDriver[ htyp->PtrGDTInstrument ].insert( htyp->driver );

					// Only allow a panel to be listed one time.
					std::vector<UTL_GDT_PANEL*> &knownPanels(gdtPanels[htyp->PtrGDTInstrument]);
					std::vector<UTL_GDT_PANEL*> &htPanels(htyp->GDTPanels);
					for(unsigned int i(0); i < htPanels.size(); ++i)
						if (htPanels[i]) {
							bool isNew(true);
							for (unsigned int j(0); j < knownPanels.size() && isNew; ++j) 
								isNew = !samePanel(htPanels[i], knownPanels[j]);

							if (isNew) // First type encountered, defines the generic panel (index[0]) for now.
								knownPanels.push_back(htPanels[i]);
						}
				}
			}
			// Find which HwTypes are global.
			std::set<int> pinlessHwTypes;
			for(std::map<int, std::set<int> >::iterator sitr(hwTypeToRsrcs.begin()); sitr != hwTypeToRsrcs.end(); ++sitr)
				if (rMgr->IsPinless(sitr->first))
					pinlessHwTypes.insert(sitr->first);

			// Iterate over panels in this GDT to see what hardware types are supported
			//  This information is needed to validate the global / pin based setting.
			for(std::map<UTL_GDT_INSTRUMENT*, std::vector<UTL_GDT_PANEL*> >::iterator itr(gdtPanels.begin());
			    itr != gdtPanels.end(); ++itr) {
				std::vector<UTL_GDT_PANEL*> &knownPanels(itr->second);
				for(unsigned int i(0); i < knownPanels.size(); ++i) {
				    gdtToHwTypeSum[itr->first].insert (knownPanels[i]->get_hwtype());
				}
			}

			// We know the complete GDT to HwType mapping, 
			//  Now lets see which GDTs are global.
			for(std::map<UTL_GDT_INSTRUMENT*, std::set<int> >::iterator itr(gdtToHwTypeSum.begin());
				itr != gdtToHwTypeSum.end(); ++itr) {
				std::set<int> &htypes(itr->second);
				int state(0);
				for(std::set<int>::iterator hitr(htypes.begin()); hitr != htypes.end(); ++hitr)
					state |= pinlessHwTypes.count(*hitr)+1;
				if (state == 2) 
					pinlessGdts.insert(itr->first); // GDT is global (pinless).
				else if (state == 3) {
					std::stringstream err;
					err<<"Mixed global state for GDT "<<itr->first->GetName()<<" for hwtypes: global=";
					for(std::set<int>::iterator hitr(htypes.begin()); hitr != htypes.end(); ++hitr)
						if (pinlessHwTypes.count(*hitr))
							err<<" "<<rMgr->GetHardwareTypeName(*hitr);
					err<<", pinBased=";
					for(std::set<int>::iterator hitr(htypes.begin()); hitr != htypes.end(); ++hitr)
						if (pinlessHwTypes.count(*hitr)==0)
							err<<" "<<rMgr->GetHardwareTypeName(*hitr);

					UTL_ReportError(UTL_ERR_GENERIC_WARNING, err.str().c_str(),
									NO_SITES, UTL_ErrorValueList(), __FILE__, __LINE__);

					pinlessGdts.insert(itr->first); // Treat mixed as global also.
				}
			}

			// We have all Gdts, now rollup the resources based in the GDT supported hwTypes.
			for(std::map<UTL_GDT_INSTRUMENT*, std::set<int> >::iterator itr(gdtToHwTypeSum.begin());
				itr != gdtToHwTypeSum.end(); ++itr) {
				for(std::set<int>::iterator sitr(itr->second.begin());
					sitr != itr->second.end(); ++sitr) {
					std::set<int> &rsrcs(hwTypeToRsrcs[*sitr]);
					gdtToRsrcs[itr->first].insert(rsrcs.begin(), rsrcs.end());
				}
			}


			// Now lets push the information into our lookup tables.
			for(std::map<UTL_GDT_INSTRUMENT*, std::set<int> >::iterator itr(gdtToRsrcs.begin());
				itr != gdtToRsrcs.end(); ++itr) 
			{
				_stuffUtlGdt(itr->first, itr->second, pinlessGdts.count(itr->first));
			}

			// Done with setup. 
			const char *env(getenv("UNISON_DISPLAY_GDTDRIVER_CONFIG"));
			if ((env == 0) || (atoi(env) == 0))
				return; // Done with config.

			std::cout<<"----------------------------------------------------------"<<std::endl;
			std::cout<<"Probing Unison Driver/Resource Config for GDT setup"
					 <<": Drivers="<<_dNumDrvrs
					 <<" (Generic:"<<genericToDriver.size()
					 <<"), DriverTypes="<<_dNumTypes
					 <<", HwTypes="<<hwTypeToRsrcs.size()
					 <<" (Referenced:"<<hwTypeToTidx.size()
					 <<")"<<std::endl
					 <<"           SelfS="<<dMgr->IsSelfSufficient()
					 <<", IsSim="<<dMgr->isSimulator()
					 <<": RDescs="<<_rNumDesc
					 <<": RTypes="<<_rNumTypes
					 <<", Rsrcs="<<rMgr->GetMaxResource()
					 <<std::endl;
			std::cout<<"----------------------------------------------------------"<<std::endl
					 <<" DriverTable:"<<std::endl
					 <<"   Generic   Idx        Driver   Version    T M S  Props      GDT     Rsrcs"<<std::endl;
			for(int i(0); i < genericOrder.size(); ++i) {
				UTL_DRIVER *dvr(genericOrder[i]);
				std::set<UTL_DRIVER*>::iterator 
					ditr(genericToDriver[dvr].begin()), 
					dend(genericToDriver[dvr].end());
				std::cout<<std::setw(10)<<dvr->GetGenericName();
				while (dvr) {
					std::cout<<": ["<<std::setw(3)<<drvrToIdx[dvr]
							 <<"] "<<std::setw(12)<<dvr->GetDriverName()
							 <<" "<<std::setw(11)<<dvr->GetDriverVersion()
							 <<"  "<<dvr->GetDriverType()
							 <<" "<<dvr->GetDriverMode()
							 <<" "<<dvr->DriverSelfSufficient()
							 <<" "<<std::setw(6)<<dvr->GetPropertiesNum();
						std::cout<<"            ";
					std::set<int> &rsrcs(dvrToRsrcs[dvr]);
					if(!rsrcs.empty())
						std::cout<<", Rsrcs:"<<*rsrcs.begin()<<" / "<<*(--rsrcs.end());

					std::set<int> &htypes(dvrToHwType[dvr]);
					if(!htypes.empty()) {
						std::cout<<", HwType "<<*htypes.begin();
						if(htypes.size() > 1) {
							std::cout<<" ("<<htypes.size()<<") "<<*(--htypes.end());
						}
					}
					for(int j(0); j < dvr->GetResourceDescriptorsNum(); ++j) {
						const UTL_RESOURCE_DESCRIPTOR *rdc(dvr->GetResourceDescriptor(j));
						if (rdc) 
							std::cout<<", 0x"<<rdc<<":"<<rdc->GetResourceTypeName();
					}
					std::cout<<std::endl;
					dvr = (ditr != dend) ? *ditr : 0;
					if (ditr != dend) ++ditr;
					if (dvr) std::cout<<"          ";
				}
			}
			std::cout<<"----------------------------------------------------------"<<std::endl
					 <<" ResourceManager-ResourceDescriptorTable:"<<std::endl;
			for(int i(0); i < _rNumDesc; ++i) {
				UTL_RESOURCE_DESCRIPTOR *dsc(rMgr->GetDescriptorByIndex(i));
				if (!dsc) continue;
				int firstR(0xffffff), lastR(0), rmax(dsc->GetFirstResource()+dsc->GetResourceNum()+1024);
				for(int j(0); j<rmax; ++j)
					if(dsc->GetInstance(j) >= 0) {
						if (j < firstR) firstR=j;
						if (j > lastR)  lastR =j;
					}
				int firstH(0xffffff), lastH(0);
				for(int j(0); j<rmax; ++j)
					if(dsc->GetHardwareType(j) != UTL_INVALID_HARDWARE_TYPE) {
						if (j < firstH) firstH=j;
						if (j > lastH)  lastH =j;
					}
				int numInstalled(lastH - firstH);
				if (numInstalled < 0) numInstalled = 0;
				else numInstalled++;
				std::cout<<"  ["<<std::setw(3)<<i
						 <<"] 0x"<<dsc
						 <<", Name="<<std::setw(10)<<dsc->GetResourceTypeName()
						 <<", Type="<<std::setw(2)<<dsc->GetResourceType()
						 <<", NumRsrcs"<<std::setw(4)<<dsc->GetResourceNum()
						 <<", Available="<<std::setw(4)<<numInstalled;
				if (numInstalled)
					std::cout<<", First/Last= "<<firstH<<" / "<<lastH;
				std::cout<<std::endl;
			}
			std::cout<<"----------------------------------------------------------"<<std::endl
					 <<" DriverManager-HwTypeTable:"<<std::endl
					 <<"           Name HwType : Idx       IdName      Driver "<<std::endl;
			for(std::map<int, std::set<int> >::iterator hitr(hwTypeToTidx.begin());
				hitr != hwTypeToTidx.end(); ++hitr) {
				std::set<int>::iterator 
					iitr(hitr->second.begin()),
					iend(hitr->second.end());
				UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *htyp(dMgr->GetHardwareType(*iitr));
				std::cout <<std::setw(18)<<htyp->hardware_type
						  <<" ["<<std::setw(2)<<hitr->first<<"]";
				while (htyp) {
					std::cout<<":["<<std::setw(3)<<*iitr
							 <<"]"<<std::setw(13)<<htyp->driver_name;
					if (htyp->driver) {
						std::cout<<", "<<std::setw(12)<<htyp->driver->GetDriverName()
								 <<" "<<htyp->pinless
								 <<" "<<htyp->GDTPanels.size();
						if (htyp->PtrGDTInstrument)
							std::cout<<" "<<htyp->PtrGDTInstrument->GetName();
					}
					std::cout<<std::endl;
					if (iitr != iend) ++iitr;
					htyp = (iitr != iend) ? dMgr->GetHardwareType(*iitr) : 0;
					if (htyp) std::cout<<"                       ";
				}
			}
			std::cout<<"----------------------------------------------------------"<<std::endl;
			for(int i(0); i < _rNumTypes; ++i) {
				const char *name(rMgr->GetHardwareTypeName(i));
				if (!name) name = "<null>";
				std::cout<<"  RType["<<std::setw(3)<<i
						 <<"] Name="<<name
						 <<", isValid"<<rMgr->IsValidHardwareType(i)
						 <<", isPinLess"<<rMgr->IsPinless(i)
						 <<std::endl;
			}
			std::cout<<"----------------------------------------------------------"<<std::endl;
			std::cout<<std::endl;

			std::cout<<"Driver derived info"
					 <<": numHwTypes="<<hwTypeToGdt.size()
					 <<", numDrvrs="<<dvrToRsrcs.size()
					 <<", numGdts="<<gdtToHwTypeSum.size()
					 <<", "<<gdtToRsrcs.size()
					 <<std::endl;
			for(std::map<int, std::set<UTL_GDT_INSTRUMENT*> >::iterator itr(hwTypeToGdt.begin());
				itr != hwTypeToGdt.end(); ++itr) {
				std::cout<<"  HwType["<<itr->first<<"] = "<<itr->second.size()<<" Gdts:";
				for(std::set<UTL_GDT_INSTRUMENT*>::iterator sitr(itr->second.begin());
					sitr != itr->second.end(); ++sitr) std::cout<<" "<<(*sitr)->GetName();
				std::cout<<std::endl;
			}

			for(std::map<UTL_GDT_INSTRUMENT*, std::set<int> >::iterator itr(gdtToRsrcs.begin());
				itr != gdtToRsrcs.end(); ++itr) 
			{
				std::cout<<"  Gdt["<<itr->first->GetName()<<"] = "<<itr->second.size()<<" Resources:";


				std::set<int> &rsrcs(itr->second);
				if(!rsrcs.empty()) 
					std::cout<<*rsrcs.begin()<<" / "<<*(--rsrcs.end());
				std::set<int> &htypes(gdtToHwTypeSum[itr->first]);
				if(!htypes.empty()) {
					std::set<int>::iterator hitr(htypes.begin());
					std::cout<<", HwType "<<*hitr;
					int mixed(pinlessHwTypes.count(*hitr) + 1);
					while(++hitr != htypes.end()) {
						std::cout<<" "<<*hitr;
						mixed |= (pinlessHwTypes.count(*hitr) + 1);
					}
					if (mixed == 3)
						std::cout<<", **** Mixed PinMode";

					if (pinlessGdts.count(itr->first))
						std::cout<<", IsPinless";
				}
				std::vector<UTL_GDT_PANEL*> &knownPanels(gdtPanels[itr->first]);
				if(!knownPanels.empty()) {
					std::cout<<", Panels:";
					for(unsigned int i(0); i < knownPanels.size(); ++i)
						std::cout<<" "<<knownPanels[i]->get_tab();
					std::cout<<std::endl<<"    Links:";
					for(unsigned int i(0); i < knownPanels.size(); ++i)
						std::cout<<" "<<knownPanels[i]->get_link();
				}
				std::cout<<std::endl;
			}
			std::cout<<std::endl;
			std::cout<<"**DrvrMngr DebugDump: ************************************"<<std::endl;
			//dMgr->DebugDump();
			std::cout<<std::endl;
			std::cout<<"**RsrcMngr DebugDump: ************************************"<<std::endl;
			//rMgr->DebugDump();
			std::cout<<"----------------------------------------------------------"<<std::endl;
		}

		// **************************************************
		// **All calls are locked so cannot call one-another.
		// **************************************************
		const std::string &getGdtName(int idx) const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			return _getName(idx);
		}
		int getGdtIndex(const std::string &name) const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			return _getIndex(name);
		}
		std::string getSystemGdtNames() const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			std::string names;
			for(std::set<int>::const_iterator itr(_systemGdts.begin()), end(_systemGdts.end());
				itr != end; ++itr) {
				if (!names.empty()) names+=',';
				names += _getName(*itr);
			}
			//Cosmos::ThreadTagger("GDT")<<0<<"::getSystemNames: "<<names<<std::endl;
			return names;
		}
		bool isSystemGdt(const std::string &name) const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			//Cosmos::ThreadTagger("GDT")<<0<<"::isSystemGdt: "<<name<<" = "<<_systemGdts.count(_getIndex(name))<<std::endl;
			return _systemGdts.count(_getIndex(name)) > 0;
		}
		bool isSystemGdt(int idx) const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			//Cosmos::ThreadTagger("GDT")<<0<<"::isSystemGdt: "<<_getName(idx)<<" = "<<_systemGdts.count(idx)<<std::endl;
			return _systemGdts.count(idx) > 0;
		}

		EVD_GDTInstrument *getGdt(int idx) const { // Returns NULL if no instrument exists for Index.
			Cosmos::Mutex::Lock lock(gdtMutex);
			return _findGdt(idx);
		}

		void stuffGdt(int idx, EVD_GDTInstrument *gdt) {
			Cosmos::Mutex::Lock lock(gdtMutex);
			_gdtTable[idx] = gdt;
			_haveEvisionGdts = true;

			// Index to GDTs that are System (non-pin) based GDTs.
			switch (idx) {
			case GDT_SBA:		// Sba (6) Name = "Cage"
			case GDT_SSBA:		// Ssba (7)
			case GDT_TESTER:	// Tester (37)
			case EVD_GDT_EXAMPLE: // For test-cases
			case EVD_GDT_EXAMPLE1: 
				_systemGdts.insert(idx);
			default: break;
			}
		}

		int stuffGdt(const std::string &name, EVD_GDTInstrument *gdt, const std::set<int> &rsrcSet) {
			//Non used interface.  Unison GDT are extracted from the driver/driver manager at startup time.
			return -1;
		}

		std::vector<int> getGdtsFromResource(int rsrcId) const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			std::vector<int> list;
			if (_haveEvisionGdts) {
				int gid(lookupEnvisionGdt(rsrcId));
				if (_findGdt(gid)) // valid envision style GDT, include in list.
					list.push_back(gid);
			}
			for(GdtRsrcMap::const_iterator itr(_gdtRsrcMap.begin()), eitr(_gdtRsrcMap.end());
				itr != eitr; ++itr) {
				if (itr->second.count(rsrcId) > 0) 
					list.push_back(itr->first); // Valid gdt, return it.
			}
			return list;
		}

		std::vector<int> getGdtIds() const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			std::vector<int> list;
			for(GdtTable::const_iterator itr(_gdtTable.begin()); 
				itr != _gdtTable.end(); ++itr)
				list.push_back(itr->first);
			return list;
		}
		bool empty() const {
			Cosmos::Mutex::Lock lock(gdtMutex);
			return _gdtTable.empty(); 
		}
	private: // Disallow copies of any kind.
		RuntimeManager(const RuntimeManager&);
		RuntimeManager &operator=(const RuntimeManager&);
	};
	RuntimeManager  _runtimeGdt;
}

//----------------------------------------------------------------------------
EVD_GdtManager &EVD_GdtManager::Reference()
{
	_runtimeGdt.doConfigProbe(); // Assure is upto date prior to usage.
	return _runtimeGdt;
}

EVD_GdtManager::EVD_GdtManager()
{ 
	if (this != &_runtimeGdt) {
		std::cerr<<" Error:: EVD_GdtManager only singleton existence allowed"<<std::endl;
		throw;
	}
	initFlags |= 1;
}

EVD_GdtManager::~EVD_GdtManager()
{ 
	shutdownFlags |= 1;
}

#endif // defined(PHASE_EXEC_LIB)

//========================================================================
