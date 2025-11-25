#ifndef __Pattern_h__
#define __Pattern_h__

#include "VectorBlock.h"
#include "ScanPatternList.h"

extern PatternExport const char DEFAULT_PATTERN_OBJ_EXT[];

class LowSpeedModeData;

class PatternExport Pattern : public Dlink
{

public:
    Pattern();

    // copy;
    Pattern(const Pattern         &pattern);

    // create;
    Pattern(const PTDI            &ptdi,
	    const ChannelMapList  &channelMapList,
	    const VectorLabelList &vectorLabelList,
	    const TimingSetList   &timingSetList,
	    const WaveTypeList    &waveTypeList,
	    const WaveFormList    &waveFormList,
        const PatternExecMode &execMode,
	    const PatternLabel    &patternLabel,
	    const VectorBlock     &vectorBlock,
	    const ScanPatternList &scanPatternList);

    Pattern(const PTDIList        &ptdiList,
	    const ChannelMapList  &channelMapList,
	    const VectorLabelList &vectorLabelList,
	    const TimingSetList   &timingSetList,
	    const WaveTypeList    &waveTypeList,
	    const WaveFormList    &waveFormList,
        const PatternExecMode &execMode,
	    const PatternLabel    &patternLabel,
	    const VectorBlock     &vectorBlock,
	    const ScanPatternList &scanPatternList);

    // parse;
    Pattern(SourceFile		  *sf,
	    const char *	   eva,
	    bool		   w,
	    MsgList		  *ml);

    // load from binary file;
    Pattern(istream               *in,
	    MsgList               *ml,
	    bool                   symbolsOnly = 0);

    ~Pattern();


private:
    void WritePreviousVector(ostream          *out, 
			     VectorInfo       *pvi, 
			     VectorExtInfo    *pvei, 
			     const ExtMicroCodeList *pxml, 
			     VectorBlock      *pvb,
			     VectorBlock      *vb,
			     unsigned int      i,
			     bool              updateLines);

public:
#ifdef TEST_Pattern
    // save to file;
    void          WriteBinary    (ostream      *out) const;


    void          WriteASCII     (ostream      *out, CommentBlock *cb = (CommentBlock *)0) const;
#endif
    //**************************************************************
    // PTDIList access;

    bool          SamePTDIList(const Pattern &p)   const;
    bool          SamePTDIList(const PTDIList &pl) const;

    bool          operator==  (const PTDIList &pl) const;
    bool          operator!=  (const PTDIList &pl) const;

    //**************************************************************
    // PTDI access;

    unsigned int FileMagic  (void)            const;
    unsigned int FileVersion(void)            const;


    bool operator==     (const PTDI   &ptdi)  const;
    bool operator!=     (const PTDI   &ptdi)  const;

    //**************************************************************
    // Channel Map List Access;
    const ChannelMap  *FindChannelMap (const char *name)   const;

    const ChannelMap  *AddChannelMap  (const ChannelMap &chmap,
				       MsgList          *ml,
				       const SourceFile *sf = (const SourceFile *)0);

    // comparision;
    bool SameChannelMapList(const ChannelMapList &channelMapList) const;

    bool operator==        (const ChannelMapList &channelMapList) const;
    bool operator!=        (const ChannelMapList &channelMapList) const;


    //**************************************************************
    // Vector Label List Access;

    unsigned int      NumVectorLabels (void)               const;
    const VectorLabel *FirstVectorLabel(void)               const;
    const VectorLabel *FindVectorLabel (const char *name)   const;

    const VectorLabel *AddVectorLabel  (const VectorLabel &label,
					MsgList           *ml,
					const SourceFile  *sf = (const SourceFile *)0);

    // comparision;
    bool SameVectorLabelList(const VectorLabelList &vll) const;

    bool operator==         (const VectorLabelList &vll) const;
    bool operator!=         (const VectorLabelList &vll) const;

    //**************************************************************
    // Timing Set List Access;


    unsigned int    NumTimingSets (void)                const;
    const TimingSet *GetAtTimingSet(unsigned int index) const;

    const TimingSet *AddTimingSet (const TimingSet &ts,
				   MsgList          *ml=(MsgList *)0,
				   const SourceFile *sf=(const SourceFile *)0,
				   const SourceLine *sl=(const SourceLine *)0);

    bool             SameTimingSetList(const TimingSetList &tsl) const;

    bool             operator==       (const TimingSetList &tsl) const;
    bool             operator!=       (const TimingSetList &tsl) const;

    //**************************************************************
    // WaveType access
    const WaveTypeList  *GetWaveTypeList(void) const { return m_waveTypeList; }

    //**************************************************************
    // WaveForm access
    const WaveFormList  *GetWaveFormList(void) const { return m_waveFormList; }

	const PinList* DspSendPins() const {return m_lsmData->GetDspSendPins();}
	const PinList* RegSendPins() const {return m_lsmData->GetRegSendPins();}
	LoopCounterMode GetLoopCounterMode() const {return m_lsmData->GetLoopCounterMode();}
    MsdPatternExecMode ExecMode(void) const {return m_execMode->GetExecMode();}

    //**************************************************************
    // Pattern Label Access;
    const PatternLabel  *GetPatternLabel  (void)                         const;

    const char          *PatternName                  (void)             const;
    unsigned int        NumPatternLabelChannelMaps   (void)             const;
    const ChannelMap    *FirstPatternLabelChannelMap  (void)             const;
    const ChannelMapList *GetPatternLabelChannelMapList(void)            const;

    // comparision;
    bool SamePatternLabel  (const PatternLabel   &pl) const;


    bool operator==        (const PatternLabel   &pl) const;
    bool operator!=        (const PatternLabel   &pl) const;

    //**************************************************************
    // VectorBlock Access;

    unsigned int NumVectors          (void)                     const;

    VectorInfo   *GetAtVectorInfo     (unsigned int  offset,
				       const VectorBlock  **vbp = (const VectorBlock **)0);

	const VectorBlock *GetVectorBlock(unsigned int offset) const;
    const VectorBlock *GetFirstVectorBlock(void) const;

    // member functions;
    // ScanPatternList access;
    unsigned int      NumScanPatterns     (void)                const;
    unsigned int      NumTotalScanVectors (void)                const;

    bool  SameScanPatternList   (const ScanPatternList &spl) const;

    bool  operator==            (const ScanPatternList &spl) const;
    bool  operator!=            (const ScanPatternList &spl) const;

    void               UpdatePatternInfo(void);
protected:

    void               UpdatePatternInfo(PatternInfo *pi) const;
    void UpdateLowSpeedModeData(MsgList *ml);

public:

    // comparision;
    bool SamePattern            (const Pattern &pattern) const;
    bool     SamePTDI           (const PTDI    &ptdi)    const;

    bool     SameChannelMapList (const Pattern &pattern) const;
    bool     SameVectorLabelList(const Pattern &pattern) const;
    bool     SamePatternLabel   (const Pattern &pattern) const;
    bool     SameVectorBlock    (const Pattern &pattern) const;
    bool     SameScanPatternList(const Pattern &pattern) const;
    bool     SameExecMode       (const Pattern &pattern) const
        {return m_execMode->SameExecMode(pattern.ExecMode());}

    bool operator==             (const Pattern &pattern) const;
    bool operator!=             (const Pattern &pattern) const;

    void ValidateVectorBlocks   (MsgList *ml, const char* fileName = (const char*) 0);
    void ValidatePatternSize   (MsgList *ml);
    void ValidateLocalLabels   (SourceFile* sf, MsgList *ml);

    // Insert vector block for background execution in CPM for DPM block on FX1 digital
protected:

    const Pattern &operator=(const Pattern &pattern);

private:

    const PatternHeader *GetPatternHeader(void) const;

    void Init(void) 
	{ 
	    m_ptdiList        = (PTDIList        *)0;
	    m_ptdi            = (PTDI            *)0;
	    m_patternInfo     = (PatternInfo     *)0;
	    m_channelMapList  = (ChannelMapList  *)0;
	    m_vectorLabelList = (VectorLabelList *)0;
	    m_timingSetList   = (TimingSetList   *)0;
	    m_waveTypeList    = (WaveTypeList    *)0;
	    m_waveFormList    = (WaveFormList    *)0;
	    m_patternLabel    = (PatternLabel    *)0;
	    m_vectorBlock     = (VectorBlock     *)0;
	    m_scanPatternList = (ScanPatternList *)0;
        m_execMode = (PatternExecMode *) 0;
		m_lsmData = (LowSpeedModeData *) 0;
	}

    void Blank(void);

    PatternHeader         m_patternHeader;

    PTDIList            * m_ptdiList;
    PTDI                * m_ptdi;
    PatternInfo         * m_patternInfo;
    ChannelMapList      * m_channelMapList;
    VectorLabelList     * m_vectorLabelList;
    TimingSetList       * m_timingSetList;
    WaveTypeList        * m_waveTypeList;
    WaveFormList        * m_waveFormList;
    PatternLabel        * m_patternLabel;
    VectorBlock         * m_vectorBlock;
    ScanPatternList     * m_scanPatternList;
    PatternExecMode *m_execMode;
	LowSpeedModeData *m_lsmData;
};

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
