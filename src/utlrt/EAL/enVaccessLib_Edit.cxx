// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Edit.cxx                                              *
// *                                                                               *
// *  Created:  01/30/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library EDIT menu API.      *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R10.7.0  09/19/00  CEA    LTXun13310 - Add a break statement       *
// *            R6.0  01/08/98  CEA    LTXtr14394 - Create an API with Operator    *
// *                                   Tool functionality to work with enVision    *
// *                                   and to support devolopment of enVision++ OS.*
// *                                                                               *
// *            R6.0  02/20/98  CEA    Added TRDEBUGs to all functions.            *
// *                                                                               *
// *            R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline      *
// *                                   for EVX development.  Added "static" to     *
// *                                   EAL_convert_setlot_burn_status()            *
// *                                   EAL_convert_getlot_burn_status()            *
// *                                   EAL_get_total_test_time()                   *
// *                                                                               *
// *            R10   05/01/98  CEA    Modified descriptions for clarity.          *
// *                                                                               *
// *            R10   07/11/98  CEA    Modified                                    *
// *                                   EAL_get_lot_information()                   *
// *                                   EAL_convert_setlot_burn_status()            *
// *                                   according SPR LTXsj22000.  Cases affected:  *
// *                                   EVX_LotNextSerial                           *
// *                                   EVX_LotLotState                             *
// *                                   EVX_LotLotStatus                            *
// *                                   EVX_LotStartTime                            *
// *********************************************************************************

#include <Profiler/ProfilerSetup.hxx>
#include "enVaccessLib.hxx"
#include "include/sts.hxx"

#include <sstream>

//These functions are declared static so the prototypes are declared here, not in enVaccessLib.hxx
static EV_LOTSTATUS EAL_convert_setlot_burn_status(const char *);
static const char *EAL_convert_getlot_burn_status(EV_LOTSTATUS);
static const char *EAL_get_total_test_time();

//extern struct EV_LOTSTATUS LotStatus;



// =================================================================================
// =                                                                               =
// =                                  Comments                                     =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    const char *EAL_get_comments(EVX_COMMENT_TYPE)                  *
// *                                                                               *
// *  Created:     01/29/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the specified comments from the current test *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  One instance of EVX_COMMENT_TYPE whic defines the particular    *
// *               comment to get.                                                 *
// *                                                                               *
// *  Returns:     A const char * to the string/comment from shared memory.        *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/29/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_comments(EVX_COMMENT_TYPE get_comment, STS &sts)
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_comments().");

  SharedMemory::lock shmLock;

  static const char *buffer = NULL;

   switch(get_comment)
   {
      case EVX_CommentProgramHeader :
	buffer = EV_CURTP->GetTPHeader();
	break;

      case EVX_CommentProgramComment :
	buffer =  EV_CURTP->GetTPComment();
	break;

      case EVX_CommentDatalogHeader :
	buffer =  EV_CURTP->GetDlgHeader();
	break;

      case EVX_CommentDatalogComment :
	buffer =  EV_CURTP->GetDlgComment();
	break;

      case EVX_CommentSummaryHeader :
	buffer =  EV_CURTP->GetSumHeader();
	break;

      case EVX_CommentSummaryComment :
	buffer =  EV_CURTP->GetSumComment();
	break;

      case EVX_CommentInitializationHeader :
	buffer =  EV_CURTP->GetInitHeader();
	break;

      case EVX_CommentInitializationComment :
	buffer =  EV_CURTP->GetInitComment();
	break;

      default :
	sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_COMMENT_TYPE.");
	break;
   }
   return buffer?buffer:"";
}



// *********************************************************************************
// *  Function:    const char *EAL_set_comments(EVX_COMMENT_TYPE, const char *)    *
// *                                                                               *
// *  Created:     01/29/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the specified comments into the current test *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  One instance of EVX_COMMENT_TYPE whic defines the particular    *
// *               comment to set and a const char * which is a pointer to the new *
// *               string/comment.                                                 *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/29/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_comments ( EVX_COMMENT_TYPE set_comment, const char *new_comment, STS &sts )
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_comments().");

   SharedMemory::lock shmLock;

   switch(set_comment)
   {
      case  EVX_CommentProgramHeader :
	EV_CURTP->SetTPHeader(new_comment);
	break;

      case EVX_CommentProgramComment :
	EV_CURTP->SetTPComment(new_comment);
	break;

      case EVX_CommentDatalogHeader :
	EV_CURTP->SetDlgHeader(new_comment);
	break;

      case EVX_CommentDatalogComment :
	EV_CURTP->SetDlgComment(new_comment);
	break;

      case EVX_CommentSummaryHeader :
	EV_CURTP->SetSumHeader(new_comment);
	break;

      case EVX_CommentSummaryComment :
	EV_CURTP->SetSumComment(new_comment);
	break;

      case EVX_CommentInitializationHeader :
	EV_CURTP->SetInitHeader(new_comment);
	break;

      case EVX_CommentInitializationComment :
	EV_CURTP->SetInitComment(new_comment);
	break;

      default :
	sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_COMMENT_TYPE.");
	break;
   }
}



// =================================================================================
// =                                                                               =
// =                                  Counters                                     =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    int EAL_get_number_counters()                                   *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function returns the number of counters that exist for the *
// *               current test program.                                           *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     An integer representing the number of counters.                 *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_number_counters( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_number_counters().");

  SharedMemory::lock shmLock;

  return EV_CURTP->GetCounterSize();
}



// *********************************************************************************
// *  Function:    int EAL_get_counter_value( int )                                *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function returns the value of a selected counter.          *
// *                                                                               *
// *  Arguements:  An integer representing the counter.                            *
// *                                                                               *
// *  Returns:     An integer representing the value of the selected counter.      *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_counter_value( int counter_number, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_counter_value().  Incoming counter is: %d", counter_number );

  SharedMemory::lock shmLock;

  return EV_CURTP->GetCounter(counter_number);
}



// *********************************************************************************
// *  Function:    void EAL_set_ counter_value( int, int )                         *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the value of a selected counter.             *
// *                                                                               *
// *  Arguements:  An integer representing the selected counter and an integer     *
// *               representing the value to be set for the selected counter.      *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_counter_value( int counter_number, int counter_value, STS & )
{
  TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_counter_value().  Incoming counter is: %d, value is: %d.", counter_number, counter_value );

  SharedMemory::lock shmLock;

  EV_CURTP->SetCounter(counter_number, counter_value);
}



// *********************************************************************************
// *  Function:    void EAL_reset_all_counters()                                   *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function resets all counters associated with the current   *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_reset_all_counters( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_reset_all_counters()." );

  SharedMemory::lock shmLock;

  EV_CURTP->ResetCounters();
}



// =================================================================================
// =                                                                               =
// =                                Lot Information                                =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    const char *EAL_get_lot_information( EVX_LOTINFO_TYPE)          *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the selected lot information from the current*
// *               test program.                             *
// *                                                                               *
// *  Arguements:  An enumerated type of EVX_LOTINFO_TYPE for determining which    *
// *               field to operate on.                                            *
// *                                                                               *
// *  Returns:     A const char * representing information for the paricular       *
// *               EVX_LOTINFO_TYPE passed in.                                     *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_lot_information( EVX_LOTINFO_TYPE get_lot_information, STS & )
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_lot_information()." );

  SharedMemory::lock shmLock;

  static const char *buffer = NULL;
  static char *buffer_serial = NULL;
  static char *buffer_head = NULL;

   int32 lot_next_serial = 0;

   switch(get_lot_information)
   {
      case EVX_LotDevice :
	buffer = EV_CURTP->GetDevice();
	if ((!buffer) || (strcmp("(null)",buffer) == 0))
	  buffer = "";
	break;

      case EVX_LotNextSerial :
	//Need to handle memory eventually...
	lot_next_serial = EV_CURTP->GetNextSerial();
	if(!buffer_serial)
	  buffer_serial = (char *)malloc(32);
	sprintf((char *)buffer_serial, "%d",lot_next_serial);
	buffer = buffer_serial;
	break;

      case EVX_LotLotID :
	buffer = EV_CURTP->GetLotId();
	break;

      case EVX_LotSublotID :
	buffer = EV_CURTP->GetSublotId();
	break;

      case EVX_LotLotState : // Works with EVX only - maybe????
        buffer = EV_CURTP->GetLotStatusTest();
	break;

      case EVX_LotLotStatus : // Works with EVX only - maybe????
	buffer = EAL_convert_getlot_burn_status(EV_CURTP->GetLotStatus());
	break;

      case EVX_LotLotDescription :
	buffer = EV_CURTP->GetLotDesc();
	break;

      case EVX_LotProductID :
	buffer = EV_CURTP->GetProdId();
	break;

      case EVX_LotFabricationID :
	buffer = EV_CURTP->GetFabId();
	break;

      case EVX_LotWaferID :
	buffer = EV_CURTP->GetWaferId();
	break;

      case EVX_LotProberHandlerID :
	buffer = EV_CURTP->GetPHId();
	break;

      case EVX_LotUser :
	buffer = EV_CURTP->GetUser();
	break;

      case EVX_LotStartTime :
    buffer = EV_CURTP->GetLotStartTime();
	break;

      case EVX_LotOperator :
	buffer = EV_CURTP->GetOperator();
	if ((!buffer) || (strcmp("(null)",buffer) == 0))
	  buffer = "";
	break;

      case EVX_LotShift :
	buffer = EV_CURTP->GetShift();
	break;

      case EVX_LotHead :
	{
	  int head = 0;
	  EV_CURTP->get_expr("TestProgData.Head", head);
	  if(!buffer_head)
	    buffer_head = (char *)malloc(32);
	  sprintf(buffer_head, "%d", head);
	  buffer = buffer_head;	    
	}
	break;	

      case EVX_LotTestMode :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestMode");
	break;

      case EVX_LotProtectionCode :
	buffer = EV_CURTP->get_expr_string("TestProgData.ProtectionCode");
	break;
	
      case EVX_LotCommandMode :
	buffer = EV_CURTP->get_expr_string("TestProgData.CommandMode");
	break;

      case EVX_LotTcName :
	buffer = EV_CURTP->get_expr_string("TestProgData.TcName");
	break;

      case EVX_LotTesterType :
	buffer = EV_CURTP->get_expr_string("TestProgData.TesterType");
	break;

      case EVX_LotFileName :
	buffer = EV_CURTP->get_expr_string("TestProgData.FileName");
	break;


      case EVX_LotFileNameRev :
	buffer = EV_CURTP->get_expr_string("TestProgData.FileNameRev");
	break;

      case EVX_LotSystemName :
	buffer = EV_CURTP->get_expr_string("TestProgData.SystemName");
	break;

      case EVX_LotTargetName :
	buffer = EV_CURTP->get_expr_string("TestProgData.TargetName");
	break;

      case EVX_LotTestPhase :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestPhase");
	break;

      case EVX_LotTestTemp :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestTemp");
	break;

      case EVX_LotUserText :
	buffer = EV_CURTP->get_expr_string("TestProgData.UserText");
	break;

      case EVX_LotAuxDataFile :
	buffer = EV_CURTP->get_expr_string("TestProgData.AuxDataFile");
	break;

      case EVX_LotPackage :
	buffer = EV_CURTP->get_expr_string("TestProgData.Package");
	break;

      case EVX_LotDateCode :
	buffer = EV_CURTP->get_expr_string("TestProgData.DateCode");
	break;

      case EVX_LotTestFacility :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestFacility");
	break;

      case EVX_LotTestFloor :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestFloor");
	break;

      case EVX_LotOperFreq :
	buffer = EV_CURTP->get_expr_string("TestProgData.OperFreq");
	break;

      case EVX_LotTestSpecName :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestSpecName");
	break;

      case EVX_LotTestSpecRev :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestSpecRev");
	break;

      case EVX_LotActiveFlowName :
	buffer = EV_CURTP->get_expr_string("TestProgData.ActiveFlowName");
	break;

      case EVX_LotTestSetup :
	buffer = EV_CURTP->get_expr_string("TestProgData.TestSetup");
	break;

      case EVX_LotDesignRev :
	buffer = EV_CURTP->get_expr_string("TestProgData.DesignRev");
	break;

      case EVX_LotEngrLotId :
	buffer = EV_CURTP->get_expr_string("TestProgData.EngrLotId");
	break;

      case EVX_LotRomCode :
	buffer = EV_CURTP->get_expr_string("TestProgData.RomCode");
	break;

      case EVX_LotTesterSerNum :
	buffer = EV_CURTP->get_expr_string("TestProgData.TesterSerNum");
	break;

      case EVX_LotSupervisor :
	buffer = EV_CURTP->get_expr_string("TestProgData.Supervisor");
	break;

      case EVX_LotDispCode :
	buffer = EV_CURTP->get_expr_string("TestProgData.DispCode");
	break;

      case EVX_LotExecDesc :
	buffer = EV_CURTP->get_expr_string("TestProgData.ExecDesc");
	break;

      case EVX_LotHandlerType :
	buffer = EV_CURTP->get_expr_string("TestProgData.HandlerType");
	break;

      case EVX_LotCardType :
	buffer = EV_CURTP->get_expr_string("TestProgData.CardType");
	break;

      case EVX_LotCardId :
	buffer = EV_CURTP->get_expr_string("TestProgData.CardId");
	break;

      case EVX_LotLoadBrdType :
	buffer = EV_CURTP->get_expr_string("TestProgData.LoadBrdType");
	break;

      case EVX_LotLoadBrdId :
	buffer = EV_CURTP->get_expr_string("TestProgData.LoadBrdId");
	break;

      case EVX_LotDIBType :
	buffer = EV_CURTP->get_expr_string("TestProgData.DIBType");
	break;

      case EVX_LotActiveLoadBrdName :
	buffer = EV_CURTP->get_expr_string("TestProgData.ActiveLoadBrdName");
	break;

      case EVX_LotIfCableType :
	buffer = EV_CURTP->get_expr_string("TestProgData.IfCableType");
	break;

      case EVX_LotIfCableId :
	buffer = EV_CURTP->get_expr_string("TestProgData.IfCableId");
	break;

      case EVX_LotContactorType :
	buffer = EV_CURTP->get_expr_string("TestProgData.ContactorType");
	break;

      case EVX_LotContactorId :
	buffer = EV_CURTP->get_expr_string("TestProgData.ContactorId");
	break;

      case EVX_LotLaserType :
	buffer = EV_CURTP->get_expr_string("TestProgData.LaserType");
	break;

      case EVX_LotLaserId :
	buffer = EV_CURTP->get_expr_string("TestProgData.LaserId");
	break;

      case EVX_LotExtEquipType :
	buffer = EV_CURTP->get_expr_string("TestProgData.ExtEquipType");
	break;

      case EVX_LotExtEquipId :
	buffer = EV_CURTP->get_expr_string("TestProgData.ExtEquipId");
	break;

      case EVX_LotFabWaferId :
	buffer = EV_CURTP->get_expr_string("TestProgData.FabWaferId");
	break;

      case EVX_LotFabWaferFrame :
	buffer = EV_CURTP->get_expr_string("TestProgData.FabWaferFrame");
	break;

      case EVX_LotWaferMask :
	buffer = EV_CURTP->get_expr_string("TestProgData.WaferMask");
	break;

      case EVX_LotWaferUserDesc :
	buffer = EV_CURTP->get_expr_string("TestProgData.WaferUserDesc");
	break;

      case EVX_LotActiveWaferMapName :
	buffer = EV_CURTP->get_expr_string("TestProgData.ActiveWaferMapName");
	break;

      default :
	TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,
		  "An unknown or incompatible type was used.\nPlease use a type compatible with EVX_LOTINFO_TYPE.");
	break;
   }
   return buffer?buffer:"";
}



// *********************************************************************************
// *  Function:    void EAL_set_lot_information( EVX_LOTINFO_TYPE, const char *)   *
// *                                                                               *
// *  Created:     01/30/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the selected lot information into the current*
// *               test program.                               *
// *                                                                               *
// *  Arguements:  An enumerated type of EVX_LOTINFO_TYPE for determining which    *
// *               field to operate on and a const char * representing the         *
// *               information to set.                                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  01/30/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_lot_information ( EVX_LOTINFO_TYPE set_lot_information, const char *new_lot_information, STS & )
{
   TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_lot_information()." );

   SharedMemory::lock shmLock;

   int serial_number = 0;
   ev_SiteNumber max_site = ev_MaxSite;
   ev_SiteNumber site;
   ev_SiteInfo iter_sites;
 
   switch(set_lot_information)
   {
      case EVX_LotDevice :
	EV_CURTP->SetDevice(new_lot_information);
	break;

      case EVX_LotNextSerial :
	serial_number = atoi(new_lot_information);
        iter_sites = EV_CURTP->GetLoadedSites();

	if(serial_number > 0)
	{
           for (site = 1; site <= max_site; site++)
               if (iter_sites.IsSiteSet(site))
                   EV_CURTP->SetFirstSerial(serial_number, site);

           EV_CURTP->SetNextSerial(serial_number);
           EV_CURTP->SetCurSerial(serial_number);
        }
	else
	{
           for (site = 1; site <= max_site; site++)
               if (iter_sites.IsSiteSet(site))
                   EV_CURTP->SetFirstSerial(0, site);
           
           EV_CURTP->SetCurSerial(0);
        }
	break;

      case EVX_LotLotID :
	EV_CURTP->SetLotId(new_lot_information);
	break;

      case EVX_LotSublotID :
	EV_CURTP->SetSublotId(new_lot_information);
	break;

      case EVX_LotLotState : // Works with EVX only?
	EV_CURTP->SetLotStatusTest(new_lot_information);
	break;

      case EVX_LotLotStatus : // Works with EVX only?
	EV_CURTP->SetLotStatus(EAL_convert_setlot_burn_status(new_lot_information));
	break;

      case EVX_LotLotDescription :
	EV_CURTP->SetLotDesc(new_lot_information);
	break;

      case EVX_LotProductID :
	EV_CURTP->SetProdId(new_lot_information);
	break;

      case EVX_LotFabricationID :
	EV_CURTP->SetFabId(new_lot_information);
	break;

      case EVX_LotWaferID :
	EV_CURTP->SetWaferId(new_lot_information);
        EV_CURTP->SetNextWaferId(new_lot_information);
	break;

      case EVX_LotProberHandlerID :
	EV_CURTP->SetPHId(new_lot_information);
	break;

      case EVX_LotOperator :
	EV_CURTP->SetOperator(new_lot_information);
	break;

      case EVX_LotShift :
	EV_CURTP->SetShift(new_lot_information);
	break;

      case EVX_LotHead :
	{
	  int head = atoi(new_lot_information);
	  EV_CURTP->set_expr("TestProgData.Head", head);
	}
	break;	

      case EVX_LotTestMode :
	EV_CURTP->set_expr("TestProgData.TestMode", new_lot_information);
	break;

      case EVX_LotProtectionCode :
	EV_CURTP->set_expr("TestProgData.ProtectionCode", new_lot_information);
	break;
	
      case EVX_LotCommandMode :
	EV_CURTP->set_expr("TestProgData.CommandMode", new_lot_information);
	break;

      case EVX_LotTcName :
	EV_CURTP->set_expr("TestProgData.TcName", new_lot_information);
	break;

      case EVX_LotTesterType :
	EV_CURTP->set_expr("TestProgData.TesterType", new_lot_information);
	break;

      case EVX_LotFileName :
	EV_CURTP->set_expr("TestProgData.FileName", new_lot_information);
	break;


      case EVX_LotFileNameRev :
	EV_CURTP->set_expr("TestProgData.FileNameRev", new_lot_information);
	break;

      case EVX_LotSystemName :
	EV_CURTP->set_expr("TestProgData.SystemName", new_lot_information);
	break;

      case EVX_LotTargetName :
	EV_CURTP->set_expr("TestProgData.TargetName", new_lot_information);
	break;

      case EVX_LotTestPhase :
	EV_CURTP->set_expr("TestProgData.TestPhase", new_lot_information);
	break;

      case EVX_LotTestTemp :
	EV_CURTP->set_expr("TestProgData.TestTemp", new_lot_information);
	break;

      case EVX_LotUserText :
	EV_CURTP->set_expr("TestProgData.UserText", new_lot_information);
	break;

      case EVX_LotAuxDataFile :
	EV_CURTP->set_expr("TestProgData.AuxDataFile", new_lot_information);
	break;

      case EVX_LotPackage :
	EV_CURTP->set_expr("TestProgData.Package", new_lot_information);
	break;

      case EVX_LotDateCode :
	EV_CURTP->set_expr("TestProgData.DateCode", new_lot_information);
	break;

      case EVX_LotTestFacility :
	EV_CURTP->set_expr("TestProgData.TestFacility", new_lot_information);
	break;

      case EVX_LotTestFloor :
	EV_CURTP->set_expr("TestProgData.TestFloor", new_lot_information);
	break;

      case EVX_LotOperFreq :
	EV_CURTP->set_expr("TestProgData.OperFreq", new_lot_information);
	break;

      case EVX_LotTestSpecName :
	EV_CURTP->set_expr("TestProgData.TestSpecName", new_lot_information);
	break;

      case EVX_LotTestSpecRev :
	EV_CURTP->set_expr("TestProgData.TestSpecRev", new_lot_information);
	break;

      case EVX_LotActiveFlowName :
	EV_CURTP->set_expr("TestProgData.ActiveFlowName", new_lot_information);
	break;

      case EVX_LotTestSetup :
	EV_CURTP->set_expr("TestProgData.TestSetup", new_lot_information);
	break;

      case EVX_LotDesignRev :
	EV_CURTP->set_expr("TestProgData.DesignRev", new_lot_information);
	break;

      case EVX_LotEngrLotId :
	EV_CURTP->set_expr("TestProgData.EngrLotId", new_lot_information);
	break;

      case EVX_LotRomCode :
	EV_CURTP->set_expr("TestProgData.RomCode", new_lot_information);
	break;

      case EVX_LotTesterSerNum :
	EV_CURTP->set_expr("TestProgData.TesterSerNum", new_lot_information);
	break;

      case EVX_LotSupervisor :
	EV_CURTP->set_expr("TestProgData.Supervisor", new_lot_information);
	break;

      case EVX_LotDispCode :
	EV_CURTP->set_expr("TestProgData.DispCode", new_lot_information);
	break;

      case EVX_LotExecDesc :
	EV_CURTP->set_expr("TestProgData.ExecDesc", new_lot_information);
	break;

      case EVX_LotHandlerType :
	EV_CURTP->set_expr("TestProgData.HandlerType", new_lot_information);
	break;

      case EVX_LotCardType :
	EV_CURTP->set_expr("TestProgData.CardType", new_lot_information);
	break;

      case EVX_LotCardId :
	EV_CURTP->set_expr("TestProgData.CardId", new_lot_information);
	break;

      case EVX_LotLoadBrdType :
	EV_CURTP->set_expr("TestProgData.LoadBrdType", new_lot_information);
	break;

      case EVX_LotLoadBrdId :
	EV_CURTP->set_expr("TestProgData.LoadBrdId", new_lot_information);
	break;

      case EVX_LotDIBType :
	EV_CURTP->set_expr("TestProgData.DIBType", new_lot_information);
	break;

      case EVX_LotActiveLoadBrdName :
	EV_CURTP->set_expr("TestProgData.ActiveLoadBrdName", new_lot_information);
	break;

      case EVX_LotIfCableType :
	EV_CURTP->set_expr("TestProgData.IfCableType", new_lot_information);
	break;

      case EVX_LotIfCableId :
	EV_CURTP->set_expr("TestProgData.IfCableId", new_lot_information);
	break;

      case EVX_LotContactorType :
	EV_CURTP->set_expr("TestProgData.ContactorType", new_lot_information);
	break;

      case EVX_LotContactorId :
	EV_CURTP->set_expr("TestProgData.ContactorId", new_lot_information);
	break;

      case EVX_LotLaserType :
	EV_CURTP->set_expr("TestProgData.LaserType", new_lot_information);
	break;

      case EVX_LotLaserId :
	EV_CURTP->set_expr("TestProgData.LaserId", new_lot_information);
	break;

      case EVX_LotExtEquipType :
	EV_CURTP->set_expr("TestProgData.ExtEquipType", new_lot_information);
	break;

      case EVX_LotExtEquipId :
	EV_CURTP->set_expr("TestProgData.ExtEquipId", new_lot_information);
	break;

      case EVX_LotFabWaferId :
	EV_CURTP->set_expr("TestProgData.FabWaferId", new_lot_information);
	break;

      case EVX_LotFabWaferFrame :
	EV_CURTP->set_expr("TestProgData.FabWaferFrame", new_lot_information);
	break;

      case EVX_LotWaferMask :
	EV_CURTP->set_expr("TestProgData.WaferMask", new_lot_information);
	break;

      case EVX_LotWaferUserDesc :
	EV_CURTP->set_expr("TestProgData.WaferUserDesc", new_lot_information);
	break;

      case EVX_LotActiveWaferMapName :
	EV_CURTP->set_expr("TestProgData.ActiveWaferMapName", new_lot_information);
	break;


      default :
	TR_DEBUG0(OPERATOR_TOOL,BIT_2,0, 
		  "An unknown or incompatible type was used.\nPlease use a type compatible with EVX_LOTINFO_TYPE.");
	break;
   }
}



// *********************************************************************************
// *  Function:    EV_LOTSTATUS EAL_convert_setlot_burn_status(const char *)       *
// *                                                                               *
// *  Created:     02/02/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets an instance of EV_LOTSTATUS to requested     *
// *               burn state based on a const char * passed in from               *
// *               EAL_set_lot_information ().                                     *
// *                                                                               *
// *  Arguements:  A const char * representing the selected burn status.           *
// *                                                                               *
// *  Returns:     An instance of EV_LOTSTATUS set to the requested burn status.   *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/02/98  CEA    Created.                                 *
// *                                                                               *
// *               R6.0  02/19/98  CEA    Removed "return burn_status" from 'if'   *
// *                                      and 'else if'.  Moved remaining          *
// *                                      burn_status outside 'else'.              *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.  Added "static"     *
// *                                      keyword.                                 *
// *                                      Used by EAL_setlot_information().        *
// *********************************************************************************

static EV_LOTSTATUS EAL_convert_setlot_burn_status(const char *what_is_status)
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_convert_setlot_burn_status().  Incoming status is: %s", what_is_status );

  // Retrieve the current lot status struct so we don't inadvertently
  // overwrite the other fields...
  struct EV_LOTSTATUS burn_status = EV_CURTP->GetLotStatus();
  burn_status.test = EV_LOT_TEST(EV_UNKNOWN_TEST + 1);		// This tells the SetLotStatus to ignore this field for LotStatusTest

  if(strcasecmp(what_is_status, "PreBurn") == 0)
    burn_status.burn = EV_PRE_BURN;
  else if(strcasecmp(what_is_status, "PostBurn") == 0)
    burn_status.burn = EV_POST_BURN;
  else
    burn_status.burn = EV_UNKNOWN_BURN;
  return burn_status;
}



// *********************************************************************************
// *  Function:    const char *EAL_convert_getlot_burn_status(EV_LOTSTATUS)        *
// *                                                                               *
// *  Created:     02/02/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets an instance of EV_LOTSTATUS and returns a    *
// *               string based on the state of EV_LOTSTATUS to                    *
// *               EAL_get_lot_information ().                                     *
// *                                                                               *
// *  Arguements:  An instance of the current EV_LOTSTATUS.                        *
// *                                                                               *
// *  Returns:     A const char * representing the selected burn status.           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/02/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.  Added "static"     *
// *                                      keyword.                                 *
// *                                      Used by EAL_getlot_information().        *
// *********************************************************************************

static const char *EAL_convert_getlot_burn_status(EV_LOTSTATUS status)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_convert_getlot_burn_status()." );

  if(status.burn == EV_PRE_BURN)
    return "PreBurn";
  else if(status.burn == EV_POST_BURN)
    return "PostBurn";
  else
    return "UnKnownBurn";
}



// =================================================================================
// =                                                                               =
// =                                  Performance                                  =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    int EAL_get_performance_state ( EVX_PERFORMANCE_STATE)          *
// *                                                                               *
// *  Created:     02/02/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the performance states from the current test *
// *               program.                                                        *
// *                                                                               *
// *  Arguements:  An instance of EVX_PERFORMANCE_STATE which represents the state *
// *               to get.                                                         *
// *                                                                               *
// *  Returns:     An integer representing the value to get, True or False.        *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/02/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

int EAL_get_performance_state ( EVX_PERFORMANCE_STATE get_performance_information, STS &sts )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_performance_state()." );

  SharedMemory::lock shmLock;

  switch(get_performance_information)
  {
    case EVX_PerformanceParameter :
      if(EV_CURTP->GetParamCheck() == PARAM_FORCE_ON)
	return True;
      else
	return False;

    case EVX_PerformanceOverrideConfiguration :
      return tr_sp->config_ck_override;

    case EVX_PerformanceFlownodeSpecs :
      return EV_CURTP->GetCheckSpecsOnFlownode();

    case EVX_PerformanceUseStoredStates :
      return GetStoredStateStatus();

    case EVX_PerformancePseqCache :
      return EV_CURTP->TestChangeFlags(EVG_USE_ZIPPER_CACHE);

    case EVX_PerformanceTpaLoadFlag :
      if(EV_CURTP->GetTpaLoadFlag() == LOAD_ON_DEMAND)
	return True;
      else
	return False;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_PERFORMANCE_STATE.");
      break;
  }
  return False;     //Added for Insure++
}



// *********************************************************************************
// *  Function:    int EAL_set_performance_state ( EVX_PERFORMANCE_STATE, int)     *
// *                                                                               *
// *  Created:     02/02/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function sets the performance states of the current test   *
// *               program from shared memory.                                     *
// *                                                                               *
// *  Arguements:  An instance of EVX_PERFORMANCE_STATE which represents the state *
// *               to set.  An integer representing the value to be set, True or   *
// *               False.                                                          *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/02/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_set_performance_state ( EVX_PERFORMANCE_STATE set_performance_information , int set_state, STS &sts )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_set_performance_state().  Incoming state is: %d.", set_state );

  SharedMemory::lock shmLock;

  switch(set_performance_information)
  {
    case EVX_PerformanceParameter :
      if(set_state == True)
	EV_CURTP->SetParamCheck(PARAM_FORCE_ON);
      else
	EV_CURTP->SetParamCheck(PARAM_FORCE_OFF);
      break;

    case EVX_PerformanceOverrideConfiguration :
      if(set_state == True)
	tr_sp->config_ck_override = ev_True;
      else
	tr_sp->config_ck_override = ev_False;
      EV_CURTP->SetChangeFlags(EVG_LOADBOARD_CHANGE);
      break;

    case EVX_PerformanceFlownodeSpecs :
      if(set_state == True)
	EV_CURTP->SetCheckSpecsOnFlownode( ev_True );
      else
	EV_CURTP->SetCheckSpecsOnFlownode( ev_False );
      break;

    case EVX_PerformanceUseStoredStates :
      if(set_state == True)
	SetStoredStateStatus( ev_True );
      else
	SetStoredStateStatus( ev_False );
      break;

    case EVX_PerformancePseqCache :
      if(set_state == True)
	EV_CURTP -> SetChangeFlags (EVG_USE_ZIPPER_CACHE);
      else
	EV_CURTP -> ResetChangeFlags (EVG_USE_ZIPPER_CACHE);
      break;

    case EVX_PerformanceTpaLoadFlag :
      if(set_state == True)
	EV_CURTP -> SetTpaLoadFlag (LOAD_ON_DEMAND);
      else
	EV_CURTP -> SetTpaLoadFlag (LOAD_ON_EVA_LOAD);
      break;

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_PERFORMANCE_STATE.");
      break;
  }
}



// *********************************************************************************
// *  Function:    const char *EAL_get_performance_string ( EVX_PERFORMANCE_TYPE)  *
// *                                                                               *
// *  Created:     02/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the performance string from the current test *
// *               program.                                     *
// *                                                                               *
// *  Arguements:  An instance of EVX_PERFORMANCE_TYPE which represents the string *
// *               to get.                                                         *
// *                                                                               *
// *  Returns:     A const char * to a string representing the performance data.   *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *********************************************************************************

const char *EAL_get_performance_string ( EVX_PERFORMANCE_TYPE performance_string, STS &sts )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_performance_string()." );

  SharedMemory::lock shmLock;

  static char buffer[40];

  for(int index = 0; index < 40; index++)
    buffer[index] = '\0';

  switch(performance_string)
  {
     case EVX_PerformanceSMSize :
       sprintf(buffer, " %sbytes (%10d bytes)", EV_NS(feng(EV_CURTP->SharedMemoryUsage(), 2)), EV_CURTP->SharedMemoryUsage());
       break;

    case EVX_PerformanceVMSize :
      sprintf(buffer, " %sbytes", EV_NS(feng(EV_CURTP->VirtualMemoryUsage(), 2)));
       break;

    case EVX_PerformanceProgramSize :
      sprintf(buffer, " %sbytes", EV_NS(feng(EV_CURTP->VirtualMemoryUsage()+EV_CURTP->SharedMemoryUsage(), 2) ));
       break;

    case EVX_PerformanceStoredStates :
      sprintf(buffer, "%10d",GetValidStoredStateCnt());
       break;

    case EVX_PerformanceProgramLoad :
      sprintf(buffer, " %sS", EV_NS(feng(EV_CURTP->evTestProgLoadTime(), 4)));
       break;

    case EVX_PerformancePatternLoad :
      sprintf(buffer, " %sS", EV_NS(feng(EV_CURTP->evPatternLoadTime(), 4)));
       break;

    case EVX_PerformanceTimingResolve :
      sprintf(buffer, " %sS", EV_NS(feng(EV_CURTP->evTimingResolveTime(), 4)));
       break;

    case EVX_PerformanceFocusCalibration :

      sprintf(buffer, " %sS", EV_NS(feng(EV_CURTP->evTimingCalibration(), 4)));
       break;

    case EVX_Performance1stExecution :
      sprintf(buffer, " %sS", EV_NS(feng(EV_CURTP->evExecuteTime(ev_False), 4)));
       break;

    case EVX_PerformanceExecution :
      return EAL_get_total_test_time();

    default :
      sts.error(STS_ERROR,"An unknown or incompatible type was used.  Please use a type compatible with EVX_PERFORMANCE_TYPE.");
      break;
  }
  return buffer;
}



// *********************************************************************************
// *  Function:    const char *EAL_get_total_test_time()                           *
// *                                                                               *
// *  Created:     02/04/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function gets the total test time of all tests run.        *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     A const char * to a string representing the total test time.    *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/04/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.  Added "static"     *
// *                                      keyword.                                 *
// *                                      Used by EAL_get_performance_string().    *
// *********************************************************************************

static const char *EAL_get_total_test_time()
{
    TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_get_total_test_time()." );

    SharedMemory::lock shmLock;    // but display NOT under the semaphore otherwise

    //int number_sites = 1;
    std::stringstream buffer;
    static std::string outbuff;
    char temp_buffer[PATH_MAX];

    for(int index2 = 0; index2 < PATH_MAX; index2++)
      temp_buffer[index2] = '\0';

    Loadboard *aboard = (Loadboard *)EV_CURTP->GetActiveLoadboard(); // from OT requirements... 12-15-94 VG

    /*if ( aboard )  // 1-26-95 VG
        number_sites = aboard->GetMaxSite();*/

    EVO_Flow *flowhead = (EVO_Flow*)EV_CURTP->GetActiveNewFlow ();
    if ( flowhead )             // it blocks the status displays from updating
    {
        ev_FlowTimers *stopthis = flowhead->GetFlowTimer();  // 2-6-95 VG
        if ( stopthis )
        {
            Expr *last_time  = stopthis->GetLastExecTimeExpr();
            Expr *total_time = stopthis->GetCumulativeTimeExpr();

            //XmTextSetString(execText, NULL);
            EVO_TestProgData* tpd = (EVO_TestProgData*)EVO_TestProgData::GetTestProgData();
            ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
            for( ev_SiteNumber xs = Iter.Start(); Iter.Done() == FALSE; xs = Iter.Next())
            {
                char selected = '-';
                if (EV_CURTP->GetSelectedSites().IsSiteSet( xs) )
                    selected = '+';
                int total_runs = tpd->GetTotalPass(xs) + tpd->GetTotalFail(xs);
                float avg = 0.0;
                if (total_runs != 0)
                    avg = total_time->GetValue(xs)/total_runs;

                sprintf ( temp_buffer, "%c %2d   %7d %14s %14ss %14s\n",  selected, xs, total_runs, 
                          EV_NS(last_time->GetValue (NATURAL_FORMAT, 0, xs)),
                          EV_NS(feng(avg)),
                          EV_NS(total_time->GetValue (NATURAL_FORMAT, 0, xs) ));
                buffer << temp_buffer;
            }
        } //end if( stopthis )
    }//end if ( flowhead )
    outbuff = buffer.str();
    return outbuff.c_str();
}//end

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int EAL_getMainBackgroundResults( STS& )
{
   SharedMemory::lock shmLock;
   return EV_CURTP->getMainBackgroundResults();
}

//------------------------------------------------------------------------------
bool EAL_enableMainBackgroundResults( STS& sts )
{
   SharedMemory::lock shmLock;
   if( EV_CURTP->GetState() == EV_TP_READY )
   {
      EV_CURTP->enableMainBackgroundResults();
      return true;
   }

   sts.error( STS_ERROR, "Unable to enable main background results" );
   return false;
}

//------------------------------------------------------------------------------
bool EAL_disableMainBackgroundResults( STS& sts )
{
   SharedMemory::lock shmLock;
   if( EV_CURTP->GetState() == EV_TP_READY )
   {
      EV_CURTP->disableMainBackgroundResults();
      return true;
   }

   sts.error( STS_ERROR, "Unable to disable main background results" );
   return false;
}

void EAL_set_ShowAllExecTime( bool the_value, STS& )
{
   SharedMemory::lock shmLock;
   EV_CURTP->setShowAllExecTime( the_value );
}

bool EAL_get_ShowAllExecTime( STS& )
{
   SharedMemory::lock shmLock;
   return EV_CURTP->isShowAllExecTime();
}

// BSB 150549 11-20-2013 TransientDetect support
void EAL_set_TransientDetect( const char *paramName, bool value, STS &sts )
{
    SharedMemory::lock shmLock;
    EV_CURTP->SetTransientDetect( paramName, value );
}

// BSB 150549 11-20-2013 TransientDetect support
bool EAL_get_TransientDetect( const char *paramName, STS& sts )
{
    SharedMemory::lock shmLock;
    return EV_CURTP->GetTransientDetect( paramName );
}

// =================================================================================
// =                                                                               =
// =                              Performance: Profiler                            =
// =                                                                               =
// =================================================================================

// *********************************************************************************
// *  Function:    void EAL_profiler_start ( int do_tc = True, int do_tpa = True ) *
// *                                                                               *
// *  Created:     02/09/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function starts the profiler.  The default is set to       *
// *               collect data from both the TC and TPA.                          *
// *                                                                               *
// *  Arguements:  An integer representing the state of data collection for the TC *
// *               and an integer representing the state of data collection for    *
// *               the TPA.  The values can be True or False.                      *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_profiler_start( int do_tpa, int do_tc, STS & )
{
  TR_DEBUG2(OPERATOR_TOOL,BIT_2,0,
	    "EAL: Enter EAL_profiler_start(). Incoming states are: %d, %d.", do_tc, do_tpa );

  ProfilerWhere where;
  if ( do_tpa && do_tc ) where = ProfilerWhere::Everywhere();
  else if ( do_tpa ) where = TPA_TINDEX;
  else if ( do_tc )  where = ProfilerWhere::Everywhere() - TPA_TINDEX;

  SharedMemory::lock shmLock; 
  ProfilerSetup::toEnable( where );
}


// *********************************************************************************
// *  Function:    void EAL_profiler_stop()                                        *
// *                                                                               *
// *  Created:     02/09/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function stops the profiler.                               *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_profiler_stop( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"ot: Enter EAL_profiler_stop()." );
  SharedMemory::lock shmLock; 
  ProfilerSetup::toDisable();
}


// *********************************************************************************
// *  Function:    void EAL_profiler_transfer ( const char *profile_name)          *
// *                                                                               *
// *  Created:     02/09/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function transfers profiler characteristics to another     *
// *               test program.                                                   *
// *                                                                               *
// *  Arguements:  A const char * representing the name of the profiler            *
// *               characteristics.                                                *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_profiler_transfer ( const char *profile_name, STS &)
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,
	    "EAL: Enter EAL_profiler_transfer().  Incoming profile is: %s", EV_NS( profile_name ));
  SharedMemory::lock shmLock; 
  if( profile_name ) EV_CURTP->set_profiler_name( profile_name );
  ProfilerSetup::toPresent( EV_CURTP->get_profiler_tctpa(),
                            ProfilerHow::DO_WFC );
}


// *********************************************************************************
// *  Function:    void EAL_profiler_reset()                                       *
// *                                                                               *
// *  Created:     02/09/98 for enVision++ OS by Clifford Audinet                  *
// *                                                                               *
// *  Purpose:     This function resets the profiler to the default settings.      *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *                                                                               *
// *               R10   04/03/98  CEA    LTXsj20300 - Moved to R10.0.X baseline   *
// *                                      for EVX development.                     *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_profiler_reset( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_profiler_reset()." );
  SharedMemory::lock shmLock; 
  ProfilerSetup::toReset();
}


// *********************************************************************************
// *  Function:     int EAL_get_profiler_TPA_state()                               *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:     returns the state of the TPA flag in the testprog object        *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     int, 0 = not set, 1 = set.                                      *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
int EAL_get_profiler_TPA_state( STS & )
{ 
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_TPA_state()." );
  SharedMemory::lock shmLock; 
  ProfilerWhere where( EV_CURTP->get_profiler_tctpa() );
  return(( int )where.isSet( TPA_TINDEX ));
}


// *********************************************************************************
// *  Function:     int EAL_get_profiler_TC_state()                                *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:     returns the state of the TC flag in the testprog object         *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     int, 0 = not set, 1 = set.                                      *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
int EAL_get_profiler_TC_state( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_TC_state()." );
  SharedMemory::lock shmLock; 
  ProfilerWhere where( EV_CURTP->get_profiler_tctpa() );

  where -= TPA_TINDEX;
  return bool(( unsigned )where );
}


// *********************************************************************************
// *  Function:    int EAL_get_profiler_mode()                                     *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:     returns the profiling mode in the testprog object               *
// *                                                                               *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     int, 0 = off, 1=auto, 2= manual profiling                       *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
EVX_PROFILER_MODE EAL_get_profiler_mode( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_mode()." );
  SharedMemory::lock shmLock; 
  return ( EV_CURTP->get_profiler_mode() );
}

boolean EAL_get_profiler_level( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_level()." );
  SharedMemory::lock shmLock; 
  ProfilerHow how( EV_CURTP->get_profiler_presentation() );
  return boolean( how.isSet( ProfilerHow::DO_LEVEL ));
}

boolean EAL_get_profiler_makecsv( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_makecsv()." );
  SharedMemory::lock shmLock; 
  ProfilerHow how( EV_CURTP->get_profiler_presentation() );
  return boolean( how.isSet( ProfilerHow::GENERATE_CSV ));
}

boolean EAL_get_profiler_wfc( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_wfc()." );
  SharedMemory::lock shmLock; 
  ProfilerHow how( EV_CURTP->get_profiler_presentation() );
  return boolean( how.isSet( ProfilerHow::DO_WFC ));
}

boolean EAL_get_profiler_html( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_html()." );
  SharedMemory::lock shmLock; 
  ProfilerHow how( EV_CURTP->get_profiler_presentation() );
  return boolean( how.isSet( ProfilerHow::DO_HTML ));
}

unsigned int EAL_get_profiler_presentation( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_html()." );
  SharedMemory::lock shmLock; 
  return EV_CURTP->get_profiler_presentation();
}

// *********************************************************************************
// *  Function:     const char *EAL_get_profiler_name()                            *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:     returns the name of the wfdatalog that will be filled during    *
// *                                                 profiler transfer             *
// *  Arguements:  None.                                                           *
// *                                                                               *
// *  Returns:     const char*                                                     *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
const char *EAL_get_profiler_name( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_name()." );
  SharedMemory::lock shmLock; 
  return ( EV_CURTP->get_profiler_name());
}

const char *EAL_get_profiler_path( STS & )
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_get_profiler_path()." );
  SharedMemory::lock shmLock; 
  return ( EV_CURTP->get_profiler_path());
}

// *********************************************************************************
// *  Function:     EAL_set_TPA_TC()                                               *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:     sets the flag which tell the profiler on what to operate        *
// *                                                                               *
// *  Arguements:  int tpa, int tc                                                 *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *

// *********************************************************************************
// *  Function:     EAL_set_profiler_name()                                        *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision                     *
// *                                                                               *
// *  Purpose:      sets the name of the profiler that is used during transfer     *
// *                                                                               *
// *  Arguements:   const char *.                                                  *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_set_profiler_name( const char *profiler_name, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_name(%s).", EV_NS(profiler_name) );
  SharedMemory::lock shmLock; 
  EV_CURTP->set_profiler_name ( (char*) profiler_name );
}


// *********************************************************************************
// *  Function:     EAL_set_profiler_mode()                                        *
// *                                                                               *
// *  Created:     09/17/98 for enVision++ OS by Core enVision Crew                *
// *                                                                               *
// *  Purpose:     sets the profiling mode in the testprog object                  *
// *                                                                               *
// *  Arguments:  int.                                                             *
// *                                                                               *
// *  Returns:     void.                                                           *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R6.0  02/09/98  CEA    Created.                                 *
// *               R10   09/17/98  VG     LTXun00311 - Implement Profiler access   *
// *********************************************************************************
void EAL_set_profiler_mode( EVX_PROFILER_MODE profiler_mode, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_mode (%d).", profiler_mode );
  SharedMemory::lock shmLock; 
  EV_CURTP->set_profiler_mode( profiler_mode );
  if( profiler_mode == EVX_PROFILER_AUTOMATIC )
  {
     ProfilerSetup::toEnable( EV_CURTP->get_profiler_tctpa() );
     ProfilerSetup::toReset();
  }
  else
     ProfilerSetup::toDisable();
}

bool EAL_get_profiler_enable_stats( STS &  )
{
  SharedMemory::lock shmLock; 
  return EV_CURTP->get_profiler_enable_statistics();
}

void EAL_set_profiler_enable_stats( bool value, STS &sts  )
{
  SharedMemory::lock shmLock;
  EV_CURTP->set_profiler_enable_statistics(value);
}

int EAL_get_profiler_sample_size( STS & )
{
  SharedMemory::lock shmLock; 
  return EV_CURTP->get_profiler_sample_size();
}

void EAL_set_profiler_sample_size( int value, STS & )
{
  SharedMemory::lock shmLock; 
  EV_CURTP->set_profiler_sample_size(value);
}


void toSetProfilerPresentation( const ProfilerHow& the_how, bool the_setting )
{
   SharedMemory::lock shmLock; 
   ProfilerHow how( EV_CURTP->get_profiler_presentation() );
   if( the_setting )
      how += the_how;
   else
      how -= the_how;
   
  EV_CURTP->set_profiler_presentation( how );
}


void EAL_set_profiler_level( boolean the_value, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_level (%d).", the_value );
  toSetProfilerPresentation( ProfilerHow::DO_LEVEL | ProfilerHow::DO_NESTED | ProfilerHow::DO_FUNC, the_value );
}

void EAL_set_profiler_makecsv( boolean the_value, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_makecsv (%d).", the_value );
  toSetProfilerPresentation( ProfilerHow::GENERATE_CSV, the_value );
}

void EAL_set_profiler_wfc( boolean the_value, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_wfc (%d).", the_value );
  toSetProfilerPresentation( ProfilerHow::DO_WFC, the_value );
}

void EAL_set_profiler_html( boolean the_value, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_html (%d).", the_value );
  toSetProfilerPresentation( ProfilerHow::DO_HTML, the_value );
}

void EAL_set_profiler_presentation( unsigned int the_value, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_presentation (%d).", the_value );
  SharedMemory::lock shmLock;  
  EV_CURTP->set_profiler_presentation( the_value );
}

void EAL_set_profiler_path( const char *profiler_path, STS & )
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_set_profiler_path(%s).", EV_NS(profiler_path) );
  SharedMemory::lock shmLock; 
  EV_CURTP->set_profiler_path(( char* ) profiler_path );
}


// *********************************************************************************
// *  Function:     EAL_SetLotRetest(), EAL_GetLotRetest()                         *
// *                                                                               *
// *  Purpose:     sets up Lot Retest parameters                                   *
// *                                                                               *
// *********************************************************************************

void EAL_SetLotRetest ( bool is_lot_retest, const std::vector<int> &retest_hwbins, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_SetLotRetest(int).");
  SharedMemory::lock shmLock; 
  EV_CURTP->SetLotRetest(is_lot_retest);
  EV_CURTP->SetLotRetestBins(retest_hwbins); 
}

void EAL_GetLotRetest ( bool &is_lot_retest, std::vector<int> &retest_hwbins, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_GetLotRetest(int).");
  SharedMemory::lock shmLock; 
  retest_hwbins.clear();
  is_lot_retest = EV_CURTP->GetLotRetest();
  const IntArray &arr = EV_CURTP->GetLotRetestBinNumbers();
  int num_bins = arr.GetSize();
  for (int ii = 0; ii < num_bins; ii++)
      retest_hwbins.push_back(arr[ii]);
}

void EAL_SetLotRetest ( bool is_lot_retest, const std::vector<std::string> &retest_binnames, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_SetLotRetest(string).");
  SharedMemory::lock shmLock; 
  EV_CURTP->SetLotRetest(is_lot_retest);
  EV_CURTP->SetLotRetestBins(retest_binnames); 
}

void EAL_GetLotRetest ( bool &is_lot_retest, std::vector<std::string> &retest_binnames, STS &)
{
  TR_DEBUG0(OPERATOR_TOOL,BIT_2,0,"EAL:Enter EAL_GetLotRetest(string).");
  SharedMemory::lock shmLock; 
  retest_binnames.clear();
  is_lot_retest = EV_CURTP->GetLotRetest();
  const Chrptr1dArray &arr = EV_CURTP->GetLotRetestBinNames();
  int num_bins = arr.GetSize();
  for (int ii = 0; ii < num_bins; ii++) {
      std::string str = arr[ii].dref();
      retest_binnames.push_back(str);
  }
}

