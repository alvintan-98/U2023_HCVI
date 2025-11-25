const static char  fa_userhooks_cpp[] =
  "$Id: fa_userhooks.cpp Ver1.4 2013/03/22 LTXC Japan $";

//=============================================================================
// [History]
//
// - Version 1.2
//	Date:	2013/02/27
//	Author:	Hidenori kakizaki (LTXC Japan)
//	Description:
//	  Fixed setEvxaExpression() calling in the stateChange() function.
//	  Modify FOUP ID as Toshiba request.
//	  Add sleep(1) before making operation log file for lot start and
//	  wafer start.
//
// - Version 1.3
//	Date:	2013/03/06
//	Author:	Hidenori kakizaki (LTXC Japan)
//	Description:
//	  Add enabling all site before start OnUser0 and OnUser1 sub flow
//	  for auto z alignment.
//
// - Version 1.4
//	Date:	2013/03/22
//	Author:	Hidenori kakizaki (LTXC Japan)
//	Description:
//	  implement workaround for SPR147343.
//	  use executeTestFlow() in stead of executeFlow(), because the
//	  executeFlow() does not initialize tester hardware.
//	  The executeTestFlow does dataloging, but it is undesirable during
//	  auto Z alignment and should be turn off.
//	  It was modified to turn off datalogging of LTXC_Datalog:STDFV4
//	  before execute auto Z alignment, then restore datalog setting after
//	  auto Z alingment at program ready state.
//
//=============================================================================

#include <sys/types.h>
#include <sys/stat.h>
#include "fa_userhooks.h"
#include <iostream>
#include <time.h>
#include <stdio.h>
#include <string>
#include <unistd.h>

#define  Debug 0

using namespace std;


int  create_directory(const string &path);

const static string  gpib_query("Current Equipment:GPIB:Query");
const static string  autoz_enable_log_var_name("AutoZ_EnableLog");
const static string  autoz_limit_var_name("AutoZ_Limit");
const static string  autoz_pos_type_var_name("AutoZ_PositionType");
const static string  autoz_offset_var_name("AutoZ_Offset");
const static string  autoz_dispersion_var_name("AutoZ_Dispersion");
const static string  prober_status_var_name("StartedByProber");
const static int  num_dlog_rows = 10;
static string  saved_dlog_filters[num_dlog_rows];
static bool  dlog_filter_modified;


//=============================================================================
FA_UserHooks::FA_UserHooks(CfaModuleInterface  &cCtrl,
			   string  &errStr,
			   long  &errCode,
			   const string  &name,
			   const string  &versionStr,
			   long versionNum)
  : CFaModule(cCtrl, errStr, errCode, name, versionStr, versionNum)
{
fprintf(stderr, "FA_UserHooks Constructor\n");
  // ctrl().programCtrl().writeln(STDOUT, "FA_UserHooks()1\n");

  initialized = false;
  test_executed = false;
  dlog_filter_modified = false;
  node_name = ctrl().testerName();
  cCtrl.invoke("enable event",
	       "group|state change|on_command|user_errors|"
	       "validate equipment name|exit events|alarms");
}


//=============================================================================
FA_UserHooks::~FA_UserHooks()
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "~FA_UserHooks()\n");
#endif

}


//=============================================================================
bool  FA_UserHooks::equipmentStatusChange(const string  &equipmentID,
					  bool  loadStatus,
					  bool  mappingEquipment,
					  const _TIMEVAL_  &startTime,
					  const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "equipmentStatusChange(%s)\n",
	   equipmentID.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::lotStart(string  &lotID,
			     const _TIMEVAL_  &startTime,
			     const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "lotStart(%s)\n", lotID.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  timeval_conv_string(startTime, lot_start_time);
  initialize_variables();

  bool status = true;
  if (!query_rc_info()) status = false;
  if (!query_g_info()) status = false;
  if (!query_wi_info()) status = false;
  if (test_mode == "1" && lotID.length() >= 2) lotID[1] = 'S';
  lot_id = lotID;
  recipe = tester_recipe + ";" + prober_recipe;
  ctrl().setEvxaExpression("TestProgData.TestMode", test_mode);
  ctrl().setEvxaExpression("TestProgData.Device", product_name);
  ctrl().setEvxaExpression("TestProgData.ProdId", process_code);
  ctrl().setEvxaExpression("TestProgData.TestSetup", recipe);
  ctrl().setEvxaExpression("TestProgData.TestTemp", stage_temp);
  ctrl().setEvxaExpression("TestProgData.LoadBrdId", loardboard_id);
  ctrl().setEvxaExpression("TestProgData.CardId", probecard_id);
  wafer_start_time = "";
  wafer_end_time = "";
  lot_end_time = "";
  if (make_catefile)
  {
    cate_dir = cate_dir_base + lot_id + "/";
    create_directory(cate_dir);
  }
  if (make_charfile)
  {
    char_dir = char_dir_base + lot_id + "/";
    create_directory(char_dir);
  }
  if (make_opelog)
  {
    opelog_dir = opelog_dir_base + lot_id + "/";
    create_directory(opelog_dir);
    opelog_fname = "OP-" + lot_start_time + '.' + foup_id;
    process_opelog_lot("FPS", opelog_fname);
    sleep(1);
  }
  first_test_of_wafer = false;
  cleaned = false;
  process_autoz_log();
  return status;
}


//=============================================================================
bool  FA_UserHooks::subLotStart(string  &subLotID,
				const _TIMEVAL_  &startTime,
				const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "subLotStart(%s)\n", subLotID.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  sub_lot_id = subLotID;
  return true;
}


//=============================================================================
bool  FA_UserHooks::mapStart(string  &mapID,
			     long  &mapNumber,
			     const _TIMEVAL_  &startTime,
			     const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "mapStart(%s, %ld)\n",
	   mapID.c_str(), mapNumber);
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  query_wi_info();
  query_idr_info();
  query_s_info();
  wafer_id = mapID;
  get_autoz_info();

  mir_user_text =
    tester_id + ";"
    + program_name + ";"
    + foup_id + ";"
    + slot_number + ";"
    + wafer_number + ";"
    + wafer_size + ";"
    + lot_start_time + ";"
    + autoz_dispersion + ";"
    + autoz_offset + ";"
    + autoz_limit + ";"
    + notch_position + ";"
    + skip_flag + ";"
    + prober_user_id;

  ctrl().setEvxaExpression("TestProgData.UserText", mir_user_text);
  first_test_of_wafer = true;
  return true;
}


//=============================================================================
bool  FA_UserHooks::mapEnd(const string  &mapID,
			   const long  mapNumber,
			   const _TIMEVAL_  &endTime,
			   const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "mapEnd(%s, %ld)\n",
	   mapID.c_str(), mapNumber);
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  query_wi_info();
  query_idr_info();
  first_test_of_wafer = false;

  stdf_fname = "/opt/ltx/testers/" + node_name + "/dlog/" + object_name + '_'
    + lot_id + '_' + sub_lot_id + '_' + wafer_id + '_' + wafer_start_time
    + ".std";

  if (make_catefile)
  {
    command = "cd " + program_path + ";export CATDIRE0=" + cate_dir
      + ";csh -c 'Stdf2CatCha -cat " + stdf_fname + "'";

#if (Debug > 0)
    snprintf(buff, sizeof(buff), "\n\n%s\n\n", command.c_str());
    ctrl().programCtrl().writeln(STDOUT, buff);
#endif

    system(command.c_str());
  }

  if (make_charfile)
  {
    command = "cd " + program_path + ";export LOGDIRE0=" + char_dir
      + ";csh -c 'Stdf2CatCha -cha " + stdf_fname + "'";

#if (Debug > 0)
    snprintf(buff, sizeof(buff), "\n\n%s\n\n", command.c_str());
    ctrl().programCtrl().writeln(STDOUT, buff);
#endif

    system(command.c_str());
  }

  timeval_conv_string(endTime, wafer_end_time);

  if (make_opelog)
  {
    if (make_catefile && make_charfile) sleep(1);
    opelog_fname = "OP-" + wafer_end_time + '.' + foup_id + '-' + wafer_id;
    process_opelog_wafer("WFE", opelog_fname);
    sleep(1);
  }
  wafer_start_time = "";
  return true;
}


//=============================================================================
bool  FA_UserHooks::subLotEnd(const string  &subLotID,
			      const _TIMEVAL_  &endTime,
			      const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "subLotEnd(%s)\n", subLotID.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  first_test_of_wafer = false;
  return true;
}


//=============================================================================
bool  FA_UserHooks::lotEnd(const string  &lotID,
			   const _TIMEVAL_  &endTime,
			   const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "lotEnd(%s)\n", lotID.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  first_test_of_wafer = false;
  timeval_conv_string(endTime, lot_end_time);

  if (make_opelog)
  {
    sleep(1);
    opelog_fname = "OP-" + lot_end_time + '.' + foup_id;
    process_opelog_lot("FPE", opelog_fname);
  }
  lot_start_time = "";
  wafer_start_time = "";
  wafer_end_time = "";
  lot_end_time = "";
  return true;
}


//=============================================================================
bool  FA_UserHooks::deviceStart(long  site,
				long  &deviceNumber,
				bool  isMap,
				const mapInfo  &currentMapInfo,
				bool  &isRetest,
				const _TIMEVAL_  &startTime,
				const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff),
	   "deviceStart(%ld, %ld)\n"
	   "  cleaned = %s\n",
	   site, deviceNumber,
	   cleaned ? "true" : "false");
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::deviceEnd(long  deviceNumber,
			      binInfo  &currentBinInfo,
			      bool  isMap,
			      const mapInfo  &currentMapInfo,
			      const _TIMEVAL_  &endTime,
			      const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "deviceEnd(%ld)\n", deviceNumber);
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  cleaned = false;
  return true;
}


//=============================================================================
bool  FA_UserHooks::modifySitesReady(const vector<long>  &siteReadyList,
				     vector<bool>  &testDut,
				     vector<bool>  &binDut)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "modifySitesReady()\n");
#endif

  query_ur0204_info();
  query_f1_info();
  prr_part_text = cleaned ? "1" : "0";
  prr_part_text += ";" + ur0204 + ";" + actual_temp;
  ctrl().setEvxaExpression("TestProgData.PartText", prr_part_text);
  ctrl().setEvxaExpression(prober_status_var_name.c_str(), "TRUE");
  test_executed = true;
  return true;
}


//=============================================================================
bool  FA_UserHooks::syncGroupStart(const vector<long>  &syncSites,
				   const _TIMEVAL_  &markTime,
				   const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "syncGroupStart()\n");
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::syncGroupEnd(const vector<long>  &syncSites,
				 const _TIMEVAL_  &markTime,
				 const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "syncGroupEnd()\n");
#endif

  if (first_test_of_wafer)
  {
    ctrl().getEvxaExpression("TestProgData.DlogSetupTime", wafer_start_time,
			     EVX_SHOW_VALUE);
    wafer_end_time = "";
    lot_end_time = "";

    if (make_opelog)
    {
      opelog_fname = "OP-" + wafer_start_time + "000." + foup_id + '-'
	+ wafer_id;
      process_opelog_wafer("WFS", opelog_fname);
    }
    first_test_of_wafer = false;
  }
  return true;
}


//=============================================================================
bool  FA_UserHooks::onAlarm(bool  system_alarm,
			    bool  critical_alarm,
			    const string  alarmReference,
			    const string  &alarmStr,
			    long  alarmID,
			    string  &alarmReply,
			    const _TIMEVAL_  &alarmTime)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "onAlarm()\n");
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::clearAlarm(const string  &alarmReference)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "clearAlarm()\n");
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::datalogUpdate(const long  site,
				  const string  &token,
				  const string  &value,
				  bool  newToken)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "datalogUpdate(%ld, %s, %s)\n",
	   site, token.c_str(), value.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::onRobotCondition(const string  &condition)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "onRobotCondition(%s)\n",
	   condition.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::stateChange(const string  &stateStr,
				const string  &stateInfo,
				bool  stateChanged,
				long  stateMajorKey,
				long  stateMinorKey,
				const _TIMEVAL_  &markTime,
				const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff),
	   "stateChange(%s, %s, %s, %ld, %ld)\n",
	   stateStr.c_str(),
	   stateInfo.c_str(),
	   stateChanged ? "true" : "false",
	   stateMajorKey,
	   stateMinorKey);
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  if (stateMajorKey == EVX_PROGRAM_CHANGE)
  {
    switch (stateMinorKey)
    {
      /*
	case EVX_PROGRAM_LOADING:
	break;
      */

    case EVX_PROGRAM_LOADED:
      {
	initialized = false;
	test_executed = false;
	dlog_filter_modified = false;
	ctrl().programCtrl().writeln(STDOUT,
				     "\nProber communication is ready.\n\n");
      }
      break;

    case EVX_PROGRAM_READY:
      if (test_executed)
      {
	ctrl().setEvxaExpression(prober_status_var_name.c_str(),
				 "FALSE");
      }

      // restore datalog setting which was modified for auto Z alignment.
      if (dlog_filter_modified)
      {
	for (int i = 0; i < num_dlog_rows; i++)
	{
	  if (!saved_dlog_filters[i].empty())
	  {
	    ctrl().programCtrl().setDatalogString(
		i, 0, saved_dlog_filters[i].c_str());

	    saved_dlog_filters[i] = "";
	  }
	}
      }

      break;
    }
  }
  return true;
}


//=============================================================================
bool  FA_UserHooks::onPoll(const string  &pollReference,
			   const string  &pollStr,
			   long  pollID,
			   string  &pollReply,
			   const _TIMEVAL_  &markTime,
			   const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "onPoll(%s, %s)\n",
	   pollReference.c_str(), pollStr.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::onCommand(const string  &command,
			      const string  &param1,
			      unsigned long  param2,
			      bool  param3,
			      const _TIMEVAL_  &markTime,
			      const _TIMEVAL_  &runTime)
{

#if (Debug > 0)
  snprintf(buff, sizeof(buff), "onCommand(%s, %s, %lu, %s)\n",
	   command.c_str(),
	   param1.c_str(),
	   param2,
	   param3 ? "true" : "false");
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  if (command == "EVOF_USR_DEF_3")
  {
    cleaned = true;
  }
  else if (command == "EVOF_USR_DEF_0" ||  command == "EVOF_USR_DEF_1")
  {
    // Auto Z Alignment execution.
    initialize_variables();
    int  num_sites = ctrl().programCtrl().getNumberOfLoadedSites();
    int  site_array[num_sites + 1];
    site_array[0] = 0;
    for (int i = 1; i <= num_sites; i++) site_array[i] = 1;
    ctrl().programCtrl().setSelectedSites(num_sites + 1, site_array);

    // disable STDF datalog during auto Z alignment.
    for (int i = 0; i < num_dlog_rows; i++)
    {
      string  format_name =
	ctrl().programCtrl().getDatalogString(i, 1, EVXA::DISPLAY);

      if (format_name == "LTXC_Datalog:STDFV4")
      {
	saved_dlog_filters[i] =
	  ctrl().programCtrl().getDatalogString(i, 0, EVXA::DISPLAY);
      }
      ctrl().programCtrl().setDatalogString(i, 0, "Dlog:FilterOff");
    }
    dlog_filter_modified = true;

 ctrl().programCtrl().writeln(STDOUT, "Calling EVOF_USR_DEF_0\n");

    ctrl().programCtrl().executeTestFlow(
	(command == "EVOF_USR_DEF_0") ? EVOF_USR_DEF_0 : EVOF_USR_DEF_1,
	EVXA::NO_WAIT);

    if (make_autoz_log)
    {
      string  time_str;
      timeval_conv_string(markTime, time_str);
      autoz_log_file = "AZ-" + time_str + ".";
    }
    else
    {
      autoz_log_file = "";
    }
  }

  return true;
}


//=============================================================================
bool  FA_UserHooks::onUserError(long  errorKey,
				const string  &errMsg,
				long  code,
				const string  &codeStr,
				const vector<string>  &options,
				const _TIMEVAL_  &markTime,
				const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "onUserError(%s)\n", errMsg.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::onUserErrorResponse(long  errorKey,
					const vector<long>  &vVals,
					const vector<string>  &vStrs,
					const _TIMEVAL_  &markTime,
					const _TIMEVAL_  &runTime)
{
#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "onUserErrorResponse()\n");
#endif

  return true;
}


//=============================================================================
bool  FA_UserHooks::evxioMessage(bool  responseNeeded,
				 bool  responseAquired,
				 const string  &evxio_msg)
{
#if (Debug > 0)
  snprintf(buff, sizeof(buff), "evxioMessage(%s)\n",
	   evxio_msg.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  return true;
}


//=============================================================================
void  FA_UserHooks::string_cut_padding(string  &ret,
				       const string  &heap,
				       string::size_type  begin,
				       string::size_type  end)
{
  if (end > heap.length()) end = heap.length() - 1;
  if (begin < end)
  {
    size_t  pos, rpos;

    for (pos = begin; pos <= end; pos++)
    {
      if (!(isspace(heap[pos]) || heap[pos] == '@')) break;
    }
    for (rpos = end; rpos >= pos; rpos--)
    {
      if (!(isspace(heap[rpos]) || heap[rpos] == '@')) break;
    }
    if (pos < rpos)
    {
      ret = heap.substr(pos, rpos - pos + 1);
      return;
    }
  }
  ret = "";
}


//=============================================================================
void  FA_UserHooks::string_conv_float(string &str, unsigned int length)
{
  string::size_type  pos;
  while ((pos = str.find(" ")) != string::npos) str.erase(pos, 1);
  if (str.length() > 0 && str[0] == '+') str.erase(0, 1);

  string  sign = "";
  if (str.length() > 0 && str[0] == '-')
  {
    sign = "-";
    str.erase(0, 1);
  }

  while (str.length() > 0 && str[0] == '0') str.erase(0, 1);

  if (str.length() == 0) str = "0";
  if (str[0] == '.')
  {
    str = sign + "0" + str;
  }
  else
  {
    str = sign + str;
  }

  if (str.length() > length)
  {
    str.erase(length);
  }

  if (str[str.length() - 1] == '.')
  {
    if ((str.length() + 1) > length)
    {
      str.erase(str.length() - 1);
    }
    else
    {
      str += "0";
    }
  }
  else if (str.find(".") == string::npos && (str.length() + 2) <= length)
  {
    str += ".0";
  }
}


//=============================================================================
void  FA_UserHooks::string_conv_int(string &str, unsigned int length)
{
  string::size_type  pos;
  while ((pos = str.find(" ")) != string::npos) str.erase(pos, 1);
  if (str.length() > 0 && str[0] == '+') str.erase(0, 1);

  string  sign = "";
  if (str.length() > 0 && str[0] == '-')
  {
    sign = "-";
    str.erase(0, 1);
  }

  while (str.length() > 0 && str[0] == '0') str.erase(0, 1);

  if (str.length() == 0) str = "0";
  str = sign + str;
}


//=============================================================================
bool  FA_UserHooks::query_rc_info()
{
  if (!ctrl().invoke(gpib_query, "RC")) return false;
  string  rc_value = ctrl().get(gpib_query);

  if (rc_value.length() < 115) return false;
  test_mode = rc_value[0] == '1' ? "1" : "2";
  string_cut_padding(process_code, rc_value, 0x05, 0x0c);
  string_cut_padding(product_name, rc_value, 0x0d, 0x1e);
  if (product_name.empty()) product_name = product_name_alt;
  string_cut_padding(foup_id, rc_value, 0x1f, 0x27);
  if (foup_id.empty()) foup_id = "FOSB-0000";
  string::size_type  pos = foup_id.rfind('-');
  if (pos != string::npos) foup_id.erase(pos + 1);
  foup_id +=
    process_code.length() > 4 ? process_code.substr(0, 4) : process_code;
  string_cut_padding(prober_recipe, rc_value, 0x28, 0x40);
  string_cut_padding(probecard_id, rc_value, 0x41, 0x49);
  string_cut_padding(loardboard_id, rc_value, 0x4a, 0x52);
  string_cut_padding(prober_user_id, rc_value, 0x53, 0x5a);
  string_cut_padding(wafer_number, rc_value, 0x5b, 0x69);
  skip_flag = rc_value[0x6a] == '0' ? "0" : "1";
  return true;
}


//=============================================================================
bool  FA_UserHooks::query_g_info()
{
  if (!ctrl().invoke(gpib_query, "G")) return false;
  string  g_value = ctrl().get(gpib_query);
  char  wsc = ' ';

  if (g_value.length() == 196)	// 196 byte format.
  {
    wsc = g_value[0xc];
    string_cut_padding(notch_position, g_value, 0x0d, 0x0f);
    string_cut_padding(stage_temp, g_value, 0xbd, 0xbf);
  }
  else if (g_value.length() == 198)	// 198 byte format.
  {
    wsc = g_value[0x14];
    sprintf(buff, "%d", 90 * int(g_value[0x15] - '0'));
    notch_position = buff;
    ctrl().invoke(gpib_query, "f2");
    stage_temp = ctrl().get(gpib_query);
    stage_temp.erase(5);
  }
  else
  {
    return false;
  }
  if      ('0' <= wsc && wsc <= '9') wsc -= '0';
  else if ('a' <= wsc && wsc <= 'f') wsc = wsc - 'a' + 10;
  else if ('A' <= wsc && wsc <= 'F') wsc = wsc - 'A' + 10;
  else                               wsc = 0;

  sprintf(buff, "%d", int(wsc));
  wafer_size = buff;

  string_conv_int(notch_position, 3);
  string_conv_float(stage_temp, 4);
  string::size_type  pos = stage_temp.find(".");
  if (pos != string::npos) stage_temp.erase(pos);
  return true;
}


//=============================================================================
bool  FA_UserHooks::query_s_info()
{
  if (!ctrl().invoke(gpib_query, "S")) return false;
  string  s_value = ctrl().get(gpib_query);
  if (s_value.length() < 2) return false;
  string_cut_padding(slot_number, s_value, 0, 1);
  return true;
}


//=============================================================================
bool  FA_UserHooks::query_wi_info()
{
  if (!ctrl().invoke(gpib_query, "WI")) return false;
  string  wi_value = ctrl().get(gpib_query);
  if (wi_value.length() < 4) return false;
  string_cut_padding(num_wafer, wi_value, 0, 1);
  string_conv_int(num_wafer, 2);
  string_cut_padding(num_remained_wafer, wi_value, 2, 3);
  string_conv_int(num_remained_wafer, 2);
  return true;
}


//=============================================================================
bool  FA_UserHooks::query_idr_info()
{
  if (!ctrl().invoke(gpib_query, "IDR")) return false;
  wafer_id_ready = ctrl().get(gpib_query);
  return true;
}


//=============================================================================
void  FA_UserHooks::get_autoz_info()
{
  ctrl().getEvxaExpression("AutoZ_Dispersion", autoz_dispersion,
			   EVX_SHOW_VALUE);
  ctrl().getEvxaExpression("AutoZ_Offset", autoz_offset, EVX_SHOW_VALUE);
}


//=============================================================================
void  FA_UserHooks::timeval_conv_string(const _TIMEVAL_  &time_val,
					string  &time_str)
{
  struct tm  tm_val;
  time_t  t = time_val.tv_sec;
  localtime_r(&t, &tm_val);
  char  txt[100];
  strftime(txt, sizeof(txt), "%Y%m%d%H%M%S", &tm_val);
  time_str = txt;
  time_str += "000";
  /*
    sprintf(txt, "%03ld", time_val.tv_usec / 1000);
    time_str += txt;
  */
}


//=============================================================================
bool  FA_UserHooks::process_opelog_lot(const string  &type_id,
				       const string  &fname)
{
  opelog_tmp_fname = opelog_dir + "opened." + fname;
  opelog_fname = opelog_dir + fname;
  FILE  *fp = fopen(opelog_tmp_fname.c_str(), "w");

#if (Debug > 0)
  snprintf(buff, sizeof(buff), "open file '%s'.",
	   opelog_tmp_fname.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  if (!fp)
  {

#if (Debug > 0)
    ctrl().programCtrl().writeln(STDOUT, " ... failed.\n");
#endif

    return false;
  }

#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "\n");
#endif

  fprintf(fp,
	  "%-3.3s%1.1s%-18.18s%-8.8s%-13.13s%1.1s%-7.7s%-4.4s"
	  "%-9.9s%2.2s%-13.13s%-15.15s%2.2s%-14.14s%-14.14s%-14.14s%-14.14s"
	  "%-25.25s%-32.32s%-25.25s%4.4s%-9.9s%-9.9s%-8.8s%-8.8s%2.2s!",
	  type_id.c_str(),
	  test_mode.c_str(),
	  product_name.c_str(),
	  process_code.c_str(),
	  lot_id.c_str(),
	  "S",
	  tester_id.c_str(),
	  "P1",
	  foup_id.c_str(),
	  "",
	  "",
	  "",
	  wafer_size.c_str(),
	  lot_start_time.c_str(),
	  "",
	  "",
	  lot_end_time.c_str(),
	  tester_recipe.c_str(),
	  program_name.c_str(),
	  prober_recipe.c_str(),
	  stage_temp.c_str(),
	  loardboard_id.c_str(),
	  probecard_id.c_str(),
	  user_name.c_str(),
	  prober_user_id.c_str(),
	  num_wafer.c_str());
  fclose(fp);
  link(opelog_tmp_fname.c_str(), opelog_fname.c_str());
  unlink(opelog_tmp_fname.c_str());
  return true;
}


//=============================================================================
bool  FA_UserHooks::process_opelog_wafer(const string &type_id,
					 const string &fname)

{
  opelog_tmp_fname = opelog_dir + "opened." + fname;
  opelog_fname = opelog_dir + fname;
  FILE  *fp = fopen(opelog_tmp_fname.c_str(), "w");

#if (Debug > 0)
  snprintf(buff, sizeof(buff), "open file '%s'.",
	   opelog_tmp_fname.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  if (!fp)
  {

#if (Debug > 0)
    ctrl().programCtrl().writeln(STDOUT, " ... failed.\n");
#endif

    return false;
  }

#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "\n");
#endif

  fprintf(fp,
	  "%-3.3s%1.1s%-18.18s%-8.8s%-13.13s%1.1s%-7.7s%-4.4s"
	  "%-9.9s%2.2s%-13.13s%-15.15s%2.2s%-14.14s%-14.14s%-14.14s%-14.14s"
	  "%-25.25s%-32.32s%-25.25s%4.4s%-9.9s%-9.9s%-8.8s%-8.8s%2.2s%1.1s!",
	  type_id.c_str(),
	  test_mode.c_str(),
	  product_name.c_str(),
	  process_code.c_str(),
	  lot_id.c_str(),
	  "S",
	  tester_id.c_str(),
	  "P1",
	  foup_id.c_str(),
	  slot_number.c_str(),
	  wafer_id.c_str(),
	  wafer_number.c_str(),
	  wafer_size.c_str(),
	  lot_start_time.c_str(),
	  wafer_start_time.c_str(),
	  wafer_end_time.c_str(),
	  lot_end_time.c_str(),
	  tester_recipe.c_str(),
	  program_name.c_str(),
	  prober_recipe.c_str(),
	  stage_temp.c_str(),
	  loardboard_id.c_str(),
	  probecard_id.c_str(),
	  user_name.c_str(),
	  prober_user_id.c_str(),
	  num_remained_wafer.c_str(),
	  wafer_id_ready.c_str());
  fclose(fp);
  link(opelog_tmp_fname.c_str(), opelog_fname.c_str());
  unlink(opelog_tmp_fname.c_str());
  return true;
}


//=============================================================================
void  FA_UserHooks::get_tester_id()
{
  if (tester_id.empty())
  {
    FILE  *fp = fopen("/opt/ltx/site/tester_id.conf", "r");
    if (!fp) return;
    int  c;
    buff[0] = 0;
    while ((c = fgetc(fp)) != EOF)
    {
      if (!isspace(c)) break;
    }
    int  i;
    for (i = 0; i < 100; i++)
    {
      if (c == EOF || isspace(c))
      {
	break;
      }
      buff[i] = c;
      c = fgetc(fp);
    }
    buff[i] = 0;
    fclose(fp);
    tester_id = buff;
  }
}


//=============================================================================
void  FA_UserHooks::get_user_name()
{
  if (user_name.empty())
  {
    char  *p = getenv("USER");
    if (p) user_name = p;
  }
}


//=============================================================================
void  FA_UserHooks::read_user_option()
{
  user_option["PRODUCT_NAME"] = "";
  user_option["RECIPNAM"] = "";
  user_option["CATFILMK"] = "0";
  user_option["CATDIRE0"] = "";
  user_option["LOGFILMK"] = "0";
  user_option["LOGDIRE0"] = "";
  user_option["OPRFILMK"] = "0";
  user_option["OPRDIRE0"] = "";
  user_option["CONTACTN"] = "0";
  user_option["CONTACTP"] = "0";
  user_option["AZTRANS"] = "0";
  user_option["AZUPDIRE"] = "";

  string  fname = program_path + "test_conditions";

#if (Debug > 0)
  snprintf(buff, sizeof(buff), "read_user_option(): open file '%s'",
	   fname.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  FILE  *fp = fopen(fname.c_str(), "r");
  if (!fp)
  {

#if (Debug > 0)
    ctrl().programCtrl().writeln(STDOUT, " ... failed.\n");
#endif

    return;
  }

#if (Debug > 0)
  ctrl().programCtrl().writeln(STDOUT, "\n");
#endif

  int  c;
  int  state = 0;
  string  key, value;
  while ((c = fgetc(fp)) != EOF)
  {
    if (state < 0)
    {
      if (c == '\n') state = 0;
    }
    else if (state == 0)
    {
      if (c == '#')
      {
	state = -1;
      }
      else if (!isspace(c))
      {
	state++;
	key = c;
      }
    }
    else if (state == 1)
    {
      if (c == '#')
      {
	state = -1;
      }
      else if (c == '\n')
      {
	state = 0;
      }
      else if (isspace(c))
      {
	state++;
      }
      else
      {
	key += c;
      }
    }
    else if (state == 2)
    {
      if (c == '#')
      {
	state = -1;
      }
      else if (!isspace(c))
      {
	state++;
	value = c;
      }
    }
    else
    {
      if (c == '#')
      {
	state = -1;
	c = ' ';
      }
      if (isspace(c))
      {
	if (value.length() > 0) user_option[key] = value;
	state = (c == '\n') ? 0 : -1;
      }
      else
      {
	value += c;
      }
    }
    if (state < 3) value = "";
    if (state < 1) key = "";
  }
  fclose(fp);
  if (!key.empty() && !value.empty()) user_option[key] = value;

  product_name_alt = user_option["PRODUCT_NAME"];
  tester_recipe = user_option["RECIPNAM"];
  make_catefile = (user_option["CATFILMK"] == "0") ? false : true;
  cate_dir_base = user_option["CATDIRE0"];
  make_charfile = (user_option["LOGFILMK"] == "0") ? false : true;
  char_dir_base = user_option["LOGDIRE0"];
  make_opelog = (user_option["OPRFILMK"] == "0") ? false : true;
  opelog_dir_base = user_option["OPRDIRE0"];
  autoz_limit = user_option["CONTACTN"];
  autoz_pos_type = user_option["CONTACTP"];
  make_autoz_log = (user_option["AZTRANS"] == "0") ? false : true;
  autoz_log_dir_base = user_option["AZUPDIRE"];
}


//=============================================================================
void  FA_UserHooks::get_program_name()
{
  ctrl().getProgramPath(program_path);
  string::size_type  pos;
  pos = program_path.rfind(".");
  if (pos != string::npos) program_path.erase(pos);
  pos = program_path.rfind("/");
  if (pos != string::npos)
  {
    pos++;
    program_name = program_path.substr(pos);
    program_path.erase(pos);
  }
}


//=============================================================================
void  FA_UserHooks::get_node_name()
{
  ctrl().getEvxaExpression("TestProgData.TcName", node_name, EVX_SHOW_VALUE);
}


//=============================================================================
void  FA_UserHooks::get_object_name()
{
  ctrl().getEvxaExpression("TestProgData.ObjName", object_name,
			   EVX_SHOW_VALUE);
}


//=============================================================================
void  FA_UserHooks::set_output_directories()
{
  if (cate_dir_base.length() > 0)
  {
    if (cate_dir_base[0] != '/')
    {
      cate_dir_base = program_path + cate_dir_base;
    }
    cate_dir_base += '/';
  }
  if (char_dir_base.length() > 0)
  {
    if (char_dir_base[0] != '/')
    {
      char_dir_base = program_path + char_dir_base;
    }
    char_dir_base += '/';
  }
  if (opelog_dir_base.length() > 0)
  {
    if (opelog_dir_base[0] != '/')
    {
      opelog_dir_base = program_path + opelog_dir_base;
    }
    opelog_dir_base += '/';
  }
  if (autoz_log_dir_base.length() > 0)
  {
    if (autoz_log_dir_base[0] != '/')
    {
      autoz_log_dir_base = program_path + autoz_log_dir_base;
    }
    autoz_log_dir_base += '/';
  }
}


//=============================================================================
bool  FA_UserHooks::query_ur0204_info()
{
  if (!ctrl().invoke(gpib_query, "ur0204")) return false;
  ur0204 = ctrl().get(gpib_query);
  if (ur0204.length() < 2 || strncmp(ur0204.c_str(), "ur", 2) != 0)
  {
    return false;
  }
  ur0204.erase(0, 2);

  int  len = ur0204.length();
  if (len < 2 || strncmp(&(ur0204.c_str()[len - 2]), "um", 2) != 0)
  {
    return false;
  }
  ur0204.erase(len - 2);
  return true;
}


//=============================================================================
bool  FA_UserHooks::query_f1_info()
{
  if (!ctrl().invoke(gpib_query, "f1")) return false;
  actual_temp = ctrl().get(gpib_query);
  string_conv_float(actual_temp, 4);
  return true;
}


//=============================================================================
void  FA_UserHooks::prepare_ope_vars(vector<OperatorVariable> &ope_vars)
{
  //ctrl().programCtrl().writeln(STDOUT, "prepare_ope_vars()\n");
  if (ope_vars.size() == 0) return;
  int  numOpVars = ctrl().programCtrl().getNumOpVars();
  OpVarStruct  *opVarList = ctrl().programCtrl().getOpVarList();
  vector<int>  is_exist(ope_vars.size());
  for (unsigned int i = 0; i < is_exist.size(); i++) is_exist[i] = 0;
  for (int i = 0; i < numOpVars; i++)
  {
    for (unsigned int j = 0; j < ope_vars.size(); j++)
    {
      if (ope_vars[j].name() == opVarList[i].name) is_exist[j] = 1;
    }
  }
  int  num_add = 0;
  for (unsigned int i = 0; i < is_exist.size(); i++)
  {
    if (!is_exist[i]) num_add++;
  }

  if (num_add > 0)
  {
    OpVarStruct  new_opVarList[numOpVars + num_add];
    memcpy(new_opVarList, opVarList, sizeof(OpVarStruct) * numOpVars);
    int  i = numOpVars;
    for (unsigned int j = 0; j < is_exist.size(); j++, i++)
    {
      if (!is_exist[j])
      {
        /*
	  snprintf(buff, sizeof(buff), "prepare_ope_vars(): add '%s'\n",
	  ope_vars[j].name().c_str());
	  ctrl().programCtrl().writeln(STDOUT, buff);
	  // */

	  char  *value = (char *)ope_vars[j].value().c_str();
	  new_opVarList[i].name = (char *)ope_vars[j].name().c_str();
	  new_opVarList[i].value_expression = value;
	  new_opVarList[i].value_value = value;
	  new_opVarList[i].value_multivalue = value;
	  new_opVarList[i].value_multirange = value;
	  new_opVarList[i].comment = "";
	  new_opVarList[i].direction = 0;
	  new_opVarList[i].mode = 0;
	  new_opVarList[i].internal = 0;
      }
    }
    ctrl().programCtrl().setOpVarList(new_opVarList, numOpVars + num_add);
  }

  for (unsigned int i = 0; i < is_exist.size(); i++)
  {
    if (is_exist[i])
    {
      ctrl().setEvxaExpression(ope_vars[i].name(), ope_vars[i].value());
    }
  }
}


//=============================================================================
int  create_directory(const string &path)
{
  if (path.empty()) return 0;
  char  buff[path.length() + 1];
  char  *p = &buff[1];
  strcpy(buff, path.c_str());
  struct stat  file_status;
  for (; *p; p++)
  {
    if (*p == '/')
    {
      *p = 0;
      if (stat(buff, &file_status) == 0)
      {
	if (!S_ISDIR(file_status.st_mode)) return 1;
      }
      else if (errno == ENOENT)
      {
	if (mkdir(buff, 0777) != 0) return 1;
      }
      *p = '/';
    }
  }
  if (stat(buff, &file_status) == 0)
  {
    if (!S_ISDIR(file_status.st_mode)) return 1;
  }
  else if (errno == ENOENT)
  {
    if (mkdir(buff, 0777) != 0) return 1;
  }
  return 0;
}


//=============================================================================
void  FA_UserHooks::initialize_variables()
{
  if (initialized) return;
  get_object_name();
  get_tester_id();
  get_user_name();
  get_program_name();
  //get_object_name();
  read_user_option();
  set_output_directories();
  cleaned = false;
  first_test_of_wafer = false;
  for (int i = 0; i < num_dlog_rows; i++) saved_dlog_filters[i] = "";

#if (Debug > 0)
  snprintf(buff, sizeof(buff),
	   "  tester_id = '%s'\n"
	   "  node_name = '%s'\n"
	   "  user_name = '%s'\n"
	   "  program_name = '%s'\n"
	   "  program_path = '%s'\n"
	   "  object_name = '%s'\n"
	   "  cate_dir_base = '%s'\n"
	   "  char_dir_base = '%s'\n"
	   "  opelog_dir_base = '%s'\n\n",
	   tester_id.c_str(),
	   node_name.c_str(),
	   user_name.c_str(),
	   program_name.c_str(),
	   program_path.c_str(),
	   object_name.c_str(),
	   cate_dir_base.c_str(),
	   char_dir_base.c_str(),
	   opelog_dir_base.c_str());
  ctrl().programCtrl().writeln(STDOUT, buff);
#endif

  vector<OperatorVariable>  ope_vars;
  ope_vars.push_back(OperatorVariable(autoz_enable_log_var_name,
				      make_autoz_log ? "TRUE" : "FALSE"));
  ope_vars.push_back(OperatorVariable(autoz_limit_var_name, autoz_limit));
  ope_vars.push_back(OperatorVariable(autoz_pos_type_var_name,
				      (autoz_pos_type == "0") ? "0" : "1"));
  ope_vars.push_back(OperatorVariable(autoz_offset_var_name, ""));
  ope_vars.push_back(OperatorVariable(autoz_dispersion_var_name, ""));
  ope_vars.push_back(OperatorVariable(prober_status_var_name, "FALSE"));
  prepare_ope_vars(ope_vars);

  initialized = true;
}


//=============================================================================
void  FA_UserHooks::process_autoz_log()
{
  const char  temp_fname[] = "/tmp/AutoAlignZ_TemporaryFile.log";

  if (!autoz_log_file.empty())
  {
    struct stat  file_status;
    if (stat(temp_fname, &file_status) != 0 || !S_ISREG(file_status.st_mode))
    {
      ctrl().programCtrl().writeln(
	  STDOUT,
	  "ERROR: unable to find temporary file for auto contact.\n");
      return;
    }
    FILE  *temp = fopen(temp_fname, "r");
    if (!temp)
    {
      ctrl().programCtrl().writeln(
	  STDOUT,
	  "ERROR: unable to open temporary file for auto contact.\n");
      return;
    }
    string  autoz_log_dir = autoz_log_dir_base + lot_id + "/";
    create_directory(autoz_log_dir);
    autoz_log_file += foup_id;
    string  autoz_log_path = autoz_log_dir + autoz_log_file;
    string  autoz_log_temp_path = autoz_log_dir + "opened." + autoz_log_file;

    FILE  *fp = fopen(autoz_log_temp_path.c_str(), "w");
    if (!fp)
    {
      snprintf(buff, sizeof(buff),
	       "ERROR: unable to open temporary file '%s' for auto contact.\n",
	       autoz_log_temp_path.c_str());
      ctrl().programCtrl().writeln(STDOUT, buff);
      return;
    }

    fprintf(fp,
	    "AZL"
	    "%1.1s"
	    "%-18.18s"
	    "%-8.8s"
	    "%-13.13s"
	    "%1.1s"
	    "%-7.7s"
	    "%-4.4s"
	    "%-9.9s"
	    "%2.2s"
	    "%-13.13s"
	    "%-15.15s"
	    "%2.2s"
	    "%-14.14s"
	    "%-14.14s"
	    "%-14.14s"
	    "%-14.14s"
	    "%-25.25s"
	    "%-32.32s"
	    "%-25.25s"
	    "%4.4s"
	    "%-9.9s"
	    "%-9.9s"
	    "%-8.8s"
	    "%-8.8s"
	    "%2.2s"
	    "!",
	    test_mode.c_str(),
	    product_name.c_str(),
	    process_code.c_str(),
	    lot_id.c_str(),
	    "S",
	    tester_id.c_str(),
	    "P1",
	    foup_id.c_str(),
	    "",
	    "",
	    "",
	    wafer_size.c_str(),
	    lot_start_time.c_str(),
	    "",
	    "",
	    "",
	    tester_recipe.c_str(),
	    program_name.c_str(),
	    prober_recipe.c_str(),
	    stage_temp.c_str(),
	    loardboard_id.c_str(),
	    probecard_id.c_str(),
	    user_name.c_str(),
	    prober_user_id.c_str(),
	    num_wafer.c_str());
    int  c;
    while ((c = fgetc(temp)) != EOF) fputc(c, fp);
    fclose(temp);
    fclose(fp);
    link(autoz_log_temp_path.c_str(), autoz_log_path.c_str());
    unlink(autoz_log_temp_path.c_str());
    autoz_log_file = "";
  }
  unlink(temp_fname);
}
