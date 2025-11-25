
#include <stdio.h>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "qafDmdExeInstr.h"
#include "CscDmd.h"

qafDmdExeInstr *qafDmdExeInstr::m_instance = 0;

qafDmdExeInstr::qafDmdExeInstr()
{ 
  m_instance = this;
  m_outFile = 0;
}

void qafDmdExeInstr::close()
{ 
  if (m_outFile != 0) {
    fflush(m_outFile);
    fclose(m_outFile); 
  }
}

qafDmdExeInstr::~qafDmdExeInstr()
{ 
  if (m_outFile != 0) {
    fflush(m_outFile);
    fclose(m_outFile); 
  }
  delete m_instance;
  m_instance = 0;
}

void qafDmdExeInstr::save_summary()
{

  struct stat fileStat;
  unsigned int total_pass = 0, total_fail = 0;
  
  std::string sumFilename = cscExec->Job()->getJobDirectory() + "/" + m_testName + ".sum";
  if (stat(sumFilename.c_str(), &fileStat) == 0) {
    if (remove(sumFilename.c_str()) != 0) {
      // Cannot write to the file if we cannot delete it!!
      return;
    }
  }
  FILE *sumFile = fopen(sumFilename.c_str(), "w");
  if (sumFile == 0) {
    // Couldn't open the file for writing.
    return;
  }

  // Write the pass and fail data to the file
  CSC_SERIAL_BLOCK_BEGIN
  total_pass += cscExec->Summary()->getTotalDevicePass(*cscIter);
  total_fail += cscExec->Summary()->getTotalDeviceFail(*cscIter);
  fprintf(sumFile, "DevicePass:Site%d=%d\n", 
	  *cscIter,  cscExec->Summary()->getTotalDevicePass(*cscIter));
  fprintf(sumFile, "DeviceFail:Site%d=%d\n", 
	  *cscIter,  cscExec->Summary()->getTotalDeviceFail(*cscIter));
  CSC_SERIAL_BLOCK_END      
  fprintf(sumFile, "TotalPass=%d\n", total_pass);
  fprintf(sumFile, "TotalFail=%d\n", total_fail);
  fflush(sumFile);
  fclose(sumFile);
}
  
void qafDmdExeInstr::printf(const char *format, ...) 
{

  struct stat fileStat;
  
  if (m_outFile == 0) {
    // Would like to use "getJobDirectory" but it wasn't introduced until V1.5.0!!
    // std::string m_outFilename = cscExec->Job()->getJobDirectory() + "/" + m_testName + ".out";

    // When running under the framework, CWD is always the job file directory
    std::string m_outFilename = m_testName + ".out";
    if (stat(m_outFilename.c_str(), &fileStat) == 0) {
      if (remove(m_outFilename.c_str()) != 0) {
	// Cannot write to file if we cannot delete it!!
	return;
      }
    }
    m_outFile = fopen(m_outFilename.c_str(), "w");
    if (m_outFile == 0) {
      // Couldn't open the file for writing.
      return;
    }
  }
  va_list pvar;
  va_start(pvar, format);
  vfprintf(m_outFile, format, pvar);
  va_end(pvar);
}




  
