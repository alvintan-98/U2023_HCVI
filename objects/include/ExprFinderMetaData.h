#pragma once

//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprFinderMetaData.h
// Created: Jul 13, 2012
// Description:
//

#include <Chrptr1dArray.hxx>


class ExprFinderListEntry : public BaseSharedObject
{
public:
  ExprFinderListEntry(const char *nm, bool select) 
    : entry(nm, BASE_SHMINFO), isSelected(select) { }
  ~ExprFinderListEntry() { entry.free(); }

  const char *GetEntry() const { return entry.dref(); }

  void SetSelected(bool select) { isSelected = select; }
  bool IsSelected() const { return isSelected; }

  void DebugDump(FILE *fout, int indent = 0) const;

private:
  sm_chrptr entry;
  bool isSelected;
};



class ExprFinderMetaData : public BaseSharedObject
{
public:
  enum FinderType { CALIBRATION = 0, 
                    PATTERN = 1, 
                    PATTERN_BURST = 2, 
                    SYNC_REFERENCE = 3,
                    SPEC = 4, 
                    NUM_TYPES = 5 };
  enum FinderAttributes { SINGLE_SELECTION = 0x0001, 
                          MULTIPLE_SELECTION = 0x0010, 
                          MULTI_COLUMN = 0x0100 };

  static FinderType StringToFinderType(const char *); // returns NUM_TYPES if invalid
  static const char* FinderTypeToString(FinderType);

  static FinderType IntToFinderType(int fType)
  { return ((fType >= CALIBRATION  && fType <= SPEC) ? (FinderType)fType : NUM_TYPES); }

  static FinderType GetInvalidFinderType() { return NUM_TYPES; }

  static bool FinderTypeIsValid(FinderType fType) 
  { return (fType >= CALIBRATION  && fType <= SPEC); }

  static bool IsFinderAttributeSet(int attrValue, FinderAttributes attr)
    { return (attrValue & attr); }

  ExprFinderMetaData(FinderType fType);
  ~ExprFinderMetaData();

  FinderType GetType() const { return finderType; }
  const char *GetTitle() const { return title.dref(); }
  const char *GetCaption(EVO_Test *test = NULL);

  int GetNumberOfLists() const { return listTitle.GetSize(); }

  // This checks if asking for the finder list requires a test object and if it does
  // it returns true, otherwise it returns false. When true and issueError is true,
  // it also issues an error.
  bool FinderRequiresTestObject(int which, bool issueError) const;

  // This API rebuilds the list when called
  ExprFinderListEntryArray* GetListEntries(int which, Expr *expr, EVO_Test *test = NULL);

  // GetNumberOfEntries rebuilds the list if rebuildList is true
  // GetEntry assumes that list has been built and returns what is in it
  int GetAttributes(int which) const;
  const char *GetAttributeString(int which) const;

  const char *GetListTitle(int which) const;
  const char *GetSelectedTitle() const { return selectedTitle.dref(); }
  const char *GetSelectedString() const;

  // select single entry
  void SetSelected(int whichList, int whichEntry);

  // select multiple entries
  void SetSelected(int whichList, int *whichEntries, int numEntries); 

  // returns true if the value selected or entered by the user needs single quotes
  // added to it before passing it to SetCellValue
  bool ValueNeedsQuotes() const;

  const char *ConvertSelectedForSetValue() const;

  void DebugDump(FILE *fout, int indent = 0) const;

private: 
  FinderType finderType;

  sm_chrptr title;
  sm_chrptr caption;
  IntArray attributes;
  ShmStringArray listTitle;
  sm_chrptr selectedTitle;
  ExprFinderListEntry2dArray listEntries;

  void DestroyListEntries(int which);

  ExprFinderListEntryArray* GetCalibrationListEntries(int which, Expr *expr);
  ExprFinderListEntryArray* GetPatternListEntries(int which, Expr *expr, EVO_Test *test);
  ExprFinderListEntryArray* GetPatternBurstListEntries(int which, Expr *expr, 
                                                       EVO_Test *test);
  ExprFinderListEntryArray* GetSyncReferenceListEntries(int which, Expr *expr, 
                                                        EVO_Test *test);
  ExprFinderListEntryArray* GetSpecListEntries(int which, Expr *expr);


  enum DefaultSelected { NO_DEFAULT_SELECTION, 
                         FIRST_ENTRY_IS_DEFAULT, 
                         LAST_ENTRY_IS_DEFAULT };
  ExprFinderListEntryArray* MakeListEntries(char **names, int which, 
                                            const char *selected, 
                                            DefaultSelected defSel);

};


class UTL_TMBaseExec;

class ExprFinderMetaObject : public BaseSharedObject {
public:
  ExprFinderMetaObject();
  ~ExprFinderMetaObject();

  const IntArray& GetMenuIndices() const { return menuIndices; }

  int NumFinders() const { return finders.LargestDefined() + 1; }
  void PutFinder(ExprFinderMetaData::FinderType fType);
  ExprFinderMetaData* GetFinder(ExprFinderMetaData::FinderType fType) const;
  ExprFinderMetaData* GetFinderAtIndex(int which) const;

  void DebugDump(FILE *fout, int indent = 0) const;

  // Null terminated list of strings to use in the finder menu
  static const char** GetMenuStrings();

private:
  ExprFinderMetaDataArray finders;
  IntArray menuIndices;
};


