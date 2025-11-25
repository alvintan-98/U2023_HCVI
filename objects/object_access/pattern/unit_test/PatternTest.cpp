////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTXC Corporation  2007-2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  PatternTest.cpp
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation, shunter_UTL_115048
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// IMPORT -- MORE ENVISION LIBRARIES *******************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <RunTimeData.hxx>
#include <TIPattern.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

// TESTINT IMPLEMENTATION ******************************************************

// ***************************************************************************** 

TEST(Pattern)
{
    Pattern patA = "MPatA";
    CHECK( patA.Valid() );

    EVO_TIPattern *mpat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA", EV_TI_PATTERN);
    CHECK(mpat != NULL);
    PatternLV* generic_patlv = mpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);



    Pattern patB = Pattern::Find("MPatB");
    CHECK( patB.Valid() );

    EVO_TIPattern *mpatb = (EVO_TIPattern*) TR_FindSymbol ( "MPatB", EV_TI_PATTERN);
    CHECK(mpatb != NULL);
    PatternLV* generic_patlvb = mpatb->GetGenericPatternLVI(0);
    CHECK(generic_patlvb != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlvb->SetTranslationState(LV_TranslationNeeded);


    CHECK_EQUAL( 0, patA.GetIdentifier() );
    CHECK_EQUAL( 1, patB.GetIdentifier() );

    CHECK_EQUAL( PinML("AllPins"), patA.GetPatternPins() );
    CHECK_EQUAL( PinML("AllPins"), patB.GetPatternPins() );

    CHECK_EQUAL( "__DFSEG____MPatA_PinList__sh", patA.GetSubsetPinsName(0) );
    CHECK_EQUAL( StringS(""),                    patA.GetUSeqPinsName(0) );

    CHECK_EQUAL( "__DFSEG____MPatB_DefSubsetPins__sh", patB.GetSubsetPinsName(0) );
    CHECK_EQUAL( StringS(""),                    patB.GetUSeqPinsName(0) );

    CHECK_EQUAL( PATTERN_LOGIC, patA.GetPatternType() );
    CHECK_EQUAL( PATTERN_LOGIC, patB.GetPatternType() );

    CHECK_EQUAL( "LTXC_MSDMap", patA.GetAliasMap() );
    CHECK_EQUAL( "LTXC_MSDMap", patA.GetAliasMap("AllOuts") );
    CHECK_EQUAL( "", patA.GetAliasMap("AllIns") );
    
    CHECK_EQUAL( 40, patA.GetNumberOfVectors() );
    CHECK_EQUAL( 39, patB.GetNumberOfVectors() );
}

TEST(PatternVectorInfo)
{
    Pattern patA( "MPatA" );

    EVO_TIPattern *mpat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA", EV_TI_PATTERN);
    CHECK(mpat != NULL);
    PatternLV* generic_patlv = mpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);

    Pattern patB = Pattern::Find("MPatB");
    CHECK( patB.Valid() );

    PatternVectorInfo vInfo;
    
    PatternVectorTypeS patternVectorParallel = PATTERN_VECTOR_PARALLEL; 

    vInfo = patA.GetVectorInfo(0);
    CHECK_EQUAL( StringS("first_vector_label_a"),             vInfo.Label );
    CHECK_EQUAL( StringS("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"), vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS(""),                                 vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),     vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );


    vInfo = patB.GetVectorInfo(0);
    CHECK_EQUAL( StringS("first_vector_label_b"),             vInfo.Label );
    CHECK_EQUAL( StringS("LLLLLLLL00000000LLLLLLLL0000"),  vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS(""),                                 vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatB_DefSubsetPins__sh"),     vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins-P028-P029-P030-P031"),        vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );
   
    vInfo = patA.GetVectorInfo(1);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("HHHHHHHH11111111HHHHHHHH11111111"), vInfo.AliasData );
    CHECK_EQUAL( StringS("RPT 3"),                            vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS("Block comment before vector 2"),    vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),     vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );
   
    vInfo = patA.GetVectorInfo(2);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("LLLLLLLL00000000LLLLLLLL00000000"), vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS("[TRIG]"),                           vInfo.Triggers );
    CHECK_EQUAL( StringS("Test comment"),                     vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),                        vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );

    patA.SetMicroInstruction(2, "RPT 5");

    vInfo = patA.GetVectorInfo(2);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("LLLLLLLL00000000LLLLLLLL00000000"), vInfo.AliasData );
    CHECK_EQUAL( StringS("RPT 5"),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS("[TRIG]"),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS("Test comment"),                     vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),                        vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );

    patA.SetMicroInstruction(2, "EVTrig Sync1");
    vInfo = patA.GetVectorInfo(2);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("LLLLLLLL00000000LLLLLLLL00000000"), vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS("[TRIG]"),                           vInfo.Triggers );
    CHECK_EQUAL( StringS("Test comment"),                     vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),                        vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );


    vInfo = patA.GetVectorInfo(5);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("HLHHHHHH10111111HLHHHHHH10111111"), vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS(""),                                 vInfo.Comment );
    CHECK_EQUAL( StringS("TSet_SBC"),                         vInfo.WFTRef );
    CHECK_EQUAL( StringS("__DFSEG____MPatA_PinList__sh"),                        vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS(""),                                 vInfo.USeqPinsName );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllPins"),                            vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );


    Pattern patb( "USeqPat" );

    EVO_TIPattern *upat = (EVO_TIPattern*) TR_FindSymbol ( "USeqPat", EV_TI_PATTERN);
    CHECK(upat != NULL);
    PatternLV* ugeneric_patlv = upat->GetGenericPatternLVI(0);
    CHECK(ugeneric_patlv != NULL);


    vInfo = patb.GetVectorInfo(0);
    CHECK_EQUAL( StringS("first_vector_label_a"),             vInfo.Label );
    CHECK_EQUAL( StringS("XXXXXXXX"), vInfo.AliasData );
    CHECK_EQUAL( StringS("USEQ 200"),                         vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS("start of uSequencer"),              vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS(""),                                 vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         vInfo.USeqPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         patb.GetUSeqPinsName(0) );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllIns"),                             vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );
   
    vInfo = patb.GetVectorInfo(5);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("10111111"),                         vInfo.AliasData );
    CHECK_EQUAL( StringS(""),                                 vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS(""),                                 vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS(""),                                 vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         vInfo.USeqPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         patb.GetUSeqPinsName(5) );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllIns"),                             vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );

    vInfo = patb.GetVectorInfo(26);
    CHECK_EQUAL( StringS(""),                                 vInfo.Label );
    CHECK_EQUAL( StringS("00001000"),                         vInfo.AliasData );
    CHECK_EQUAL( StringS("USEQ_END"),                         vInfo.MicroInstr );
    CHECK_EQUAL( StringS(""),                                 vInfo.Triggers );
    CHECK_EQUAL( StringS("end of uSequencer 1"),              vInfo.Comment );
    CHECK_EQUAL( StringS("TS01"),                             vInfo.WFTRef );
    CHECK_EQUAL( StringS(""),                                 vInfo.SubsetPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         vInfo.USeqPinsName );
    CHECK_EQUAL( StringS("mspgPins"),                         patb.GetUSeqPinsName(26) );
    CHECK_EQUAL( patternVectorParallel,                       vInfo.VectorType );
    CHECK_EQUAL( PinML("AllIns"),                             vInfo.Pins );
    CHECK_EQUAL( PinML(),                                     vInfo.ScanBackgroundPins );


    // check model support methods
    UTLSrcPatVarSupport patSrcVar(ugeneric_patlv->GetPatternLVID());
    CHECK(patSrcVar.Valid() == true);
    
    std::vector<int> LtoGVectorID = patSrcVar.GetLVectorIdToVectorIdLookup();
    std::vector<int> LVecIds = patSrcVar.GetVectorIds(0, true);
    CHECK(LtoGVectorID.empty() == false);
    CHECK(LVecIds.empty() == false);
    
    int vecid = LtoGVectorID[LVecIds[0]];
    UTLVectorIdSupport vecidSupport(vecid);
    UTLPinListIdSupport pinListId = vecidSupport.GetPinListId();

    StringS useqPinName = pinListId.GetName();
    CHECK_EQUAL(useqPinName, patb.GetUSeqPinsName(0));
    UTL::PinML useqPins = pinListId.GetPins();
    CHECK_EQUAL( PinML("AllIns"), useqPins);

    vecid = LtoGVectorID[LVecIds[27]];
    UTLVectorIdSupport vecidSupport2(vecid);
    UTLPinListIdSupport pinListId2 = vecidSupport2.GetPinListId();

    useqPinName = pinListId2.GetName();
    CHECK_EQUAL(useqPinName, patb.GetUSeqPinsName(27));
    UTL::PinML useqPins_1 = pinListId2.GetPins();
    CHECK_EQUAL( PinML("AllOuts"), useqPins_1);


    // check useqPins methods 
    int numSubsetPins = patSrcVar.GetNumPinLists(UTLSrcPatVarSupport::UTL_PAT_SRC_SUBSET_PIN_TYPE);
    CHECK_EQUAL(numSubsetPins, 0);
    
    int numUSeqPins = patSrcVar.GetNumPinLists(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE);
    CHECK_EQUAL(numUSeqPins, 2);

    StringS subsetPinsName = patSrcVar.GetPinListName(UTLSrcPatVarSupport::UTL_PAT_SRC_SUBSET_PIN_TYPE, 0);
    CHECK_EQUAL(UTL_VOID,subsetPinsName );
    
    StringS useqPinName2 = patSrcVar.GetPinListName(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, 0);
    CHECK_EQUAL(StringS("mspgPins"), useqPinName2);

    StringS useqPinName2_1 = patSrcVar.GetPinListName(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, 1);
    CHECK_EQUAL(StringS("mspgPins2"), useqPinName2_1);
    
    UTL::PinML subsetPins2 = patSrcVar.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_SUBSET_PIN_TYPE, 0);
    CHECK_EQUAL(UTL_VOID, subsetPins2);
    
    UTL::PinML useqPins2 = patSrcVar.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, 0);
    CHECK_EQUAL(PinML("AllIns"), useqPins2);

    UTL::PinML useqPins2_1 = patSrcVar.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, 1);
    CHECK_EQUAL(PinML("AllOuts"), useqPins2_1);
  

}

TEST(PatternVector)
{
    Pattern patA( "MPatA" ), patB ("MPatB");
    EVO_TIPattern *mpat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA", EV_TI_PATTERN);
    CHECK(mpat != NULL);
    PatternLV* generic_patlv = mpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    // prevent translation because of SUT environment (phyiscal drivers are not present);
    generic_patlv->SetTranslationState(LV_TranslationNeeded);



    CHECK_EQUAL( "TS01", patA.GetWFTRefName(3) );
    patA.SetWFTRefName(3, "TSet_Mix");
    CHECK_EQUAL( "TSet_Mix", patA.GetWFTRefName(3) );
    CHECK_EQUAL( "TSet_SBC", patA.GetWFTRefName(5) );
    
    CHECK_EQUAL( 0, patA.GetLabelLocation("first_vector_label_a") );
    CHECK_EQUAL( "first_vector_label_a", patA.GetLabel(0) );
    CHECK_EQUAL( "", patA.GetLabel(1) );
    CHECK_EQUAL( 39, patA.GetLabelLocation("last_vector_label_a") );
    CHECK_EQUAL ( -1, patA.GetLabelLocation("first_vector_label_b") );

    CHECK_EQUAL( "RPT 3", patA.GetMicroInstruction(1) );
    CHECK_EQUAL( "", patA.GetMicroInstruction(2) );
    patA.SetMicroInstruction(2, "RPT 5");
    CHECK_EQUAL( "RPT 5", patA.GetMicroInstruction(2) );
    patA.SetMicroInstruction(2, "");
    CHECK_EQUAL( "", patA.GetMicroInstruction(2) );

    CHECK_EQUAL( PinML("AllPins"), patA.GetPins(0) );

    CHECK_EQUAL( "HHHLHHHH11101111HHHLHHHH1110", patB.GetAliasData(7) );
    CHECK_EQUAL( "HHHLHHHH11101111HHHLHHHH1110XXXX", patB.GetAliasData(7, "AllPins") );
    CHECK_EQUAL( "HHHLHHHH", patB.GetAliasData(7, "AllOuts") );
    CHECK_EQUAL( "11101111", patB.GetAliasData(7, "AllIns") );
    CHECK_EQUAL( "HHHLHHHH1110XXXX", patB.GetAliasData(7, "AllBids") );
    patB.SetAliasData(7, "AllOuts", "XXXXXXXX" );
    CHECK_EQUAL( "XXXXXXXX", patB.GetAliasData(7, "AllOuts") );
    CHECK_EQUAL( "XXXXXXXX11101111HHHLHHHH1110", patB.GetAliasData(7) );
    CHECK_EQUAL( "XXXXXXXX11101111HHHLHHHH1110XXXX", patB.GetAliasData(7, "AllPins") );
    patB.SetAliasData(7, "AllBids", "XXXXXXXX0001" );
    CHECK_EQUAL( "XXXXXXXX0001XXXX", patB.GetAliasData(7, "AllBids") );
    CHECK_EQUAL( "XXXXXXXX11101111XXXXXXXX0001", patB.GetAliasData(7) );
    CHECK_EQUAL( "XXXXXXXX11101111XXXXXXXX0001XXXX", patB.GetAliasData(7, "AllPins") );

    patB.SetAliasData(7, "XXXXXXXXXXXXXXXXXXXXXXXXXXXX" );
    CHECK_EQUAL( "XXXXXXXXXXXXXXXXXXXXXXXXXXXX", patB.GetAliasData(7) );

    CHECK_EQUAL( 40, patA.GetNumberOfVectors() );

    CHECK_EQUAL( false, patA.DeleteVector(-1) );  // -ve
    CHECK_EQUAL( false, patA.DeleteVector(40) );  // -ve

    PatternVectorInfo vInfo = patA.GetVectorInfo(15);

    CHECK_EQUAL( true, patA.DeleteVector(15) );
    CHECK_EQUAL( 39, patA.GetNumberOfVectors() );

    CHECK_EQUAL( false, patA.InsertVector(-1) ); // -ve
    CHECK_EQUAL( false, patA.InsertVector(40) ); // -ve

    CHECK_EQUAL( true, patA.InsertVector(15) );
    CHECK_EQUAL( 40, patA.GetNumberOfVectors() );

    CHECK_EQUAL( true, patA.SetAliasData(15, vInfo.AliasData) );

    PatternVectorInfo vInfo2 = patA.GetVectorInfo(15);
    CHECK_EQUAL( vInfo2.AliasData, vInfo.AliasData );

    CHECK_EQUAL( 0, patA.GetNumberOfLabels(-1) ); // -ve
    CHECK_EQUAL( 0, patA.GetNumberOfLabels(40) ); // -ve

    CHECK_EQUAL( 1, patA.GetNumberOfLabels(0) );
    CHECK_EQUAL( 0, patA.GetNumberOfLabels(38) );
    CHECK_EQUAL( 1, patA.GetNumberOfLabels(39) );

    CHECK_EQUAL( "", patA.GetLabel(39, -1) ); // -ve
    CHECK_EQUAL( "", patA.GetLabel(39, 1) ); // -ve

    CHECK_EQUAL( "last_vector_label_a", patA.GetLabel(39, 0) );

    CHECK_EQUAL( false, patA.SetLabel(39, -1, "temp") ); // -ve
    CHECK_EQUAL( false, patA.SetLabel(39, 2, "temp") ); // -ve

    CHECK_EQUAL( true, patA.SetLabel(39, 0, "temp") );
    CHECK_EQUAL( "temp", patA.GetLabel(39, 0) );

    CHECK_EQUAL( true, patA.SetLabel(39, 1, "temp2") );
    CHECK_EQUAL( "temp2", patA.GetLabel(39, 1) );

    // Test GetNumberOfLabels
    CHECK_EQUAL( 2, patA.GetNumberOfLabels(39) );
    CHECK_EQUAL( true, patA.SetLabel(39, 0, "") );
    CHECK_EQUAL( 1, patA.GetNumberOfLabels(39) );
    CHECK_EQUAL( true, patA.SetLabel(39, 0, "") );
    CHECK_EQUAL( 0, patA.GetNumberOfLabels(39) );

    int numLabels = 0;
    numLabels = patA.GetNumberOfLabels(0);
    CHECK_EQUAL(1, numLabels);
    numLabels = patA.GetNumberOfLabels(2);
    CHECK_EQUAL(0, numLabels);
    numLabels = patA.GetNumberOfLabels(9);
    CHECK_EQUAL(3, numLabels);
    numLabels = patA.GetNumberOfLabels(10);
    CHECK_EQUAL(1, numLabels);
    numLabels = patA.GetNumberOfLabels(14);
    CHECK_EQUAL(2, numLabels);

    
    // Test GetLabel
    StringS label_name = patA.GetLabel(0);
    CHECK_EQUAL(StringS("first_vector_label_a"), label_name);
    label_name = patA.GetLabel(9);
    CHECK_EQUAL(StringS("Label2"), label_name);
    label_name = patA.GetLabel(19);
    CHECK_EQUAL(StringS("EndSA"), label_name);
    label_name = patA.GetLabel(0, 1);
    CHECK_EQUAL(StringS(""), label_name);
 
    label_name = patA.GetLabel(0, -1);
    CHECK_EQUAL(StringS(""), label_name);
    
    label_name = patA.GetLabel(6, 0);
    CHECK_EQUAL(StringS(""), label_name);
    
    label_name = patA.GetLabel(9, 1);
    CHECK_EQUAL(StringS("Label2a"), label_name);
    
    label_name = patA.GetLabel(9, 2);
    CHECK_EQUAL(StringS("Label2c"), label_name);
    
    label_name = patA.GetLabel(9, 0);
    CHECK_EQUAL(StringS("Label2"), label_name);
    
    label_name = patA.GetLabel(9, 3);
    CHECK_EQUAL(StringS(""), label_name);

    // Test SetLabel

    // add a new label to a vector with no label
    bool change_status = patA.SetLabel(6, 0, StringS("newLabel"));
    CHECK (change_status == true);
    label_name = patA.GetLabel(6, 0);
    CHECK_EQUAL(StringS("newLabel"), label_name);

    // add the same label again, this should do nothing
    change_status = patA.SetLabel(6, 0, StringS("newLabel"));
    CHECK (change_status == true);
    label_name = patA.GetLabel(6, 0);
    CHECK_EQUAL(StringS("newLabel"), label_name);


    // add existing label to new vector
    change_status = patA.SetLabel(7, 0, StringS("Label2a"));
    CHECK (change_status == true);
    // verify Label2a has been removed from vector 9
    numLabels = patA.GetNumberOfLabels(9);
    CHECK_EQUAL(2, numLabels);

    label_name = patA.GetLabel(9, 0);
    CHECK_EQUAL(StringS("Label2"), label_name);
    label_name = patA.GetLabel(9, 1);
    CHECK_EQUAL(StringS("Label2c"), label_name);
    label_name = patA.GetLabel(9, 2);
    CHECK_EQUAL(StringS(""), label_name);
    label_name = patA.GetLabel(7, 0);
    CHECK_EQUAL(StringS("Label2a"), label_name);
    
    // modify one of the labels on the vector with a new label
    change_status = patA.SetLabel(14, 1, StringS("Label2b"));
    CHECK (change_status == true);
    label_name = patA.GetLabel(14, 0);
    CHECK_EQUAL(StringS("Label3a"), label_name);
    label_name = patA.GetLabel(14, 1);
    CHECK_EQUAL(StringS("Label2b"), label_name);
    
    // add label to end of labels on a vector
    change_status = patA.SetLabel(14, 2, StringS("Label2d"));
    label_name = patA.GetLabel(14, 0);
    CHECK_EQUAL(StringS("Label3a"), label_name);
    label_name = patA.GetLabel(14, 1);
    CHECK_EQUAL(StringS("Label2b"), label_name);
    label_name = patA.GetLabel(14, 2);
    CHECK_EQUAL(StringS("Label2d"), label_name);
    
    // delete a label on a vector
    change_status = patA.SetLabel(9, 0, StringS(""));
    CHECK (change_status == true);
    numLabels = patA.GetNumberOfLabels(9);
    CHECK_EQUAL(1, numLabels);
    label_name = patA.GetLabel(9, 0);
    CHECK_EQUAL(StringS("Label2c"), label_name);
    
    // delete a label on a vector
    change_status = patA.SetLabel(14, 1, StringS(""));
    CHECK (change_status == true);
    numLabels = patA.GetNumberOfLabels(14);
    CHECK_EQUAL(2, numLabels);
    label_name = patA.GetLabel(14, 0);
    CHECK_EQUAL(StringS("Label3a"), label_name);
    label_name = patA.GetLabel(14, 1);
    CHECK_EQUAL(StringS("Label2d"), label_name);
    
 
    // delete last label from a vector
    change_status = patA.SetLabel(6, 0, UTL_VOID);
    CHECK (change_status == true);
    numLabels = patA.GetNumberOfLabels(6);
    CHECK_EQUAL(0, numLabels);
    label_name = patA.GetLabel(6, 0);
    CHECK_EQUAL(StringS(""), label_name);
    


    CHECK_EQUAL( true, patA.SetLabel(39, 0, "last_vector_label_a") );
    CHECK_EQUAL( 1, patA.GetNumberOfLabels(39) );
    CHECK_EQUAL( "last_vector_label_a", patA.GetLabel(39, 0) );

    CHECK_EQUAL( "", patA.GetSyncRefInstructions(-1) ); // -ve
    CHECK_EQUAL( "", patA.GetSyncRefInstructions(40) ); // -ve
    CHECK_EQUAL( "T", patA.GetSyncRefInstructions(2) );

    CHECK_EQUAL( false, patA.SetSyncRefInstructions(-1, "") ); // -ve
    CHECK_EQUAL( false, patA.SetSyncRefInstructions(40, "") ); // -ve
    CHECK_EQUAL( true, patA.SetSyncRefInstructions(2, "") );
    CHECK_EQUAL( " ", patA.GetSyncRefInstructions(2) );
    CHECK_EQUAL( true, patA.SetSyncRefInstructions(2, "T") );
    CHECK_EQUAL( "T", patA.GetSyncRefInstructions(2) );

    CHECK_EQUAL( 1, patA.GetNumberOfSyncRefs() );

    CHECK_EQUAL( "", patA.GetSyncRefName(-1) ); // -ve
    CHECK_EQUAL( "", patA.GetSyncRefName(1) ); // -ve
    CHECK_EQUAL( "Sync1", patA.GetSyncRefName(0) );

    CHECK_EQUAL( -1, patA.GetSyncRefIndex("Sync0") ); // -ve
    CHECK_EQUAL( 0, patA.GetSyncRefIndex("Sync1") );

    CHECK_EQUAL( false, patA.AddSyncRefName("") ); // -ve
    CHECK_EQUAL( true, patA.AddSyncRefName("Sync2") );
    CHECK_EQUAL( 2, patA.GetNumberOfSyncRefs() );
    CHECK_EQUAL( "Sync2", patA.GetSyncRefName(1) );

    CHECK_EQUAL( false, patA.SetSyncRefInstruction(-1, 1, "") ); // -ve
    CHECK_EQUAL( false, patA.SetSyncRefInstruction(40, 1, "") ); // -ve
    CHECK_EQUAL( false, patA.SetSyncRefInstruction(2, -1, "") ); // -ve
    CHECK_EQUAL( false, patA.SetSyncRefInstruction(2, 2, "") ); // -ve
    CHECK_EQUAL( true, patA.SetSyncRefInstruction(2, 1, "T") ); 

    CHECK_EQUAL( "", patA.GetSyncRefInstruction(-1, 1) ); // -ve
    CHECK_EQUAL( "", patA.GetSyncRefInstruction(40, 1) ); // -ve
    CHECK_EQUAL( "", patA.GetSyncRefInstruction(2, -1) ); // -ve
    CHECK_EQUAL( "", patA.GetSyncRefInstruction(2, 2) ); // -ve
    CHECK_EQUAL( "T", patA.GetSyncRefInstruction(2, 1) );

    CHECK_EQUAL( true, patA.SetSyncRefInstruction(2, 1, "R") ); 
    CHECK_EQUAL( true, patA.SetSyncRefInstruction(2, 1, "") ); 
    CHECK_EQUAL( " ", patA.GetSyncRefInstruction(2, 1) );

    CHECK_EQUAL( false, patA.RemoveSyncRefName("Sync3") ); // -ve
    CHECK_EQUAL( true, patA.RemoveSyncRefName("Sync2") );

    CHECK_EQUAL( 1, patA.GetNumberOfSyncRefs() );

    CHECK_EQUAL("XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX", patA.GetDefaultVector());
    CHECK_EQUAL(true, patA.SetDefaultVector("LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL"));
    CHECK_EQUAL("LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL", patA.GetDefaultVector());
    CHECK_EQUAL(true, patA.SetDefaultVector("XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX"));

    CHECK_EQUAL(0, patA.AddPinRefName(PIN_REF_REGSEND, "MyRegSend", "P000"));
    CHECK_EQUAL(0, patA.AddPinRefName(PIN_REF_DSPSEND, "MyDspSend", "P001"));
    CHECK_EQUAL(0, patA.AddPinRefName(PIN_REF_CAPTURE, "MyCapture", "P002"));

    CHECK_EQUAL(3, patA.GetNumberOfPinRefs());

    CHECK_EQUAL(0, patA.GetPinRefIndex("MyRegSend"));
    CHECK_EQUAL(1, patA.GetPinRefIndex("MyDspSend"));
    CHECK_EQUAL(2, patA.GetPinRefIndex("MyCapture"));

    CHECK_EQUAL(PIN_REF_INVALID, patA.GetPinRefType(-1)); // -ve
    CHECK_EQUAL(PIN_REF_INVALID, patA.GetPinRefType(3)); // -ve
    CHECK_EQUAL(PIN_REF_REGSEND, patA.GetPinRefType(0));
    CHECK_EQUAL(PIN_REF_DSPSEND, patA.GetPinRefType(1));
    CHECK_EQUAL(PIN_REF_CAPTURE, patA.GetPinRefType(2));

    CHECK_EQUAL("", patA.GetPinRefName(-1)); // -ve
    CHECK_EQUAL("", patA.GetPinRefName(3));  // -ve
    CHECK_EQUAL("MyRegSend", patA.GetPinRefName(0));
    CHECK_EQUAL("MyDspSend", patA.GetPinRefName(1));
    CHECK_EQUAL("MyCapture", patA.GetPinRefName(2));

    PinML pin0("P000");
    PinML pin1("P001");
    PinML pin2("P002");
    CHECK_EQUAL(UTL_VOID, patA.GetPinRefPins(-1)); // -ve
    CHECK_EQUAL(UTL_VOID, patA.GetPinRefPins(3)); // -ve
    CHECK_EQUAL(pin0, patA.GetPinRefPins(0));
    CHECK_EQUAL(pin1, patA.GetPinRefPins(1));
    CHECK_EQUAL(pin2, patA.GetPinRefPins(2));

    int myVector = patA.GetLabelLocation("EditMe");
    StringS pin_refs = patA.GetPinRefInstructions(myVector);
    CHECK_EQUAL(false, patA.SetPinRefInstructions(-1, "HHN") ); // -ve
    CHECK_EQUAL(false, patA.SetPinRefInstructions(50, "HHN") ); // -ve
    CHECK_EQUAL("", patA.GetPinRefInstructions(-1) ); // -ve
    CHECK_EQUAL("", patA.GetPinRefInstructions(50) ); // -ve
    CHECK_EQUAL(true, patA.SetPinRefInstructions(myVector, "HHN") );
    CHECK_EQUAL("HHN", patA.GetPinRefInstructions(myVector));
    CHECK_EQUAL("", patA.GetPinRefInstruction(myVector, -1)); // -ve
    CHECK_EQUAL("", patA.GetPinRefInstruction(myVector, 3));  // -ve
    CHECK_EQUAL("HOLD", patA.GetPinRefInstruction(myVector, 0));
    CHECK_EQUAL("HOLD", patA.GetPinRefInstruction(myVector, 1));
    CHECK_EQUAL("NEXT", patA.GetPinRefInstruction(myVector, 2));
    CHECK_EQUAL(true, patA.SetPinRefInstructions(myVector, pin_refs));
    CHECK_EQUAL("   ", patA.GetPinRefInstructions(myVector));

    CHECK_EQUAL(false, patA.RemovePinRefName("MyReg"));
    CHECK_EQUAL(true, patA.RemovePinRefName("MyRegSend"));

    CHECK_EQUAL(0, patA.GetPinRefIndex("MyDspSend"));
    CHECK_EQUAL(-1, patA.GetPinRefIndex("MyRegSend"));
    CHECK_EQUAL(1, patA.GetPinRefIndex("MyCapture"));

    CHECK_EQUAL(false, patA.SetPinRefInstruction(myVector, -1, "")); // -ve
    CHECK_EQUAL(false, patA.SetPinRefInstruction(myVector, 3, ""));  // -ve
    CHECK_EQUAL(true, patA.SetPinRefInstruction(myVector, 1, ""));
    CHECK_EQUAL("", patA.GetPinRefInstruction(myVector, 1));

    CHECK_EQUAL(true, patA.RemovePinRefName("MyDspSend"));
    CHECK_EQUAL(true, patA.RemovePinRefName("MyCapture"));

    CHECK_EQUAL("", patA.GetDefBackgroundAliasData());
//    CHECK_EQUAL(true, patA.SetDefBackgroundAliasData("XXXXXXXX 00000000 XXXXXXXX 00000000"));
//    CHECK_EQUAL("XXXXXXXX 00000000 XXXXXXXX 00000000", patA.GetDefBackgroundAliasData());

    const char * test_Comments[10] = {"abcdefghijklmnopqrstuvwxyz","aBcDeFgHiJkLmNoPqRsTuVwXyZ","123456789",
        "abcdefghijklm 123456789","a b c d e f g 1234567","!@#$%^&*()-=_+,./<>?;':[]{}","","    ","test comment","    test comment"};
    StringS1D comments = test_Comments;
    StringS1D saved_Comments(comments.GetSize());
    
    for (int i = 0; i < comments.GetSize(); ++i){
        //save original comments
        saved_Comments[i] = patA.GetComment(i);
        
        //set and check the test comments
        patA.SetComment(i, comments[i]);
        StringS current_comment = patA.GetComment(i);
        CHECK_EQUAL(current_comment, comments[i]);
        CHECK_EQUAL(current_comment, patA.GetVectorInfo(i).Comment);
        
        //restore and verify original comments
        patA.SetComment(i, saved_Comments[i]);
        current_comment = patA.GetComment(i);
        CHECK_EQUAL(current_comment, saved_Comments[i]);
        if (i == 1)
            CHECK_EQUAL("Block comment before vector 2", patA.GetVectorInfo(i).Comment);
        else
            CHECK_EQUAL(current_comment, patA.GetVectorInfo(i).Comment);
    }
}


TEST(SCAN_PATTERN)
{

 Pattern vscan_pat = "ScanPatternTest";
 PatternVectorInfo vInfo;

 vInfo = vscan_pat.GetVectorInfo(1);
 CHECK_EQUAL(StringS(""),vInfo.Label);
 CHECK_EQUAL(StringS("clear"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest_ParallelVec__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("11110000LLLLHH0"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_PARALLEL);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcBasicWft"));
 
 vInfo = vscan_pat.GetVectorInfo(11);
 CHECK_EQUAL(StringS(""),vInfo.Label);
 CHECK_EQUAL(StringS("load 0100"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest_ParallelVec__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("00110100LHLLHH0"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_PARALLEL);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcBasicWft"));
 
 vInfo = vscan_pat.GetVectorInfo(14);
 CHECK_EQUAL(StringS("scanvectorX4_1"),vInfo.Label);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest_UdcScanX4Hdr__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("Scan 1, defaulted ScanIns/ScanOuts"),vInfo.Comment);
 CHECK_EQUAL(StringS("XXXXXXXX0000DDD0LLLLXXXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_SCAN);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcScanModeWft"));


 PatternVectorTypeS vecType;
 vecType = vscan_pat.GetVectorType(1);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_PARALLEL);
 vecType = vscan_pat.GetVectorType(11);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_PARALLEL);
 vecType = vscan_pat.GetVectorType(14);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_SCAN);
 vecType = vscan_pat.GetVectorType(15);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_PARALLEL);
 vecType = vscan_pat.GetVectorType(19);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_PARALLEL);
 vecType = vscan_pat.GetVectorType(20);
 CHECK_EQUAL(vecType, PATTERN_VECTOR_SCAN);

 int chainLen = 1;
 chainLen = vscan_pat.GetScanChainLength(1);
 CHECK_EQUAL(chainLen, 0);
 chainLen = vscan_pat.GetScanChainLength(11);
 CHECK_EQUAL(chainLen, 0);
 chainLen = vscan_pat.GetScanChainLength(14);
 CHECK_EQUAL(chainLen, 832);
 chainLen = vscan_pat.GetScanChainLength(15);
 CHECK_EQUAL(chainLen, 0);
 chainLen = vscan_pat.GetScanChainLength(19);
 CHECK_EQUAL(chainLen, 0);
 chainLen = vscan_pat.GetScanChainLength(20);
 CHECK_EQUAL(chainLen, 832);
 

 
 StringS1D scan_data = vscan_pat.GetScanAliasData(14);
 CHECK_EQUAL(scan_data.Valid(), true);
 CHECK_EQUAL(scan_data.GetSize(), 8);
 StringS1D target_scan_vecs;
 target_scan_vecs.Resize(8);
 target_scan_vecs[0] = StringS(
"1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
11001100110011001100110011001100" 
);

 target_scan_vecs[1] = StringS(
"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"
);
 target_scan_vecs[2] = StringS(
"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
00000000000000000000000000000000"
);
 target_scan_vecs[3] = StringS(
"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"
);
 target_scan_vecs[4] = StringS(
"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
00000000000000000000000000000000"
);
 target_scan_vecs[5] = StringS(
"LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL"
);
 target_scan_vecs[6] = StringS(
"1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
11111111111111111111111111111111"
);
 target_scan_vecs[7] = StringS(
"HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH"
);


 CHECK_EQUAL(scan_data, target_scan_vecs);
 
 vInfo = vscan_pat.GetVectorInfo(20);
 CHECK_EQUAL(StringS("scanvectorX4_2"),vInfo.Label);
 CHECK_EQUAL(StringS("Scan 2"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest_UdcScanX4Hdr__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("XXXXXXXX00000000LLLLXXXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_SCAN);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcScanModeWft"));

 StringS1D scan_data2 = vscan_pat.GetScanAliasData(20);
 CHECK_EQUAL(scan_data2.Valid(), true);
 CHECK_EQUAL(scan_data2.GetSize(), 8);

 StringS1D target_scan_vecs2;
 target_scan_vecs2.Resize(8);
 target_scan_vecs2[0] = StringS(
"0101010101011111111111110111110001100011110100111001101100000111001010011110111011111011011001010011\
1011010011110100100010011100100010011001011110110111111011111011110110101110001100001111001100100100\
1110001001111111011010111001010001111011100001101101000110111100001010010100000110001001001000110000\
0110110111010100110010001100011101101001110110110011101011001011101000100111111010101000010010111111\
1110100011100001000110100111111100111111011110111101110000011001011010000001001010010111111111111101\
0111001111100000110101100111010110101110010100110100110010111101011101000100000000010101001111010011\
1011001010110111110110000110101000101011010110101000000010101101011001111111010001010011001100100111\
1000110111110101100101010110110111011101000010001010010001100101000010001101101010010001111111001011\
11001000001010011101011101000010"
);
 target_scan_vecs2[1] = StringS(
"LHLHLHLHLHLHHHHHHHHHHHHHLHHHHHLLLHHLLLHHHHLHLLHHHLLHHLHHLLLLLHHHLLHLHLLHHHHLHHHLHHHHHLHHLHHLLHLHLLHH\
HLHHLHLLHHHHLHLLHLLLHLLHHHLLHLLLHLLHHLLHLHHHHLHHLHHHHHHLHHHHHLHHHHLHHLHLHHHLLLHHLLLLHHHHLLHHLLHLLHLL\
HHHLLLHLLHHHHHHHLHHLHLHHHLLHLHLLLHHHHLHHHLLLLHHLHHLHLLLHHLHHHHLLLLHLHLLHLHLLLLLHHLLLHLLHLLHLLLHHLLLL\
LHHLHHLHHHLHLHLLHHLLHLLLHHLLLHHHLHHLHLLHHHLHHLHHLLHHHLHLHHLLHLHHHLHLLLHLLHHHHHHLHLHLHLLLLHLLHLHHHHHH\
HHHLHLLLHHHLLLLHLLLHHLHLLHHHHHHHLLHHHHHHLHHHHLHHHHLHHHLLLLLHHLLHLHHLHLLLLLLHLLHLHLLHLHHHHHHHHHHHHHLH\
LHHHLLHHHHHLLLLLHHLHLHHLLHHHLHLHHLHLHHHLLHLHLLHHLHLLHHLLHLHHHHLHLHHHLHLLLHLLLLLLLLLHLHLHLLHHHHLHLLHH\
HLHHLLHLHLHHLHHHHHLHHLLLLHHLHLHLLLHLHLHHLHLHHLHLHLLLLLLLHLHLHHLHLHHLLHHHHHHHLHLLLHLHLLHHLLHHLLHLLHHH\
HLLLHHLHHHHHLHLHHLLHLHLHLHHLHHLHHHLHHHLHLLLLHLLLHLHLLHLLLHHLLHLHLLLLHLLLHHLHHLHLHLLHLLLHHHHHHHLLHLHH\
HHLLHLLLLLHLHLLHHHLHLHHHLHLLLLHL"
);
 target_scan_vecs2[2] = StringS(
"0001011010001101100000001001001110010011100001100111000101000001000000001110011010101010110111000001\
1100010011001000101100111101010001111111010011101101110010001010110101101010111000110110101100000011\
0011101111010010111110101001101111001111001001111001111101011111011100001101110011111001110101110110\
0011010010110101110110001110101011010011101011101110111110001001100101011000100110000101111001000011\
1110101111010100101111000011110111110110100110111101001011000010001100101100000001101010011100001000\
0100011111101000111011001000101110011000100100100101110000001110100101001110001000101101101111011010\
0010111010110000101101111010110011000111001100100101011110101101010101001010100110101101101001110011\
0000000100001010001000010000011110100110100101101100100011010111000001011011011111011011011110111110\
01010000001110010001101011101011"
);
 target_scan_vecs2[3] = StringS(
"LLLHXXXXHLLLHHLHHLLLLLLLHLLHLLHHHLLHLLHHHLLLLHHLLHHHLLLHLHLLLLLHLLLLLLLLHHHLLHHLHLHLHLHLHHLHHHLLLLLH\
HHLLLHLLHHLLHLLLHLHXXLXXXHLHLXXLLHHHHHHHLHLLHHHLHHLHHHLLHLLLHLHLHHLHLHHLHLHLHHHLLLHHLHHLHLHHLLLLLLHH\
LLHHHLHHHHLHLLHLHHHHHLHLHLLHHLHHHHXXXXHHLLHLLHXHHLLHHHHHLHLHXXXHLHHHLLLLHHLHHHLLHHHHHLLHHHLHLHHHLHHL\
LLHHLHLLHLHHLHLHHHLHHLLLHHHLHLHLHHLHXXXXHLHLHHHLHHHLHHHHHLLLHLLHHLLHLHLHHLLLHLLHHLLLLHLHHHHLLHLLLLHH\
HHHLHLHHHHLHLHLLHLHHHHLXLLHHHHLHHHHHLXXLXLLXXLHHHXXXXLHXHHXLLLHLLXHHLLHLHHLLLLLLLHHLHLHLLHHHLLLLHLLL\
LHLLLHHHHHHLHLLLHHHLHHLLHLLLHLHHHLLHHLLLHLLHLLHLLHLHHHLLLLLLHHHLXXXXXHLLHHHLLLHLLLHLHHLHHLHHHHLHHLHL\
LLHLHHHLHLHHLLLLHLHHLHHHHLHLHHLLHHLLLXXXXXXHLLHLLHLHLHHHHLHLHHLHLHLHLHLLHLHLHLLHHLHLHHLHHLHLLHHHLLHH\
LLLLLLLHLLLLHLHLLLXXLLXXLLXXXXXXXXXXXXXXXXXXXXXXXXXXXLLLHHLXXXXHLLLLLHLHHLHHLHHHHHLHHLHHLHHHHLHHHHHL\
LHLHLLLLLLHHHLLHLLLHHLHLHHHLHLHH"
);
 target_scan_vecs2[4] = StringS(
"0000000000000000000000000000101101100110100010111011010100100111111011011000011000110001001010000111110100101000101100101001101\
1111000000011110011111011001110100100111110001011100100011101111010101010010000001111000101101000010\
0101010110000101110111100101111001000000000110010001101000011101111010001100101110100011010111110011\
0101011100111000010001110010000001100100010101100000010001110100101100110101101100010111100110111111\
1101110001100010010010010001101101111000101101110110011000010010001110100011010010000001111110111101\
0000100110110111010001111111000100100110100010101111000100000001000001101010000011011101111110100010\
0111100110010010011010000010111110110110010101101011101000011101101111010110010100010100000010011011\
1101110101111110100111111101011001010110001111101010111011100000010110100011010010010100101110000100\
00011"
);
 target_scan_vecs2[5] = StringS(
"LLLLLLLLLLLLLLLLLLLLLLLLLLLLHLHHLHHLLHHLHLLLHLHHHLHHLHLHLLHLLHHHHHHLHHLHHLLLLHHLLLHHLLLHLLHLHLLLLHHHHHLHLLHLHLLLHLHHLLHLHLLHHLH\
HHHHLLLLLLLHHHHLLHHHHHLHHLLHHHLHLLHLLHHHHHLLLHLHHHLLHLLLHHHLHHHHLHLHLHLHLLHLLLLLLHHHHLLLHLHHLHLLLLHL\
LHLHLHLHHLLLLHLHHHLHHHHLLHLHHHHLLHLLLLLLLLLHHLLHLLLHHLHLLLLHHHLHHHHLHLLLHHLLHLHHHLHLLLHHLHLHHHHHLLHH\
LHLHLHHHLLHHHLLLLHLLLHHHLLHLLLLLLHHLLHLLLHLHLHHLLLLLLHLLLHHHLHLLHLHHLLHHLHLHHLHHLLLHLHHHHLLHHLHHHHHH\
HHLHHHLLLHHLLLHLLHLLHLLHLLLHHLHHLHHHHLLLHLHHLHHHLHHLLHHLLLLHLLHLLLHHHLHLLLHHLHLLHLLLLLLHHHHHHLHHHHLH\
LLLLHLLHHLHHLHHHLHLLLHHHHHHHLLLHLLHLLHHLHLLLHLHLHHHHLLLHLLLLLLLHLLLLLHHLHLHLLLLLHHLHHHLHHHHHHLHLLLHL\
LHHHHLLHHLLHLLHLLHHLHLLLLLHLHHHHHLHHLHHLLHLHLHHLHLHHHLHLLLLHHHLHHLHHHHLHLHHLLHLHLLLHLHLLLLLLHLLHHLHH\
HHLHHHLHLHHHHHHLHLLHHHHHHHLHLHHLLHLHLHHLLLHHHHHLHLHLHHHLHHHLLLLLLHLHHLHLLLHHLHLLHLLHLHLLHLHHHLLLLHLL\
LLLHH"
);
 target_scan_vecs2[6] = StringS(
"0110011100000000001010000000110111111100111001101000011101101111111110001110101101101100101000101100\
1111000001011011010100010001001010010100100111111011010110000010111000010010110000000100110100110011\
1110001100001100010010110100010111111011001111010101011110101010000110111011111001110000010010011000\
0000100110010111100010111011110010011111101011011111011001101001110010000101010101010101110100111111\
0111000001111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
11111111111111111111111111111111"
);
 target_scan_vecs2[7] = StringS(
"LHHLLHHHLLLLLLLLLLHLHLLLLLLLHHLHHHHHHHLLHHHLLHHLHLLLLHHHLHHLHHHHHHHHHLLLHHHLHLHHLHHLHHLLHLHLLLHLHHLL\
HHHHLLLLLHLHHLHHLHLHLLLHLLLHLLHLHLLHLHLLHLLHHHHHHLHHLHLHHLLLLLHLHHHLLLLHLLHLHHLLLLLLLHLLHHLHLLHHLLHH\
HHHLLLHHLLLLHHLLLHLLHLHHLHLLLHLHHHHHHLHHLLHHHHLHLHLHLHHHHLHLHLHLLLLHHLHHHLHHHHHLLHHHLLLLLHLLHLLHHLLL\
LLLLHLLHHLLHLHHHHLLLHLHHHLHHHHLLHLLHHHHHHLHLHHLHHHHHLHHLLHHLHLLHHHLLHLLLLHLHLHLHLHLHLHLHHHLHLLHHHHHH\
LHHHLLLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH"
);

 CHECK_EQUAL(scan_data2, target_scan_vecs2);

}



TEST(SCAN_PATTERN2)
{

 Pattern vscan_pat = "ScanPatternTest2";
 PatternVectorInfo vInfo;

 vInfo = vscan_pat.GetVectorInfo(1);
 CHECK_EQUAL(StringS(""),vInfo.Label);
 CHECK_EQUAL(StringS("clear"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest2_PinList__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("XXXXXXXX11110000LLLLHHXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_PARALLEL);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcBasicWft"));
 
 vInfo = vscan_pat.GetVectorInfo(11);
 CHECK_EQUAL(StringS(""),vInfo.Label);
 CHECK_EQUAL(StringS("load 0100"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest2_PinList__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("XXXXXXXX00110100LHLLHHXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_PARALLEL);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcBasicWft"));
 
 vInfo = vscan_pat.GetVectorInfo(14);
 CHECK_EQUAL(StringS("scanvectorX4_1"),vInfo.Label);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest2_UdcScanX4Hdr__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("Scan 1, defaulted ScanIns/ScanOuts"),vInfo.Comment);
 CHECK_EQUAL(StringS("XXXXXXXX0000DDD0LLLLXXXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_SCAN);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcScanModeWft"));
 
 StringS1D scan_data = vscan_pat.GetScanAliasData(14);
 CHECK_EQUAL(scan_data.Valid(), true);
 CHECK_EQUAL(scan_data.GetSize(), 8);
 StringS1D target_scan_vecs;
 target_scan_vecs.Resize(8);
 target_scan_vecs[0] = StringS(
"1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
1100110011001100110011001100110011001100110011001100110011001100110011001100110011001100110011001100\
11001100110011001100110011001100" 
);

 target_scan_vecs[1] = StringS(
"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"
);
 target_scan_vecs[2] = StringS(
"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
00000000000000000000000000000000"
);
 target_scan_vecs[3] = StringS(
"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\
XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"
);
 target_scan_vecs[4] = StringS(
"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000\
00000000000000000000000000000000"
);
 target_scan_vecs[5] = StringS(
"LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL\
LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL"
);
 target_scan_vecs[6] = StringS(
"1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
11111111111111111111111111111111"
);
 target_scan_vecs[7] = StringS(
"HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH"
);


 CHECK_EQUAL(scan_data, target_scan_vecs);
 
 vInfo = vscan_pat.GetVectorInfo(20);
 CHECK_EQUAL(StringS("scanvectorX4_2"),vInfo.Label);
 CHECK_EQUAL(StringS("Scan 2"),vInfo.Comment);
 CHECK_EQUAL(StringS("__DFSEG____ScanPatternTest2_UdcScanX4Hdr__sh"),vInfo.SubsetPinsName);
 CHECK_EQUAL(StringS("XXXXXXXX00000000LLLLXXXX00000000"),vInfo.AliasData);
 CHECK_EQUAL(StringS(""),vInfo.MicroInstr);
 CHECK_EQUAL(StringS(""),vInfo.Triggers);
 CHECK_EQUAL(vInfo.VectorType, PATTERN_VECTOR_SCAN);
 CHECK_EQUAL(vInfo.WFTRef, StringS("UdcScanModeWft"));

 StringS1D scan_data2 = vscan_pat.GetScanAliasData(20);
 CHECK_EQUAL(scan_data2.Valid(), true);
 CHECK_EQUAL(scan_data2.GetSize(), 8);

 StringS1D target_scan_vecs2;
 target_scan_vecs2.Resize(8);
 target_scan_vecs2[0] = StringS(
"0101010101011111111111110111110001100011110100111001101100000111001010011110111011111011011001010011\
1011010011110100100010011100100010011001011110110111111011111011110110101110001100001111001100100100\
1110001001111111011010111001010001111011100001101101000110111100001010010100000110001001001000110000\
0110110111010100110010001100011101101001110110110011101011001011101000100111111010101000010010111111\
1110100011100001000110100111111100111111011110111101110000011001011010000001001010010111111111111101\
0111001111100000110101100111010110101110010100110100110010111101011101000100000000010101001111010011\
1011001010110111110110000110101000101011010110101000000010101101011001111111010001010011001100100111\
1000110111110101100101010110110111011101000010001010010001100101000010001101101010010001111111001011\
11001000001010011101011101000010"
);
 target_scan_vecs2[1] = StringS(
"LHLHLHLHLHLHHHHHHHHHHHHHLHHHHHLLLHHLLLHHHHLHLLHHHLLHHLHHLLLLLHHHLLHLHLLHHHHLHHHLHHHHHLHHLHHLLHLHLLHH\
HLHHLHLLHHHHLHLLHLLLHLLHHHLLHLLLHLLHHLLHLHHHHLHHLHHHHHHLHHHHHLHHHHLHHLHLHHHLLLHHLLLLHHHHLLHHLLHLLHLL\
HHHLLLHLLHHHHHHHLHHLHLHHHLLHLHLLLHHHHLHHHLLLLHHLHHLHLLLHHLHHHHLLLLHLHLLHLHLLLLLHHLLLHLLHLLHLLLHHLLLL\
LHHLHHLHHHLHLHLLHHLLHLLLHHLLLHHHLHHLHLLHHHLHHLHHLLHHHLHLHHLLHLHHHLHLLLHLLHHHHHHLHLHLHLLLLHLLHLHHHHHH\
HHHLHLLLHHHLLLLHLLLHHLHLLHHHHHHHLLHHHHHHLHHHHLHHHHLHHHLLLLLHHLLHLHHLHLLLLLLHLLHLHLLHLHHHHHHHHHHHHHLH\
LHHHLLHHHHHLLLLLHHLHLHHLLHHHLHLHHLHLHHHLLHLHLLHHLHLLHHLLHLHHHHLHLHHHLHLLLHLLLLLLLLLHLHLHLLHHHHLHLLHH\
HLHHLLHLHLHHLHHHHHLHHLLLLHHLHLHLLLHLHLHHLHLHHLHLHLLLLLLLHLHLHHLHLHHLLHHHHHHHLHLLLHLHLLHHLLHHLLHLLHHH\
HLLLHHLHHHHHLHLHHLLHLHLHLHHLHHLHHHLHHHLHLLLLHLLLHLHLLHLLLHHLLHLHLLLLHLLLHHLHHLHLHLLHLLLHHHHHHHLLHLHH\
HHLLHLLLLLHLHLLHHHLHLHHHLHLLLLHL"
);
 target_scan_vecs2[2] = StringS(
"0001011010001101100000001001001110010011100001100111000101000001000000001110011010101010110111000001\
1100010011001000101100111101010001111111010011101101110010001010110101101010111000110110101100000011\
0011101111010010111110101001101111001111001001111001111101011111011100001101110011111001110101110110\
0011010010110101110110001110101011010011101011101110111110001001100101011000100110000101111001000011\
1110101111010100101111000011110111110110100110111101001011000010001100101100000001101010011100001000\
0100011111101000111011001000101110011000100100100101110000001110100101001110001000101101101111011010\
0010111010110000101101111010110011000111001100100101011110101101010101001010100110101101101001110011\
0000000100001010001000010000011110100110100101101100100011010111000001011011011111011011011110111110\
01010000001110010001101011101011"
);
 target_scan_vecs2[3] = StringS(
"LLLHXXXXHLLLHHLHHLLLLLLLHLLHLLHHHLLHLLHHHLLLLHHLLHHHLLLHLHLLLLLHLLLLLLLLHHHLLHHLHLHLHLHLHHLHHHLLLLLH\
HHLLLHLLHHLLHLLLHLHXXLXXXHLHLXXLLHHHHHHHLHLLHHHLHHLHHHLLHLLLHLHLHHLHLHHLHLHLHHHLLLHHLHHLHLHHLLLLLLHH\
LLHHHLHHHHLHLLHLHHHHHLHLHLLHHLHHHHXXXXHHLLHLLHXHHLLHHHHHLHLHXXXHLHHHLLLLHHLHHHLLHHHHHLLHHHLHLHHHLHHL\
LLHHLHLLHLHHLHLHHHLHHLLLHHHLHLHLHHLHXXXXHLHLHHHLHHHLHHHHHLLLHLLHHLLHLHLHHLLLHLLHHLLLLHLHHHHLLHLLLLHH\
HHHLHLHHHHLHLHLLHLHHHHLXLLHHHHLHHHHHLXXLXLLXXLHHHXXXXLHXHHXLLLHLLXHHLLHLHHLLLLLLLHHLHLHLLHHHLLLLHLLL\
LHLLLHHHHHHLHLLLHHHLHHLLHLLLHLHHHLLHHLLLHLLHLLHLLHLHHHLLLLLLHHHLXXXXXHLLHHHLLLHLLLHLHHLHHLHHHHLHHLHL\
LLHLHHHLHLHHLLLLHLHHLHHHHLHLHHLLHHLLLXXXXXXHLLHLLHLHLHHHHLHLHHLHLHLHLHLLHLHLHLLHHLHLHHLHHLHLLHHHLLHH\
LLLLLLLHLLLLHLHLLLXXLLXXLLXXXXXXXXXXXXXXXXXXXXXXXXXXXLLLHHLXXXXHLLLLLHLHHLHHLHHHHHLHHLHHLHHHHLHHHHHL\
LHLHLLLLLLHHHLLHLLLHHLHLHHHLHLHH"
);
 target_scan_vecs2[4] = StringS(
"0000000000000000000000000000101101100110100010111011010100100111111011011000011000110001001010000111110100101000101100101001101\
1111000000011110011111011001110100100111110001011100100011101111010101010010000001111000101101000010\
0101010110000101110111100101111001000000000110010001101000011101111010001100101110100011010111110011\
0101011100111000010001110010000001100100010101100000010001110100101100110101101100010111100110111111\
1101110001100010010010010001101101111000101101110110011000010010001110100011010010000001111110111101\
0000100110110111010001111111000100100110100010101111000100000001000001101010000011011101111110100010\
0111100110010010011010000010111110110110010101101011101000011101101111010110010100010100000010011011\
1101110101111110100111111101011001010110001111101010111011100000010110100011010010010100101110000100\
00011"
);
 target_scan_vecs2[5] = StringS(
"LLLLLLLLLLLLLLLLLLLLLLLLLLLLHLHHLHHLLHHLHLLLHLHHHLHHLHLHLLHLLHHHHHHLHHLHHLLLLHHLLLHHLLLHLLHLHLLLLHHHHHLHLLHLHLLLHLHHLLHLHLLHHLH\
HHHHLLLLLLLHHHHLLHHHHHLHHLLHHHLHLLHLLHHHHHLLLHLHHHLLHLLLHHHLHHHHLHLHLHLHLLHLLLLLLHHHHLLLHLHHLHLLLLHL\
LHLHLHLHHLLLLHLHHHLHHHHLLHLHHHHLLHLLLLLLLLLHHLLHLLLHHLHLLLLHHHLHHHHLHLLLHHLLHLHHHLHLLLHHLHLHHHHHLLHH\
LHLHLHHHLLHHHLLLLHLLLHHHLLHLLLLLLHHLLHLLLHLHLHHLLLLLLHLLLHHHLHLLHLHHLLHHLHLHHLHHLLLHLHHHHLLHHLHHHHHH\
HHLHHHLLLHHLLLHLLHLLHLLHLLLHHLHHLHHHHLLLHLHHLHHHLHHLLHHLLLLHLLHLLLHHHLHLLLHHLHLLHLLLLLLHHHHHHLHHHHLH\
LLLLHLLHHLHHLHHHLHLLLHHHHHHHLLLHLLHLLHHLHLLLHLHLHHHHLLLHLLLLLLLHLLLLLHHLHLHLLLLLHHLHHHLHHHHHHLHLLLHL\
LHHHHLLHHLLHLLHLLHHLHLLLLLHLHHHHHLHHLHHLLHLHLHHLHLHHHLHLLLLHHHLHHLHHHHLHLHHLLHLHLLLHLHLLLLLLHLLHHLHH\
HHLHHHLHLHHHHHHLHLLHHHHHHHLHLHHLLHLHLHHLLLHHHHHLHLHLHHHLHHHLLLLLLHLHHLHLLLHHLHLLHLLHLHLLHLHHHLLLLHLL\
LLLHH"
);
 target_scan_vecs2[6] = StringS(
"0110011100000000001010000000110111111100111001101000011101101111111110001110101101101100101000101100\
1111000001011011010100010001001010010100100111111011010110000010111000010010110000000100110100110011\
1110001100001100010010110100010111111011001111010101011110101010000110111011111001110000010010011000\
0000100110010111100010111011110010011111101011011111011001101001110010000101010101010101110100111111\
0111000001111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111\
11111111111111111111111111111111"
);
 target_scan_vecs2[7] = StringS(
"LHHLLHHHLLLLLLLLLLHLHLLLLLLLHHLHHHHHHHLLHHHLLHHLHLLLLHHHLHHLHHHHHHHHHLLLHHHLHLHHLHHLHHLLHLHLLLHLHHLL\
HHHHLLLLLHLHHLHHLHLHLLLHLLLHLLHLHLLHLHLLHLLHHHHHHLHHLHLHHLLLLLHLHHHLLLLHLLHLHHLLLLLLLHLLHHLHLLHHLLHH\
HHHLLLHHLLLLHHLLLHLLHLHHLHLLLHLHHHHHHLHHLLHHHHLHLHLHLHHHHLHLHLHLLLLHHLHHHLHHHHHLLHHHLLLLLHLLHLLHHLLL\
LLLLHLLHHLLHLHHHHLLLHLHHHLHHHHLLHLLHHHHHHLHLHHLHHHHHLHHLLHHLHLLHHHLLHLLLLHLHLHLHLHLHLHLHHHLHLLHHHHHH\
LHHHLLLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH\
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH"
);

 CHECK_EQUAL(scan_data2, target_scan_vecs2);

}



TEST(MTD)
{
    Pattern pat("VPatA_MTD"); CHECK(pat.Valid());

    CHECK_EQUAL(5,        pat.GetPeriodRatio());
    CHECK_EQUAL(4,        pat.GetNumberOfDomains());

    CHECK_EQUAL("D_50M",  pat.GetDomainName(0));
    CHECK_EQUAL("D_80M",  pat.GetDomainName(1));
    CHECK_EQUAL("D_100M", pat.GetDomainName(2));
    CHECK_EQUAL("D_200M", pat.GetDomainName(3));

    CHECK_EQUAL(8,        pat.GetDomainRatio(0));
    CHECK_EQUAL(5,        pat.GetDomainRatio(1));
    CHECK_EQUAL(4,        pat.GetDomainRatio(2));
    CHECK_EQUAL(2,        pat.GetDomainRatio(3));

    CHECK_EQUAL(2,        pat.GetNumberOfDataRatios(0));
    CHECK_EQUAL(1,        pat.GetNumberOfDataRatios(1));
    CHECK_EQUAL(1,        pat.GetNumberOfDataRatios(2));
    CHECK_EQUAL(1,        pat.GetNumberOfDataRatios(3));

    CHECK_EQUAL(1,        pat.GetDataRatio(0, 0));
    CHECK_EQUAL(4,        pat.GetDataRatio(0, 1));
    CHECK_EQUAL(1,        pat.GetDataRatio(0, 0));
    CHECK_EQUAL(1,        pat.GetDataRatio(0, 0));
    CHECK_EQUAL(1,        pat.GetDataRatio(0, 0));

    CHECK_EQUAL(29,       pat.GetNumberOfVectorsForDomain("D_50M"));
    CHECK_EQUAL(55,       pat.GetNumberOfVectorsForDomain("D_80M"));
    CHECK_EQUAL(56,       pat.GetNumberOfVectorsForDomain("D_100M"));
    CHECK_EQUAL(140,      pat.GetNumberOfVectorsForDomain("D_200M"));

    CHECK_EQUAL(0,        pat.GetLabelLocationForDomain("LabelA",  "D_50M"));
    CHECK_EQUAL(8,        pat.GetLabelLocationForDomain("LabelA2", "D_50M"));
    CHECK_EQUAL(0,        pat.GetLabelLocationForDomain("labelB",  "D_80M"));
    CHECK_EQUAL(7,        pat.GetLabelLocationForDomain("labelB2", "D_80M"));
    CHECK_EQUAL(0,        pat.GetLabelLocationForDomain("LabelC",  "D_100M"));
    CHECK_EQUAL(16,       pat.GetLabelLocationForDomain("LabelC2", "D_100M"));
    CHECK_EQUAL(0,        pat.GetLabelLocationForDomain("LabelD",  "D_200M"));
    CHECK_EQUAL(20,       pat.GetLabelLocationForDomain("LabelD2", "D_200M"));

    PatternVectorInfo info = pat.GetVectorInfoForDomain(8, "D_50M");
    CHECK_EQUAL("LabelA2",                       info.Label);
    CHECK_EQUAL("HHHHHHHHHH",                    info.AliasData);
    CHECK_EQUAL("RPT 5",                         info.MicroInstr);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("D_50M frame 3",                 info.Comment);
    CHECK_EQUAL("TS02",                          info.WFTRef);
    CHECK_EQUAL("D_50M__VPatA_MTD_PinList__sh",  info.SubsetPinsName);
    CHECK_EQUAL( StringS(""),                    info.USeqPinsName );
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_50M_Pins"),             info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);

    StringS aliasData = pat.GetAliasDataForDomain(5, "D_50M");
    CHECK_EQUAL( StringS("HHLHLHLHLH"), aliasData);


    info = pat.GetVectorInfoForDomain(0, "D_100M");
    CHECK_EQUAL("LabelC",                        info.Label);
    CHECK_EQUAL("LLLLLL",                        info.AliasData);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("D_100M frame 1",                info.Comment);
    CHECK_EQUAL("TS01",                          info.WFTRef);
    CHECK_EQUAL("D_100M__VPatA_MTD_PinList__sh", info.SubsetPinsName);
    CHECK_EQUAL( StringS(""),                    info.USeqPinsName );
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_100M_Pins"),            info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);

    info = pat.GetVectorInfoForDomain(5, "D_100M");
    CHECK_EQUAL("RPT 15",                        info.MicroInstr);

    CHECK_EQUAL("labelB2",                       pat.GetLabelForDomain(7, "D_80M"));
    CHECK_EQUAL("00000001LLLH",                  pat.GetAliasDataForDomain(7, "D_80M"));
    CHECK_EQUAL("RPT 2",                         pat.GetMicroInstructionForDomain(1, "D_80M"));
    CHECK_EQUAL("D_80M__VPatA_MTD_PinList__sh",  pat.GetSubsetPinsNameForDomain(1, "D_80M"));
    CHECK_EQUAL( StringS(""),                    info.USeqPinsName );
    CHECK_EQUAL("TS01",                          pat.GetWFTRefNameForDomain(1, "D_80M"));

    CHECK_EQUAL(true,                pat.SetAliasDataForDomain(7, "11111110HHHL", "D_80M"));
    CHECK_EQUAL("11111110HHHL",      pat.GetAliasDataForDomain(7, "D_80M"));

    CHECK_EQUAL("L",                 pat.GetAliasDataForDomain(7, "P007", "D_80M"));
    CHECK_EQUAL(true,                pat.SetAliasDataForDomain(7, "P007", "H", "D_80M"));
    CHECK_EQUAL("H",                 pat.GetAliasDataForDomain(7, "P007", "D_80M"));

    CHECK_EQUAL(true,                pat.SetMicroInstructionForDomain(1, "RPT 3", "D_80M"));
    CHECK_EQUAL("RPT 3",             pat.GetMicroInstructionForDomain(1, "D_80M"));

    CHECK_EQUAL(true,                pat.SetWFTRefNameForDomain(1, "TS02", "D_80M"));
    CHECK_EQUAL("TS02",              pat.GetWFTRefNameForDomain(1, "D_80M"));

    CHECK_EQUAL("LTXC_DigMap",       pat.GetAliasMapForDomain("D_80M"));
    CHECK_EQUAL(PinML("D_80M_Pins"), pat.GetPinsForDomain(1, "D_80M"));



    Pattern pat2("USeqPat_MTD"); CHECK(pat.Valid());

    CHECK_EQUAL(5,        pat2.GetPeriodRatio());
    CHECK_EQUAL(4,        pat2.GetNumberOfDomains());

    CHECK_EQUAL("D_50M",  pat2.GetDomainName(0));
    CHECK_EQUAL("D_80M",  pat2.GetDomainName(1));
    CHECK_EQUAL("D_100M", pat2.GetDomainName(2));
    CHECK_EQUAL("D_200M", pat2.GetDomainName(3));

    CHECK_EQUAL(8,        pat2.GetDomainRatio(0));
    CHECK_EQUAL(5,        pat2.GetDomainRatio(1));
    CHECK_EQUAL(4,        pat2.GetDomainRatio(2));
    CHECK_EQUAL(2,        pat2.GetDomainRatio(3));

    CHECK_EQUAL(2,        pat2.GetNumberOfDataRatios(0));
    CHECK_EQUAL(1,        pat2.GetNumberOfDataRatios(1));
    CHECK_EQUAL(1,        pat2.GetNumberOfDataRatios(2));
    CHECK_EQUAL(1,        pat2.GetNumberOfDataRatios(3));

    CHECK_EQUAL(1,        pat2.GetDataRatio(0, 0));
    CHECK_EQUAL(4,        pat2.GetDataRatio(0, 1));
    CHECK_EQUAL(1,        pat2.GetDataRatio(0, 0));
    CHECK_EQUAL(1,        pat2.GetDataRatio(0, 0));
    CHECK_EQUAL(1,        pat2.GetDataRatio(0, 0));

    CHECK_EQUAL(29,       pat2.GetNumberOfVectorsForDomain("D_50M"));
    CHECK_EQUAL(55,       pat2.GetNumberOfVectorsForDomain("D_80M"));
    CHECK_EQUAL(56,       pat2.GetNumberOfVectorsForDomain("D_100M"));
    CHECK_EQUAL(140,      pat2.GetNumberOfVectorsForDomain("D_200M"));

    CHECK_EQUAL(0,        pat2.GetLabelLocationForDomain("LabelA",  "D_50M"));
    CHECK_EQUAL(8,        pat2.GetLabelLocationForDomain("LabelA2", "D_50M"));
    CHECK_EQUAL(0,        pat2.GetLabelLocationForDomain("labelB",  "D_80M"));
    CHECK_EQUAL(7,        pat2.GetLabelLocationForDomain("labelB2", "D_80M"));
    CHECK_EQUAL(0,        pat2.GetLabelLocationForDomain("LabelC",  "D_100M"));
    CHECK_EQUAL(16,       pat2.GetLabelLocationForDomain("LabelC2", "D_100M"));
    CHECK_EQUAL(0,        pat2.GetLabelLocationForDomain("useq1Sub",  "D_200M"));
    CHECK_EQUAL(20,       pat2.GetLabelLocationForDomain("useq2Sub", "D_200M"));

    info = pat2.GetVectorInfoForDomain(8, "D_50M");
    CHECK_EQUAL("LabelA2",                       info.Label);
    CHECK_EQUAL("HHHHHHHHHH",                    info.AliasData);
    CHECK_EQUAL("RPT 5",                         info.MicroInstr);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("D_50M frame 3",                 info.Comment);
    CHECK_EQUAL("TS02",                          info.WFTRef);
    CHECK_EQUAL("D_50M__USeqPat_MTD_PinList__sh",  info.SubsetPinsName);
    CHECK_EQUAL( StringS(""),                    info.USeqPinsName );
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_50M_Pins"),             info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);

    aliasData = pat2.GetAliasDataForDomain(5, "D_50M");
    CHECK_EQUAL( StringS("HHLHLHLHLH"), aliasData);


    info = pat2.GetVectorInfoForDomain(0, "D_200M");
    CHECK_EQUAL("useq1Sub",                      info.Label);
    CHECK_EQUAL("XXXX",                          info.AliasData);
    CHECK_EQUAL("USEQ 200",                      info.MicroInstr);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("start of uSequencer 1",         info.Comment);
    CHECK_EQUAL("TS01",                          info.WFTRef);
    CHECK_EQUAL("",                              info.SubsetPinsName);
    CHECK_EQUAL("mspgPins",                      info.USeqPinsName);
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_200M_Pins_Ins"),            info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);


    info = pat2.GetVectorInfoForDomain(24, "D_200M");
    CHECK_EQUAL("",                              info.Label);
    CHECK_EQUAL("0001",                          info.AliasData);
    CHECK_EQUAL("USEQ_END",                      info.MicroInstr);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("end of uSequencer 2",           info.Comment);
    CHECK_EQUAL("TS01",                          info.WFTRef);
    CHECK_EQUAL("",                              info.SubsetPinsName);
    CHECK_EQUAL( StringS("mspgPins"),            info.USeqPinsName );
    CHECK_EQUAL("mspgPins",  info.USeqPinsName);
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_200M_Pins_Ins"),            info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);

    info = pat.GetVectorInfoForDomain(15, "D_100M");
    CHECK_EQUAL( 56, pat.GetNumberOfVectorsForDomain("D_100M") );
    CHECK_EQUAL( true, pat.DeleteVectorForDomain(15, "D_100M") );
    CHECK_EQUAL( 55, pat.GetNumberOfVectorsForDomain("D_100M") );

    CHECK_EQUAL( true, pat.InsertVectorForDomain(15, "D_100M") );
    CHECK_EQUAL( 56, pat.GetNumberOfVectorsForDomain("D_100M") );

    CHECK_EQUAL( true, pat.SetAliasDataForDomain(15, info.AliasData, "D_100M") );
    CHECK_EQUAL( info.AliasData, pat.GetAliasDataForDomain(15, "D_100M") );

    CHECK_EQUAL( 0, pat.GetNumberOfLabelsForDomain(38, "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(16, "D_100M") );


    // check MTD label methods

    CHECK_EQUAL( "LabelC2", pat.GetLabelForDomain(16, 0, "D_100M") );

    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "temp", "D_100M") );
    CHECK_EQUAL( "temp", pat.GetLabelForDomain(16, 0, "D_100M") );

    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 1, "temp2", "D_100M") );
    CHECK_EQUAL( "temp", pat.GetLabelForDomain(16, 0, "D_100M") );
    CHECK_EQUAL( "temp2", pat.GetLabelForDomain(16, 1, "D_100M") );
    CHECK_EQUAL( 2, pat.GetNumberOfLabelsForDomain(16, "D_100M") );

    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "", "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(16, "D_100M") );
    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "", "D_100M") );
    CHECK_EQUAL( 0, pat.GetNumberOfLabelsForDomain(16, "D_100M") );

    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "LabelC2", "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(16, "D_100M") );
    CHECK_EQUAL( "LabelC2", pat.GetLabelForDomain(16, 0, "D_100M") );

    // set the same label again, this should do nothing (leave the labels alone)
    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "LabelC2", "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(16, "D_100M") );
    CHECK_EQUAL( "LabelC2", pat.GetLabelForDomain(16, 0, "D_100M") );

    // Move LableC2 from vector 16 to vector 32
    CHECK_EQUAL( true, pat.SetLabelForDomain(32, 0, "LabelC2", "D_100M") );
    CHECK_EQUAL( 0, pat.GetNumberOfLabelsForDomain(16, "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(32, "D_100M") );
    CHECK_EQUAL( "LabelC2", pat.GetLabelForDomain(32, 0, "D_100M") );

    // delete label at location 32
    CHECK_EQUAL( true, pat.SetLabelForDomain(32, 0, UTL_VOID, "D_100M") );
    CHECK_EQUAL( 0, pat.GetNumberOfLabelsForDomain(32, "D_100M") );

    // put the label back to location 16
    CHECK_EQUAL( true, pat.SetLabelForDomain(16, 0, "LabelC2", "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(16, "D_100M") );
    CHECK_EQUAL( "LabelC2", pat.GetLabelForDomain(16, 0, "D_100M") );

    // Modify labels on Domain D_50M
    CHECK_EQUAL( true, pat.SetLabelForDomain(19, 0, "LabelNew", "D_50M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(19, "D_50M") );
    CHECK_EQUAL( "LabelNew", pat.GetLabelForDomain(19, 0, "D_50M") );
    
    // move LabelNew to location
    CHECK_EQUAL( true, pat.SetLabelForDomain(14, 0, "LabelNew", "D_50M") );
    CHECK_EQUAL( 0, pat.GetNumberOfLabelsForDomain(19, "D_50M") );
    CHECK_EQUAL( 1, pat.GetNumberOfLabelsForDomain(14, "D_50M") );
    CHECK_EQUAL( "LabelNew", pat.GetLabelForDomain(14, 0, "D_50M") );


    CHECK_EQUAL( true, pat.AddSyncRefNameForDomain("Sync1", "D_100M") );
    CHECK_EQUAL( 1, pat.GetNumberOfSyncRefsForDomain("D_100M") );

    CHECK_EQUAL( " ", pat.GetSyncRefInstructionsForDomain(2, "D_100M") );
    CHECK_EQUAL( true, pat.SetSyncRefInstructionsForDomain(2, "T", "D_100M") );
    CHECK_EQUAL( "T", pat.GetSyncRefInstructionsForDomain(2, "D_100M") );
    CHECK_EQUAL( true, pat.SetSyncRefInstructionsForDomain(2, "", "D_100M") );
    CHECK_EQUAL( " ", pat.GetSyncRefInstructionsForDomain(2, "D_100M") );
    CHECK_EQUAL( true, pat.SetSyncRefInstructionsForDomain(2, "T", "D_100M") );
    CHECK_EQUAL( "T", pat.GetSyncRefInstructionsForDomain(2, "D_100M") );

    CHECK_EQUAL( "Sync1", pat.GetSyncRefNameForDomain(0, "D_100M") );
    CHECK_EQUAL( 0, pat.GetSyncRefIndexForDomain("Sync1", "D_100M") );

    CHECK_EQUAL( true, pat.AddSyncRefNameForDomain("Sync2", "D_100M") );
    CHECK_EQUAL( 2, pat.GetNumberOfSyncRefsForDomain("D_100M") );

    CHECK_EQUAL( true, pat.SetSyncRefInstructionForDomain(2, 1, "T", "D_100M") ); 
    CHECK_EQUAL( "T",  pat.GetSyncRefInstructionForDomain(2, 1, "D_100M") );

    CHECK_EQUAL( true, pat.SetSyncRefInstructionForDomain(2, 1, "R", "D_100M") ); 
    CHECK_EQUAL( true, pat.SetSyncRefInstructionForDomain(2, 1, "", "D_100M") ); 
    CHECK_EQUAL( " ",  pat.GetSyncRefInstructionForDomain(2, 1, "D_100M") );

    CHECK_EQUAL( true, pat.RemoveSyncRefNameForDomain("Sync2", "D_100M") );
    CHECK_EQUAL( true, pat.RemoveSyncRefNameForDomain("Sync1", "D_100M") );

    CHECK_EQUAL( 0, pat.GetNumberOfSyncRefsForDomain("D_100M") );

    CHECK_EQUAL("XXXXXX", pat.GetDefaultVectorForDomain("D_100M"));
    CHECK_EQUAL(true, pat.SetDefaultVectorForDomain("LLLLLL", "D_100M"));
    CHECK_EQUAL("LLLLLL", pat.GetDefaultVectorForDomain("D_100M"));
    CHECK_EQUAL(true, pat.SetDefaultVectorForDomain("XXXXXX", "D_100M"));


    int myVector = pat.GetLabelLocationForDomain("EditMe", "D_100M");

    CHECK_EQUAL(0, pat.AddPinRefNameForDomain(PIN_REF_REGSEND, "MyRegSend", "P000", "D_100M"));
    CHECK_EQUAL(0, pat.AddPinRefNameForDomain(PIN_REF_DSPSEND, "MyDspSend", "P001", "D_100M"));
    CHECK_EQUAL(0, pat.AddPinRefNameForDomain(PIN_REF_CAPTURE, "MyCapture", "P002", "D_100M"));
    CHECK_EQUAL(3, pat.GetNumberOfPinRefsForDomain("D_100M"));
    CHECK_EQUAL(0, pat.GetPinRefIndexForDomain("MyRegSend", "D_100M"));
    CHECK_EQUAL(1, pat.GetPinRefIndexForDomain("MyDspSend", "D_100M"));
    CHECK_EQUAL(2, pat.GetPinRefIndexForDomain("MyCapture", "D_100M"));

    CHECK_EQUAL(PIN_REF_REGSEND, pat.GetPinRefTypeForDomain(0, "D_100M"));
    CHECK_EQUAL(PIN_REF_DSPSEND, pat.GetPinRefTypeForDomain(1, "D_100M"));
    CHECK_EQUAL(PIN_REF_CAPTURE, pat.GetPinRefTypeForDomain(2, "D_100M"));

    CHECK_EQUAL("MyRegSend", pat.GetPinRefNameForDomain(0, "D_100M"));
    CHECK_EQUAL("MyDspSend", pat.GetPinRefNameForDomain(1, "D_100M"));
    CHECK_EQUAL("MyCapture", pat.GetPinRefNameForDomain(2, "D_100M"));

    PinML pin0("P000");
    PinML pin1("P001");
    PinML pin2("P002");
    CHECK_EQUAL(pin0, pat.GetPinRefPinsForDomain(0, "D_100M"));
    CHECK_EQUAL(pin1, pat.GetPinRefPinsForDomain(1, "D_100M"));
    CHECK_EQUAL(pin2, pat.GetPinRefPinsForDomain(2, "D_100M"));

    StringS pin_refs = pat.GetPinRefInstructionsForDomain(myVector, "D_100M");
    CHECK_EQUAL(true, pat.SetPinRefInstructionsForDomain(myVector, "HHN", "D_100M") );
    CHECK_EQUAL("HHN", pat.GetPinRefInstructionsForDomain(myVector, "D_100M"));
    CHECK_EQUAL("HOLD", pat.GetPinRefInstructionForDomain(myVector, 0, "D_100M"));
    CHECK_EQUAL("HOLD", pat.GetPinRefInstructionForDomain(myVector, 1, "D_100M"));
    CHECK_EQUAL("NEXT", pat.GetPinRefInstructionForDomain(myVector, 2, "D_100M"));
    CHECK_EQUAL(true, pat.SetPinRefInstructionsForDomain(myVector, pin_refs, "D_100M"));
    CHECK_EQUAL("   ", pat.GetPinRefInstructionsForDomain(myVector, "D_100M"));

    CHECK_EQUAL(true, pat.RemovePinRefNameForDomain("MyRegSend", "D_100M"));
    CHECK_EQUAL(0, pat.GetPinRefIndexForDomain("MyDspSend", "D_100M"));
    CHECK_EQUAL(1, pat.GetPinRefIndexForDomain("MyCapture", "D_100M"));

    CHECK_EQUAL(true, pat.SetPinRefInstructionForDomain(myVector, 1, "", "D_100M"));
    CHECK_EQUAL("", pat.GetPinRefInstructionForDomain(myVector, 1, "D_100M"));

    CHECK_EQUAL(true, pat.RemovePinRefNameForDomain("MyDspSend", "D_100M"));
    CHECK_EQUAL(true, pat.RemovePinRefNameForDomain("MyCapture", "D_100M"));

    CHECK_EQUAL("", pat.GetDefBackgroundAliasDataForDomain("D_100M"));
//    CHECK_EQUAL(true, pat.SetDefBackgroundAliasDataForDomain("XXXXXX", "D_100M"));
//    CHECK_EQUAL("XXXXXX", pat.GetDefBackgroundAliasDataForDomain("D_100M"));
    
    const char * test_Comments[10] = {"abcdefghijklmnopqrstuvwxyz","aBcDeFgHiJkLmNoPqRsTuVwXyZ","123456789",
        "abcdefghijklm 123456789","a b c d e f g 1234567","!@#$%^&*()-=_+,./<>?;':[]{}","","    ","test comment","    test comment"};
    const char * pat_domains[4] = {"D_50M", "D_80M", "D_100M", "D_200M"};
    StringS1D comments = test_Comments;
    StringS1D domains = pat_domains;
    StringS1D saved_Comments(comments.GetSize());
    
    for (int domain = 0; domain < domains.GetSize(); ++domain){
        for (int vector = 0; vector < comments.GetSize(); ++vector){
            //save original comments
            saved_Comments[vector] = pat.GetCommentForDomain(vector, domains[domain]);
            
            //set and check the test comments
            pat.SetCommentForDomain(vector, comments[vector], domains[domain]);
            StringS current_comment = pat.GetCommentForDomain(vector, domains[domain]);
            CHECK_EQUAL(current_comment, comments[vector]);
            CHECK_EQUAL(current_comment, pat.GetVectorInfoForDomain(vector, domains[domain]).Comment);
            
            //restore and verify original comments
            pat.SetCommentForDomain(vector, saved_Comments[vector], domains[domain]);
            current_comment = pat.GetCommentForDomain(vector, domains[domain]);
            CHECK_EQUAL(current_comment, saved_Comments[vector]);
            CHECK_EQUAL(current_comment, pat.GetVectorInfoForDomain(vector, domains[domain]).Comment);
        }
    }
}

TEST(MTDNegative)
{
    Pattern pat("VPatA_MTD"); CHECK(pat.Valid());

    // invalid domainIndex
    CHECK_EQUAL(UTL_VOID, pat.GetDomainName(5));
    CHECK_EQUAL(0,        pat.GetDomainRatio(6));
    CHECK_EQUAL(0,        pat.GetDomainRatio(7));

    // invalid dataRatioIndex
    CHECK_EQUAL(0,        pat.GetDataRatio(0, 3));

    // invalid domainName
    CHECK_EQUAL(0,        pat.GetNumberOfVectorsForDomain("D_500"));
    CHECK_EQUAL(-1,       pat.GetLabelLocationForDomain("label", "D_510"));
    CHECK_EQUAL("",       pat.GetVectorInfoForDomain(0, "D_520").Label);
    CHECK_EQUAL("",       pat.GetLabelForDomain(0, "D_530"));
    CHECK_EQUAL("",       pat.GetAliasDataForDomain(0, "D_540"));
    CHECK_EQUAL("",       pat.GetMicroInstructionForDomain(0, "D_550"));
    CHECK_EQUAL("",       pat.GetSubsetPinsNameForDomain(0, "D_560"));
    CHECK_EQUAL("",       pat.GetUSeqPinsNameForDomain(0, "D_560"));
    CHECK_EQUAL("",       pat.GetWFTRefNameForDomain(0, "D_570"));
    CHECK_EQUAL(false,    pat.SetAliasDataForDomain(0, "XXXX", "D_580"));
    CHECK_EQUAL(false,    pat.SetAliasDataForDomain(0, "P007", "L", "D_590"));
    CHECK_EQUAL(false,    pat.SetMicroInstructionForDomain(0, "RPT 4", "D_600"));
    CHECK_EQUAL(false,    pat.SetWFTRefNameForDomain(0, "TS02", "D_610"));
    CHECK_EQUAL("",       pat.GetAliasMapForDomain("D_620"));
    CHECK_EQUAL(UTL_VOID, pat.GetPinsForDomain(0, "D_630"));
    CHECK_EQUAL(false,    pat.AddSyncRefNameForDomain("Sync1", "D_1000M") );
    CHECK_EQUAL(0,        pat.GetNumberOfSyncRefsForDomain("D_1000M") );
    CHECK_EQUAL("",       pat.GetSyncRefInstructionsForDomain(2, "D_1000M") );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionsForDomain(2, "", "D_1000M") );
    CHECK_EQUAL("",       pat.GetSyncRefNameForDomain(0, "D_1000M") );
    CHECK_EQUAL(-1,       pat.GetSyncRefIndexForDomain("Sync1", "D_1000M") );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionForDomain(2, 0, "T", "D_1000M") ); 
    CHECK_EQUAL("",       pat.GetSyncRefInstructionForDomain(2, 0, "D_1000M") );
    CHECK_EQUAL(false,    pat.RemoveSyncRefNameForDomain("Sync2", "D_1000M") );
    CHECK_EQUAL(false, pat.RemovePinRefNameForDomain("MyReg", "D_100M"));  

    // invalid vector
    StringS domain("D_50M");
    CHECK_EQUAL("",       pat.GetVectorInfoForDomain(1000, domain).Label);
    CHECK_EQUAL("",       pat.GetLabelForDomain(1001, domain));
    CHECK_EQUAL("",       pat.GetAliasDataForDomain(1002, domain));
    CHECK_EQUAL("",       pat.GetMicroInstructionForDomain(1003, domain));
    CHECK_EQUAL("",       pat.GetSubsetPinsNameForDomain(1004, domain));
    CHECK_EQUAL("",       pat.GetUSeqPinsNameForDomain(1004, domain));
    CHECK_EQUAL("",       pat.GetWFTRefNameForDomain(1005, domain));
    CHECK_EQUAL(false,    pat.SetAliasDataForDomain(1006, "XXXX", domain));
    CHECK_EQUAL(false,    pat.SetAliasDataForDomain(1007, "P007", "L", domain));
    CHECK_EQUAL(false,    pat.SetMicroInstructionForDomain(1008, "RPT 4", domain));
    CHECK_EQUAL(false,    pat.SetWFTRefNameForDomain(1009, "TS02", domain));
    CHECK_EQUAL(UTL_VOID, pat.GetPinsForDomain(1010, domain));
    CHECK_EQUAL(false,    pat.DeleteVectorForDomain(-1, domain));
    CHECK_EQUAL(false,    pat.DeleteVectorForDomain(1011, domain));
    CHECK_EQUAL(false,    pat.InsertVectorForDomain(-1, domain));
    CHECK_EQUAL(false,    pat.InsertVectorForDomain(30, domain));
    CHECK_EQUAL(false,    pat.GetNumberOfLabelsForDomain(-1, domain));
    CHECK_EQUAL(false,    pat.GetNumberOfLabelsForDomain(30, domain));
    CHECK_EQUAL("",       pat.GetLabelForDomain(-1, domain));
    CHECK_EQUAL("",       pat.GetLabelForDomain(30, domain));
    CHECK_EQUAL(false,    pat.SetLabelForDomain(-1, 0, "", domain));
    CHECK_EQUAL(false,    pat.SetLabelForDomain(30, 0, "", domain));
    CHECK_EQUAL("",       pat.GetSyncRefInstructionsForDomain(-1, domain) );
    CHECK_EQUAL("",       pat.GetSyncRefInstructionsForDomain(30, domain) );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionsForDomain(-1, "", domain) );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionsForDomain(30, "", domain) ); 
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionForDomain(-1, 0, "T", domain) );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionForDomain(30, 0, "T", domain) ); 
    CHECK_EQUAL("",       pat.GetSyncRefInstructionForDomain(-1, 0, domain) );
    CHECK_EQUAL("",       pat.GetSyncRefInstructionForDomain(30, 0, domain) );
    CHECK_EQUAL(false, pat.SetPinRefInstructionsForDomain(-1, "HHN", "D_100M") ); // -ve
    CHECK_EQUAL(false, pat.SetPinRefInstructionsForDomain(60, "HHN", "D_100M") ); // -ve
    CHECK_EQUAL("", pat.GetPinRefInstructionsForDomain(-1, "D_100M") ); // -ve
    CHECK_EQUAL("", pat.GetPinRefInstructionsForDomain(60, "D_100M") ); // -ve

        // invalid index
    CHECK_EQUAL("",       pat.GetLabelForDomain(16, -1, "D_100M") );
    CHECK_EQUAL("",       pat.GetLabelForDomain(16, 1, "D_100M") );
    CHECK_EQUAL(false,    pat.SetLabelForDomain(16, -1, "temp", "D_100M") );
    CHECK_EQUAL(false,    pat.SetLabelForDomain(16, 2, "temp", "D_100M") );
    CHECK_EQUAL(false,    pat.SetLabelForDomain(16, 1, "", "D_100M") );
    CHECK_EQUAL("",       pat.GetSyncRefNameForDomain(10, "D_100M") );
    CHECK_EQUAL(false,    pat.SetSyncRefInstructionForDomain(2, 10, "T", "D_100M") ); 
    CHECK_EQUAL("",       pat.GetSyncRefInstructionForDomain(2, 10, "D_100M") );
    CHECK_EQUAL(PIN_REF_INVALID, pat.GetPinRefTypeForDomain(-1, "D_100M")); // -ve
    CHECK_EQUAL(PIN_REF_INVALID, pat.GetPinRefTypeForDomain(3, "D_100M")); // -ve
    CHECK_EQUAL("", pat.GetPinRefNameForDomain(-1, "D_100M")); // -ve
    CHECK_EQUAL("", pat.GetPinRefNameForDomain(3, "D_100M"));  // -ve
    CHECK_EQUAL(UTL_VOID, pat.GetPinRefPinsForDomain(-1, "D_100M")); // -ve
    CHECK_EQUAL(UTL_VOID, pat.GetPinRefPinsForDomain(3, "D_100M")); // -ve
    CHECK_EQUAL("", pat.GetPinRefInstructionForDomain(10, -1, "D_100M")); // -ve
    CHECK_EQUAL("", pat.GetPinRefInstructionForDomain(10, 3, "D_100M"));  // -ve
    CHECK_EQUAL(false, pat.SetPinRefInstructionForDomain(10, -1, "", "D_100M")); // -ve
    CHECK_EQUAL(false, pat.SetPinRefInstructionForDomain(10, 3, "", "D_100M"));  // -ve

    CHECK_EQUAL(-1, pat.GetPinRefIndexForDomain("MyRegSend", "D_100M"));
    // invalid pins
    CHECK_EQUAL("",       pat.GetAliasDataForDomain(0, "D_80M_Pins", domain));
    CHECK_EQUAL(false,    pat.SetAliasDataForDomain(0, "D_100M_Pins", "XXXX", domain));

    // pins not valid
    CHECK_EQUAL("",       pat.GetAliasDataForDomain(0, PinML(), domain));

    // no object
    Pattern pat2;
    CHECK_EQUAL(0,        pat2.GetPeriodRatio());
    CHECK_EQUAL(0,        pat2.GetNumberOfDomains());
    CHECK_EQUAL(UTL_VOID, pat2.GetDomainName(0));
    CHECK_EQUAL(0,        pat2.GetDomainRatio(0));
    CHECK_EQUAL(0,        pat2.GetNumberOfDataRatios(0));
    CHECK_EQUAL(0,        pat2.GetDataRatio(0, 0));
    CHECK_EQUAL(0,        pat2.GetNumberOfVectorsForDomain(domain));
    CHECK_EQUAL(-1,       pat2.GetLabelLocationForDomain("label", domain));
    CHECK_EQUAL("",       pat2.GetVectorInfoForDomain(0, domain).Label);
    CHECK_EQUAL("",       pat2.GetLabelForDomain(0, domain));
    CHECK_EQUAL("",       pat2.GetAliasDataForDomain(0, domain));
    CHECK_EQUAL("",       pat2.GetMicroInstructionForDomain(0, domain));
    CHECK_EQUAL("",       pat2.GetUSeqPinsNameForDomain(0, domain));
    CHECK_EQUAL("",       pat2.GetWFTRefNameForDomain(0, domain));
    CHECK_EQUAL(false,    pat2.SetAliasDataForDomain(0, "XXXX", domain));
    CHECK_EQUAL(false,    pat2.SetAliasDataForDomain(0, "AllOuts", "LLLL", domain));
    CHECK_EQUAL(false,    pat2.SetMicroInstructionForDomain(0, "RPT 4", domain));

    CHECK_EQUAL(false,    pat2.SetWFTRefNameForDomain(0, "TSet_Mix", domain));
    CHECK_EQUAL("",       pat2.GetAliasMapForDomain(domain));
    CHECK_EQUAL(UTL_VOID, pat2.GetPinsForDomain(0, domain));

    // no error msg cases
    CHECK_EQUAL(-1,       pat.GetLabelLocationForDomain("label", "D_50M"));
    CHECK_EQUAL(false,    pat.SetMicroInstructionForDomain(0, "MicroInstr", domain));

    // misc
    CHECK_EQUAL( false,   pat.AddSyncRefNameForDomain("", "D_1000M") );
    CHECK_EQUAL(-1,       pat.GetSyncRefIndexForDomain("Sync3", "D_100M") );
    CHECK_EQUAL(false,    pat.RemoveSyncRefNameForDomain("Sync2", "D_100M") );
    
}

TEST(NonMTDPattern)
{
    // test MTD APIs return correct values for non-MTD Pattern
    Pattern pat("MPatA"); CHECK(pat.Valid());

    CHECK_EQUAL(1,  pat.GetPeriodRatio());
    CHECK_EQUAL(1,  pat.GetNumberOfDomains());
    CHECK_EQUAL("", pat.GetDomainName(0));
    CHECK_EQUAL(1,  pat.GetDomainRatio(0));
    CHECK_EQUAL(1,  pat.GetNumberOfDataRatios(0));
    CHECK_EQUAL(1,  pat.GetDataRatio(0, 0));
    CHECK_EQUAL(40, pat.GetNumberOfVectorsForDomain("D_50M"));
    CHECK_EQUAL(39, pat.GetLabelLocationForDomain("last_vector_label_a", "D_50M"));

    PatternVectorInfo info = pat.GetVectorInfoForDomain(0, "D_50M");
    CHECK_EQUAL("first_vector_label_a",             info.Label);
    CHECK_EQUAL("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX", info.AliasData);
    CHECK_EQUAL("",                                 info.MicroInstr);
    CHECK_EQUAL("",                                 info.Triggers);
    CHECK_EQUAL("",                                 info.Comment);
    CHECK_EQUAL("TS01",                             info.WFTRef);
    CHECK_EQUAL("__DFSEG____MPatA_PinList__sh",     info.SubsetPinsName);
    CHECK_EQUAL( StringS(""),                       info.USeqPinsName );
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,            info.VectorType);
    CHECK_EQUAL(PinML("AllPins"),                   info.Pins);
    CHECK_EQUAL(PinML(),                            info.ScanBackgroundPins);

    CHECK_EQUAL("first_vector_label_a",             pat.GetLabelForDomain(0, "D_80M"));
    CHECK_EQUAL("HHHHLHHH11110111HHHHLHHH11110111", pat.GetAliasDataForDomain(8, ""));
    CHECK_EQUAL("RPT 3",                            pat.GetMicroInstructionForDomain(1, ""));
    CHECK_EQUAL("__DFSEG____MPatA_PinList__sh",     pat.GetSubsetPinsNameForDomain(0, ""));
    CHECK_EQUAL("",                                 pat.GetUSeqPinsNameForDomain(0, ""));
    CHECK_EQUAL("TS01",                             pat.GetWFTRefNameForDomain(1, ""));

    CHECK_EQUAL(true, pat.SetAliasDataForDomain(8, "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX", ""));
    CHECK_EQUAL("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX", pat.GetAliasDataForDomain(8, ""));
    CHECK_EQUAL(true,             pat.SetAliasDataForDomain(8, "AllOuts", "LLLLLLLL", ""));
    CHECK_EQUAL("LLLLLLLL",       pat.GetAliasDataForDomain(8, "AllOuts", ""));
    CHECK_EQUAL(true,             pat.SetMicroInstructionForDomain(1, "RPT 4", ""));
    CHECK_EQUAL("RPT 4",          pat.GetMicroInstructionForDomain(1, ""));
    CHECK_EQUAL(true,             pat.SetWFTRefNameForDomain(1, "TSet_Mix", ""));
    CHECK_EQUAL("TSet_Mix",       pat.GetWFTRefNameForDomain(1, ""));
    CHECK_EQUAL("LTXC_MSDMap",    pat.GetAliasMapForDomain("D_80M"));
    CHECK_EQUAL(PinML("AllPins"), pat.GetPinsForDomain(1, "D_80M"));
    
    CHECK_EQUAL("Test comment", pat.GetCommentForDomain(2, ""));
    CHECK_EQUAL("Test comment", pat.GetCommentForDomain(2, "test"));
    CHECK_EQUAL("Test comment", pat.GetCommentForDomain(2, "D_50M"));
    CHECK_EQUAL("Test comment", pat.GetCommentForDomain(2, "D_80M"));
    CHECK_EQUAL(true,           pat.SetCommentForDomain(2, "", ""));
    CHECK_EQUAL("", pat.GetCommentForDomain(2, ""));
    CHECK_EQUAL(true,           pat.SetCommentForDomain(2, "Test comment", ""));
    CHECK_EQUAL("Test comment", pat.GetCommentForDomain(2, ""));
}

TEST(NonMTDAPIs)
{
    // test existing non MTD APIs use the reference domain for the MTD pattern
    Pattern pat("VPatA_MTD"); CHECK(pat.Valid());

    CHECK_EQUAL(29,                              pat.GetNumberOfVectors());
    CHECK_EQUAL(0,                               pat.GetLabelLocation("LabelA"));
    CHECK_EQUAL(8,                               pat.GetLabelLocation("LabelA2"));

    PatternVectorInfo info = pat.GetVectorInfo(8);
    CHECK_EQUAL("LabelA2",                       info.Label);
    CHECK_EQUAL("HHHHHHHHHH",                    info.AliasData);
    CHECK_EQUAL("RPT 5",                         info.MicroInstr);
    CHECK_EQUAL("",                              info.Triggers);
    CHECK_EQUAL("D_50M frame 3",                 info.Comment);
    CHECK_EQUAL("TS02",                          info.WFTRef);
    CHECK_EQUAL("D_50M__VPatA_MTD_PinList__sh",  info.SubsetPinsName);
    CHECK_EQUAL( StringS(""),                    info.USeqPinsName );
    CHECK_EQUAL(PATTERN_VECTOR_PARALLEL,         info.VectorType);
    CHECK_EQUAL(PinML("D_50M_Pins"),             info.Pins);
    CHECK_EQUAL(PinML(),                         info.ScanBackgroundPins);

    CHECK_EQUAL("LabelA2",                       pat.GetLabel(8));
    CHECK_EQUAL("HHHHHHHHHH",                    pat.GetAliasData(8));
    CHECK_EQUAL("RPT 5",                         pat.GetMicroInstruction(8));
    CHECK_EQUAL("D_50M__VPatA_MTD_PinList__sh",  pat.GetSubsetPinsName(8));
    CHECK_EQUAL( StringS(""),                    pat.GetUSeqPinsName(8));
    CHECK_EQUAL("TS02",                          pat.GetWFTRefName(8));
    CHECK_EQUAL("LTXC_DigMap",                   pat.GetAliasMap());
    CHECK_EQUAL(PinML("D_50M_Pins"),             pat.GetPins(8));

    // negative test: existing APIs not allowed for the MTD pattern
    CHECK_EQUAL(false, pat.SetAliasData(8, "LLLLLLLLLL"));
    CHECK_EQUAL(false, pat.SetAliasData(8, "P000", "H"));
    CHECK_EQUAL(false, pat.SetMicroInstruction(8, "RPT 3"));
    CHECK_EQUAL(false, pat.SetWFTRefName(8, "TS01"));
    
    CHECK_EQUAL("", pat.GetComment(0));
    CHECK_EQUAL(false, pat.SetComment(0, ""));
    
    Pattern pat2("VPatA_MTD"); CHECK(pat.Valid());
}


// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("tc.una", "D96");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

