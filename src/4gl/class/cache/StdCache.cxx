/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

        Module: StdCache.cxx

        Created: Mark Deome - 6-29-92

        Purpose: Standard enVision cache file interface.

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

        History:

 ***************************************************************************/

#include <StdCache.hxx>
#include <stdlib.h>
#include <unistd.h>
#include "BaseTypedObject.hxx"

#define EVc_CACHE_MAGIC_NUM             123456

/* ***************************************************************************** */

const char *evC_GetCacheTypeName (evC_StdCacheType type)
{
    switch (type) {
    case evC_UnknownType:		return "UnknownCacheType";
    case evC_ZipperTable:		return "ZipperTableCache";
    case evC_PlotData:			return "PlotCache";
    case evC_WFCaptureCF:		return "WFCaptureCache";
    case evC_TestProgram:		return "TestProgramCache";
    default:				return "CacheTypeNotRegistered";
    }
}

/* ***************************************************************************** */

evC_StdCacheFileHeader::
evC_StdCacheFileHeader (evC_StdCacheType xtype, int maj_num, int min_num, int num) :
Magic_id (EVc_CACHE_MAGIC_NUM),
InternalRev (EVc_CACHE_INTERNAL_REV),
type (xtype),
Major_rev (maj_num),
Minor_rev (min_num),
NumCells (num)
{
    memset (pad, char (-1), sizeof (pad));
};

/* ***************************************************************************** */
/* 			EV_StdCacheHeader */
/* ***************************************************************************** */

EV_StdCacheHeader::
EV_StdCacheHeader () :
Info (evC_UnknownType, -1, -1, 0),
stream (NULL),
Cells (NULL)
{
}

/* ***************************************************************************** */

EV_StdCacheHeader::
EV_StdCacheHeader (evC_StdCacheType cache_type, int major_rev, int minor_rev, int DefCells) :
Info (cache_type, major_rev, minor_rev, 0),
stream (NULL),
Cells (NULL)
{
    realloc (DefCells - 1);
}

/* ***************************************************************************** */

EV_StdCacheHeader::
~EV_StdCacheHeader ()
{
    if (Cells != NULL) {
	for (int ii = 0; ii < Info.NumCells; ii++) {
	    if (Cells[ii] != NULL) {
		delete Cells[ii];
		Cells[ii] = NULL;
	    }
	}
	delete [] Cells;
	Cells = NULL;
	Info.NumCells = 0;
    }
    if (stream != NULL) {
	fclose (stream);
	stream = NULL;
    }
}

/* ***************************************************************************** */


boolean	EV_StdCacheHeader::
Save (const char *path)
{
    boolean status = FALSE;
    stream = fopen (path, "w");
    if (stream != NULL)
    {
		/* first write out header */
	fwrite((const char *)&Info,sizeof(struct evC_StdCacheFileHeader),1,stream);
	struct evC_StdCacheFileCell blank_cell;
	blank_cell.Reset ();

	int ii = 0;
	for (ii = 0; ii < Info.NumCells; ii++)
	    fwrite((const char *)&blank_cell, sizeof(struct evC_StdCacheFileCell),1,stream);

	for (ii = 0; ii < Info.NumCells; ii++)
    {
	    if (Cells[ii] != NULL)
        {
			if (!Cells[ii]->Save(stream))
                return status;
	    }
    }
	/* go back and write out the header info */
	fseek (stream, sizeof (struct evC_StdCacheFileHeader), SEEK_SET);
	for (ii = 0; ii < Info.NumCells; ii++)
    {
	    if (Cells[ii] != NULL)
        {
			struct evC_StdCacheFileCell *p_cell = Cells[ii] -> GetData ();
			if (p_cell != NULL)
		    	fwrite((const char *)p_cell, sizeof(struct evC_StdCacheFileCell),1,stream);
			else
		    	fseek (stream, sizeof (struct evC_StdCacheFileCell), SEEK_CUR);
	    }
	    else
			fseek (stream, sizeof (struct evC_StdCacheFileCell), SEEK_CUR);
	}
	fseek (stream, 0, SEEK_END);
	fclose (stream);
	stream = NULL;
	status = TRUE;
    }
    return status;
}

/* ***************************************************************************** */

boolean	EV_StdCacheHeader::
LoadHeader (const char *path)
{
    boolean status = FALSE;
    stream = fopen (path, "r");
    if (stream != NULL) {
	struct evC_StdCacheFileHeader temp_hdr;
	fread ((char *)&temp_hdr, sizeof (struct evC_StdCacheFileHeader), 1, stream);
	if (temp_hdr.Magic_id == EVc_CACHE_MAGIC_NUM) {

	    if (temp_hdr.InternalRev != EVc_CACHE_INTERNAL_REV) {
			/* in the future we need to write handling for this condition as the pad is consumed */
	    }

	    Info.type = temp_hdr.type;
	    Info.InternalRev = temp_hdr.InternalRev;
	    Info.Major_rev = temp_hdr.Major_rev;
	    Info.Minor_rev = temp_hdr.Minor_rev;
	    realloc (temp_hdr.NumCells - 1);

	    for (int ii = 0; ii < Info.NumCells; ii++) {
		struct evC_StdCacheFileCell t_cell (-1, -1, 0, -1);
		fread ((char *)&t_cell, sizeof (struct evC_StdCacheFileCell), 1, stream);
		if (t_cell.Data_size > 0)
		    SetCell (ii, t_cell);
	    }

	    status = TRUE;
	}
    }
    return status;
}

/* ***************************************************************************** */

boolean	EV_StdCacheHeader::
LoadData ()
{
    if (stream == NULL)
	return FALSE;

    for (int ii = 0; ii < Info.NumCells; ii++) {
	if (Cells[ii] != NULL)
	    Cells[ii] -> Load (stream);
    }
    return TRUE;
}


/* ***************************************************************************** */

EV_StdCacheCell *EV_StdCacheHeader::
GetCell (int which)
{
    if (which >= Info.NumCells)
	realloc (which);
    if (Cells[which] == NULL) {
	Cells[which] = new EV_StdCacheCell ();
    }
    return Cells[which];
}

/* ***************************************************************************** */

void EV_StdCacheHeader::
realloc (int index)
{
    if (index >= Info.NumCells) {
	int NewNumCells = index + 1;
	EV_StdCacheCell **temp = new EV_StdCacheCell *[NewNumCells];
	if (Cells != NULL) {
	    for (int ii = 0; ii < Info.NumCells; ii++)
	    	temp[ii] = Cells[ii];
	    delete Cells;
 	}
	memset (&temp [Info.NumCells], char (NULL), sizeof (EV_StdCacheCell *) * (NewNumCells - Info.NumCells));
	Cells = temp;
	Info.NumCells = NewNumCells;
    }
}

/* ***************************************************************************** */

void EV_StdCacheHeader::
SetCell (int which, const struct evC_StdCacheFileCell &cell)
{
    if (which >= Info.NumCells)
	realloc (which);
    if (Cells[which] == NULL)
	Cells[which] = new EV_StdCacheCell (cell);
    else
	Cells[which] -> SetCell (cell);
}

/* ***************************************************************************** */

void EV_StdCacheHeader::
SetCell (int which, EV_StdCacheCell *cell)
{
    if (which >= Info.NumCells)
	realloc (which);
    if (Cells[which] != NULL)
	delete Cells[which];
    Cells[which] = cell;
}

/* ***************************************************************************** */

void EV_StdCacheHeader::
DebugDump (FILE *fout, int indent)
{
    fprintf (fout, "%sEV_StdCacheHeader at 0x%tX of type %s\n",
		EV_NS(BaseSharedObject::Indent (indent)), (uintptr_t)this, EV_NS(evC_GetCacheTypeName (Info.type)));
    fprintf (fout, "%s    Revision %d.%d  - Magic # %d - NumCells = %d\n",
		EV_NS(BaseSharedObject::Indent (indent)), Info.Major_rev, Info.Minor_rev, Info.Magic_id, Info.NumCells);
    for (int ii = 0; ii < Info.NumCells; ii++) {
	if (Cells[ii] != NULL)
	    Cells[ii] -> DebugDump (fout, indent + 1);
    }
}

/* ***************************************************************************** */
/*			struct evC_StdCacheFileCell */
/* ***************************************************************************** */

evC_StdCacheFileCell::
evC_StdCacheFileCell (int id, int index, int size, int filep) :
Data_id (id),
Data_index (index),
Data_size (size),
fileP (filep)
{
}

/* ***************************************************************************** */

void evC_StdCacheFileCell::
Reset ()
{
    Data_id = -1;
    Data_index = -1;
    Data_size = 0;
    fileP = -1;
}

/* ***************************************************************************** */
/*			EV_StdCacheCell */
/* ***************************************************************************** */

EV_StdCacheCell::
EV_StdCacheCell (int data_id, int data_index, void *data, int data_size) :
Data ((char*)data),
InternalMalloc (FALSE),
Info (data_id, data_index, data_size, -1)
{
}

/* ***************************************************************************** */

EV_StdCacheCell::
EV_StdCacheCell (const EV_StdCacheCell &other) :
Data (NULL),
InternalMalloc (FALSE),
Info (other.Info.Data_id, other.Info.Data_index, other.Info.Data_size, -1)
{
    if (other.Data != NULL) {
	Data = new char[other.Info.Data_size];
	memcpy (Data, other.Data, other.Info.Data_size);
	InternalMalloc = TRUE;
    }
}

/* ***************************************************************************** */

EV_StdCacheCell::
EV_StdCacheCell (const struct evC_StdCacheFileCell &other) :
Data (NULL),
InternalMalloc (FALSE),
Info (other.Data_id, other.Data_index, other.Data_size, other.fileP)
{
}

/* ***************************************************************************** */

EV_StdCacheCell::
EV_StdCacheCell () :
InternalMalloc (FALSE),
Data (NULL)
{
    Info.Reset ();
}

/* ***************************************************************************** */

EV_StdCacheCell::
~EV_StdCacheCell ()
{
    if ((InternalMalloc) && (Data != NULL)) {
	delete [] Data;
	Data = NULL;
	InternalMalloc = FALSE;
    }
}

/* ***************************************************************************** */

void *EV_StdCacheCell::
GetData (int &data_size)
{
    data_size = Info.Data_size;
    return Data;
}

/* ***************************************************************************** */

void EV_StdCacheCell::
SetCell (const struct evC_StdCacheFileCell &f_cell)
{
    Info.Data_id = f_cell.Data_id;
    Info.Data_index = f_cell.Data_index;
    Info.Data_size = f_cell.Data_size;
    Info.fileP = f_cell.fileP;
}

/* ***************************************************************************** */

boolean EV_StdCacheCell::
Load (FILE *fp)
{
    boolean status = FALSE;
    if ((Info.fileP > 0) && (Info.Data_size > 0)) {
	if (Data == NULL) {
	    Data = new char[Info.Data_size];
	    InternalMalloc = TRUE;
        }
	fseek (fp, Info.fileP, SEEK_SET);
	if (fread ((char *)Data, Info.Data_size, 1, fp) > 0)
	    status = TRUE;
    }
    return status;
}

/* ***************************************************************************** */

boolean EV_StdCacheCell::
Save (FILE *fp)				
{
    boolean status = FALSE;
    if ((fp != NULL) && (Data != NULL)) {
	Info.fileP = ftell (fp);
	if (fwrite ((const char *)Data, Info.Data_size, 1, fp) > 0)
	    status = TRUE;
    }
    return status;
}

/* ***************************************************************************** */

void EV_StdCacheCell::
DebugDump (FILE *fout, int indent)
{
    fprintf (fout, "%sData ids = %3d %3d - Data size = %4d bytes - Data = %p %5s - File Pntr = %d \n",
	EV_NS(BaseSharedObject::Indent (indent)), Info.Data_id, Info.Data_index, Info.Data_size,
	Data, EV_NS(BooleanName (InternalMalloc)), Info.fileP);
}

/* ***************************************************************************** */
