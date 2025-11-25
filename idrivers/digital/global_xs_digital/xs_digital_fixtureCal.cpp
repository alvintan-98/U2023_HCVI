/////////////////////////////////////////////////////////////////////////////////
// xs_digital_fixtureCal.cpp
/////////////////////////////////////////////////////////////////////////////////

#include "XS_WFCompiler.h"
#include "xs_digital.h"
#include "XS_Utilities.h"
#include <dev/UTLDigitalSupport.h>

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#include "utl_fcalDefs.h"


// ***************************************************************************** 

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS;
    
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO) 
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 

// Defined in $ms/rtts/oint/car_dispatch.cxx
extern int32 execute_car_function (int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);

// ***************************************************************************** 


static int UTL_FOCUS_CAL_DEBUG = 0;  //Set to 1 to display cal related information.

//Create storage to be passed down to fixture cal
//Once cal gets moved out of libexec we can just change
//things to pass a pointer to the FloatM1D.
static FcalFixtureVector fixtureLengths;
static FcalStatusVector fixtureStatus;

//Create storage for pin names.  This will be stuffed
//during fixture cal and used in focus cal to ensure
//that focus cal is using the same pin set or at least
//a subset of pin run in fixture cal.
static std::map<std::string, int> fixtureCalPinNames;

static bool fixtureCalRun = false;

class XS_CAL_FIXTURE : public UTL_PROPERTY_STRUCT_PINML
{
   public:
      XS_CAL_FIXTURE () : UTL_PROPERTY_STRUCT_PINML(
                          DIGITAL_PR_CAL_FIXTURE,
                          GetUsageFlags(true, true, false, true, false, true, false))
      {}

      void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
      void Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value);
};


void XS_CAL_FIXTURE::
Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
   //The intention of this property write is to download the DUT loadboard
   //lengths to the fixtureLengths vector to be used by subsequent executions
   //of focus calibration.

   if (UTL_FOCUS_CAL_DEBUG)
      printf("XS_CAL_FIXTURE::WRITE\n");

   UTL_CalibrateFixtureStruct &CalStruct = (UTL_CalibrateFixtureStruct &)value;

   utl_IPinMLIter p1;
   UTL::SITE siteNum;
   int maxSite = LoadedSites.GetLargestSite() + 1;
   int maxPin = pins.GetNumPins();
   int pinIdx = 0;

   //Check for empty fixtureLengths vector - this will be the case the first
   //time focus cal is run when load from file is requested.
   if (fixtureLengths.empty())
   {
      //Size the vector
      fixtureLengths.resize(maxSite);
      fixtureStatus.resize(maxSite);
      for (int tmpCnt = 0; tmpCnt < maxSite; tmpCnt++)
      {
         fixtureLengths[tmpCnt].resize(maxPin);
         fixtureStatus[tmpCnt].resize(maxPin);
      }
   }

   for (p1 = pins.Begin(); !p1.End(); ++p1)
   {
       siteNum = (*p1).GetSite();
       pinIdx = (*p1).GetPinIndex();

       //Copy values from the data structure into the vector to be used
       //in later focus cals.
       fixtureLengths[siteNum][pinIdx] = CalStruct.Values[siteNum][pinIdx]; 
   }

   //Used when loading from file.  Call focus cal with pre-loaded values
   //in the fixture_lengths vector.
   if (!fixtureCalRun)
   {
      fixtureCalPinNames.clear();

      FCalOptInfo options;

      XS_VerifyPinGroup(pins.GetPgid());  //Update 'TPA' with pin group

      options.thnum = 1;
      options.calPins = pins.GetPgid();
      options.calID = 0;  //standard cal

      options.lb_cal = true;
      options.drive_align = false;
      options.savecal = true;
      options.use_calfile = false;

      options.flush_driver_cache = false;
      options.flush_length_cache = false;

      options.tctype = EVf_FixtureCal;

      //Run fixture cal function
      utl_FixtureCal(options, fixtureLengths, fixtureStatus);
   }

   //Copy values from the vector into our data structure
   for (p1 = pins.Begin(); !p1.End(); ++p1)
   {
      siteNum = (*p1).GetSite();
      pinIdx = (*p1).GetPinIndex();

      CalStruct.Values[siteNum][pinIdx] = fixtureLengths[siteNum][pinIdx];
      CalStruct.PinStats[siteNum][pinIdx] = true;  //fixtureStatus[siteNum][pinIdx];

      if (UTL_FOCUS_CAL_DEBUG)
         printf("Storing value %f for site %d / pin %d\n", fixtureLengths[siteNum][pinIdx] * 1e9, siteNum, pinIdx);

      //Set names of pins begin calibrated.  These are checked against the
      //pin list in XS_CAL_TIMING
      if (!fixtureCalRun)
      {
         UTL::StringS pinNameS = (*p1).GetPinName();
         const char* pinName = (const char *)pinNameS;
         fixtureCalPinNames[pinName] = pinIdx;
      }
   }

   fixtureCalRun = false;  //Reset flag
}

void XS_CAL_FIXTURE::
Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
   //The intention of this property read is to measure the DUT loadboard
   //lengths and store them.  This is the equivilant of fixture cal in Diamond.

   if (UTL_FOCUS_CAL_DEBUG)
      printf("XS_CAL_FIXTURE::READ\n");

   UTL_CalibrateFixtureStruct &CalStruct = (UTL_CalibrateFixtureStruct &)value;

   utl_IPinMLIter p1;
   UTL::SITE siteNum;
   int pinIdx = 0;

   FCalOptInfo options;

   XS_VerifyPinGroup(pins.GetPgid());  //Update 'TPA' with pin group

   options.thnum = 1;
   options.calPins = pins.GetPgid();
   options.calID = 0;  //standard cal

   options.lb_cal = true;
   options.drive_align = false;
   options.savecal = true;
   options.use_calfile = false;

   options.flush_driver_cache = false;
   options.flush_length_cache = false;

   options.tctype = EVf_FixtureCal;

   int maxSite = LoadedSites.GetLargestSite() + 1;
   int maxPin = pins.GetNumPins();

   //Size the vector
   fixtureLengths.resize(maxSite);
   fixtureStatus.resize(maxSite);
   for (int tmpCnt = 0; tmpCnt < maxSite; tmpCnt++)
   {
      fixtureLengths[tmpCnt].resize(maxPin);
      fixtureStatus[tmpCnt].resize(maxPin);
   }

   if (UTL_FOCUS_CAL_DEBUG)
      printf("allocating vector of %d sites by %d pins\n", maxSite, maxPin);

   fixtureCalPinNames.clear();

   //Copy values from the data structure into the vector.  This will
   //contain any pre-defined fixture trace lengths.
   for (p1 = pins.Begin(); !p1.End(); ++p1)
   {
      siteNum = (*p1).GetSite();
      pinIdx = (*p1).GetPinIndex();

      //Set names of pins begin calibrated.  These are checked against the
      //pin list in XS_CAL_TIMING
      UTL::StringS pinNameS = (*p1).GetPinName();
      const char* pinName = (const char *)pinNameS;
      fixtureCalPinNames[pinName] = pinIdx;

      fixtureLengths[siteNum][pinIdx] = CalStruct.Values[siteNum][pinIdx]; 

      if (UTL_FOCUS_CAL_DEBUG)
         printf("Initial value %e for site %d / pin %d\n", fixtureLengths[siteNum][pinIdx], siteNum, pinIdx);
   }

   //Run fixture cal function
   utl_FixtureCal(options, fixtureLengths, fixtureStatus);
   fixtureCalRun = true;

   //Copy values from the vector into our data structure
   for (p1 = pins.Begin(); !p1.End(); ++p1)
   {
      siteNum = (*p1).GetSite();
      pinIdx = (*p1).GetPinIndex();

      CalStruct.Values[siteNum][pinIdx] = fixtureLengths[siteNum][pinIdx];
      CalStruct.PinStats[siteNum][pinIdx] = fixtureStatus[siteNum][pinIdx];

      if (UTL_FOCUS_CAL_DEBUG)
         printf("Storing value %f for site %d / pin %d\n", fixtureLengths[siteNum][pinIdx] * 1e9, siteNum, pinIdx);
   }
}

// ***************************************************************************** 

class XS_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
   public:
      XS_CAL_TIMING () : UTL_PROPERTY_STRUCT_PINML(
                         UTL::DIGITAL_PR_CAL_TIMING,
                         GetUsageFlags(false, true, false, true, false, true, false))
      {}

      void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void XS_CAL_TIMING::
Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
   if (UTL_FOCUS_CAL_DEBUG)
      printf("XS_CAL_TIMING::READ\n");

   UTL_CalibrateTimingStruct &CalStruct = (UTL_CalibrateTimingStruct &)value;

   utl_IPinMLIter p1;
   UTL::SITE siteNum;
   int pinIdx = 0;

   FCalOptInfo options;

   XS_VerifyPinGroup(pins.GetPgid());  //Update 'TPA' with pin group


   options.thnum = 1;
   options.calPins = pins.GetPgid();
   options.calID = CalStruct.CalObjID;

   options.use_calfile = CalStruct.LoadFromFile;

   options.lb_cal = false;
   options.drive_align = true;
   options.savecal = true;

   options.tctype = EVf_FocusCal;

   int maxSite = LoadedSites.GetLargestSite() + 1;
   int maxPin = pins.GetNumPins();
   int tstrChan = -1;
   EV_Pgid tempPin;

   //Check for empty fixtureLengths vector
   if (fixtureLengths.empty())
   {
      std::string errStr = "XS_CAL_TIMING::Write - Found empty fixture cal lengths.\n\n";
      errStr += "For X-Series instruments, fixture cal must be must be executed before\n";
      errStr += "the first Timing Calibration can be executed.\n\n";
      errStr += "Please fix your calibration flow.\n\n";
      errStr += "Aborting focus timing cal.\n";
      UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, errStr.c_str());
      return;
   }

   //Check pins set for focus cal against pins
   //run in fixture cal
   bool validPinSet = true;
   std::string pinErrStr;
   for (p1 = pins.Begin(); !p1.End(); ++p1)
   { 
      siteNum = (*p1).GetSite();       //siteNum and pinIdx used to index into lsModes vector
      pinIdx = (*p1).GetPinIndex();
      tstrChan = (*p1).GetInstance();  //For display only

      UTL::StringS pinNameS = (*p1).GetPinName();
      const char* pinName = (const char *)pinNameS;
      if (fixtureCalPinNames.find(pinName) == fixtureCalPinNames.end())
      {
         if (!validPinSet)
            pinErrStr += ", ";
         pinErrStr += pinName;
         validPinSet = false;
      }
   }

   if (!validPinSet)
   {
      std::string errStr = "XS_CAL_TIMING::Write - The pins\n\n";
      errStr += pinErrStr;
      errStr += "\n\nare in the pin set being requested for timing calibration but they do\n";
      errStr += "not have fixture cal lengths.\n";
      errStr += "\nFor X-Series instruments, fixture cal must be must be executed before\n";
      errStr += "timing calibration can be executed for these pins.  Please update your\n";
      errStr += "fixture calibration pin list to either be a super-set of or equal to the\n";
      errStr += "timing calibration pin list.\n";
      errStr += "\nAborting focus timing cal.\n\n";
      UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, errStr.c_str());
      return;
   }

   //Create and size data vectors
   FcalModeVector lsModes;
   FcalStatusVector fcalStatus;

   lsModes.resize(maxSite);
   fcalStatus.resize(maxSite);
   for (int tmpCnt = 0; tmpCnt < maxSite; tmpCnt++)
   {
         lsModes[tmpCnt].resize(maxPin);
         fcalStatus[tmpCnt].resize(maxPin);
   }

   if (UTL_FOCUS_CAL_DEBUG)
      printf("allocating low-speed modes vector of %d sites by %d pins\n", maxSite, maxPin);

   //Get low-speed modes from timing resolver
   XS::WFCompilerManager *trManager = XS::WFCompilerManager::instance ();
   if (trManager != NULL)
   {
      PatternSetup ps = RunTime.GetActivePatternSetup();
      if (ps.Valid())
      {
         XS::WFCompiler *tr = trManager -> GetWFCompiler(ps.GetIdentifier());
         if (tr != NULL)
         {
            for (p1 = pins.Begin(); !p1.End(); ++p1)
            { 
               siteNum = (*p1).GetSite();       //siteNum and pinIdx used to index into lsModes vector
               pinIdx = (*p1).GetPinIndex();
               tstrChan = (*p1).GetInstance();  //For display only
               tempPin = (*p1).GetPgid();       //Need Pgid to pass to GetAttr

               const Vx6_Attr attr = tr -> GetLSAttr(tempPin);

               if (attr.VMuxMode())
               {
                  if (attr.MuxMode() == Vx6_Attr::Muxed)
                  {
                     lsModes[siteNum][pinIdx].muxMode = true;
                     if (UTL_FOCUS_CAL_DEBUG)
                        printf("Found MUX mode on site %d, pin %d (TChan %d)\n", siteNum, pinIdx, tstrChan);
                  }
               }

               if (attr.VLoadMode())
               {
                  lsModes[siteNum][pinIdx].loadMode = (int) attr.LoadMode();
                  if (UTL_FOCUS_CAL_DEBUG)
                     printf("Found LOAD mode of %d on site %d, pin %d (TChan %d)\n", lsModes[siteNum][pinIdx].loadMode, siteNum, pinIdx, tstrChan);
               }

               if (attr.VHiperMode())
               {
                  if (attr.HiperMode() == Vx6_Attr::DDiff)
                  {
                     lsModes[siteNum][pinIdx].diffMode = true;
                     if (UTL_FOCUS_CAL_DEBUG)
                        printf("Found DIFF mode on site %d, pin %d (TChan %d)\n", siteNum, pinIdx, tstrChan);
                  }
               }
            }
         }  //tr != NULL
      }  //ps.Valid
   }  //trManager != NULL

   utl_FocusCal(options, fixtureLengths, lsModes, fcalStatus);

   for (p1 = pins.Begin(); !p1.End(); ++p1)
   { 
      siteNum = (*p1).GetSite();       //siteNum and pinIdx used to index into lsModes vector
      pinIdx = (*p1).GetPinIndex();

      if (!fcalStatus[siteNum][pinIdx])
         CalStruct.Res[siteNum][pinIdx] = TM_FAIL;
      else
         CalStruct.Res[siteNum][pinIdx] = TM_PASS;
   }
}

namespace {
    int UTL_XS_FCAL_DEBUG = 0;

    // checkCalFiles:
    // Compares last-modified timestamp of focus cal file (specified by focCalFile input)
    // against the last-modified timestamp of X-Series digital system cal files.  Returns 
    // a value of FALSE if the focus cal file pre-dates any of the system cal files.
    bool checkCalFiles(const char* focCalFile) {

	std::vector<std::string> xsCalFiles;
	xsCalFiles.push_back("levels_ppmu"); 
	xsCalFiles.push_back("sys_cal_th1");
	xsCalFiles.push_back("timing_th1"); 
	xsCalFiles.push_back("group_offsets_th1");

	struct stat stbuf;
	if (stat(focCalFile, &stbuf) == -1) { // file not found
	    return false;
	}

	unsigned focCalTime(stbuf.st_mtime);  //last modified time of focus cal file

	if (UTL_XS_FCAL_DEBUG) {
	    cout << "timestamp = " << focCalTime << " for " << focCalFile << endl;
	}

	std::vector<std::string>::iterator strIter(xsCalFiles.begin());
	for (; strIter != xsCalFiles.end(); ++strIter) {
	    std::string sysCalName(UTLCalibration::GetCalFilePath());
	    sysCalName += (*strIter);
	    if (UTL_XS_FCAL_DEBUG) {
		cout << "Checking file " << sysCalName << endl;
	    }

	    if (stat(sysCalName.c_str(), &stbuf) == -1) { // file not found
		if (UTL_XS_FCAL_DEBUG) {
		    cout << "File " << sysCalName << " NOT FOUND!" << endl;
		}
		return false;
	    }

	    unsigned sysCalTime(stbuf.st_mtime);  //Get last modified time.
	    if (UTL_XS_FCAL_DEBUG) {
		cout << "timestamp = " << sysCalTime << " for " << sysCalName << endl;
	    }

	    if (sysCalTime > focCalTime) {  //if system cal file is newer than focus cal file
		cout << ">>>>> ATTENTION: Focus cal file " << focCalFile
		     << " pre-dates system cal file " << sysCalName 
		     << " and is therefore invalid!" << endl;
		return false;
	    }

	    sysCalName.clear();
	}  //cal file loop

	return true;
    }
}

class XS_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
  XS_CALFILE_STATUS () :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS,
                              GetUsageFlags(true, true, false, true, false, true, false))
  {}

  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

// ***************************************************************************** 
void XS_CALFILE_STATUS::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
  UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

  cout << "XS_CALFILE_STATUS : fixture cal file name = " << CS.FileName  << endl;
  struct stat stbuf;
  if (stat(CS.FileName, &stbuf) == -1) { // file not found
     CS.Result = false;
     return;
  }

  //Check related file time stamps here
  if (CS.FixtureCal) {
     //Check files related to fixture cal
  }
  else {
      //Check files related to timing cal
      //levels_ppmu
      //sys_cal_th1
      //timing_th1
      //group_offsets_th1

      if (!checkCalFiles(CS.FileName)) {
	  CS.Result = false;
	  return;
      }
  }

  CS.Result = true;
}

// ***************************************************************************** 

class XS_CAL_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    XS_CAL_EVENT() :
        UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_CAL_EVENT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS))
    { }
    void Write(const UTL_GENERIC_STRUCT &value);
};

void XS_CAL_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_CalEventStruct &cal_struct = (UTL_CalEventStruct &)value;
    switch(cal_struct.Event) {
        case UTL_CAL_ALLOC:
            ev_bft_alloc(cal_struct.Id);
            break;
        case UTL_CAL_DEALLOC:
            ev_bft_dealloc(cal_struct.Id);
            break;
        case UTL_CAL_COMPOSITE:
            if (cal_struct.CompIds.size() > 0)
                ev_bft_create_composite(cal_struct.Id, &cal_struct.CompIds[0], cal_struct.CompIds.size());
            break;
    }
}

void XS_DIGITAL_DRIVER::InitializeFixtureCal()
{
	RegisterProperty (new XS_CAL_FIXTURE ());
	RegisterProperty (new XS_CAL_TIMING ());
	RegisterProperty (new XS_CALFILE_STATUS ());
	RegisterProperty (new XS_CAL_EVENT ());
}
