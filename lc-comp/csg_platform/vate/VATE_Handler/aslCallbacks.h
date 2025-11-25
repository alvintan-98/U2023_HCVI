#ifndef __ASL_CALLBACKS_HEADER_INCLUDED__

//
// This header is used to break some of the circluar dependancies created between handler.dll and test.exe
// By doing a GetProcAddress() lookup, the direct dependancy is replaced with a dynamic runtime lookup.
// This also has the advantage of not needing to include extra ASL headers that can cause other dependancies.
//

// Test.exe is using the __cdecl method currently, if in the future it uses __stdcall
// then switch this define to use the CALLBACK method

#ifdef USE_STDCALL_CALLBACK_METHOD
#define ASL_CALL_METHOD CALLBACK
#else
#define ASL_CALL_METHOD __cdecl
#endif

typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_STRINGR)(STRING &);
typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_CCHARP_SHORT)(const char *, short);
typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_VOID)(void);
typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_MODAL)(ModalDialogDescription *);
typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_USER_INFO)(UserInfo *);
typedef void (ASL_CALL_METHOD *ASL_CB_HANDLER_INFO)(char *, char *, char *, bool *);
typedef void (ASL_CALL_METHOD *ASL_CB_VOID_STRINGR)(STRING &);
typedef unsigned long (ASL_CALL_METHOD *ASL_CB_UL_VOID)(void);
typedef char (ASL_CALL_METHOD *ASL_CB_CHAR_VOID)(void);
typedef void (ASL_CALL_METHOD *ASL_CB_VOID_CHAR)(char);
typedef void (ASL_CALL_METHOD *ASL_CB_VOID_UL)(unsigned long);
typedef void (ASL_CALL_METHOD *ASL_CB_VOID_UI)(unsigned int);
typedef char * (ASL_CALL_METHOD *ASL_CB_CHARP_CHARP)(char *);
typedef BOOL (ASL_CALL_METHOD *ASL_CB_BOOL_USR_STR)(user_strings *);
typedef int (ASL_CALL_METHOD *ASL_CB_INT_VOID)(void);

typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_CHAR_P)(char *);
typedef char * (ASL_CALL_METHOD *ASL_STDF_CHAR_P_VOID)(void);

typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_INT)(int);
typedef int  (ASL_CALL_METHOD *ASL_STDF_INT_VOID)(void);

typedef unsigned char (ASL_CALL_METHOD *ASL_STDF_UCHAR_VOID)(void);
typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_UCHAR)(unsigned char);

typedef char (ASL_CALL_METHOD *ASL_STDF_CHAR_VOID)(void);
typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_CHAR)(char);

typedef unsigned short (ASL_CALL_METHOD *ASL_STDF_USHORT_VOID)(void);
typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_USHORT)(unsigned short);

typedef unsigned long (ASL_CALL_METHOD *ASL_STDF_ULONG_VOID)(void);
typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_ULONG)(unsigned long);

typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_FLOAT)(float);
typedef float (ASL_CALL_METHOD *ASL_STDF_FLOAT_VOID)(void);

typedef void (ASL_CALL_METHOD *ASL_STDF_VOID_SHORT)(short);
typedef short (ASL_CALL_METHOD *ASL_STDF_SHORT_VOID)(void);

typedef void (ASL_CALL_METHOD *ASL_DISPLAY_FORCE_SOT)(long, unsigned char *, long);
typedef void (ASL_CALL_METHOD *ASL_LOAD_SITES_TO_FORCE_SOT)(Operator_override*, unsigned char *, long);

class VATE_BRIDGE_API_CLASS CAslCallbacks {
private:

	// function members
	ASL_CB_BOOL_STRINGR			mf_AppendLotSummaryComment;
	ASL_CB_BOOL_STRINGR			mf_SetTesterType;
	ASL_CB_BOOL_CCHARP_SHORT	mf_SetResultTypeID;
	ASL_CB_BOOL_STRINGR			mf_GetProgramName;
	ASL_CB_BOOL_STRINGR			mf_SetProgramName;
	ASL_CB_BOOL_STRINGR			mf_SendErrorMessage;
	ASL_CB_BOOL_VOID			mf_SetAutoLoading;
	ASL_CB_BOOL_VOID			mf_ClearAutoLoading;
	ASL_CB_BOOL_STRINGR			mf_GetLimitSetName;
	ASL_CB_BOOL_STRINGR			mf_SetLimitSetName;
	ASL_CB_BOOL_MODAL			mf_RunModalDialog;
	ASL_CB_BOOL_USER_INFO		mf_GetUserInfoObject;
	ASL_CB_BOOL_VOID			mf_ClearLotSummaryComments;
	ASL_CB_BOOL_STRINGR			mf_GetSerialNum;
	ASL_CB_BOOL_STRINGR			mf_SetSerialNum;
	ASL_CB_BOOL_STRINGR			mf_GetLotIDName;
	ASL_CB_BOOL_STRINGR			mf_SetLotIDName;
	ASL_CB_BOOL_VOID			mf_RunProgram;
	ASL_CB_BOOL_VOID			mf_StopProgram;
	ASL_CB_HANDLER_INFO			mf_GetHandlerInfo;
	ASL_CB_BOOL_STRINGR			mf_SendCommStatus;
	// ASL_CB_BOOL_STRINGR		mf_SetLotIDName; Repeat in header file...
	ASL_CB_BOOL_VOID			mf_NewLot;
	ASL_CB_VOID_STRINGR			mf_GetProgramLotID;
	ASL_CB_VOID_STRINGR			mf_SetProgramLotID;
	ASL_CB_UL_VOID				mf_GetProgramTotalPass;
	ASL_CB_UL_VOID				mf_GetProgramTotalFail;
	ASL_CB_CHAR_VOID			mf_GetProgramAbortAutoRun;
	ASL_CB_VOID_CHAR			mf_SetProgramAbortAutoRun;
	ASL_CB_VOID_UL				mf_Delay;
	ASL_CB_VOID_UI				mf_delay_10_us;
	ASL_CB_CHARP_CHARP			mf_display_yes_no;
	ASL_CB_BOOL_VOID			mf_UserLoggedOnAsEngineer;
	ASL_CB_BOOL_VOID			mf_UserLoggedOnAsOperator;
	ASL_CB_BOOL_USR_STR			mf_GetUserStringsStruct;
	ASL_CB_BOOL_VOID			mf_GetStatusGEMActive;
	ASL_CB_BOOL_VOID			mf_GetStatusRunningSingleShot;
	ASL_CB_BOOL_VOID			mf_GetStatusRunningContinuous;
	ASL_CB_BOOL_VOID			mf_GetStatusUserWantsToAbortMaintenanceProcedure;
	ASL_CB_INT_VOID				mf_GetEhandlerUserCode;
	ASL_CB_BOOL_STRINGR			mf_Get_lot_id;
	ASL_CB_BOOL_STRINGR			mf_Set_lot_id;
	ASL_CB_BOOL_STRINGR			mf_Get_wafer_id;
	ASL_CB_BOOL_STRINGR         mf_Set_wafer_in_progress;
	ASL_CB_BOOL_STRINGR			mf_Get_sublot_name;
	ASL_CB_BOOL_STRINGR			mf_Set_sublot_name;
	ASL_CB_BOOL_STRINGR         mf_GetVATEVersion;

	ASL_DISPLAY_FORCE_SOT       mf_DisplayForceSOT;
    ASL_LOAD_SITES_TO_FORCE_SOT mf_LoadSitesToForceSOT;

	// Class variables.

	// These varibles may hold bad data, they are only valid after a get function has been called
	// as the master variable is in test.exe, They are used to allow return types of const std::string&
	// to be valid. Do not make these public as they are class dependent and volitile.

	std::string					m_programName;
	std::string                 m_limitSet;
	std::string                 m_serialNumber;
	std::string                 m_lotID;
	std::string                 m_subLotID;
	std::string                 m_waferID;
	std::string                 m_vateVersion;
	std::string                 m_yesNoStr;
	UserInfo                    m_userInfo;
	user_strings                m_user_strings;


	// General variables.
	bool                        m_DialogQueriesDisabled;
	bool                        m_usingForceSotDialog;
	bool                        m_SuppressLotIDBox;

public:
	static char *copyFrom(const std::string& str);
	void SetSuppressLotIDBox(bool Suppress) {m_SuppressLotIDBox = Suppress; }

public:
	class VATE_BRIDGE_API_CLASS CAslStdf : public isg::vate::production::CProductionStdf {
	public:

		class VATE_BRIDGE_API_CLASS CAtr : public isg::vate::production::CProductionStdf::CAtr {
		private:
			ASL_STDF_VOID_CHAR_P		mf_Set_ATR_CMD_LINE;
			ASL_STDF_CHAR_P_VOID		mf_Get_ATR_CMD_LINE;

			std::string m_cmd_line;
		public:
			CAtr();
			virtual ~CAtr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			const std::string& cmd_line(void);
			const std::string& cmd_line(const std::string& str);
		};

		class VATE_BRIDGE_API_CLASS CPrr : public isg::vate::production::CProductionStdf::CPrr { // Is this class correct? Prr contains a lot of data.
		private:
			ASL_STDF_VOID_INT			mf_Set_PRR_PART_ID_OPTIONS;
			ASL_STDF_INT_VOID			mf_Get_PRR_PART_ID_OPTIONS;
		public:
			CPrr();
			virtual ~CPrr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			int part_id(void);
			int part_id(int i);
		};

		class VATE_BRIDGE_API_CLASS CMir : public isg::vate::production::CProductionStdf::CMir {
		private:
			ASL_STDF_UCHAR_VOID			mf_Get_MIR_STAT_NUM;
			ASL_STDF_CHAR_VOID			mf_Get_MIR_MODE_COD;
			ASL_STDF_CHAR_VOID			mf_Get_MIR_RTST_COD;
			ASL_STDF_CHAR_VOID			mf_Get_MIR_PROT_COD;
			ASL_STDF_USHORT_VOID		mf_Get_MIR_BURN_TIM;
			ASL_STDF_CHAR_VOID			mf_Get_MIR_CMOD_COD;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_LOT_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_PART_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_NODE_NAM;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_TSTR_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_JOB_NAM;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_JOB_REV;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SBLOT_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_OPER_NAM;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_EXEC_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_EXEC_VER;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_TEST_COD;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_TST_TEMP;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_USER_TXT;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_AUX_FILE;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_PKG_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_FAMLY_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_DATE_COD;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_FACIL_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_FLOOR_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_PROC_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_OPER_FRQ;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SPEC_NAM;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SPEC_VER;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_FLOW_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SETUP_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_DSGN_REV;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_ENG_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_ROM_COD;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SERL_NUM;
			ASL_STDF_CHAR_P_VOID		mf_Get_MIR_SUPR_NAM;

			ASL_STDF_VOID_UCHAR			mf_Set_MIR_STAT_NUM;
			ASL_STDF_VOID_CHAR			mf_Set_MIR_MODE_COD;
			ASL_STDF_VOID_CHAR			mf_Set_MIR_RTST_COD;
			ASL_STDF_VOID_CHAR			mf_Set_MIR_PROT_COD;
			ASL_STDF_VOID_USHORT		mf_Set_MIR_BURN_TIM;
			ASL_STDF_VOID_CHAR			mf_Set_MIR_CMOD_COD;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_LOT_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_PART_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_NODE_NAM;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_TSTR_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_JOB_NAM;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_JOB_REV;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SBLOT_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_OPER_NAM;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_EXEC_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_EXEC_VER;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_TEST_COD;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_TST_TEMP;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_USER_TXT;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_AUX_FILE;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_PKG_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_FAMLY_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_DATE_COD;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_FACIL_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_FLOOR_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_PROC_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_OPER_FRQ;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SPEC_NAM;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SPEC_VER;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_FLOW_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SETUP_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_DSGN_REV;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_ENG_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_ROM_COD;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SERL_NUM;
			ASL_STDF_VOID_CHAR_P		mf_Set_MIR_SUPR_NAM;

			// Internal volitile variables, do not use directly.

			std::string m_lot_id;
			std::string m_part_typ;
			std::string m_node_nam;
			std::string m_tstr_typ;
			std::string m_job_nam;
			std::string m_job_rev;
			std::string m_sblot_id;
			std::string m_oper_nam;
			std::string m_exec_typ;
			std::string m_exec_ver;
			std::string m_test_cod;
			std::string m_tst_temp;
			std::string m_user_txt;
			std::string m_aux_file;
			std::string m_pkg_typ;
			std::string m_family_id;
			std::string m_date_cod;
			std::string m_facil_id;
			std::string m_floor_id;
			std::string m_proc_id;
			std::string m_oper_frq;
			std::string m_spec_nam;
			std::string m_spec_ver;
			std::string m_flow_id;
			std::string m_setup_id;
			std::string m_dsgn_rev;
			std::string m_eng_id;
			std::string m_rom_cod;
			std::string m_serl_num;
			std::string m_supr_nam;

		public:
			CMir();
			virtual ~CMir();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			unsigned char stat_num(void);
			unsigned char stat_num(unsigned char uc);

			char mode_cod(void);
			char mode_cod(char c);

			char rtst_cod(void);
			char rtst_cod(char c);

			char prot_cod(void);
			char prot_cod(char c);

			unsigned short burn_tim(void);
			unsigned short burn_tim(unsigned short us);

			char cmod_cod(void);
			char cmod_cod(char uc);

			const std::string& lot_id(void);
			const std::string& lot_id(const std::string& str);

			const std::string& part_typ(void);
			const std::string& part_typ(const std::string& str);

			const std::string& node_nam(void);
			const std::string& node_nam(const std::string& str);

			const std::string& tstr_typ(void);
			const std::string& tstr_typ(const std::string& str);

			const std::string& job_nam(void);
			const std::string& job_nam(const std::string& str);

			const std::string& job_rev(void);
			const std::string& job_rev(const std::string& str);

			const std::string& sblot_id(void);
			const std::string& sblot_id(const std::string& str);

			const std::string& oper_nam(void);
			const std::string& oper_nam(const std::string& str);

			const std::string& exec_typ(void);
			const std::string& exec_typ(const std::string& str);

			const std::string& exec_ver(void);
			const std::string& exec_ver(const std::string& str);

			const std::string& test_cod(void);
			const std::string& test_cod(const std::string& str);

			const std::string& tst_temp(void);
			const std::string& tst_temp(const std::string& str);

			const std::string& user_txt(void);
			const std::string& user_txt(const std::string& str);

			const std::string& aux_file(void);
			const std::string& aux_file(const std::string& str);

			const std::string& pkg_typ(void);
			const std::string& pkg_typ(const std::string& str);

			const std::string& family_id(void);
			const std::string& family_id(const std::string& str);

			const std::string& date_cod(void);
			const std::string& date_cod(const std::string& str);

			const std::string& facil_id(void);
			const std::string& facil_id(const std::string& str);

			const std::string& floor_id(void);
			const std::string& floor_id(const std::string& str);

			const std::string& proc_id(void);
			const std::string& proc_id(const std::string& str);

			const std::string& oper_frq(void);
			const std::string& oper_frq(const std::string& str);

			const std::string& spec_nam(void);
			const std::string& spec_nam(const std::string& str);

			const std::string& spec_ver(void);
			const std::string& spec_ver(const std::string& str);

			const std::string& flow_id(void);
			const std::string& flow_id(const std::string& str);

			const std::string& setup_id(void);
			const std::string& setup_id(const std::string& str);

			const std::string& dsgn_rev(void);
			const std::string& dsgn_rev(const std::string& str);

			const std::string& eng_id(void);
			const std::string& eng_id(const std::string& str);

			const std::string& rom_cod(void);
			const std::string& rom_cod(const std::string& str);

			const std::string& serl_num(void);
			const std::string& serl_num(const std::string& str);

			const std::string& supr_nam(void);
			const std::string& supr_nam(const std::string& str);
		};




		class VATE_BRIDGE_API_CLASS CMrr : public isg::vate::production::CProductionStdf::CMrr {
		private:
			// MRR Get Functions
			ASL_STDF_CHAR_VOID			mf_Get_MRR_DISP_COD;
			ASL_STDF_CHAR_P_VOID		mf_Get_MRR_USR_DESC;
			ASL_STDF_CHAR_P_VOID		mf_Get_MRR_EXC_DESC;

			// MRR Set Functions
			ASL_STDF_VOID_CHAR			mf_Set_MRR_DISP_COD;
			ASL_STDF_VOID_CHAR_P		mf_Set_MRR_USR_DESC;
			ASL_STDF_VOID_CHAR_P		mf_Set_MRR_EXC_DESC;

			// local volitile variables, do not access directly.

			std::string m_usr_desc;
			std::string m_exc_desc;
		public:
			CMrr();
			virtual ~CMrr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			char disp_cod(void);
			char disp_cod(char c);

			const std::string& usr_desc(void);
			const std::string& usr_desc(const std::string& str);

			const std::string& exc_desc(void);
			const std::string& exc_desc(const std::string& str);
		};



		class VATE_BRIDGE_API_CLASS CPcr : public isg::vate::production::CProductionStdf::CPcr {
		private:
			// PCR Get Functions
			ASL_STDF_ULONG_VOID			mf_Get_PCR_PART_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_PCR_RTST_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_PCR_ABRT_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_PCR_GOOD_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_PCR_FUNC_CNT;

			// PCR Set Functions
			ASL_STDF_VOID_ULONG			mf_Set_PCR_PART_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_PCR_RTST_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_PCR_ABRT_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_PCR_GOOD_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_PCR_FUNC_CNT;
		public:
			CPcr();
			virtual ~CPcr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			unsigned long part_cnt(void);
			unsigned long part_cnt(unsigned long ul);

			unsigned long rtst_cnt(void);
			unsigned long rtst_cnt(unsigned long ul);

			unsigned long abrt_cnt(void);
			unsigned long abrt_cnt(unsigned long ul);

			unsigned long good_cnt(void);
			unsigned long good_cnt(unsigned long ul);

			unsigned long func_cnt(void);
			unsigned long func_cnt(unsigned long ul);
		};



		class VATE_BRIDGE_API_CLASS CSdr : public isg::vate::production::CProductionStdf::CSdr {
		private:
			// SDR Get Functions
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_HAND_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_HAND_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CARD_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CARD_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_LOAD_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_LOAD_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_DIB_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_DIB_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CABL_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CABL_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CONT_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_CONT_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_LASR_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_LASR_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_EXTR_TYP;
			ASL_STDF_CHAR_P_VOID		mf_Get_SDR_EXTR_ID;

			// SDR Set Functions
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_HAND_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_HAND_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CARD_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CARD_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_LOAD_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_LOAD_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_DIB_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_DIB_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CABL_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CABL_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CONT_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_CONT_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_LASR_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_LASR_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_EXTR_TYP;
			ASL_STDF_VOID_CHAR_P		mf_Set_SDR_EXTR_ID;

			std::string m_hand_typ;
			std::string m_hand_id;
			std::string m_card_typ;
			std::string m_card_id;
			std::string m_load_typ;
			std::string m_load_id;
			std::string m_dib_typ;
			std::string m_dib_id;
			std::string m_cabl_typ;
			std::string m_cabl_id;
			std::string m_cont_typ;
			std::string m_cont_id;
			std::string m_lasr_typ;
			std::string m_lasr_id;
			std::string m_extr_typ;
			std::string m_extr_id;

		public:
			CSdr();
			virtual ~CSdr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			const std::string& hand_typ(void);
			const std::string& hand_typ(const std::string& str);

			const std::string& hand_id(void);
			const std::string& hand_id(const std::string& str);

			const std::string& card_typ(void);
			const std::string& card_typ(const std::string& str);

			const std::string& card_id(void);
			const std::string& card_id(const std::string& str);

			const std::string& load_typ(void);
			const std::string& load_typ(const std::string& str);

			const std::string& load_id(void);
			const std::string& load_id(const std::string& str);

			const std::string& dib_typ(void);
			const std::string& dib_typ(const std::string& str);

			const std::string& dib_id(void);
			const std::string& dib_id(const std::string& str);

			const std::string& cabl_typ(void);
			const std::string& cabl_typ(const std::string& str);

			const std::string& cabl_id(void);
			const std::string& cabl_id(const std::string& str);

			const std::string& cont_typ(void);
			const std::string& cont_typ(const std::string& str);

			const std::string& cont_id(void);
			const std::string& cont_id(const std::string& str);

			const std::string& lasr_typ(void);
			const std::string& lasr_typ(const std::string& str);

			const std::string& lasr_id(void);
			const std::string& lasr_id(const std::string& str);

			const std::string& extr_typ(void);
			const std::string& extr_typ(const std::string& str);

			const std::string& extr_id(void);
			const std::string& extr_id(const std::string& str);

		};




		class VATE_BRIDGE_API_CLASS CWir : public isg::vate::production::CProductionStdf::CWir {
		private:
			ASL_STDF_CHAR_P_VOID		mf_Get_WIR_WAFER_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_WIR_WAFER_ID;

			std::string m_wafer_id;

		public:
			CWir();
			virtual ~CWir();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			const std::string& wafer_id(void);
			const std::string& wafer_id(const std::string& str);
		};


		class VATE_BRIDGE_API_CLASS CWrr : public isg::vate::production::CProductionStdf::CWrr {
		private:
			// WRR Get Functions
			ASL_STDF_ULONG_VOID			mf_Get_WRR_PART_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_WRR_RTST_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_WRR_ABRT_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_WRR_GOOD_CNT;
			ASL_STDF_ULONG_VOID			mf_Get_WRR_FUNC_CNT;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_WAFER_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_FABWF_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_FRAME_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_MASK_ID;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_USR_DESC;
			ASL_STDF_CHAR_P_VOID		mf_Get_WRR_EXC_DESC;

			// WRR Set Functions
			ASL_STDF_VOID_ULONG			mf_Set_WRR_PART_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_WRR_RTST_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_WRR_ABRT_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_WRR_GOOD_CNT;
			ASL_STDF_VOID_ULONG			mf_Set_WRR_FUNC_CNT;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_WAFER_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_FABWF_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_FRAME_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_MASK_ID;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_USR_DESC;
			ASL_STDF_VOID_CHAR_P		mf_Set_WRR_EXC_DESC;

			std::string m_wafer_id;
			std::string m_fabwf_id;
			std::string m_frame_id;
			std::string m_mask_id;
			std::string m_usr_desc;
			std::string m_exc_desc;

		public:
			CWrr();
			virtual ~CWrr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			unsigned long part_cnt(void);
			unsigned long part_cnt(unsigned long ul);

			unsigned long rtst_cnt(void);
			unsigned long rtst_cnt(unsigned long ul);

			unsigned long abrt_cnt(void);
			unsigned long abrt_cnt(unsigned long ul);

			unsigned long good_cnt(void);
			unsigned long good_cnt(unsigned long ul);

			unsigned long func_cnt(void);
			unsigned long func_cnt(unsigned long ul);

			const std::string& wafer_id(void);
			const std::string& wafer_id(const std::string& str);

			const std::string& fabwf_id(void);
			const std::string& fabwf_id(const std::string& str);

			const std::string& frame_id(void);
			const std::string& frame_id(const std::string& str);

			const std::string& mask_id(void);
			const std::string& mask_id(const std::string& str);

			const std::string& usr_desc(void);
			const std::string& usr_desc(const std::string& str);

			const std::string& exc_desc(void);
			const std::string& exc_desc(const std::string& str);


		};


		class VATE_BRIDGE_API_CLASS CWcr : public isg::vate::production::CProductionStdf::CWcr {
		private:
			// WCR Get Functions
			ASL_STDF_FLOAT_VOID			mf_Get_WCR_WAFR_SIZ;
			ASL_STDF_FLOAT_VOID			mf_Get_WCR_DIE_HT;
			ASL_STDF_FLOAT_VOID			mf_Get_WCR_DIE_WID;
			ASL_STDF_UCHAR_VOID			mf_Get_WCR_WF_UNITS;
			ASL_STDF_CHAR_VOID			mf_Get_WCR_WF_FLAT;
			ASL_STDF_SHORT_VOID			mf_Get_WCR_CENTER_X;
			ASL_STDF_SHORT_VOID			mf_Get_WCR_CENTER_Y;
			ASL_STDF_CHAR_VOID			mf_Get_WCR_POS_X;
			ASL_STDF_CHAR_VOID			mf_Get_WCR_POS_Y;

			// WCR Set Functions
			ASL_STDF_VOID_FLOAT			mf_Set_WCR_WAFR_SIZ;
			ASL_STDF_VOID_FLOAT			mf_Set_WCR_DIE_HT;
			ASL_STDF_VOID_FLOAT			mf_Set_WCR_DIE_WID;
			ASL_STDF_VOID_UCHAR			mf_Set_WCR_WF_UNITS;
			ASL_STDF_VOID_CHAR			mf_Set_WCR_WF_FLAT;
			ASL_STDF_VOID_SHORT			mf_Set_WCR_CENTER_X;
			ASL_STDF_VOID_SHORT			mf_Set_WCR_CENTER_Y;
			ASL_STDF_VOID_CHAR			mf_Set_WCR_POS_X;
			ASL_STDF_VOID_CHAR			mf_Set_WCR_POS_Y;
		public:
			CWcr();
			virtual ~CWcr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			float wafr_siz(void);
			float wafr_siz(float f);

			float die_ht(void);
			float die_ht(float f);

			float die_wid(void);
			float die_wid(float f);

			unsigned char wf_units(void);
			unsigned char wf_units(unsigned char uc);

			char wf_flat(void);
			char wf_flat(char c);

			short center_x(void);
			short center_x(short s);

			short center_y(void);
			short center_y(short s);

			char wf_pos_x(void);
			char wf_pos_x(char c);

			char wf_pos_y(void);
			char wf_pos_y(char c);

		};



		class VATE_BRIDGE_API_CLASS CPtr : public isg::vate::production::CProductionStdf::CPtr {
		private:
			// PTR Get Functions
			ASL_STDF_CHAR_P_VOID		mf_Get_PTR_C_RESFMT;
			ASL_STDF_CHAR_P_VOID		mf_Get_PTR_C_LLMFMT;
			ASL_STDF_CHAR_P_VOID		mf_Get_PTR_C_HLMFMT;

			// PTR Set Functions
			ASL_STDF_VOID_CHAR_P		mf_Set_PTR_C_RESFMT;
			ASL_STDF_VOID_CHAR_P		mf_Set_PTR_C_LLMFMT;
			ASL_STDF_VOID_CHAR_P		mf_Set_PTR_C_HLMFMT;

			std::string m_c_resfmt;
			std::string m_c_llmfmt;
			std::string m_c_hlmfmt;

		public:
			CPtr();
			virtual ~CPtr();

			bool resetFuncPtrs(HMODULE asl_ptr); 

			const std::string& c_resfmt(void);
			const std::string& c_resfmt(const std::string& str);

			const std::string& c_llmfmt(void);
			const std::string& c_llmfmt(const std::string& str);

			const std::string& c_hlmfmt(void);
			const std::string& c_hlmfmt(const std::string& str);
		};


		
private:
		CAtr m_atr;
		CPrr m_prr;
		CMir m_mir;
		CMrr m_mrr;
		CPcr m_pcr;
		CSdr m_sdr;
		CWir m_wir;
		CWrr m_wrr;
		CWcr m_wcr;
		CPtr m_ptr;


	public:
		CAslStdf();
		virtual ~CAslStdf();
		bool resetFuncPtrs(HMODULE asl_ptr); 

		isg::vate::production::CProductionStdf::CAtr& atr(void) { sendToDebugStream("CAtr& atr(void)", FUNCTION_TRACE); return m_atr; }
		isg::vate::production::CProductionStdf::CPrr& prr(void) { sendToDebugStream("CPrr& prr(void)", FUNCTION_TRACE); return m_prr; }
		isg::vate::production::CProductionStdf::CMir& mir(void) { sendToDebugStream("CMir& mir(void)", FUNCTION_TRACE); return m_mir; }
		isg::vate::production::CProductionStdf::CMrr& mrr(void) { sendToDebugStream("CMrr& mrr(void)", FUNCTION_TRACE); return m_mrr; }
		isg::vate::production::CProductionStdf::CPcr& pcr(void) { sendToDebugStream("CPcr& pcr(void)", FUNCTION_TRACE); return m_pcr; }
		isg::vate::production::CProductionStdf::CSdr& sdr(void) { sendToDebugStream("CSdr& sdr(void)", FUNCTION_TRACE); return m_sdr; }
		isg::vate::production::CProductionStdf::CWir& wir(void) { sendToDebugStream("CWir& wir(void)", FUNCTION_TRACE); return m_wir; }
		isg::vate::production::CProductionStdf::CWrr& wrr(void) { sendToDebugStream("CWrr& wrr(void)", FUNCTION_TRACE); return m_wrr; }
		isg::vate::production::CProductionStdf::CWcr& wcr(void) { sendToDebugStream("CWcr& wcr(void)", FUNCTION_TRACE); return m_wcr; }
		isg::vate::production::CProductionStdf::CPtr& ptr(void) { sendToDebugStream("CPtr& ptr(void)", FUNCTION_TRACE); return m_ptr; }

	};

private:

	CAslStdf m_stdf;


public:
	CAslCallbacks();
	virtual ~CAslCallbacks();

	bool resetAslPtr(bool useDebugTestExe = false);

	isg::vate::production::CProductionStdf& stdf(void) { sendToDebugStream("isg::vate::production::CProductionStdf& CAslCallbacks::stdf(void)", FUNCTION_TRACE); return m_stdf; }

	// --------------- Asl Functions available through this class ------------------

	bool               AppendLotSummaryComment(const std::string& comment);
	bool               TesterType(const std::string& testerType);
	bool               ResultTypeID(const std::string& id_name, long site);
	bool               ProgramName(const std::string& name);
	const std::string& ProgramName(void);
	bool               SendErrorMessage(const std::string& message);
	bool               AutoLoading(bool isAuto);
	bool               LimitSet(const std::string& name);
	const std::string& LimitSet(void);

	bool               RunModalDialog(ModalDialogDescription *mdd); // Review this further.
	UserInfo&	       GetUserInfoObject(void);
	bool 	           GetUserInfoObject(UserInfo *ui);
	bool               ClearLotSummaryComments(void);
	bool               SerialNumber(const std::string& serial);
	bool               SerialNumber(long serial);
	const std::string& SerialNumber(void);

	bool               LotID(const std::string& id);
	const std::string& LotID(void);
	bool               setupBaseParameters(void);
	bool               setupLot(const std::string& id);
	bool               setupMap(const std::string& id, long num, const std::string& numFormatter, bool setLotDescriptor, bool useMapIDAsLotID, bool suppressMapNumber = false);
	bool               RunProgram(void);
	bool               StopProgram(void);

	bool               GetHandlerInfo(std::string& ipAddr, std::string& startPulse, std::string& stopPulse, bool& autoWafer);

	bool               SendCommStatus(const std::string& status);
	bool               NewLot(void);

	bool               GetProgramTotals(unsigned long& Pass, unsigned long& Fail);

	bool               ProgramAbortAutoRun(bool status);
	bool               ProgramAbortAutoRun(void);

	bool               delay(long uSec);

	const std::string& display_yes_no(const std::string& errorString);



	bool               LoggedOnAsEngineer(void);
	bool               LoggedOnAsOperator(void);
	user_strings*      GetUserStrings(void);
	bool               GetUserStrings(user_strings *us);

	bool               supressInteraction(void);
	bool               RunningSingleShot(void);
	bool               RunningContinuous(void);
	bool               AbortMaintenanceProcedure(void);

	// ASL_CB_INT_VOID				m_GetEhandlerUserCode;

	const std::string& WaferId(void);
	const std::string& WaferId(const std::string& id);
	bool               SubLotID(const std::string& id);
	const std::string& SubLotID(void);
	const std::string& VATE_Version(void);


	bool               ContinueTesting(bool& doForceSot, long timeout, unsigned char *activeSites, long numSites, BOOL& sot_up, Operator_override& opOver);
	void               clearForceSotFlag(void) { sendToDebugStream("void CAslCallbacks::clearForceSotFlag(void)", FUNCTION_TRACE); m_usingForceSotDialog = false; }

private:
	bool               DisplayForceSOT(long timeout, unsigned char *activeSites, long numSites, BOOL& sot_up);
	bool               ContinueOrForceSot(bool& doForceSot, unsigned char *activeSites, long numSites, Operator_override& opOver);

};



#define __ASL_CALLBACKS_HEADER_INCLUDED__
#endif // __ASL_CALLBACKS_HEADER_INCLUDED__
