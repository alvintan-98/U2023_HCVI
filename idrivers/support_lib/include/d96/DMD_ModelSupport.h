#ifndef DMD_MODEL_SUPPORT_H
#define DMD_MODEL_SUPPORT_H
// ***************************************************************************** 
// DMD_ModelSupport.h
// Prototypes for common routines in support of Diamond Model interface to Unison.
// ***************************************************************************** 

#include "PinSupport.h"
#include "testerbus/resource/ResourceMemory.h"

class DMD_StoredState;

typedef void (*DMD_PARAM_FUNC_TYPE)(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);

class DMD_Param_mcl_exec {
   public:
   void execute(void *instrument, UTL::PARAMS_ENUM param, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static DMD_Param_mcl_exec *Instance();

   void setCurrentStoredState(DMD_StoredState* ptr) { _currentStoredState = ptr; }
   DMD_StoredState* getCurrentStoredState() const { return _currentStoredState; }

   private:
   DMD_Param_mcl_exec();
   DMD_Param_mcl_exec(const DMD_Param_mcl_exec&source);
   ~DMD_Param_mcl_exec();

   static void dmd_delay(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_vih(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_vil(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_voh(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_vol(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_ioh(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_iol(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_vref(void *instrument,const  utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_clampHi(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_clampLo(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);

   static void dmd_dig_marker_tg1(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_marker_tg2(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_marker_tg3(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_marker_tg4(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);
   static void dmd_dig_marker_per(void *instrument, const utl_IPinML &pins, const UTL::FloatM &value, int modifier, int hwType);

   DMD_PARAM_FUNC_TYPE m_param_func_map[UTL::NUM_PARAM];
   DMD_StoredState* _currentStoredState;

   static DMD_Param_mcl_exec *m_instance;
};


class DMD_Simulator
{
public:
	typedef enum 
	{
		UTL_DMD_SIM_NONE,
		//This is the replication of DMD_SIMULATOR_TYPES enum
		//>>Dpin96
		UTL_DMD_SIM_DPIN96 = 1,
			//>>Dpin96 subtypes
			UTL_DMD_SIM_DPIN96_32,
			UTL_DMD_SIM_DPIN96_64,
			//<<Dpin96 subtypes
		//add a new instrument type/and subtype for each new simulator
		//<<Dpin96
	}UTL_DMD_SIM_TYPES;

	struct BoardInfo
	{
		BoardInfo()
		:m_crate( 0 ),
		m_slot( 0 ),
		m_simType( UTL_DMD_SIM_NONE ),
		m_simSubType( UTL_DMD_SIM_NONE )
		{
		}

		BoardInfo(
			unsigned short crate,
			unsigned short slot,
			UTL_DMD_SIM_TYPES simType,
			UTL_DMD_SIM_TYPES simSubType
		)
		:m_crate( crate ),
		m_slot( slot ),
		m_simType( simType ),
		m_simSubType( simSubType )
		{
		}
	
		unsigned short m_crate;
		unsigned short m_slot;
		UTL_DMD_SIM_TYPES m_simType;
		UTL_DMD_SIM_TYPES m_simSubType;
	};

	static void addBoardInfo( 
		const BoardInfo& boardInfo	
	);

	static void initAll();

private:
	static std::vector<DMD_Simulator::BoardInfo> m_boardInfos;
};

// D96 does not store levels in property cache. If Extended Validation is turned ON, 
//    vil & vih values are stored here so that vihvil separation constraint can be checked during pattern execution 
typedef LTXC::Core::ResourceMemory<double>       DoubleRsrcMem;
class DMD_Levels_Cache {
   public:
   static DMD_Levels_Cache *Instance();
   void setVilCache(const utl_IPinML &pins, const UTL::FloatM1D &value);
   void setVihCache(const utl_IPinML &pins, const UTL::FloatM1D &value);
   bool checkVihVilSeparation(const utl_IPinML &pins);

   private:
   DMD_Levels_Cache();
   ~DMD_Levels_Cache();

   LTXC::Cosmos::BitMask VihVilSepValidatedRsrcs;
   DoubleRsrcMem vilCacheMem;
   DoubleRsrcMem vihCacheMem;
};

	
#endif          // DMD_MODEL_SUPPORT_H
