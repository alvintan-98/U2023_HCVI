/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: TS_Attr.cxx

        Created: Don Organ - February 22, 1992

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:
		
	This is a wrapper class for Tester Specific attributes.  It handles
	DNT_Attr (used for Fusion Vx250 and Fusion Vx500)


 ***************************************************************************/

#include <Vx6_Attr.hxx>

/***************************************************************************
			Specific Tester Definitions
 **************************************************************************/

#define EVA_ATTR1 Vx6_Attr
#define EVA_ATTR2 Vx6_Attr
#define EVA_ATTR3 Vx6_Attr
#define EVA_ATTR4 Vx6_Attr
#define EVA_ATTRNAME_1 "VX6"
#define EVA_ATTRNAME_2 "VX6"
#define EVA_ATTRNAME_3 "VX6"
#define EVA_ATTRNAME_4 "VX6"
#define EVA_MODENAME_1 "VX6 - Fusion";
#define EVA_MODENAME_2 "VX6 - Fusion";
#define EVA_MODENAME_3 "VX6 - Fusion";
#define EVA_MODENAME_4 "VX6 - Fusion";

/***************************************************************************
			ev_AttrDestination
 **************************************************************************/
const char *
ev_DestinationName (ev_AttrDestination dest)
{
    switch (dest) {
    case AttrFirst:
	return "AttrFirst";
    case AttrDataControl:
	return "DataControl";
    case AttrDR_Enable:
	return "DriveEnable";
    case AttrDR_Format:
	return "DriveFormat";
    case AttrDR_Timing:
	return "DriveTiming";
    case AttrDR_Control:
	return "DriveControl";
    case AttrCP_Enable:
	return "CompareEnable";
    case AttrCP_Format:
	return "CompareFormat";
    case AttrCP_Timing:
	return "CompareTiming";
    case AttrCP_Control:
	return "CompareControl";
    case AttrPeriod:
	return "Period";
    case AttrCalibration:
	return "Calibration";
    case AttrPseudo:
	return "Pseudo";
    case AttrLast:
	return "AttrLast";
    default:
	return "Illegal ev_AttrDestination";
    }				       /* switch */
};				       /* ev_DestinationName() */

/***************************************************************************
			TS_Attr
 **************************************************************************/
TS_Attr EV_TS_Attr_NULL;

/*-------------------------------------------
        TS_Attr::GetTypeName
  -------------------------------------------*/
const char *TS_Attr::
GetTypeName (ev_AttrType type)
{
    switch (type) {
    case AttrNorm:
	return EVA_MODENAME_1;
    case AttrX2:
	return EVA_MODENAME_2;
    case AttrMSD:
	return EVA_MODENAME_3;
    case AttrSpare4:
	return EVA_MODENAME_4;
   // Here and in all next appearances AttrNoType case is commented out because
   // ev_AttrType never reaches AttrNoType which is defined as AttrSpare4 + 1
   // and AttrSpare4 is the last value of enum (see /vobs/src/include/stage_dependencies.h)
   // This make GCC 4.3 and higher throw error message and fail compiling this file.
    //case AttrNoType:
    //break;
    };
    return "Unsupported attribute type";
}

/*-------------------------------------------
        TS_Attr::operator =
  -------------------------------------------*/
TS_Attr & TS_Attr::
operator = (const TS_Attr & other) {
    word[0] = other.word[0];
    word[1] = other.word[1];
    word[2] = other.word[2];
    word[3] = other.word[3];
    
    return *this;
};

/*-------------------------------------------
        TS_Attr::operator &=
  -------------------------------------------*/
TS_Attr & TS_Attr::
operator &= (const TS_Attr & other) {
    word[0] &= other.Word (0);
    word[1] &= other.Word (1);
    word[2] &= other.Word (2);
    word[3] &= other.Word (3);
    return *this;
};

/*-------------------------------------------
        TS_Attr::operator |=
  -------------------------------------------*/
TS_Attr & TS_Attr::
operator |= (const TS_Attr & other) {
    word[0] |= other.Word (0);
    word[1] |= other.Word (1);
    word[2] |= other.Word (2);
    word[3] |= other.Word (3);
    return *this;
};

/*-------------------------------------------
	TS_Attr::operator ==
  -------------------------------------------*/
boolean TS_Attr::
 operator == (const TS_Attr & other) const
{
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1) * this) == (EVA_ATTR1) other;
    case AttrX2:
	return ((EVA_ATTR2) * this) == (EVA_ATTR2) other;
    case AttrMSD:
	return ((EVA_ATTR3) * this) == (EVA_ATTR3) other;
    case AttrSpare4:
	return ((EVA_ATTR4) * this) == (EVA_ATTR4) other;
    //case AttrNoType:
	//break;
    };
    return FALSE;
}

/*-------------------------------------------
	TS_Attr::operator !=
  -------------------------------------------*/
boolean TS_Attr::
 operator != (const TS_Attr & other) const
{
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1) * this) != (EVA_ATTR1) other;
    case AttrX2:
	return ((EVA_ATTR2) * this) != (EVA_ATTR2) other;
    case AttrMSD:
	return ((EVA_ATTR3) * this) != (EVA_ATTR3) other;
    case AttrSpare4:
	return ((EVA_ATTR4) * this) != (EVA_ATTR4) other;
    //case AttrNoType:
	//break;
    };
    return FALSE;
}

/*-------------------------------------------
	TS_Attr::operator &
  -------------------------------------------*/
TS_Attr TS_Attr::
 operator & (const TS_Attr & other) {
    return TS_Attr (word[0] & other.Word (0), word[1] & other.Word (1), word[2] & other.Word (2), word[3] & other.Word (3));
}

/*-------------------------------------------
	TS_Attr::operator |
  -------------------------------------------*/
TS_Attr TS_Attr::
 operator | (const TS_Attr & other) {
    return TS_Attr (word[0] | other.Word (0), word[1] | other.Word (1),  word[2] | other.Word (2), word[3] | other.Word (3));
}

/*-------------------------------------------
	TS_Attr::id()
  -------------------------------------------*/
const char *TS_Attr::
id () const
{
    if (VAttrType () == FALSE)
	return "00000000:00000000:00000000:00000000";
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1 *) this) -> id ();
    case AttrX2:
	return ((EVA_ATTR2 *) this) -> id ();
    case AttrMSD:
	return ((EVA_ATTR3 *) this) -> id ();
    case AttrSpare4:
	return ((EVA_ATTR4 *) this) -> id ();
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return NULL;
};

/* ***************************************************************************** */
/* Interface methods to Attribute tables */

void TS_Attr::
Substitute (AttrFieldIndex field_index, AttrValueIndex value_index)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	((EVA_ATTR1 *) this) -> Substitute (field_index, value_index);
	return;
    case AttrX2:
	((EVA_ATTR2 *) this) -> Substitute (field_index, value_index);
	return;
    case AttrMSD:
	((EVA_ATTR3 *) this) -> Substitute (field_index, value_index);
	return;
    case AttrSpare4:
	((EVA_ATTR4 *) this) -> Substitute (field_index, value_index);
	return;
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
}

/* ***************************************************************************** */

AttrValueIndex TS_Attr::
GetValue (AttrFieldIndex field_index)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1 *) this) -> GetValue (field_index);
    case AttrX2:
	return ((EVA_ATTR2 *) this) -> GetValue (field_index);
    case AttrMSD:
	return ((EVA_ATTR3 *) this) -> GetValue (field_index);
    case AttrSpare4:
	return ((EVA_ATTR4 *) this) -> GetValue (field_index);
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return EVA_VALUE_NOT_VALID;
}

/* ***************************************************************************** */

AttrFieldIndex TS_Attr::
MaxFieldIndex ()
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return EVA_ATTR1::MaxFieldIndex ();
    case AttrX2:
	return EVA_ATTR2::MaxFieldIndex ();
    case AttrMSD:
	return EVA_ATTR3::MaxFieldIndex ();
    case AttrSpare4:
	return EVA_ATTR4::MaxFieldIndex ();
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return EVA_FIELD_NOT_VALID;
}

/* ***************************************************************************** */

const char *TS_Attr::
FieldName (AttrFieldIndex field_index)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return EVA_ATTR1::FieldName (field_index);
    case AttrX2:
	return EVA_ATTR2::FieldName (field_index);
    case AttrMSD:
	return EVA_ATTR3::FieldName (field_index);
    case AttrSpare4:
	return EVA_ATTR4::FieldName (field_index);
    //case AttrNoType:
	//break;
    };
    field_index = field_index;
    tr_assert (0);
    return NULL;
}

/* ***************************************************************************** */

/* ***************************************************************************** */

const char *TS_Attr::
ValueName (AttrFieldIndex field_index, AttrValueIndex value_index)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return EVA_ATTR1::ValueName (field_index, value_index);
    case AttrX2:
	return EVA_ATTR2::ValueName (field_index, value_index);
    case AttrMSD:
	return EVA_ATTR3::ValueName (field_index, value_index);
    case AttrSpare4:
	return EVA_ATTR4::ValueName (field_index, value_index);
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return NULL;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

TransMajorId TS_Attr::
DriveMajor () const
{
    if (VAttrType () == FALSE)
	return EVT_NullMajor;
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1 *) this) -> DriveMajor ();
    case AttrX2:
	return ((EVA_ATTR2 *) this) -> DriveMajor ();
    case AttrMSD:
	return ((EVA_ATTR3 *) this) -> DriveMajor ();
    case AttrSpare4:
	return ((EVA_ATTR4 *) this) -> DriveMajor ();
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return EVT_NullMajor;
};

/* ***************************************************************************** */

TransMajorId TS_Attr::
CompareMajor () const
{
    if (VAttrType () == FALSE)
	return EVT_NullMajor;
    switch (AttrType ()) {
    case AttrNorm:
	return ((EVA_ATTR1 *) this) -> CompareMajor ();
    case AttrX2:
	return ((EVA_ATTR2 *) this) -> CompareMajor ();
    case AttrMSD:
	return ((EVA_ATTR3 *) this) -> CompareMajor ();
    case AttrSpare4:
	return ((EVA_ATTR4 *) this) -> CompareMajor ();
    //case AttrNoType:
	//break;
    };
    tr_assert (0);
    return EVT_NullMajor;
};

/* ***************************************************************************** */

AttrValueIndex TS_Attr::
FindValueName (AttrFieldIndex field_index, const char *value_name)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return EVA_ATTR1::FindValueName (field_index, value_name);
    case AttrX2:
	return EVA_ATTR2::FindValueName (field_index, value_name);
    case AttrMSD:
	return EVA_ATTR3::FindValueName (field_index, value_name);
    case AttrSpare4:
	return EVA_ATTR4::FindValueName (field_index, value_name);
    //case AttrNoType:
	//break;
    };
    field_index = field_index;
    value_name = value_name;
    tr_assert (0);
    return EVA_VALUE_NOT_VALID;
}

/* ***************************************************************************** */

ev_AttrDestination TS_Attr::
AttrDestination (AttrFieldIndex field_index)
{
    tr_assert (VAttrType ());
    switch (AttrType ()) {
    case AttrNorm:
	return EVA_ATTR1::AttrDestination (field_index);
    case AttrX2:
	return EVA_ATTR2::AttrDestination (field_index);
    case AttrMSD:
	return EVA_ATTR3::AttrDestination (field_index);
    case AttrSpare4:
	return EVA_ATTR4::AttrDestination (field_index);
    //case AttrNoType:
	//break;
    };
    field_index = field_index;
    tr_assert (0);
    return AttrFirst;
}

/* ***************************************************************************** */

/* ***************************************************************************** */

void TS_Attr::
DebugDump (FILE * fout, int indent)
{
    if (VAttrType () == FALSE) {
	return;
    }
    fprintf (fout, "%s Attribute type : %s\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(GetTypeName (AttrType ())));
    int MaxField = MaxFieldIndex ();
    for (AttrFieldIndex ii = 0; ii <= MaxField; ii++) {
	AttrValueIndex value_index = GetValue (ii);
	if (value_index != EVA_VALUE_NOT_VALID) {
    	    fprintf (fout, "%s%20s : %s\n", EV_NS(BaseSharedObject::Indent (indent + 2)),
		     EV_NS(FieldName (ii)), EV_NS(ValueName (ii, value_index)));
	}
    }
}

/* ***************************************************************************** */
