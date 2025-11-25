/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TWPDLexterns.cpp                  ***/
/***                    Description: TWPDLexterns source file        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#ifndef TWPDLEXTERNS_H
#define TWPDLEXTERNS_H

extern BoolM TWPDLDataLogRealVariable(StringS name, StringS units, FloatM value, EnumS<TWDataType> TWdatatype);
extern BoolM TWPDLDataLogVariable(StringS name, IntM value, EnumS<TWDataType> TWdatatype);
extern BoolM TWPDLDataLogText(StringS name, StringM value, EnumS<TWDataType> TWdatatype);
extern BoolM TWPDLDataLogDieID(StringM LOT, IntM WAFER, IntM X, IntM Y, StringM MISC, StringM Checkbits, StringM Register, StringM FABID, StringM WAFERID, EnumS<TWDataType> TWdatatype);
extern BoolM TWPDLDataLogC035DieID(StringM LOT, IntM WAFER, IntM X, IntM Y, StringM MISC, StringM Checkbits, StringM Register, StringM FABID, StringM WAFERID, StringM DesRev, StringM TestCode, StringM MemRepair, StringM Reserved, StringM EFuseSuccess,  EnumS<TWDataType> TWdatatype);
extern BoolM TWPDLDataLogPrint();

#endif /* #ifndef TWPDLEXTERNS_H */


