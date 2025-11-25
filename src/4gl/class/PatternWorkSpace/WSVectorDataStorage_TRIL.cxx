
#ifndef WSVECTOR_DATA_STORAGE_HXX
#endif


#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#ifndef PATTERN_LV_HXX
#endif




int WSVectorDataStorage::
UpdateRemovableWSMemoryData()
{
    EV_TestProg_Stage2* tp =EV_CURTP->Stage2(); 
    unsigned32 count = tp->IncRemovableWSTransCount();   // increment the transaction count, make this PatternLV the newest
    PatternLV *lvp = pattern_lv.dref();
    tr_assert(lvp != NULL);
    int status = 0;
    lvp->SetWSTransactionCount(count);               // set the PatternLV WS transaction count, so this pattern will be the newest
    tp->UpdateRemovableWSBufferSize();               // update the total size
    if (tp->RemovableWSBufferFull())                 // check to see if buffer is full
	status = tp->FlushRemovableWSBuffer(lvp);       // free up old PatternLV workspaces except this one
    
    return status;
}



