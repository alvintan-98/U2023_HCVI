/************************************************************************/
/* PSCConfig.h:								*/
/* -------------------------------------------------------------------- */
/* PSC library code:	Configuration options				*/
/* -------------------------------------------------------------------- */
/* Jun 15, 1998	AWB	Initial release as reference implementation	*/
/************************************************************************/

#ifndef	_PSC_CONFIG_H_
#	define	_PSC_CONFIG_H_

/************************************************************************/
/* Define the enVision version this is supposed to run with		*/
/* -------------------------------------------------------------------- */

#define		EV_RELEASE			"R10.8.3.2"

/************************************************************************/
/* The following defines flag, what optional data in the dataspace	*/
/* is supported								*/
/* -------------------------------------------------------------------- */

#define		SUPPORTS_diffusion_center	FALSE
#define		SUPPORTS_process_code		FALSE
#define		SUPPORTS_date_code		FALSE
#define		SUPPORTS_wafer_layout		FALSE
#define		SUPPORTS_handler_id		FALSE
#define		SUPPORTS_tdp_id			TRUE
#define		SUPPORTS_card_id		FALSE
#define		SUPPORTS_lot_size		FALSE
#define		SUPPORTS_datalog_rate		TRUE	/* 4 debug	*/
#define		SUPPORTS_operator		FALSE

/************************************************************************/
/* The following defines whether to set the `wafer_id' field from the	*/
/* originating slot position of the wafer under test (TRUE) or from a	*/
/* free running counter (FALSE). TRUE is preferred !			*/
/* -------------------------------------------------------------------- */

#define		SLOT_POSITION_IS_WAFER_NUMBER	TRUE

/************************************************************************/
/* The following defines whether short filenames (suitable for SERI	*/
/* transfer will be generated for TDF data. If TRUE, filenames are	*/
/* `tester_nr'_<timestamp>.<extension>, otherwise filenames will be	*/
/* `lot_id'_`sublot_id'_<timestamp>.<extension>, which is more TPR-like	*/
/* -------------------------------------------------------------------- */

#define		SHORT_FILENAMES_FOR_SERI	FALSE

/************************************************************************/
/* The following define the default values for the partial- resp.	*/
/* full_logging variables from the `philips.info'			*/
/* -------------------------------------------------------------------- */

#define		DEFAULT_FULL_DATALOGGING	"fp"
#define		DEFAULT_PARTIAL_DATALOGGING	""

/************************************************************************/
/* Determines whether a per-wafer (ASCII-) summary is needed		*/
/* -------------------------------------------------------------------- */

#define		NEED_WAFER_SUMMARY		TRUE


/************************************************************************/
/* Cut Zero % out of Summary                        	                */
/* -------------------------------------------------------------------- */

#define		CUT_ZERO_PERCENT		TRUE



/************************************************************************/
/* Determines whether the (ASCII-) summary should be dumped to the	*/
/* attached printer							*/
/* -------------------------------------------------------------------- */

#define		NEED_SUMMARY_ON_PAPER		FALSE

/************************************************************************/
/* Defines the command to be used for printing out summaries; this	*/
/* heavily depends on your installation, so you might want to adapt it	*/
/* -------------------------------------------------------------------- */
#define		SUMMARY_PRINT			"/usr/ucb/lpr"




/************************************************************************/
/* Defines the command to be used for printing out summaries;           */
/* and cutting them so that those lines which are 0% are removed        */
/* -------------------------------------------------------------------- */
#define		CUT_ZERO_COMMAND		"/usr/ucb/lpr"


/************************************************************************/
/* Enable some debugging features for the ev_exec			*/
/* -------------------------------------------------------------------- */

#undef		DEBUG_PRINT
#undef		TRACE_PRINT


/************************************************************************/
/* Some ev_exec-internal stuff: Do not even dare to think about		*/
/*	changing something below this line ...				*/
/* -------------------------------------------------------------------- */

/************************************************************************/
/* Prototypes for PSC functions						*/
/* -------------------------------------------------------------------- */

char	*pscGetInfo(char *);
boolean	pscCmpInfo(char *, char *);
boolean	pscSetInfo(char *, char *);

boolean	pscGetData(void);

/************************************************************************/
/* Defines for dataspace (Log Object) usage				*/
/* -------------------------------------------------------------------- */

#define		REV				"01.04"
#define		MAJOR_REV			1
#define		MINOR_REV			4

#define		ItemCol				0
#define		ValueCol			1
#define		FixedCol			2

#define		FIRSTDEVICE			1

/************************************************************************/
/* The following define some names with which to access the dataspace	*/
/* -------------------------------------------------------------------- */

#define		TDF_DIRECTORY			"psc_dirname"
#define		TDF_FILE_NAME			"psc_basename"
#define		TDF_FILE_NAME_POST		"psc_basename"

#define		PSC_STATUS			"psc_status"

#define		UNLOADED			"5"
#define		LOT_INIT			"4"
#define		WAF_INIT			"3"
#define		DEV_INIT			"2"
#define		TEST_ING			"1"
#define		TESTDONE			"0"

/************************************************************************/
/* Datalogger specific							*/
/* -------------------------------------------------------------------- */

#define		DCFail		(1 << 0)	/* DC-Test failing	*/
#define		DCPass		(1 << 1)	/* DC-Test passing	*/
#define		DCTest		(DCFail | DCPass)
#define		FCFail		(1 << 2)	/* FC-Test failing	*/
#define		FCPass		(1 << 3)	/* FC-Test passing	*/
#define		FCTest		(FCFail | FCPass)




/************************************************************************/
/* STDF specific	 						*/
/* -------------------------------------------------------------------- */

#define MAX_BITMAP_FAILURES 20          /* specific for Test Redundancy */




/************************************************************************/
/* Reset Button Specific	 					*/
/* -------------------------------------------------------------------- */
/* If Defined TRUE Operator Reset button forces summary and closes      */
/* STD,sum files.                                                       */

#define		RESET_BUTTON		FALSE


/************************************************************************/
/* OCR FILENAME	 					*/
/* -------------------------------------------------------------------- */
#define		OCR_FILENAME		/tmp/EG_OCR


#endif	/* _PSC_CONFIG_H_ ---------------------------------------------	*/

/*** End of PSCConfig.h *************************************************/
