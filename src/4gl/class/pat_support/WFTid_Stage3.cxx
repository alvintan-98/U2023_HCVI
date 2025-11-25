#include <WFTData.hxx>



/* ***************************************************************************** */

EV_WFTid::
EV_WFTid (const char *WFT_name, 
	  const EV_Cpgid & patid, 
	  BaseStatusObj * parent, 
	  EVP_ExecutionMode exec_mode,
	  int share_patrefreq)
{
    const char *WFT = WFT_name;
    EV_Cpgid cpgid (patid);
    EV_WFTid wftid = EV_CURTP -> Stage2() -> FindWFT (WFT, cpgid, parent, exec_mode);
    if (wftid.Valid () == FALSE) {
      EV_WFTData *data = new(BASE_SHMINFO) EV_WFTData (WFT_name, patid, parent, exec_mode, share_patrefreq);
      tr_assert (data != NULL);
      wftid = EV_CURTP -> Stage2() -> AllocateWFT (*data);
      data -> SetId (int (wftid), data -> GetParent ());
    }
    WFT_index = wftid.WFT_index;
}

/* ***************************************************************************** */

EV_WFTid::
EV_WFTid (const EV_WFTNameId &id, 
	  BaseStatusObj * parent, 
	  EVP_ExecutionMode exec_mode,
	  int share_patrefreq) : WFT_index (EV_NULL_WFTID)
{
    if (id.Valid ()) {
    	const char *WFT = id.GetName ();
	EV_WFTid wftid;
	EV_Cpgid cpgid (id.GetCpgid ());
        wftid = EV_CURTP -> Stage2() -> FindWFT (WFT, cpgid, parent, exec_mode);
        if (wftid.Valid () == FALSE) {
            EV_WFTData *data = new(BASE_SHMINFO) EV_WFTData (WFT, cpgid, parent, exec_mode, share_patrefreq);
            tr_assert (data != NULL);
            wftid = EV_CURTP -> Stage2() -> AllocateWFT (*data);
            data -> SetId (int (wftid), data -> GetParent ());
        }
        WFT_index = wftid.WFT_index;
    }
}

/* ***************************************************************************** */
// clear_wftdata flag TRUE-> Delete WFTData instance when PatternGroup deleted.

void EV_WFTidArray::
ClearUsage (boolean clear_wftdata)
{
  /* 
   * Back out the WFTids and WFTData from TestProg. Note that different PatternLV
   * within the same PatternGroup will all have different WFTids for the same
   * wftref. This rule applys to Thread and PSeq also.
   */
  int NumWFTs = LargestDefined () + 1;
  EV_WFTid *WFTs = GetArray ();
  for (int WFT_num = 0; WFT_num < NumWFTs; WFT_num++) {
    if (WFTs[WFT_num].Valid ()) {
      EV_WFTData *data = WFTs[WFT_num].GetData();
      if (data != NULL) {
	/*
	 * Clean up the PatRefReqTable contents (that is, remove the global cells from each pin).
	 * And dis-associate this particular wftid from both the ancestor and decendent list.
	 * However, we want to keep the wftid inside the test program object database intact. This
	 * is so that when the same wftref within the same object (pattern, thread or pattern 
	 * sequence object) is needed again, the same WFTid will be reassigned. In this way,
	 * UpdateWFTids() in PSeqZipper.cxx can rely on the WFTids used from one run to the next,
	 * to determine when change notifications need to be propagated to the waveform compile
	 * and trigger and new timing resolve.
	 * Note that this does not preclude global cell id dirty being propagated to the waveform
	 * compiler since these notifications orginate from the patternlv route.
	 */
	data -> ZapCellIds ();
	data -> RemoveAncestors ();
	// delete instance when PatternGroup deleted.
	if (clear_wftdata)
	  delete data;
	WFTs[WFT_num] = EV_NullWFTid;
      }
    }
  }
}








