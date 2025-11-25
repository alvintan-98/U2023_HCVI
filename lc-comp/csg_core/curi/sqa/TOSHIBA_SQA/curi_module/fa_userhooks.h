#pragma once

const static char  fa_userhooks_h[] =
  "$Id: fa_userhooks.h Ver1.2 2013/03/22 LTXC Japan $";

#include <evxa/faModule.h>

#define UH_NAME "Unison FAPROC User Hooks"
#define UH_VERSION_NUMBER 1

#define FA_UserHooks FA_UserHooks

class OperatorVariable;

class FA_UserHooks : public CFaModule
{
private:

  bool  enabled;
  bool  initialized;
  bool  test_executed;
  std::map<std::string, std::string>  user_option;
  std::string  program_path;
  std::string  object_name;
  std::string  test_mode;
  std::string  product_name;
  std::string  product_name_alt;
  std::string  process_code;
  std::string  lot_id;
  std::string  sub_lot_id;
  std::string  node_name;
  std::string  tester_id;
  std::string  foup_id;
  std::string  slot_number;
  std::string  wafer_id;
  std::string  wafer_number;
  std::string  wafer_size;
  std::string  lot_start_time;
  std::string  wafer_start_time;
  std::string  wafer_end_time;
  std::string  lot_end_time;
  std::string  tester_recipe;
  std::string  prober_recipe;
  std::string  recipe;
  std::string  program_name;
  std::string  stage_temp;
  std::string  probecard_id;
  std::string  loardboard_id;
  std::string  user_name;
  std::string  prober_user_id;
  std::string  num_wafer;
  std::string  num_remained_wafer;
  std::string  skip_flag;
  std::string  notch_position;
  std::string  autoz_limit;
  std::string  autoz_pos_type;
  std::string  autoz_dispersion;
  std::string  autoz_offset;
  bool  make_autoz_log;
  std::string  autoz_log_dir_base;
  std::string  autoz_log_file;
  std::string  wafer_id_ready;
  std::string  stdf_fname;
  std::string  opelog_fname;
  std::string  opelog_tmp_fname;
  std::string  mir_user_text;
  std::string  prr_part_text;
  std::string  command;
  std::string  ur0204;
  std::string  actual_temp;
  bool  make_catefile;
  std::string  cate_dir_base;
  std::string  cate_dir;
  bool  make_charfile;
  std::string  char_dir_base;
  std::string  char_dir;
  bool  make_opelog;
  std::string  opelog_dir_base;
  std::string  opelog_dir;
  bool  first_test_of_wafer;
  bool  cleaned;
  char  buff[2000];
  void  initialize_variables();
  void  read_user_option();
  void  set_output_directories();
  bool  query_rc_info();
  bool  query_g_info();
  bool  query_s_info();
  bool  query_wi_info();
  bool  query_idr_info();
  bool  query_ur0204_info();
  bool  query_f1_info();
  void  get_autoz_info();
  void  string_cut_padding(std::string &ret, const std::string &heap,
			   std::string::size_type begin,
			   std::string::size_type end);
  void  string_conv_float(std::string &str, unsigned int length);
  void  string_conv_int(std::string &str, unsigned int length);
  void  timeval_conv_string(const _TIMEVAL_& time_val,
			    std::string &time_str);
  bool  process_opelog_lot(const std::string &fname,
			    const std::string &type_id);
  bool  process_opelog_wafer(const std::string &fname,
			      const std::string &type_id);
  void  process_autoz_log();
  void  get_tester_id();
  void  get_user_name();
  void  get_node_name();
  void  get_program_name();
  void  get_object_name();
  void  prepare_ope_vars(std::vector<OperatorVariable> &ope_vars);

public:

  FA_UserHooks(CfaModuleInterface&  cCtrl,
	       std::string&  errStr,
	       long&  errCode,
	       const std::string&  name,
	       const std::string&  versionStr,
	       long  versionNum);

  virtual ~FA_UserHooks();

  bool  equipmentStatusChange(const std::string&  equipmentID,
			      bool  loadStatus,
			      bool  mappingEquipment,
			      const _TIMEVAL_&  startTime,
			      const _TIMEVAL_&  runTime);

  bool  lotStart(std::string&  lotID,
		 const _TIMEVAL_&  startTime,
		 const _TIMEVAL_&  runTime);

  bool  subLotStart(std::string&  subLotID,
		    const _TIMEVAL_&  startTime,
		    const _TIMEVAL_&  runTime);

  bool  mapStart(std::string&  mapID,
		 long&  mapNumber,
		 const _TIMEVAL_&  startTime,
		 const _TIMEVAL_&  runTime);

  bool  mapEnd(const std::string&  mapID,
	       const long mapNumber,
	       const _TIMEVAL_&  endTime,
	       const _TIMEVAL_&  runTime);

  bool  subLotEnd(const std::string&  subLotID,
		  const _TIMEVAL_&  endTime,
		  const _TIMEVAL_&  runTime);

  bool  lotEnd(const std::string&  lotID,
	       const _TIMEVAL_&  endTime,
	       const _TIMEVAL_&  runTime);

  bool  deviceStart(long  site,
		    long&  deviceNumber,
		    bool  isMap,
		    const mapInfo&  currentMapInfo,
		    bool&  isRetest,
		    const _TIMEVAL_&  startTime,
		    const _TIMEVAL_&  runTime);

  bool  deviceEnd(long  deviceNumber,
		  binInfo&  currentBinInfo,
		  bool  isMap,
		  const mapInfo&  currentMapInfo,
		  const _TIMEVAL_&  endTime,
		  const _TIMEVAL_&  runTime);

  bool  modifySitesReady(const std::vector<long>&  siteReadyList,
			 std::vector<bool>&  testDut,
			 std::vector<bool>&  binDut);

  bool  syncGroupStart(const std::vector<long>&  syncSites,
		       const _TIMEVAL_&  markTime,
		       const _TIMEVAL_&  runTime);

  bool  syncGroupEnd(const std::vector<long>&  syncSites,
		     const _TIMEVAL_&  markTime,
		     const _TIMEVAL_&  runTime);

  bool  onAlarm(bool  system_alarm,
		bool  critical_alarm,
		const std::string alarmReference,
		const std::string&  alarmStr,
		long  alarmID,
		std::string&  alarmReply,
		const _TIMEVAL_&  alarmTime);

  bool  clearAlarm(const std::string&  alarmReference);

  bool  datalogUpdate(const long  site,
		      const std::string&  token,
		      const std::string&  value,
		      bool  newToken);

  bool  onRobotCondition(const std::string&  condition);

  bool  stateChange(const std::string&  stateStr,
		    const std::string&  stateInfo,
		    bool  stateChanged,
		    long  stateMajorKey,
		    long  stateMinorKey,
		    const _TIMEVAL_&  markTime,
		    const _TIMEVAL_&  runTime);

  bool  onPoll(const std::string&  pollReference,
	       const std::string&  pollStr,
	       long  pollID,
	       std::string&  pollReply,
	       const _TIMEVAL_&  markTime,
	       const _TIMEVAL_&  runTime);

  bool  onCommand(const std::string&  command,
		  const std::string&  param1,
		  unsigned long  param2,
		  bool  param3,
		  const _TIMEVAL_&  markTime,
		  const _TIMEVAL_&  runTime);

  bool  onUserError(long  errorKey,
		    const std::string&  errMsg,
		    long  code,
		    const std::string&  codeStr,
		    const std::vector<std::string>&  options,
		    const _TIMEVAL_&  markTime,
		    const _TIMEVAL_&  runTime);

  bool  onUserErrorResponse(long  errorKey,
			    const std::vector<long>&  vVals,
			    const std::vector<std::string>&  vStrs,
			    const _TIMEVAL_&  markTime,
			    const _TIMEVAL_&  runTime);

  bool  evxioMessage(bool  responseNeeded,
		     bool  responseAquired,
		     const std::string&  evxio_msg);


};


class OperatorVariable
{
private:
  std::string  m_name;
  std::string  m_value;

public:
  OperatorVariable(const std::string &name, const std::string &value)
    : m_name(name), m_value(value)
  {
  }

  const std::string &name() { return m_name; }
  const std::string &value() { return m_value; }
};
