/*
  History:
    06-18-97  vas  Revised for improved register R/W handling (SPR LTXtr11584) **
*/

#include <math.h>
#if defined(TPA)

#include <tpa_context.h>


/* ***************************************************************************** */

#define EVs_NumReceiveVecs  8
#define EVs_AspuTimingLTS   29
#define EVs_ASPU_RAMW_L     0x3B
#define EVs_ASPU_RAMW_M     0x39
#define EVs_ASPU_RAMW_H     0x3A
#define EVs_ASPU_RAMR_L     0x7B
#define EVs_ASPU_RAMR_M     0x79
#define EVs_ASPU_RAMR_H     0x7A
#define EVs_ASPU_MODE       0x3D
#define EVs_ASPU_INDEXL     0x3F
#define EVs_ASPU_INDEXH     0x3E
#define EVs_ASPU_CLOCK      0x20
#define EVs_LOOP_BIT        0x40000
#define EVs_STOP_BIT        0x100000
#define EVs_LOW_OFF     0x4
#define EVs_HIGH_OFF        0x5
#define EVs_LOW_ON      0x6
#define EVs_HIGH_ON     0x7
#define EVs_HR_MAX_POINTS   131072


/* ***************************************************************************** */

ev_AWF_manage::
ev_AWF_manage () : Status (evS_AWF_WidDirty), Mode (evS_ModeUnknown), Pgid (TR_NULL_PIN),
            WtmAddr (0), PId (0), Offset (0), Size (0), NumVecs (0)
{
}

ev_AWF_manage::
~ev_AWF_manage ()
{
}

/* ***************************************************************************** */
/* ev_AWF_array class */
/* ***************************************************************************** */

ev_AWF_array::
ev_AWF_array (int step, int start) : List (BASE_SHMINFO, 0, step, start)
{ 
}

ev_AWF_array::
ev_AWF_array (const ev_AWF_array &other) : List (other.List)
{ 
}

ev_AWF_array::
~ev_AWF_array ()
{ 
    int NumObjs = List.LargestDefined () + 1;
    for (int ii = 0; ii < NumObjs; ii++) {
    ev_AWF_manage *Obj = (ev_AWF_manage *)List[ii];
    if (Obj != NULL) {
        delete Obj;
        List.Zap (ii);
    }
    }
}

ev_AWF_manage & ev_AWF_array::
operator[] (int ind)
{ 
    tr_assert (ind >= 0);
    ev_AWF_manage *Obj = (ev_AWF_manage *)List[ind];
    if (Obj == NULL) {
    Obj = new ev_AWF_manage ();
    List[ind] = reinterpret_cast<uintptr_t>(Obj); // 32_to_64_porting
    }
    return *Obj;
}

const ev_AWF_manage & ev_AWF_array::
operator[] (int ind) const
{ 
    return *((const ev_AWF_manage *) List[ind]); 
}
/* ***************************************************************************** */
#else               /* Ev_exec code */
/* ***************************************************************************** */

#include <TestProg_TRIL.hxx>


/* ***************************************************************************** */

#endif      /* #elif #if defined(TPA) */


// ---------------------------------------------------------------------------

evTestChAttr *GetAttrForTesterCh (int channel)
{
#if defined (PHASE_TPA_COM) || defined (PHASE_TPA_SIM) || defined (PHASE_TPA)
    return ev_conf.GetTesterChannelAttr (channel);
#else
    return (EV_CURTP -> GetTesterChannelAttr (channel));
#endif
}

// ---------------------------------------------------------------------------
