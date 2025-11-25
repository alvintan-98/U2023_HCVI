// Container class for the dlog bifs.

#pragma once

#include "UTL_OA_LimitStruct.h"


namespace UTL
{







    

    enum SUMMARY_LOT_TYPE {
        SUMMARY_LOT,        /* Both the Sublot Summary for the current wafer 
                            or sublot and the Lot Summary for all sublots or 
                            wafers in the current lot are generated.*/
        SUMMARY_SUBLOT      /* Sublot Summary for the current wafer or sublot is generated.*/
    };
    typedef EnumS<SUMMARY_LOT_TYPE> SummaryLotTypeS;
    
    enum SUMMARY_MODE {
        SUMMARY_FINAL,      /* If the selected #SUMMARY_LOT_TYPE is #SUMMARY_SUBLOT 
                            the sublot bin counters are cleared, if the #SUMMARY_LOT_TYPE 
                            is #SUMMARY_LOT, both the sublot and lot bin counters are cleared. */
        SUMMARY_PARTIAL     /* No bin counters are cleared. */
    };
    typedef EnumS<SUMMARY_MODE> SummaryModeS;

    enum  EXPECTED_RESULT        {
            ER_PASS,       /* Expect pass */
            ER_FAIL,       /* Expect fail */
            ER_DONT_CARE   /* Don't care */
        };

    typedef EnumS <EXPECTED_RESULT>      ExpectedResultS;
    
    class UTL_DLOG
        {
        public:


            static TMResultM Functional (const PinML& Pins,
                                    const TMResultM& PatternResult,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = 0,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);


            static void Text       (const StringS& Text);


            static void DebugText       (const StringS& Text);                    


            static void Generic    (const ArrayOfBasicVar& Data);

            static TMResultM Value (const PinML& Pins,
                                    const FloatM& TestValue,
                                    const FloatM& LowLimit,
                                    const FloatM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const PinML& Pins,
                                    const FloatM1D& TestValue,
                                    const FloatM1D& LowLimit,
                                    const FloatM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,        
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM& TestValue,
                                    const ArrayOfFloatM& LowLimit,
                                    const ArrayOfFloatM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM1D& TestValue,
                                    const ArrayOfFloatM1D& LowLimit,
                                    const ArrayOfFloatM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const PinML& Pins,
                                    const UnsignedM& TestValue,
                                    const UnsignedM& LowLimit,
                                    const UnsignedM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const PinML& Pins,
                                    const UnsignedM1D& TestValue,
                                    const UnsignedM1D& LowLimit,
                                    const UnsignedM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM& TestValue,
                                    const ArrayOfUnsignedM& LowLimit,
                                    const ArrayOfUnsignedM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM1D& TestValue,
                                    const ArrayOfUnsignedM1D& LowLimit,
                                    const ArrayOfUnsignedM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const PinML& Pins,
                                    const IntM& TestValue,
                                    const IntM& LowLimit,
                                    const IntM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const PinML& Pins,
                                    const IntM1D& TestValue,
                                    const IntM1D& LowLimit,
                                    const IntM1D& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM1D& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM& TestValue,
                                    const ArrayOfIntM& LowLimit,
                                    const ArrayOfIntM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM1D& TestValue,
                                    const ArrayOfIntM1D& LowLimit,
                                    const ArrayOfIntM1D& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM1D& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const FloatM& TestValue,
                                    const FloatM& LowLimit,
                                    const FloatM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfFloatM& TestValue,
                                    const ArrayOfFloatM& LowLimit,
                                    const ArrayOfFloatM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const UnsignedM& TestValue,
                                    const UnsignedM& LowLimit,
                                    const UnsignedM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfUnsignedM& TestValue,
                                    const ArrayOfUnsignedM& LowLimit,
                                    const ArrayOfUnsignedM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const IntM& TestValue,
                                    const IntM& LowLimit,
                                    const IntM& HighLimit,
                                    const StringS& Units = UTL_VOID,
                                    const StringS& Comment = UTL_VOID,
                                    const StringS& FailBin = UTL_VOID,
                                    BoolM& ORFail = UTL_VOID,
                                    const IntS& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfIntM& TestValue,
                                    const ArrayOfIntM& LowLimit,
                                    const ArrayOfIntM& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBoolM& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
            static TMResultM Value (const ArrayOfPinML& Pins,
                                    const ArrayOfBasicVar& TestValue,
                                    const ArrayOfBasicVar& LowLimit,
                                    const ArrayOfBasicVar& HighLimit,
                                    const StringS1D& Units = UTL_VOID,
                                    const StringS1D& Comment = UTL_VOID,
                                    const StringS1D& FailBin = UTL_VOID,
                                    ArrayOfBasicVar& ORFail = UTL_VOID,
                                    const IntS1D& MinorID = UTL_VOID,
                                    const ExpectedResultS& ExpectedResult = ER_PASS,
                                    const BoolS& DLOGEnable = true);
				    

            static TMResultM AccumulateResults (TMResultM &test_result,
	                                        const TMResultM new_result);


            static UnsignedM GetNumTestsExecuted();



            static TMResultM ValueLS (const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ValueLS (const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ValueLS (const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ValueLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);


            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const PinML& Pins,
                                      const BasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      LimitStruct& Limits,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      const IntS& TestNum,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfBasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);
            static TMResultM ArrayLS (const ArrayOfPinML& Pins,
                                      const ArrayOfBasicVar& TestValue,
                                      const StringS& Name,
                                      const BoolS& DLOGEnable = true);


            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           const BoolS& DLOGEnable = true);

            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           const ExpectedResultS& ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           LimitStruct& Limits,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const IntS& TestNum,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);
            static TMResultM FunctionalLS (const TMResultM& Res,
                                           const StringS& Name,
                                           EXPECTED_RESULT ExpectedResult,
                                           const BoolS& DLOGEnable = true);




            static void CharacterizationValue (const PinML& Pins,
                                    const FloatM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const PinML& Pins,
                                    const FloatM1D& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfFloatM1D& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const PinML& Pins,
                                    const UnsignedM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const PinML& Pins,
                                    const UnsignedM1D& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfUnsignedM1D& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const PinML& Pins,
                                    const IntM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const PinML& Pins,
                                    const IntM1D& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM& Value,
                                    const StringS& ResultName);
            static void CharacterizationValue (const ArrayOfPinML& Pins,
                                    const ArrayOfIntM1D& Value,
                                    const StringS& ResultName);
	    static void CharacterizationValue (const PinML& Pins,
				    const TMResultM& Value,
				    const StringS& ResultName);				    
 



        static BoolS OutputSummary(SummaryLotTypeS LotType, SummaryModeS Mode);

        static BoolS SummaryEvent();

        static BoolS EndOfLotEvent();

        static BoolS EndOfWaferEvent();


        };
        extern UTL_DLOG DLOG; /* Instantiated class for "DLOG.*" built-in datalog functions */
}                

