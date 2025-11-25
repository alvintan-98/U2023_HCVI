/***************************************************************************
	Copyright (C) LTX Corporation 2000. All rights reserved.

	Module: Vx6_AttrTable.cxx

	Created: Ravi Kant

	Date: 12/8/2003

	Purpose: Contains all the information regarding attributes
		 (from patterns) that are necessary at run-time.

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <Vx6_Attr.hxx>
#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

static const char *EVA_NON_VALID_STR = "Undefined"; 

/****************************************************************************************
				Vx6_AttrTable
 ****************************************************************************************/

/*-------------------------------------------
	TableName()
  -------------------------------------------*/
const char *Vx6_AttrTable::
TableName (void)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  return "Fusion (Vx6) Attribute Table";
};

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void Vx6_AttrTable::
DebugDump (FILE * fout, int indent)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  unsigned32 or_words[4];	       /* Or of all the bits used by all of the attribute fields
				          (collect the bits as we walk through the table) */
  unsigned32 and_words[4];	       /* A collection of bits that are used more than once (may
				          mean an error!). Collect the bits as we walk through the
				          table. */
  or_words[0] = or_words[1] = or_words[2] = or_words[3] = 0;
  and_words[0] = and_words[1] = and_words[2] = and_words[3] = 0;

  fprintf (fout, "%sDebugDump of %s: Has %d fields\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(TableName()), MaxFieldIndex());
  for (AttrFieldIndex field_index = 0; field_index <= MaxFieldIndex(); field_index++)
    {
    fprintf (fout, "%sField %d: %10s\t%d bit%c Destination=%s\n", 
    EV_NS(BaseSharedObject::Indent (indent)), field_index, EV_NS(FieldName (field_index)),
		 TableData[field_index].NumBits, TableData[field_index].NumBits == 1 ? ' ' : 's',
		 EV_NS(ev_DestinationName (TableData[field_index].Destination)));
    fprintf (fout, "%sValue Mask=%08x %08x %08x %08x (word=%d, shift=%d)\n", 
    EV_NS(BaseSharedObject::Indent (indent + 2)),
		 TableData[field_index].Mask[0], TableData[field_index].Mask[1],
  	         TableData[field_index].Mask[2], TableData[field_index].Mask[3],
		 TableData[field_index].ValueWord, TableData[field_index].ValueShift);
    fprintf (fout, "%sFlag  Mask=%08x %08x %08x %08x (word=%d, shift=%d)\n", 
    EV_NS(BaseSharedObject::Indent (indent + 2)),
		 TableData[field_index].Flag[0], TableData[field_index].Flag[1],
		 TableData[field_index].Flag[2], TableData[field_index].Flag[3],
		 TableData[field_index].FlagWord, TableData[field_index].FlagShift);
    fprintf (fout, "%sThis field has %d values:\n", 
    EV_NS(BaseSharedObject::Indent (indent + 2)), MaxFieldValueIndex (field_index) + 1);
    for (int ii = 0; ii < 4; ii++) 	/* Do the bit collections */
      {
      unsigned32 word;
      word = TableData[field_index].Mask[ii] | TableData[field_index].Flag[ii];
      and_words[ii] |= or_words[ii] & word;	/* Looking for bits that are already set,
							   and also set in this word */
      or_words[ii] |= word;
      }			       /* for ii */
    for (AttrValueIndex value_index = 0; value_index <= MaxFieldValueIndex (field_index); value_index++)
      {
      fprintf (fout, "%s Value %d: %4d\t%s\n", 
      EV_NS(BaseSharedObject::Indent (indent + 4)), value_index,
		     GetValue (field_index, value_index), EV_NS(ValueName (field_index, value_index)));
      }			       /* for value_index */
    }				       /* for field_index */
  fprintf (fout, "%sOr of all fields=%08x %08x %08x %08x\n", EV_NS(BaseSharedObject::Indent (indent)), or_words[0], or_words[1], or_words[2], or_words[3]);
  fprintf (fout, "%sBits defined in more than one field=%08x %08x %08x %08x\n", EV_NS(BaseSharedObject::Indent (indent)), and_words[0], and_words[1], and_words[2], and_words[3]);
  fprintf (fout, "%sEnd of DebugDump of %s: Has %d fields\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(TableName()), MaxFieldIndex());
};


/*-------------------------------------------
	MaxFieldIndex()
  -------------------------------------------*/
AttrFieldIndex Vx6_AttrTable::
MaxFieldIndex (void)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  return LastFieldIndex;
};

/*-------------------------------------------
	FieldName()
  -------------------------------------------*/
const char *Vx6_AttrTable::
FieldName (AttrFieldIndex field_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return TableData[field_index].Name;
};

/*-------------------------------------------
	MaxFieldValueIndex()
  -------------------------------------------*/
AttrValueIndex Vx6_AttrTable::
MaxFieldValueIndex (AttrFieldIndex field_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return TableData[field_index].MaxValueIndex;
};

/*-------------------------------------------
	ValueName()
  -------------------------------------------*/
const char *Vx6_AttrTable::
ValueName (AttrFieldIndex field_index, AttrValueIndex value_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  if (value_index == EVA_VALUE_NOT_VALID)	/* used to identify fields without valid setting */
    return EVA_NON_VALID_STR;

  EV_ASSERT2 ((value_index >= 0) && (value_index <= TableData[field_index].MaxValueIndex), "Illegal AttrValueIndex for field %d (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return TableData[field_index].Value[value_index].Name;
};


/*-------------------------------------------
	GetValue()
  -------------------------------------------*/
unsigned Vx6_AttrTable::
GetValue (AttrFieldIndex field_index, AttrValueIndex value_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  EV_ASSERT2 ((value_index >= 0) && (value_index <= TableData[field_index].MaxValueIndex), "Illegal AttrValueIndex for field %d (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return TableData[field_index].Value[value_index].Data;
};				       /* GetValue() */


/*-------------------------------------------
	MaxUnaryIndex()
  -------------------------------------------*/
AttrUnaryIndex Vx6_AttrTable::
MaxUnaryIndex (AttrFieldIndex FOR_ASSERT( field_index ) )
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return 0;			       /* HELP - not yet implemented */
};


/*-------------------------------------------
	UnaryOperatorName()
  -------------------------------------------*/
const char *Vx6_AttrTable::
UnaryOperatorName (AttrFieldIndex FOR_ASSERT( field_index ), AttrUnaryIndex)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return "UnaryOperatorName() is not yet implemented";
};

/*-------------------------------------------
	MaxBinaryIndex()
  -------------------------------------------*/
AttrBinaryIndex Vx6_AttrTable::
MaxBinaryIndex (AttrFieldIndex FOR_ASSERT( field_index ) )
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return 0;			       /* HELP - not yet implemented */
};

/*-------------------------------------------
	BinaryOperatorName()
  -------------------------------------------*/
const char *Vx6_AttrTable::
BinaryOperatorName (AttrFieldIndex FOR_ASSERT( field_index ), AttrBinaryIndex)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return "BinaryOperatorName() is not yet implemented";
};

/*-------------------------------------------
	FindFieldName()
  -------------------------------------------*/
AttrFieldIndex Vx6_AttrTable::
FindFieldName (const char *name_to_find, int start)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  if (name_to_find == NULL)
    return EVA_FIELD_NOT_VALID;
  for (AttrFieldIndex field_index = start; field_index <= MaxFieldIndex(); field_index++)
    if (strcmp (name_to_find, TableData[field_index].Name) == 0)
      return field_index;
  return EVA_FIELD_NOT_VALID;
};

/*-------------------------------------------
	FindValueName()
  -------------------------------------------*/
AttrValueIndex Vx6_AttrTable::
FindValueName (AttrFieldIndex field_index, const char *name_to_find)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex), "Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  if (name_to_find == NULL)
    return EVA_VALUE_NOT_VALID;
  for (AttrValueIndex value_index = 0; value_index <= MaxFieldValueIndex (field_index); value_index++)
    if (strcmp (name_to_find, TableData[field_index].Value[value_index].Name) == 0)
      return value_index;
  return EVA_VALUE_NOT_VALID;
};

/*-------------------------------------------
	Substitute()
  -------------------------------------------*/
void Vx6_AttrTable::
Substitute(Vx6_Attr &attr, AttrFieldIndex field_index, AttrValueIndex value_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex),
	"Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  EV_ASSERT3 ((value_index >= EVA_VALUE_NOT_VALID) && (value_index <= TableData[field_index].MaxValueIndex),
	"Illegal AttrValueIndex for field %d (value of %d, should be between 0 and %d inclusive)",
	field_index, value_index, TableData[field_index].MaxValueIndex);
    
  unsigned32 data[4];
  data[0] = ~TableData[field_index].Mask[0];
  data[1] = ~TableData[field_index].Mask[1];
  data[2] = ~TableData[field_index].Mask[2];
  data[3] = ~TableData[field_index].Mask[3];
  Vx6_Attr mask(data);

  if (value_index == EVA_VALUE_NOT_VALID) 		/* represents Non-valid state */
    {
    data[0] = ~TableData[field_index].Flag[0];
    data[1] = ~TableData[field_index].Flag[1];
    data[2] = ~TableData[field_index].Flag[2];
    data[3] = ~TableData[field_index].Flag[3];
    Vx6_Attr flag(data);
    attr &= flag;
    attr &= mask;					/* clear old bits out */
    } 
  else 				/* apply valid value */
    {
    data[0] = data[1] = data[2] = data[3] = 0;
    data[TableData[field_index].ValueWord] |= TableData[field_index].Value[value_index].Data << TableData[field_index].ValueShift;
    Vx6_Attr new_val(data);
    Vx6_Attr flag(TableData[field_index].Flag);
    attr &= mask;			/* zero value field */
    attr |= new_val;		        /* add in new data */
    attr |= flag;			/* set defined flag */
    }
}

/*-------------------------------------------
	GetValue()
  -------------------------------------------*/
AttrValueIndex Vx6_AttrTable::
GetValue(const Vx6_Attr &attr, AttrFieldIndex field_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex),
	"Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);

  int flag_word = TableData[field_index].FlagWord;
  unsigned32 flag = attr.Word(flag_word);
  if (flag & TableData[field_index].Flag[flag_word]) 	/* valid flag is on */
    {
    int val_word = TableData[field_index].ValueWord;
    unsigned value = (attr.Word(val_word) & TableData[field_index].Mask[val_word]) >> TableData[field_index].ValueShift;
    for (AttrValueIndex value_index = 0; value_index <= TableData[field_index].MaxValueIndex; value_index++)
      if (TableData[field_index].Value[value_index].Data == value)
	return value_index;
    }
  return EVA_VALUE_NOT_VALID;
}
static char EVa_RETURN_BUFF[256];
/*-------------------------------------------
	AttrDestination()
  -------------------------------------------*/
ev_AttrDestination Vx6_AttrTable::
AttrDestination(AttrFieldIndex field_index)
{
  EV_ASSERT0(TableData != NULL, "Vx6_Attr.AttributeTable did not get constructed");
  EV_ASSERT2 ((field_index >= 0) && (field_index <= LastFieldIndex),
	"Illegal AttrFieldIndex (value of %d, should be between 0 and %d inclusive)", field_index, LastFieldIndex);
  return TableData[field_index].Destination;
}

/* ***************************************************************************** */


static int
GetWord (const Vx6_Attr & attribute)
{
    if ((attribute.Word (0) != 0) && (attribute.Word (1) == 0) && (attribute.Word (2) == 0) && (attribute.Word (3) == 0))
	return 0;
    if ((attribute.Word (0) == 0) && (attribute.Word (1) != 0) && (attribute.Word (2) == 0) && (attribute.Word (3) == 0))
	return 1;
    if ((attribute.Word (0) == 0) && (attribute.Word (1) == 0) && (attribute.Word (2) != 0) && (attribute.Word (3) == 0))
	return 2;
    if ((attribute.Word (0) == 0) && (attribute.Word (1) == 0) && (attribute.Word (2) == 0) && (attribute.Word (3) != 0))
	return 3;
    return -1;			       /* either neither, or both are set */
};

static int
GetShift (const Vx6_Attr & attribute)
{
  int which_word = GetWord (attribute);
  if (which_word == -1)
    return -1;
  unsigned32 data = attribute.Word (which_word);
  unsigned mask = 1;
  for (int shift = 0; shift <= 31 /* bits per word */ ; shift++)
    {
    if (mask & data)
      return shift;
    mask *= 2;
    }
  return -1;
};

/*-------------------------------------------
	TableInitialize()
  -------------------------------------------*/
void Vx6_AttrTable::
TableInitialize (void)
{
  const int elements_to_allocate = 27 + 1;
  EV_ASSERT1 (TableData == NULL, "TableData already initalized (%08x) in Vx6_AttrTable::TableInitialize()", TableData);
  TableData = (Vx6_Attr_Data *) malloc (elements_to_allocate * sizeof (*TableData));
  EV_ASSERT2 (TableData != NULL, "Could not malloc(%d * %d)", elements_to_allocate, sizeof (TableData));
  Vx6_Attr temp;
  LastFieldIndex = 0;
  int num_fields;
  int value_index;
/*                       */
/*  AttrType             */
/*                       */
  TableData[LastFieldIndex].Name = "AttrType";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.AttrType (ev_AttrType (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VAttrType (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 3;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = (PatternLV::GetTesterTypeBuild () == EVP_FX1) ? "FX1" : "Vx6";
  TableData[LastFieldIndex].Value[value_index].Data = AttrNorm;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = (PatternLV::GetTesterTypeBuild () == EVP_FX1) ? "FX1-X2" : "Vx6-X2";
  TableData[LastFieldIndex].Value[value_index].Data = AttrX2;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = (PatternLV::GetTesterTypeBuild () == EVP_FX1) ? "FX1-MSD" : "Vx6-MSD";
  TableData[LastFieldIndex].Value[value_index].Data = AttrMSD;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGD1Events DRIVE      */
/*                       */
  TableData[LastFieldIndex].Name = "TGD1Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrDR_Format;
  temp.Zap();
  temp.TGD1Events (Vx6_Attr::DrvEvents(0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGD1Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 13;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::NoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Low";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Low;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "High";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::High;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Off";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Off;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "On";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::On;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Data";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Data;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "HighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::HighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGD2Events DRIVE      */
/*                       */
  TableData[LastFieldIndex].Name = "TGD2Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrDR_Format;
  temp.Zap();
  temp.TGD2Events (Vx6_Attr::DrvEvents (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGD2Events (TRUE);				/* Mask and format share a valid bit */
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 13;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::NoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Low";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Low;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "High";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::High;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Off";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Off;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "On";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::On;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Data";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Data;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "HighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::HighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGD3Events DRIVE      */
/*                       */
  TableData[LastFieldIndex].Name = "TGD3Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrDR_Format;
  temp.Zap();
  temp.TGD3Events(0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGD3Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 13;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::NoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Low";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Low;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "High";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::High;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Off";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Off;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "On";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::On;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Data";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Data;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "HighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::HighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGD4Events DRIVE      */
/*                       */
  TableData[LastFieldIndex].Name = "TGD4Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrDR_Format;
  temp.Zap();
  temp.TGD4Events (0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGD4Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 13;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::NoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Low";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Low;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "High";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::High;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Off";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Off;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "On";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::On;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Data";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Data;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "OnDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::OnDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "HighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::HighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;

/*                       */
/*  TGR1Events COPMARE    */
/*                       */
  //Note: TG1/3 can have window open event, but not close, which is on TG2/4. Ravi - Verify if this is TRUE for VX6
  TableData[LastFieldIndex].Name = "TGR1Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrCP_Format;
  temp.Zap();
  temp.TGR1Events(0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGR1Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  //the number of compare event depends on Vx6_Attr class
  num_fields = Vx6_Attr::LastCompareEvent - Vx6_Attr::FirstCompareEvent + 1;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CmpNoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CwValid";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwValid;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CwFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CwLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CwHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpValid";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeValid;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CwData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::De;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dw;
  value_index++;
  /*TableData[LastFieldIndex].Value[value_index].Name = "CapIData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DeNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DwNot;
  value_index++; */
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGR2Events COMPARE    */
/*                       */
  TableData[LastFieldIndex].Name = "TGR2Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrCP_Format;
  temp.Zap();
  temp.TGR2Events(0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGR2Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = Vx6_Attr::LastCompareEvent - Vx6_Attr::FirstCompareEvent + 1;;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CmpNoAction;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "WinClose";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Win;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpValid";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeValid;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::De;
  value_index++;
  /*TableData[LastFieldIndex].Value[value_index].Name = "CapWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dw;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DeNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DwNot;
  value_index++; */
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;

/*                       */
/*  TGR3Events COMPARE    */
/*                       */
  TableData[LastFieldIndex].Name = "TGR3Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrCP_Format;
  temp.Zap();
  temp.TGR3Events(0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGR3Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = Vx6_Attr::LastCompareEvent - Vx6_Attr::FirstCompareEvent + 1;;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CmpNoAction;
  value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CwValid";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwValid;
//FX1_SPEC    value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CwFloat";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwFloat;
//FX1_SPEC    value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CwLow";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwLow;
//FX1_SPEC    value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CwHigh";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwHigh;
//FX1_SPEC    value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpValid";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeValid;
  value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CwData";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CwData;
//FX1_SPEC    value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::De;
  value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "CapWin";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dw;
//FX1_SPEC    value_index++;
  /*TableData[LastFieldIndex].Value[value_index].Name = "CapIData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DeNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DwNot;
  value_index++; */
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  TGR4Events COMPARE    */
/*                       */
  TableData[LastFieldIndex].Name = "TGR4Event";
  TableData[LastFieldIndex].NumBits = 5;
  TableData[LastFieldIndex].Destination = AttrCP_Format;
  temp.Zap();
  temp.TGR4Events(0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTGR4Events (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = Vx6_Attr::LastCompareEvent - Vx6_Attr::FirstCompareEvent + 1;;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "NoAction";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CmpNoAction;
  value_index++;
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Name = "WinClose";
//FX1_SPEC    TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Win;
//FX1_SPEC    value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpValid";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeValid;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeData;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataNot";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighIfOne";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighIfOne;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowIfZero";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowIfZero;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpDataHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeDataHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpLowHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeLowHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CmpHighHold";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::CeHighHold;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::De;
  value_index++;
  /*TableData[LastFieldIndex].Value[value_index].Name = "CapWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dw;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIData";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DeNot;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CapIWin";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DwNot;
  value_index++; */
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  ExecMode             */
/*                       */
  TableData[LastFieldIndex].Name = "ExecMode";
  TableData[LastFieldIndex].NumBits = 1;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.ExecMode ((Vx6_Attr::Execution_mode) 0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VExecMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 2;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "SVM";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::SVM;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DVM";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DVM;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  HighFreqMode         */
/*                       */
  TableData[LastFieldIndex].Name = "HighFreqMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.HFMode ((Vx6_Attr::HighFreq_mode) 0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VHFMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "HFMNorm";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::HFMNorm;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DMM";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DMM;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "TMM";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::TMM;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "QMM";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::QMM;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  SyncMode             */
/*                       */
  TableData[LastFieldIndex].Name = "SyncMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap();
  temp.SetSyncMode((ev_AttrSyncMode)0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VSyncMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 3;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "SyncGated";
  TableData[LastFieldIndex].Value[value_index].Data = AttrSyncGated;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SyncFreeRun";
  TableData[LastFieldIndex].Value[value_index].Data = AttrSyncFreeRun;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SyncContinuous";
  TableData[LastFieldIndex].Value[value_index].Data = AttrSyncContinuous;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  SyncType             */
/*                       */
  TableData[LastFieldIndex].Name = "SyncType";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap ();
  temp.SetSyncType(ev_AttrSyncType(0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap ();
  temp.VSyncClock (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Nonsync";
  TableData[LastFieldIndex].Value[value_index].Data = AttrNonSync;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Sync";
  TableData[LastFieldIndex].Value[value_index].Data = AttrSingleSync;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DualSync";
  TableData[LastFieldIndex].Value[value_index].Data = AttrDualSync;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DualClock";
  TableData[LastFieldIndex].Value[value_index].Data = AttrAlternateSync;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  MuxMode              */
/*                       */
  TableData[LastFieldIndex].Name = "MuxMode";
  TableData[LastFieldIndex].NumBits = 1;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap();
  temp.MuxMode (Vx6_Attr::Mux_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VMuxMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 3;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Nonmuxed";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Nonmuxed;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Muxed";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Muxed;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "QuadMuxed";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::QuadMuxed;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  DrvEnable            */
/*                       */
  TableData[LastFieldIndex].Name = "DrvEnable";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap();
  temp.DrvEnable((Vx6_Attr::Drv_enable)0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VDrvEnable (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 3;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Doff";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Doff;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Don";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Don;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Aclock";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Aclock;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  DataEnable            */
/*                       */
  TableData[LastFieldIndex].Name = "DataEnable";
  TableData[LastFieldIndex].NumBits = 1;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap();
  temp.DataEnable((Vx6_Attr::Data_enable)0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VDataEnable (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 2;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Drlow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Drlow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Drhigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Drhigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  CmpEnable            */
/*                       */
  TableData[LastFieldIndex].Name = "CmpEnable";
  TableData[LastFieldIndex].NumBits = 4;
  TableData[LastFieldIndex].Destination = AttrCP_Control;
  temp.Zap();
  temp.CmpEnable((Vx6_Attr::Cmp_enable)0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VCmpEnable (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 10;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Con";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Con;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "MaskActive";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::MaskActive;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "MaskFloat";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::MaskFloat;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SS_Clk";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::SS_Clk;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DDSS_Clk";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DDSS_Clk;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SS_DDR";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::SS_DDR;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DDSS_DDR";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DDSS_DDR;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SS_SDR_Rise";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::SS_SDR_Rise;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "SS_SDR_Fall";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::SS_SDR_Fall;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Coff";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Coff;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  RespState            */
/*                       */
  TableData[LastFieldIndex].Name = "RespState";
  TableData[LastFieldIndex].NumBits = 1;
  TableData[LastFieldIndex].Destination = AttrCP_Control;
  temp.Zap ();
  temp.RespState ((boolean)0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap ();
  temp.VRespState (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 2;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "RStateOff";
  TableData[LastFieldIndex].Value[value_index].Data = 0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "RStateToHiLo";
  TableData[LastFieldIndex].Value[value_index].Data = 1;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  CmpDiff_mode         */
/*                       */
  TableData[LastFieldIndex].Name = "CmpDiffMode";
  TableData[LastFieldIndex].NumBits = 1;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.CmpDiffMode (Vx6_Attr::CmpDiff_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VCmpDiffMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 2;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "CNoDiff";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CDiff";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  Hiper_mode           */
/*                       */
  TableData[LastFieldIndex].Name = "HiperMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrDR_Control;
  temp.Zap();
  temp.HiperMode (Vx6_Attr::Hiper_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VHiperMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "HNorm";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DDiff";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DLoVolt";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "DLVDiff";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  Driver_mode          */
/*                       */
  TableData[LastFieldIndex].Name = "DriverMode";
  TableData[LastFieldIndex].NumBits = 3;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.DriverMode (Vx6_Attr::Driver_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VDriverMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 5;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "HVMode";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LVMode";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LVHighSpeed";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "ReLatch_Clk";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "ReLatch_DDR";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  WaveformDirection    */
/*                       */
  TableData[LastFieldIndex].Name = "WaveformDirection";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrDataControl;
  temp.Zap();
  temp.WaveformDirection (Vx6_Attr::Direction (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VWaveformDirection (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "DontCare";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::DontCare;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "In";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::In;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Out";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Out;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "InOut";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::InOut;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  LoadMode             */
/*                       */
  TableData[LastFieldIndex].Name = "LoadMode";
  TableData[LastFieldIndex].NumBits = 4;
  TableData[LastFieldIndex].Destination = AttrCP_Control;
  temp.Zap();
  temp.LoadMode (Vx6_Attr::Load_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VLoadMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 13;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Lnorm";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Lnorm;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Loff";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Loff;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Lon";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Lon;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Dlow";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dlow;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Pull_up";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Pull_up;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Pull_down";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Pull_down;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Dhigh";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Dhigh;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "ZRTD_Pull_down";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::ZRTD_Pull_down;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "ZRTD_Pull_up";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::ZRTD_Pull_up;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "PDownNoLoad";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::PDownNoLoad;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "PUpNoLoad";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::PUpNoLoad;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LVtt";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LVtt;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "LHVtt";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::LHVtt;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  DnRn_mode            */
/*                       */
  TableData[LastFieldIndex].Name = "DnRnMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.DnRnMode (Vx6_Attr::DnRn_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VDnRnMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "D4R0";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::D4R0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "D3R1";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::D3R1;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "D2R2";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::D2R2;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "D3R1b";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::D3R1b;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  Timing_mode          */
/*                       */
  TableData[LastFieldIndex].Name = "TimingMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  temp.TimingMode (Vx6_Attr::Timing_mode (0xffffffff));
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap();
  temp.VTimingMode (TRUE);
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 3;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "Norm";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Norm;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Ignore";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Ignore;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Emr";
  TableData[LastFieldIndex].Value[value_index].Data = Vx6_Attr::Emr;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  CalMode              */
/*                       */
  TableData[LastFieldIndex].Name = "CalMode";
  TableData[LastFieldIndex].NumBits = 2;
  TableData[LastFieldIndex].Destination = AttrCalibration;
  temp.Zap ();
  temp.CalMode (0xffffffff);
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = GetWord (temp);
  TableData[LastFieldIndex].ValueShift = GetShift (temp);
  temp.Zap ();
  temp.VCalMode (TRUE);				/* Cal in and Cal out share Valid flag */
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = GetWord (temp);
  TableData[LastFieldIndex].FlagShift = GetShift (temp);
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "CalMode1";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CalMode2";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CalMode3";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "CalMode4";
  TableData[LastFieldIndex].Value[value_index].Data = value_index;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;
/*                       */
/*  CompatibleTesters    */
/*                       */
  TableData[LastFieldIndex].Name = "CompatibleTesters";
  TableData[LastFieldIndex].NumBits = 0;
  TableData[LastFieldIndex].Destination = AttrPseudo;
  temp.Zap();
  TableData[LastFieldIndex].Mask[0] = temp.Word (0);
  TableData[LastFieldIndex].Mask[1] = temp.Word (1);
  TableData[LastFieldIndex].Mask[2] = temp.Word (2);
  TableData[LastFieldIndex].Mask[3] = temp.Word (3);
  TableData[LastFieldIndex].ValueWord = 0;
  TableData[LastFieldIndex].ValueShift = 0;
  TableData[LastFieldIndex].Flag[0] = temp.Word (0);
  TableData[LastFieldIndex].Flag[1] = temp.Word (1);
  TableData[LastFieldIndex].Flag[2] = temp.Word (2);
  TableData[LastFieldIndex].Flag[3] = temp.Word (3);
  TableData[LastFieldIndex].FlagWord = 0;
  TableData[LastFieldIndex].FlagShift = 0;
  num_fields = 4;
  value_index = 0;
  TableData[LastFieldIndex].Value = (evz_AttrField *) malloc ((num_fields + 1) * sizeof (evz_AttrField));
  EV_ASSERT2 (TableData[LastFieldIndex].Value != NULL, "Could not malloc(%d * %d)", (num_fields + 1), sizeof (evz_AttrField));
  TableData[LastFieldIndex].Value[value_index].Name = "VX250";
  TableData[LastFieldIndex].Value[value_index].Data = 0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "VX500";
  TableData[LastFieldIndex].Value[value_index].Data = 0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = "Vx4";
  TableData[LastFieldIndex].Value[value_index].Data = 0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = (PatternLV::GetTesterTypeBuild () == EVP_FX1) ? "Vx6" : "FX1";
  TableData[LastFieldIndex].Value[value_index].Data = 0;
  value_index++;
  TableData[LastFieldIndex].Value[value_index].Name = NULL;
  TableData[LastFieldIndex].MaxValueIndex = value_index - 1;
  EV_ASSERT3 (value_index <= num_fields, "Vx6_AttrTable::TableInitialize(): Need %d values, but allocated only %d (in field %d)", LastFieldIndex, num_fields, LastFieldIndex);
  LastFieldIndex++;

  TableData[LastFieldIndex].Name = NULL;
  EV_ASSERT2 (LastFieldIndex < elements_to_allocate, "Need to allocate more in Vx6_AttrTableTableInitialize()! Allocated %d, need %d", elements_to_allocate, LastFieldIndex + 1);
  LastFieldIndex--;

  memset ((char *)DestinationNumFields, char (0), sizeof (DestinationNumFields));
  memset ((char *)DestinationFields, char (NULL), sizeof (DestinationNumFields));
  AttrFieldIndex field = 0;
  for ( field = 0; field <= LastFieldIndex; field++) {
      ev_AttrDestination dest = TableData[field].Destination;
      if ((dest >= 0) && (dest < AttrLast))
	  DestinationNumFields[dest]++;
  }
  for (int dest = ev_AttrDestination (0); dest < AttrLast; dest++) {
      if (DestinationNumFields[(ev_AttrDestination)dest] > 0)
	  DestinationFields[(ev_AttrDestination)dest] = new AttrFieldIndex[DestinationNumFields[(ev_AttrDestination)dest]];
  }
  memset ((char *)DestinationNumFields, char (0), sizeof (DestinationNumFields));
  for (field = 0; field <= LastFieldIndex; field++) {
      ev_AttrDestination dest_inner = TableData[field].Destination;
      if ((dest_inner >= 0) && (dest_inner < AttrLast))
	  DestinationFields[dest_inner][DestinationNumFields[dest_inner]++] = field;
  }
}

/* ***************************************************************************** */

int Vx6_AttrTable::
NumDestinationFields (ev_AttrDestination dest)
{
    if ((dest >= 0) && (dest < AttrLast))
	return DestinationNumFields[dest];
    return 0;
}

/* ***************************************************************************** */

AttrFieldIndex Vx6_AttrTable::
GetDestinationField (ev_AttrDestination dest, int index)
{
    if ((dest >= 0) && (dest < AttrLast))
	if ((index >= 0) && (index < DestinationNumFields[dest]))
	    return DestinationFields[dest][index];
    return EVA_FIELD_NOT_VALID;
}

/* ***************************************************************************** */
