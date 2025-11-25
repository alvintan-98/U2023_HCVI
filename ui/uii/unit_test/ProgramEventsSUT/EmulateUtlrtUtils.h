////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  
// Module: 
//
////////////////////////////////////////////////////////////////////////////////
#pragma once



//                 slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnly
typedef std::tuple<int, std::string, std::string, bool, bool, bool, bool, bool, bool, bool, bool> slot_attr_type;

const char *local_feng (double value);


// ***************************************************************************** 

double EmulateLot(int num_td, vector<UTL::EndOfTestStruct> &EOTs, UTL::BinInfoArrayStruct &binInfo, UTL::BinCountStruct &Passes, UTL::BinCountStruct &Fails, UTL::HWBinInfoArrayStruct &hwBinInfo);

double EmulateSubstrateLot(vector<vector<UTL::EndOfTestStruct>> &EOTs, vector<UTL::BinInfoArrayStruct> &binInfo, vector<UTL::BinCountStruct> &Passes, vector<UTL::BinCountStruct> &Fails, 
                           vector<UTL::HWBinInfoArrayStruct> &hwBinInfo, bool is_strip, int num_wafer, int num_td, int dir, bool use_meter, int waferNumPartial = -1, int tdPartial = -1, bool deselectAllSites = false);

double EmulateProgramLoadEvent(bool doModeChange, bool isLoad, bool isStart);

std::vector<std::pair<std::string, std::string> > SetupDlog(const std::vector<slot_attr_type> &slots, const char *lotid, const char *sublotid, const char *phid, bool enable_tsr, int num_func_fails, int num_scan_fails, const char *waferid = NULL);

