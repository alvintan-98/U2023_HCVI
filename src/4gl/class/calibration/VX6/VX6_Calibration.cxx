 /**********************************************************************
// Author:   Rajshri Kumar
// Module:   VX6_Calibration.cxx
// Description:
// History: 
//
*************************************************************************///
#include <unistd.h>
#include <VX6_tester_specific.hxx>

#if !defined(CALIBRATION_HXX)
#include <Calibration.hxx>
#endif

#if !defined(TESTPROG_HXX)
#include <TestProg.hxx>
#endif

#if !defined(TESTPROGDATA_HXX)
#include <TestProgData.hxx>
#endif

#if !defined(RUNTIMEDATA_HXX)
#include <RunTimeData.hxx>
#endif

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

#if !defined(RTUS_STUBS_H)
#include <rtus_stubs.h>
#endif

#if !defined(DEVICE_HXX)
#include <Device.hxx>
#endif

#if defined(PHASE_EXEC_LIB)
#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>  //For tr_write_int, tr_read_int, etc.
#endif
#endif  //#if defined(PHASE_EXEC_LIB)

#if !defined(TEST_PROG_STAGE3_HXX)
#include <TestProg_Stage3.hxx>
#endif

#include <alloca.h>

EVO_Calibration* EVO_Calibration::StandardCalObject = NULL;
// this initialization can take place here since it's NULL. Otherwise it needs
// to be set up in rtm/globals.cxx



static const char* CalTypeName[] =
// This is index by the EVO_Calibration::CalibrationMethod enumeration. 
{
    "Standard",
    "Focused",
    "ILLEGAL"
};

static const char* CalModeName[] =
// This is index by the EVO_Calibration::CalibrationMethod enumeration. 
{
    "Execute_Calibration",
    "Load_From_File",
    "ILLEGAL"
};

inline 
const SharedString*
EVO_Calibration::GetSharedString(const char* string)
{
   	return EV_CURTP->GetSharedStringTable().Submit (EV_CALIBRATION, string);
}


EVO_Calibration::
EVO_Calibration (const char *name)
  : BaseSymbol(EV_CALIBRATION,name),
    LocalCalID(*this, GetSharedString(LocalCalIDExprName)),
    CalID(*this, GetSharedString(CalIDExprName)),
    FileName(*this, GetSharedString(CalFileExprName)),
    ActiveFlowNode(), TransactionCount (-1), CalLoaded(FALSE),
    CachedRTDOffsets(BASE_SHARED_SHMINFO, TR_NO_FLOAT, 64),
    UserLB_Lengths(BASE_SHARED_SHMINFO, TR_NO_FLOAT, 64),
    CachedRTDTransCnt(BASE_SHARED_SHMINFO, 0, 64)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    LocalCalID.FixType(EXPR_INTEGER);
    SetLocalCalID(StandardCalID);  //Default to standard cal ID
    LocalCalID.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                            | SYSTEM_DEFAULTED_VALUE));
    if (EV_CURTP->StandardCalDone() == FALSE)  //is NextCalID != EVO_Calibration::StandardCalID?
    {
        tr_assert(name != NULL);  //Make sure cal object name is not NULL
        tr_assert(strcmp(name, StandardCalObjectName) == 0);
        int cal_id = EV_CURTP->AllocateCalibrationId();
        tr_assert(cal_id == StandardCalID);
        SetReserved();
    }
    
    char cal_id_expr[128];
    sprintf(cal_id_expr,
            "SelectCalID(%s.%s, %s.%s, .%s)", 
            EV_NS(EVO_TestProgData::TestProgDataName),
            EV_NS(EVO_TestProgData::CalMethodName),
            EV_NS(StandardCalObjectName),
            EV_NS(LocalCalIDExprName),
            EV_NS(LocalCalIDExprName));
    CalID.FixType(EXPR_INTEGER);
    CalID.Change(cal_id_expr);
    CalID.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                       | SYSTEM_DEFAULTED_VALUE));

    FileName.FixType(EXPR_STRING);
    FileName.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                          | SYSTEM_DEFAULTED_VALUE));

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_Calibration::
EVO_Calibration(const EVO_Calibration &other)
  : BaseSymbol(other),
    LocalCalID(other.LocalCalID, *this, GetSharedString(LocalCalIDExprName)),
    CalID(other.CalID, *this, GetSharedString(CalIDExprName)),
    TransactionCount (-1), CalLoaded(other.CalLoaded),
    CachedRTDOffsets(BASE_SHARED_SHMINFO, TR_NO_FLOAT, 64),
    UserLB_Lengths(BASE_SHARED_SHMINFO, TR_NO_FLOAT, 64),
    CachedRTDTransCnt(BASE_SHARED_SHMINFO, 0, 64)
{
}

Expr* EVO_Calibration::
GetCalIDExpr()
{
    return &CalID;
}

void EVO_Calibration::
SetLocalCalID(int value)
{
    int old_cal_id = GetCalID();
    LocalCalID.Jam(value);
    if (old_cal_id != GetCalID())
        // If this change causes the calid that will actually be used to change,
        // then make sure that the stored states that depend on this cal id are
        // reset. 
    {
        SetAncChange(this, EVO_Status::ChangedExpr);
    }
}

int EVO_Calibration::
GetCalID()
{
    return CalID.GetIntValue();
}

int EVO_Calibration::
GetLocalCalID()
{
    return LocalCalID.GetIntValue();
}

boolean EVO_Calibration::
GetCalObjStatus() const
{
    return CalLoaded;  
}
void EVO_Calibration::
SetCalObjStatus(boolean status)
{
    CalLoaded = status;
}

int EVO_Calibration::
AllocLocalCalIDMaybe()
{
    (void)GetStandardCalObject();
    int rval = StandardCalID;
#if defined(PHASE_EXEC_LIB)
    rval = LocalCalID.GetIntValue();
    if ((this != StandardCalObject)
        && (TransactionCount != EV_CURTP->GetCalTransactionCount()))
        // If this is the standard cal object, or we've already calibrated for
        // this object, then we don't need to bother.
    {
        if (rval == StandardCalID)
            // This means that we haven't actually allocated an id for this
            // object yet, so allocate it
        {
            rval = EV_CURTP->AllocateCalibrationId();
            SetLocalCalID(rval);
        }
        
        // Now setup the flownode context. This is used for error checking
        // later. By doing this, we know what the entire setup is that this
        // object was calibrated to.
        EVO_FlowNode* fnode = ev_RunTime.GetEVOFlowNode();
        EV_ASSERT0(fnode != NULL, "Encountered a NULL FlowNode at runtime");
        ActiveFlowNode = *fnode;
        
        TransactionCount = EV_CURTP->GetCalTransactionCount();
    }
#endif
    return rval;
}

void EVO_Calibration::
SetFileName(const char* file_name)
{
    FileName.Change(file_name);
    if (file_name == NULL)
    {
        FileName.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                              | SYSTEM_DEFAULTED_VALUE));
    }
}

const char* EVO_Calibration::
GetFileName() const
{
    const char* rval = GetName();
    if (FileName.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) == FALSE)
    {
        rval = FileName.GetValue(NATURAL_FORMAT);
    }
    return rval;
}

const EVO_FlowNode* EVO_Calibration::
GetFlowNodeContext() const
{
    EVO_Calibration* This = (EVO_Calibration*)this;
    if (TransactionCount != EV_CURTP->GetCalTransactionCount())
        This->ActiveFlowNode.SetNull(); 
    return (const EVO_FlowNode*)ActiveFlowNode.dref();
}

void EVO_Calibration::
InitializeEnum()
{
    int MethodEnumIndex = ev_EnumCreateType(CalMethodTypeName,
                                            NUM_CAL_TYPES,
                                            SystemDefined);
    tr_assert (MethodEnumIndex >= 0);
    int ii = 0;
    for ( ii = 0; ii < NUM_CAL_TYPES; ii++)
    {
	ev_EnumAddElement (MethodEnumIndex, CalTypeName[ii], ii);
    }

    int ModeEnumIndex = ev_EnumCreateType(CalModeTypeName,
                                          NUM_CAL_MODES,
                                          SystemDefined);
    tr_assert(ModeEnumIndex >= 0);
    for (ii = 0; ii < NUM_CAL_MODES; ii++)
    {
	ev_EnumAddElement (ModeEnumIndex, CalModeName[ii], ii);
    }
}

const char* EVO_Calibration::
GetCalMethodName(EVO_Calibration::CalibrationMethod method)
{
    if ((method >= STANDARD)
        && (method < NUM_CAL_TYPES))
    {
        return CalTypeName[method];
    }
    else
        return CalTypeName[NUM_CAL_TYPES];
}

const char* EVO_Calibration::
GetCalModeName(EVO_Calibration::CalibrationMode mode)
{
    if ((mode >= EXECUTE_CALIBRATION)
        && (mode < NUM_CAL_MODES))
    {
        return CalModeName[mode];
    }
    else
        return CalModeName[NUM_CAL_MODES];
}

EVO_Calibration* EVO_Calibration::
GetStandardCalObject()
{
    if (StandardCalObject == NULL)
    {
        StandardCalObject = (EVO_Calibration*)(TR_FindSymbol(StandardCalObjectName,
                                                             EV_CALIBRATION));
        EV_ASSERT0(StandardCalObject != NULL,
                   "NULL StandardCalObject");
    }
    return StandardCalObject;
}

EVO_Calibration::
~EVO_Calibration()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    Notify(EV_CALIBRATION,1,-1,-1);
}

void EVO_Calibration::
DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
    if(this != NULL)
    {
        fprintf(file,"%sDebugDump of Calibration %s\n", 
                EV_NS(Indent(indent)),EV_NS(GetName()));
        fprintf(file,"%sLocalCalID = %s\n", 
                EV_NS(Indent(indent)), EV_NS(LocalCalID.Id()));
        fprintf(file, "%sCalID = %s\n", 
                EV_NS(Indent(indent)), EV_NS(CalID.Id()));
        fprintf(file, "%sTransactionCount = %d, system trans count = %d\n", 
                EV_NS(Indent(indent)),
                TransactionCount,
                EV_CURTP->GetCalTransactionCount());
        fprintf(file, "%sFlownode Context = %s\n", 
                EV_NS(Indent(indent)),
                EV_NS(GetFlowNodeContext()->Id()));
    }
    else
        fprintf(file,"%s EVO_Calibration: this = NULL\n", EV_NS(Indent(indent)));
}

void EVO_Calibration::
AddAncestor__vtl(const BaseStatusObj* backarc)
{
    if (backarc != NULL)
    {
#if 0	/* Backed out for the XOR project. Functionality should be moved to TestMethod. */
        if (EVT_OBJ_IS_TEST(backarc))
        {
            int num = NumAncestors();
            for (int ii = 0; ii < num; ii++)
            {
                BaseStatusObj* anc = GetAncestor(ii);
                // Issue a warning if the ancestor is also a test. Note that the
                // login here --------------------------------+
                // seems inverted, but it's not, this is      |
                // asserting that the type is not test and    | 
                // warning if it is.                          V 
                EV_WARNING2(((anc != NULL) && !EVT_OBJ_IS_TEST(anc)),
                            "Calibration object %s is already being "
                            "calibrated in test %s",
                            GetFullName(),
                            ((BaseSymbol*)anc)->GetFullName());
                // Note that the downcasting is safe because an object of
                // type EV_TEST or EV_ETEST is always a BaseSymbol.
            }
        }
#endif
        BaseStatusObj::AddAncestor__vtl(backarc);
        // This needs to be __vtl so that an infinite loop won't be created. 
    }
}

//EVO_Calibration::GetRtdOffset
//Returns the non-integer portion of the currently programmed RTD value.
//The values is cached in the object.  If the base period has changed the
//value will need to be updated.
#if defined(PHASE_EXEC_LIB)
double EVO_Calibration::
GetRtdOffset(int channel)
{
#if 0

   int errval, *errptr = &errval;
   int int_RTD = 0;
   if ((channel > -1) && (channel < PINS_PER_TPA))
   {
      if (CachedRTDTransCnt[channel] != EV_CURTP->Stage3()->GetCTMUTransactionCount())
      {
         //Recalculate
//         int_RTD = read_int(FAPRTD, TCH(channel), __FILE__, __LINE__);
         int_RTD = tr_read_int(TPA_0, FAPRTD, ~channel, errptr);
         CachedRTDOffsets[channel] = EV_CURTP->Stage3()->GetBasePeriod() * (((double)(int_RTD & 0x3F)) / 0x40);
         CachedRTDTransCnt[channel] = EV_CURTP->Stage3()->GetCTMUTransactionCount();
         TR_DEBUG2(GPIB_COMMAND, BIT_0, FALSE, "GetRtdOffset: Channel %d Recalculating RTD offset for transaction count of %d", channel, CachedRTDTransCnt[channel]); 
      }

      TR_DEBUG2(GPIB_COMMAND, BIT_0, FALSE, "GetRtdOffset: Channel %d RTD offset = %fpS", channel, CachedRTDOffsets[channel] * 1e12); 
      return(CachedRTDOffsets[channel]);
      
   }
   else
      return(0.0);

   //This is valid ONLY for the VX250 tester type.
#else
   if (channel == 0)
      ;  //Do nothing statement to satisfy the compiler.

   return(0.0);
#endif
}

void EVO_Calibration::
ResetRtdTransCnts()
{
   for (int channel = 0; channel < PINS_PER_TPA; channel++)
      CachedRTDTransCnt[channel] = 0;
}

void EVO_Calibration::
StuffUserLB_Length(int32 tchan, double TDRvalue)
{
   if ((tchan > -1) && (tchan < PINS_PER_TPA))
   {
      UserLB_Lengths[tchan] = TDRvalue;
      TR_DEBUG2(CALIBRATION, BIT_0, FALSE, "EVO_Calibration::StuffUserLB_Length Setting channel %4d Loadboard Length to %fnS, FOCUS CAL TDR length = %fnS", tchan,  UserLB_Lengths[tchan] * 1e9);
   }
}

#endif  //#if defined(PHASE_EXEC_LIB)

/* ***************************************************************************** */

void evC_CalFileDef::
Init ()
{
    memset (this, char (0), sizeof (evC_CalFileDef));
}

#define EVc_TemplateName 	"Template"
#define EVc_EndTemplateName 	"EndTemplate"
#define EVc_DescriptionName 	"FileType"
#define EVc_RevisionName 	"Revision"
#define EVc_TimestampName 	"FileDate"
#define EVc_BuildID 	        "BuildID"
#define EVc_BuffSize		8192

/* ***************************************************************************** */
/* evC_ASCIICalFile class */
/* ***************************************************************************** */

evC_ASCIICalFile::
evC_ASCIICalFile (const char *Description, const char *Revision) : 
   Cache (), GroupNames (new StringKeeper(StringKeeper::USING_FREE)),
   Setup (), FPtr (NULL), Rev (NULL), ActiveGroup (-1),
	SBuff (), LineNo (0), Desc (NULL)
{
   EV_ASSERT0( GroupNames, "Failure to create GroupNames" );
    SetDescription (Description);
    SetRevision (Revision);
    SetBuildID (EV_NS(ev_GetBuildId()));
}

/* ***************************************************************************** */

evC_ASCIICalFile::
~evC_ASCIICalFile ()
{
    CloseFile ();
    if (Rev != NULL) {
	delete[] Rev;
	Rev = NULL;
    }
    if( Desc ) delete[] Desc;
    Desc = NULL;
    if( GroupNames ) delete GroupNames;
    GroupNames = NULL;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
AddGroup (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef)
{
    int gnum = -1;
    if ((GroupName != NULL) && (GroupDef != NULL) && (NumDef > 0)) {
	gnum = GetGroupNum (GroupName);
	if (gnum < 0) {
           if( GroupNames )
              gnum = GroupNames->add_pointer_address( strdup( GroupName ));
	}
	int NumWords = NumDef * (sizeof (evC_CalFileDef) / sizeof (int));
	Setup[gnum].Zap ();
	Setup[gnum].PreSize (NumWords - 1);
	memcpy (Setup[gnum].GetArray (), GroupDef, NumWords * sizeof (int));
    }
    return gnum;
}

/* ***************************************************************************** */

const evC_CalFileDef *evC_ASCIICalFile::
GetGroupInfo (int GroupNum, int &NumData) const
{
    if( GroupNames && ((GroupNum >= 0) && (GroupNum <= GroupNames->get_last ()))) {
	NumData = (Setup[GroupNum].LargestDefined () + 1) / (sizeof (evC_CalFileDef) / sizeof (int));
	return (const evC_CalFileDef *) Setup[GroupNum].GetArray ();
    }
    return NULL;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetGroupNum (const char *GroupName) const
{
    if((GroupName != NULL) && GroupNames ){
	int num_groups = GroupNames->get_last () + 1;
	for (int ii = 0; ii < num_groups; ii++)
        {
           const char* name = ( const char* )GroupNames->get_pointer_address( ii );
           if( name && ( strcmp(GroupName, name ) == 0 ))
		return ii;
        }
    }
    return -1;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetGroupDefIndex (int GroupNum, const char *DefName) const
{
    int num_def = 0;
    const evC_CalFileDef *Defs = GetGroupInfo (GroupNum, num_def);
    if ((DefName != NULL) && (Defs != NULL)) {
	for (int ii = 0; ii < num_def; ii++)
	   if ((Defs[ii].Token != NULL) && (strcmp(DefName, Defs[ii].Token) == 0))
		return ii;
    }
    return -1;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetDescription (const char *desc)
{
    if (Desc != NULL) {
	delete[] Desc;
	Desc = NULL;
    }
    if (desc != NULL) {
	int len = strlen (desc);
	Desc = new char[len + 1];
	tr_assert (Desc != NULL);
	strcpy (Desc, desc);
    }
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetRevision (const char *rev)
{
    if (Rev != NULL) {
	delete[] Rev;
	Rev = NULL;
    }
    if (rev != NULL) {
	int len = strlen (rev);
	Rev = new char[len + 1];
	tr_assert (Rev != NULL);
	strcpy (Rev, rev);
    }
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetBuildID (const char *buildID)
{
    if (BldID != NULL) {
	delete[] BldID;
	BldID = NULL;
    }
    if (buildID != NULL) {
	int len = strlen (buildID);
	BldID = new char[len + 1];
	tr_assert (BldID != NULL);
	strcpy (BldID, buildID);
    }
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetDescription () const
{
    return Desc;
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetRevision () const
{
    return Rev;
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetBuildID () const
{
    return BldID;
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetGroupName (int GroupNum) const
{
    if( GroupNames && ((GroupNum >= 0) && (GroupNum <= GroupNames->get_last())))
	return (const char *) (*GroupNames)[GroupNum];
    return NULL;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
GenGroup (int GroupNum, boolean DoTemplate)
{
    int num_def = 0;
    const evC_CalFileDef *Defs = GetGroupInfo (GroupNum, num_def);
    if (Defs != NULL) {
	const char *Name = (char *) GetGroupName(GroupNum);
	if (Name != NULL) {
	    char buff[32];
	    strcpy (buff, "  ");
	    if (DoTemplate)
	    	fprintf (FPtr, "%s: %s\n", EVc_TemplateName, Name);
	    else
		buff[0] = '#';
	    fprintf (FPtr, "%s", buff);
  	    boolean CRDone = FALSE;
	    for (int ii = 0; ii < num_def; ii++) {
		fprintf (FPtr, "%14s  ", Defs[ii].Token);
		if (Defs[ii].Flags & EVc_CR) {
		    fprintf (FPtr, "\n%s", buff);
		    CRDone = TRUE;
		}
		else
		    CRDone = FALSE;
	    }
	    if (CRDone == FALSE)
		fprintf (FPtr, "\n");
	    if (DoTemplate) {
	    	fprintf (FPtr, "%s:\n", EVc_EndTemplateName);
	    }
	    if (DoTemplate)
	    	fprintf (FPtr, "\n##################################################################################################\n\n");
	    else
		fprintf (FPtr, "\n");
	    ActiveGroup = GroupNum;
	}
    }
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
GenHeader ()
{
    if (FPtr != NULL) {
	fprintf (FPtr, "%s:\t%s\n", EVc_DescriptionName, (Desc != NULL) ? Desc : "");
	fprintf (FPtr, "%s:\t%s\n", EVc_RevisionName, (Rev != NULL) ? Rev : "");
	time_t dummy;
	time_t current_time = time (&dummy);
    tm t;
    char acb[32];
	fprintf (FPtr, "%s:\t%s", EVc_TimestampName, asctime (localtime (&current_time)));
	fprintf (FPtr, "#%s:\t%s\n\n", EVc_BuildID, (BldID != NULL) ? BldID : "");
	fprintf (FPtr, "##################################################################################################\n\n");
	int num_groups = ( GroupNames ? ( GroupNames->get_last() + 1 ) : 0 );
	for (int ii = 0; ii < num_groups; ii++)
	    GenGroup (ii, TRUE);
	ActiveGroup = -1;			/* Insure first group name gets printed */
	return TRUE;
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
OpenForWrite (const char *File, const char *Path)
{
    CloseFile ();
    const char *full_path = ResolveObjectFile (File, Path, FALSE, NULL);
    if (full_path != NULL) {
//	int fd = open (full_path, O_WRONLY | O_CREAT | O_TRUNC, 0666);		/* Force it to be created with open priviledge */
//	if (fd != -1)
//	    close (fd);
	FPtr = fopen (full_path, "w");
	if (FPtr != NULL) {
	    char buff[1024];
	    sprintf (buff, "chmod -f 777 %s", full_path);
	    system (buff);
	    return GenHeader ();
	}
    }
    return FALSE;
}

/* ***************************************************************************** */

#define EVc_ParseTokens  " \t\n\r"

int evC_ASCIICalFile::
ParseLine (char *buff, char **Strs, int MaxStrs)
{
    tr_assert (Strs != NULL);
    int ntok = 0;
    if (buff != NULL) {
    char* l;
	if ((Strs[ntok] = strtok_r (buff, EVc_ParseTokens, &l)) != NULL) {
	    ntok++;
	    while ((Strs[ntok] = strtok_r (NULL, EVc_ParseTokens, &l)) != NULL) {
	        ntok++;
		if (ntok >= MaxStrs)
		    break;
	    }
	}
    }
    return ntok;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetNextLine (FILE *fp, char *buff, int buff_size)
{
    while (fgets (buff, buff_size, fp) != NULL) {
	LineNo++;
	int len = strlen (buff);
	if ((len  > 0) && (buff[0] != '#'))
	    return len;
    }
    return 0;
}

static boolean evC_RemoveColon (char *buff)
{
    if (buff != NULL) {
	char *colon = strstr (buff, ":");
	if (colon != NULL) {
	    *colon = '\0';
	    return TRUE;
	}
    }
    return FALSE;
}

const char *evC_FormatAnyString (char **Strs, int NStrs, EV_StrBuff &SB)
{
    char buff[1024];
    buff[0] = '\0';
    for (int ii = 1; ii < NStrs; ii++) {
	if (Strs[ii] != NULL) {
	    strcat (buff, Strs[ii]);
	    strcat (buff, " ");
	}
    }
    return SB.Submit (buff);
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
ParseHeader ()
{
    if (FPtr != NULL) {
	LineNo = -1;
	char buff[EVc_BuffSize];
	boolean Continue = FALSE;
	char *Strs[256];
	int len = 0;
	while (Continue == FALSE) {
	    len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    if (len > 0) {
		int NTokens = ParseLine (buff, Strs, 256);
		if ((NTokens > 0) && (Strs[0] != NULL) && (evC_RemoveColon (Strs[0]))) {
		    if (strcmp(Strs[0], EVc_DescriptionName) == 0)
			SetDescription (evC_FormatAnyString (Strs, NTokens, SBuff));
		    else if (strcmp(Strs[0], EVc_RevisionName) == 0)
			SetRevision (evC_FormatAnyString (Strs, NTokens, SBuff));
		    else if (strcmp(Strs[0], EVc_TimestampName) == 0)
			;
		    else if (strcmp(Strs[0], EVc_BuildID) == 0)
			;
		    else if (strcmp(Strs[0], EVc_EndTemplateName) == 0)
			;
		    else if (strcmp(Strs[0], EVc_TemplateName) == 0) {
			char GName[128];
			GName[0] = '\0';
			if (Strs[1] != NULL)
			    strcpy (GName, Strs[1]);		/* backup GroupName */
			boolean TemplateDone = FALSE;
			int PIndex = 0;
			evC_CalFileDef Defs[256];
			while (TemplateDone == FALSE) {
			    len = GetNextLine (FPtr, buff, EVc_BuffSize);
			    if (len > 0) {
				NTokens = ParseLine (buff, Strs, 256);
				if (NTokens > 0) {
				    if (evC_RemoveColon (Strs[0]) && (strcmp(Strs[0], EVc_EndTemplateName) == 0)) {
					(void) AddGroup (GName, Defs, PIndex);
					TemplateDone = TRUE;
				    }
				    else {
					for (int ii = 0; ii < NTokens; ii++) {
					    if (Strs[ii] != NULL) {
						Defs[PIndex].Init ();
						Defs[PIndex].Token = SBuff.Submit (Strs[ii]);
						PIndex++;
					    }
					}
					if (NTokens > 1)
					    Defs[PIndex - 1].Flags |= EVc_CR;
				    }
				}
			    }
			    else
				TemplateDone = TRUE;
			}
		    }
		    else {				/* Check for first group activate */
			ActiveGroup = GetGroupNum (Strs[0]);
			Continue = TRUE;
		    }
		}
	    }
	    else
		Continue = TRUE;			/* Must have encountered EOF */
	}
	return boolean ((len > 0) && ( GroupNames && (ActiveGroup >= 0) && (ActiveGroup <= GroupNames->get_last())));
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
OpenForRead (const char *File, const char *Path)
{
    CloseFile ();
    const char *full_path = ResolveObjectFile (File, Path, FALSE, NULL);
    if (full_path != NULL) {
	FPtr = fopen (full_path, "r");
	return ParseHeader ();
    }
    return FALSE;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
CloseFile ()
{
    if (FPtr != NULL) {
	fclose (FPtr);
	FPtr = NULL;
    }
}

/* ***************************************************************************** */

static void PrintData (FILE *FPtr, evC_CalData Data, const evC_CalFileDef &Def)
{
    if ((Def.Flags & EVc_STOK) && (Def.Token != NULL)) {
	fprintf (FPtr, "%s ", Def.Token);
    }
    switch (Def.DataType) {
        case EVc_Decimal:
	    fprintf (FPtr, "%-14d  ", Data.Data.IVal);
	    break;
        case EVc_Hex:
	    fprintf (FPtr, "    0x%08X  ", Data.Data.IVal);
	    break;
        case EVc_Float:
	    fprintf (FPtr, "%14e  ", Data.Data.FVal);
	    break;
        case EVc_Voltage:
	    fprintf (FPtr, "%13sV  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Current:
	    fprintf (FPtr, "%13sA  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Resistor:
	    fprintf (FPtr, "%13sR  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Time:
	    fprintf (FPtr, "%13sS  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_LastCalDataType:
	default:
	    fprintf (FPtr, "%14s  ", "  ");
	    break;
    }
}

/* ***************************************************************************** */

/* ***************************************************************************** */

void evC_ASCIICalFile::
SaveData (const char *GroupName, const evC_CalData *Data, int NumData, boolean ForceHeader)
{
    int gnum = GetGroupNum (GroupName);
    if ((gnum >= 0) && (Data != NULL) && (NumData > 0)) {
    	int num_def = 0;
    	const evC_CalFileDef *Defs = GetGroupInfo (gnum, num_def);
    	if (Defs != NULL) {
	    EV_ASSERT3 (NumData == num_def, "evC_ASCIICalFile::SaveData (%s), NumData passed %d, expected %d",
			GroupName, NumData, num_def);
	    if (gnum != ActiveGroup) {
		fprintf (FPtr, "%s:\n", GroupName);
		GenGroup (gnum);
	    }
	    else if (ForceHeader)
		GenGroup (gnum);
	    boolean CRDone = FALSE;
 	    fprintf (FPtr, "  ");
	    for (int ii = 0; ii < NumData; ii++) {
		PrintData (FPtr, Data[ii], Defs[ii]);
		if (Defs[ii].Flags & EVc_CR) {
		    fprintf (FPtr, "\n  ");
		    CRDone = TRUE;
		}
		else
		    CRDone = FALSE;
	    }
	    if (CRDone == FALSE)
		fprintf (FPtr, "\n\n");
	    else
		fprintf (FPtr, "\n");
	}
    }
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
SyncToFile (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef)
{
   int nfound = 0;
   int gnum = GetGroupNum (GroupName);
   if (gnum >= 0) {
    	int num_def = 0;
    	evC_CalFileDef *Defs = (evC_CalFileDef *) GetGroupInfo (gnum, num_def);
	int ii = 0;
	for ( ii = 0; ii < num_def; ii++)
	    Defs[ii].UserIndex = -1;
	for (ii = 0; ii < NumDef; ii++) {
	    int tindex = GetGroupDefIndex (gnum, GroupDef[ii].Token);
	    if (tindex >= 0) {
		Defs[tindex].DataType = GroupDef[ii].DataType;
		Defs[tindex].Sort = GroupDef[ii].Sort;
		Defs[tindex].UserIndex = ii;
		nfound++;
	    }
	}
   }
   return nfound;
}

/* ***************************************************************************** */

evC_CalDataUnion evC_ParseData (char *str, evC_CalDataType)
{
    evC_CalDataUnion Res = 0;
    if (str != NULL) {
	int len = strlen (str);
	if (len > 0) {
	    if (strncmp (str, "0x", 2) == 0) {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	    else if (strncmp (str, "0X", 2) == 0) {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	    else if (isalpha (str[len - 1])) {
		if (len > 1) {
		    double Multi = 1.0;
	    	    switch (str[len - 2]) {
    			case 'a':                               /* e-18 Atto */
			    Multi = 1e-18;
			    str[len - 2] = '\0';
			    break;
    			case 'f':                               /* e-15 Femto */
			    Multi = 1e-15;
			    str[len - 2] = '\0';
			    break;
    			case 'p':                               /* e-12 Pico */
			    Multi = 1e-12;
			    str[len - 2] = '\0';
			    break;
    			case 'n':                               /* e-9 Nano */
			    Multi = 1e-9;
			    str[len - 2] = '\0';
			    break;
    			case 'u':                               /* e-6 Micro */
			    Multi = 1e-6;
			    str[len - 2] = '\0';
			    break;
    			case 'm':                               /* e-3 Milli */
			    Multi = 1e-3;
			    str[len - 2] = '\0';
			    break;
    			case 'K':                               /* e3 Kilo */
			    Multi = 1e3;
			    str[len - 2] = '\0';
			    break;
    			case 'M':                               /* e6 Mega */
			    Multi = 1e6;
			    str[len - 2] = '\0';
			    break;
    			case 'G':                               /* e9 Giga */
			    Multi = 1e9;
			    str[len - 2] = '\0';
			    break;
    			case 'T':                               /* e12 Tera */
			    Multi = 1e12;
			    str[len - 2] = '\0';
			    break;
    			case 'P':                               /* e15 Peta */
			    Multi = 1e15;
			    str[len - 2] = '\0';
			    break;
    			case 'E':                               /* e18 Exa */
			    Multi = 1e18;
			    str[len - 2] = '\0';
			    break;
			default:
			    str[len - 1] = '\0';
			    break;
		    }
		    Res.FVal = atof (str) * Multi;
	    	}
	     }
	     else if (strstr (str, "e+")) {
	    	Res.FVal = atof (str);
	     }
	     else if (strstr (str, "e-")) {
	    	Res.FVal = atof (str);
	     }
	    else {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	}
    }
    return Res;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
LoadData (evC_CalData *Data, int &NumData)
{
    int gnum = ActiveGroup;
    if ((FPtr != NULL) && (Data != NULL)) {
	boolean GDone = FALSE;
	char buff[EVc_BuffSize];
	char *Strs[256];
	const evC_CalFileDef *Defs = NULL;
	if (gnum >= 0)
	    Defs = GetGroupInfo (gnum, NumData);
	while (GDone == FALSE) {
	    int len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    if (len > 0) {
		int NTokens = ParseLine (buff, Strs, 256);
		if (NTokens > 0) {
		    if (evC_RemoveColon (Strs[0])) {		/* Group must be changing */
			gnum = GetGroupNum (Strs[0]);
			if (gnum >= 0) {
			    Defs = GetGroupInfo (gnum, NumData);
			    ActiveGroup = gnum;
			}
			else {			/* Someone must of hand edited the file so it doesn't match any longer */
			    EV_WARNING3 (FALSE, "%s: Encountered group %s (line %d) that wasn't defined yet.",
				GetDescription (), Strs[0], LineNo);
			    NumData = 0;
			    return -1;
			}
		    }
		    else {			/* Must be group data */
			if (gnum < 0) {		/* File out of sync, tell them to be more careful with the editor.. */
			    EV_WARNING2 (FALSE, "%s: Encountered user data at line %d but group wasn't defined yet.",
				GetDescription (), LineNo);
			    NumData = 0;
			    return -1;
			}
			int nread = 0;
			for (int ii = 0; ii < NTokens; ii++) {
			    if ((Strs[ii] != NULL) && strcmp(Strs[ii], Defs[nread].Token) != 0) {
			    	if (Defs[nread].UserIndex >= 0) {
				    Data[Defs[nread].UserIndex].Data = evC_ParseData (Strs[ii], Defs[nread].DataType);
				    Data[Defs[nread].UserIndex].Sort = Defs[nread].Sort;
				}
			    	nread++;
			    }
			}
			while (nread < NumData) {
	    		    len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    		    if (len > 0) {
			    	int NTokens_inner = ParseLine (buff, Strs, 256);
			    	if (NTokens_inner > 0) {
				    for (int jj = 0; jj < NTokens_inner; jj++) {
			    		if ((nread < NumData) && (Strs[jj] != NULL) && strcmp(Strs[jj], Defs[nread].Token) != 0) {
			    	    	    if (Defs[nread].UserIndex >= 0) {
					    	Data[Defs[nread].UserIndex].Data = evC_ParseData (Strs[jj], Defs[nread].DataType);
				    		Data[Defs[nread].UserIndex].Sort = Defs[nread].Sort;
					    }
			    		    nread++;
					}
				    }
				}
			    }
			    else {			/* Must be the end of the file, out of sync */
			    	EV_WARNING2 (FALSE, "%s: Encountered end of file at line %d in middle of user data block.",
				    GetDescription (), LineNo);
			    	NumData = 0;
			    	return -1;
			    }
			    GDone = TRUE;
			}
			if (nread > NumData) {		/* File out of sync again... Someone been messing with it */
			    EV_WARNING4 (FALSE, "%s: Encountered more user data (%d) than expected (%d) at line %d.",
				    GetDescription (), nread, NumData, LineNo);
			}
		    }
		}
	    }
	    else {				/* Must be the end of the file */
		NumData = 0;
		return -1;
	    }
	}
    }
    return gnum;
}


/* ***************************************************************************** */
/* PinCalRec                                                                     */
/* ***************************************************************************** */

PinCalRec::
PinCalRec(TS_Attr &attr, float levels_data[NUM_CAL_LEVELS])
{
    ts_attr = attr;
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	levels[ii] = levels_data[ii];
    }
}

PinCalRec::
~PinCalRec ()
{}

TS_Attr PinCalRec::
GetTSAttr () const
{
    return (ts_attr);
}

void PinCalRec::
SetLevelsValue (int which, float value)
{
    tr_assert((which >= 0) && (which <= NUM_CAL_LEVELS));
    levels[which] = value;
}

PinCalRec &PinCalRec::
operator= (PinCalRec& other)
{
    ts_attr = other.ts_attr;
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	levels[ii] = other.levels[ii];
    }
    /* other member data of the class */
    return (*this);
}

boolean PinCalRec::
operator== (PinCalRec &other) const
{
    if (ts_attr != other.ts_attr)
	return (FALSE);
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	if (levels[ii] > other.levels[ii]) {
	    if ((levels[ii] - other.levels[ii]) > CAL_PRECISION)
		return (FALSE);
	}
	else {
	    if ((other.levels[ii] - levels[ii]) > CAL_PRECISION)
		return (FALSE);
	}
    }
    return (TRUE);
}

boolean PinCalRec::
operator!= (PinCalRec &other) const
{
    return (!(*this == other));
}

void PinCalRec::
DebugDump (FILE *fout, int indent)
{
    tr_assert(fout != NULL);
    ts_attr.DebugDump (fout, indent);
    fprintf (fout, "%sLevels = [ ", EV_NS(BaseSharedObject::Indent(indent)));
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	fprintf (fout, "%f ", levels[ii]);
    }
    fprintf (fout, "]\n");
}


/* ***************************************************************************** */
/* PinCalRecArray                                                                */
/* ***************************************************************************** */

PinCalRecArray::
PinCalRecArray (const ev_ShmDebugInfo &debugInfo)
  : FlatArray(debugInfo, sizeof (PinCalRec))
{}

PinCalRecArray::
~PinCalRecArray ()
{}

PinCalRec& PinCalRecArray::
operator[] (int index)
{
    PreSize (index);
    return ((PinCalRec *) FlatArray::GetArray ())[index]; 
}

PinCalRec& PinCalRecArray::
operator[] (int index) const
{
    return ((PinCalRec *) FlatArray::GetArray ())[index]; 
}


/* ***************************************************************************** */
/* PinCalibrationInfo                                                            */
/* ***************************************************************************** */
PinCalibrationInfo::
PinCalibrationInfo (short tch) : tester_channel(tch), levels_info(BASE_SHARED_SHMINFO)
{}

PinCalibrationInfo::
~PinCalibrationInfo()
{}

int PinCalibrationInfo::
Search (PinCalRec *pcr_ptr) const
{
    tr_assert(pcr_ptr != NULL);
    int num_elements = levels_info.LargestDefined() + 1;
    for (int ii = 0; ii < num_elements; ii++) {
	if (levels_info[ii] == *pcr_ptr)
	    return (ii);
    }
    return (-1);
}

int PinCalibrationInfo::
AddLevelsCal (PinCalRec *pcr_ptr)
{
    tr_assert(pcr_ptr != NULL);
    int index = Search(pcr_ptr);
    if (index == -1) {
	index = levels_info.LargestDefined() + 1;
	levels_info[index] = *pcr_ptr;
    }
    return index;
}

PinCalRec *PinCalibrationInfo::
GetLevelsCal (int which) const
{
    tr_assert((which >= 0) && (which <= NumPinCalRecs ()));
    return &(levels_info[which]);
}

int PinCalibrationInfo::
NumPinCalRecs () const
{
    return (levels_info.LargestDefined() + 1);
}

void PinCalibrationInfo::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    int num_elements = levels_info.LargestDefined() + 1;
    fprintf (fout, "%sNumLevelsInfo = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_elements);
    for (int ii = 0; ii < num_elements; ii++) {
	fprintf (fout, "%sLevelsInfo[%d] :\n", EV_NS(BaseSharedObject::Indent(indent +1)), ii);
	PinCalRec *pcr_ptr = GetLevelsCal (ii);
	if (pcr_ptr != NULL) {
	    pcr_ptr -> DebugDump (fout, (indent +2));
	}
    }
}


/* ***************************************************************************** */
/* FlowNodeRecord                                                                */
/* ***************************************************************************** */
FlowNodeRecord::
FlowNodeRecord (short TCh, short rec_index, int pgid) : TesterChannel (TCh), RecordIndex (rec_index), Pgid (pgid)
{}

FlowNodeRecord::
~FlowNodeRecord ()
{}

short FlowNodeRecord::
GetTesterChannel () const
{
    return (TesterChannel);
}

int FlowNodeRecord::
GetPgid() const
{
    return (Pgid);
}

FlowNodeRecord &FlowNodeRecord::
operator= (FlowNodeRecord &other)
{
    TesterChannel = other.TesterChannel;
    RecordIndex = other.RecordIndex;
    Pgid = other.Pgid;
    return (*this);
}

boolean FlowNodeRecord::
operator== (FlowNodeRecord &other) const
{
    // Note : Only TesterChannel and RecordIndex is used for comparison. Pgid is not used for comparison.
    return ((TesterChannel == other.TesterChannel) && (RecordIndex == other.RecordIndex));
}

boolean FlowNodeRecord::
operator!= (FlowNodeRecord &other) const
{
    return (!(*this == other));
}

void FlowNodeRecord::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    fprintf (fout, "%sTester Channel = %d\n", EV_NS(BaseSharedObject::Indent(indent)), TesterChannel);
    fprintf (fout, "%sRecord Index   = %d\n", EV_NS(BaseSharedObject::Indent(indent)), RecordIndex);
    fprintf (fout, "%sPinGroup Index = %d\n", EV_NS(BaseSharedObject::Indent(indent)), Pgid);
}


/* ***************************************************************************** */
/* FlowNodeRecordArray                                                           */
/* ***************************************************************************** */
FlowNodeRecordArray::
FlowNodeRecordArray(const ev_ShmDebugInfo &debugInfo)
  : FlatArray(debugInfo, sizeof(FlowNodeRecord))
{}

FlowNodeRecordArray::
~FlowNodeRecordArray ()
{}

FlowNodeRecord& FlowNodeRecordArray::
operator[] (int index)
{
    PreSize (index);
    return ((FlowNodeRecord *) FlatArray::GetArray ())[index]; 
}

FlowNodeRecord& FlowNodeRecordArray::
operator[] (int index) const
{
    return ((FlowNodeRecord *) FlatArray::GetArray ())[index]; 
}


/* ***************************************************************************** */
/* FlowNodeCalibrationInfo                                                       */
/* ***************************************************************************** */
FlowNodeCalibrationInfo::
FlowNodeCalibrationInfo (EVO_FlowNode *fn, int num_records) : flow_node (fn), flow_node_info (BASE_SHARED_SHMINFO), master_info (NULL), cal_object (NULL)
{
    flow_node_info.PreSize(num_records);
}

FlowNodeCalibrationInfo::
~FlowNodeCalibrationInfo ()
{}

EVO_FlowNode *FlowNodeCalibrationInfo::
GetFlowNode () const
{
    return (flow_node);
}

int FlowNodeCalibrationInfo::
SearchEntry (FlowNodeRecord *fnr_ptr) const
{
    tr_assert(fnr_ptr != NULL);
    int num_entries = flow_node_info.LargestDefined() + 1;
    for (int ii = 0; ii < num_entries; ii++) {
	if (flow_node_info[ii] == *fnr_ptr) {
	    return (ii);
	}
    }
    return (-1);
}

int FlowNodeCalibrationInfo::
AddEntry (FlowNodeRecord *fnr_ptr)
{
    tr_assert(fnr_ptr != NULL);
    int index = SearchEntry (fnr_ptr);
    if (index < 0) {
	index = flow_node_info.LargestDefined () + 1;
	flow_node_info[index] = *fnr_ptr;
    }
    return index;
}

FlowNodeRecord *FlowNodeCalibrationInfo::
GetEntry (int which) const
{
    tr_assert((which >= 0) && (which <= NumEntry ()));
    return &(flow_node_info[which]);
}

int FlowNodeCalibrationInfo::
NumEntry () const
{
    return (flow_node_info.LargestDefined () + 1);
}

boolean FlowNodeCalibrationInfo::
IsMasterOf (FlowNodeCalibrationInfo *other)
{
    tr_assert(other != NULL);
    int num_entry = NumEntry ();
    int other_num_entry = other -> NumEntry ();
    if (num_entry <= other_num_entry) {
	for (int ii = 0; ii < num_entry; ii++) {
	    FlowNodeRecord *fnr_ptr = GetEntry (ii);
	    int other_search_index = other -> SearchEntry (fnr_ptr);
	    if (other_search_index < 0) {
		return (FALSE);
	    }
	}
    }
    else {
	for (int ii = 0; ii < other_num_entry; ii++) {
	    FlowNodeRecord *other_fnr_ptr = other -> GetEntry (ii);
	    int search_index = SearchEntry (other_fnr_ptr);
	    if (search_index < 0) {
		return (FALSE);
	    }
	}
    }
    return (TRUE);
}

void FlowNodeCalibrationInfo::
SetMasterCalInfo (FlowNodeCalibrationInfo *other_ptr)
{
    master_info = other_ptr;
}

FlowNodeCalibrationInfo *FlowNodeCalibrationInfo::
GetMasterCalInfo () const
{
    return (master_info);
}

void FlowNodeCalibrationInfo::
SetCalObject (EVO_Calibration *cal_ptr)
{
    cal_object = cal_ptr;
}

EVO_Calibration *FlowNodeCalibrationInfo::
GetCalObject () const
{
    return (cal_object);
}

void FlowNodeCalibrationInfo::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    fprintf (fout, "%sthis (address) = 0x%x\tmaster_info (address) = 0x%x\tcal_object (address) = 0x%x\n", EV_NS(BaseSharedObject::Indent(indent)), this, master_info, cal_object);
    int num_entries = flow_node_info.LargestDefined() + 1;
    fprintf (fout, "%sNumFlowNodeInfo = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_entries);
    for (int ii = 0; ii < num_entries; ii++) {
	fprintf (fout, "%sFlowNodeInfo[%d] :\n", EV_NS(BaseSharedObject::Indent(indent +1)), ii);
	FlowNodeRecord *fnr_ptr = GetEntry (ii);
	if (fnr_ptr != NULL) {
	    fnr_ptr -> DebugDump (fout, (indent +2));
	}
    }
}



/* ***************************************************************************** */
/* evC_LevelsCalFile */
/* ***************************************************************************** */
#include <std_cal.h>

#define EVc_LEVEL_REV		"1.00"
#define EVc_LEVEL_HANDLE	"Levels"
#define EVc_BOARD_HANDLE	"BoardInfo"

evC_LevelsCalFile::
evC_LevelsCalFile (int test_head) : AF (), Head (test_head), FileOpen (FALSE)
{
}

evC_LevelsCalFile::
~evC_LevelsCalFile ()
{
    if (FileOpen)
	CloseFile ();
}

enum evc_TokenOrder {
    c_Pin,
    c_Valid,
    c_DvlG,
    c_DvlO,
    c_DvhG,
    c_DvhO,
    c_CvlG,
    c_CvlO,
    c_CvhG,
    c_CvhO,
    c_IsrcG,
    c_IsrcO,
    c_IsnkG,
    c_IsnkO,
    c_VrefG,
    c_VrefO,
    c_VtrmG,
    c_VtrmO,
    c_VttG,
    c_VttO,
    c_TclG,
    c_TclO,
    c_TchG,
    c_TchO,
    c_PpmuFvG,
    c_PpmuFvO,
    c_PpmuFiG,
    c_PpmuFiO,
    c_PpmuMG = c_PpmuFiG + 10,
    c_PpmuMO,
    c_PpmuCM  = c_PpmuMG + 12,
    c_PpclG   = c_PpmuCM + 5,
    c_PpclO,
    c_PpchG,
    c_PpchO
};

static struct evC_CalFileDef LVRec[] = {
   { EVc_Decimal,      c_Pin,        EVc_STOK, 		0,   "Pin" },
   { EVc_Decimal,      c_Valid,      EVc_CR | EVc_STOK,	0,   "Valid" },
   { EVc_Float,        c_DvlG,       0, 		0,   "DVL_Gain" },
   { EVc_Voltage,      c_DvlO,       0, 		0,   "DVL_Offs" },
   { EVc_Float,        c_DvhG,       0, 		0,   "DVH_Gain" },
   { EVc_Voltage,      c_DvhO,       0, 		0,   "DVH_Offs" },
   { EVc_Float,        c_CvlG,       0, 		0,   "CVL_Gain" },
   { EVc_Voltage,      c_CvlO,       0, 		0,   "CVL_Offs" },
   { EVc_Float,        c_CvhG,       0, 		0,   "CVH_Gain" },
   { EVc_Voltage,      c_CvhO,       EVc_CR,		0,   "CVH_Offs" },
   { EVc_Float,        c_TclG,       0, 		0,   "TCL_Gain" },
   { EVc_Voltage,      c_TclO,       0, 		0,   "TCL_Offs" },
   { EVc_Float,        c_TchG,       0, 		0,   "TCH_Gain" },
   { EVc_Voltage,      c_TchO,       EVc_CR, 		0,   "TCH_Offs" },
   { EVc_Float,        c_IsrcG,      0, 		0,   "ISRC_Gain" },
   { EVc_Current,      c_IsrcO,      0, 		0,   "ISRC_Offs" },
   { EVc_Float,        c_IsnkG,      0, 		0,   "ISNK_Gain" },
   { EVc_Current,      c_IsnkO,      0, 		0,   "ISNK_Offs" },
   { EVc_Float,        c_VrefG,      0, 		0,   "VREF_Gain" },
   { EVc_Voltage,      c_VrefO,      0, 		0,   "VREF_Offs" },
   { EVc_Float,        c_VtrmG,      0,                 0,   "VTERM_Gain" },
   { EVc_Voltage,      c_VtrmO,      EVc_CR,            0,   "VTERM_Offs" },
   { EVc_Float,        c_VttG,       0, 		0,   "Vtt_Gain" },
   { EVc_Voltage,      c_VttO,       0, 		0,   "Vtt_Offs" },
   { EVc_Float,        c_PpmuFvG,    0, 		0,   "PPMUFV_Gain" },
   { EVc_Voltage,      c_PpmuFvO,    0, 		0,   "PPMUFV_Offs" },
   { EVc_Float,        c_PpmuFiG,    0, 		0,   "P2uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO,    0, 		0,   "P2uA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+2,  0, 		0,   "P20uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+2,  EVc_CR, 		0,   "P20uA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+4,  0, 		0,   "P200uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+4,  0, 		0,   "P200uA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+6,  0, 		0,   "P2mA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+6,  0, 		0,   "P2mA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+8,  0, 		0,   "P25mA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+8,  0, 		0,   "P25mA_FI_Offs" },
   { EVc_Float,        c_PpmuMG,     0, 		0,   "PPMUMV_Gain" },
   { EVc_Voltage,      c_PpmuMO,     EVc_CR, 		0,   "PPMUMV_Offs" },
   { EVc_Float,        c_PpmuMG+2,   0, 		0,   "P2uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+2,   0, 		0,   "P2uA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+4,   0, 		0,   "P20uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+4,   0, 		0,   "P20uA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+6,   0, 		0,   "P200uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+6,   0, 		0,   "P200uA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+8,   0, 		0,   "P2mA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+8,   EVc_CR,		0,   "P2mA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+10,  0, 		0,   "P25mA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+10,  0, 		0,   "P25mA_MI_Offs" },
   { EVc_Float,        c_PpclG,      0, 		0,   "PPCL_Gain" },
   { EVc_Voltage,      c_PpclO,      0, 		0,   "PPCL_Offs" },
   { EVc_Float,        c_PpchG,      0, 		0,   "PPCH_Gain" },
   { EVc_Voltage,      c_PpchO,      0, 		0,   "PPCH_Offs" },  
   { EVc_Current,      c_PpmuCM,     EVc_CR, 		0,   "P2uA_CM" },
   { EVc_Current,      c_PpmuCM+1,   0, 		0,   "P20uA_CM" },
   { EVc_Current,      c_PpmuCM+2,   0, 		0,   "P200uA_CM" },
   { EVc_Current,      c_PpmuCM+3,   0, 		0,   "P2mA_CM" },
   { EVc_Current,      c_PpmuCM+4,   0, 		0,   "P25mA_CM" }, 
};

static struct evC_CalFileDef SNRec[] = {
    { EVc_Decimal,      0,      EVc_STOK, 		0,   "Pin" },
    { EVc_Hex,        	1,      EVc_STOK, 		0,   "SerialNo" },
};

void evC_LevelsCalFile::
GenHeader ()
{
    char buff[512];
    sprintf (buff, "Levels Calibration file for test head: %d, Tester type: %s",
	Head, EV_NS(evR_get_tester_name (ev_ts -> UserConfig.tester_type)));
    AF.SetDescription (buff);
    AF.SetRevision (EVc_LEVEL_REV);
    AF.AddGroup (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
}

boolean evC_LevelsCalFile::
OpenForWrite (const char *File, const char *Path)
{
    if (File != NULL) {
    	char buff[256];
	const char *DefStr = ".";
	sprintf (buff, "%s_th%d", File, Head);
	if (Path == NULL)
	    Path = getenv (EVk_cal_path);
	if (Path == NULL)
	    Path = DefStr;
	GenHeader ();
	if (AF.OpenForWrite (buff, Path)) {
	    FileOpen = TRUE;
	    return TRUE;
	}
    }
    return FALSE;
}

void evC_LevelsCalFile::
SaveData (const EVk_levels_cal_t *cal_table, int num_elements)
{
    if (FileOpen) {
    	tr_assert (cal_table != NULL || num_elements < 1);
    	evC_CalData CD[EV_DIM (LVRec)];
    	int ii = 0; 
    	for ( ii = 0; ii < EV_DIM (LVRec); ii++)
	    CD[ii].Sort = LVRec[ii].Sort;
    	for (int t_pin = 0; t_pin < num_elements; t_pin++) {
    	    CD[c_Pin].Data = t_pin;
    	    CD[c_Valid].Data = cal_table[t_pin].Valid;
    	    CD[c_DvlG].Data = cal_table[t_pin].dvl.gain;
    	    CD[c_DvlO].Data = cal_table[t_pin].dvl.offset;
    	    CD[c_DvhG].Data = cal_table[t_pin].dvh.gain;
    	    CD[c_DvhO].Data = cal_table[t_pin].dvh.offset;
    	    CD[c_CvlG].Data = cal_table[t_pin].cvl.gain;
    	    CD[c_CvlO].Data = cal_table[t_pin].cvl.offset;
    	    CD[c_CvhG].Data = cal_table[t_pin].cvh.gain;
    	    CD[c_CvhO].Data = cal_table[t_pin].cvh.offset;
    	    CD[c_IsrcG].Data = cal_table[t_pin].isrc.gain;
    	    CD[c_IsrcO].Data = cal_table[t_pin].isrc.offset;
    	    CD[c_IsnkG].Data = cal_table[t_pin].isnk.gain;
    	    CD[c_IsnkO].Data = cal_table[t_pin].isnk.offset;
    	    CD[c_VrefG].Data = cal_table[t_pin].vref.gain;
    	    CD[c_VrefO].Data = cal_table[t_pin].vref.offset;
    	    CD[c_VtrmG].Data = cal_table[t_pin].vtrm.gain;
    	    CD[c_VtrmO].Data = cal_table[t_pin].vtrm.offset;
    	    CD[c_VttG].Data = cal_table[t_pin].vtt.gain;
    	    CD[c_VttO].Data = cal_table[t_pin].vtt.offset;
    	    CD[c_TclG].Data = cal_table[t_pin].tcl.gain;
    	    CD[c_TclO].Data = cal_table[t_pin].tcl.offset;
    	    CD[c_TchG].Data = cal_table[t_pin].tch.gain;
    	    CD[c_TchO].Data = cal_table[t_pin].tch.offset;
    	    CD[c_PpmuFvG].Data = cal_table[t_pin].ppmufv.gain;
    	    CD[c_PpmuFvO].Data = cal_table[t_pin].ppmufv.offset;
            
            for (ii = 0; ii < EV_PEPPMUFI_MAX_INDEX; ii++) {
               CD[c_PpmuFiG + (ii << 1)].Data = cal_table[t_pin].ppmufi[ii].gain;
               CD[c_PpmuFiG + (ii << 1) + 1].Data = cal_table[t_pin].ppmufi[ii].offset;
	    }
            for (ii = 0; ii < EV_PEPPMU_MAX_INDEX; ii++) {
               CD[c_PpmuMG + (ii << 1)].Data = cal_table[t_pin].ppmum[ii].gain;
               CD[c_PpmuMG + (ii << 1) + 1].Data = cal_table[t_pin].ppmum[ii].offset;
	    }
    	    CD[c_PpclG].Data = cal_table[t_pin].ppcl.gain;
    	    CD[c_PpclO].Data = cal_table[t_pin].ppcl.offset;
    	    CD[c_PpchG].Data = cal_table[t_pin].ppch.gain;
    	    CD[c_PpchO].Data = cal_table[t_pin].ppch.offset;
         
            for (ii = 0; ii < EV_PEPPMUFI_MAX_INDEX; ii++) {
               CD[c_PpmuCM + ii].Data = cal_table[t_pin].ppmucm[ii].offset;
            }
             
	    boolean DoHeader = boolean (((t_pin & 0xF) == 0) && (t_pin > 0));
	    AF.SaveData (EVc_LEVEL_HANDLE, CD, EV_DIM (CD), DoHeader);
	}
    	CloseFile ();
    }
}

boolean evC_LevelsCalFile::
OpenForRead (const char *File, const char *Path)
{
    if (File != NULL) {
    	char buff[256];
	const char *DefStr = ".";
	sprintf (buff, "%s_th%d", File, Head);
	if (Path == NULL)
	    Path = getenv (EVk_cal_path);
	if (Path == NULL)
	    Path = DefStr;
	if (AF.OpenForRead (buff, Path)) {
	    AF.SyncToFile (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
	    FileOpen = TRUE;
	    return TRUE;
	}
    }
    return FALSE;
}

int evC_LevelsCalFile::
LoadData (EVk_levels_cal_t *cal_table, int max_elements)
{
    tr_assert (cal_table != NULL);
    if (FileOpen) {
    	evC_CalData CD[EV_DIM (LVRec)];
	int NumRead = 0;
	int NumData = 0;
	int GNum = -1;
	int LVGroupNum = AF.GetGroupNum (EVc_LEVEL_HANDLE);
	while ((GNum = AF.LoadData (CD, NumData)) >= 0) {
	    if (GNum == LVGroupNum) {
		tr_assert (CD[0].Sort == c_Pin);
		int t_pin = CD[0].Data.IVal;
		if ((t_pin >= 0) && (t_pin < max_elements)) {
		    for (int ii = 1; ii < NumData; ii++) {
		        switch (CD[ii].Sort) {
			case c_Valid:	cal_table[t_pin].Valid = CD[ii].Data.IVal;		break;
    			case c_DvlG:	cal_table[t_pin].dvl.gain = CD[ii].Data.FVal;		break;
    			case c_DvlO:	cal_table[t_pin].dvl.offset = CD[ii].Data.FVal;		break;
    			case c_DvhG:	cal_table[t_pin].dvh.gain = CD[ii].Data.FVal;		break;
    			case c_DvhO:	cal_table[t_pin].dvh.offset = CD[ii].Data.FVal;		break;
                        case c_CvlG:	cal_table[t_pin].cvl.gain = CD[ii].Data.FVal;		break;
    			case c_CvlO:	cal_table[t_pin].cvl.offset = CD[ii].Data.FVal;		break;
    			case c_CvhG:	cal_table[t_pin].cvh.gain = CD[ii].Data.FVal;		break;
    			case c_CvhO:	cal_table[t_pin].cvh.offset = CD[ii].Data.FVal;		break;
    			case c_IsrcG:	cal_table[t_pin].isrc.gain = CD[ii].Data.FVal;		break;
    			case c_IsrcO:	cal_table[t_pin].isrc.offset = CD[ii].Data.FVal;	break;
    			case c_IsnkG:	cal_table[t_pin].isnk.gain = CD[ii].Data.FVal;		break;
    			case c_IsnkO:	cal_table[t_pin].isnk.offset = CD[ii].Data.FVal;	break;
    			case c_VrefG:	cal_table[t_pin].vref.gain = CD[ii].Data.FVal;		break;
    			case c_VrefO:	cal_table[t_pin].vref.offset = CD[ii].Data.FVal;	break;
    			case c_VtrmG:	cal_table[t_pin].vtrm.gain = CD[ii].Data.FVal;		break;
    			case c_VtrmO:	cal_table[t_pin].vtrm.offset = CD[ii].Data.FVal;	break;
    			case c_VttG:	cal_table[t_pin].vtt.gain = CD[ii].Data.FVal;		break;
    			case c_VttO:	cal_table[t_pin].vtt.offset = CD[ii].Data.FVal;		break;
    			case c_TclG:	cal_table[t_pin].tcl.gain = CD[ii].Data.FVal;		break;
    			case c_TclO:	cal_table[t_pin].tcl.offset = CD[ii].Data.FVal;		break;
    			case c_TchG:	cal_table[t_pin].tch.gain = CD[ii].Data.FVal;		break;
                        case c_TchO:	cal_table[t_pin].tch.offset = CD[ii].Data.FVal;		break;

                        case c_PpclG:	cal_table[t_pin].ppcl.gain = CD[ii].Data.FVal;		break;
                        case c_PpclO:	cal_table[t_pin].ppcl.offset = CD[ii].Data.FVal;	break;
                        case c_PpchG:	cal_table[t_pin].ppch.gain = CD[ii].Data.FVal;		break;
                        case c_PpchO:	cal_table[t_pin].ppch.offset = CD[ii].Data.FVal;        break;

                        case c_PpmuFvG:	cal_table[t_pin].ppmufv.gain = CD[ii].Data.FVal;	break;
                        case c_PpmuFvO:	cal_table[t_pin].ppmufv.offset = CD[ii].Data.FVal;	break;

                        default:
                        if ((CD[ii].Sort >= c_PpmuFiG) && (CD[ii].Sort <= (c_PpmuFiO+8))) {
                           int index = (CD[ii].Sort - c_PpmuFiG) >> 1;
                           if ((CD[ii].Sort - c_PpmuFiG) & 1)
                              cal_table[t_pin].ppmufi[index].offset = CD[ii].Data.FVal;
                           else
                              cal_table[t_pin].ppmufi[index].gain = CD[ii].Data.FVal;
                        }
                        if ((CD[ii].Sort >= c_PpmuMG) && (CD[ii].Sort <= (c_PpmuMO+10))) {
                           int index = (CD[ii].Sort - c_PpmuMG) >> 1;
                           if ((CD[ii].Sort - c_PpmuMG) & 1)
                              cal_table[t_pin].ppmum[index].offset = CD[ii].Data.FVal;
                           else
                              cal_table[t_pin].ppmum[index].gain = CD[ii].Data.FVal;
                        }
                        for (ii = 0; ii < EV_PEPPMUFI_MAX_INDEX; ii++) {
                           CD[c_PpmuCM + ii].Data = cal_table[t_pin].ppmucm[ii].offset;
                        }
                        break;
			}
		    }
		    NumRead++;
		}
	    }
	}
	CloseFile ();
 	return NumRead;
    }
    return 0;
}

void evC_LevelsCalFile::
CloseFile ()
{
   if (FileOpen) {
	AF.CloseFile ();
	FileOpen = FALSE;
   }
}








