#include <stdio.h>
#include <UnitConvert.h> 
#include <diagRegistryClass.hxx> 

extern "C" void write_to_tester(char *buff)

{
	printf(buff);
}

extern "C" void read_from_tester(char *buff)

{
	printf(buff);
	scanf("%254s",buff);
}

extern "C" void extm_write_dlog (double pVal, double pHiVal, double pLoVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned int pTestID)
{
	printf("ERROR: External DLog is not supported");
}

/* This is a stubbed version of the real class to make it so the CX stand alones will link.
The real version is in /vobs/ltx_mtp/mtplib/HWBusSemaphore .hxx and .cxx. */

class HWBusSemaphore {
    public:
 	HWBusSemaphore() : Stat(0)
	{
	}
	~HWBusSemaphore()
	{
	}
	void Reset();
    private:
	char Stat;
	static void *MT;
	static int Counter;
	static int Enable;
	static int NestLevel;
	static bool StaticLocked;
	static int Tcid;
	HWBusSemaphore(const HWBusSemaphore &);
	HWBusSemaphore &operator = (const HWBusSemaphore &);
};


void HWBusSemaphore::Reset()
{ 
    NestLevel = 0; 
}

void *HWBusSemaphore::MT = NULL;
int HWBusSemaphore::Counter = 0;
int HWBusSemaphore::Enable = 1000000;		// needs to be high for first access
int HWBusSemaphore::NestLevel = 0;
int HWBusSemaphore::Tcid = 53;
bool HWBusSemaphore::StaticLocked = false;


// These stubs are to resolve unresolved references when building TPA server. 
// These are normally resolved from libexec, which is not linked to TPA server.
void dcv_DLog_displayTestTitle(const char *) 
	{printf ("Warning: dcv_DLog_displayTestTitle stub being called \n");} 
void dcv_DLog_displaySubTitle(const char *) 
	{printf ("Warning: dcv_DLog_displaySubTitle stub being called \n");} 
bool dcv_DLog(int, const char *, double, double, double, STI_UNITS, char const*, int, int) 
	{printf ("Warning: dcv_DLog stub being called \n"); return true;}
bool dcv_DLog(int, const char *, int, int, int, STI_UNITS, char const*, int, int) 
	{printf ("Warning: dcv_DLog stub being called \n"); return true;}
bool dcv_DLog(int, const char *, double, STI_UNITS, bool, char const*, int, int) 
	{printf ("Warning: dcv_DLog stub being called \n"); return true;}
void dcv_DLog_displayMessage (int /*verbose*/, const char* /*msg*/)
	{printf ("Warning: dcv_DLog_displayMessage stub being called \n");}
void dcv_DLog_displayInfo (const char* /*info*/)
	{printf ("Warning: dcv_DLog_displayInfo stub being called \n");}
void dcv_DLog_failMessage (int /*slot*/, int /*channel*/, int /*testid*/, const char* /*name*/, const char* /*msg*/)
	{printf ("Warning: dcv_DLog_failMessage stub being called \n");}
void dcv_DLog_setChansPerSlot (const int /*channels*/)
	{printf ("Warning: dcv_DLog_setChansPerSlot stub being called \n");}
void dcv_DLog_useRegistry (DiagRegistry* /*registry*/)
  {printf ("Warning: dcv_DLog_useRegistry() stub being called \n");}

enum Severity { };
enum err_type { };
enum  statement_id { };
int tr_error_handler (Severity, statement_id, err_type, const char *, int, const char *, int, ...) 
	{printf ("Warning: tr_error_handler stub being called \n"); return 1;}

int StartDatalogFile (void)
	{printf ("Warning: StartDatalogFile stub being called \n"); return 1;}
int EndDatalogFile (void)
	{printf ("Warning: EndDatalogFile stub being called \n"); return 1;} 

// g_dcv_meter is defined in /vobs/diags/libdiags/DcvMeter, and linked into
// libdiags.so.
void * g_dcv_meter;
// g_dcv_pmu is similar to g_dcv_meter
void *g_dcv_pmu;
// g_pmu is the old spelling of g_dcv_pmu, similar to g_dcv_meter
void *g_pmu;
void *g_sync;


void preExit()
{
}


#include "stgcore/licensing/client/Check.h"
NO_LICENSE_CHECK()
