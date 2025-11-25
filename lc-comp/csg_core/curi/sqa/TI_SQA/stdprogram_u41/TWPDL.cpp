/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TWPDL.cpp                         ***/
/***                    Description: TWPDL source file               ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <map>

#include "TWPDL.h"
#define EV_DIM(aa) (sizeof(aa)/sizeof(aa[0])) 

static std::map<std::string, int> ti_LogRowLU;

bool IsBlankStr( const char* datastr )
{
  return(strspn(datastr, " ") == strlen(datastr));
}

Log GetLog(Log logptr, TWPDLColConfigType *colconfig, int numcol, const char* recname, const char* titlestr )
{
  if (!logptr.Valid()) {                              
    logptr = Log::Create(recname);                 //Create a Log Object 	 
    if ((logptr.Valid()) && (logptr.GetNumberOfColumns() < evLogDataTWDataType)) {
                                                               //need to create and initialize the log object 
      logptr.SetTitle(titlestr);
      LogColumnInfo info;
      for(int ii = 0; ii < numcol; ii++) {
	info.Name = colconfig[ii].Str;
	info.Type = colconfig[ii].Type;
	if((info.Name == "Name") || (info.Name == "Units"))
	  info.Siteless = true; 
	else
	  info.Siteless = false;
        logptr.SetColumnInfo(colconfig[ii].Col, info);
      }
    }
  }
  return logptr;
}

int AddLogRow (Log &log, const char *Name, const char *units)
{
  if (Name != NULL) {
    if (!IsBlankStr(Name)) {
      if (strlen(Name) <= TWNameLen)
      {
	StringS SV_Name;
	SV_Name = Name; 
	int row = log.GetNumberOfRows(NO_SITES, evLogDataName); 
        if (row >= 0) {
          log.SetValue (NO_SITES, evLogDataName, row, SV_Name); 
          if (units != NULL){
	    StringS SV_Units;
	    SV_Units = units;			  
            log.SetValue (NO_SITES, evLogDataUnits, row, SV_Units);
	  }
	  return row;
        }
        else {
            fprintf(stdout, "TWPDL error, row = %d.\n", row);
            return -1;
        }
      }
      else {
          fprintf(stdout, "TWPDL Name %s is >%d characters. No data will be logged.\n", Name, TWNameLen);
          return -1;
      }
    }
    else {
        fprintf(stdout, "TWPDL Name %s is BLANK. No data will be logged.\n", Name);
        return -1;
    }
  }
  else {
      fprintf(stdout, "TWPDL Name is NULL. No data will be logged.\n");
      return -1;
  }
}

int FindLogRow (Log &log, const char* Name, const char* units, SITE site = SITE_1 , bool newrow = true)
{
  if (Name != NULL) {
    std::map<std::string, int>::iterator it1 = ti_LogRowLU.find(Name);
    if (it1 != ti_LogRowLU.end())
      return it1 -> second;
    int row = log.FindRow (evLogDataName, (StringS)Name, NO_SITES);
    if (row < 0) {
      if (newrow) {
	row = AddLogRow (log, Name, units);
    	ti_LogRowLU[Name] = row;
      }
    }
    return row;
  }
  return -1;
}

int CheckLogRow (Log &log, const char *Name, const char *units, SITE site = SITE_1, bool newrow = true)
{
  if (Name != NULL) {
    std::map<std::string, int>::iterator it1 = ti_LogRowLU.find(Name);
    if (it1 != ti_LogRowLU.end())
      return it1 -> second;
    int row = log.GetNumberOfRows (NO_SITES, evLogDataName) - 1;
    if (row >= 0) {
      BasicVar logVal = log.GetValue(evLogDataName,row);      
      StringS rowname = logVal.GetStringS();
      if (rowname != (StringS)Name)  {
        row = AddLogRow (log, Name, units);
    	ti_LogRowLU[Name] = row;
      }
    }
    else {
  	  row = AddLogRow (log, Name, units);
    	  ti_LogRowLU[Name] = row;
    }
    return row;
  }
  return -1;
}

bool LogData (Log logptr, const char* Name, int logval, const char* units = NULL, SITE site = SITE_1)
{
  if ((logptr.Valid()) && (Name != NULL)) {
    int row = FindLogRow (logptr, Name, units, NO_SITES); 
    if (row >= 0) { 
      StringS valstr_sv;
      char valstr[TWValStrLen];
      sprintf(valstr, "%d", logval);
      valstr_sv = valstr; 
      logptr.SetValue (site, evLogDataValue, row, valstr_sv); 
      return true;
    }
  }
  return false;
}

bool LogData (Log logptr, const char *Name, float logval, int type, const char *units = NULL,  SITE site = SITE_1)
{
  if ((logptr.Valid()) && (Name != NULL)) {
    int row = CheckLogRow (logptr, Name, units);
    if (row >= 0) {
      logptr.SetValue (site, evLogDataTWDataType, row, (IntS)type); 
      double valcopy = logval;
      char valstr[TWValStrLen];
      sprintf(valstr, "%e", valcopy);
      StringS valstr_sv;
      valstr_sv = valstr;
      logptr.SetValue (site, evLogDataValue, row, valstr_sv); 
      return true;
    }
  }
  return false;
}

bool LogData (Log logptr, const char *Name, int logval, int type, const char *units = NULL,  SITE site = SITE_1)
{
  if ((logptr.Valid()) && (Name != NULL)) {
    int row = CheckLogRow (logptr, Name, units);
    if (row >= 0) {
      logptr.SetValue (site, evLogDataTWDataType, row, (IntS)type);
      char valstr[TWValStrLen];
      sprintf(valstr, "%d", logval);
      StringS valstr_sv;
      valstr_sv = valstr;
      logptr.SetValue (site, evLogDataValue, row, valstr_sv); 
      return true;
    }
  }
  return false;
}

bool LogData (Log logptr, const char *Name, const char* logval, int type, const char *units = NULL,  SITE site = SITE_1)
{
  if ((logptr.Valid()) && (Name != NULL) && (logval != NULL)) {
    if (!IsBlankStr(logval)) {
      if (strlen(logval) <= TWValStrLen) {
        int row = CheckLogRow (logptr, Name, units);
        if (row >= 0) {
          logptr.SetValue (site, evLogDataTWDataType, row, (IntS)type);
          char valstr[TWValStrLen+2];
          StringS valstr_sv;
  	  if ((logval[0] == '[') && (logval[strlen(logval)-1] == ']'))
  	    sprintf(valstr, "%s", logval);
  	  else
  	    sprintf(valstr, "\"%s\"", logval);
          valstr_sv = valstr;
          logptr.SetValue (site, evLogDataValue, row, valstr_sv); 
          return true;
        }
      }
      else {
  	fprintf(stdout, "TWPDL Value %s is > %d characters. No data will be logged.\n", logval, TWValStrLen);
      }
    }
  }
  return false;
}

void ClearDataTable()
{
  //Clear the data table, if it is not already cleared 
  Log DataRecordLog = Log::Find(TWPDLRecordName);
  if (DataRecordLog != UTL_VOID && DataRecordLog.GetNumberOfColumns() >= evLogDataTWDataType) {  
    int Nrow = DataRecordLog.GetNumberOfRows(NO_SITES, evLogDataName);
    if(Nrow >0)
      for (int row = 0; row < Nrow; row++)
        DataRecordLog.Clear(-1,row);   //Clear the data on columns of this row
    ti_LogRowLU.clear();
  }
}

void MakeTWPDLControlTable(Log logptr, SITE site)
{
  if (!TWPDLControlInitialized[site]) {
    TWPDLControlInitialized[site] = true;
    int ii;
    for (ii=0; ii< EV_DIM(TWPDLControlVars); ii++) {
      LogData(logptr, TWPDLControlVars[ii], 0, NULL, site);
    }
  }
}

Log SetTWPDLControlData(Log logptr, int freq, EnumS<TWDataType> datatype, SITE site)
{
  Log ret;
  if (!logptr.Valid()) {
    ret = GetLog(logptr, TWPDLControlColConfig, EV_DIM(TWPDLControlColConfig), TWPDLControlName, "TWPDL Control");
  }
  else 
    ret = logptr;

  MakeTWPDLControlTable(ret, site);

  if (ret.Valid()) {
    LogData(ret, "TWPDLInit", 1, NULL, site);
    LogData(ret, TWPDLControlVars[datatype], freq, NULL, site);
  }
  return ret;
}

BoolM TWPDLInitialize(IntS frequency, EnumS<TWDataType> TWdatatype)
{
  BoolM status;	
  if(!TWPDLData.Valid())                                                 // If a data table has not been built, initialize one 
    TWPDLData = GetLog(TWPDLData, TWPDLColConfig, EV_DIM(TWPDLColConfig), TWPDLRecordName, "TestWare PDL Data");
  if(!TWPDLPMsgData.Valid())                                                 //If a Pmsg table has not been built, initialize one 
    TWPDLPMsgData = GetLog(TWPDLPMsgData, TWPDLColConfig, EV_DIM(TWPDLColConfig), TWPDLPRecordName, "TestWare PDL PMsg Data");
  ClearDataTable(); //If a data table already exists, clear it 
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;	       
  for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
    EVs_site = site_iter.GetValue();
    if((TWPDLControlData = SetTWPDLControlData(TWPDLControlData, frequency, TWdatatype, EVs_site)).Valid())
      status[EVs_site] = true;
    else
      status[EVs_site] = false;
  }
  return status;	  

}

BoolM TWPDLDataLogNewUnit(IntS unitnum)
{
  BoolM status;
  int dtypeloop, divisor;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 
  IntM sernum;
  StringS valstr_sv;
  StringM divisor_str;
  BasicVar logVal;

  ClearDataTable();                                 //If a data table already exists, clear it 

  Log ControlLog = Log::Find(TWPDLControlName);             //Open the PDL control record 
  TWPDLControlData = ControlLog;

  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;	       

  if (ControlLog.GetNumberOfColumns() >= evLogDataValue) {  //If columns are built, record is ready for use 
    sernum = (unitnum == 0) ? TestProg.GetCurrentSerial() : unitnum;
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      for (dtypeloop = TWMinimumData; dtypeloop < lastTWDataType; dtypeloop++) {
	logVal = ControlLog.GetValue(evLogDataValue, dtypeloop);
        divisor_str = logVal.GetStringM();
	divisor = atoi(divisor_str[EVs_site]);
	if(divisor == 0){
          ControlLog.SetValue(EVs_site, evLogDataValue, dtypeloop+rowindexoffset, (StringS)"0");      //If VolumeDial not set, no Logging   
        }
        else{
          div_t divres = div(sernum[EVs_site], divisor); 
	  if (divres.rem == 0) 
            ControlLog.SetValue(EVs_site, evLogDataValue, dtypeloop+rowindexoffset, (StringS)"1");    //This unit gets logged at this volume 
          else
            ControlLog.SetValue(EVs_site, evLogDataValue, dtypeloop+rowindexoffset, (StringS)"0");    // This unit does not get logged        
        }
      } //end of dtypeloop

      char valstr[16];
      sprintf(valstr, "%d", (int)sernum[EVs_site]);
      valstr_sv = valstr; 
      ControlLog.SetValue(EVs_site, evLogDataValue, TWPDLSerialNumber, valstr_sv);     // Log serial number of unit            
      status[EVs_site] = true;
    } //end of site loop 
    return status;
  }
  else {
    fprintf(stdout, "WARNING : TWPDL not initialized. Use TWPDLInitialize first.\n");
    return false;
  }
}

BoolM TWPDLDataLogRealVariable(StringS name, StringS units, FloatM value, EnumS<TWDataType> TWdatatype)
{
  BoolM status;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 

  Log ControlLog = Log::Find(TWPDLControlName);    //get a pointer to the control record             
  TWPDLControlData = ControlLog;

  Log DataRecordLog = Log::Find(TWPDLRecordName);	         //get a pointer to the data record                
  TWPDLData = DataRecordLog;
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;	       

  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue){  //If columns are built, record is ready for use 
    BasicVar logVal = TWPDLControlData.GetValue(evLogDataValue, TWdatatype+rowindexoffset);
    StringM control_str = logVal.GetStringM();
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      if (atoi(control_str[EVs_site]) == 1) {        //OK to log 
	        status[EVs_site] = LogData(TWPDLData, name, (float)value[EVs_site], (int) TWdatatype, NULL, EVs_site);
      }
    }
    return status;
  }
  else 
    return false;

}

BoolM TWPDLDataLogVariable(StringS name, IntM value, EnumS<TWDataType> TWdatatype)
{
  BoolM status;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 

  Log ControlLog = Log::Find(TWPDLControlName);    //get a pointer to the control record             
  TWPDLControlData = ControlLog;

  Log DataRecordLog = Log::Find(TWPDLRecordName);           //get a pointer to the data record                
  TWPDLData = DataRecordLog;
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;

  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue){  //If columns are built, record is ready for use 
    BasicVar logVal = TWPDLControlData.GetValue(evLogDataValue, TWdatatype+rowindexoffset);
    StringM control_str = logVal.GetStringM();
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      if (atoi(control_str[EVs_site]) == 1) {        //OK to log 
	status[EVs_site] = LogData(TWPDLData, name, (int)value[EVs_site], (int) TWdatatype, NULL, EVs_site);
      }
    }
    return status;
  }
  else 
    return false;

}

BoolM TWPDLDataLogText(StringS name, StringM value, EnumS<TWDataType> TWdatatype)
{
  BoolM status;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 

  Log ControlLog = Log::Find(TWPDLControlName);    // get a pointer to the control record             
  TWPDLControlData = ControlLog;

  Log DataRecordLog = Log::Find(TWPDLRecordName);	         //get a pointer to the data record                
  TWPDLData = DataRecordLog;
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;

  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue){  //If columns are built, record is ready for use 
    BasicVar logVal = TWPDLControlData.GetValue(evLogDataValue, TWdatatype+rowindexoffset);
    StringM control_str = logVal.GetStringM();
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      if (atoi(control_str[EVs_site]) == 1) {        //OK to log 
	status[EVs_site] = LogData(TWPDLData, name, (const char*)value[EVs_site], (int) TWdatatype, NULL, EVs_site);
      }
    }
    return status;
  }
  else
    return false;

}

BoolM TWPDLDataLogDieID(StringM LOT, IntM WAFER, IntM X, IntM Y, StringM MISC, StringM Checkbits, StringM Register, StringM FABID, StringM WAFERID, EnumS<TWDataType> TWdatatype)
{
  BoolM status;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 

  Log ControlLog = Log::Find(TWPDLControlName);    // get a pointer to the control record             
  TWPDLControlData = ControlLog;

  Log DataRecordLog = Log::Find(TWPDLRecordName);	         //get a pointer to the data record                
  TWPDLData = DataRecordLog;
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;	       


  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue){  //If columns are built, record is ready for use 
    BasicVar logVal = TWPDLControlData.GetValue(evLogDataValue, TWdatatype+rowindexoffset);
    StringM control_str = logVal.GetStringM();
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      if (atoi(control_str[EVs_site]) == 1) {        //OK to log 
        bool r1 = LogData(TWPDLData, "DEVLOT",	LOT[EVs_site],	     (int) TWdatatype, NULL, EVs_site);
        bool r2 = LogData(TWPDLData, "DEVWAFID",  WAFERID[EVs_site],   (int) TWdatatype, NULL, EVs_site);
        bool r3 = LogData(TWPDLData, "DEVWAF",	WAFER[EVs_site],     (int) TWdatatype, NULL, EVs_site);
        bool r4 = LogData(TWPDLData, "DEVFAB",	FABID[EVs_site],     (int) TWdatatype, NULL, EVs_site);
        bool r5 = LogData(TWPDLData, "DEVX",  	X[EVs_site],  	     (int) TWdatatype, NULL, EVs_site);
        bool r6 = LogData(TWPDLData, "DEVY",  	Y[EVs_site],  	     (int) TWdatatype, NULL, EVs_site);
        bool r7 = LogData(TWPDLData, "DEVMISC",	MISC[EVs_site],	     (int) TWdatatype, NULL, EVs_site);
        bool r8 = LogData(TWPDLData, "DEVCB", 	Checkbits[EVs_site], (int) TWdatatype, NULL, EVs_site);
        bool r9 = LogData(TWPDLData, "DEVREG",	Register[EVs_site],  (int) TWdatatype, NULL, EVs_site);
        status[EVs_site] = r1 || r2 || r3 || r4 || r5 || r6 || r7 || r8 || r9;
		  
      }
    }
    return status;
  }
  else
    return false;

}

BoolM TWPDLDataLogC035DieID(StringM LOT, IntM WAFER, IntM X, IntM Y, StringM MISC, StringM Checkbits, StringM Register, StringM FABID, StringM WAFERID, StringM DesRev, StringM TestCode, StringM MemRepair, StringM Reserved, StringM EFuseSuccess,  EnumS<TWDataType> TWdatatype)
{
  BoolM status;
  int rowindexoffset = (int) lastTWDataType;       //Number of TWDataTypes in list, will point to row numbers of "OK" values 

  Log ControlLog = Log::Find(TWPDLControlName);    // get a pointer to the control record             
  TWPDLControlData = ControlLog;

  Log DataRecordLog = Log::Find(TWPDLRecordName);	         //get a pointer to the data record                
  TWPDLData = DataRecordLog;
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;

  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue){  //If columns are built, record is ready for use 
    BasicVar logVal = TWPDLControlData.GetValue(evLogDataValue, TWdatatype+rowindexoffset);
    StringM control_str = logVal.GetStringM();
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      if (atoi(control_str[EVs_site]) == 1) {        //OK to log 
        bool r1 =  LogData(TWPDLData, "DEVLOT",	  LOT[EVs_site],	      (int) TWdatatype, NULL, EVs_site);
        bool r2 =  LogData(TWPDLData, "DEVWAFID",   WAFERID[EVs_site],      (int) TWdatatype, NULL, EVs_site);
        bool r3 =  LogData(TWPDLData, "DEVWAF", 	WAFER[EVs_site],	(int) TWdatatype, NULL, EVs_site);
        bool r4 =  LogData(TWPDLData, "DEVFAB", 	FABID[EVs_site],	(int) TWdatatype, NULL, EVs_site);
        bool r5 =  LogData(TWPDLData, "DEVX",		X[EVs_site],		    (int) TWdatatype, NULL, EVs_site);
        bool r6 =  LogData(TWPDLData, "DEVY",		Y[EVs_site],		    (int) TWdatatype, NULL, EVs_site);
        bool r7 =  LogData(TWPDLData, "DEVMISC",	MISC[EVs_site], 	    (int) TWdatatype, NULL, EVs_site);
        bool r8 =  LogData(TWPDLData, "DEVCB",  	Checkbits[EVs_site],	(int) TWdatatype, NULL, EVs_site);
        bool r9 =  LogData(TWPDLData, "DEVREG", 	Register[EVs_site],	(int) TWdatatype, NULL, EVs_site);
        bool r10 = LogData(TWPDLData,"DEVDESREV",   DesRev[EVs_site],	    (int) TWdatatype, NULL, EVs_site);
        bool r11 = LogData(TWPDLData,"DEVTESTCODE", TestCode[EVs_site],     (int) TWdatatype, NULL, EVs_site);
        bool r12 = LogData(TWPDLData,"DEVMEMREPAIR",MemRepair[EVs_site],    (int) TWdatatype, NULL, EVs_site);
        bool r13 = LogData(TWPDLData,"DEVRESERVED", Reserved[EVs_site],     (int) TWdatatype, NULL, EVs_site);
        bool r14 = LogData(TWPDLData,"DEVSUCCESS",  EFuseSuccess[EVs_site], (int) TWdatatype, NULL, EVs_site);          
        status[EVs_site] = r1 || r2 || r3 || r4 || r5 || r6 || r7 || r8 || r9 || r10 || r11 || r12 || r13 || r14;
      }
    }
    return status;
  }
  else
    return false;

}

BoolM TWPDLDataLogPrint()
{
  BoolM status;  
  char valstr[1024];
  char namestr[1024];

  Log ControlLog = Log::Find(TWPDLControlName);                
  TWPDLControlData = ControlLog;
  
  Log DataRecordLog = Log::Find(TWPDLRecordName);	         //get a pointer to the data record                
  TWPDLData = DataRecordLog;

  
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site;
  
  int ctlrow = FindLogRow(TWPDLControlData, "TWPDLSerialNumber", NULL, NO_SITES, false);

  BasicVar logSVal = TWPDLControlData.GetValue(evLogDataValue, ctlrow);
  StringM sernum_str = logSVal.GetStringM();

  if (TWPDLData.GetNumberOfColumns() >= evLogDataValue) {    // If columns are built, record is ready for use
    for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
      EVs_site = site_iter.GetValue();
      int Nrow = TWPDLData.GetNumberOfRows(EVs_site, evLogDataValue);
      int sernum = atoi(sernum_str[EVs_site]);

      fprintf(stdout, "\n\n\n                    TWPDLData\n");
      fprintf(stdout, "==================================================\n");
      fprintf(stdout, "Unit Ser Num : %6d    \n", sernum);
		
      for (int row = 0; row < Nrow; row++) {
	BasicVar logVal = TWPDLData.GetValue(evLogDataValue, row);
	StringM val = logVal.GetStringM(); 	  
        if (val[EVs_site] != NULL)
          strcpy(valstr, val[EVs_site]);
        else      
          strcpy(valstr, "");
      
        const char *name;
        if (strlen(valstr) > 0){                               // TEMPORARY BECAUSE CLEAR DOES NOT WORK RIGHT
          BasicVar logName = TWPDLData.GetValue(evLogDataName, row);
	  StringS name = logName.GetStringS();
          if(name != NULL)
            strcpy(namestr, name);
          else
            strcpy(namestr, "");
	            
          fprintf(stdout, "Name = %s Value = %s \n", namestr, valstr); 
        }
      }
    }
    return true;
  }
  else 
    return false;

} 

