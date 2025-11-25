#include"neu_Redundancy.hxx"
/* ------------------------------------------------------------------------ */
/* method: construction */
/* ------------------------------------------------------------------------ */
neu_DefaultRedundancy::
neu_DefaultRedundancy () : 
	FailsPtr (NULL), 
	SubRegionListHeadPtr (NULL),
	LocalSolutionHead (NULL),
	ShareFailsInfoList (NULL),
	UncoverRequirList (NULL),
	LSRList (NULL),
	SucceedInitLSRList (0),
	SucceedInitUncoverRequirList (0),
	SucceedInitLocalSolution (0),
	FailsDistribution (NULL),
	SRC_SUM (0),
	FinalRepairs (NULL),
	LocalRepairs (NULL),
	nFinalRepairs (0),
	NoSolutionFlag (0),
	InitOkFlag (0)
{
    conf.VSize = 0;
    conf.HSize = 0;
    conf.NumSubs = 0;
    conf.NumSpareRows = 0;
    conf.NumSpareCols = 0;
    conf.Subs = NULL;
    conf.SpareRows = NULL;
    conf.SpareCols = NULL;
}

/* ------------------------------------------------------------------------ */
/*  method:  destruction */
/* ------------------------------------------------------------------------ */
neu_DefaultRedundancy::
~neu_DefaultRedundancy ()
{
    Zap ();
}

void neu_DefaultRedundancy::
Zap ()
{
    Reset ();
    if (FailsPtr != NULL) {
	delete FailsPtr;
	FailsPtr = NULL;
    }
    if (SubRegionListHeadPtr != NULL) {
    	for (int ii = 0; ii < conf.NumSubs; ii++) {
	    delete[] SubRegionListHeadPtr[ii].ShareSpareRowsPtr;	/* del the SubRegionList */
	    delete[] SubRegionListHeadPtr[ii].ShareSpareColsPtr;
	    delete[] SubRegionListHeadPtr[ii].LocalSpareRowsPtr;	/* del the SubRegionList */
	    delete[] SubRegionListHeadPtr[ii].LocalSpareColsPtr;
    	}
	delete SubRegionListHeadPtr;
	SubRegionListHeadPtr = NULL;
    }
    if (LocalSolutionHead != NULL) {
	delete LocalSolutionHead;
    	LocalSolutionHead  = NULL;
    }
    if (ShareFailsInfoList != NULL) {
	delete ShareFailsInfoList;
	ShareFailsInfoList = NULL;
    }
    if (UncoverRequirList != NULL) {
	delete UncoverRequirList;
	UncoverRequirList = NULL;
    }
    if (LSRList != NULL) {
	delete LSRList;
	LSRList = NULL;
    }
    SucceedInitLSRList  = 0;
    SucceedInitUncoverRequirList = 0;
    SucceedInitLocalSolution = 0;
    if (FailsDistribution != NULL) {
	delete FailsDistribution;
	FailsDistribution = NULL;
    }
    SRC_SUM = 0;
    if (FinalRepairs != NULL) {
	delete FinalRepairs;
	FinalRepairs = NULL;
    }
    if (LocalRepairs != NULL) {
	delete LocalRepairs;
	LocalRepairs = NULL;
    }
    nFinalRepairs = 0;
    NoSolutionFlag = 0;
    InitOkFlag = 0;
    conf.VSize = 0;
    conf.HSize = 0;
    conf.NumSubs = 0;
    conf.NumSpareRows = 0;
    conf.NumSpareCols = 0;
    if (conf.Subs != NULL) {
	delete conf.Subs;
	conf.Subs = NULL;
    }
    if (conf.SpareRows != NULL) {
	delete conf.SpareRows;
	conf.SpareRows = NULL;
    }
    if (conf.SpareCols != NULL) {
	delete conf.SpareCols;
	conf.SpareCols = NULL;
    }
}

/* ------------------------------------------------------------------------ */
/* method name :	Config */
/* use:	config the given region  */
/* input:	the Region Config */
/* output:	1:  succeed in configing the region  */
/* 		   -1:  fail in configing the region */
/* ------------------------------------------------------------------------ */
int neu_DefaultRedundancy::
Config (RegionConfig & conf1)
{
    Zap ();
    int i = 0;
    int SR_SUM=0;			       /* total spare rows */
    int SC_SUM = 0;			       /* total spare columns */
    conf.VSize = conf1.VSize;
    conf.HSize = conf1.HSize;
    conf.NumSubs = conf1.NumSubs;
    conf.Subs = new SubRegion[conf.NumSubs + 1];		/* Insure that zero NumSubs is legal new */
    FailsDistribution = new int[conf.NumSubs + 1];
    for (i = 0; i < conf.NumSubs; i++) {

	conf.Subs[i].Area.Top = conf1.Subs[i].Area.Top;
	conf.Subs[i].Area.Left = conf1.Subs[i].Area.Left;
	conf.Subs[i].Area.Bottom = conf1.Subs[i].Area.Bottom;
	conf.Subs[i].Area.Right = conf1.Subs[i].Area.Right;
	conf.Subs[i].RowModulo = conf1.Subs[i].RowModulo;
	conf.Subs[i].ColModulo = conf1.Subs[i].ColModulo;
    }
    conf.NumSpareRows = conf1.NumSpareRows;
    conf.SpareRows = new Spare[conf.NumSpareRows + 1];
    for (i = 0; i < conf.NumSpareRows; i++) {

	conf.SpareRows[i].Handle = conf1.SpareRows[i].Handle;
	conf.SpareRows[i].NumberSpares = conf1.SpareRows[i].NumberSpares;
	conf.SpareRows[i].VSize = conf1.SpareRows[i].VSize;
	conf.SpareRows[i].HSize = conf1.SpareRows[i].HSize;
	conf.SpareRows[i].RepairArea.Top = conf1.SpareRows[i].RepairArea.Top;
	conf.SpareRows[i].RepairArea.Left = conf1.SpareRows[i].RepairArea.Left;
	conf.SpareRows[i].RepairArea.Bottom = conf1.SpareRows[i].RepairArea.Bottom;
	conf.SpareRows[i].RepairArea.Right = conf1.SpareRows[i].RepairArea.Right;
    }
    conf.NumSpareCols = conf1.NumSpareCols;
    conf.SpareCols = new Spare[conf.NumSpareCols + 1];
    for (i = 0; i < conf.NumSpareCols; i++) {

	conf.SpareCols[i].Handle = conf1.SpareCols[i].Handle;
	conf.SpareCols[i].NumberSpares = conf1.SpareCols[i].NumberSpares;
	conf.SpareCols[i].VSize = conf1.SpareCols[i].VSize;
	conf.SpareCols[i].HSize = conf1.SpareCols[i].HSize;
	conf.SpareCols[i].RepairArea.Top = conf1.SpareCols[i].RepairArea.Top;
	conf.SpareCols[i].RepairArea.Left = conf1.SpareCols[i].RepairArea.Left;
	conf.SpareCols[i].RepairArea.Bottom = conf1.SpareCols[i].RepairArea.Bottom;
	conf.SpareCols[i].RepairArea.Right = conf1.SpareCols[i].RepairArea.Right;
    }
    if (CheckRegionConfig (conf) == -1) {	/* check the configuration of the subregions */

#ifdef OLD_DEBUG
	cout << "Region config is invalid" << endl;
#endif

	return -1;
    }
    if (CheckValidityOfSpares (conf) == -1) {	/* Check the Validity Of Spares */

#ifdef  OLD_DEBUG
	cout << "Spare of the given Region  is invalid" << endl;
#endif

	return -1;
    }
    SR_SUM = 0;
    for (i = 0; i < conf.NumSpareRows; i++)	/* get the number of spare rows */
	SR_SUM = SR_SUM + conf.SpareRows[i].NumberSpares;
    SC_SUM = 0;
    for (i = 0; i < conf.NumSpareCols; i++)	/* get the number of spare columns */
	SC_SUM = SC_SUM + conf.SpareCols[i].NumberSpares;
    SRC_SUM = SR_SUM + SC_SUM;	       /* get the number of spare rows plus spare columns */
    if (CreatSubRegionList (conf) == -1)	/* creat the SubRegionList */
	return -1;

#ifdef  OLD_DEBUG
    cout << "config has been excuted!!" << endl;
#endif

    /* set the flasgs */
    InitOkFlag = 1;
    NoSolutionFlag = 0;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* method name: IfNumInList */
/* use :    check if left or right or Top or Bottom num in the list */
/* input:  int *NumList: pointer to the num list */
/*         int ListLength: the length of the list */
/*         int Num: the number */
/* output 1: num is in the list */
/* output -1: num is not in the list */
/* ------------------------------------------------------------------------ */
int neu_DefaultRedundancy::
IfNumInList (int *NumList, int ListLength, int Num)
{
    int i = 0;
    for (i = 0; i < ListLength; i++)
	if (NumList[i] == Num)
	    return 1;
    return -1;
}

/* ------------------------------------------------------------------------ */
/* method name: SortNumInList */
/* use :     sort the list as inscend */
/* input:  *NumList, Length of the list */
/* ------------------------------------------------------------------------ */
void neu_DefaultRedundancy::
SortNumInList (int *NumList, int ListLength)
{
    int i=0, j=0;
    int TempNum = 0;
    /* sort the list as ascend */
    for (i = 0; i < ListLength - 1; i++)
	for (j = 0; j < ListLength - i - 1; j++)
	    if (NumList[j] > NumList[j + 1]) {
		TempNum = NumList[j];
		NumList[j] = NumList[j + 1];
		NumList[j + 1] = TempNum;
	    }

    return;
}

/* ------------------------------------------------------------------------ */
/* method name:	CheckRegionConfig */
/* use :      check the validity of the given region  */
/* input:	the Region Config */
/* output:	1: the  given region is valid */
/* 		   -1:  the  given region is invalid */
/* invalid region: the subregion overlapped or so on. */
/* ------------------------------------------------------------------------ */
int neu_DefaultRedundancy::
CheckRegionConfig (RegionConfig & iconf)
{
    int i = 0, j = 0, m = 0;
    int SUM = 0;			       /* the number of the subregions' left and right or top and
				          bottom */

    SubRegionHVNum *SubRegionHVNumLPtr;/* for checking the validity of the given region */
    SubRegionHVNumLPtr = new SubRegionHVNum;
    SUM = 2 * iconf.NumSubs;

    /* init the SubRegionHVNumList */
    SubRegionHVNumLPtr -> SubRegionHNum = 0;
    SubRegionHVNumLPtr -> SubRegionHNumList = new int[SUM];
    SubRegionHVNumLPtr -> SubRegionVNum = 0;
    SubRegionHVNumLPtr -> SubRegionVNumList = new int[SUM];
    for (i = 0; i < (SUM); i++) {
	SubRegionHVNumLPtr -> SubRegionHNumList[i] = -1;
	SubRegionHVNumLPtr -> SubRegionVNumList[i] = -1;
    }
/* check if the subregion's configuration */
    for (i = 0; i < iconf.NumSubs; i++) {
	if ((iconf.Subs[i].Area.Left >= iconf.Subs[i].Area.Right) || (iconf.Subs[i].Area.Top >= iconf.Subs[i].Area.Bottom)) {
	    delete[] SubRegionHVNumLPtr -> SubRegionHNumList;
	    delete[] SubRegionHVNumLPtr -> SubRegionVNumList;
	    delete SubRegionHVNumLPtr;
	    return -1;		       /* if left>=right or Top>=bottom, it is invalid */
	}
	else {
	    /* insert the the number of subregion's left to the list */
	    if (IfNumInList (SubRegionHVNumLPtr -> SubRegionHNumList, SubRegionHVNumLPtr -> SubRegionHNum, iconf.Subs[i].Area.Left) == -1) {
		SubRegionHVNumLPtr -> SubRegionHNumList[SubRegionHVNumLPtr -> SubRegionHNum] = iconf.Subs[i].Area.Left;
		SubRegionHVNumLPtr -> SubRegionHNum++;
	    }
	    /* insert the the number of subregion's right to the list */
	    if (IfNumInList (SubRegionHVNumLPtr -> SubRegionHNumList, SubRegionHVNumLPtr -> SubRegionHNum, iconf.Subs[i].Area.Right) == -1) {
		SubRegionHVNumLPtr -> SubRegionHNumList[SubRegionHVNumLPtr -> SubRegionHNum] = iconf.Subs[i].Area.Right;
		SubRegionHVNumLPtr -> SubRegionHNum++;
	    }
	    /* insert the the number of subregion's Top to the list */
	    if (IfNumInList (SubRegionHVNumLPtr -> SubRegionVNumList, SubRegionHVNumLPtr -> SubRegionVNum, iconf.Subs[i].Area.Top) == -1) {
		SubRegionHVNumLPtr -> SubRegionVNumList[SubRegionHVNumLPtr -> SubRegionVNum] = iconf.Subs[i].Area.Top;
		SubRegionHVNumLPtr -> SubRegionVNum++;
	    }
	    /* insert the the number of subregion's Bottom to the list */
	    if (IfNumInList (SubRegionHVNumLPtr -> SubRegionVNumList, SubRegionHVNumLPtr -> SubRegionVNum, iconf.Subs[i].Area.Bottom) == -1) {
		SubRegionHVNumLPtr -> SubRegionVNumList[SubRegionHVNumLPtr -> SubRegionVNum] = iconf.Subs[i].Area.Bottom;
		SubRegionHVNumLPtr -> SubRegionVNum++;
	    }
	}
    }
    SortNumInList (SubRegionHVNumLPtr -> SubRegionHNumList, SubRegionHVNumLPtr -> SubRegionHNum);
    /* sort the left and right of all the subregions in ascend , then in the SubRegionHNumList,  */
    /* if there is no overlap, the subregion's right is the next number of its left */
    SortNumInList (SubRegionHVNumLPtr -> SubRegionVNumList, SubRegionHVNumLPtr -> SubRegionVNum);
    /* sort the Top and Bottom of all the subregions in ascend , then in the SubRegionVNumList,  */
    /* if there is no overlap, the subregion's Bottom is the next number of its Top */

    /* check the validity of region from SubRegionHVNumList */
    for (i = 0; i < iconf.NumSubs; i++) {
	for (j = 0; j < SubRegionHVNumLPtr -> SubRegionHNum; j++) {
	    if (SubRegionHVNumLPtr -> SubRegionHNumList[j] == iconf.Subs[i].Area.Left)
		break;		       /* j is the pos that the subregion'left is in the
				          SubRegionHNumList */
	}
	for (m = 0; m < SubRegionHVNumLPtr -> SubRegionHNum; m++) {
	    if (SubRegionHVNumLPtr -> SubRegionHNumList[m] == iconf.Subs[i].Area.Right)
		break;		       /* m is the pos that the subregion'right is in the
				          SubRegionHNumList */
	}
	if ((m - j) != 1) {	       /* if the (m-j)!=1. means there is overlap */
	    delete[] SubRegionHVNumLPtr -> SubRegionHNumList;
	    delete[] SubRegionHVNumLPtr -> SubRegionVNumList;
	    delete SubRegionHVNumLPtr;
	    return -1;
	}
	else {
	    for (j = 0; j < SubRegionHVNumLPtr -> SubRegionVNum; j++) {
		if (SubRegionHVNumLPtr -> SubRegionVNumList[j] == iconf.Subs[i].Area.Top)
		    break;	       /* j is the pos that the subregion'top is in the
				          SubRegionVNumList */
	    }
	    for (m = 0; m < SubRegionHVNumLPtr -> SubRegionHNum; m++) {
		if (SubRegionHVNumLPtr -> SubRegionVNumList[m] == iconf.Subs[i].Area.Bottom)
		    break;	       /* m is the pos that the subregion'bottom is in the
				          SubRegionVNumList */
	    }
	    if ((m - j) != 1) {	       /* if the (m-j)!=1. means there is overlap */
		delete[] SubRegionHVNumLPtr -> SubRegionHNumList;
		delete[] SubRegionHVNumLPtr -> SubRegionVNumList;
		delete SubRegionHVNumLPtr;
		return -1;
	    }
	}
    }

#ifdef  OLD_DEBUG
    cout << "CheckRegionConfigOK!" << endl;
#endif

    delete[] SubRegionHVNumLPtr -> SubRegionHNumList;
    delete[] SubRegionHVNumLPtr -> SubRegionVNumList;
    delete SubRegionHVNumLPtr;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* method name:	CheckValidityOfSpares */
/* use:        check the validity of spare rows and spare columns */
/* input:	the Region Config */
/* output:	1: the  given spares is valid */
/* 		   -1:  the  given spares is invalid */
/* invalid spares: the subregions can be repaired by one spare have */
/* 				  different rowmodulo or colmodulo */
/* ------------------------------------------------------------------------ */

int neu_DefaultRedundancy::
CheckValidityOfSpares (RegionConfig & iconf)
{
    int i=0, j=0;
    int FirstRowModulo=0;
    int FirstRowModuloFlag = 1;
    int FirstColModulo=0;
    int FirstColModuloFlag = 1;
    /* check validity of spare's  Vsize and Hsize  */
    for (i = 0; i < iconf.NumSubs; i++) {
	for (j = 0; j < iconf.NumSpareRows; j++) {
	    if (iconf.SpareRows[j].HSize !=
		(iconf.SpareRows[j].RepairArea.Right - iconf.SpareRows[j].RepairArea.Left + 1))
		return -1;
	}			       /* spare's  Hsize must equal to its repairarea's right minus
				          left */
	for (j = 0; j < iconf.NumSpareCols; j++) {
	    if (iconf.SpareCols[j].VSize !=
		(iconf.SpareCols[j].RepairArea.Bottom - iconf.SpareCols[j].RepairArea.Top + 1))
		return -1;
	}			       /* spare's  Vsize must equal to its repairarea's Bottom
				          minus Top */
    }
    /* check the validity of the Rowmodule or Colmnmodule of subregion  */
    /* check the Rowmodule or Colmnmodule  is  */
    /* more than Vsize of the spare */
    for (i = 0; i < iconf.NumSpareRows; i++) {
	FirstRowModuloFlag = 1;
	for (j = 0; j < iconf.NumSubs; j++) {
	    if (CompareRegion (iconf.Subs[j].Area, iconf.SpareRows[i].RepairArea) == 1) {
		if (iconf.Subs[j].RowModulo < iconf.SpareRows[i].VSize)
		    return -1;
		/* check different subregions be covered by the same spare  */
		/* have the same Rowmodule  */
		else {
		    if (FirstRowModuloFlag == 1) {
			FirstRowModulo = iconf.Subs[j].RowModulo;
			FirstRowModuloFlag = 0;
		    }
		    else {
			if (FirstRowModulo != iconf.Subs[j].RowModulo)
			    return -1;
		    }
		}
	    }

	}
    }
/* check the Colmnmodule of subregion  is  */
    /* more than Hsize of the spare */
    for (i = 0; i < iconf.NumSpareCols; i++) {
	FirstColModuloFlag = 1;
	for (j = 0; j < iconf.NumSubs; j++) {
	    if (CompareRegion (iconf.Subs[j].Area, iconf.SpareCols[i].RepairArea) == 1) {
		if (iconf.Subs[j].ColModulo < iconf.SpareCols[i].HSize)
		    return -1;
		/* check different subregions be covered by the same spare  */
		/* have the same Colmnmodule  */
		else {
		    if (FirstColModuloFlag == 1) {
			FirstColModulo = iconf.Subs[j].ColModulo;
			FirstColModuloFlag = 0;
		    }
		    else {
			if (FirstColModulo != iconf.Subs[j].ColModulo)
			    return -1;
		    }
		}
	    }

	}
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/*  method name: reset */
/*  use:   Prepare for another memory which has the same configuration as the */
/*         previous one(reinitialize memory to zero faults) */
/* ------------------------------------------------------------------------ */
void neu_DefaultRedundancy::
Reset ()
{
    InitOkFlag = 1;		       /* reset the flags */
    NoSolutionFlag = 0;



    if (SucceedInitUncoverRequirList == 1)
	DelUncoverRequirList ();

    if (SucceedInitLSRList == 1)
	DelLSRList ();

    if (SucceedInitLocalSolution == 1)
	DelLocalSolution ();
    SucceedInitUncoverRequirList = 0;
    SucceedInitLSRList = 0;
    SucceedInitLocalSolution = 0;
}


/* ------------------------------------------------------------------------ */
/* method name:  CompareRegion */
/* use:          Compare two Regions */
/* input:           RegionCord1: region1 */
/* 				   RegionCord2: region2 */
/* output:           1: first region is the same as or in the second region */
/* output:           -1: two region have no relation  */
/* ------------------------------------------------------------------------ */
int neu_DefaultRedundancy::
CompareRegion (RegionCoord RegionCoord1, RegionCoord RegionCoord2)
{
    int r=0;
    /* compare the area of the region2 to region1 */
    if ((RegionCoord1.Top >= RegionCoord2.Top)
	&& (RegionCoord1.Bottom <= RegionCoord2.Bottom)
	&& (RegionCoord1.Left >= RegionCoord2.Left)
	&& (RegionCoord1.Right <= RegionCoord2.Right)) {
	if ((RegionCoord1.Top == RegionCoord2.Top)
	    && (RegionCoord1.Bottom == RegionCoord2.Bottom)
	    && (RegionCoord1.Left == RegionCoord2.Left)
	    && (RegionCoord1.Right == RegionCoord2.Right))
	    r = 1;
	else
	    r = 2;
    }
    else
	r = -1;
    return r;
}

/* ------------------------------------------------------------------------ */
/* method name:   CreatSubRegionList */
/* use:           Creat SubRegion List so that   each item of the list  */
/*                records the spare rows or spare columns  which can repair  */
/*                the subregion */
/* input:           conf: reference of the region */
/* output:           1: succeed in CreatSubRegionList */
/* output:           -1: fail in CreatSubRegionList */
/* ------------------------------------------------------------------------	 */
int neu_DefaultRedundancy::
CreatSubRegionList (RegionConfig & iconf)
{
    int i=0, j=0;
    SubRegionListHeadPtr = new SubRegionList[iconf.NumSubs];
    /* init the SubRegionList */
    for (i = 0; i < iconf.NumSubs; i++) {
	SubRegionListHeadPtr[i].ShareSpareRowsNum = 0;
	SubRegionListHeadPtr[i].LocalSpareRowsNum = 0;
	int nrows = (iconf.NumSpareRows > 0) ? iconf.NumSpareRows : 1;
	SubRegionListHeadPtr[i].ShareSpareRowsPtr = new int[nrows];
	SubRegionListHeadPtr[i].LocalSpareRowsPtr = new int[nrows];
	for (j = 0; j < nrows; j++) {	/* init SpareRowsPtr */
	    SubRegionListHeadPtr[i].ShareSpareRowsPtr[j] = -1;
	    SubRegionListHeadPtr[i].LocalSpareRowsPtr[j] = -1;
	}
	SubRegionListHeadPtr[i].ShareSpareColsNum = 0;
	SubRegionListHeadPtr[i].LocalSpareColsNum = 0;
	int ncols = (iconf.NumSpareCols > 0) ? iconf.NumSpareCols : 1;
	SubRegionListHeadPtr[i].ShareSpareColsPtr = new int[ncols];
	SubRegionListHeadPtr[i].LocalSpareColsPtr = new int[ncols];
	for (j = 0; j < ncols; j++) {	/* init SpareColsPtr */
	    SubRegionListHeadPtr[i].ShareSpareColsPtr[j] = -1;
	    SubRegionListHeadPtr[i].LocalSpareColsPtr[j] = -1;
	}
    }
    /* add spare handle which can repair the  SubRegion in the SubRegionList */
    for (i = 0; i < iconf.NumSubs; i++) {
	for (j = 0; j < iconf.NumSpareRows; j++) {	/* add SpareRowsHandle */
	    if (CompareRegion (iconf.Subs[i].Area, iconf.SpareRows[j].RepairArea) == 1) {
		SubRegionListHeadPtr[i].LocalSpareRowsPtr[SubRegionListHeadPtr[i].LocalSpareRowsNum] = j;
		SubRegionListHeadPtr[i].LocalSpareRowsNum++;
	    }
	    else if (CompareRegion (iconf.Subs[i].Area, iconf.SpareRows[j].RepairArea) == 2) {
		SubRegionListHeadPtr[i].ShareSpareRowsPtr[SubRegionListHeadPtr[i].ShareSpareRowsNum] = j;
		SubRegionListHeadPtr[i].ShareSpareRowsNum++;
	    }

	}
	for (j = 0; j < iconf.NumSpareCols; j++) {	/* add SpareColsHandle */
	    if (CompareRegion (iconf.Subs[i].Area, iconf.SpareCols[j].RepairArea) == 1) {
		SubRegionListHeadPtr[i].LocalSpareColsPtr[SubRegionListHeadPtr[i].LocalSpareColsNum] = j;
		SubRegionListHeadPtr[i].LocalSpareColsNum++;
	    }
	    else if (CompareRegion (iconf.Subs[i].Area, iconf.SpareCols[j].RepairArea) == 2) {
		SubRegionListHeadPtr[i].ShareSpareColsPtr[SubRegionListHeadPtr[i].ShareSpareColsNum] = j;
		SubRegionListHeadPtr[i].ShareSpareColsNum++;
	    }
	}
    }

#ifdef  OLD_DEBUG
    cout << "succeed in creat sub list!!" << endl;
#endif

    return 1;
}

















/* ------------------------------------------------------------------------  */
/* method name: CreateUncoverRequirList */
/* ------------------------------------------------------------------------  */
/*int neu_DefaultRedundancy::CreateUncoverRequirListbak(int nfails)
{
	int i,j;
	LocalSolution *p=NULL;
	int CoveredFlag=0;
	InitUcoverRequir(nfails);
	for(i=0;i<conf.NumSubs;i++)
		{
			p=&LocalSolutionHead[i];
			CopyToUcoverRequir(nfails,p,i,0);
			if((p->FailsNum>0)||(p->RowRepairsNum>0)||(p->ColRepairsNum>0))
				UncoverRequirList[i].SubUcoverRequirNum++;
			CoveredFlag=0;
			p=p->Next;
			while(p!=NULL)
			 {
				if((p->ValidFlag==1)&&((p->FailsNum>0)||(p->RowRepairsNum>0)||(p->ColRepairsNum>0)))
				{
						for(j=0;j<UncoverRequirList[i].SubUcoverRequirNum;j++)
						{
							if((UncoverRequirList[i].UcoverRequir[j].RowRepairsNum<= p->RowRepairsNum )
								&&(UncoverRequirList[i].UcoverRequir[j].ColRepairsNum<= p->ColRepairsNum)
								&&((UncoverRequirList[i].UcoverRequir[j].RowRepairsNum
								+UncoverRequirList[i].UcoverRequir[j].ColRepairsNum
								+UncoverRequirList[i].UcoverRequir[j].FailsNum)
								<= (p->RowRepairsNum+p->ColRepairsNum+p->FailsNum)))
							  CoveredFlag=1;
						}
						if(CoveredFlag==0)
							{
								CopyToUcoverRequir(nfails,p,i,UncoverRequirList[i].SubUcoverRequirNum);
								UncoverRequirList[i].SubUcoverRequirNum++;
							}

				
				}
				p=p->Next;
			}
			
		}
	return 1;
}*/






















/* ------------------------------------------------------------------------  */
/* method name:  DelLSRList() */
/* ------------------------------------------------------------------------  */
int neu_DefaultRedundancy::
DelLSRList ()
{
    int i = 0;
    for (i = 0; i < conf.NumSubs; i++) {
	delete[] LSRList[i].MINCR;
	delete[] LSRList[i].MAXCR;
	delete[] LSRList[i].NumSSRUsing;
	delete[] LSRList[i].NumSSCUsing;
	delete[] LSRList[i].LSR;

    }
    delete[] LSRList;
    LSRList = NULL;

    return 1;
}

/* ------------------------------------------------------------------------  */
/* method name: DelUcoverRequirList */
/* ------------------------------------------------------------------------  */
int neu_DefaultRedundancy::
DelUncoverRequirList ()
{
    int i=0, j=0;
    for (i = 0; i < conf.NumSubs; i++) {

	for (j = 0; j < UncoverRequirList[i].SubUcoverRequirNum; j++) {
	    delete[] UncoverRequirList[i].UcoverRequir[j].Fails;
	    delete[] UncoverRequirList[i].UcoverRequir[j].RowRepairs;
	    delete[] UncoverRequirList[i].UcoverRequir[j].ColRepairs;
	}

	delete[] UncoverRequirList[i].UcoverRequir;
    }

    delete[] UncoverRequirList;
    UncoverRequirList = NULL;

    return 1;
}

/* //////////////////////// */
void neu_DefaultRedundancy::
DelLocalSolution ()
{
    LocalSolution *p = NULL, *q = NULL;
    int i = 0;
    for (i = 0; i < conf.NumSubs; i++) {
	p = &LocalSolutionHead[i];
	q = p -> Next;
	p = q;
	while (q != NULL) {
	    p = p -> Next;
	    delete[] q -> ColRepairs;
	    delete[] q -> Fails;
	    delete[] q -> ri;
	    delete[] q -> RowRepairs;
	    q = p;
	}
	delete[] LocalSolutionHead[i].ColRepairs;
	delete LocalSolutionHead[i].Fails;
	delete LocalSolutionHead[i].ri;
	delete LocalSolutionHead[i].RowRepairs;
    }
    delete[] LocalSolutionHead;
    LocalSolutionHead = NULL;
}
