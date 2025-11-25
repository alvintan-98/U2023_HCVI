/* ------------------------------------------------------------- */
/* 	neu_class.h */
/* 	head file, data structure definition */
/*  */
/* ------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* #define DEBUG */
/*data structure definition */
/* the cell coordinate */
struct CellCoord {
    int Row;
    int Column;
    void Set (int row, int col) {
	Row = row;
	Column = col;
    }
};

/* the region coordinate */
struct RegionCoord {
    int Top;
    int Left;
    int Bottom;
    int Right;
};

/* the repair definition */
struct Repair {
    int Handle;
    CellCoord Placement;
};

/* the SubRegion definition */
struct SubRegion {
    RegionCoord Area;
    int RowModulo;
    int ColModulo;
};

/* the Spare definition */
struct Spare {
    int Handle;			       /* the handle of the spare */
    int NumberSpares;
    int VSize;			       /* the vertical size of the spare */
    int HSize;			       /* the horizon  size of the spare */
    RegionCoord RepairArea;
};

/* the Region Configuration */
struct RegionConfig {
    int VSize;
    int HSize;
    int NumSubs;
    SubRegion *Subs;		       /* the list of subregions */
    int NumSpareRows;
    Spare *SpareRows;		       /* the list of spare rows */
    int NumSpareCols;
    Spare *SpareCols;		       /* the list of spare columns */
};

/* SubRegionHVList is used for checking the validity of subregion*/
struct SubRegionHVNum {
    int SubRegionHNum;		       /* the number of subregions along horizon line */
    int *SubRegionHNumList;	       /* the list of subregion horizon number */
    int SubRegionVNum;		       /* the number of subregions along vertical line */
    int *SubRegionVNumList;	       /* the list of subregion vertical number */
};

/*SubRegionList is used for searching  the reapir handle */
/*from the fail position, can easily find the spares which can repair this subregion*/
struct SubRegionList {
    int ShareSpareRowsNum;
    int *ShareSpareRowsPtr;	       /* the list of Share spare rows that can repair this
				          subregion  */
    int ShareSpareColsNum;
    int *ShareSpareColsPtr;	       /* the list of Share spare columns that can repair this
				          subregion */
    int LocalSpareRowsNum;
    int *LocalSpareRowsPtr;	       /* the list of Local spare rows that can repair this
				          subregion  */
    int LocalSpareColsNum;
    int *LocalSpareColsPtr;	       /* the list of Local spare columns that can repair this
				          subregion */
};

/*RepairIfo is used for storing the infomation of the spares */
struct RepairInfo {
    Spare *sp;			       /* pointer to the spare used in the repair */
    Repair rp;			       /* repair */
};

/*Solution definition is used for calculating the solution*/
struct Solution {
    RepairInfo *ri;		       /* the record of repair list */
    Solution *Next;		       /* pointer to the next solution */
};

/*Local Solution definition is used for calculating the local solution*/
struct LocalSolution {
    CellCoord *Fails;		       /* the fails has not been repaired */
    int *RowRepairs;		       /* record the fails repaired by rows */
    int RowRepairsNum;
    int *ColRepairs;		       /* record the fails repaired by rows */
    int ColRepairsNum;
    RepairInfo *ri;		       /* the record of repair list */
    int nrr;
    int nrc;
    int FailsNum;
    int ValidFlag;		       /* inicate if this is valid */
    LocalSolution *Next;	       /* pointer to the next solution */
    int NAllocFails;
};

/*ShareFailsInfo definition is used for recording the share Fails Info*/
struct ShareFailsInfo {
    CellCoord *Fails;		       /* the fails has not been repaired */
    int FailsNum;		       /* number of fails in this subregion */
    int FailsRowNum;		       /* FailsMustbeRepairbyRowNum */
    int *RowRepairs;
    int FailsColNum;		       /* FailsMustbeRepairbyColNum */
    int *ColRepairs;
    int *NumSpareUsing;
    int *NumSpareRowsUsing;
    int *NumSpareColsUsing;
    int *RowFlag;		       /* 1 row, 0 column  */
};

/*SubShareSolution definition is used for recording the share solution*/
struct SubShareSolution {
    RepairInfo *ri;		       /* the record of repair list */
    int SSRN;			       /* SubShare repair number */

};

/*  subregions' Ucover Requirment*/
struct UncoverRequirDef {
    CellCoord *Fails;		       /* the fails has not been repaired */
    int *RowRepairs;		       /* record the fails repaired by rows */
    int RowRepairsNum;
    int *ColRepairs;		       /* record the fails repaired by rows */
    int ColRepairsNum;
    int FailsNum;
    int ValidFlag;
};

/* a list of subregions' Ucover Requirment*/
struct UncoverRequirListDef {
    int SubUcoverRequirNum;
    UncoverRequirDef *UcoverRequir;

};

/* ///////////// */
/*LSR:Line Specified Requirment Def*/
struct LSRDef {
    int NR;			       /* must be repaired by rows */
    int NC;			       /* must be repaired by column */
    int CRow;			       /* fails choose to be repaired by the spare rows */
    int CRC;			       /* */
    int LR;			       /* */
    int LC;			       /* */
    int URI;			       /* Index of the  Uncovered requirments */
};

/* ///////////// */
/*LSR:Sorted Line Specified Requirment List Def*/
struct LSRListDef {
    int MIWR;			       /* the max Shring spare rows I want from northern subregion */
    int MIWC;			       /* the max Shring spare column I want from western subregion */
    int *MINCR;			       /* fails choose to be repaired by the spare rows */
    int *MAXCR;			       /* fails choose to be repaired by the spare rows */
    int URNum;			       /* number of Uncovered Requirment number of this subregion */
    int LSRDNum;		       /* number of Uncovered Requirment number of this subregion */
    LSRDef *LSR;		       /* */
    int NumLSRUsing;		       /* NumLocalSpareRowsUsing */
    int NumLSCUsing;		       /* NumLocalSpareColsUsing */
    int *NumSSRUsing;		       /* NumshareSpareRowsUsing */
    int *NumSSCUsing;		       /* NumshareSpareColsUsing */
    int CurLSRNum;
};

/* ------------------------------------------------------------------------ */
/*  Class OurClass   is responsible  */
/*  for initializing   and repairing the memory */
/*  */
/* ------------------------------------------------------------------------ */
class neu_DefaultRedundancy {
    private:
    /* variables definition */
    RegionConfig conf;		       /* region configuration */
    CellCoord *FailsPtr;	       /* list of fails */
    SubRegionList *SubRegionListHeadPtr;	/* for finding the spare information  */

    LocalSolution *LocalSolutionHead;

    ShareFailsInfo *ShareFailsInfoList;/* for share repairing */

    UncoverRequirListDef *UncoverRequirList;

    LSRListDef *LSRList;

    int SucceedInitLSRList;
    int SucceedInitUncoverRequirList;
    int SucceedInitLocalSolution;

    int *FailsDistribution;


    int SRC_SUM;		       /* total number of spare rows or columns */

    void Zap ();

     public:
    /* Solution *SolutionListHead;//haed of list of solution */
    /* Solution *SolutionListTail;//tail of list of solution */
     Repair * FinalRepairs, *LocalRepairs;
    int nFinalRepairs;		       /* number of total repairs */

    /* flag */
    int NoSolutionFlag;		       /* indicator of no solution */
    int InitOkFlag;		       /* indicator of success in init */

     neu_DefaultRedundancy ();
     neu_DefaultRedundancy (const neu_DefaultRedundancy &);
    ~neu_DefaultRedundancy ();

     neu_DefaultRedundancy & operator = (const neu_DefaultRedundancy &);

    /* methods Mark has defined */

/* ------------------------------------------------------------------------ */
/*  method name: reset */
/*  use:   Prepare for another memory which has the same configuration as the */
/*         previous one(reinitialize memory to zero faults) */
/* ------------------------------------------------------------------------ */
    void Reset ();
/* ------------------------------------------------------------------------ */
/* method name :	Config */
/* use:	config the given region  */
/* input:	the Region Config */
/* output:	1:  succeed in configing the region  */
/* 		   -1:  fail in configing the region */
/* ------------------------------------------------------------------------ */
    int Config (RegionConfig & conf);

/* methods I have added that are used to complete the calculation */

/* ------------------------------------------------------------------------ */
/* method name:   CreatSubRegionList */
/* use:           Creat SubRegion List so that   each item of the list  */
/*                records the spare rows or spare columns  which can repair  */
/*                the subregion */
/* input:           conf: reference of the region */
/* output:           1: succeed in CreatSubRegionList */
/* output:           -1: fail in CreatSubRegionList */
/* ------------------------------------------------------------------------	 */
    int CreatSubRegionList (RegionConfig & conf);
/* ------------------------------------------------------------------------ */
/* method name:	CheckRegionConfig */
/* use :      check the validity of the given region  */
/* input:	the Region Config */
/* output:	1: the  given region is valid */
/* 		   -1:  the  given region is invalid */
/* invalid region: the subregion overlapped or so on. */
/* ------------------------------------------------------------------------ */
    int CheckRegionConfig (RegionConfig & conf);
/* ------------------------------------------------------------------------ */
/* method name: IfNumInList */
/* use :    check if left or right or Top or Bottom num in the list */
/* input:  int *NumList: pointer to the num list */
/*         int ListLength: the length of the list */
/*         int Num: the number */
/* output 1: num is in the list */
/* output -1: num is not in the list */
/* ------------------------------------------------------------------------ */
    int IfNumInList (int *NumList, int ListLength, int Num);
/* ------------------------------------------------------------------------ */
/* method name: SortNumInList */
/* use :     sort the list as inscend */
/* input:  *NumList, Length of the list */
/* ------------------------------------------------------------------------ */
    void SortNumInList (int *NumList, int ListLength);
/* ------------------------------------------------------------------------ */
/* method name:	CheckValidityOfSpares */
/* use:        check the validity of spare rows and spare columns */
/* input:	the Region Config */
/* output:	1: the  given spares is valid */
/* 		   -1:  the  given spares is invalid */
/* invalid spares: the subregions can be repaired by one spare have */
/* 				  different rowmodulo or colmodulo */
/* ------------------------------------------------------------------------ */
    int CheckValidityOfSpares (RegionConfig & conf);
/* ------------------------------------------------------------------------ */
/* method name:  CompareRegion */
/* use:          Compare two Regions */
/* input:           RegionCord1: region1 */
/* 				   RegionCord2: region2 */
/* output:           1: first region is the same as or in the second region */
/* output:           -1: two region have no relation  */
/* ------------------------------------------------------------------------ */
    int CompareRegion (RegionCoord RegionCoord1, RegionCoord RegionCoord2);







/* ------------------------------------------------------------------------ */
/* method name: GetNorthSubNum */
/* ------------------------------------------------------------------------ */
    int GetNorthSubNum (int SubRegionNum);

/* ------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------ */
/* method name:  DelLSRList() */
/* use:			delete the LSRList */
/* output        1: succeed */
/* 				-1: fail */
/* ------------------------------------------------------------------------  */
    int DelLSRList ();
/* ------------------------------------------------------------------------ */
/* method name:  DelLSRList() */
/* use:			delete the UncoverRequirList */
/* output        1: succeed */
/* 				-1: fail */
/* ------------------------------------------------------------------------  */
    int DelUncoverRequirList ();
/* ------------------------------------------------------------------------ */
/* method name:  DelLSRList() */
/* use:			delete the LocalSolution list */
/* output        1: succeed */
/* 				-1: fail */
/* ------------------------------------------------------------------------  */
    void DelLocalSolution ();

};
