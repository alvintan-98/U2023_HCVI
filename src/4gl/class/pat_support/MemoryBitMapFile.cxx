//******************************************************************************
//
//******************************************************************************
#include <MemoryBitMap.hxx>
#include <MemoryBitMapFile.hxx>

/******************************************************************************/

EV_MemoryBitMapFileData::
EV_MemoryBitMapFileData(EV_MemoryBitMap *bm)
   : EVf_Section(EVf_MemoryBitMap_ID), bitmap(bm)
{
}

/******************************************************************************/

EV_MemoryBitMapFileData::
~EV_MemoryBitMapFileData()
{
}

/******************************************************************************/

int EV_MemoryBitMapFileData::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();                     // read flex file section header
 
    EV_MemoryBitMapHeader hdr;
    bytes_read += FLReadInt32 (hdr.WaferNum);
    bytes_read += FLReadInt32 (hdr.SerialNum);
    bytes_read += FLReadInt32 (hdr.DieXOrdinate);
    bytes_read += FLReadInt32 (hdr.DieYOrdinate);
    bytes_read += FLReadInt32 (hdr.YMAX);
    bytes_read += FLReadInt32 (hdr.XMAX);
    bytes_read += FLReadInt32 (hdr.DMAX);
    bytes_read += FLReadInt32 (hdr.ZMAX);
    bitmap -> Header (hdr);

    evM_AddressPack PackInfo;
    bytes_read += FLReadInt8((int8&)PackInfo.XYZD.YShift);
    bytes_read += FLReadInt8((int8&)PackInfo.XYZD.ZShift);
    bytes_read += FLReadInt8((int8&)PackInfo.XYZD.DShift);
    bytes_read += FLReadInt8((int8&)PackInfo.XYZD.NumBits);
    bytes_read += FLReadInt16((int16&)PackInfo.XYZD.XMask);
    bytes_read += FLReadInt16((int16&)PackInfo.XYZD.YMask);
    bytes_read += FLReadInt16((int16&)PackInfo.XYZD.ZMask);
    bytes_read += FLReadInt16((int16&)PackInfo.XYZD.DMask);


    bitmap -> SetPackInfo (PackInfo);

    EV_BitMapViewType SaveView = bitmap -> GetViewMode ();
    for (int view = EVM_Logical; view <= EVM_Physical; view++) {
	bitmap -> SetViewMode (EV_BitMapViewType (view));
	int num_fails = 0;
	bytes_read += FLReadInt32 (num_fails);
	if (num_fails > 0) {
	    EV_FlmyInfo * all_sparse_fails = new EV_FlmyInfo[num_fails];


	    bytes_read += FLReadInt32Array ((int32*)all_sparse_fails, num_fails * 2);
	    bitmap -> StuffSparseFails (all_sparse_fails, num_fails);
	    delete []all_sparse_fails;
	}

	bytes_read += FLReadInt32 (num_fails);
	if (num_fails > 0) {
	    EV_FlmyInfo * all_rc_fails = new EV_FlmyInfo[num_fails];
	    bytes_read += FLReadInt32Array ((int32*)all_rc_fails, num_fails * 2);
	    bitmap -> StuffRowColFails (all_rc_fails, num_fails);
	    delete []all_rc_fails;
	}
    }
    bitmap -> SetViewMode (SaveView);

    return bytes_read;
}


/******************************************************************************/

int EV_MemoryBitMapFileData::
FlexWrite ()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();	//  write the section header
	
    const EV_MemoryBitMapHeader &hdr = bitmap -> Header ();

    bytes_written += FLWriteInt32 (hdr.WaferNum);
    bytes_written += FLWriteInt32 (hdr.SerialNum);
    bytes_written += FLWriteInt32 (hdr.DieXOrdinate);
    bytes_written += FLWriteInt32 (hdr.DieYOrdinate);
    bytes_written += FLWriteInt32 (hdr.YMAX);
    bytes_written += FLWriteInt32 (hdr.XMAX);
    bytes_written += FLWriteInt32 (hdr.DMAX);
    bytes_written += FLWriteInt32 (hdr.ZMAX);


    const evM_AddressPack &PackInfo = bitmap -> GetPackInfo ();

    bytes_written += FLWriteInt8(PackInfo.XYZD.YShift);
    bytes_written += FLWriteInt8(PackInfo.XYZD.ZShift);
    bytes_written += FLWriteInt8(PackInfo.XYZD.DShift);
    bytes_written += FLWriteInt8(PackInfo.XYZD.NumBits);
    bytes_written += FLWriteInt16(PackInfo.XYZD.XMask);
    bytes_written += FLWriteInt16(PackInfo.XYZD.YMask);
    bytes_written += FLWriteInt16(PackInfo.XYZD.ZMask);
    bytes_written += FLWriteInt16(PackInfo.XYZD.DMask);

    EV_BitMapViewType SaveView = bitmap -> GetViewMode ();
    for (int view = EVM_Logical; view <= EVM_Physical; view++) {
	bitmap -> SetViewMode (EV_BitMapViewType (view));
	int num_fails = bitmap -> NumberOfSparseFails ();
	bytes_written += FLWriteInt32 (num_fails);
	if (num_fails > 0) {
	    const EV_FlmyInfo * all_sparse_fails = bitmap -> AllSparseFails ();
	    bytes_written += FLWriteInt32Array ((int32*)all_sparse_fails, num_fails * 2);
	}

	num_fails = bitmap -> NumberOfRowColFails ();
	bytes_written += FLWriteInt32 (num_fails);
	if (num_fails > 0) {
	    const EV_FlmyInfo * all_rc_fails = bitmap -> AllRowColFails ();
	    bytes_written += FLWriteInt32Array ((int32*)all_rc_fails, num_fails * 2);
	}
    }
    bitmap -> SetViewMode (SaveView);

    return bytes_written;
}

/******************************************************************************/

void EV_MemoryBitMapFileData::
DebugDump (FILE *file, unsigned int indent) const
{
	bitmap -> DebugDump (file, indent);
	(void)fprintf(file, "\n");
}

/******************************************************************************/

const char * EV_MemoryBitMapFileData::
Id () const
{
   return "EV_MemoryBitMapFileData";
}

/******************************************************************************/

EV_MemoryBitMapContainerFileData::
EV_MemoryBitMapContainerFileData(MultipleBitMapInfo *s)
   : EVf_Section(EVf_MemoryBitMapContainer_ID), bitmap_info(s)
{
}

/******************************************************************************/

EV_MemoryBitMapContainerFileData::
~EV_MemoryBitMapContainerFileData()
{
}

/******************************************************************************/

int EV_MemoryBitMapContainerFileData::
FlexRead()
{
	int bytes_read = 0;
	EVf_Section::FlexRead();                     // read flex file section header

	bytes_read += FLReadInt32 (bitmap_info -> MaxSite);
	bytes_read += FLReadInt32Array (bitmap_info -> Sites, bitmap_info -> MaxSite);

	return bytes_read;
}


/******************************************************************************/

int EV_MemoryBitMapContainerFileData::
FlexWrite ()
{
	int bytes_written = 0;
	EVf_Section::FlexWrite();	//  write the section header

	bytes_written += FLWriteInt32 (bitmap_info -> MaxSite);
	bytes_written += FLWriteInt32Array (bitmap_info -> Sites, bitmap_info -> MaxSite);

	return bytes_written;
}

/******************************************************************************/

void EV_MemoryBitMapContainerFileData::
DebugDump (FILE *file, unsigned int) const
{
	(void)fprintf(file, "MaxSite = %d\n", bitmap_info -> MaxSite);
	(void)fprintf(file, "Sites = ");
	for (int ii = 0; ii < bitmap_info -> MaxSite; ii++) {
		(void)fprintf(file, " %d ", bitmap_info -> Sites[ii]);
	}
}

/******************************************************************************/

const char * EV_MemoryBitMapContainerFileData::
Id () const
{
   return "EV_MemoryBitMapContainerFileData";
}
