////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>

#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include "tr_sw_test.h"
#include <TestProg.hxx>

int tr_sw_test_program = 1;               /* indicates to sur_main that this is a test program. */
#define VERBOSE tr_sw_test_trace

struct UserMarkerEventStruct {
    int           index;
    UTL_StateType event;
    const char *  eventName;
};

struct UserFormatStruct {
    evWaveformFormatType  FmtType;
    const char *          FmtName;
    int                   numValidMarkers;
    UserMarkerEventStruct markerData[2];
} UserFormatTypesData[] = {
    { evwft_DriveFormat,   "UserDrvFmt", 2, { { 1, UTL_DR_H, "DrvHigh" },
                                              { 2, UTL_DR_L, "DrvLow"  } } },
    { evwft_CompareFormat, "UserCmpFmt", 2, { { 1, UTL_CP_H, "CmpHigh" },
                                              { 3, UTL_CP_D, "CmpData" } } }
};
int numUserFormatTypesData = sizeof (UserFormatTypesData) / sizeof (UserFormatStruct);

TEST(FormatSetTesting)
{
    const char* userFormatSetName = "UserFmtSet";

    SharedMemory::lock shmLock;

    {
        int num_builtin_ids = 0;
        int num_userdefined_ids = 0;
        VIntArray BuiltInIds (-1, 16, 16);
        VIntArray UserDefinedIds (-1, 16, 16);

        // Test 1 : Verify that there are no builtin formats 
        for (int ii = 0; ii < numUserFormatTypesData; ii++) {
            num_builtin_ids = EV_CURTP -> GetNumWaveformFormats (userFormatSetName, UserFormatTypesData[ii].FmtType, BuiltInIds);
            if (VERBOSE) fprintf (stderr, "\nVerifying %s built-in FormatIds\n", EV_NS(GetWaveformFormatTypeName (UserFormatTypesData[ii].FmtType)));
            CHECK (num_builtin_ids == 0);
        }

        // Test 2 : Verify different constructors
        UNO_FormatSet *UserFmtSet = new(BASE_SHMINFO) UNO_FormatSet (userFormatSetName);
        
        if (VERBOSE) fprintf (stderr, "\nVerifying default constructor\n");
        UNO_WaveformFormat *DefaultFmtPtr = new(BASE_SHMINFO) UNO_WaveformFormat (UserFmtSet);
        CHECK (DefaultFmtPtr != NULL);
        CHECK (DefaultFmtPtr -> Valid() == false);
        CHECK (DefaultFmtPtr -> GetFormatId () != EV_INVALID_WFFID);
        CHECK (DefaultFmtPtr -> GetWaveformFormatType () == evwft_InvalidFormat);
        CHECK (DefaultFmtPtr -> GetFormatName () == NULL);
        CHECK (DefaultFmtPtr -> GetNumEvents () == 1); // Entry event
        CHECK (DefaultFmtPtr -> IsUserDefined () == true);
        //DefaultFmtPtr->DebugDump();
        
        if (VERBOSE) fprintf (stderr, "\nVerifying constructor with name : \"UserFmt\"\n");
        UNO_WaveformFormat *NameFmtPtr = new(BASE_SHMINFO) UNO_WaveformFormat (UserFmtSet, "UserFmt", evwft_DriveFormat);
        CHECK (NameFmtPtr != NULL);
        CHECK (NameFmtPtr -> Valid() == true);
        CHECK (NameFmtPtr -> GetFormatId () != EV_INVALID_WFFID);
        CHECK (NameFmtPtr -> GetWaveformFormatType () == evwft_DriveFormat);
        CHECK (strcmp (NameFmtPtr -> GetFormatName (), "UserFmt") == 0);
        CHECK (NameFmtPtr -> GetNumEvents () == 1);
        CHECK (NameFmtPtr -> IsUserDefined () == true);
        NameFmtPtr->SetNumData("3");
        NameFmtPtr->SetAvailability(UNWF_IO_UNIDIRECT, "D96, FX (IOUnidirect)");
        NameFmtPtr->SetAvailability(UNWF_IO_BIDIRECT, "D96, FX (IOBidirect)");
        NameFmtPtr->SetEventName(0, "FirstEvent");
        NameFmtPtr->SetEvent(0, UNWF_IO_UNIDIRECT, UTL_DR_H);
        NameFmtPtr->SetEvent(0, UNWF_IO_BIDIRECT, UTL_DR_L);
        //NameFmtPtr->DebugDump(stderr,0);
        
        if (VERBOSE) fprintf (stderr, "\nVerifying WaveformFormat copy constructor : \"UserFmtClone\"\n");
        UNO_WaveformFormat *CloneFmtPtr = new(BASE_SHMINFO) UNO_WaveformFormat (UserFmtSet, "UserFmtClone");
        CHECK (CloneFmtPtr != NULL);
        //CloneFmtPtr->DebugDump();
        
        if (VERBOSE) fprintf (stderr, "\nVerifying FormatSet copy constructor : \"UserFmtSet\"\n");
        UNO_FormatSet *UserFmtSetClone = new(BASE_SHMINFO) UNO_FormatSet (*UserFmtSet);
        UserFmtSetClone->Rename("UserFmtSetClone");
        CHECK (UserFmtSetClone != NULL);
        UNO_WaveformFormat* AddedFmtPtr = UserFmtSetClone->AddFormat("AddedFmt");
        CHECK (AddedFmtPtr != NULL);
        UserFmtSetClone->DebugDump__vtl();
        CHECK (UserFmtSetClone->GetNumFormats() == 4);
        CHECK (UserFmtSetClone->GetFormat(3) == AddedFmtPtr);
        // UserFmtSetClone->Destruct();
        
        UNO_WaveformFormat* InsertedFmtPtr = UserFmtSet->AddFormat("InsertedFmt", 1);
        CHECK (InsertedFmtPtr != NULL);

        DefaultFmtPtr->SetWaveformFormatType(evwft_DriveFormat);
        InsertedFmtPtr->SetWaveformFormatType(evwft_CompareFormat);
        NameFmtPtr->SetWaveformFormatType(evwft_CompareFormat);
        CloneFmtPtr->SetWaveformFormatType(evwft_CompareFormat);

        UserFmtSet->DebugDump__vtl();
        if (VERBOSE) fprintf (stderr, "\nVerifying FormatSet Insert operation : \"UserFmtSet\"\n");
        CHECK (UserFmtSet->GetNumFormats() == 4);
        CHECK (UserFmtSet->GetFormat(0) == DefaultFmtPtr);
        CHECK (UserFmtSet->GetFormat(1) == InsertedFmtPtr);
        CHECK (UserFmtSet->GetFormat(2) == NameFmtPtr);
        CHECK (UserFmtSet->GetFormat(3) == CloneFmtPtr);
        
        CHECK (UserFmtSet->GetNumFormats(evwft_CompareFormat) == 3);
        CHECK (UserFmtSet->GetNumFormats(evwft_DriveFormat) == 1);
        
        CHECK (UserFmtSet->GetFormat(evwft_DriveFormat, 0) == DefaultFmtPtr);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 0) == InsertedFmtPtr);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 1) == NameFmtPtr);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 2) == CloneFmtPtr);
        
        CHECK (UserFmtSet->GetFormat(evwft_DriveFormat, -1) == 0);
        CHECK (UserFmtSet->GetFormat(evwft_DriveFormat, 1) == 0);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 3) == 0);

        if (VERBOSE) fprintf (stderr, "\nVerifying FormatSet Delete operation : \"UserFmtSet\"\n");
        UserFmtSet->RemoveFormat(evwft_CompareFormat, 1);
        //UserFmtSet->DebugDump__vtl();
        CHECK (UserFmtSet->GetNumFormats() == 3);
        CHECK (UserFmtSet->GetFormat(0) == DefaultFmtPtr);
        CHECK (UserFmtSet->GetFormat(1) == InsertedFmtPtr);
        CHECK (UserFmtSet->GetFormat(2) == CloneFmtPtr);
        
        UNO_WaveformFormat* InsertedFmtPtr2 = UserFmtSet->AddFormat("InsertedFmt2", evwft_CompareFormat, 0);
        CHECK (InsertedFmtPtr2 != NULL);
        CHECK (UserFmtSet->GetFormat(0) == DefaultFmtPtr);
        CHECK (UserFmtSet->GetFormat(1) == InsertedFmtPtr2);
        CHECK (UserFmtSet->GetFormat(2) == InsertedFmtPtr);
        CHECK (UserFmtSet->GetFormat(3) == CloneFmtPtr);
        
        CHECK (UserFmtSet->GetNumFormats(evwft_CompareFormat) == 3);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 0) == InsertedFmtPtr2);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 1) == InsertedFmtPtr);
        CHECK (UserFmtSet->GetFormat(evwft_CompareFormat, 2) == CloneFmtPtr);
        UserFmtSet->DebugDump__vtl();

        if (VERBOSE) fprintf (stderr, "\nVerifying constructor with same name, but other FormatSet : \"UserFmt\"\n");
        UNO_FormatSet *UserFmtSet_Other = new(BASE_SHMINFO) UNO_FormatSet ("UserFmtSet_Other");
        UNO_WaveformFormat *NameFmtOtherPtr = new(BASE_SHMINFO) UNO_WaveformFormat (UserFmtSet_Other, "UserFmt");
        CHECK (NameFmtOtherPtr != NULL);
        CHECK (NameFmtOtherPtr -> GetFormatId () != EV_INVALID_WFFID);
        CHECK (NameFmtOtherPtr -> GetWaveformFormatType () == evwft_InvalidFormat);
        CHECK (strcmp (NameFmtOtherPtr -> GetFormatName (), "UserFmt") == 0);
        CHECK (NameFmtOtherPtr -> GetNumEvents () == 1);
        CHECK (NameFmtOtherPtr -> IsUserDefined () == true);
        //NameFmtOtherPtr->DebugDump();


        // Test 3 : Verify Get/SetEvent () and Get/SetEventName() methods
        for (int ii = 0; ii < numUserFormatTypesData; ii++) {
            if (VERBOSE) fprintf (stderr, "\nVerifying constructor with name : %s, type : %s\n", UserFormatTypesData[ii].FmtName, EV_NS(GetWaveformFormatTypeName (UserFormatTypesData[ii].FmtType)));
            UNO_WaveformFormat *UserFmtPtr = new(BASE_SHMINFO) UNO_WaveformFormat (UserFmtSet, UserFormatTypesData[ii].FmtName, UserFormatTypesData[ii].FmtType);
            CHECK (UserFmtPtr != NULL);
            CHECK (UserFmtPtr -> GetFormatId () != EV_INVALID_WFFID);
            CHECK (UserFmtPtr -> GetWaveformFormatType () == UserFormatTypesData[ii].FmtType);
            CHECK (strcmp (UserFmtPtr -> GetFormatName (), UserFormatTypesData[ii].FmtName) == 0);
            CHECK (UserFmtPtr -> GetNumEvents () == 1);
            CHECK (UserFmtPtr -> IsUserDefined () == true);
            //UserFmtPtr->DebugDump();

            // Verify the TestProg lookup services
            const UNO_WaveformFormat *TestProgLookupByIdPtr = EV_CURTP -> GetWaveformFormatObject (UserFmtPtr -> GetFormatId ());
            CHECK (TestProgLookupByIdPtr == UserFmtPtr);
            const UNO_WaveformFormat *TestProgLookupByName = EV_CURTP -> GetWaveformFormatObject (userFormatSetName, UserFormatTypesData[ii].FmtName);
            CHECK (TestProgLookupByName == UserFmtPtr);

            if (VERBOSE) fprintf (stderr, "\nVerifying Set/GetEvent () and Set/GetEventName () for type : %s\n", EV_NS(GetWaveformFormatTypeName (UserFormatTypesData[ii].FmtType)));
            for (int jj = 0; jj < UserFormatTypesData[ii].numValidMarkers; jj++) {
                UserFmtPtr -> SetEvent (UserFormatTypesData[ii].markerData[jj].index, UNWF_IO_UNIDIRECT, UserFormatTypesData[ii].markerData[jj].event);
                UserFmtPtr -> SetEventName (UserFormatTypesData[ii].markerData[jj].index, UserFormatTypesData[ii].markerData[jj].eventName);
            }
            CHECK (UserFmtPtr -> GetNumEvents () == UserFormatTypesData[ii].markerData[UserFormatTypesData[ii].numValidMarkers - 1].index + 1);
            for (int jj = 0; jj < UserFormatTypesData[ii].numValidMarkers; jj++) {
                CHECK (UserFmtPtr -> GetEvent (UserFormatTypesData[ii].markerData[jj].index, UNWF_IO_UNIDIRECT) == UserFormatTypesData[ii].markerData[jj].event);
                CHECK (strcmp (UserFmtPtr -> GetEventName (UserFormatTypesData[ii].markerData[jj].index), UserFormatTypesData[ii].markerData[jj].eventName) == 0);
            }
        }

        // Test 4 : Verify that the Drive/Compare user formats have been created
        for (int ii = 0; ii < numUserFormatTypesData; ii++) {
            num_userdefined_ids = EV_CURTP -> GetNumWaveformFormats (userFormatSetName, UserFormatTypesData[ii].FmtType, UserDefinedIds);
            if (VERBOSE) fprintf (stderr, "\nVerifying %s user-defined FormatIds\n", EV_NS(GetWaveformFormatTypeName (UserFormatTypesData[ii].FmtType)));
            CHECK (num_userdefined_ids > 0);
            // Verify that they are really user-defined
            for (int jj = 0; jj < num_userdefined_ids; jj++) {
                EV_WFFid wffid (UserDefinedIds[jj]);
                CHECK (wffid.IsUserDefined () == true);
            }
            if (VERBOSE) {
                fprintf (stderr, "\nFormatType = %s, num_userdefined_ids = %d\n", EV_NS(GetWaveformFormatTypeName (UserFormatTypesData[ii].FmtType)), num_userdefined_ids);
                if (num_userdefined_ids > 0) {
                    fprintf (stderr, "\n    UserDefined { ");
                    for (int kk = 0; kk < num_userdefined_ids; kk++) {
                        if (kk > 0) {
                            fprintf (stderr, ", ");
                        }
                        EV_WFFid wffid (UserDefinedIds[kk]);
                        const char *fmtName = wffid.GetFormatName ();
                        fprintf (stderr, "(%d - %s)", UserDefinedIds[kk], EV_NS(fmtName));
                    }
                    fprintf (stderr, " }\n");
                }
            }
        }
    }

    CHECK (tr_cnt_malloc () == 0);
}


SIMPLE_RUN_ALL()

