/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: WaferDescriptor.cxx

        Created: Don Organ  April 21, 1994

 ***************************************************************************/




#include <WaferDescriptor.hxx>
#include <TestProg.hxx>
#include <Device.hxx>


const char *
Name (ev_wfr_Direction direction)
{
    switch (direction) {
	case Undefined_direction:return "Undefined_direction";
    case Left:
	return "Left";
    case Right:
	return "Right";
    case Top:
	return "Top";
    case Bottom:
	return "Bottom";
    default:
	return "Illegal Value";
    }				       /* switch */
};				       /* Name() */

const char *
Name (ev_wfr_Indicator indicator)
{
    switch (indicator) {
	case Undefined_indicator:return "Undefined_indicator";
    case Flat:
	return "Flat";
    case Notch:
	return "Notch";
    default:
	return "Illegal ev_wfr_Indicator";
    }				       /* switch */
};				       /* Name() */


const char *
Name (ev_wfr_TestState state)
{
    switch (state) {
	case EV_WaferNotest:	return "Untested";
	case EV_WaferPass:		return "Pass";
	case EV_WaferFail:		return "Fail";
	default:		return "Illegal Value";
    }
}

const char* Name
(ev_wfr_DisplayMode mode)
{
    switch (mode) {
	case EVW_HWBin:		return "by HWBin";
	case EVW_SWBin:		return "by SWBin";
	case EVW_SerialNum:	return "by Serial#";
	case EVW_SiteNum:	return "by Site";
	default:		return "Illegal Display Mode";
    }
}

#define DIAMETER_NAME "Diameter"
#define DIE_X_LENGTH "X"
#define DIE_Y_LENGTH "Y"
#define NUM_X_DIE "NUMX"
#define NUM_Y_DIE "NUMY"
#define SUBSTRATE_TYPE "SubstrateType"
#define ORIGIN_LOCATION "OriginLocation"
#define AUTO_SAVE_ENABLE "AutoSaveEnable"
#define SAVE_DESTINATION "${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml"

inline const SharedString *
EVO_WaferDescriptor::GetSharedString (const char *string)
{
    	return EV_CURTP -> GetSharedStringTable ().Submit (EV_WAFER_DESCRIPTOR, string);
}



EVO_WaferDescriptor::
EVO_WaferDescriptor (const char *name):
BaseSymbol (EV_WAFER_DESCRIPTOR, name),
Diameter_ (*this, GetSharedString (DIAMETER_NAME)),
DieXLength_ (*this, GetSharedString (DIE_X_LENGTH)), DieYLength_ (*this, GetSharedString (DIE_Y_LENGTH)),
NumXDie_ (*this, GetSharedString (NUM_X_DIE)), NumYDie_ (*this, GetSharedString (NUM_Y_DIE)),
SubstrateType_ (*this, GetSharedString (SUBSTRATE_TYPE)), IsWafer (TRUE),
Orientation_ (Undefined_direction),
OriginLocation_ (*this, GetSharedString (ORIGIN_LOCATION)),
Indicator_ (Flat),
NumberOfDie_ (0),
XCoord1stDie_ (0), YCoord1stDie_ (0),
XPosition1stDie_ (0), YPosition1stDie_ (0),
IncreasingXDirection_ (Undefined_direction), IncreasingYDirection_ (Undefined_direction),
NumPoints (0), NumTested (0), Points (BASE_SYMBOL_SHMINFO, sizeof (EVW_WaferPoint), 32, 0),
SiteSensitive (FALSE), DisplayMode (EVW_SWBin),
SaveDestination_ (SAVE_DESTINATION, BASE_SHARED_SHMINFO), AutoSaveEnable_ (*this, GetSharedString (AUTO_SAVE_ENABLE)),
RanPointIndex() 
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    Diameter_.FixType (EXPR_ANY_REAL);
    Diameter_.SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    NumXDie_.FixType (EXPR_INTEGER);
    NumXDie_.SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    NumYDie_.FixType (EXPR_INTEGER);
    NumYDie_.SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    SubstrateType_.FixType (EXPR_STRING);
    SubstrateType_.Change ("'Wafer'");          // Default to Wafer
    SubstrateType_.SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));
    OriginLocation_.FixType (EXPR_STRING);
    OriginLocation_.Change ("'LowerLeft'");    // Default to LowerLeft
    OriginLocation_.SetStatusFlag(ExprStatusType(SYSTEM_DEFAULTED_VALUE));

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
};				       /* EVO_WaferDescriptor::EVO_WaferDescriptor() */


EVO_WaferDescriptor::
EVO_WaferDescriptor (const EVO_WaferDescriptor & other):
BaseSymbol (other),
Diameter_ (other.Diameter_),
DieXLength_ (other.DieXLength_), DieYLength_ (other.DieYLength_),
NumXDie_ (other.NumXDie_), NumYDie_ (other.NumYDie_),
SubstrateType_ (other.SubstrateType_), IsWafer (other.IsWafer),
OriginLocation_ (other.OriginLocation_),
Orientation_ (other.Orientation_),
Indicator_ (other.Indicator_),
NumberOfDie_ (other.NumberOfDie_),
XCoord1stDie_ (other.XCoord1stDie_), YCoord1stDie_ (other.YCoord1stDie_),
XPosition1stDie_ (other.XPosition1stDie_), YPosition1stDie_ (other.YPosition1stDie_),
IncreasingXDirection_ (other.IncreasingXDirection_), IncreasingYDirection_ (other.IncreasingYDirection_),
NumPoints (other.NumPoints), NumTested (0), Points (other.Points, BASE_SYMBOL_SHMINFO),
SiteSensitive (other.SiteSensitive), DisplayMode (other.DisplayMode),
SaveDestination_(other.SaveDestination_, BASE_SHARED_SHMINFO), AutoSaveEnable_(other.AutoSaveEnable_),
RanPointIndex()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
};				       /* EVO_WaferDescriptor::EVO_WaferDescriptor() */

EVO_WaferDescriptor::
~ EVO_WaferDescriptor ()
{
    ResetPoints();

    SaveDestination_.free();

    if (EV_CURTP->GetActiveWaferMap() == this)
      EV_CURTP->ClearActiveWaferMap();
    if (EV_CURTP->GetDefaultWaferMap() == this)
      EV_CURTP->ClearDefaultWaferMap();
};				       /* ~EVO_WaferDescriptor() */


const char * EVO_WaferDescriptor::
Id__vtl()
const
{
    /*if (this==NULL)
	"Null EVO_WaferDescriptor";*/
    char buffer[200];
    sprintf(buffer,"EVO_WaferDescriptor named %s at %s", EV_NS(GetFullName()), EV_NS(to_cmd_line()));
    return EV_Buffer::Submit(buffer);
};					/* Id__vtl() */



void EVO_WaferDescriptor::
DebugDump__vtl (FILE * file, unsigned int indent, const char *selector)
const
{
    fprintf (file, "%sEVO_WaferDescriptor::DebugDump(): %s %s\n", EV_NS(Indent (indent)), EV_NS(GetFullName ()), EV_NS(Id ()));
    BaseSymbol::DebugDump__vtl (file, indent + 2, selector);

    fprintf (file, "%sSubstrateType: %s\n", EV_NS(Indent (indent)), EV_NS(SubstrateType_.Id ()));
    fprintf (file, "%sDiameter_: %s\n", EV_NS(Indent (indent)), EV_NS(Diameter_.Id ()));
    fprintf (file, "%sDieXLength: %s\n", EV_NS(Indent (indent)), EV_NS(DieXLength_.Id ()));
    fprintf (file, "%sDieYLength: %s\n", EV_NS(Indent (indent)), EV_NS(DieYLength_.Id ()));
    fprintf (file, "%sNumXDie: %s\n", EV_NS(Indent (indent)), EV_NS(NumXDie_.Id ()));
    fprintf (file, "%sNumYDie: %s\n", EV_NS(Indent (indent)), EV_NS(NumYDie_.Id ()));
    fprintf (file, "%sOriginLocation: %s\n", EV_NS(Indent (indent)), EV_NS(OriginLocation_.Id()));
    fprintf (file, "%sOrientation: %s\n", EV_NS(Indent (indent)), EV_NS(::Name (Orientation_)));
    fprintf (file, "%sIndicator: %s\n", EV_NS(Indent (indent)), EV_NS(::Name (Indicator_)));
    fprintf (file, "%sNumberOfDie: %d\n", EV_NS(Indent (indent)), NumberOfDie_);
    fprintf (file, "%s1stDieCoords  (user's coords): [%d,%d]\n", EV_NS(Indent (indent)), XCoord1stDie_, YCoord1stDie_);
    fprintf (file, "%s1stDiePosition (enVision's coords): [%d,%d]\n", EV_NS(Indent (indent)), XPosition1stDie_, YPosition1stDie_);
    fprintf (file, "%sIncreasingXDirection: %s\n", EV_NS(Indent (indent)), EV_NS(::Name (IncreasingXDirection_)));
    fprintf (file, "%sIncreasingYDirection: %s\n", EV_NS(Indent (indent)), EV_NS(::Name (IncreasingYDirection_)));
    fprintf (file, "%sDieDescriptor: %s (%s)\n", EV_NS(Indent (indent)), EV_NS(DieDescriptor_.to_cmd_line()), EV_NS(DieDescriptor_->GetFullName()) );
    fprintf (file, "%sDisplayMode: %s, SiteSensitive: %s\n", EV_NS(Indent (indent)), EV_NS(::Name (GetDisplayMode ())), EV_NS(BooleanName (SiteSensitive)));
    fprintf (file, "%sAutoSaveEnable: %s, SaveDestination: %s\n", EV_NS(Indent (indent)), EV_NS(AutoSaveEnable_.Id()), EV_NS(SaveDestination_.dref()));

    if (NumPoints > 0) {
	fprintf (file, "%sNumPoints = %d\n", EV_NS(Indent (indent)), NumPoints);
	EVW_WaferPoint *PointArr = GetPoints ();
	if (PointArr != NULL) {
	    for (int ii = 0; ii < NumPoints; ii++) {
	   	fprintf (file, "%sCoord %5d: %5d,   Bin = %4d, Status = %s, Site = %d\n", EV_NS(Indent (indent+1)), PointArr[ii].GetXCoord (),
			PointArr[ii].GetYCoord (), PointArr[ii].GetSWBin (),  EV_NS(::Name (PointArr[ii].GetState ())),
			PointArr[ii].GetSite ());
	    }
   	}
    }

    fprintf (file, "%sEnd of EVO_WaferDescriptor::DebugDump()\n", EV_NS(Indent (indent)));

};				       /* DebugDump__vtl() */


struct ValidStringRec {
    const char *str;
    const char *valid_strs[3];
    boolean status;
};
static ValidStringRec SubstrateStrings[] = {
    { "Wafer", { "Wafer", "wafer", "WAFER" }, TRUE },
    { "Strip", { "Strip", "strip", "STRIP" }, FALSE },
    { "Tray",  { "Tray",  "tray",  "TRAY" }, FALSE },
};

void EVO_WaferDescriptor::
SetSubstrateType(const char *type)
{
    if ((type != NULL) && (type[0] != '\0')) {
        for (int si = 0; si < EV_DIM(SubstrateStrings); si++) {
            for (int ii = 0; ii < EV_DIM(SubstrateStrings[si].valid_strs); ii++) {
                if (strcmp(type, SubstrateStrings[si].valid_strs[ii]) == 0) {
                    std::string buff("'");
                    buff += SubstrateStrings[si].str;
                    buff += "'";
                    SubstrateType_.Change(buff.c_str());
                    IsWafer = SubstrateStrings[si].status;
                    return;
                }
            }
        }
        char buff[1024];
        sprintf(buff, "Unsupported SubstrateType %s was set on WaferDescriptor %s. Must be \"Wafer\", \"Strip\", or \"Tray\".", EV_NS(type), EV_NS(GetName()));
        tr_error_handler (ERR_ADVISORY, BASE_SYMBOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
}

const char *EVO_WaferDescriptor::
GetSubstrateType() const
{
    return SubstrateType_.GetValue(NATURAL_FORMAT);
}

bool EVO_WaferDescriptor::
IsWaferSubstrate() const
{
    return IsWafer;
}
static ValidStringRec LocationStrings[] = {
    { "LowerLeft", { "LowerLeft", "LOWERLEFT", "lowerleft" }, TRUE },
    { "UpperRight", { "UpperRight", "UPPERRIGHT", "upperright" }, FALSE },
    { "LowerRight", { "LowerRight", "LOWERRIGHT", "lowerright" }, FALSE },
    { "UpperLeft",  { "UpperLeft",  "UPPERLEFT",  "upperleft" }, FALSE },
    { "Center",  { "Center",  "CENTER",  "center" }, FALSE },
};


void EVO_WaferDescriptor::
SetOriginLocation(const char *location)
{
    if ((location != NULL) && (location[0] != '\0')) {
        int si = 0;
        for (si = 0; si < EV_DIM(LocationStrings); si++) {
            for (int ii = 0; ii < EV_DIM(LocationStrings[si].valid_strs); ii++) {
                if (strcmp(location, LocationStrings[si].valid_strs[ii]) == 0) {
                    std::string buff("'");
                    buff += LocationStrings[si].str;
                    buff += "'";
                    OriginLocation_.Change(buff.c_str());
                    return;
                }
            }
        }
        char buff[1024];
        sprintf(buff, "Unsupported OriginLocation %s was set on WaferDescriptor %s. Must be one of : ", EV_NS(location), EV_NS(GetName()));
        for (si = 0; si < EV_DIM(LocationStrings); si++) {
            if (si > 0)
                strcat(buff, ", ");
            strcat(buff, "\"");
            strcat(buff, LocationStrings[si].valid_strs[0]);
            strcat(buff, "\"");
        }
        strcat(buff, ".");
        tr_error_handler (ERR_ADVISORY, BASE_SYMBOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
}

const char *EVO_WaferDescriptor::
GetOriginLocation() const
{
    return OriginLocation_.GetValue(NATURAL_FORMAT);
}

Expr *
EVO_WaferDescriptor::GetDiamterExpr ()
{
    return &Diameter_;
};

Expr *
EVO_WaferDescriptor::GetDieXExpr ()
{
    return &((EVO_WaferDescriptor *) this) -> DieXLength_;
};

Expr *
EVO_WaferDescriptor::GetDieYExpr ()
{
    return &DieYLength_;
};

void
EVO_WaferDescriptor::Indicator (ev_wfr_Indicator ii)
{
    Indicator_ = ii;
};

Expr *
EVO_WaferDescriptor::GetNumXDieExpr ()
{
    return &NumXDie_;
};

Expr *
EVO_WaferDescriptor::GetNumYDieExpr ()
{
    return &NumYDie_;
};

unsigned
EVO_WaferDescriptor::NumberOfDie () const
{
    return NumberOfDie_;
};
void
EVO_WaferDescriptor::NumberOfDie (unsigned n)
{
    NumberOfDie_ = n;
};

void
EVO_WaferDescriptor::Coord1stDie (int x, int y)
{
    XCoord1stDie_ = x;
    YCoord1stDie_ = y;
};
int
EVO_WaferDescriptor::XCoord1stDie () const
{
    return XCoord1stDie_;
};
void
EVO_WaferDescriptor::XCoord1stDie (int x)
{
    XCoord1stDie_ = x;
};
int
EVO_WaferDescriptor::YCoord1stDie () const
{
    return YCoord1stDie_;
};
void
EVO_WaferDescriptor::YCoord1stDie (int y)
{
    YCoord1stDie_ = y;
};

void
EVO_WaferDescriptor::Position1stDie (int x, int y)
{
    XPosition1stDie_ = x;
    YPosition1stDie_ = y;
};

int
EVO_WaferDescriptor::XPosition1stDie () const
{
    return XPosition1stDie_;
};

void
EVO_WaferDescriptor::XPosition1stDie (int x)
{
    XPosition1stDie_ = x;
};
int
EVO_WaferDescriptor::YPosition1stDie () const
{
    return YPosition1stDie_;
};
void
EVO_WaferDescriptor::YPosition1stDie (int y)
{
    YPosition1stDie_ = y;
};

ev_wfr_Direction
EVO_WaferDescriptor::IncreasingXDirection () const
{
    return IncreasingXDirection_;
};
void
EVO_WaferDescriptor::IncreasingXDirection (ev_wfr_Direction x)
{
    IncreasingXDirection_ = x;
};

ev_wfr_Direction
EVO_WaferDescriptor::IncreasingYDirection () const
{
    return IncreasingYDirection_;
};
void
EVO_WaferDescriptor::IncreasingYDirection (ev_wfr_Direction y)
{
    IncreasingYDirection_ = y;
};
const char*
EVO_WaferDescriptor::SaveDestination() const
{
    return (SaveDestination_.dref());
}
void
EVO_WaferDescriptor::SaveDestination(const char* path)
{
    SaveDestination_.strcpy(path, BASE_SHARED_SHMINFO);
}

Expr*
EVO_WaferDescriptor::GetAutoSaveEnableExpr()
{
    return &AutoSaveEnable_;
}

void EVO_WaferDescriptor::
ResetPoints ()
{
    EVW_WaferPoint *PointArr = GetPoints ();
    tr_assert ((PointArr != NULL) || (NumPoints < 1));
    for (int ii = 0; ii < NumPoints; ii++)
	PointArr[ii].Reset ();
    NumTested = 0;
}

void EVO_WaferDescriptor::
SetPoint (int SWBin, boolean P_F, int HWBin, unsigned SN,
          ev_SiteNumber site, const char *bin_name)
{
    int Xcoord = EV_CURTP -> GetWaferXCoord (site);
    int Ycoord = EV_CURTP -> GetWaferYCoord (site);
    if ((Xcoord == ev_NoWaferCoord) || (Ycoord == ev_NoWaferCoord))
	return;

    EVW_WaferPoint *PointArr = GetPoints ();
    tr_assert ((PointArr != NULL) || (NumPoints < 1));
    int CoordPoint = -1;
    for (int ii = 0; ii < NumPoints; ii++) {
	if (PointArr[ii].CheckCoord (Xcoord, Ycoord)) {
	    CoordPoint = ii;
	    break;
	}
    }
    if (CoordPoint < 0) {
	Points.PreSize (NumPoints);
	PointArr = GetPoints ();
	CoordPoint = NumPoints;
	PointArr[NumPoints++].SetCoord (Xcoord, Ycoord);
    }

    if (PointArr[CoordPoint].GetState () != EV_WaferNotest) { 		/* Need to back counts out of test program */
	if (EV_CURTP -> GetRunMode () == EV_TP_TEST)
        {
	    EV_CURTP -> BackOutBinResult (PointArr[CoordPoint].GetSWBin (), PointArr[CoordPoint].GetHWBin (),
                        PointArr[CoordPoint].GetSite (), PointArr[CoordPoint].GetSWBinName());
            PointArr[CoordPoint].SetRetestFlag(TRUE);
        }
        else if (EV_CURTP -> GetRunMode () == EV_TP_RETEST)
        {
            PointArr[CoordPoint].SetRetestFlag(TRUE);
        }
    }
    else
	NumTested++;

    PointArr[CoordPoint].SetInfo (SWBin, P_F, HWBin, SN, site, bin_name);
    StuffRunPoint (site, CoordPoint); // record last point executed
}

/* ***************************************************************************** */
/* ***************************************************************************** */

ev_wfr_DisplayMode EVO_WaferDescriptor::
GetDisplayMode () const
{
    return DisplayMode;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

#if PHASE_EXEC_LIB
#include <ev_datalog.hxx>

void EVO_WaferDescriptor::
ProcessDatalog ()
{
    tr_assert (this != NULL);
    EV_WaferDlog *dlog = new EV_WaferDlog ();
    dlog -> SetResult (TRUE);
    dlog -> SetFileName (__FILE__);
    dlog -> SetLineNo (__LINE__);
    dlog -> SetComment (GetComment ());
    dlog -> SetDeviceName (EV_CURTP -> GetDevice ());
    dlog -> SetLotID (EV_CURTP -> GetLotId ());
    dlog -> SetWaferID (EV_CURTP -> GetWaferId ());

						/* start of Wafer specific stuff */
    dlog -> SetNumDie (NumberOfDie ());
    dlog -> SetNumTested (GetNumTested ());
    dlog -> SetNumPoints (GetNumPoints ());
    dlog -> SetDisplayMode (GetDisplayMode ());
						/* orientation stuff */
    EVW_WaferPoint *PointArr = GetPoints ();
    tr_assert ((PointArr != NULL) || (NumPoints < 1));
    int min_x = 0; int min_y = 0; int max_x = 0; int max_y = 0;
    for (int ii = 0; ii < NumPoints; ii++) {	/* calculate min and max points */
	int Xcoord = PointArr[ii].GetXCoord ();
	if (Xcoord < min_x)
	    min_x = Xcoord;
	if (Xcoord > max_x)
	    max_x = Xcoord;
	int Ycoord = PointArr[ii].GetYCoord ();
	if (Ycoord < min_y)
	    min_y = Ycoord;
	if (Ycoord > max_y)
	    max_y = Ycoord;
	dlog -> SetInfo (ii, PointArr[ii].GetXCoord (), PointArr[ii].GetYCoord (), PointArr[ii].GetSWBin (),
			PointArr[ii].GetHWBin (), PointArr[ii].GetSerialN (), PointArr[ii].GetState (),
			PointArr[ii].GetRetestFlag (), PointArr[ii].GetSite ());
    }
    dlog -> SetRefCoords (min_x, min_y, max_x, max_y);
    int Xdim = max_x - min_x + 1;
    int Ydim = max_y - min_y + 1;
    if (IncreasingXDirection () == Left)
	Xdim *= -1;
    if (IncreasingYDirection () == Top)
	Ydim *= -1;
    dlog -> SetDimensions (Xdim, Ydim);

    dlog -> SetTime ();
    dlog -> DlogImmediateFormat ();
}
#endif

/* ***************************************************************************** */

EVW_WaferPoint::
EVW_WaferPoint()
  : SWBinName(),
    RetestFlag(FALSE),
    
    XCoord (ev_NoWaferCoord),
    YCoord (ev_NoWaferCoord),
    SWBin (-1),
    HWBin (-1),
    SerialN (0),
    State (EV_WaferNotest),
    Site (1)
{
}

EVW_WaferPoint::
~EVW_WaferPoint()
{
  SWBinName.free();
}

void EVW_WaferPoint::
SetCoord (int x, int y)
{
    XCoord = x;
    YCoord = y;
}

void EVW_WaferPoint::
SetInfo (int bin, boolean P_F, int hw_bin, unsigned SN,
         ev_SiteNumber site, const char *bin_name)
{
    SWBin = bin;
    HWBin = hw_bin;
    SerialN = SN;
    State = P_F ? EV_WaferPass : EV_WaferFail;
    Site = site;

    if (!SWBinName.IsNull())
    {
      SWBinName.free();
      SWBinName.SetNull();;
    }

    if (bin_name)
    {
      SWBinName.strcpy(bin_name, BASE_SHMINFO);
    }
}

void EVW_WaferPoint::
SetRetestFlag (boolean flag)
{
    RetestFlag = flag;
}

void EVW_WaferPoint::
Reset ()
{
    SWBin = -1;
    HWBin = -1;
    SerialN = 0;
    State = EV_WaferNotest;
    Site = 1;
    RetestFlag = FALSE;

    if (!SWBinName.IsNull())
    {
      SWBinName.free();
      SWBinName.SetNull();;
    }
}

EVW_WaferPoint *EVO_WaferDescriptor::GetPoint ( int num )  // returns a waferpoint (die) at a specific index
{
  if ( num >= 0 && num < NumPoints )
    {
      EVW_WaferPoint *PointArr = GetPoints ();
      if (PointArr)
	return (EVW_WaferPoint *)&PointArr[num];
    }
  return NULL;
}

EVW_WaferPoint *EVO_WaferDescriptor::GetRunPoint( ev_SiteNumber sitex ) 
{
  return GetPoint ( (int)RanPointIndex.GetValue(sitex) ); 
}

ev_multi_int32 EVO_WaferDescriptor::GetRunPoints() 
{
  return RanPointIndex; 
}

void EVO_WaferDescriptor::StuffRunPoint ( int sitex, int num )  
{
  RanPointIndex[sitex] = num; // last die index tested 102168
}

