#ifndef INCLUDE_USER_FUNC_H
#define INCLUDE_USER_FUNC_H

#include "CSCDatalog.h"
#include "/vobs/dmd/system/include/cscDatalog/CSCDatalogParametricTestRecord.h"

#include <vector>
/**
	 The following routines are user defined call back routines that will be dynamic linked at the job load time 
 */
extern "C" {
   /**
	The main function or entry point for a user program.
	\n
	\n This function is required.
	\par Synopsis int user_main() 
	\return int 
	*/
	int user_main();
   /**
	Used for customizing commands.  
	\n
	\n This function is optional. 
	\par Synopsis int user_command() 
	\return int 
	*/
	int user_command();
   /**
	Used for defining a customized shmoo plot. 
	\n
	\n This function is optional. 
	\par Synopsis int user_shmoo() 
	\return int 
	*/
	int user_shmoo();
   /**
	This function is a user defined call back routine that would be called right after a job is loaded.  
	Users can have their own user_load() routine to
	do some initialization or to power up some devices. 
	\n
	\n This function optional. 
	\par Synopsis int user_load() 
	\return int 
	*/
	int user_load();
   /**
	This function is a user defined call back routine that would be called at job unload/reload time.  
	Before the job is unloaded, users can have their own user_unload() to power down some 
	devices or do clean up operations.
	\n
	\n This function is optional. 
	\par Synopsis int user_unload() 
	\return int 
	*/
	int user_unload();
   /**
	A user defined call back routine that would be called at the start of a test (SOT).  
	after the system sot routine
	\n
	\n This function is optional. 
	\par Synopsis int user_sot() 
	\return int 
	*/
	int user_sot();
   /**
	A user defined call back routine that would be called at end of test (EOT) just before the system eot() routine.
	Since the system eot() routine adjusts setting in the tester to make it safe to remove and insert devices, instrument
	settings made in user_eot() may be changed. For example, in user_eot() the DPIN96 drivers are set to force zero volts 
	to prevent ESD.
	\n
	\n This function  is optional. 
	\par Synopsis int user_eot() 
	\return int 
	*/
	int user_eot();
   /**
	A user defined call back routine that would be called at the end of site (EOS) which is when the site is binned out.  
	It is called before system eos() routine
	\n
	\n This function is optional. 
	\par Synopsis int user_eos() 
	\return int 
	*/
	int user_eos();
   /**
	Used for defining a customized summary. 
	\n
	\n This function is optional. 
	\par Synopsis int user_summary() 
	\return int 
	*/
	int user_summary(const std::vector<unsigned long> &sites);

   /**
        A user defined callback, which is used to perform a customized fixture cal. 
	\n
	\n This function is optional. 
	\par Synopsis int user_fixture_cal() 
	\return int 
	*/
	int user_fixture_cal();

	/**
	A user defined callback for the start of a lot.  It's called once at the start of
	every new lot.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_lot_start(
		  CSC::Datalog::LotInformationRecord *lotInfo,
		  CSC::Datalog::SiteInformationRecord *siteInfo,
		  CSC::Datalog::MapConfigurationRecord *mapConfig);
	 \param [in,out] lotInfo
		A pointer to the Lot Information Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \param [in,out] siteInfo
		A pointer to the Site Information Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \param [in,out] mapConfig
		A pointer to the Map Information Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.  If the robot does not support mapping (i.e.
		Handler/Final Test), the pointer will be NULL.
	 \return void
	*/
	void user_lot_start(
	  CSC::Datalog::LotInformationRecord *lotInfo,
	  CSC::Datalog::SiteInformationRecord *siteInfo,
	  CSC::Datalog::MapConfigurationRecord *mapConfig);

	/**
	A user defined callback for the end of a lot.  It's called once at the end of every lot.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_lot_end(
		  std::vector<CSC::Datalog::TestSummaryRecord*>testSummaries,
		  std::vector<CSC::Datalog::HardBinSummaryRecord*>hardBinSummaries,
		  std::vector<CSC::Datalog::SoftBinSummaryRecord*>softBinSummaries,
		  std::vector<CSC::Datalog::DeviceSummaryRecord*>deviceSummaries,
		  CSC::Datalog::LotResultRecord *lotResult);
	 \param [in,out] testSummaries
		A vector (array) of Test Summary Records.  The records are ordered
		within the array first by test number and then by site number.  For
		example:
		\n [T100-s0, T100-s1, T200-s0, T200-s1, ...]
		\n The records may be modified via the class Interface.  Any changes
		to the record will appear in the final datalog.
	 \param [in,out] hardBinSummaries
		A vector (array) of Hard Binning Summary Records.  The records
		are ordered within the array first by hard bin number and then
		by site number.  For example:
		\n [HB1-s0, HB1-s1, HB2-s0, HB2-s1, ...]
		\n The records may be modified via the class Interface.  Any changes
		to the record will appear in the final datalog.
	 \param [in,out] softBinSummaries
		A vector (array) of Soft Binning Summary Records.  The records
		are ordered within the array first by hard bin number and then
		by site number.  For example:
		\n [SB1-s0, SB1-s1, SB2-s0, SB2-s1, ...]
		\n The records may be modified via the class Interface.  Any changes
		to the record will appear in the final datalog.
	 \param [in,out] deviceSummaries
		A vector (array) of Device Summary Records. The records are ordered
		by site number within the array from lowest to highest site number.
		The records may be modified via the class Interface.  Any changes
		to the record will appear in the final datalog.
	 \param [in,out] lotResult
		A pointer to the Lot Result Record.  The record may be modified via
		the class Interface.  Any changes to the record will appear in the
		final datalog.
	 \return void
	*/
	void user_lot_end(
	  std::vector<CSC::Datalog::TestSummaryRecord*>testSummaries,
	  std::vector<CSC::Datalog::HardBinSummaryRecord*>hardBinSummaries,
	  std::vector<CSC::Datalog::SoftBinSummaryRecord*>softBinSummaries,
	  std::vector<CSC::Datalog::DeviceSummaryRecord*>deviceSummaries,
	  CSC::Datalog::LotResultRecord *lotResult);


    /**
    A user defined callback, which is called once at the end of each lot. It is called
    after the user_lot_end() callback when output information is complete.
    \n
    \n This function is optional. 
     \par Synopsis
        void user_post_lot_end();
    \return void
   */
    void user_post_lot_end();

    /**
	A user defined callback for the start of a map.  It's called once at the start of every map.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_map_start(CSC::Datalog::MapInformationRecord *mapInfo);
	 \param [in,out] mapInfo
		A pointer to the Map Information Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \return void
	*/
	void user_map_start(CSC::Datalog::MapInformationRecord *mapInfo);

	/**
	A user defined callback for the end of a map.  It's called once at the end of every map.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_map_end(CSC::Datalog::MapResultRecord *mapResult);
	 \param [in,out] mapResult
		A pointer to the Map Result Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \return void
	*/
	void user_map_end(CSC::Datalog::MapResultRecord *mapResult);

	/**
	A user defined callback for the start of a device.  It's called once at the start
	of testing for every device.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_device_start(
		  CSC::Datalog::DeviceInformationRecord *deviceInfo);
	 \param [in,out] deviceInfo
		A pointer to the Device Information Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \return void
	*/
	void user_device_start(CSC::Datalog::DeviceInformationRecord *deviceInfo);

	/**
	A user defined callback for the end of a device.  It's called once at the end of
	testing for every device.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_device_end(CSC::Datalog::DeviceResultRecord *deviceResult);
	 \param [in,out] deviceResult
		A pointer to the Device Result Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \return void
	*/
	void user_device_end(CSC::Datalog::DeviceResultRecord *deviceResult);

	/**
	A user defined callback for the end of a device test.  It's called once at the end of
	every device test.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_test_end(CSC::Datalog::TestRecord *testRecord);
	 \param [in,out] testRecord
		A pointer to the Test Result Record.  TestRecord is the abstract
		base class of all test records.  A dynamic_cast needs to performed
		to get to the actual record type.
	\return void
	\par Example
	\code
	if (dynamic_cast<CSC::Datalog::FunctionalTestRecord*>(
	  testRecord) != 0) {
		CSC::Datalog::FunctionalTestRecord *funcRecord =
		  dynamic_cast<CSC::Datalog::FunctionalTestRecord*>(
		  testRecord);
	} else if (dynamic_cast<CSC::Datalog::ParametricTestRecord*>(
	  testRecord) != 0) {
		CSC::Datalog::ParametricTestRecord *parametricRecord =
		  dynamic_cast<CSC::Datalog::ParametricTestRecord*>(
		  testRecord);
	}
	\endcode

	Note: The record may be modified via the class Interface.
	Any changes to the record will appear in the final datalog.
	*/
	void user_test_end(CSC::Datalog::TestRecord *testRecord);

	/**
	A user defined callback for the start of a sub-lot.  It's called once at the start
	of every sub-lot.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_sublot_start(
		  CSC::Datalog::SublotInformationRecord *sublotInfo);
	 \param [in,out] sublotInfo
		A pointer to the Sub-lot Information Record.  The record may be
		modified via the class Interface.  Any changes to the record will
		appear in the final datalog.
	 \return void
	*/
	void user_sublot_start(CSC::Datalog::SublotInformationRecord *sublotInfo);

	/**
	A user defined callback for the end of a sub-lot.  It's called once at the end of
	every sub-lot.
	\n
	\n This function is optional. 
	 \par Synopsis
		void user_sublot_end(CSC::Datalog::SublotResultRecord *sublotResult);
	 \param [in,out] sublotResult
		A pointer to the Sub-lot Result Record.  The record may be modified
		via the class Interface.  Any changes to the record will appear in
		the final datalog.
	 \return void
	*/
	void user_sublot_end(CSC::Datalog::SublotResultRecord *sublotResult);
}
#ifndef DOXYGEN_SHOULD_SKIP_THIS

typedef int (*USER_FIXTURE_CAL_FUNC_TYPE)(void);
typedef int (*USER_MAIN_FUNC_TYPE)(void);
typedef int (*USER_COMMAND_FUNC_TYPE)(void);
typedef int (*USER_SHMOO_FUNC_TYPE)(void);
typedef int (*USER_LOAD_FUNC_TYPE)(void);
typedef int (*USER_UNLOAD_FUNC_TYPE)(void);
typedef int (*USER_SOT_FUNC_TYPE)(void);
typedef int (*USER_EOT_FUNC_TYPE)(void);
typedef int (*USER_EOS_FUNC_TYPE)(void);
typedef int (*USER_SUMMARY_FUNC_TYPE)(std::vector<unsigned long> &sites,
  bool split);

typedef void (*USER_LOT_START_FUNC_TYPE)(
  CSC::Datalog::LotInformationRecord *lotInfo,
  CSC::Datalog::SiteInformationRecord *siteInfo,
  CSC::Datalog::MapConfigurationRecord *mapConfig);
typedef void (*USER_LOT_END_FUNC_TYPE)(
  std::vector<CSC::Datalog::TestSummaryRecord*>testSummaries,
  std::vector<CSC::Datalog::HardBinSummaryRecord*>hardBinSummaries,
  std::vector<CSC::Datalog::SoftBinSummaryRecord*>softBinSummaries,
  std::vector<CSC::Datalog::DeviceSummaryRecord*>deviceSummaries,
  CSC::Datalog::LotResultRecord *lotResult);
typedef void (*USER_POST_LOT_END_FUNC_TYPE)(void);

typedef void (*USER_MAP_START_FUNC_TYPE)(
  CSC::Datalog::MapInformationRecord *mapInfo);
typedef void (*USER_MAP_END_FUNC_TYPE)(
  CSC::Datalog::MapResultRecord *mapResult);

typedef void (*USER_DEVICE_START_FUNC_TYPE)(
  CSC::Datalog::DeviceInformationRecord *deviceInfo);
typedef void (*USER_DEVICE_END_FUNC_TYPE)(
  CSC::Datalog::DeviceResultRecord *deviceResult);

typedef void (*USER_TEST_END_FUNC_TYPE)(
  CSC::Datalog::TestRecord *testRecord);

typedef void (*USER_SUBLOT_START_FUNC_TYPE)(
  CSC::Datalog::SublotInformationRecord *sublotInfo);
typedef void (*USER_SUBLOT_END_FUNC_TYPE)(
  CSC::Datalog::SublotResultRecord *sublotResult);

#define USER_MAIN_FUNC_NAME			"user_main"
#define USER_COMMAND_FUNC_NAME		"user_command"
#define USER_SHMOO_FUNC_NAME		"user_shmoo"
#define USER_LOAD_FUNC_NAME			"user_load"
#define USER_UNLOAD_FUNC_NAME		"user_unload"
#define USER_SOT_FUNC_NAME			"user_sot"
#define USER_EOT_FUNC_NAME			"user_eot"
#define USER_EOS_FUNC_NAME			"user_eos"
#define USER_SUMMARY_FUNC_NAME		"user_summary"

#define USER_LOT_START_FUNC_NAME	"user_lot_start"
#define USER_LOT_END_FUNC_NAME		"user_lot_end"
#define USER_POST_LOT_END_FUNC_NAME	"user_post_lot_end"
#define USER_MAP_START_FUNC_NAME	"user_map_start"
#define USER_MAP_END_FUNC_NAME		"user_map_end"
#define USER_DEVICE_START_FUNC_NAME	"user_device_start"
#define USER_DEVICE_END_FUNC_NAME	"user_device_end"
#define USER_TEST_END_FUNC_NAME		"user_test_end"
#define USER_SUBLOT_START_FUNC_NAME	"user_sublot_start"
#define USER_SUBLOT_END_FUNC_NAME	"user_sublot_end"
#define USER_FIXTURE_CAL_FUNC_NAME  "user_fixture_cal"

#endif /* DOXYGEN_SHOULD_SKIP_THIS */

#endif // INCLUDE_USER_FUNC_H

