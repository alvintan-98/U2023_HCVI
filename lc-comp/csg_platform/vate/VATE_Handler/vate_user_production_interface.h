#ifndef _VATE_USER_PRODUCTION_INTERFACE_HEADER_INCLUDED_

/* File: vate_user_production_interface.h

Created: December 2, 2008

Version: 

Description:

*/

// Access to CURI is provided through the Robot Interface, this is the same
// header as used on Diamond, this was chossen to keep a common approach on
// both platforms.
// This class provides access to this interface through
// the robot(). pass by reference model. 
// This class will always use pass by reference for return values.
// 

#ifdef _VATE_BRIDGE_API_MASTER_
#define VATE_BRIDGE_API extern __declspec(dllexport)
#define VATE_BRIDGE_API_CLASS __declspec(dllexport)
#else
#define VATE_BRIDGE_API extern __declspec(dllimport) 
#define VATE_BRIDGE_API_CLASS __declspec(dllimport)
#endif

// This is the only header directly included here.

#define ISG_PLATFORM_API_CLASS VATE_BRIDGE_API_CLASS
#include "laser_production_interface.h"
#include <cmos_curi_types.h>


namespace isg {
	namespace vate {
		namespace production {


			class VATE_BRIDGE_API_CLASS CRobotInterface { // : public CSCRobotInterface {
				public:
					// These are the origional CURI interface names.
					virtual bool invoke(const std::string& command) = 0;
					virtual bool invoke(const std::string& command, unsigned long site) = 0;
					virtual bool invoke(const std::string& command, const std::string& param) = 0;
					virtual bool invoke(const std::string& command, const std::string& param, unsigned long site) = 0;

					// This is the compatibility with the Diamond names.
					inline void invokeCommand(const std::string& command) {invoke(command); }
					inline void invokeCommand(const std::string& command, unsigned long site) {invoke(command, site); }
					inline void invokeCommand(const std::string& command, const std::string& param) {invoke(command, param); }
					inline void invokeCommand(const std::string& command, const std::string& param, unsigned long site) {invoke(command, param, site); }

					virtual bool set(const std::string& token, long value) = 0;
					virtual bool set(const std::string& token, long value, unsigned long site) = 0;
					virtual bool set(const std::string& token, const std::string& value) = 0;
					virtual bool set(const std::string& token, const std::string& value, unsigned long site) = 0;

					virtual const std::string& get(const std::string& token) = 0;
					virtual const std::string& get(const std::string& token, unsigned long site) = 0;
					virtual bool               get(const std::string& token, long& value) = 0;
					virtual bool               get(const std::string& token, unsigned long site, long& value) = 0;

					// This function is not declared in the Diamond list, however csc_production_share.h has a function
					// set_xy() that can use it, so we are adding it to the Robot list of available functions.
					virtual bool indexTo(long X, long Y, long site = 0) = 0;
					virtual bool indexToZ(long X, long Y, long Z, long site = 0) = 0;

					virtual bool setDeviceNumber(long value, long site) = 0;
					virtual bool getDeviceNumber(long& value, long site) = 0;

					virtual const mapInfoArray& getTestingMapCoOrdinates(void) = 0;
					virtual bool getMapCoOrdinates(long site, long &X, long &Y, long &Z) = 0;

					virtual const siteInfoArray& getSiteInfo(void) = 0; // gets matched sites

					virtual long getEquipmentSitesSupported(void) = 0;

					virtual bool isMappingEquipment(void) = 0;
					virtual bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive) = 0;

					// Used to mark a fail dut and remove the tester site from any onSite logic.
					virtual bool setSiteActiveState(long site, bool isActive) = 0;
					virtual const binInfoArray& binsCollected(void) = 0;
				};



				class VATE_BRIDGE_API_CLASS CProductionStdf { // Basic wrapper class
				public:
					class VATE_BRIDGE_API_CLASS CAtr {
					public:
						virtual const std::string& cmd_line(void) = 0;
						virtual const std::string& cmd_line(const std::string& str) = 0;
					};

					class VATE_BRIDGE_API_CLASS CPrr {
					public:
						virtual int part_id(void) = 0;
						virtual int part_id(int i) = 0;
					};

					class VATE_BRIDGE_API_CLASS CMir {
					public:
						virtual unsigned char stat_num(void) = 0;
						virtual unsigned char stat_num(unsigned char uc) = 0;

						virtual char mode_cod(void) = 0;
						virtual char mode_cod(char c) = 0;

						virtual char rtst_cod(void) = 0;
						virtual char rtst_cod(char c) = 0;

						virtual char prot_cod(void) = 0;
						virtual char prot_cod(char c) = 0;

						virtual unsigned short burn_tim(void) = 0;
						virtual unsigned short burn_tim(unsigned short us) = 0;

						virtual char cmod_cod(void) = 0;
						virtual char cmod_cod(char uc) = 0;

						virtual const std::string& lot_id(void) = 0;
						virtual const std::string& lot_id(const std::string& str) = 0;

						virtual const std::string& part_typ(void) = 0;
						virtual const std::string& part_typ(const std::string& str) = 0;

						virtual const std::string& node_nam(void) = 0;
						virtual const std::string& node_nam(const std::string& str) = 0;

						virtual const std::string& tstr_typ(void) = 0;
						virtual const std::string& tstr_typ(const std::string& str) = 0;

						virtual const std::string& job_nam(void) = 0;
						virtual const std::string& job_nam(const std::string& str) = 0;

						virtual const std::string& job_rev(void) = 0;
						virtual const std::string& job_rev(const std::string& str) = 0;

						virtual const std::string& sblot_id(void) = 0;
						virtual const std::string& sblot_id(const std::string& str) = 0;

						virtual const std::string& oper_nam(void) = 0;
						virtual const std::string& oper_nam(const std::string& str) = 0;

						virtual const std::string& exec_typ(void) = 0;
						virtual const std::string& exec_typ(const std::string& str) = 0;

						virtual const std::string& exec_ver(void) = 0;
						virtual const std::string& exec_ver(const std::string& str) = 0;

						virtual const std::string& test_cod(void) = 0;
						virtual const std::string& test_cod(const std::string& str) = 0;

						virtual const std::string& tst_temp(void) = 0;
						virtual const std::string& tst_temp(const std::string& str) = 0;

						virtual const std::string& user_txt(void) = 0;
						virtual const std::string& user_txt(const std::string& str) = 0;

						virtual const std::string& aux_file(void) = 0;
						virtual const std::string& aux_file(const std::string& str) = 0;

						virtual const std::string& pkg_typ(void) = 0;
						virtual const std::string& pkg_typ(const std::string& str) = 0;

						virtual const std::string& family_id(void) = 0;
						virtual const std::string& family_id(const std::string& str) = 0;

						virtual const std::string& date_cod(void) = 0;
						virtual const std::string& date_cod(const std::string& str) = 0;

						virtual const std::string& facil_id(void) = 0;
						virtual const std::string& facil_id(const std::string& str) = 0;

						virtual const std::string& floor_id(void) = 0;
						virtual const std::string& floor_id(const std::string& str) = 0;

						virtual const std::string& proc_id(void) = 0;
						virtual const std::string& proc_id(const std::string& str) = 0;

						virtual const std::string& oper_frq(void) = 0;
						virtual const std::string& oper_frq(const std::string& str) = 0;

						virtual const std::string& spec_nam(void) = 0;
						virtual const std::string& spec_nam(const std::string& str) = 0;

						virtual const std::string& spec_ver(void) = 0;
						virtual const std::string& spec_ver(const std::string& str) = 0;

						virtual const std::string& flow_id(void) = 0;
						virtual const std::string& flow_id(const std::string& str) = 0;

						virtual const std::string& setup_id(void) = 0;
						virtual const std::string& setup_id(const std::string& str) = 0;

						virtual const std::string& dsgn_rev(void) = 0;
						virtual const std::string& dsgn_rev(const std::string& str) = 0;

						virtual const std::string& eng_id(void) = 0;
						virtual const std::string& eng_id(const std::string& str) = 0;

						virtual const std::string& rom_cod(void) = 0;
						virtual const std::string& rom_cod(const std::string& str) = 0;

						virtual const std::string& serl_num(void) = 0;
						virtual const std::string& serl_num(const std::string& str) = 0;

						virtual const std::string& supr_nam(void) = 0;
						virtual const std::string& supr_nam(const std::string& str) = 0;
					};

					class VATE_BRIDGE_API_CLASS CMrr {
					public:
						virtual char disp_cod(void) = 0;
						virtual char disp_cod(char c) = 0;

						virtual const std::string& usr_desc(void) = 0;
						virtual const std::string& usr_desc(const std::string& str) = 0;

						virtual const std::string& exc_desc(void) = 0;
						virtual const std::string& exc_desc(const std::string& str) = 0;
					};



					class VATE_BRIDGE_API_CLASS CPcr {
					public:
						virtual unsigned long part_cnt(void) = 0;
						virtual unsigned long part_cnt(unsigned long ul) = 0;

						virtual unsigned long rtst_cnt(void) = 0;
						virtual unsigned long rtst_cnt(unsigned long ul) = 0;

						virtual unsigned long abrt_cnt(void) = 0;
						virtual unsigned long abrt_cnt(unsigned long ul) = 0;

						virtual unsigned long good_cnt(void) = 0;
						virtual unsigned long good_cnt(unsigned long ul) = 0;

						virtual unsigned long func_cnt(void) = 0;
						virtual unsigned long func_cnt(unsigned long ul) = 0;
					};

					class VATE_BRIDGE_API_CLASS CSdr {
					public:
						virtual const std::string& hand_typ(void) = 0;
						virtual const std::string& hand_typ(const std::string& str) = 0;

						virtual const std::string& hand_id(void) = 0;
						virtual const std::string& hand_id(const std::string& str) = 0;

						virtual const std::string& card_typ(void) = 0;
						virtual const std::string& card_typ(const std::string& str) = 0;

						virtual const std::string& card_id(void) = 0;
						virtual const std::string& card_id(const std::string& str) = 0;

						virtual const std::string& load_typ(void) = 0;
						virtual const std::string& load_typ(const std::string& str) = 0;

						virtual const std::string& load_id(void) = 0;
						virtual const std::string& load_id(const std::string& str) = 0;

						virtual const std::string& dib_typ(void) = 0;
						virtual const std::string& dib_typ(const std::string& str) = 0;

						virtual const std::string& dib_id(void) = 0;
						virtual const std::string& dib_id(const std::string& str) = 0;

						virtual const std::string& cabl_typ(void) = 0;
						virtual const std::string& cabl_typ(const std::string& str) = 0;

						virtual const std::string& cabl_id(void) = 0;
						virtual const std::string& cabl_id(const std::string& str) = 0;

						virtual const std::string& cont_typ(void) = 0;
						virtual const std::string& cont_typ(const std::string& str) = 0;

						virtual const std::string& cont_id(void) = 0;
						virtual const std::string& cont_id(const std::string& str) = 0;

						virtual const std::string& lasr_typ(void) = 0;
						virtual const std::string& lasr_typ(const std::string& str) = 0;

						virtual const std::string& lasr_id(void) = 0;
						virtual const std::string& lasr_id(const std::string& str) = 0;

						virtual const std::string& extr_typ(void) = 0;
						virtual const std::string& extr_typ(const std::string& str) = 0;

						virtual const std::string& extr_id(void) = 0;
						virtual const std::string& extr_id(const std::string& str) = 0;

					};

					class VATE_BRIDGE_API_CLASS CWir {
					public:
						virtual const std::string& wafer_id(void) = 0;
						virtual const std::string& wafer_id(const std::string& str) = 0;
					};


					class VATE_BRIDGE_API_CLASS CWrr {
					public:
						virtual unsigned long part_cnt(void) = 0;
						virtual unsigned long part_cnt(unsigned long ul) = 0;

						virtual unsigned long rtst_cnt(void) = 0;
						virtual unsigned long rtst_cnt(unsigned long ul) = 0;

						virtual unsigned long abrt_cnt(void) = 0;
						virtual unsigned long abrt_cnt(unsigned long ul) = 0;

						virtual unsigned long good_cnt(void) = 0;
						virtual unsigned long good_cnt(unsigned long ul) = 0;

						virtual unsigned long func_cnt(void) = 0;
						virtual unsigned long func_cnt(unsigned long ul) = 0;

						virtual const std::string& wafer_id(void) = 0;
						virtual const std::string& wafer_id(const std::string& str) = 0;

						virtual const std::string& fabwf_id(void) = 0;
						virtual const std::string& fabwf_id(const std::string& str) = 0;

						virtual const std::string& frame_id(void) = 0;
						virtual const std::string& frame_id(const std::string& str) = 0;

						virtual const std::string& mask_id(void) = 0;
						virtual const std::string& mask_id(const std::string& str) = 0;

						virtual const std::string& usr_desc(void) = 0;
						virtual const std::string& usr_desc(const std::string& str) = 0;

						virtual const std::string& exc_desc(void) = 0;
						virtual const std::string& exc_desc(const std::string& str) = 0;


					};


					class VATE_BRIDGE_API_CLASS CWcr {
					public:
						virtual float wafr_siz(void) = 0;
						virtual float wafr_siz(float f) = 0;

						virtual float die_ht(void) = 0;
						virtual float die_ht(float f) = 0;

						virtual float die_wid(void) = 0;
						virtual float die_wid(float f) = 0;

						virtual unsigned char wf_units(void) = 0;
						virtual unsigned char wf_units(unsigned char uc) = 0;

						virtual char wf_flat(void) = 0;
						virtual char wf_flat(char c) = 0;

						virtual short center_x(void) = 0;
						virtual short center_x(short s) = 0;

						virtual short center_y(void) = 0;
						virtual short center_y(short s) = 0;

						virtual char wf_pos_x(void) = 0;
						virtual char wf_pos_x(char c) = 0;

						virtual char wf_pos_y(void) = 0;
						virtual char wf_pos_y(char c) = 0;

					};



					class VATE_BRIDGE_API_CLASS CPtr {
					public:
						virtual const std::string& c_resfmt(void) = 0;
						virtual const std::string& c_resfmt(const std::string& str) = 0;

						virtual const std::string& c_llmfmt(void) = 0;
						virtual const std::string& c_llmfmt(const std::string& str) = 0;

						virtual const std::string& c_hlmfmt(void) = 0;
						virtual const std::string& c_hlmfmt(const std::string& str) = 0;
					};




				public:
					virtual CAtr& atr(void) = 0;
					virtual CPrr& prr(void) = 0;
					virtual CMir& mir(void) = 0;
					virtual CMrr& mrr(void) = 0;
					virtual CPcr& pcr(void) = 0;
					virtual CSdr& sdr(void) = 0;
					virtual CWir& wir(void) = 0;
					virtual CWrr& wrr(void) = 0;
					virtual CWcr& wcr(void) = 0;
					virtual CPtr& ptr(void) = 0;
				};




			class VATE_BRIDGE_API_CLASS CUserInterface {
			public:
				virtual CRobotInterface& robot(void) = 0;
				virtual CProductionStdf& stdf(void) = 0;

				virtual const std::string& errorStr(const std::string& e) = 0;
				virtual const std::string& errorStr(void) = 0;
				virtual long errorCode(void) = 0;
				virtual long errorCode(long e) = 0;
				// Return true on errors, false on no error or warnings.
				virtual bool error(void) = 0;
				virtual bool error(std::string& eStr, long& eL) = 0;
				virtual bool process_user_message(char headerChar, const std::string& headerInfo, const std::string& message, bool showDialog, std::ostream& os, bool haltProduction) = 0;


				virtual isg::platform_interface::production::CLaser& laser(void) = 0;


			};


		}; // End namespace production
	}; // End namespace vate
}; // End namespace isg

VATE_BRIDGE_API isg::vate::production::CUserInterface &getProduction(void);

#define _VATE_USER_PRODUCTION_INTERFACE_HEADER_INCLUDED_
#endif // _VATE_USER_PRODUCTION_INTERFACE_HEADER_INCLUDED_
