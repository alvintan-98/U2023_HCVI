#ifndef STD_CACHE_HXX
#define STD_CACHE_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: StdCache.hxx

        Created: Mark Deome - 6-29-92

        Purpose: Standard interface support for enVision cache files.

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

        History:

 ***************************************************************************/
#include <stdio.h>
#include <primitives.h>

/* ***************************************************************************** */

#define EVc_CACHE_HDR_REALLOC_STEP	4
#define	EVc_CACHE_INTERNAL_REV		1

enum evC_StdCacheType {			/* Only add to the end or replace */
    evC_UnknownType,
    evC_ZipperTable,
    evC_PlotData,
    evC_WFCaptureCF,
	evC_TestProgram
};

					/* Make sure to update routine in StdCache.cxx */
const char *evC_GetCacheTypeName (evC_StdCacheType);

/* ***************************************************************************** */

class EV_StdCacheCell;
class EV_StdCacheHeader;

/* ***************************************************************************** */

struct evC_StdCacheFileHeader {
    int			Magic_id;		/* magic number to check for file type */
    int			InternalRev;		/* revision of file header */
    evC_StdCacheType	type;
    int			Major_rev;		/* user defined revision */
    int			Minor_rev;
    int			pad[8];			/* for future expansion */
    int 		NumCells;		/* number of cells in user's header */

    evC_StdCacheFileHeader (evC_StdCacheType xtype, int maj_num, int min_num, int num);
    evC_StdCacheFileHeader ()		{ };
};

/* ***************************************************************************** */

class EV_StdCacheHeader {
    private:
	struct evC_StdCacheFileHeader 	Info;
	EV_StdCacheCell **		Cells;
    	FILE *				stream;			/* file stream */

	void				realloc (int index);
    public:
	EV_StdCacheHeader ();
	EV_StdCacheHeader (evC_StdCacheType cache_type, int major_rev = 1, int minor_rev = 0, int DefCells = 0);
	~EV_StdCacheHeader ();

	boolean				Save (const char *path);
	boolean				LoadHeader (const char *path);	/* load internal and user headers */
	boolean				LoadData ();			/* load all data */
	EV_StdCacheCell *		GetCell (int which);
	void				SetCell (int which, EV_StdCacheCell *cell);
	void				SetCell (int which, const struct evC_StdCacheFileCell &cell);

	int				GetMajorRev ()		{ return Info.Major_rev; };
	int				GetMinorRev ()		{ return Info.Minor_rev; };
	evC_StdCacheType		GetCacheType ()		{ return Info.type; };
	int				GetNumCells ()		{ return Info.NumCells; };
	FILE *GetStream() { return stream; }
	void				DebugDump (FILE *fout, int indent);
};

/* ***************************************************************************** */

struct evC_StdCacheFileCell {
    int		Data_id;		/* consumer's identification enum */
    int		Data_index;		/* consumer's identification index */
    int		Data_size;		/* size in bytes of data */
    int		fileP;			/* file pointer to data */

		evC_StdCacheFileCell (int id, int index, int size, int filep);
		evC_StdCacheFileCell ()		{ };
    void	Reset ();
};

/* ***************************************************************************** */

class EV_StdCacheCell {
    private:
	struct evC_StdCacheFileCell 	Info;
	char *				Data;			/* position of data in memory */
	boolean				InternalMalloc;		/* has the memory for data been malloced by us? */
    public:
	EV_StdCacheCell ();
	EV_StdCacheCell (int data_id, int data_index, void *data, int data_size);
	EV_StdCacheCell (const EV_StdCacheCell &other);
	EV_StdCacheCell (const struct evC_StdCacheFileCell &other);
	~EV_StdCacheCell ();

	void			SetCell (const struct evC_StdCacheFileCell &f_cell);
	int 			GetDataId ()			{ return Info.Data_id; };
	int 			GetDataIndex ()			{ return Info.Data_index; };
	int			GetDataSize ()			{ return Info.Data_size; };
	void *			GetData (int &data_size);
	struct evC_StdCacheFileCell *	GetData ()		{ return (Data != NULL) ? &Info : NULL; }

	boolean 		Load (FILE *fp);
	boolean			Save (FILE *fp);

	void			DebugDump (FILE *fout, int indent);
};

/* ***************************************************************************** */

#endif			/* #ifndef STD_CACHE_HXX */
