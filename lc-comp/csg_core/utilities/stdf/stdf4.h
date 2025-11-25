#ifndef _STDF4_H_INCLUDED
#define _STDF4_H_INCLUDED

/*----------------------------------------------------------------------
*  Copyright (C) 1999 Credence Systems Corporation.
*  All rights reserved.
*
*  Modified by Andrew Gilligan, 6 Sept. 1999, converted to C++ classes
*  for the kalos datalogging sub-system.
*
*  This file was converted from "stdf_extend.h"
*----------------------------------------------------------------------
*/
#include "stdf_common.h"

/*---------------------------------------------------------------------------*/
/*-----------------  STDF VERSION 4 Data Structures -------------------------*/
/*---------------------------------------------------------------------------*/


/*
*     Audit Trail Record (ATR V4)
*/

class atr4_data : private rec_header {
	Ux4         m_mod_tim        ;/* Date and time of STDF file modification */
	std::string m_cmd_line       ;/* Ptr to Command line of program string */


	void commonInit(bool setHeader = true) {
		m_mod_tim = (Ux4)time(NULL);
		m_cmd_line = "";

		if (setHeader) set_header((sizeof(Ux4) + sizeof(Ux1)), REC_TYP_ATR, REC_SUB_ATR);
	}

public:
	atr4_data() {
		commonInit();
	}

	atr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	atr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	atr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~atr4_data() {}

	Ux4 mod_tim(Ux4 t)                                { m_mod_tim = t; return m_mod_tim; }
	const std::string& cmd_line(const std::string& s) { rec_delta(m_cmd_line, s); return m_cmd_line;}

	Ux4 mod_tim(void)                                 { return m_mod_tim; }
	const std::string& cmd_line(void)                 { return m_cmd_line;}

	std::ostream& show(std::ostream& stream) {
		id("Atr");
		rec_header::show(stream);

		Ux4TimeShow(stream, m_mod_tim);
		CnShow(stream, m_cmd_line);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux4Write(stream, m_mod_tim);
		CnWrite(stream, m_cmd_line);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux4Read(stream, m_mod_tim, readLen);
		CnRead(stream, m_cmd_line, readLen);


		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, atr4_data &data) {
		return  data.show(stream);
	}
};


/*
*     Master Information Record (MIR V4)
*/

class mir4_data : private rec_header {
	Ux4         m_setup_t        ;/* Date and time of job setup */
	Ux4         m_start_t        ;/* Date and time first part tested */
	Ux1         m_stat_num       ;/* Tester station number */
	Cx1         m_mode_cod       ;/* Test mode code */
	Cx1         m_rtst_cod       ;/* Lot retest code */
	Cx1         m_prot_cod       ;/* Data protection code */
	Ux2         m_burn_tim       ;/* Burn-in time (minutes) */
	Cx1         m_cmod_cod       ;/* Command mode code */
	std::string m_lot_id         ;/* Ptr to Lot ID string */
	std::string m_part_typ       ;/* Ptr to Part type or product ID string */
	std::string m_node_nam       ;/* Ptr to Name of node that generated data string */
	std::string m_tstr_typ       ;/* Ptr to Tester type string */
	std::string m_job_nam        ;/* Ptr to Job (test program) name string */
	std::string m_job_rev        ;/* Ptr to Job (test program) revision number string */
	std::string m_sblot_id       ;/* Ptr to Sublot ID string */
	std::string m_oper_nam       ;/* Ptr to Operator name or ID at setup time string */
	std::string m_exec_typ       ;/* Ptr to Tester executive software type string */
	std::string m_exec_ver       ;/* Ptr to Tester executive software version string */
	std::string m_test_cod       ;/* Ptr to Test phase or step code string */
	std::string m_tst_temp       ;/* Ptr to Test temperature string */
	std::string m_user_txt       ;/* Ptr to Generic user text string */
	std::string m_aux_file       ;/* Ptr to Name of auxiliary data file string */
	std::string m_pkg_typ        ;/* Ptr to Package type string */
	std::string m_famly_id       ;/* Ptr to Product family ID string */
	std::string m_date_cod       ;/* Ptr to Date code string */
	std::string m_facil_id       ;/* Ptr to Test facility ID string */
	std::string m_floor_id       ;/* Ptr to Test floor ID string */
	std::string m_proc_id        ;/* Ptr to Fabrication process ID string */
	std::string m_oper_frq       ;/* Ptr to Operation frequency or step string */
	std::string m_spec_nam       ;/* Ptr to Test specification name string */
	std::string m_spec_ver       ;/* Ptr to Test specification version number string */
	std::string m_flow_id        ;/* Ptr to Test flow ID string */
	std::string m_setup_id       ;/* Ptr to Test setup ID string */
	std::string m_dsgn_rev       ;/* Ptr to Device design revision string */
	std::string m_eng_id         ;/* Ptr to Engineering lot ID string */
	std::string m_rom_cod        ;/* Ptr to ROM code ID string */
	std::string m_serl_num       ;/* Ptr to Tester serial number string */
	std::string m_supr_nam       ;/* Ptr to Supervisor name or ID string */

	void commonInit(bool setHeader = true) {
		if (setHeader) set_header(((sizeof(Ux4)*2) + sizeof(Ux1) + (sizeof(Cx1)*4) + sizeof(Ux2) + (sizeof(Ux1) *30)),
			REC_TYP_MIR, REC_SUB_MIR);

		m_setup_t = (Ux4)time(NULL);
		m_start_t = (Ux4)time(NULL);
		m_stat_num = 0;
		m_mode_cod = ' ';
		m_rtst_cod = ' ';
		m_prot_cod = ' ';
		m_burn_tim = (Ux2) -1;
		m_cmod_cod = ' ';
		m_lot_id = "";
		m_part_typ = "";
		m_node_nam = "";
		m_tstr_typ = "";
		m_job_nam = "";
		m_job_rev = "";
		m_sblot_id = "";
		m_oper_nam = "";
		m_exec_typ = "";
		m_exec_ver = "";
		m_test_cod = "";
		m_tst_temp = "";
		m_user_txt = "";
		m_aux_file = "";
		m_pkg_typ = "";
		m_famly_id = "";
		m_date_cod = "";
		m_facil_id = "";
		m_floor_id = "";
		m_proc_id = "";
		m_oper_frq = "";
		m_spec_nam = "";
		m_spec_ver = "";
		m_flow_id = "";
		m_setup_id = "";
		m_dsgn_rev = "";
		m_eng_id = "";
		m_rom_cod = "";
		m_serl_num = "";
		m_supr_nam = "";

		date_cod(m_setup_t);
	}

public:
	mir4_data() {
		commonInit();
	}

	mir4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	mir4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	mir4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~mir4_data() {}


	Ux4 setup_t(Ux4 data)  { m_setup_t = data;  return m_setup_t;  }
	Ux4 start_t(Ux4 data)  { m_start_t = data;  return m_start_t;  }
	Ux1 stat_num(Ux1 data) { m_stat_num = data; return m_stat_num; }
	Cx1 mode_cod(Cx1 data) { m_mode_cod = data; return m_mode_cod; }
	Cx1 rtst_cod(Cx1 data) { m_rtst_cod = data; return m_rtst_cod; }
	Cx1 prot_cod(Cx1 data) { m_prot_cod = data; return m_prot_cod; }
	Ux2 burn_tim(Cx1 data) { m_burn_tim = data; return m_burn_tim; }
	Cx1 cmod_cod(Cx1 data) { m_cmod_cod = data; return m_cmod_cod; }

	const std::string& job_nam(const std::string& s)  { rec_delta(m_job_nam, s);  return m_job_nam;}
	const std::string& part_typ(const std::string& s) { rec_delta(m_part_typ, s); return m_part_typ;}
	const std::string& oper_nam(const std::string& s) { rec_delta(m_oper_nam, s); return m_oper_nam;}
	const std::string& user_txt(const std::string& s) { rec_delta(m_user_txt, s); return m_user_txt;}
	const std::string& lot_id(const std::string& s)   { rec_delta(m_lot_id, s);   return m_lot_id;}
	const std::string& sblot_id(const std::string& s) { rec_delta(m_sblot_id, s); return m_sblot_id;}
	const std::string& node_nam(const std::string& s) { rec_delta(m_node_nam, s); return m_node_nam;}
	const std::string& tstr_typ(const std::string& s) { rec_delta(m_tstr_typ, s); return m_tstr_typ;}
	const std::string& job_rev(const std::string& s)  { rec_delta(m_job_rev, s);  return m_job_rev;}

	const std::string& date_cod(time_t ltime, const std::string& tFormat = "%b %d %Y %H:%M:%S") {
		char strTime[256];
		strftime(strTime, 255, tFormat.c_str(), localtime(&ltime));
		return date_cod(strTime);
	}

	const std::string& date_cod(const std::string& s) { rec_delta(m_date_cod, s); return m_date_cod;}


	const std::string& exec_typ(const std::string& s) { rec_delta(m_exec_typ, s); return m_exec_typ;}
	const std::string& exec_ver(const std::string& s) { rec_delta(m_exec_ver, s); return m_exec_ver;}
	const std::string& test_cod(const std::string& s) { rec_delta(m_test_cod, s); return m_test_cod;}
	const std::string& tst_temp(const std::string& s) { rec_delta(m_tst_temp, s); return m_tst_temp;}
	const std::string& aux_file(const std::string& s) { rec_delta(m_aux_file, s); return m_aux_file;}
	const std::string& pkg_typ(const std::string& s)  { rec_delta(m_pkg_typ, s);  return m_pkg_typ;}
	const std::string& famly_id(const std::string& s) { rec_delta(m_famly_id, s); return m_famly_id;}
	const std::string& facil_id(const std::string& s) { rec_delta(m_facil_id, s); return m_facil_id;}
	const std::string& floor_id(const std::string& s) { rec_delta(m_floor_id, s); return m_floor_id;}

	const std::string& proc_id(const std::string& s)  { rec_delta(m_proc_id, s);  return m_proc_id;}
	const std::string& oper_frq(const std::string& s) { rec_delta(m_oper_frq, s); return m_oper_frq;}
	const std::string& spec_nam(const std::string& s) { rec_delta(m_spec_nam, s); return m_spec_nam;}
	const std::string& spec_ver(const std::string& s) { rec_delta(m_spec_ver, s); return m_spec_ver;}
	const std::string& flow_id(const std::string& s)  { rec_delta(m_flow_id, s);  return m_flow_id;}
	const std::string& setup_id(const std::string& s) { rec_delta(m_setup_id, s); return m_setup_id;}
	const std::string& dsgn_rev(const std::string& s) { rec_delta(m_dsgn_rev, s); return m_dsgn_rev;}

	const std::string& eng_id(const std::string& s)   { rec_delta(m_eng_id, s);   return m_eng_id;}
	const std::string& rom_cod(const std::string& s)  { rec_delta(m_rom_cod, s);  return m_rom_cod;}
	const std::string& serl_num(const std::string& s) { rec_delta(m_serl_num, s); return m_serl_num;}
	const std::string& supr_nam(const std::string& s) { rec_delta(m_supr_nam, s); return m_supr_nam;}

	Ux4 setup_t(void)                 { return m_setup_t;  }
	Ux4 start_t(void)                 { return m_start_t;  }
	Ux1 stat_num(void)                { return m_stat_num; }
	Cx1 mode_cod(void)                { return m_mode_cod; }
	Cx1 rtst_cod(void)                { return m_rtst_cod; }
	Cx1 prot_cod(void)                { return m_prot_cod; }
	Ux2 burn_tim(void)                { return m_burn_tim; }
	Cx1 cmod_cod(void)                { return m_cmod_cod; }

	const std::string& job_nam(void)  { return m_job_nam;}
	const std::string& part_typ(void) { return m_part_typ;}
	const std::string& oper_nam(void) { return m_oper_nam;}
	const std::string& user_txt(void) { return m_user_txt;}
	const std::string& lot_id(void)   { return m_lot_id;}
	const std::string& sblot_id(void) { return m_sblot_id;}
	const std::string& node_nam(void) { return m_node_nam;}
	const std::string& tstr_typ(void) { return m_tstr_typ;}
	const std::string& job_rev(void)  { return m_job_rev;}

	const std::string& date_cod(void) { return m_date_cod;}


	const std::string& exec_typ(void) { return m_exec_typ;}
	const std::string& exec_ver(void) { return m_exec_ver;}
	const std::string& test_cod(void) { return m_test_cod;}
	const std::string& tst_temp(void) { return m_tst_temp;}
	const std::string& aux_file(void) { return m_aux_file;}
	const std::string& pkg_typ(void)  { return m_pkg_typ;}
	const std::string& famly_id(void) { return m_famly_id;}
	const std::string& facil_id(void) { return m_facil_id;}
	const std::string& floor_id(void) { return m_floor_id;}

	const std::string& proc_id(void)  { return m_proc_id;}
	const std::string& oper_frq(void) { return m_oper_frq;}
	const std::string& spec_nam(void) { return m_spec_nam;}
	const std::string& spec_ver(void) { return m_spec_ver;}
	const std::string& flow_id(void)  { return m_flow_id;}
	const std::string& setup_id(void) { return m_setup_id;}
	const std::string& dsgn_rev(void) { return m_dsgn_rev;}

	const std::string& eng_id(void)   { return m_eng_id;}
	const std::string& rom_cod(void)  { return m_rom_cod;}
	const std::string& serl_num(void) { return m_serl_num;}
	const std::string& supr_nam(void) { return m_supr_nam;}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux4Write(stream, m_setup_t);
		Ux4Write(stream, m_start_t);
		Ux1Write(stream, m_stat_num);
		Cx1Write(stream, m_mode_cod);
		Cx1Write(stream, m_rtst_cod);
		Cx1Write(stream, m_prot_cod);
		Ux2Write(stream, m_burn_tim);
		Cx1Write(stream, m_cmod_cod);
		CnWrite(stream, m_lot_id);
		CnWrite(stream, m_part_typ);
		CnWrite(stream, m_node_nam);
		CnWrite(stream, m_tstr_typ);
		CnWrite(stream, m_job_nam);
		CnWrite(stream, m_job_rev);
		CnWrite(stream, m_sblot_id);
		CnWrite(stream, m_oper_nam);
		CnWrite(stream, m_exec_typ);
		CnWrite(stream, m_exec_ver);
		CnWrite(stream, m_test_cod);
		CnWrite(stream, m_tst_temp);
		CnWrite(stream, m_user_txt);
		CnWrite(stream, m_aux_file);
		CnWrite(stream, m_pkg_typ);
		CnWrite(stream, m_famly_id);
		CnWrite(stream, m_date_cod);
		CnWrite(stream, m_facil_id);
		CnWrite(stream, m_floor_id);
		CnWrite(stream, m_proc_id);
		CnWrite(stream, m_oper_frq);
		CnWrite(stream, m_spec_nam);
		CnWrite(stream, m_spec_ver);
		CnWrite(stream, m_flow_id);
		CnWrite(stream, m_setup_id);
		CnWrite(stream, m_dsgn_rev);
		CnWrite(stream, m_eng_id);
		CnWrite(stream, m_rom_cod);
		CnWrite(stream, m_serl_num);
		CnWrite(stream, m_supr_nam);

		return stream;
	}


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Mir");


		Ux4TimeShow(stream, m_setup_t);
		Ux4TimeShow(stream, m_start_t);
		Ux1Show(stream, m_stat_num);
		Cx1Show(stream, m_mode_cod);
		Cx1Show(stream, m_rtst_cod);
		Cx1Show(stream, m_prot_cod);
		Ux2Show(stream, m_burn_tim);
		Cx1Show(stream, m_cmod_cod);

		CnShow(stream, m_lot_id);
		CnShow(stream, m_part_typ);
		CnShow(stream, m_node_nam);
		CnShow(stream, m_tstr_typ);
		CnShow(stream, m_job_nam);
		CnShow(stream, m_job_rev);
		CnShow(stream, m_sblot_id);
		CnShow(stream, m_oper_nam);
		CnShow(stream, m_exec_typ);
		CnShow(stream, m_exec_ver);
		CnShow(stream, m_test_cod);
		CnShow(stream, m_tst_temp);
		CnShow(stream, m_user_txt);
		CnShow(stream, m_aux_file);
		CnShow(stream, m_pkg_typ);
		CnShow(stream, m_famly_id);
		CnShow(stream, m_date_cod);
		CnShow(stream, m_facil_id);
		CnShow(stream, m_floor_id);
		CnShow(stream, m_proc_id);
		CnShow(stream, m_oper_frq);
		CnShow(stream, m_spec_nam);
		CnShow(stream, m_spec_ver);
		CnShow(stream, m_flow_id);
		CnShow(stream, m_setup_id);
		CnShow(stream, m_dsgn_rev);
		CnShow(stream, m_eng_id);
		CnShow(stream, m_rom_cod);
		CnShow(stream, m_serl_num);
		CnShow(stream, m_supr_nam);


		return stream;
	}
	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;
		Ux4Read(stream, m_setup_t, readLen);
		Ux4Read(stream, m_start_t, readLen);
		Ux1Read(stream, m_stat_num, readLen);
		Cx1Read(stream, m_mode_cod, readLen);
		Cx1Read(stream, m_rtst_cod, readLen);
		Cx1Read(stream, m_prot_cod, readLen);
		Ux2Read(stream, m_burn_tim, readLen);
		Cx1Read(stream, m_cmod_cod, readLen);
		CnRead(stream, m_lot_id, readLen);
		CnRead(stream, m_part_typ, readLen);
		CnRead(stream, m_node_nam, readLen);
		CnRead(stream, m_tstr_typ, readLen);
		CnRead(stream, m_job_nam, readLen);
		CnRead(stream, m_job_rev, readLen);
		CnRead(stream, m_sblot_id, readLen);
		CnRead(stream, m_oper_nam, readLen);
		CnRead(stream, m_exec_typ, readLen);
		CnRead(stream, m_exec_ver, readLen);
		CnRead(stream, m_test_cod, readLen);
		CnRead(stream, m_tst_temp, readLen);
		CnRead(stream, m_user_txt, readLen);
		CnRead(stream, m_aux_file, readLen);
		CnRead(stream, m_pkg_typ, readLen);
		CnRead(stream, m_famly_id, readLen);
		CnRead(stream, m_date_cod, readLen);
		CnRead(stream, m_facil_id, readLen);
		CnRead(stream, m_floor_id, readLen);
		CnRead(stream, m_proc_id, readLen);
		CnRead(stream, m_oper_frq, readLen);
		CnRead(stream, m_spec_nam, readLen);
		CnRead(stream, m_spec_ver, readLen);
		CnRead(stream, m_flow_id, readLen);
		CnRead(stream, m_setup_id, readLen);
		CnRead(stream, m_dsgn_rev, readLen);
		CnRead(stream, m_eng_id, readLen);
		CnRead(stream, m_rom_cod, readLen);
		CnRead(stream, m_serl_num, readLen);
		CnRead(stream, m_supr_nam, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, mir4_data &data) {
		return data.show(stream);
	}
};


/*
*     Master Results Record (MRR V4)
*/

class mrr4_data : private rec_header {

	Ux4         m_finish_t       ;/* Date and time last part tested */
	Cx1         m_disp_cod       ;/* Lot disposition code */
	std::string m_usr_desc       ;/* Ptr to Lot description supplied by user string */
	std::string m_exc_desc       ;/* Ptr to Lot description supplied by exec string */

	void commonInit(bool setHeader = true) {
		m_finish_t = (Ux4)time(NULL);
		m_disp_cod = ' ';
		m_usr_desc = "";
		m_exc_desc = "";

		if (setHeader) set_header((sizeof(Ux4) + (sizeof(Cx1)*3)), REC_TYP_MRR, REC_SUB_MRR);
	}

public:
	mrr4_data() {
		commonInit();
	}

	mrr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	mrr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	mrr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~mrr4_data() {}

	Ux4                finish_t(Ux4 t)                {m_finish_t = t; return m_finish_t; }
	Cx1                disp_cod(Cx1 c)                {m_disp_cod = c; return m_disp_cod; }
	const std::string& usr_desc(const std::string& s) {rec_delta(m_usr_desc, s); return m_usr_desc; }
	const std::string& exc_desc(const std::string& s) {rec_delta(m_exc_desc, s); return m_exc_desc; }

	Ux4                finish_t(void)                 { return m_finish_t; }
	Cx1                disp_cod(void)                 { return m_disp_cod; }
	const std::string& usr_desc(void)                 { return m_usr_desc; }
	const std::string& exc_desc(void)                 { return m_exc_desc; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Mrr");
		std::string strBuf("");

		Ux4TimeShow(stream, m_finish_t);
		Cx1Show(stream, m_disp_cod);
		CnShow(stream, m_usr_desc);
		CnShow(stream, m_exc_desc);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux4Write(stream, m_finish_t);
		Cx1Write(stream, m_disp_cod);
		CnWrite(stream, m_usr_desc);
		CnWrite(stream, m_exc_desc);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux4Read(stream, m_finish_t, readLen);
		Cx1Read(stream, m_disp_cod, readLen);
		CnRead(stream, m_usr_desc, readLen);
		CnRead(stream, m_exc_desc, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, mrr4_data &data) {
		return data.show(stream);
	}
};


/*
*     Part Count Record (PCR V4)
*/

class pcr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Ux4         m_part_cnt       ;/* Number of parts tested */
	Ux4         m_rtst_cnt       ;/* Number of parts retested */
	Ux4         m_abrt_cnt       ;/* Number of aborts during testing */
	Ux4         m_good_cnt       ;/* Number of good (passed) parts tested */
	Ux4         m_func_cnt       ;/* Number of functional parts tested */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_num = 1;
		m_part_cnt = 0;
		m_rtst_cnt = (Ux4) -1;
		m_abrt_cnt = (Ux4) -1;
		m_good_cnt = (Ux4) -1;
		m_func_cnt = (Ux4) -1;

		if(setHeader) set_header(((sizeof(Ux4)*5) + (sizeof(Ux1)*2)), REC_TYP_PCR, REC_SUB_PCR);
	}

public:
	pcr4_data() {
		commonInit();
	}

	pcr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	pcr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	pcr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~pcr4_data() {}

	void inc(bool good = false, bool func = false, bool rtst = false, bool abrt = false) {
		m_part_cnt++;
		if (good) { if (((Ux4) -1) == m_good_cnt) m_good_cnt = 1; else m_good_cnt++; }
		if (func) { if (((Ux4) -1) == m_func_cnt) m_func_cnt = 1; else m_func_cnt++; }
		if (rtst) { if (((Ux4) -1) == m_rtst_cnt) m_rtst_cnt = 1; else m_rtst_cnt++; }
		if (abrt) { if (((Ux4) -1) == m_abrt_cnt) m_abrt_cnt = 1; else m_abrt_cnt++; }
	}

	Ux1 head_num(Ux1 h) { m_head_num = h; return m_head_num; }
	Ux1 site_num(Ux1 s) { m_site_num = s; return m_site_num; }
	Ux4 part_cnt(Ux4 c) { m_part_cnt = c; return m_part_cnt; }
	Ux4 rtst_cnt(Ux4 c) { m_rtst_cnt = c; return m_rtst_cnt; }
	Ux4 abrt_cnt(Ux4 c) { m_abrt_cnt = c; return m_abrt_cnt; }
	Ux4 good_cnt(Ux4 c) { m_good_cnt = c; return m_good_cnt; }
	Ux4 func_cnt(Ux4 c) { m_func_cnt = c; return m_func_cnt; }

	Ux1 head_num(void) { return m_head_num; }
	Ux1 site_num(void) { return m_site_num; }
	Ux4 part_cnt(void) { return m_part_cnt; }
	Ux4 rtst_cnt(void) { return m_rtst_cnt; }
	Ux4 abrt_cnt(void) { return m_abrt_cnt; }
	Ux4 good_cnt(void) { return m_good_cnt; }
	Ux4 func_cnt(void) { return m_func_cnt; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Pcr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Ux4Show(stream, m_part_cnt);
		Ux4Show(stream, m_rtst_cnt);
		Ux4Show(stream, m_abrt_cnt);
		Ux4Show(stream, m_good_cnt);
		Ux4Show(stream, m_func_cnt);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Ux4Write(stream, m_part_cnt);
		Ux4Write(stream, m_rtst_cnt);
		Ux4Write(stream, m_abrt_cnt);
		Ux4Write(stream, m_good_cnt);
		Ux4Write(stream, m_func_cnt);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Ux4Read(stream, m_part_cnt, readLen);
		Ux4Read(stream, m_rtst_cnt, readLen);
		Ux4Read(stream, m_abrt_cnt, readLen);
		Ux4Read(stream, m_good_cnt, readLen);
		Ux4Read(stream, m_func_cnt, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, pcr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Hardware Bin Record (HBR V4)
*/

class hbr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Ux2         m_hbin_num       ;/* Hardware bin number */
	Ux4         m_hbin_cnt       ;/* Number of parts in bin */
	Cx1         m_hbin_pf        ;/* Pass/fail indication */
	std::string m_hbin_nam       ;/* Ptr to Name of hardware bin string */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_num = 1;
		m_hbin_num = 0;
		m_hbin_cnt = 0;
		m_hbin_pf = ' ';
		m_hbin_nam = "";
		if(setHeader) set_header(
			((sizeof(Ux1)*2) + sizeof(Ux2) + sizeof(Ux4) + (sizeof(Cx1)*2)),
			REC_TYP_HBR, REC_SUB_HBR);
	}

public:
	hbr4_data() {
		commonInit();
	}

	hbr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	hbr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	hbr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~hbr4_data() {}

	void inc(void) { m_hbin_cnt++; }

	Ux1                head_num(Ux1 h)                { m_head_num = h; return m_head_num; }
	Ux1                site_num(Ux1 s)                { m_site_num = s; return m_site_num; }
	Ux2                hbin_num(Ux2 c)                { m_hbin_num = c; return m_hbin_num; }
	Ux4                hbin_cnt(Ux4 c)                { m_hbin_cnt = c; return m_hbin_cnt; }
	Cx1                hbin_pf(Cx1 c)                 { m_hbin_pf = c; return m_hbin_pf; }
	const std::string& hbin_nam(const std::string& s) { rec_delta(m_hbin_nam, s); return m_hbin_nam; }

	Ux1                head_num(void)                 { return m_head_num; }
	Ux1                site_num(void)                 { return m_site_num; }
	Ux2                hbin_num(void)                 { return m_hbin_num; }
	Ux4                hbin_cnt(void)                 { return m_hbin_cnt; }
	Cx1                hbin_pf(void)                  { return m_hbin_pf; }
	const std::string& hbin_nam(void)                 { return m_hbin_nam; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Hbr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Ux2Show(stream, m_hbin_num);
		Ux4Show(stream, m_hbin_cnt);
		Cx1Show(stream, m_hbin_pf);
		CnShow(stream, m_hbin_nam);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Ux2Write(stream, m_hbin_num);
		Ux4Write(stream, m_hbin_cnt);
		Cx1Write(stream, m_hbin_pf);
		CnWrite(stream, m_hbin_nam);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Ux2Read(stream, m_hbin_num, readLen);
		Ux4Read(stream, m_hbin_cnt, readLen);
		Cx1Read(stream, m_hbin_pf, readLen);
		CnRead(stream, m_hbin_nam, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, hbr4_data &data) {
		return data.show(stream);
	}

	int operator+(int i)         {m_hbin_cnt+=i; return m_hbin_cnt;}
	int operator+(hbr4_data &p)  {m_hbin_cnt+=p.m_hbin_cnt; return m_hbin_cnt;}

	int operator=(int i)         {m_hbin_cnt=i; return m_hbin_cnt;}
	int operator=(hbr4_data &p)  {m_hbin_cnt=p.m_hbin_cnt; return m_hbin_cnt;}

	int operator+=(int i)        {m_hbin_cnt+=i; return m_hbin_cnt;}
	int operator+=(hbr4_data &p) {m_hbin_cnt+=p.m_hbin_cnt; return m_hbin_cnt;}

	int operator++(int x)        {m_hbin_cnt++; return m_hbin_cnt;}
	int operator++()             {int t=m_hbin_cnt; m_hbin_cnt++; return t;}
};


/*
*     Software Bin Record (SBR V4)
*/

class sbr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Ux2         m_sbin_num       ;/* Hardware bin number */
	Ux4         m_sbin_cnt       ;/* Number of parts in bin */
	Cx1         m_sbin_pf        ;/* Pass/fail indication */
	std::string m_sbin_nam       ;/* Ptr to Name of hardware bin string */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_num = 1;
		m_sbin_num = 0;
		m_sbin_cnt = 0;
		m_sbin_pf = ' ';
		m_sbin_nam = "";
		if(setHeader) set_header(
			((sizeof(Ux1)*2) + sizeof(Ux2) + sizeof(Ux4) + (sizeof(Cx1)*2)),
			REC_TYP_SBR, REC_SUB_SBR);
	}

public:
	sbr4_data() {
		commonInit();
	}

	sbr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	sbr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	sbr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~sbr4_data() {}

	void inc(void) { m_sbin_cnt++; }

	Ux1                head_num(Ux1 h)                { m_head_num = h; return m_head_num; }
	Ux1                site_num(Ux1 s)                { m_site_num = s; return m_site_num; }
	Ux2                sbin_num(Ux2 c)                { m_sbin_num = c; return m_sbin_num; }
	Ux4                sbin_cnt(Ux4 c)                { m_sbin_cnt = c; return m_sbin_cnt; }
	Cx1                sbin_pf(Cx1 c)                 { m_sbin_pf = c; return m_sbin_pf; }
	const std::string& sbin_nam(const std::string& s) { rec_delta(m_sbin_nam, s); return m_sbin_nam; }

	Ux1                head_num(void)                 { return m_head_num; }
	Ux1                site_num(void)                 { return m_site_num; }
	Ux2                sbin_num(void)                 { return m_sbin_num; }
	Ux4                sbin_cnt(void)                 { return m_sbin_cnt; }
	Cx1                sbin_pf(void)                  { return m_sbin_pf; }
	const std::string& sbin_nam(void)                 { return m_sbin_nam; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Sbr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Ux2Show(stream, m_sbin_num);
		Ux4Show(stream, m_sbin_cnt);
		Cx1Show(stream, m_sbin_pf);
		CnShow(stream, m_sbin_nam);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Ux2Write(stream, m_sbin_num);
		Ux4Write(stream, m_sbin_cnt);
		Cx1Write(stream, m_sbin_pf);
		CnWrite(stream, m_sbin_nam);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Ux2Read(stream, m_sbin_num, readLen);
		Ux4Read(stream, m_sbin_cnt, readLen);
		Cx1Read(stream, m_sbin_pf, readLen);
		CnRead(stream, m_sbin_nam, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, sbr4_data &data) {
		return data.show(stream);
	}

	int operator+(int i)         {m_sbin_cnt+=i; return m_sbin_cnt;}
	int operator+(sbr4_data &p)  {m_sbin_cnt+=p.m_sbin_cnt; return m_sbin_cnt;}

	int operator=(int i)         {m_sbin_cnt=i; return m_sbin_cnt;}
	int operator=(sbr4_data &p)  {m_sbin_cnt=p.m_sbin_cnt; return m_sbin_cnt;}

	int operator+=(int i)        {m_sbin_cnt+=i; return m_sbin_cnt;}
	int operator+=(sbr4_data &p) {m_sbin_cnt+=p.m_sbin_cnt; return m_sbin_cnt;}

	int operator++(int x)        {m_sbin_cnt++; return m_sbin_cnt;}
	int operator++()             {int t=m_sbin_cnt; m_sbin_cnt++; return t;}
};

/*
*     Pin Map Record (PMR V4)
*/

class pmr4_data : private rec_header {

	Ux2         m_pmr_indx       ;/* Unique index associated with pin */
	Ux2         m_chan_typ       ;/* Channel type */
	std::string m_chan_nam       ;/* Ptr to Channel name string */
	std::string m_phy_nam        ;/* Ptr to Physical name of pin string */
	std::string m_log_nam        ;/* Ptr to Logical name of pin string */
	Ux1         m_head_num       ;/* Head number associated with channel */
	Ux1         m_site_num       ;/* Site number associated with channel */

	void commonInit(bool setHeader = true) {
		m_pmr_indx  = 0;
		m_chan_typ = 0;
		m_chan_nam = "";
		m_phy_nam = "";
		m_log_nam = "";
		m_head_num = 1;
		m_site_num = 1;

		if(setHeader) set_header(
			((sizeof(Ux2)*2) + (sizeof(Ux1)*3) + (sizeof(Ux1)*2)), 
			REC_TYP_PMR, REC_SUB_PMR);
	}
public:

	pmr4_data() {
		commonInit();
	}

	pmr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	pmr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	pmr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~pmr4_data() {}

	Ux2               pmr_indx(Ux2 i)                { m_pmr_indx = i; return m_pmr_indx; }
	Ux2               chan_typ(Ux2 c)                { m_chan_typ = c; return m_chan_typ; }
	const std::string chan_nam(const std::string& s) { rec_delta(m_chan_nam, s); return m_chan_nam; }
	const std::string phy_nam(const std::string& s)  { rec_delta(m_phy_nam, s); return m_phy_nam; }
	const std::string log_nam(const std::string& s)  { rec_delta(m_log_nam, s); return m_log_nam; }
	Ux1               head_num(Ux1 h)                { m_head_num = h; return m_head_num; }
	Ux1               site_num(Ux1 s)                { m_site_num = s; return m_site_num; }

	Ux2               pmr_indx(void)                 { return m_pmr_indx; }
	Ux2               chan_typ(void)                 { return m_chan_typ; }
	const std::string chan_nam(void)                 { return m_chan_nam; }
	const std::string phy_nam(void)                  { return m_phy_nam; }
	const std::string log_nam(void)                  { return m_log_nam; }
	Ux1               head_num(void)                 { return m_head_num; }
	Ux1               site_num(void)                 { return m_site_num; }


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Pmr");

		Ux2Show(stream, m_pmr_indx);
		Ux2Show(stream, m_chan_typ);

		CnShow(stream, m_chan_nam);
		CnShow(stream, m_phy_nam);
		CnShow(stream, m_log_nam);

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux2Write(stream, m_pmr_indx);
		Ux2Write(stream, m_chan_typ);

		CnWrite(stream, m_chan_nam);
		CnWrite(stream, m_phy_nam);
		CnWrite(stream, m_log_nam);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux2Read(stream, m_pmr_indx, readLen);
		Ux2Read(stream, m_chan_typ, readLen);

		CnRead(stream, m_chan_nam, readLen);
		CnRead(stream, m_phy_nam, readLen);
		CnRead(stream, m_log_nam, readLen);

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);

		return stream;
	}



	friend std::ostream &operator<<(std::ostream &stream, pmr4_data &data) {
		return data.show(stream);
	}
};


/*
*     Pin Group Record (PGR V4)
*/

class pgr4_data : private rec_header {

	Ux2              m_grp_indx       ;/* Unique index associated with pin group */
	std::string      m_grp_nam        ;/* Ptr to Name of pin group string */
	std::vector<Ux2> m_pmr_indx       ;/* Ptr to Array of indices for pins in the group array */

	void commonInit(bool setHeader = true) {
		m_grp_indx = 0;
		m_grp_nam = "";
		try { m_pmr_indx.clear(); } catch (...) {}

		if (setHeader) set_header(5, REC_TYP_PGR, REC_SUB_PGR);
	}

public:
	pgr4_data() {
		commonInit();
	}

	pgr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	pgr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	pgr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~pgr4_data() {}

	Ux2                     grp_indx(void) { return m_grp_indx; }
	std::string             grp_nam(void) { return m_grp_nam; }
	const std::vector<Ux2>& pmr_indx(void) { return m_pmr_indx; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Pgr");

		Ux2Show(stream, m_grp_indx);
		CnShow(stream, m_grp_nam);
		Ux2VecShow(stream, m_pmr_indx);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux2Write(stream, m_grp_indx);
		CnWrite(stream, m_grp_nam);
		Ux2VecWrite(stream, m_pmr_indx);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux2Read(stream, m_grp_indx, readLen);
		CnRead(stream, m_grp_nam, readLen);
		Ux2VecRead(stream, m_pmr_indx, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, pgr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Pin List Record (PLR V4)
*/

class plr4_data : private rec_header {

	Ux2                      m_grp_cnt        ;/* Count of pin groups */
	std::vector<Ux2>         m_grp_indx       ;/* Ptr to Array of pin group indices array */
	std::vector<Ux2>         m_grp_mode       ;/* Ptr to Operating mode of pin group array */
	std::vector<Ux1>         m_grp_radx       ;/* Ptr to Display radix of pin group array */
	std::vector<std::string> m_pgm_char       ;/* Ptr to Program state encoding Characters (Right) string */
	std::vector<std::string> m_rtn_char       ;/* Ptr to Return state encoding Characters  (Right) string */
	std::vector<std::string> m_pgm_chal       ;/* Ptr to Program state encoding Characters (Left) string */
	std::vector<std::string> m_rtn_chal       ;/* Ptr to Return state encoding Characters  (Left) string */

	void commonInit(bool setHeader = true) {

		m_grp_cnt = 0;
		try { m_grp_indx.clear(); } catch (...) {}
		try { m_grp_mode.clear(); } catch (...) {}
		try { m_grp_radx.clear(); } catch (...) {}

		try { m_pgm_char.clear(); } catch (...) {}
		try { m_rtn_char.clear(); } catch (...) {}
		try { m_pgm_chal.clear(); } catch (...) {}
		try { m_rtn_chal.clear(); } catch (...) {}

		if (setHeader) set_header(11, REC_TYP_PLR, REC_SUB_PLR);
	}

public:
	plr4_data() {
		commonInit();
	}

	plr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	plr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	plr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~plr4_data() {}

	Ux2                             grp_cnt(void)  { return m_grp_cnt; }
	const std::vector<Ux2>&         grp_indx(void) { return m_grp_indx; }
	const std::vector<Ux2>&         grp_mode(void) { return m_grp_mode; }
	const std::vector<Ux1>&         grp_radx(void) { return m_grp_radx; }
	const std::vector<std::string>& pgm_char(void) { return m_pgm_char; }
	const std::vector<std::string>& rtn_char(void) { return m_rtn_char; }
	const std::vector<std::string>& pgm_chal(void) { return m_pgm_chal; }
	const std::vector<std::string>& rtn_chal(void) { return m_rtn_chal; }


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Plr");

		Ux2Show(stream, m_grp_cnt);

		Ux2VecShow(stream, m_grp_indx);
		Ux2VecShow(stream, m_grp_mode);
		Ux1VecShow(stream, m_grp_radx);

		CnVecShow(stream, m_pgm_char);
		CnVecShow(stream, m_rtn_char);
		CnVecShow(stream, m_pgm_chal);
		CnVecShow(stream, m_rtn_chal);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux2Write(stream, m_grp_cnt);

		Ux2VecWrite(stream, m_grp_indx);
		Ux2VecWrite(stream, m_grp_mode);
		Ux1VecWrite(stream, m_grp_radx);

		CnVecWrite(stream, m_pgm_char);
		CnVecWrite(stream, m_rtn_char);
		CnVecWrite(stream, m_pgm_chal);
		CnVecWrite(stream, m_rtn_chal);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux2Read(stream, m_grp_cnt, readLen);

		Ux2VecRead(stream, m_grp_cnt, m_grp_indx, readLen);
		Ux2VecRead(stream, m_grp_cnt, m_grp_mode, readLen);
		Ux1VecRead(stream, m_grp_cnt, m_grp_radx, readLen);

		CnVecRead(stream, m_grp_cnt, m_pgm_char, readLen);
		CnVecRead(stream, m_grp_cnt, m_rtn_char, readLen);
		CnVecRead(stream, m_grp_cnt, m_pgm_chal, readLen);
		CnVecRead(stream, m_grp_cnt, m_rtn_chal, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, plr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Retest Data Record (RDR V4)
*/
class rdr4_data : private rec_header {

	Ux2              m_num_bins     ;/* Number of bins being retested */
	std::vector<Ux2> m_rtst_bin     ;/* Ptr to Array of retest bin numbers array */

	void commonInit(bool setHeader = true) {

		m_num_bins = 0;
		try { m_rtst_bin.clear(); } catch (...) {}

		if (setHeader) set_header(2, REC_TYP_RDR, REC_SUB_RDR);
	}


public:
	rdr4_data() {
		commonInit();
	}

	rdr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	rdr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	rdr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~rdr4_data() {}

	Ux2                     num_bins(void) { return m_num_bins; }
    const std::vector<Ux2>& rtst_bin(void) { return m_rtst_bin; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Rdr");

		Ux2Show(stream, m_num_bins);
		Ux2VecShow(stream, m_rtst_bin);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux2Write(stream, m_num_bins);
		Ux2VecWrite(stream, m_rtst_bin);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux2Read(stream, m_num_bins, readLen);
		Ux2VecRead(stream, m_rtst_bin, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, rdr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Site Description Record (SDR V4)
*/

class sdr4_data : private rec_header {

	Ux1              m_head_num       ;/* Test head number */
	Ux1              m_site_grp       ;/* Site group number */
	Ux1              m_site_cnt       ;
	std::vector<Ux1> m_site_num       ;/* Ptr to Array of test site numbers array */
	std::string      m_hand_typ       ;/* Ptr to Handler or prober type string */
	std::string      m_hand_id        ;/* Ptr to Handler or prober ID string */
	std::string      m_card_typ       ;/* Ptr to Probe card type string */
	std::string      m_card_id        ;/* Ptr to Probe card ID string */
	std::string      m_load_typ       ;/* Ptr to Load board type string */
	std::string      m_load_id        ;/* Ptr to Load board ID string */
	std::string      m_dib_typ        ;/* Ptr to DIB board type string */
	std::string      m_dib_id         ;/* Ptr to DIB board ID string */
	std::string      m_cabl_typ       ;
	std::string      m_cabl_id        ;
	std::string      m_cont_typ       ;
	std::string      m_cont_id        ;
	std::string      m_lasr_typ       ;
	std::string      m_lasr_id        ;
	std::string      m_extr_typ       ;
	std::string      m_extr_id        ;

	void commonInit(bool setHeader = true) {
		m_head_num = 0;
		m_site_grp = 0;
		m_site_cnt = 0;
		try { m_site_num.clear(); } catch (...) {}
		m_hand_typ = "";
		m_hand_id = "";
		m_card_typ  = "";
		m_card_id = "";
		m_load_typ = "";
		m_load_id = "";
		m_dib_typ = "";
		m_dib_id = "";
		m_cabl_typ = "";
		m_cabl_id = "";
		m_cont_typ = "";
		m_cont_id = "";
		m_lasr_typ = "";
		m_lasr_id = "";
		m_extr_typ = "";
		m_extr_id = "";

		if (setHeader) set_header(19, REC_TYP_SDR, REC_SUB_SDR);
	}


public:
	sdr4_data() {
		commonInit();
	}

	sdr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	sdr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	sdr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~sdr4_data() {}

	Ux1                     head_num(void) { return m_head_num; }
	Ux1                     site_grp(void) { return m_site_grp; }
	Ux1                     site_cnt(void) { return m_site_cnt; }
	const std::vector<Ux1>& site_num(void) { return m_site_num; }
	const std::string&      hand_typ(void) { return m_hand_typ; }
	const std::string&      hand_id(void) { return m_hand_id; }
	const std::string&      card_typ(void) { return m_card_typ; }
	const std::string&      card_id(void) { return m_card_id; }
	const std::string&      load_typ(void) { return m_load_typ; }
	const std::string&      load_id(void) { return m_load_id; }
	const std::string&      dib_typ(void) { return m_dib_typ; }
	const std::string&      dib_id(void) { return m_dib_id; }
	const std::string&      cabl_typ(void) { return m_cabl_typ; }
	const std::string&      cabl_id(void) { return m_cabl_id; }
	const std::string&      cont_typ(void) { return m_cont_typ; }
	const std::string&      cont_id(void) { return m_cont_id; }
	const std::string&      lasr_typ(void) { return m_lasr_typ; }
	const std::string&      lasr_id(void) { return m_lasr_id; }
	const std::string&      extr_typ(void) { return m_extr_typ; }
	const std::string&      extr_id(void) { return m_extr_id; }


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Sdr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_grp);
		Ux1Show(stream, m_site_cnt);
		Ux1VecShow(stream, m_site_num);
		CnShow(stream, m_hand_typ);
		CnShow(stream, m_hand_id);
		CnShow(stream, m_card_typ);
		CnShow(stream, m_card_id);
		CnShow(stream, m_load_typ);
		CnShow(stream, m_load_id);
		CnShow(stream, m_dib_typ);
		CnShow(stream, m_dib_id);
		CnShow(stream, m_cabl_typ);
		CnShow(stream, m_cabl_id);
		CnShow(stream, m_cont_typ);
		CnShow(stream, m_cont_id);
		CnShow(stream, m_lasr_typ);
		CnShow(stream, m_lasr_id);
		CnShow(stream, m_extr_typ);
		CnShow(stream, m_extr_id);



		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_grp);
		Ux1Write(stream, m_site_cnt);
		Ux1VecWrite(stream, m_site_num);
		CnWrite(stream, m_hand_typ);
		CnWrite(stream, m_hand_id);
		CnWrite(stream, m_card_typ);
		CnWrite(stream, m_card_id);
		CnWrite(stream, m_load_typ);
		CnWrite(stream, m_load_id);
		CnWrite(stream, m_dib_typ);
		CnWrite(stream, m_dib_id);
		CnWrite(stream, m_cabl_typ);
		CnWrite(stream, m_cabl_id);
		CnWrite(stream, m_cont_typ);
		CnWrite(stream, m_cont_id);
		CnWrite(stream, m_lasr_typ);
		CnWrite(stream, m_lasr_id);
		CnWrite(stream, m_extr_typ);
		CnWrite(stream, m_extr_id);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_grp, readLen);
		Ux1Read(stream, m_site_cnt, readLen);
		Ux1VecRead(stream, m_site_cnt, m_site_num, readLen);
		CnRead(stream, m_hand_typ, readLen);
		CnRead(stream, m_hand_id, readLen);
		CnRead(stream, m_card_typ, readLen);
		CnRead(stream, m_card_id, readLen);
		CnRead(stream, m_load_typ, readLen);
		CnRead(stream, m_load_id, readLen);
		CnRead(stream, m_dib_typ, readLen);
		CnRead(stream, m_dib_id, readLen);
		CnRead(stream, m_cabl_typ, readLen);
		CnRead(stream, m_cabl_id, readLen);
		CnRead(stream, m_cont_typ, readLen);
		CnRead(stream, m_cont_id, readLen);
		CnRead(stream, m_lasr_typ, readLen);
		CnRead(stream, m_lasr_id, readLen);
		CnRead(stream, m_extr_typ, readLen);
		CnRead(stream, m_extr_id, readLen);


		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, sdr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Wafer Information Record (WIR V4)
*/

class wir4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_grp       ;/* Site group number */
	Ux4         m_start_t        ;/* Date and time first part tested */
	std::string m_wafer_id       ;/* Ptr to Wafer ID string */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_grp = 255;
		m_start_t = 0;
		m_wafer_id = "";

		if(setHeader) set_header((sizeof(Ux4) + (sizeof(Ux1)*3)),
			REC_TYP_WIR, REC_SUB_WIR);
	}

public:

	wir4_data() {
		commonInit();
	}

	wir4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	wir4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	wir4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~wir4_data() {}

	Ux1                head_num(Ux1 h)                  { m_head_num = h; return m_head_num; }
	Ux1                site_grp(Ux1 s)                  { m_site_grp = s; return m_site_grp; }
	Ux4                start_t(Ux4 t)                   { m_start_t = t; return  m_start_t; }
	const std::string& wafer_id(const std::string& id)  { rec_delta(m_wafer_id, id); return m_wafer_id; }

	Ux1                head_num(void)                   { return m_head_num; }
	Ux1                site_grp(void)                   { return m_site_grp; }
	Ux4                start_t(void)                    { return  m_start_t; }
	const std::string& wafer_id(void)                   { return m_wafer_id; }


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Wir");
		std::string strBuf("");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_grp);
		Ux4TimeShow(stream, m_start_t);
		CnShow(stream, m_wafer_id);
		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_grp);
		Ux4Write(stream, m_start_t);
		CnWrite(stream, m_wafer_id);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_grp, readLen);
		Ux4Read(stream, m_start_t, readLen);
		CnRead(stream, m_wafer_id, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, wir4_data &data) {
		return data.show(stream);
	}
};


/*
*     Wafer Results Record (WRR V4)
*/

class wrr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_grp       ;/* Site group number */
	Ux4         m_finish_t       ;/* Date and time last part tested */
	Ux4         m_part_cnt       ;/* Number of parts tested */
	Ux4         m_rtst_cnt       ;/* Number of parts retested */
	Ux4         m_abrt_cnt       ;/* Number of aborts during testing */
	Ux4         m_good_cnt       ;/* Number of good (passed) parts */
	Ux4         m_func_cnt       ;/* Number of functional parts tested */
	std::string m_wafer_id       ;/* Ptr to Wafer ID string */
	std::string m_fabwf_id       ;/* Ptr to Fab wafer ID string */
	std::string m_frame_id       ;/* Ptr to Wafer frame ID string */
	std::string m_mask_id        ;/* Ptr to Wafer mask ID string */
	std::string m_usr_desc       ;/* Ptr to Wafer description supplied by user string */
	std::string m_exc_desc       ;/* Ptr to Wafer description supplied by exec string */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_grp = 1;
		m_finish_t = (Ux4) time(NULL);
		m_part_cnt = 0;
		m_rtst_cnt = (Ux4) -1;
		m_abrt_cnt = (Ux4) -1;
		m_good_cnt = (Ux4) -1;
		m_func_cnt = (Ux4) -1;
		m_wafer_id = "";
		m_fabwf_id = "";
		m_frame_id = "";
		m_mask_id  = "";
		m_usr_desc = "";
		m_exc_desc = "";

		if (setHeader) set_header(32, REC_TYP_WRR, REC_SUB_WRR);
	}


public:
	wrr4_data() {
		commonInit();
	}

	wrr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	wrr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	wrr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~wrr4_data() {}

	Ux1                head_num(void) { return m_head_num; }
	Ux1                site_grp(void) { return m_site_grp; }
	Ux4                finish_t(void) { return m_finish_t; }
	Ux4                part_cnt(void) { return m_part_cnt; }
	Ux4                rtst_cnt(void) { return m_rtst_cnt; }
	Ux4                abrt_cnt(void) { return m_abrt_cnt; }
	Ux4                good_cnt(void) { return m_good_cnt; }
	Ux4                func_cnt(void) { return m_func_cnt; }
	const std::string& wafer_id(void) { return m_wafer_id; }
	const std::string& fabwf_id(void) { return m_fabwf_id; }
	const std::string& frame_id(void) { return m_frame_id; }
	const std::string& mask_id(void) { return m_mask_id; }
	const std::string& usr_desc(void) { return m_usr_desc; }
	const std::string& exc_desc(void) { return m_exc_desc; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Wrr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_grp);
		Ux4TimeShow(stream, m_finish_t);
		Ux4Show(stream, m_part_cnt);
		Ux4Show(stream, m_rtst_cnt);
		Ux4Show(stream, m_abrt_cnt);
		Ux4Show(stream, m_good_cnt);
		Ux4Show(stream, m_func_cnt);
		CnShow(stream, m_wafer_id);
		CnShow(stream, m_fabwf_id);
		CnShow(stream, m_frame_id);
		CnShow(stream, m_mask_id);
		CnShow(stream, m_usr_desc);
		CnShow(stream, m_exc_desc);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_grp);
		Ux4Write(stream, m_finish_t);
		Ux4Write(stream, m_part_cnt);
		Ux4Write(stream, m_rtst_cnt);
		Ux4Write(stream, m_abrt_cnt);
		Ux4Write(stream, m_good_cnt);
		Ux4Write(stream, m_func_cnt);
		CnWrite(stream, m_wafer_id);
		CnWrite(stream, m_fabwf_id);
		CnWrite(stream, m_frame_id);
		CnWrite(stream, m_mask_id);
		CnWrite(stream, m_usr_desc);
		CnWrite(stream, m_exc_desc);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_grp, readLen);
		Ux4Read(stream, m_finish_t, readLen);
		Ux4Read(stream, m_part_cnt, readLen);
		Ux4Read(stream, m_rtst_cnt, readLen);
		Ux4Read(stream, m_abrt_cnt, readLen);
		Ux4Read(stream, m_good_cnt, readLen);
		Ux4Read(stream, m_func_cnt, readLen);
		CnRead(stream, m_wafer_id, readLen);
		CnRead(stream, m_fabwf_id, readLen);
		CnRead(stream, m_frame_id, readLen);
		CnRead(stream, m_mask_id, readLen);
		CnRead(stream, m_usr_desc, readLen);
		CnRead(stream, m_exc_desc, readLen);


		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, wrr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Wafer Configuration Record (WCR V4)
*/

class wcr4_data : private rec_header {

	Rx4         m_wafr_siz       ;/* Diameter of wafer in wf_units */
	Rx4         m_die_ht         ;/* Height of die in wf_units */
	Rx4         m_die_wid        ;/* Width of die in wf_units */
	Ux1         m_wf_units       ;/* Units for wafer and die dimensions */
	Cx1         m_wf_flat        ;/* Orientation of wafer flat */
	Ix2         m_center_x       ;/* X coordinate of center die on wafer */
	Ix2         m_center_y       ;/* Y coordinate of center die on wafer */
	Cx1         m_pos_x          ;/* Positive X direction of wafer */
	Cx1         m_pos_y          ;/* Positive Y direction of wafer */

	void commonInit(bool setHeader = true) {
		memset((void *)&m_wafr_siz, 0, sizeof(Rx4));
		memset((void *)&m_die_ht, 0, sizeof(Rx4));
		memset((void *)&m_die_wid, 0, sizeof(Rx4));
		m_wf_units = 0;
		m_wf_flat = ' ';
		m_center_x = -32768;
		m_center_y = -32768;
		m_pos_x = ' ';
		m_pos_y = ' ';

		if(setHeader) set_header(
			((sizeof(Rx4)*3) + sizeof(Ux1) + (sizeof(Ix2)*2) + (sizeof(Cx1)*3))
			, REC_TYP_WCR, REC_SUB_WCR);
	}

public:
	wcr4_data() {
		commonInit();
	}

	wcr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	wcr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	wcr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~wcr4_data() {}

	Rx4 wafr_siz(Rx4 s) { m_wafr_siz = s; return m_wafr_siz; }
	Rx4 die_ht(Rx4 h)     { m_die_ht = h;   return m_die_ht;}
	Rx4 die_wid(Rx4 w)    { m_die_wid = w;  return m_die_wid;}
	Ux1 wf_units(Ux1 u)   { m_wf_units = u; return m_wf_units;}
	Cx1 wf_flat(Cx1 f)    { m_wf_flat = f;  return m_wf_flat;}
	Ix2 center_x(Ix2 x)   { m_center_x = x; return m_center_x;}
	Ix2 center_y(Ix2 y)   { m_center_y = y; return m_center_y;}
	Cx1 pos_x(Cx1 x)      { m_pos_x = x;    return m_pos_x;}
	Cx1 pos_y(Cx1 y)      { m_pos_y = y;    return m_pos_y;}

	Rx4 wafr_siz(void)   { return m_wafr_siz; }
	Rx4 die_ht(void)     { return m_die_ht;}
	Rx4 die_wid(void)    { return m_die_wid;}
	Ux1 wf_units(void)   { return m_wf_units;}
	Cx1 wf_flat(void)    { return m_wf_flat;}
	Ix2 center_x(void)   { return m_center_x;}
	Ix2 center_y(void)   { return m_center_y;}
	Cx1 pos_x(void)      { return m_pos_x;}
	Cx1 pos_y(void)      { return m_pos_y;}


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Wcr");

		Rx4Show(stream, m_wafr_siz);
		Rx4Show(stream, m_die_ht);
		Rx4Show(stream, m_die_wid);
		Ux1Show(stream, m_wf_units);
		Cx1Show(stream, m_wf_flat);
		Ix2Show(stream, m_center_x);
		Ix2Show(stream, m_center_y);
		Cx1Show(stream, m_pos_x);
		Cx1Show(stream, m_pos_y);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Rx4Write(stream, m_wafr_siz);
		Rx4Write(stream, m_die_ht);
		Rx4Write(stream, m_die_wid);
		Ux1Write(stream, m_wf_units);
		Cx1Write(stream, m_wf_flat);
		Ix2Write(stream, m_center_x);
		Ix2Write(stream, m_center_y);
		Cx1Write(stream, m_pos_x);
		Cx1Write(stream, m_pos_y);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Rx4Read(stream, m_wafr_siz, readLen);
		Rx4Read(stream, m_die_ht, readLen);
		Rx4Read(stream, m_die_wid, readLen);
		Ux1Read(stream, m_wf_units, readLen);
		Cx1Read(stream, m_wf_flat, readLen);
		Ix2Read(stream, m_center_x, readLen);
		Ix2Read(stream, m_center_y, readLen);
		Cx1Read(stream, m_pos_x, readLen);
		Cx1Read(stream, m_pos_y, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, wcr4_data &data) {
		return data.show(stream);
	}

};


/*
*     Part Information Record (PIR V4)
*/

class pir4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */


	void commonInit(bool setHeader = true) {

		m_head_num = 1;
		m_site_num = 1;

		if(setHeader) set_header((sizeof(Ux1) *2), REC_TYP_PIR, REC_SUB_PIR);
	}

public:
	pir4_data() {
		commonInit();
	}

	pir4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	pir4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	pir4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~pir4_data() {}

	Ux1 head_num(Ux1 h) { m_head_num = h; return m_head_num; }
	Ux1 site_num(Ux1 s) { m_site_num = s; return m_site_num; }

	Ux1 head_num(void)  { return m_head_num; }
	Ux1 site_num(void)  { return m_site_num; }

	std::ostream& show(std::ostream& stream, bool setType = true) {
		if (setType) rec_header::show(stream, "Pir");
		else rec_header::show(stream);

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, pir4_data &data) {
		return data.show(stream);
	}
};

/*
*     Part Results Record (PRR V4)
*/

class prr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Bx1         m_part_flg       ;/* Part information flag */
	Ux2         m_hard_bin       ;/* Hardware bin number */
	Ux2         m_soft_bin       ;/* Software bin number */
	Ix2         m_x_coord        ;/* X coordinate (wafer) */
	Ix2         m_y_coord        ;/* Y coordinate (wafer) */

	Ux2         m_num_test       ;/* Number of tests executed */
	Ux4         m_test_t         ;/* Elapsed test time (ms) */
	std::string m_part_id        ;/* Ptr to Part identification string */
	std::string m_part_txt       ;/* Ptr to Part description string */
	Bx1         m_part_fix_len   ;/* Ptr to Part repair information array */
	Bx1        *m_part_fix_data  ;/* Ptr to Part repair information array */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_num = 1;
		m_part_flg = 0;
		m_num_test = 0;

		m_hard_bin = 0;
		m_soft_bin = 65535;
		m_x_coord = -32768;
		m_y_coord = -32768;

		m_test_t = 0;
		m_part_id = "";
		m_part_txt = "";
		m_part_fix_len = 0;
		m_part_fix_data = NULL;

		if (setHeader) set_header(20, REC_TYP_PRR, REC_SUB_PRR);
	}

public:
	prr4_data() {
		commonInit();
	}

	prr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	prr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	prr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~prr4_data() {
		if (m_part_fix_data) {
			delete m_part_fix_data;
			m_part_fix_data = NULL;
		}
	}

	Ux1                head_num(Ux1 h)                { m_head_num = h; return m_head_num; }
	Ux1                site_num(Ux1 s)                { m_site_num = s; return m_site_num; }
	Bx1                part_flg(Bx1 c)                { m_part_flg = c; return m_part_flg; }
	Ux2                hard_bin(Ux2 c)                { m_hard_bin = c; return m_hard_bin; }
	Ux2                soft_bin(Ux2 c)                { m_soft_bin = c; return m_soft_bin; }
	Ix2                x_coord(Ix2 c)                 { m_x_coord = c; return m_x_coord; }
	Ix2                y_coord(Ix2 c)                 { m_y_coord = c; return m_y_coord; }

	Ux2                num_test(Ux2 c)                { m_num_test = c; return m_num_test; }
	Ux4                test_t(Ux4 c)                  { m_test_t = c; return m_test_t; }

	const std::string& part_id(const std::string& s)  { rec_delta(m_part_id, s); return m_part_id; }
	const std::string& part_txt(const std::string& s) { rec_delta(m_part_txt, s); return m_part_txt; }

	Bx1               *part_fix(Bx1 len, Bx1 *p) { 
		if (m_part_fix_data) {
			delete [] m_part_fix_data;
			m_part_fix_data = NULL;
		}
		m_part_fix_len = len;
		if (len) {
			m_part_fix_data = new Bx1[len];
			if (NULL != m_part_fix_data) memcpy(m_part_fix_data, p, len);
			else m_part_fix_len = 0;
		}
		return m_part_fix_data; 
	}

	Ux1                head_num(void)                 { return m_head_num; }
	Ux1                site_num(void)                 { return m_site_num; }
	Bx1                part_flg(void)                 { return m_part_flg; }
	Ux2                hard_bin(void)                 { return m_hard_bin; }
	Ux2                soft_bin(void)                 { return m_soft_bin; }
	Ix2                x_coord(void)                  { return m_x_coord; }
	Ix2                y_coord(void)                  { return m_y_coord; }

	Ux2                num_test(void)                 { return m_num_test; }
	Ux4                test_t(void)                   { return m_test_t; }

	const std::string& part_id(void)                  { return m_part_id; }
	const std::string& part_txt(void)                 { return m_part_txt; }

	Bx1               *part_fix(Bx1 &len)             { len = m_part_fix_len; return m_part_fix_data; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Prr");

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Bx1Show(stream, m_part_flg);
		Ux2Show(stream, m_num_test);

		Ux2Show(stream, m_hard_bin);
		Ux2Show(stream, m_soft_bin);
		Ix2Show(stream, m_x_coord);
		Ix2Show(stream, m_y_coord);

		Ux4Show(stream, m_test_t);
		CnShow(stream, m_part_id);
		CnShow(stream, m_part_txt);
		Ux1Show(stream, m_part_fix_len);
		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Bx1Write(stream, m_part_flg);
		Ux2Write(stream, m_num_test);

		Ux2Write(stream, m_hard_bin);
		Ux2Write(stream, m_soft_bin);
		Ix2Write(stream, m_x_coord);
		Ix2Write(stream, m_y_coord);

		Ux4Write(stream, m_test_t);
		CnWrite(stream, m_part_id);
		CnWrite(stream, m_part_txt);
		Ux1Write(stream, m_part_fix_len);
		if (m_part_fix_len) stream.write((char *)&(m_part_fix_data), m_part_fix_len);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Bx1Read(stream, m_part_flg, readLen);
		Ux2Read(stream, m_num_test, readLen);

		Ux2Read(stream, m_hard_bin, readLen);
		Ux2Read(stream, m_soft_bin, readLen);
		Ix2Read(stream, m_x_coord, readLen);
		Ix2Read(stream, m_y_coord, readLen);

		Ux4Read(stream, m_test_t, readLen);
		CnRead(stream, m_part_id, readLen);
		CnRead(stream, m_part_txt, readLen);
		Ux1Read(stream, m_part_fix_len, readLen);

		if (m_part_fix_len) {
			if (m_part_fix_data) delete [] m_part_fix_data;
			m_part_fix_data = new Bx1[m_part_fix_len];
                        rawRead(stream, (char *)m_part_fix_data, m_part_fix_len, readLen);
		}

		return stream;
	}

	friend std::ostream &operator<<(std::ostream &stream, prr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Test Synopsis Record (TSR V4)
*/

class tsr4_data : private rec_header {

	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Cx1         m_test_typ       ;/* Test type */
	Ux4         m_test_num       ;/* Test number */
	Ux4         m_exec_cnt       ;/* Number of test executions */
	Ux4         m_fail_cnt       ;/* Number of test failures */
	Ux4         m_alrm_cnt       ;/* Number of alarmed tests */
	std::string m_test_nam       ;/* Ptr to Test name string */
	std::string m_seq_name       ;/* Ptr to Sequencer(program segment/flow) name string */
	std::string m_test_lbl       ;/* Ptr to Test label or text string */
	Bx1         m_opt_flag       ;/* Optional data flag */
	Rx4         m_test_tim       ;/* Average test execution time in seconds */
	Rx4         m_test_min       ;/* Lowest test result value */
	Rx4         m_test_max       ;/* Highest test result value */
	Rx4         m_tst_sums       ;/* Sum of test result values */
	Rx4         m_tst_sqrs       ;/* Sum of squares of test result values */

	void commonInit(bool setHeader = true) {
		m_head_num = 1;
		m_site_num = 1;
		m_test_typ = ' ';
		m_test_num = 0;
		m_exec_cnt = (Ux4) -1;
		m_fail_cnt = (Ux4) -1;
		m_alrm_cnt = (Ux4) -1;
		m_test_nam = "";
		m_seq_name = "";
		m_test_lbl = "";
		m_opt_flag = 0xFF;
		m_test_tim = 0;
		m_test_min = 0;
		m_test_max = 0;
		m_tst_sums = 0;
		m_tst_sqrs = 0;

		if (setHeader) set_header(43, REC_TYP_TSR, REC_SUB_TSR);
	}
public:
	tsr4_data() {
		commonInit();
	}

	tsr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	tsr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	tsr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~tsr4_data() {}

	Ux1                head_num(void) { return m_head_num; }
	Ux1                site_num(void) { return m_site_num; }
	Cx1                test_typ(void) { return m_test_typ; }
	Ux4                test_num(void) { return m_test_num; }
	Ux4                exec_cnt(void) { return m_exec_cnt; }
	Ux4                fail_cnt(void) { return m_fail_cnt; }
	Ux4                alrm_cnt(void) { return m_alrm_cnt; }
	const std::string& test_nam(void) { return m_test_nam; }
	const std::string& seq_name(void) { return m_seq_name; }
	const std::string& test_lbl(void) { return m_test_lbl; }
	Bx1                opt_flag(void) { return m_opt_flag; }
	Rx4                test_tim(void) { return m_test_tim; }
	Rx4                test_min(void) { return m_test_min; }
	Rx4                test_max(void) { return m_test_max; }
	Rx4                tst_sums(void) { return m_tst_sums; }
	Rx4                tst_sqrs(void) { return m_tst_sqrs; }

	Rx4 test_min(Rx4 v) { m_test_min = v; m_opt_flag &= 0xFE; return m_test_min; }
	Rx4 test_min(double v) { m_test_min = (Rx4) v; m_opt_flag &= 0xFE; return m_test_min; }

	Rx4 test_max(Rx4 v) { m_test_max = v; m_opt_flag &= 0xFD; return m_test_max; }
	Rx4 test_max(double v) { m_test_max = (Rx4) v; m_opt_flag &= 0xFD; return m_test_max; }

	Rx4 tst_sums(Rx4 v) { m_tst_sums = v; m_opt_flag &= 0xEF; return m_tst_sums; }
	Rx4 tst_sums(double v) { m_tst_sums = (Rx4) v; m_opt_flag &= 0xEF; return m_tst_sums; }

	Rx4 tst_sqrs(Rx4 v) { m_tst_sqrs = v; m_opt_flag &= 0xDF; return m_tst_sqrs; }
	Rx4 tst_sqrs(double v) { m_tst_sqrs = (Rx4) v; m_opt_flag &= 0xDF; return m_tst_sqrs; }

	std::ostream& show(std::ostream& stream) {
		id("Tsr");

		rec_header::show(stream);

		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Cx1Show(stream, m_test_typ);

		Ux4Show(stream, m_test_num);
		Ux4Show(stream, m_exec_cnt);
		Ux4Show(stream, m_fail_cnt);
		Ux4Show(stream, m_alrm_cnt);

		CnShow(stream, m_test_nam);
		CnShow(stream, m_seq_name);
		CnShow(stream, m_test_lbl);

		Bx1Show(stream, m_opt_flag);

		Rx4Show(stream, m_test_tim);
		Rx4Show(stream, m_test_min);
		Rx4Show(stream, m_test_max);
		Rx4Show(stream, m_tst_sums);
		Rx4Show(stream, m_tst_sqrs);


		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {

		rec_header::write(stream);

		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Cx1Write(stream, m_test_typ);

		Ux4Write(stream, m_test_num);
		Ux4Write(stream, m_exec_cnt);
		Ux4Write(stream, m_fail_cnt);
		Ux4Write(stream, m_alrm_cnt);

		CnWrite(stream, m_test_nam);
		CnWrite(stream, m_seq_name);
		CnWrite(stream, m_test_lbl);

		Bx1Write(stream, m_opt_flag);

		Rx4Write(stream, m_test_tim);
		Rx4Write(stream, m_test_min);
		Rx4Write(stream, m_test_max);
		Rx4Write(stream, m_tst_sums);
		Rx4Write(stream, m_tst_sqrs);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Cx1Read(stream, m_test_typ, readLen);

		Ux4Read(stream, m_test_num, readLen);
		Ux4Read(stream, m_exec_cnt, readLen);
		Ux4Read(stream, m_fail_cnt, readLen);
		Ux4Read(stream, m_alrm_cnt, readLen);

		CnRead(stream, m_test_nam, readLen);
		CnRead(stream, m_seq_name, readLen);
		CnRead(stream, m_test_lbl, readLen);

		Bx1Read(stream, m_opt_flag, readLen);

		Rx4Read(stream, m_test_tim, readLen);
		Rx4Read(stream, m_test_min, readLen);
		Rx4Read(stream, m_test_max, readLen);
		Rx4Read(stream, m_tst_sums, readLen);
		Rx4Read(stream, m_tst_sqrs, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, tsr4_data &data) {
		return data.show(stream);
	}
};


/*
*     Parametric Test Result Record (PTR V4)
*/

class ptr4_data : private rec_header {

	Ux4         m_test_num       ;/* Test number */
	Ux1         m_head_num       ;/* Test head number */
	Ux1         m_site_num       ;/* Test site number */
	Bx1         m_test_flg       ;/* Test flags (fail */
	Bx1         m_parm_flg       ;/* Parametric test flags (drift */
	Rx4         m_result         ;/* Test result */
	std::string m_test_txt       ;/* Ptr to Test description text or label string */
	std::string m_alarm_id       ;/* Ptr to Name of alarm string */
	Bx1         m_opt_flag       ;/* Optional data flag */
	Ix1         m_res_scal       ;/* Test results scaling exponent */
	Ix1         m_llm_scal       ;/* Low limit scaling exponent */
	Ix1         m_hlm_scal       ;/* Hi  limit scaling exponent */
	Rx4         m_lo_limit       ;/* Low test limit value */
	Rx4         m_hi_limit       ;/* Hi  test limit value */
	std::string m_units          ;/* Ptr to Test units string */
	std::string m_c_resfmt       ;/* Ptr to ANSI C result format string */
	std::string m_c_llmfmt       ;/* Ptr to ANSI C result format string */
	std::string m_c_hlmfmt       ;/* Ptr to ANSI C result format string */
	Rx4         m_lo_spec        ;/* Low specification limit value */
	Rx4         m_hi_spec        ;/* Hi  specification limit value */

	void commonInit(bool setHeader = true) {
		m_test_num = 0;
		m_head_num = 1;
		m_site_num = 1;
		m_test_flg = 0x16;
		m_parm_flg = 0;
		m_result = 0;
		m_test_txt = "";
		m_alarm_id = "";
		m_opt_flag = 0xFF;
		m_res_scal = 0;
		m_llm_scal = 0; 
		m_hlm_scal = 0;
		m_lo_limit = 0;
		m_hi_limit = 0;
		m_units = "";
		m_c_resfmt = "";
		m_c_llmfmt = "";
		m_c_hlmfmt = "";
		m_lo_spec = 0;
		m_hi_spec = 0;

		if (setHeader) set_header(38, REC_TYP_PTR, REC_SUB_PTR);
	}

public:
	ptr4_data() {
		commonInit();
	}

	ptr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	ptr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	ptr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~ptr4_data() {}

	Ux4                test_num(void) { return m_test_num; }
	Ux1                head_num(void) { return m_head_num; }
	Ux1                site_num(void) { return m_site_num; }
	Bx1                test_flg(void) { return m_test_flg; }
	Bx1                parm_flg(void) { return m_parm_flg; }
	Rx4                result(void) { return m_result; }
	const std::string& test_txt(void) { return m_test_txt; }
	const std::string& alarm_id(void) { return m_alarm_id; }
	Bx1                opt_flag(void) { return m_opt_flag; }
	Ix1                res_scal(void) { return m_res_scal; }
	Ix1                llm_scal(void) { return m_llm_scal; }
	Ix1                hlm_scal(void) { return m_hlm_scal; }
	Rx4                lo_limit(void) { return m_lo_limit; }
	Rx4                hi_limit(void) { return m_hi_limit; }
	const std::string& units(void) { return m_units; }
	const std::string& c_resfmt(void) { return m_c_resfmt; }
	const std::string& c_llmfmt(void) { return m_c_llmfmt; }
	const std::string& c_hlmfmt(void) { return m_c_hlmfmt; }
	Rx4                lo_spec(void) { return m_lo_spec; }
	Rx4                hi_spec(void) { return m_hi_spec; }
       
	void pass(bool pass)  { m_test_flg &= 0x05; if (!pass) m_test_flg |= 0x80; } 
	//    void lolim(double v)  { m_opt_flag &= 0xAF; Rx4 x; get_scale_val(v, &x, &m_llm_scal); m_lo_limit = (Rx4)v;}
	//    void hilim(double v)  { m_opt_flag &= 0x5F; Rx4 x; get_scale_val(v, &x, &m_hlm_scal); m_hi_limit = (Rx4)v;}
	//    void res(double v)    { m_test_flg &= 0xC0; m_opt_flag &= 0xFE; float x; get_scale_val(v, &x,   &m_res_scal); m_result = (float)v;}

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Ptr");

		Ux4Show(stream, m_test_num);
		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Bx1Show(stream, m_test_flg);
		Bx1Show(stream, m_parm_flg);
		Rx4Show(stream, m_result);
		CnShow(stream, m_test_txt);
		CnShow(stream, m_alarm_id);
		Bx1Show(stream, m_opt_flag);
		Ix1Show(stream, m_res_scal);
		Ix1Show(stream, m_llm_scal); 
		Ix1Show(stream, m_hlm_scal);
		Rx4Show(stream, m_lo_limit);
		Rx4Show(stream, m_hi_limit);
		CnShow(stream, m_units);
		CnShow(stream, m_c_resfmt);
		CnShow(stream, m_c_llmfmt);
		CnShow(stream, m_c_hlmfmt);
		Rx4Show(stream, m_lo_spec);
		Rx4Show(stream, m_hi_spec);


		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {

		rec_header::write(stream);

		Ux4Write(stream, m_test_num);
		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Bx1Write(stream, m_test_flg);
		Bx1Write(stream, m_parm_flg);
		Rx4Write(stream, m_result);
		CnWrite(stream, m_test_txt);
		CnWrite(stream, m_alarm_id);
		Bx1Write(stream, m_opt_flag);
		Ix1Write(stream, m_res_scal);
		Ix1Write(stream, m_llm_scal); 
		Ix1Write(stream, m_hlm_scal);
		Rx4Write(stream, m_lo_limit);
		Rx4Write(stream, m_hi_limit);
		CnWrite(stream, m_units);
		CnWrite(stream, m_c_resfmt);
		CnWrite(stream, m_c_llmfmt);
		CnWrite(stream, m_c_hlmfmt);
		Rx4Write(stream, m_lo_spec);
		Rx4Write(stream, m_hi_spec);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux4Read(stream, m_test_num, readLen);
		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Bx1Read(stream, m_test_flg, readLen);
		Bx1Read(stream, m_parm_flg, readLen);
		Rx4Read(stream, m_result, readLen);
		CnRead(stream, m_test_txt, readLen);
		CnRead(stream, m_alarm_id, readLen);
		Bx1Read(stream, m_opt_flag, readLen);
		Ix1Read(stream, m_res_scal, readLen);
		Ix1Read(stream, m_llm_scal, readLen); 
		Ix1Read(stream, m_hlm_scal, readLen);
		Rx4Read(stream, m_lo_limit, readLen);
		Rx4Read(stream, m_hi_limit, readLen);
		CnRead(stream, m_units, readLen);
		CnRead(stream, m_c_resfmt, readLen);
		CnRead(stream, m_c_llmfmt, readLen);
		CnRead(stream, m_c_hlmfmt, readLen);
		Rx4Read(stream, m_lo_spec, readLen);
		Rx4Read(stream, m_hi_spec, readLen);


		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, ptr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Multiple-Result Parametric Record (MPR V4)
*/

class mpr4_data : private rec_header {

	Ux4              m_test_num       ;/* Test number */
	Ux1              m_head_num       ;/* Test head number */
	Ux1              m_site_num       ;/* Test site number */
	Bx1              m_test_flg       ;/* Test flags (fail */
	Bx1              m_parm_flg       ;/* Parametric test flags (drift */
	Ux2              m_rtn_icnt       ;/* Count of PMR indices */
	Ux2              m_rslt_cnt       ;/* Count of returned results */
	std::vector<Nx1> m_rtn_stat       ;/* Ptr to Array of returned states nibble array */
	std::vector<Rx4> m_rtn_rslt       ;/* Ptr to Array of returned results array */
	std::string      m_test_txt       ;/* Ptr to Descriptive test text or label string */
	std::string      m_alarm_id       ;/* Ptr to Name of alarm string */
	Bx1              m_opt_flag       ;/* Optional data flag */
	Ix1              m_res_scal       ;/* Test results scaling exponent */
	Ix1              m_llm_scal       ;/* Low limit scaling exponent */
	Ix1              m_hlm_scal       ;/* Hi  limit scaling exponent */
	Rx4              m_lo_limit       ;/* Low test limit value */
	Rx4              m_hi_limit       ;/* Hi  test limit value */
	Rx4              m_start_in       ;/* Starting input value (condition) */
	Rx4              m_incr_in        ;/* Increment of input value (condition) */
	std::vector<Ux2> m_rtn_indx       ;/* Ptr to Array of PMR indices array */
	std::string      m_units          ;/* Ptr to Returned result units string */
	std::string      m_units_in       ;/* Ptr to Input condition units string */
	std::string      m_c_resfmt       ;/* Ptr to ANSI C result format string */
	std::string      m_c_llmfmt       ;/* Ptr to ANSI C result format string */
	std::string      m_c_hlmfmt       ;/* Ptr to ANSI C result format string */
	Rx4              m_lo_spec        ;/* Low specification limit value */
	Rx4              m_hi_spec        ;/* Hi  specification limit value */

	void commonInit(bool setHeader = true) {
		m_test_num = 0;
		m_head_num = 1;
		m_site_num = 1;
		m_test_flg = 0x16;
		m_parm_flg = 0;
		m_rtn_icnt = 0;
		m_rslt_cnt = 0;
		try { m_rtn_stat.clear(); }  catch (...) {}
		try { m_rtn_rslt.clear(); }  catch (...) {}
		m_test_txt = "";
		m_alarm_id = "";
		m_opt_flag = 0xFF;
		m_res_scal = 0;
		m_llm_scal = 0;
		m_hlm_scal = 0;
		m_lo_limit = 0;
		m_hi_limit = 0;
		m_start_in = 0;
		m_incr_in = 0;
		try { m_rtn_indx.clear(); }  catch (...) {}
		m_units = "";
		m_units_in = "";
		m_c_resfmt = "";
		m_c_llmfmt = "";
		m_c_hlmfmt = "";
		m_lo_spec = 0;
		m_hi_spec = 0;



		if (setHeader) set_header(47, REC_TYP_MPR, REC_SUB_MPR);
	}


public:
	mpr4_data() {
		commonInit();
	}

	mpr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	mpr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	mpr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~mpr4_data() {}

	Ux4                     test_num(void) { return m_test_num; }
	Ux1                     head_num(void) { return m_head_num; }
	Ux1                     site_num(void) { return m_site_num; }
	Bx1                     test_flg(void) { return m_test_flg; }
	Bx1                     parm_flg(void) { return m_parm_flg; }
	Ux2                     rtn_icnt(void) { return m_rtn_icnt; }
	Ux2                     rslt_cnt(void) { return m_rslt_cnt; }
	const std::vector<Nx1>& rtn_stat(void) { return m_rtn_stat; }
	const std::vector<Rx4>& rtn_rslt(void) { return m_rtn_rslt; }
	const std::string&      test_txt(void) { return m_test_txt; }
	const std::string&      alarm_id(void) { return m_alarm_id; }
	Bx1                     opt_flag(void) { return m_opt_flag; }
	Ix1                     res_scal(void) { return m_res_scal; }
	Ix1                     llm_scal(void) { return m_llm_scal; }
	Ix1                     hlm_scal(void) { return m_hlm_scal; }
	Rx4                     lo_limit(void) { return m_lo_limit; }
	Rx4                     hi_limit(void) { return m_hi_limit; }
	Rx4                     start_in(void) { return m_start_in; }
	Rx4                     incr_in(void) { return m_incr_in; }
	const std::vector<Ux2>& rtn_indx(void) { return m_rtn_indx; }
	const std::string&      units(void) { return m_units; }
	const std::string&      units_in(void) { return m_units_in; }
	const std::string&      c_resfmt(void) { return m_c_resfmt; }
	const std::string&      c_llmfmt(void) { return m_c_llmfmt; }
	const std::string&      c_hlmfmt(void) { return m_c_hlmfmt; }
	Rx4                     lo_spec(void) { return m_lo_spec; }
	Rx4                     hi_spec(void) { return m_hi_spec; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Mpr");

		Ux4Show(stream, m_test_num);
		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Bx1Show(stream, m_test_flg);
		Bx1Show(stream, m_parm_flg);
		Ux2Show(stream, m_rtn_icnt);
		Ux2Show(stream, m_rslt_cnt);

		Nx1VecShow(stream, m_rtn_stat);
		Rx4VecShow(stream, m_rtn_rslt);

		CnShow(stream, m_test_txt);
		CnShow(stream, m_alarm_id);
		Bx1Show(stream, m_opt_flag);
		Ix1Show(stream, m_res_scal);
		Ix1Show(stream, m_llm_scal); 
		Ix1Show(stream, m_hlm_scal);
		Rx4Show(stream, m_lo_limit);
		Rx4Show(stream, m_hi_limit);

		Rx4Show(stream, m_start_in);
		Rx4Show(stream, m_incr_in);

		Ux2VecShow(stream, m_rtn_indx);

		CnShow(stream, m_units);

		CnShow(stream, m_units_in);

		CnShow(stream, m_c_resfmt);
		CnShow(stream, m_c_llmfmt);
		CnShow(stream, m_c_hlmfmt);
		Rx4Show(stream, m_lo_spec);
		Rx4Show(stream, m_hi_spec);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux4Write(stream, m_test_num);
		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Bx1Write(stream, m_test_flg);
		Bx1Write(stream, m_parm_flg);
		Ux2Write(stream, m_rtn_icnt);
		Ux2Write(stream, m_rslt_cnt);

		Nx1VecWrite(stream, m_rtn_stat);
		Rx4VecWrite(stream, m_rtn_rslt);

		CnWrite(stream, m_test_txt);
		CnWrite(stream, m_alarm_id);
		Bx1Write(stream, m_opt_flag);
		Ix1Write(stream, m_res_scal);
		Ix1Write(stream, m_llm_scal); 
		Ix1Write(stream, m_hlm_scal);
		Rx4Write(stream, m_lo_limit);
		Rx4Write(stream, m_hi_limit);

		Rx4Write(stream, m_start_in);
		Rx4Write(stream, m_incr_in);

		Ux2VecWrite(stream, m_rtn_indx);

		CnWrite(stream, m_units);

		CnWrite(stream, m_units_in);

		CnWrite(stream, m_c_resfmt);
		CnWrite(stream, m_c_llmfmt);
		CnWrite(stream, m_c_hlmfmt);
		Rx4Write(stream, m_lo_spec);
		Rx4Write(stream, m_hi_spec);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		Ux4Read(stream, m_test_num, readLen);
		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Bx1Read(stream, m_test_flg, readLen);
		Bx1Read(stream, m_parm_flg, readLen);
		Ux2Read(stream, m_rtn_icnt, readLen);
		Ux2Read(stream, m_rslt_cnt, readLen);
		Nx1VecRead(stream, m_rtn_icnt, m_rtn_stat, readLen);
		Rx4VecRead(stream, m_rslt_cnt, m_rtn_rslt, readLen);
		CnRead(stream, m_test_txt, readLen);
		CnRead(stream, m_alarm_id, readLen);
		Bx1Read(stream, m_opt_flag, readLen);
		Ix1Read(stream, m_res_scal, readLen);
		Ix1Read(stream, m_llm_scal, readLen); 
		Ix1Read(stream, m_hlm_scal, readLen);
		Rx4Read(stream, m_lo_limit, readLen);
		Rx4Read(stream, m_hi_limit, readLen);
		Rx4Read(stream, m_start_in, readLen);
		Rx4Read(stream, m_incr_in, readLen);
		Ux2VecRead(stream, m_rtn_icnt, m_rtn_indx, readLen);
		CnRead(stream, m_units, readLen);
		CnRead(stream, m_units_in, readLen);
		CnRead(stream, m_c_resfmt, readLen);
		CnRead(stream, m_c_llmfmt, readLen);
		CnRead(stream, m_c_hlmfmt, readLen);
		Rx4Read(stream, m_lo_spec, readLen);
		Rx4Read(stream, m_hi_spec, readLen);


		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, mpr4_data &data) {
		return data.show(stream);
	}
};
/*
*     Functional Test Result Record (FTR V4)
*/

class ftr4_data : private rec_header {

	Ux4               m_test_num       ;/* Test number */
	Ux1               m_head_num       ;/* Test head number */
	Ux1               m_site_num       ;/* Test site number */
	Bx1               m_test_flg       ;/* Test flags (fail */
	Bx1               m_opt_flag       ;/* Optional data flag */
	Ux4               m_cycl_cnt       ;/* Cycle count of vector */
	Ux4               m_rel_vadr       ;/* Relative vector address */
	Ux4               m_rept_cnt       ;/* Repeat count of vector */
	Ux4               m_num_fail       ;/* Number of pins with 1 or more failures */
	Ix4               m_xfail_ad       ;/* X logical device failure address */
	Ix4               m_yfail_ad       ;/* Y logical device failure address */
	Ix2               m_vect_off       ;/* Offset from vector of interest */
	Ux2               m_rtn_icnt       ;/* Count of return data PMR indices */
	Ux2               m_pgm_icnt       ;/* Count of programmed state indices */
	std::vector<Ux2>  m_rtn_indx       ;/* Ptr to Array of return data PMR indices array */
	std::vector<Nx1>  m_rtn_stat       ;/* Ptr to Array of returned states nibble array */
	std::vector<Ux2>  m_pgm_indx       ;/* Ptr to Array of programmed state indices array */
	std::vector<Nx1>  m_pgm_stat       ;/* Ptr to Array of programmed states nibble array */
	Ux2               m_fail_pin_size  ;
	char             *m_fail_pin       ;/* Ptr to Failing pin bitfield bit array */
	std::string       m_vect_nam       ;/* Ptr to Vector module pattern name string */
	std::string       m_time_set       ;/* Ptr to Time set name string */
	std::string       m_op_code        ;/* Ptr to Vector Op Code string */
	std::string       m_test_txt       ;/* Ptr to Descriptive text or label string */
	std::string       m_alarm_id       ;/* Ptr to Name of alarm string */
	std::string       m_prog_txt       ;/* Ptr to Additional programmed information string */
	std::string       m_rslt_txt       ;/* Ptr to Additional result information string */
	Ux1               m_patg_num       ;/* Pattern generator number */
	Ux2               m_spin_map_size;
	char             *m_spin_map       ;/* Ptr to Bit map of enabled comparators bit array */

	void commonInit(bool setHeader = true) {

		m_test_num = 0; 
		m_head_num = 1;
		m_site_num = 1; 
		m_test_flg = 0x16; 
		m_opt_flag = 0xFF;
		m_cycl_cnt = 0;     
		m_rel_vadr = 0;     
		m_rept_cnt = 0;     
		m_num_fail = 0;     
		m_xfail_ad = 0;     
		m_yfail_ad = 0;     
		m_vect_off = 0;     
		m_rtn_icnt = 0;     
		m_pgm_icnt = 0;     
		try { m_rtn_indx.clear(); } catch (...) {}     
		try { m_rtn_stat.clear(); } catch (...) {}     
		try { m_pgm_indx.clear(); } catch (...) {}     
		try { m_pgm_stat.clear(); } catch (...) {}     
                m_fail_pin_size = 0;
		m_fail_pin = NULL;
		m_vect_nam = "";
		m_time_set = "";
		m_op_code = "";
		m_test_txt = "";
		m_alarm_id = "";
		m_prog_txt = "";
		m_rslt_txt = "";
		m_patg_num = 0;
		m_spin_map_size = 0;
		m_spin_map = NULL;




		if (setHeader) set_header(51, REC_TYP_FTR, REC_SUB_FTR);
	}


public:
	ftr4_data() {
		commonInit();
	}

	ftr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	ftr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	ftr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~ftr4_data() {
            if (m_fail_pin) {
                delete [] m_fail_pin;
                m_fail_pin = NULL;
            }
            if (m_spin_map) {
                delete [] m_spin_map;
                m_spin_map = NULL;
            }
        }

	Ux4                      test_num(void) { return m_test_num; }
	Ux1                      head_num(void) { return m_head_num; }
	Ux1                      site_num(void) { return m_site_num; }
	Bx1                      test_flg(void) { return m_test_flg; }
	Bx1                      opt_flag(void) { return m_opt_flag; }
	Ux4                      cycl_cnt(void) { return m_cycl_cnt; }
	Ux4                      rel_vadr(void) { return m_rel_vadr; }
	Ux4                      rept_cnt(void) { return m_rept_cnt; }
	Ux4                      num_fail(void) { return m_num_fail; }
	Ix4                      xfail_ad(void) { return m_xfail_ad; }
	Ix4                      yfail_ad(void) { return m_yfail_ad; }
	Ix2                      vect_off(void) { return m_vect_off; }
	Ux2                      rtn_icnt(void) { return m_rtn_icnt; }
	Ux2                      pgm_icnt(void) { return m_pgm_icnt; }
	const std::vector<Ux2>&  rtn_indx(void) { return m_rtn_indx; }
	const std::vector<Nx1>&  rtn_stat(void) { return m_rtn_stat; }
	const std::vector<Ux2>&  pgm_indx(void) { return m_pgm_indx; }
	const std::vector<Nx1>&  pgm_stat(void) { return m_pgm_stat; }
	Ux2                      fail_pin_size(void) { return m_fail_pin_size; }
	const char              *fail_pin(void) { return m_fail_pin; }
	const std::string&       vect_nam(void) { return m_vect_nam; }
	const std::string&       time_set(void) { return m_time_set; }
	const std::string&       op_code(void) { return m_op_code; }
	const std::string&       test_txt(void) { return m_test_txt; }
	const std::string&       alarm_id(void) { return m_alarm_id; }
	const std::string&       prog_txt(void) { return m_prog_txt; }
	const std::string&       rslt_txt(void) { return m_rslt_txt; }
	Ux1                      patg_num(void) { return m_patg_num; }
	Ux2                      spin_map_size(void) { return m_spin_map_size; }
	const char              *spin_map(void) { return m_spin_map; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Ftr");

		Ux4Show(stream, m_test_num);
		Ux1Show(stream, m_head_num);
		Ux1Show(stream, m_site_num);
		Bx1Show(stream, m_test_flg);
		Bx1Show(stream, m_opt_flag);
		Ux4Show(stream, m_cycl_cnt);
		Ux4Show(stream, m_rel_vadr);
		Ux4Show(stream, m_rept_cnt);
		Ux4Show(stream, m_num_fail);
		Ix4Show(stream, m_xfail_ad);
		Ix4Show(stream, m_yfail_ad);
		Ix2Show(stream, m_vect_off);
		Ux2Show(stream, m_rtn_icnt);
		Ux2Show(stream, m_pgm_icnt);
		Ux2VecShow(stream, m_rtn_indx);
		Nx1VecShow(stream, m_rtn_stat);
		Ux2VecShow(stream, m_pgm_indx);
		Nx1VecShow(stream, m_pgm_stat);
		Ux2Show(stream, m_fail_pin_size);
		CnShow(stream, m_vect_nam);
		CnShow(stream, m_time_set);
		CnShow(stream, m_op_code);
		CnShow(stream, m_test_txt);
		CnShow(stream, m_alarm_id);
		CnShow(stream, m_prog_txt);
		CnShow(stream, m_rslt_txt);
		Ux1Show(stream, m_patg_num);
		Ux2Show(stream, m_spin_map_size);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		Ux4Write(stream, m_test_num);
		Ux1Write(stream, m_head_num);
		Ux1Write(stream, m_site_num);
		Bx1Write(stream, m_test_flg);
		Bx1Write(stream, m_opt_flag);
		Ux4Write(stream, m_cycl_cnt);
		Ux4Write(stream, m_rel_vadr);
		Ux4Write(stream, m_rept_cnt);
		Ux4Write(stream, m_num_fail);
		Ix4Write(stream, m_xfail_ad);
		Ix4Write(stream, m_yfail_ad);
		Ix2Write(stream, m_vect_off);
		Ux2Write(stream, m_rtn_icnt);
		Ux2Write(stream, m_pgm_icnt);
		Ux2VecWrite(stream, m_rtn_indx);
		Nx1VecWrite(stream, m_rtn_stat);
		Ux2VecWrite(stream, m_pgm_indx);
		Nx1VecWrite(stream, m_pgm_stat);
		Ux2Write(stream, m_fail_pin_size);
                unsigned int size = m_fail_pin_size / 8;
                if (m_fail_pin_size%8) size++; 
		rawWrite(stream, m_fail_pin, size);
		CnWrite(stream, m_vect_nam);
		CnWrite(stream, m_time_set);
		CnWrite(stream, m_op_code);
		CnWrite(stream, m_test_txt);
		CnWrite(stream, m_alarm_id);
		CnWrite(stream, m_prog_txt);
		CnWrite(stream, m_rslt_txt);
		Ux1Write(stream, m_patg_num);
		Ux2Write(stream, m_spin_map_size);
                size = m_spin_map_size / 8;
                if (m_spin_map_size%8) size++; 
		rawWrite(stream, m_spin_map, size);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;


		Ux4Read(stream, m_test_num, readLen);
		Ux1Read(stream, m_head_num, readLen);
		Ux1Read(stream, m_site_num, readLen);
		Bx1Read(stream, m_test_flg, readLen);
		Bx1Read(stream, m_opt_flag, readLen);
		Ux4Read(stream, m_cycl_cnt, readLen);
		Ux4Read(stream, m_rel_vadr, readLen);
		Ux4Read(stream, m_rept_cnt, readLen);
		Ux4Read(stream, m_num_fail, readLen);
		Ix4Read(stream, m_xfail_ad, readLen);
		Ix4Read(stream, m_yfail_ad, readLen);
		Ix2Read(stream, m_vect_off, readLen);
		Ux2Read(stream, m_rtn_icnt, readLen);
		Ux2Read(stream, m_pgm_icnt, readLen);
		Ux2VecRead(stream, m_rtn_icnt, m_rtn_indx, readLen);
		Nx1VecRead(stream, m_rtn_icnt, m_rtn_stat, readLen);
		Ux2VecRead(stream, m_pgm_icnt, m_pgm_indx, readLen);
		Nx1VecRead(stream, m_pgm_icnt, m_pgm_stat, readLen);
		Ux2Read(stream, m_fail_pin_size, readLen);
                int size = m_fail_pin_size / 8;
                if (m_fail_pin_size%8) size++; 
                if (size) {
                    if (m_fail_pin) delete [] m_fail_pin;
                    m_fail_pin = new char[size];
                    rawRead(stream, m_fail_pin, size, readLen);
                }
		CnRead(stream, m_vect_nam, readLen);
		CnRead(stream, m_time_set, readLen);
		CnRead(stream, m_op_code, readLen);
		CnRead(stream, m_test_txt, readLen);
		CnRead(stream, m_alarm_id, readLen);
		CnRead(stream, m_prog_txt, readLen);
		CnRead(stream, m_rslt_txt, readLen);
		Ux1Read(stream, m_patg_num, readLen);
		Ux2Read(stream, m_spin_map_size, readLen);
                size = m_spin_map_size / 8;
                if (m_spin_map_size%8) size++; 
                if (size) {
                    if (m_spin_map) delete [] m_spin_map;
                    m_spin_map = new char[size];
                    rawRead(stream, m_spin_map, size, readLen);
                }

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, ftr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Begin Program Section Record (BPS V4)
*/

class bps4_data : private rec_header {
	std::string m_seq_name       ;/* Ptr to Program section (or sequencer) name string */

	void commonInit(bool setHeader = true) {

		m_seq_name = "";
		if (setHeader) set_header(1, REC_TYP_BPS, REC_SUB_BPS);
	}


public:
	bps4_data() {
		commonInit();
	}

	bps4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	bps4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	bps4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~bps4_data() {}

	const std::string& seq_name(void) { return m_seq_name; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Bps");

		CnShow(stream, m_seq_name);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		CnWrite(stream, m_seq_name);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		CnRead(stream, m_seq_name, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, bps4_data &data) {
		return data.show(stream);
	}
};

/*
*     End Program Section Record (EPS V4)
*/

class eps4_data : private rec_header {



public:
	eps4_data() {
		set_header(0, REC_TYP_EPS, REC_SUB_EPS);
	}

	eps4_data(CstdfOptions& sopts) : rec_header(sopts) {
		set_header(0, REC_TYP_EPS, REC_SUB_EPS);
	}

	eps4_data(rec_header& rh) : rec_header(rh) {
		set_header(0, REC_TYP_EPS, REC_SUB_EPS);
	}

	eps4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		read(stream);
	}

	virtual ~eps4_data() {}


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Eps");


		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, eps4_data &data) {
		return data.show(stream);
	}
};

/*
*     Generic Data Record (GDR V4)
*
* This is the only record from version 4 that is not currently supported.
*
*/

class gdr4_data : private rec_header {

	Ux2                                m_fld_cnt        ;/* Count of data fields in record */
	std::vector<STDF_GDR_FIELD_t *>    m_gen_data       ;/* Ptr to array of ptrs to Field data arrays */

	void commonInit(bool setHeader = true) {

		m_fld_cnt = 0;

		try { m_gen_data.clear(); } catch (...) {}

		if (setHeader) set_header(2, REC_TYP_GDR, REC_SUB_GDR);
	}


public:
	gdr4_data() {
		commonInit();
	}

	gdr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	gdr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	gdr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~gdr4_data() {}


	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Gdr");


		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		// rec_header::write(stream);


		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {

		skipRecord(stream);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, gdr4_data &data) {
		return data.show(stream);
	}
};

/*
*     Datalog Text Record (DTR V4)
*/

class dtr4_data : private rec_header {
	std::string m_text_dat       ;/* Ptr to ASCII text string */

	void commonInit(bool setHeader = true) {

		
		if (setHeader) set_header(1, REC_TYP_DTR, REC_SUB_DTR);
	}


public:
	dtr4_data() {
		commonInit();
	}

	dtr4_data(CstdfOptions& sopts) : rec_header(sopts) {
		commonInit();
	}

	dtr4_data(rec_header& rh) : rec_header(rh) {
		commonInit();
	}

	dtr4_data(rec_header& rh, STDF_INSTREAM stream) : rec_header(rh) {
		commonInit(false);
		read(stream);
	}

	virtual ~dtr4_data() {}

	const std::string& text_dat(void) { return m_text_dat; }

	std::ostream& show(std::ostream& stream) {
		rec_header::show(stream, "Dtr");

		CnShow(stream, m_text_dat);

		return stream;
	}

	STDF_OUTSTREAM write(STDF_OUTSTREAM stream) {
		rec_header::write(stream);

		CnWrite(stream, m_text_dat);

		return stream;
	}

	STDF_INSTREAM read(STDF_INSTREAM stream) {
		unsigned int readLen = 0;

		CnRead(stream, m_text_dat, readLen);

		return stream;
	}


	friend std::ostream &operator<<(std::ostream &stream, dtr4_data &data) {
		return data.show(stream);
	}
};

/*---------------------------------------------------------------------------*/
/*----------- End Of STDF VERSION 4 Data Structures -------------------------*/
/*---------------------------------------------------------------------------*/

#endif  // _STDF4_H_INCLUDED
