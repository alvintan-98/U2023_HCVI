/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include <stdio.h>
#include <string>
#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

extern bool LtxSoftwareUnitTest;

#define MAX_LOG_FILE_SIZE 160000000
FILE * log_fd=NULL;
FILE * error_log_fd=NULL;
FILE * io_log_fd=NULL;
FILE * startUp_log_fd=NULL;
std::string logFileName;
std::string IOLogFileName;
std::string ERRORLogFileName;
std::string startupLogFileName;
std::string lastIN;
static std::string fileName = "";
static bool doLog=false;//true;
static std::string testerName;

static unsigned testNum=0;
static unsigned logEvent=0;
static bool dataviewerOn=false;
bool IOLogOn=false;//true;

void incLogTestCount(void){
  testNum++;
  if(testNum>999)
    testNum=1;
  logEvent=0;
}
#include <sstream>
//logName should be awgnh or rfnh or dignh
void setLogFileName(std::string logName){
  fileName.assign("/");
  fileName.append(logName);
 
  const char* testerVar = getenv( "LTX_TESTER" );
  std::stringstream mystream;
  if( (testerVar !=NULL ) )
  {
  	std::string tmp(testerVar);
	testerName = tmp;
  }
    else testerName =  "NO TESTER NAME";

}

void turnLogOff(void){
  doLog=false;
}
void turnLogOn(void){
  doLog=true;
}
bool isLogOn(void){
  return doLog;
}
void turnDataviewerOff(void){
  dataviewerOn=false;
}
void turnDataviewerOn(void){
  dataviewerOn=true;
}
bool isDataviewerOn(void){
  return dataviewerOn;
}
void turnIOLogOff(void){
  IOLogOn=false;
}
void turnIOLogOn(void){
  IOLogOn=true;
}

void logStatus( const char *format, ...)
{
  va_list ap;
  char temp[10000] = "";
  char string[10000] = "";
  int len = 0;
  int saveLen;
  static std::string myFileName;
  if(doLog==false){
    return;
  }
  static bool firstPass=true;
  if(firstPass){
    myFileName.assign(fileName);
    firstPass=false;
  }
  static bool f=true;
  if(f){
    if (getenv("RFNH_LOG_OFF")){
      printf("RFNH_LOG_OFF is set Turning logging off \n");

      doLog=false;
    }
    f=false;
  }

  time_t result;
  if( myFileName.compare("") != 0){
    if(log_fd==NULL){
      std::string name = getenv("HOME");
      name+=myFileName;
      name += ".log";
      logFileName=name;
      log_fd = fopen(name.c_str(), "a+"); 
    }
    if(io_log_fd==NULL){
      std::string name = getenv("HOME");
      name+=myFileName;
      name += "IO.log";
      IOLogFileName=name;
      io_log_fd = fopen(name.c_str(), "a+"); 
    }
    if(error_log_fd==NULL){
      std::string name = getenv("HOME");
      name+=myFileName;
      name += "Err.log";
      ERRORLogFileName=name;
      error_log_fd = fopen(name.c_str(), "a+"); 
    }
    if(startUp_log_fd==NULL){
      std::string name = getenv("HOME");
      name+=myFileName;
      name += "SU.log";
      startupLogFileName=name;
      startUp_log_fd = fopen(name.c_str(), "a+"); 
    }
  }
  result = time(NULL);
  snprintf(temp, sizeof(temp), "%s %s ", testerName.c_str(), asctime(localtime(&result)));   //returns Sun Sep 16 01:03:52 1973\n\0
  
  //remove \n
  char *p;
  p=strchr(temp,'\n');
  if(p)
    *p='\0';
  snprintf(string, sizeof(string), "%s  T=%03d E=%5d ", temp, testNum, logEvent);
  saveLen = len = strlen(string);
  
  va_start(ap,format);
  vsnprintf(&string[len], 100000 - len - 1, format, ap);
  va_end(ap);

  snprintf(temp, sizeof(temp), "%s", string);
  //If log message does not terminate with \n, then add one
  len = strlen(temp);
  if(temp[len - 1] != '\n')
    strncat(temp, "\n", sizeof(temp) - len - 1);

  logEvent++;
  if(testNum==0){
    if (startUp_log_fd!=NULL){
      fprintf(startUp_log_fd, temp);
      fflush(startUp_log_fd);
      if(ftell(startUp_log_fd)>MAX_LOG_FILE_SIZE){
	fclose(startUp_log_fd);
	snprintf(temp, sizeof(temp), "rm %s.bak", startupLogFileName.c_str());
	system(temp);
	snprintf(temp, sizeof(temp), "mv %s %s.bak", startupLogFileName.c_str(), startupLogFileName.c_str());
	system(temp);
	startUp_log_fd=fopen(startupLogFileName.c_str(),"a+");
      }
    }
    return;
  }
  if( (!strncmp(&temp[saveLen],"      IO::",10)) ||
      (!strncmp(&temp[saveLen],"    IO::",8)) ||
      (!strncmp(&temp[saveLen],"  IO::",6)) ){
    if (io_log_fd!=NULL){
      if(lastIN.size()>0){
	fprintf(io_log_fd,lastIN.c_str());
	lastIN.clear();
      }
      fprintf(io_log_fd, temp);
      fflush(io_log_fd);
      if(ftell(io_log_fd)>MAX_LOG_FILE_SIZE){
	fclose(io_log_fd);
	sprintf(temp,"rm %s.bak",IOLogFileName.c_str());
	system(temp);
	sprintf(temp,"mv %s %s.bak",IOLogFileName.c_str(),IOLogFileName.c_str());
	system(temp);
	io_log_fd=fopen(IOLogFileName.c_str(),"a+");
      }
    }
    return;
  }
  if(strstr(temp,"IN:")!=NULL)
  {
    lastIN.assign(temp);
  }
  
  if(strstr(temp,"ERROR")!=NULL){
    if (error_log_fd!=NULL){
      fprintf(error_log_fd, temp);
      fflush(error_log_fd);
      if(ftell(error_log_fd)>MAX_LOG_FILE_SIZE){
	fclose(error_log_fd);
	sprintf(temp,"rm %s.bak",ERRORLogFileName.c_str());
	system(temp);
	sprintf(temp,"mv %s %s.bak",ERRORLogFileName.c_str(),ERRORLogFileName.c_str());
	system(temp);
	error_log_fd=fopen(ERRORLogFileName.c_str(),"a+");
      }
    }
    return;
  }
  if (log_fd!=NULL){
    fprintf(log_fd, temp);
    fflush(log_fd);
    if(ftell(log_fd)>MAX_LOG_FILE_SIZE){
      fclose(log_fd);
      sprintf(temp,"rm %s.bak",logFileName.c_str());
      system(temp);
      sprintf(temp,"mv %s %s.bak",logFileName.c_str(),logFileName.c_str());
      system(temp);
      log_fd=fopen(logFileName.c_str(),"a+");
    }
  }
}//END logStatus


