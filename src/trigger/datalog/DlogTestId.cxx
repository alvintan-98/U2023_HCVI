/*************************************************************************

        Copyright:      (C) Trillium, A Division of LTX 1992. All rights Reserved

        Filename:       DlogTestId.cxx
        Created:	Don Organ June 26, 1992

        Purpose:	Implement the TestId class. See the enVision 3GL
			Datalogging design document.

***************************************************************************/

#include <string.h>
#include <ev_datalog.hxx>

/*-------------------------------------------
		DlogTestId::DlogTestId()
  -------------------------------------------*/
DlogTestId::
DlogTestId ():
MajorIdType (IsInteger),
MinorIdType (IsInteger)
{
    MajorId.Int = 0;
    MinorId.Int = 0;
};				       /* DlogTestId::DlogTestId() */

/*-------------------------------------------
		DlogTestId::DlogTestId()
  -------------------------------------------*/
DlogTestId::
DlogTestId (const DlogTestId & other):
MajorIdType (other.MajorIdType),
MinorIdType (other.MinorIdType)
{
    switch (MajorIdType) {
      case IsInteger:
	MajorId.Int = other.MajorId.Int;
	break;
      case IsString:
	MajorId.String = EV_DlogBase::dlog_strcpy (other.MajorId.String);
	break;
      default:			       /* HELP - should this be an error? */
	MajorId.Int = 0;
	break;
    };

    switch (MinorIdType) {
      case IsInteger:
	MinorId.Int = other.MinorId.Int;
	break;
      case IsString:
	MinorId.String = EV_DlogBase::dlog_strcpy (other.MinorId.String);
	break;
      default:			       /* HELP - should this be an error? */
	MinorId.Int = 0;
	break;
    };
};				       /* DlogTestId::DlogTestId() */

/*-------------------------------------------
		DlogTestId::DlogTestId()
  -------------------------------------------*/
DlogTestId::
DlogTestId (const ev_TestId & test_id):
MajorIdType (IdType (test_id.GetMajorIdType ())),
MinorIdType (IdType (test_id.GetMinorIdType ()))
{
    switch (MajorIdType) {
    case IsInteger:
	MajorId.Int = test_id.GetMajorIdInt ();
	break;
    case IsString:
	MajorId.String = EV_DlogBase::dlog_strcpy (test_id.GetMajorId ());
	break;
    default:			       /* HELP - should this be an error? */
	MajorId.Int = 0;
	break;
    };

    switch (MinorIdType) {
    case IsInteger:
	MinorId.Int = test_id.GetMinorIdInt ();
	break;
    case IsString:
	MinorId.String = EV_DlogBase::dlog_strcpy (test_id.GetMinorId ());
	break;
    default:			       /* HELP - should this be an error? */
	MinorId.Int = 0;
	break;
    };
};				       /* DlogTestId::DlogTestId() */

/*-------------------------------------------
		operator=()
  -------------------------------------------*/
const DlogTestId &
 DlogTestId::
 operator = (const DlogTestId & other) {
 	if (this==&other) return *this;
    // first delete any previously assigned strings
    if ((MajorIdType == IsString) && (MajorId.String != NULL))
        free(MajorId.String);
    if ((MinorIdType == IsString) && (MinorId.String != NULL))
        free(MinorId.String);

    MajorIdType = other.MajorIdType;
    MinorIdType = other.MinorIdType;
    switch (MajorIdType) {
    case IsInteger:
	MajorId.Int = other.MajorId.Int;
	break;
    case IsString:
	MajorId.String = EV_DlogBase::dlog_strcpy (other.MajorId.String);
	break;
    default:			       /* HELP - should this be an error? */
	MajorId.Int = 0;
	break;
    };
    switch (MinorIdType) {
    case IsInteger:
	MinorId.Int = other.MinorId.Int;
	break;
    case IsString:
	MinorId.String = EV_DlogBase::dlog_strcpy (other.MinorId.String);
	break;
    default:			       /* HELP - should this be an error? */
	MinorId.Int = 0;
	break;
    };
    return *this;
};				       /* DlogTestId::DlogTestId() */


/*-------------------------------------------
		operator=()
  -------------------------------------------*/
const DlogTestId &
 DlogTestId::
 operator = (const ev_TestId & test_id)
{
    // first delete any previously assigned strings
    if ((MajorIdType == IsString) && (MajorId.String != NULL))
        free(MajorId.String);
    if ((MinorIdType == IsString) && (MinorId.String != NULL))
        free(MinorId.String);

    MajorIdType = IdType (test_id.GetMajorIdType ());
    MinorIdType = IdType (test_id.GetMinorIdType ());
    switch (MajorIdType) {
    case IsInteger:
        MajorId.Int = test_id.GetMajorIdInt ();
        break;
    case IsString:
        MajorId.String = EV_DlogBase::dlog_strcpy (test_id.GetMajorId ());
        break;
    default:                           /* HELP - should this be an error? */
        MajorId.Int = 0;
        break;
    };

    switch (MinorIdType) {
    case IsInteger:
        MinorId.Int = test_id.GetMinorIdInt ();
        break;
    case IsString:
        MinorId.String = EV_DlogBase::dlog_strcpy (test_id.GetMinorId ());
        break;
    default:                           /* HELP - should this be an error? */
        MinorId.Int = 0;
        break;
    };
    return *this;
};				       /* DlogTestId::DlogTestId() */

/*-------------------------------------------
		DlogTestId::~DlogTestId()
  -------------------------------------------*/
DlogTestId::
~DlogTestId ()
{
    if ((MajorIdType == IsString) && (MajorId.String != NULL))
        free(MajorId.String);
    if ((MinorIdType == IsString) && (MinorId.String != NULL))
        free(MinorId.String);
};				       /* DlogTestId::~DlogTestId() */

/*-------------------------------------------
		GetTestIdInt()
  -------------------------------------------*/
// if force == TRUE, try to return an integer id even if the MajorID or
// MinorID is non-integer.
int DlogTestId::
GetTestIdInt (boolean force)
const
{
    int id = 0;
    if (force || ((MajorIdType == IsInteger) && (MinorIdType == IsInteger)))
        id = GetMajorIdInt() + GetMinorIdInt();
    return id;
};				       /* GetTestIdInt() */

/*-------------------------------------------
		GetMajorId()
  -------------------------------------------*/
const char *DlogTestId::
GetMajorId ()
const
{
    static char buffer[20];
    if (MajorIdType == IsString)
	return MajorId.String;
    else
	sprintf (buffer, "%d", MajorId.Int);
    return buffer;
};				       /* GetMajorId() */

/*-------------------------------------------
		GetMajorIdInt()
  -------------------------------------------*/
int DlogTestId::
GetMajorIdInt ()
const
{
    return (MajorIdType == IsInteger) ? MajorId.Int : 0;
};				       /* GetMajorIdInt() */

/*-------------------------------------------
		GetMinorId()
  -------------------------------------------*/
const char *DlogTestId::
GetMinorId ()
const
{
    static char buffer[20];
    if (MinorIdType == IsString)
	return MinorId.String;
    else
	sprintf (buffer, "%d", MinorId.Int);
    return buffer;
};				       /* GetMinorId() */

/*-------------------------------------------
		GetMinorIdInt()
  -------------------------------------------*/
int DlogTestId::
GetMinorIdInt ()
const
{
    return (MinorIdType == IsInteger) ? MinorId.Int : 0;
};


/*-------------------------------------------
		Name(IdType)
  -------------------------------------------*/
const char *DlogTestId::
Name (IdType type)
{
    switch (type) {
	case IsInteger:return "IsInteger";
    case IsString:
	return "IsString";
    default:
	return "Unknown";
    }				       /* switch type */
};				       /* Name(IdType) */

/*-------------------------------------------
		DebugDump()
  -------------------------------------------*/
static const char *
Indent (int indent)
{
    return BaseSharedObject::Indent (indent);
};

void
 DlogTestId::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sDebugDump of DlogTestId. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this);//32_to_64 porting
	fprintf (fout, "%sMajorIdType=%s\tMajorId=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (MajorIdType)), EV_NS(GetMajorId ()));
	fprintf (fout, "%sMinorIdType=%s\tMinorId=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (MinorIdType)), EV_NS(GetMinorId ()));
    fprintf (fout, "%sEnd of DebugDump of DlogTestId.\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */
