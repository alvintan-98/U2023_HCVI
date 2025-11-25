//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: DataHolder.cxx
// Created: Sep 06, 1993
// Description:
//
#include <limits.h>
#include <DataHolder.hxx>
#include <symtab.hxx>
#include <EVO_Region.hxx>

inline double MinValue(double val1, double val2)
{
    return ((val1 < val2) ? val1 : val2);
}

inline double MaxValue(double val1, double val2)
{
    return ((val1 > val2) ? val1 : val2);
}

EVO_DataSpace::
EVO_DataSpace(BaseSymbol *parent)
  : BaseSharedObject(),
    Parent(),
    Title(), 
    MaxPoint(),
    DataType(EXPR_ANY),
    DataBlob(),
    CheckParam(BASE_SHMINFO)
{
    tr_assert(parent != NULL);
    Parent = *parent;
}

EVO_DataSpace::
EVO_DataSpace(const EVO_DataSpace &data, BaseSymbol *parent)
  : BaseSharedObject(),
    Parent(*parent),
    Title((char *)data.Title, BASE_SHARED_SHMINFO),
    MaxPoint(data.MaxPoint),
    DataType(data.DataType),
    DataBlob(),
    MinVal(DBL_MAX),
    MaxVal(-DBL_MAX),
    CheckParam(BASE_SHMINFO)
{
    int num_bytes = data.DataBlob.get_size();
    DataBlob.malloc(num_bytes, BASE_SHARED_SHMINFO);
    (void)memcpy(DataBlob.dref(),data.DataBlob.dref(),num_bytes);
}

EVO_DataSpace::
~EVO_DataSpace()
{
    if (!DataBlob.IsNull())
	DataBlob.free();
}

boolean EVO_DataSpace::
ChangeDataType(ExprType &type)
{
    boolean rval = TRUE;
    if (DataType != type)
    {
	DataType = type;
        MinVal   = DBL_MAX;
        MaxVal   = -DBL_MAX;
        MaxPoint = EVO_Coord::Origin; 
        DataSize = 0;
        if (!DataBlob.IsNull())
        {
            DataBlob.free();
            DataBlob.SetNull(); 
        }
    }
    return rval;
}

boolean EVO_DataSpace::
AllocSpace()
{
    DataSize           = 0; 
    double default_val = TR_NO_FLOAT; 
    switch(DataType.GetType())
    {
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      case EXPR_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
	DataSize    = sizeof(double);
        default_val = TR_NO_FLOAT; 
	break;
      case EXPR_BOOLEAN:
        DataSize    = sizeof(char);
        default_val = (double)NO_TEST;
	break;
      case EXPR_PIN:
      case EXPR_INTEGER:
      case EXPR_ENUM:
	DataSize    = sizeof(int);
        default_val = (double)TR_NO_INT; 
	break;
      default:
	break;
    }

    int num_bytes = MaxPoint.GetIntVolume() * DataSize;
    boolean rval  = TRUE;
    if (num_bytes > 0)
    {
	if (DataBlob.mallocable(num_bytes))
	{
	    if (DataBlob.IsNull())
		DataBlob.malloc(num_bytes, BASE_SHARED_SHMINFO);
	    else
		DataBlob.realloc(num_bytes, BASE_SHARED_SHMINFO);

            EVO_Region region(EVO_Coord::Origin, MaxPoint);
            for (EVO_Coord coord = region.Start();
                 !region.Done(coord);
                 region.Next(coord))
            {
                SetValue(default_val, coord);
            }
	}
	else
	{
	    tr_error_handler (CONTINUE, SYMBOL_TABLE, TR, "PLOT_TOO_BIG",
                              0, __FILE__, __LINE__,
			      EV_NS(MaxPoint.Print()),
                              EV_NS(DataType.PrintType()),
                              num_bytes,
                              DataBlob.largest_size());

	    rval = FALSE;
	}
    }
    else
    {
	if (!DataBlob.IsNull())
	{
	    DataBlob.free();
	    DataBlob.SetNull();
	}
        rval = FALSE; 
    }

    MinVal        = DBL_MAX;
    MaxVal        = -DBL_MAX;
    return rval;
}

boolean EVO_DataSpace::
ChangeMaxPoint(const EVO_Coord& max)
{
    boolean rval = TRUE;
    if (MaxPoint != max)
    {
	MaxPoint = max;
	rval     = AllocSpace();
    }
    return rval;
}

void EVO_DataSpace::
SetValue(double value, const EVO_Coord& coord)
{
    if (!DataBlob.IsNull())
    {
        int index = coord.Flatten(MaxPoint); 
        switch(DataType.GetType())
        {
          case EXPR_REAL:
          case EXPR_ANY_REAL:
          case EXPR_RATIO:
          case EXPR_FS_RATIO:
          case EXPR_EXP_RATIO:
          case EXPR_DB:
          case EXPR_DB_UNKNOWN_REFERENCE:
            (*(double*)GetDataPtr(index)) = value;
            if (value != TR_NO_FLOAT)
            {
                MinVal = MinValue(MinVal, value);
                MaxVal = MaxValue(MaxVal, value);
            }
            break;
          case EXPR_BOOLEAN:
            if (value < +NO_TEST)
                value = NO_TEST;
            if (value > +ASSUME_PASS)
                value = ASSUME_PASS;
            (*(char*)GetDataPtr(index)) = (char)value;
            MinVal = MinValue(MinVal, value);
            MaxVal = MaxValue(MaxVal, value);
            break;
          case EXPR_PIN:
          case EXPR_INTEGER:
          case EXPR_ENUM:
            (*(int*)GetDataPtr(index)) = (int)value;
            if (value != INT_MAX)
            {
                MinVal = MinValue(MinVal, value);
                MaxVal = MaxValue(MaxVal, value);
            }
            break;
          default:
            EV_ASSERT1(FALSE,
                       "Illegal type for DataSpace %s\n",
                       DataType.PrintType());
            break;
        }
    }
}

double EVO_DataSpace::
GetValue(const EVO_Coord& coord) const
{
    double rval = TR_NO_FLOAT;
    if (!DataBlob.IsNull())
    {
        int index = coord.Flatten(MaxPoint); 
        switch(DataType.GetType())
        {
          case EXPR_REAL:
          case EXPR_ANY_REAL:
          case EXPR_RATIO:
          case EXPR_FS_RATIO:
          case EXPR_EXP_RATIO:
          case EXPR_DB:
          case EXPR_DB_UNKNOWN_REFERENCE:
            rval = (double)(*(double*)GetDataPtr(index));
            break;
          case EXPR_BOOLEAN:
            rval = (double)(*(char*)GetDataPtr(index));
            break;
          case EXPR_PIN:
          case EXPR_INTEGER:
          case EXPR_ENUM:
            rval = (double)(*(int*)GetDataPtr(index));
            break;
          default:
            break;
        }
    }
    return rval;
}

static char print_chars[EVO_DataSpace::NumRanges+1] = ".abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789#$";

void EVO_DataSpace::
PrintSlice(EVO_Coord& lower,
           const EVO_Coord& upper,
           const EVO_Coord& max,
           double range_values[EVO_DataSpace::NumRanges],
           FILE* file,
           int indent) const
{
    // Need the +1 to hold the null termination at the end of the string.
    
    int range_count[NumRanges];
    memset(range_count, 0, sizeof(range_count));
    int min_count = 0;
    int max_count = 0;
    
    EVO_Region region(EVO_Coord::Origin, max);
    int axis_one_index = -1;
    // used to determine when to start a new line. A new line should be printed
    // out whenever 
    int vbar_print     = 0;
    // used to determine when to print a vertical bar. A vertical bar should be
    // printed every 10 characters.
    for (lower = region.Start();
         !region.Done(lower);
         region.Next(lower))
    {
        if (lower.GetCoord(1) != axis_one_index)
        {
            fprintf(file, "\n%s", EV_NS(Indent(indent)));
            axis_one_index = lower.GetCoord(1);
            vbar_print     = 0; 
        }
        if ((vbar_print % 10) == 0)
        {
            fprintf(file,"|");
        }
        vbar_print++;
        double value = GetValue(lower | upper);
        if (value < MinVal)
        {
            fprintf(file, "-");
            min_count++;
            continue;
        }
        if (value > MaxVal)
        {
            fprintf(file, "+");
            max_count++;
            continue;
        }
        for (int ii = 0; ii < NumRanges; ii++)
        {
            if (value <= range_values[ii])
            {
                fprintf(file, "%c", print_chars[ii]);
                range_count[ii]++;
                break;
            }
        }
    }
    fprintf(file, "\n\n-------------------------------------\n\n");
    fprintf(file, "%sCounts:\n",EV_NS(Indent(indent)));
    if (min_count > 0)
    {
        fprintf(file, "%s| -: <  %6s = %5d\n",
                EV_NS(Indent(indent)), EV_NS(feng(MinVal)), min_count);
    }

    int print_count = 0;
    fprintf(file, "%s|", EV_NS(Indent(indent)));
    for (int ii = 0; ii < NumRanges; ii++)
    {
        if (range_count[ii] > 0)
        {
            fprintf(file, " %c: <= %6s = %5d |",
                    print_chars[ii],
                    EV_NS(feng(range_values[ii])),
                    range_count[ii]);
            if ((++print_count % 5) == 0)
            {
                fprintf(file, "\n%s", EV_NS(Indent(indent)));
            }
        }
    }
    if (max_count > 0)
    {
        fprintf(file, "\n%s| +: >  %s = %d\n",
                EV_NS(Indent(indent)), EV_NS(feng(MaxVal)), max_count);
    }
    fprintf(file, "\n\n");
}

void EVO_DataSpace::
PrintData(FILE* file, int indent) const
{
    int axis_one_index = -1; 
    EVO_Coord upper_mask(0,0,1,1,1,1,1,1,1,1);
    EVO_Coord lower_mask(1,1,0,0,0,0,0,0,0,0);
    EVO_Coord upper;
    EVO_Coord lower;
    EVO_Coord lower_max = MaxPoint & lower_mask;

    double range_values[NumRanges];

    for (int ii = 0; ii < NumRanges; ii++)
    {
        range_values[ii] = MinVal + ((ii+1) * ((MaxVal - MinVal)/+NumRanges));
    }

    EVO_Region region(EVO_Coord::Origin, MaxPoint);
    for (EVO_Coord coord = region.Start();
         ; // boundary condition checked inside the loop
         region.Next(coord))
    {
        upper = coord & upper_mask;
        lower = coord & lower_mask;

        fprintf(file,"%sSlice for %s:\n",
                EV_NS(Indent(indent)),
                EV_NS(upper.Print()));
        PrintSlice(lower, upper, lower_max, range_values, file, indent+1);
        coord = upper | lower;
        // lower is modified by PrintSlice so the coord needs to be
        // reconstructed after each 2 dimensional slice is printed
        if (region.Done(coord))
            // need to check this here becuase PrintSlice runs the lower part up
            // to is max. If the upper part is also at its max, then the 'Next'
            // operation will cause a wrap-around, and 'Done' will never be
            // true. So, we need to catch the 'Done' condition here
        {
            break;
        }
    }
}

int8 EVO_DataSpace::
GetParameterCheck(const EVO_Coord &coord)
// returns the result of the last parameter check 
{
    int which = coord.Flatten(MaxPoint);
    tr_assert(which >= 0);
    TR_DEBUG3(PLOT,BIT_12,FALSE,
	      "GetParameterCheck (coord=%s,val=%d),this=%s",
	      coord.Print(), CheckParam[which] ,Id());

    return CheckParam[which];
}

void EVO_DataSpace::
SetParameterCheck(int8 value, const EVO_Coord &coord)
// sets the result of the last parameter check 
{
    int which = coord.Flatten(MaxPoint);
    tr_assert(which >= 0);
    TR_DEBUG3(PLOT,BIT_12,FALSE,
	      "SetParameterCheck (coord=%s,val=%d),this=%s",
	      coord.Print(), value ,Id());

    CheckParam[which] = value;
}

void * EVO_DataSpace::
GetDataPtr(const EVO_Coord &coord)
// returns the address of the data, user of result needs to cast to proper
// data type
{
        int which = coord.Flatten(MaxPoint);
        tr_assert(which >= 0);
        return (void *)(((char *)DataBlob.dref()) + (DataSize * which));
}

const void* EVO_DataSpace::
GetDataPtr(const EVO_Coord &coord) const
// returns the address of the data, user of result needs to cast to proper
// data type
{
        int which = coord.Flatten(MaxPoint);
        tr_assert(which >= 0);
        return (void *)(((char *)DataBlob.dref()) + (DataSize * which));
}


void EVO_DataSpace::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sMaxPoint: %s\n", EV_NS(Indent(indent)),EV_NS(MaxPoint.Print()));
    fprintf(file, "%sDataType: %s\n", EV_NS(Indent(indent)),EV_NS(DataType.PrintType()));
    fprintf(file, "%sDataSize: %d\n", EV_NS(Indent(indent)), DataSize);
    fprintf(file, "%sMinVal:   %s\n", EV_NS(Indent(indent)), EV_NS(feng(MinVal)));
    fprintf(file, "%sMaxVal:   %s\n", EV_NS(Indent(indent)), EV_NS(feng(MaxVal)));
    fprintf(file, "%sDataBlob:\n", EV_NS(Indent(indent)));
    PrintData(file, indent+1);
}

EVO_DataHolder::
EVO_DataHolder(BaseSymbol *parent)
  : BaseSharedObject(),
    DataSpace(BASE_SHARED_SHMINFO),
    Parent(*parent), 
    NumDataSpaces(0),
    Title()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
}

EVO_DataHolder::
EVO_DataHolder(const EVO_DataHolder &holder, BaseSymbol *parent)
  : BaseSharedObject(),
    Parent(*parent),
    Title((char *)holder.Title, BASE_SHARED_SHMINFO),
    DataSpace(holder.DataSpace, parent, BASE_SHARED_SHMINFO),
    NumDataSpaces(holder.NumDataSpaces)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
}
	
EVO_DataHolder::
~EVO_DataHolder()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    for (int ii = 0; ii < NumDataSpaces; ii++)
    {
	delete DataSpace[ii].dref();
	DataSpace[ii].SetNull(); 
    }
}

void EVO_DataHolder::
ZapDataSpaces()
{
    for (int data_space = 0; data_space < NumDataSpaces; data_space++)
    {
	delete DataSpace[data_space].dref();
	DataSpace[data_space].SetNull();
    }

    SetNumDataSpaces();
}

void EVO_DataHolder::
SetNumDataSpaces()
{
    DataSpace.Compress();
    NumDataSpaces = DataSpace.LargestDefined() + 1;
}

EVO_DataSpace& EVO_DataHolder::
GetDataSpace(int which)
{
    tr_assert(which >= 0);

    EVO_DataSpace *rval	= NULL;
    if (which >= NumDataSpaces)
    {
	tr_assert(DataSpace[which].dref() == NULL);

	rval = new(BASE_SHARED_SHMINFO) EVO_DataSpace(Parent.dref());
	tr_assert(rval != NULL);

	DataSpace[which] = *rval;
	SetNumDataSpaces();
    }
    else
	rval = DataSpace[which].dref();

    tr_assert(rval != NULL);
    return *rval;
}

boolean EVO_DataHolder::
ChangeDataSpaceType(ExprType &type, int data_space)
{
    boolean rval = GetDataSpace(data_space).ChangeDataType(type);
    TR_DEBUG4(PLOT,BIT_12,FALSE,
	      "EXIT ChangeDataSpaceType(type=%s,data_space=%d)=%d,this=%s",
	      type.PrintType(),data_space,rval,Id());
    return rval;
}

void EVO_DataHolder::
SetValue(double val, const EVO_Coord &coord, int data_space)
{
    GetDataSpace(data_space).SetValue(val, coord);
    TR_DEBUG4(PLOT,BIT_12,FALSE,
	      "EXIT  SetFloat(coord=%s,data_space=%d,val=%g),this=%s",
	      coord.Print(),data_space,val,Id());
}
boolean EVO_DataHolder::
ChangeDataSpaceMaxPoint(const EVO_Coord& max, int data_space)
{
    boolean rval = GetDataSpace(data_space).ChangeMaxPoint(max);
    TR_DEBUG4(PLOT,BIT_12,FALSE,
	      "EXIT  ChangeDataSpaceMaxPoint(dinfo=%s,data_space=%d)=%d,this=%s",
	      max.Print(),data_space,rval,Id());
    return rval;
}

void EVO_DataHolder::
DebugDump(FILE *file, int indent)
{
    fprintf(file,"%sParent: %s\n", EV_NS(Indent(indent)),EV_NS(Parent.dref()->Id()));
    for (int ii = 0; ii < NumDataSpaces; ii++)
    {
	fprintf(file,"%s\tDataSpaces[%d]:\n",EV_NS(Indent(indent+1)),ii);
	DataSpace[ii].dref()->DebugDump(file,indent+2);
    }
}

