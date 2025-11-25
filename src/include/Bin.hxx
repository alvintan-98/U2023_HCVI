//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: Bin.hxx
// Created: Oct 13, 1994
// Description: This is the header file of the Bin object. Please refer
// to the flow document in $ms/doc/tech for more detail description.
//

#ifndef BIN_HXX
#define BIN_HXX

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#define EVb_BIN_RESULT_EXPR "ExecResult"
#define EVb_BIN_COUNT_EXPR  "Count"
#define EVb_BIN_FCOUNT_EXPR "FinalCount"
#define EVb_BIN_TCOUNT_EXPR "TotalCount"
#define EVb_BIN_TFCOUNT_EXPR    "FinalTotalCount"


#define EVb_BIN_COUNT_ILQA_EXPR  "ILQACount"
#define EVb_BIN_FCOUNT_ILQA_EXPR "ILQAFinalCount"
#define EVb_BIN_TCOUNT_ILQA_EXPR "ILQATotalCount"
#define EVb_BIN_TFCOUNT_ILQA_EXPR    "ILQAFinalTotalCount"

#define EVB_NullBin	-1

class IPC_MSG;

/***************************************************************************
                  class EVO_Bin
                  source code: $ms/4gl/class/Bin/Bin.cxx
 ***************************************************************************/

class EVO_Bin : public BaseSymbol
// The EVO_Bin is used to replace the EV_SoftBin defines in the TestProgram
// because bin should be an enVision object which is executed from a standard
// flownode. The data members and functions in this class are almost same as the
// EV_SoftBin class but this class is derived from BaseSymbol, and SoftBinNumber
// and BinName are not defined in this class because enVision object name can be
// used to replace both data members.
{
  public:
    static const char *NullBinName;
    EVO_Bin(const char* name = NULL);
    EVO_Bin(const EVO_Bin& bin);
    ~EVO_Bin();

      void PutHWBinAll( int number ); // ERT117021, this will search thru all
                                      // binmap and assign all hw bin to this
                                      // number if it was EVB_NullBin before
    void PutHWBin(int number);
    int GetHWBin() const;

    void SetBinType (evb_bin_type type);
    evb_bin_type GetBinType() const;

    void PutMaxCount(int max);
    int GetMaxCount() const;

    // SetCount is for unit testing only!
    void SetCount(int value);

    int GetCount() const;
    void ResetCounts();

    void ResetFinalCounts();
    int GetFinalCount (boolean Update, ev_SiteNumber site = ev_AllSites) const;

    void IncPerSiteCount(ev_SiteNumber site = 1);
    int GetPerSiteCount(ev_SiteNumber site = 1) const;
    void DecPerSiteCount(ev_SiteNumber site = ev_AllSites);
    void ResetLastSerialCount();


    int GetPerSiteCombinedCount(ev_SiteNumber site) const
    {
        return CombinedCountPerSite.GetIntValue(site);
    }
    int GetCombinedCount() const
    {
        return CombinedCount;
    }

    void IncrementCombinedCount() { ++CombinedCount; }
    void IncrementPerSiteCombinedCount(ev_SiteNumber site)
    {
        CombinedCountPerSite.Jam ((double) (CombinedCountPerSite.GetIntValue (site) + 1), site);
    }


    void SetOverFlow(boolean overflow);
    boolean GetOverFlow() const;

    void PutXColor( const char* color );
    const char* GetXColor() const;

    void PutXColorMapIndex(int index);
    int GetXColorMapIndex() const;

    void PutSoftBinNumber (int bin_num);
    int GetSoftBinNumber () const;

    Expr* GetExecResultExpr();

    void SetEditable(bool enable);
    bool GetEditable() const;
    void UpdateBin(EVO_Flow *flow, EVO_Bin *prevBin, EVO_Bin *prevNullHWBin, ev_SiteNumber site);

    void DestroyBin();

    static void ClearLinkToHWBins ();	/* Used by EVO_BinMap to clear before installing itself */

    static boolean GetAdjustBinCounts();
    static void SetAdjustBinCounts(boolean flag);
    void ArtTest();
    
    boolean ExecuteSites (const ev_SiteInfo &);

    friend class EVO_BinMap;

  private:
    int HardwareBin;
    evb_bin_type BinType;
    int MaxCount;
    boolean CheckOverFlow;
    
    struct CountsType
    {
        CountsType(EVO_Bin &, bool ILQA);
        Expr TotalCount;
        // Mutable final counts are set during the GetFinalCount call, which is const.
        mutable Expr FinalTotalCount;       /* Accumulated count values up to the last summary point */
        Expr Count;
        mutable Expr FinalCount;            /* Accumulated count values up to the last summary point */
        // Modified by GetFinalCount which is const
        mutable bool FinalCountDirty;
    };
    CountsType ProductionCounts, ILQACounts;
    int CombinedCount;
    Expr CombinedCountPerSite;

    CountsType & Counts()
    {
        if (IsILQARunning)
            return ILQACounts;
        return ProductionCounts;
    }
    const CountsType & Counts() const
    {
        if (IsILQARunning)
            return ILQACounts;
        return ProductionCounts;
    }

    sm_chrptr xColor;
    int XColorIndex;
    Expr ExecResultExpr;
    int SoftBinNumber;
    int LastSerialNum[ev_MaxSite + 1];
    unsigned int LastSerialCount[ev_MaxSite + 1];
    bool Editable;  // false if system created NUllBin object

    static boolean AdjustBinCounts;     // FALSE if we're not executing the
                                        // entire active flow.

    boolean Execute__vtl ();

    void DebugDump__vtl (FILE* file = stderr, unsigned int indent = 0, const char* select = NULL) const;
    EVO_Bin& operator=(const EVO_Bin &); // Do not use (not implemented).

    void InstallHWBin (int BinNum);

    /* Use to sumbit a string to SharedStringTable and return back a sharedstring. */
    // moved this here from EVO_Bin.cxx for the gcc port -Brune 4/2004
    const SharedString *GetSharedString (const char *string);

};


/* ***************************************************************************** */

/***************************************************************************
                  class EVO_BinMap
                  source code: $ms/4gl/class/Bin/BinMap.cxx
 ***************************************************************************/
/* The EVO_BinMap is used to replace the EV_HardBin defines in the TestProgram
   object. */

class EVO_BinMap : public BaseSymbol
{
    public:
    	EVO_BinMap (const char* name = NULL);
    	EVO_BinMap (const EVO_BinMap& bin);
    	~EVO_BinMap ();

      void AddHWBinOnlyWhenNull( const EVO_Bin& bin, int number );

	void AddHWBin (const EVO_Bin &Bin, int BinNum = EVB_NullBin);	/* EVB_NullBin is used to clear bin number */
 	void RemoveHWBin (const EVO_Bin &Bin);
	int GetHWBin (const EVO_Bin &Bin) const;

      int GetNumBins() const{ return SoftBins.LargestDefined() + 1; }

	EVO_Bin *GetBin (int index) const;
	void InstallBinMap () const;		/* Used to connect the HWBins to the SWBins */
	void ArtTest();
    private:
	IntArray BinNumbers;
	EVO_BinArray SoftBins;

    void DebugDump__vtl (FILE* file = stderr, unsigned int indent = 0, const char* select = NULL) const;
    void SetChange__vtl (const EVO_Status &stat);
    void SetAncChange__vtl (BaseStatusObj *descendent, const EVO_Status &des_status, EVO_StatusData *des_data);
    EVO_BinMap& operator=(const EVO_BinMap &); 		/* Do not use (not implemented).  */

      void RemoveHWBin( int the_index );

        // moved this here from BinMap.cxx for the gcc port -Brune 4/2004
	const SharedString* GetSharedString (const char* string);

};

#endif
