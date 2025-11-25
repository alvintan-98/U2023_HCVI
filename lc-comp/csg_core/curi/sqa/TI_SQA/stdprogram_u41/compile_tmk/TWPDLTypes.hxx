 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLTypes.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 01/27/02 22:47:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLTypes.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogTypes.hxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***                                                                 ***/
/***********************************************************************/

enum TWDataType { TWMinimumData = 0,
                  TWNominalData = 1,
                  TWExtendedData = 2,
                  TWExhaustiveData = 3, 
                  lastTWDataType
}; // enum TWDataType


enum evLogCols {
    evLogDataName,
    evLogDataValue,
    evLogDataUnits,
    evLogDataTWDataType
};


