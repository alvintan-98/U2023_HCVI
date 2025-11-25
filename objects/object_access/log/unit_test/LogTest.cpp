////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  LogTest.cpp
// Created: Tuesday January 22, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/22       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <dev/UTLDriverManager.h>

// CONSTANT DECLARATION ********************************************************

static struct {
    const char *Name;
    SV_TYPE type;
    const char *Unit;
    double Vals[8];
} FloatSetups[] = {
    { "Float1", SV_FLOAT, "V",  { 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7 } },
    { "Float2", SV_FLOAT, "s",  { 2.0, 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7 } },
    { "Float3", SV_FLOAT, "A",  { 3.0, 3.1, 3.2, 3.3, 3.4, 3.5, 3.6, 3.7 } },
    { "Float4", SV_FLOAT, NULL, { 4.0, 4.1, 4.2, 4.3, 4.4, 4.5, 4.6, 4.7 } }
};


// TESTINT IMPLEMENTATION ******************************************************
TEST(Log)
{
   EV_CURTP->SetActiveLoadboard( TR_FindSymbol( "Site5" ));
   const char* name = "MyLog";
   const StringS sname(name);

   Log log( Log::Create( name ));
   CHECK( log.Valid() );
   Log log2( Log::Create( sname ));
   CHECK( log2.Valid() );
   Log log3( Log::Create());
   CHECK( log3.Valid() );
   CHECK_EQUAL( StringS( name ), log.GetName() );

   StringS title( "LogTesting" );
   log.SetTitle( title );
   CHECK_EQUAL( title, log.GetTitle() );

   CHECK_EQUAL( 0, log.GetNumberOfColumns() );

   struct LogInfo {
         const char* my_name;
         SV_TYPE     my_type;
         const char* my_unit;
   } logInfo[] = { { "Name", SV_STRING, NULL },
                   { "Time", SV_FLOAT,  "seconds" },
                   { "Pin",  SV_PIN,    NULL },
                   { NULL,   SV_TYPE_NONE, NULL } };

   unsigned total = 0;
   for( unsigned ii = 0; logInfo[ii].my_name; ++ii )
   {
      LogColumnInfo tmp = {0};
      tmp.Name  = logInfo[ii].my_name;
      tmp.Type  = logInfo[ii].my_type;
      tmp.Units = logInfo[ii].my_unit;
      log.SetColumnInfo( ii, tmp );
      ++total;
   }

   CHECK_EQUAL( total, log.GetNumberOfColumns() );

   for( unsigned ii = 0; logInfo[ii].my_name; ++ii )
   {
      LogColumnInfo tmp( log.GetColumnInfo( ii ));
      CHECK_EQUAL( logInfo[ii].my_name, tmp.Name );
      CHECK_EQUAL( logInfo[ii].my_type, tmp.Type );
      CHECK_EQUAL( logInfo[ii].my_unit, tmp.Units );
      CHECK_EQUAL( 0, log.GetNumberOfRows( ii ));
   }

   struct LogValue {
         const char* my_name;
         double      my_time;
         const char* my_pins[5];
   } logVal[] = { { "1",  0.1, { "PinGroup1", NULL, NULL, NULL, NULL } },
                  { "2",  0.5, { "P02", "P01", "P00", "P03", NULL } },
                  { "3",  1.1, { "P01", "P03", NULL, NULL, NULL } },
                  { NULL, 0.0, NULL } };

   BasicVar bval[] = { BasicVar( SV_STRING ),
                       BasicVar( SV_FLOAT ),
                       BasicVar( SV_PIN ),
                       UTL_VOID };

   for( unsigned rr = 0; logVal[rr].my_name; ++rr )
   {
      StringM str( logVal[rr].my_name );
      FloatM  val( logVal[rr].my_time );
      PinML   pin( logVal[rr].my_pins[0] );

      for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
      {
         str[*it] += logVal[rr].my_name;
         val[*it] += logVal[rr].my_time;
      }

      for( unsigned pp = 1; logVal[rr].my_pins[pp]; ++pp )
         pin += PinM( logVal[rr].my_pins[pp] );

      bval[0] = str; // Column 1 is string
      bval[1] = val; // Column 2 is float
      bval[2] = pin; // Column 3 is pin

      for( unsigned cc = 0; bval[cc].Valid(); ++cc )
      {
         log.SetValue( cc, rr, bval[cc] );
         CHECK_EQUAL(rr+1, log.GetNumberOfRows(cc));

         {
            log.Clear(cc,rr);
            CHECK_EQUAL(rr, log.GetNumberOfRows(cc));
         }

         log.SetValue( cc, rr, bval[cc] );
         CHECK_EQUAL( rr+1, log.GetNumberOfRows( cc ));

         BasicVar var( log.GetValue( cc, rr ));
         CHECK( var.Valid() );
         CHECK_EQUAL( bval[cc].GetType(), var.GetType() );

         FloatM  fvl( log.GetFloatValue( cc, rr ));
         IntM    ivl( log.GetIntValue( cc, rr ));
         PinML   pvl( log.GetPinValue( cc, rr ));
         StringM svl( log.GetStringValue( cc, rr ));

	// The following tests are very data sensitive. If they give you problems in the future please
 	// feel free to delete them. The tests below in FullTest represent end user usage.
         if (bval[cc].GetType() == SV_FLOAT)
            CHECK( fvl.Valid() );
         if (bval[cc].GetType() == SV_FLOAT)
            CHECK( ivl.Valid() );
         if (bval[cc].GetType() != SV_PIN)
            CHECK( svl.Valid() );

         switch( var.GetType() )
         {
            case SV_STRING:
            {
               const StringM org( bval[cc].GetStringM() );
               const StringM rst( var.GetStringM() );
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
               {
                  CHECK_EQUAL( org[*it], rst[*it] );
                  CHECK_EQUAL( org[*it], svl[*it] );
               }
            }
            break;

            case SV_FLOAT:
            {
               const FloatM org( bval[cc].GetFloatM() );
               FloatM rst( var.GetFloatM() );
               for( SiteIter it = ActiveSites.Begin(); !it.End(); ++it )
               {
                  CHECK_EQUAL( org[*it], rst[*it] );
                  CHECK_EQUAL( org[*it], fvl[*it] );
               }
            }
            break;

            case SV_PIN:
            {
               CHECK( pvl.Valid() );
               const PinML org( bval[cc].GetPinML() );
               PinML rst( var.GetPinML() );

               CHECK_EQUAL( org[0], rst[0] );
               CHECK_EQUAL( org[0], pvl[0] );
            }
            break;

            default:
               CHECK( !pvl.Valid() );
               break;
         }
      } // for each column
   }
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "MyLog";
    const StringS s1(name);
    Log o1;
    Log o2(name);
    Log o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    Log o4(Log::Find(name));
    Log o5(Log::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    Log o6(UTL_VOID);
    CHECK(!o6.Valid());
}

TEST(Create)
{
    {
        Log log( Log::Create( "MyLog1" ));
        CHECK( log.Valid() );
        Log log2( Log::Create( StringS("MyLog2") ));
        CHECK( log2.Valid() );
        Log log3( Log::Create());
        CHECK( log3.Valid() );
    }
    {
        Log log( CreateLog( "MyLog3" ));
        CHECK( log.Valid() );
        Log log2( CreateLog( StringS("MyLog4") ));
        CHECK( log2.Valid() );
        Log log3( CreateLog());
        CHECK( log3.Valid() );
    }
}

// *****************************************************************************

template<class SV, class BT> void StuffSVar(BasicVar &var, const BT &val)
{
    SV temp(val);
    var = temp;
}

template<class SV, class BT> void StuffMVar(BasicVar &var, const BT &val, const BT &offs)
{
    SV temp(val);
    if (var.GetConfig() == SV_SCALAR_M) {
	int cnt = 0;
	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	    if (cnt > 0)
		temp[*s1] = val + (offs * cnt);
	    cnt++;
	}
    }
    var = temp;
}

template<class SV, class BT> void StuffSVar(StringS &var, const int &val)
{
    char buff[100];
    sprintf(buff, "%d", val);
    StringS temp(buff);
    var = temp;
}

template<class SV, class BT> void StuffMVar(StringM &var, const int &val, const int &offs)
{
    char buff[100];
    sprintf(buff, "%d", val);
    StringM temp(buff);
    int cnt = 0;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	if (cnt > 0) {
	    sprintf(buff, "%d", val + (offs * cnt));
	    temp[*s1] = buff;
	}
	cnt++;
    }
    var = temp;
}

template<class SV, class BT> void StuffSVar(BoolS &var, const int &val)
{
    BoolS temp(bool(val & 1));
    var = temp;
}

template<class SV, class BT> void StuffMVar(BoolM &var, const int &val, const int &offs)
{
    BoolM temp(bool(val & 1));
    int cnt = 0;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	if (cnt > 0)
	    temp[*s1] = bool((val + (offs * cnt)) & 1);
	cnt++;
    }
    var = temp;
}

template<class SV, class BT> void CreateS1Col(Log &log, int col, int nrows, const char *name, SV_TYPE type, const char *units)
{
   LogColumnInfo LCI;
   LCI.Name = name;
   LCI.Type = type;
   LCI.Units = units;
   LCI.Siteless = true;
   log.SetColumnInfo(col, LCI);

   SV var;
   for (int ii = 0; ii < nrows; ii++) {
	StuffSVar<SV, BT>(var, BT(ii * 10));
	log.SetValue(col, ii, var);
   }
}

template<class SV, class BT> void CreateM1Col(Log &log, int col, int nrows, const char *name, SV_TYPE type, const char *units)
{
   LogColumnInfo LCI;
   LCI.Name = name;
   LCI.Type = type;
   LCI.Units = units;
   LCI.Siteless = false;
   log.SetColumnInfo(col, LCI);

   SV var;
   for (int ii = 0; ii < nrows; ii++) {
	StuffMVar<SV, BT>(var, BT(ii * 10), BT(1));
	log.SetValue(col, ii, var);
   }
}

template<class SV, class BT> void CreateS2Col(Log &log, int col, int nrows, const char *name, SV_TYPE type, const char *units)
{
   LogColumnInfo LCI;
   LCI.Name = name;
   LCI.Type = type;
   LCI.Units = units;
   LCI.Siteless = true;
   log.SetColumnInfo(col, LCI);

   SV var;
   for (int ii = 0; ii < nrows; ii++) {
	StuffSVar<SV, BT>(var, BT(ii * 10));
	log.SetValue(NO_SITES, col, ii, var);
   }
}

template<class MV, class SV, class BT> void CreateM2Col(Log &log, int col, int nrows, const char *name, SV_TYPE type, const char *units)
{
   LogColumnInfo LCI;
   LCI.Name = name;
   LCI.Type = type;
   LCI.Units = units;
   LCI.Siteless = false;
   log.SetColumnInfo(col, LCI);

   SV var;
   for (int ii = 0; ii < nrows; ii++) {
      for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
         StuffSVar<SV, BT>(var, BT((ii * 10) + (*s1 - SITE_1)));
         log.SetValue(*s1, col, ii, var);
      }
   }
}

TEST(FullTest)
{
    Log log(Log::Create("FullLog"));
    CHECK(log.Valid());

    int col = 0;
    int nrows = 20;
    CreateS1Col<StringS, int>(log, col++, nrows, "SString2", SV_STRING, NULL);
    CreateM1Col<StringM, int>(log, col++, nrows, "MString2", SV_STRING, NULL);
    CreateS1Col<FloatS, double>(log, col++, nrows, "SFloat2", SV_FLOAT, "s");
    CreateM1Col<FloatM, double>(log, col++, nrows, "MFloat2", SV_FLOAT, "V");
    CreateS1Col<IntS, int>(log, col++, nrows, "SInt2", SV_INT, NULL);
    CreateM1Col<IntM, int>(log, col++, nrows, "MInt2", SV_INT, NULL);
    CreateS1Col<UnsignedS, unsigned>(log, col++, nrows, "SUnsigned2", SV_UINT, NULL);
    CreateM1Col<UnsignedM, unsigned>(log, col++, nrows, "MUnsigned2", SV_UINT, NULL);
    CreateS1Col<BoolS, int>(log, col++, nrows, "SBool2", SV_BOOL, NULL);
    CreateM1Col<BoolM, int>(log, col++, nrows, "MBool2", SV_BOOL, NULL);
    CreateS2Col<StringS, int>(log, col++, nrows, "SString2", SV_STRING, NULL);
    CreateM2Col<StringM, StringS, int>(log, col++, nrows, "MString2", SV_STRING, NULL);
    CreateS2Col<FloatS, double>(log, col++, nrows, "SFloat2", SV_FLOAT, "s");
    CreateM2Col<FloatM, FloatS, double>(log, col++, nrows, "MFloat2", SV_FLOAT, "V");
    CreateS2Col<IntS, int>(log, col++, nrows, "SInt2", SV_INT, NULL);
    CreateM2Col<IntM, IntS, int>(log, col++, nrows, "MInt2", SV_INT, NULL);
    CreateS2Col<UnsignedS, unsigned>(log, col++, nrows, "SUnsigned2", SV_UINT, NULL);
    CreateM2Col<UnsignedM, UnsignedS, unsigned>(log, col++, nrows, "MUnsigned2", SV_UINT, NULL);
    CreateS2Col<BoolS, int>(log, col++, nrows, "SBool2", SV_BOOL, NULL);
    CreateM2Col<BoolM, BoolS, int>(log, col++, nrows, "MBool2", SV_BOOL, NULL);

    CHECK(log.GetNumberOfColumns() == col);
    int ii = 0;
    for (ii = 0; ii < log.GetNumberOfColumns(); ii++) {
	CHECK(log.GetColumnInfo(ii).Siteless == ((ii & 1) ? false : true));
	CHECK(log.GetNumberOfRows(ii) == nrows);
        if (log.GetColumnInfo(ii).Siteless == true)
          CHECK(log.GetNumberOfRows(NO_SITES, ii) == nrows);
        else {
          for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
             CHECK(log.GetNumberOfRows(*s1, ii) == nrows);
        }
    }
    int half = col / 2;
    for (ii = 0; ii < half; ii++) {
	for (int zz = 0; zz < log.GetNumberOfRows(ii); zz++) {
	    CHECK(log.GetValue(ii, zz) == log.GetValue(ii + half, zz));
	    BasicVar BV = log.GetValue(ii, zz);
	    SV_TYPE type = BV.GetType();
            SV_CONFIG config = BV.GetConfig();
            switch(type) {
               case SV_FLOAT:
	       {
	          if (config == SV_SCALAR_S)
		     CHECK(log.GetFloatValue(NO_SITES, ii, zz) == log.GetFloatValue(NO_SITES, ii + half, zz));
		  else {
		     CHECK(log.GetFloatValue(ii, zz) == log.GetFloatValue(ii + half, zz));
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		        CHECK(log.GetFloatValue(*s1, ii, zz) == log.GetFloatValue(*s1, ii + half, zz));
		  }
	       }
	       break;
	       case SV_INT:
	       {
	          if (config == SV_SCALAR_S)
		     CHECK(log.GetIntValue(NO_SITES, ii, zz) == log.GetIntValue(NO_SITES, ii + half, zz));
		  else {
		     CHECK(log.GetIntValue(ii, zz) == log.GetIntValue(ii + half, zz));
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		        CHECK(log.GetIntValue(*s1, ii, zz) == log.GetIntValue(*s1, ii + half, zz));
		  }
	       }
	       break;
	       case SV_UINT:
	       {
	          if (config == SV_SCALAR_S)
		     CHECK(log.GetUnsignedValue(NO_SITES, ii, zz) == log.GetUnsignedValue(NO_SITES, ii + half, zz));
		  else {
		     CHECK(log.GetUnsignedValue(ii, zz) == log.GetUnsignedValue(ii + half, zz));
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		        CHECK(log.GetUnsignedValue(*s1, ii, zz) == log.GetUnsignedValue(*s1, ii + half, zz));
		  }
	       }
	       break;
	       case SV_BOOL:
	       {
	          if (config == SV_SCALAR_S)
		     CHECK(log.GetBoolValue(NO_SITES, ii, zz) == log.GetBoolValue(NO_SITES, ii + half, zz));
		  else {
		     CHECK(log.GetBoolValue(ii, zz) == log.GetBoolValue(ii + half, zz));
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		        CHECK(log.GetBoolValue(*s1, ii, zz) == log.GetBoolValue(*s1, ii + half, zz));
		  }
	       }
	       break;
	       case SV_STRING:
	       {
	          if (config == SV_SCALAR_S)
		     CHECK(log.GetStringValue(NO_SITES, ii, zz) == log.GetStringValue(NO_SITES, ii + half, zz));
		  else {
		     CHECK(log.GetStringValue(ii, zz) == log.GetStringValue(ii + half, zz));
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
		        CHECK(log.GetStringValue(*s1, ii, zz) == log.GetStringValue(*s1, ii + half, zz));
		  }
	       }
	       break;
	       case SV_PIN:
	       {
	       }
	       break;
	       default:
	          break;
            }
	    if (type != SV_BOOL) {
                if (config == SV_SCALAR_S)
	    	   CHECK(log.FindRow(ii, BV) == zz);
                else {
		     for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                        CHECK(log.FindRow(ii, BV, *s1) == zz);
                }
	    }
	}
    }
    log.Clear(half, -1);		// clear all the rows in middle column
    for (ii = 0; ii < half; ii++) {
       for (int zz = 0; zz < log.GetNumberOfRows(ii); zz++) {
          if (ii == 0) {
             CHECK(log.GetValue(ii, zz) != log.GetValue(ii + half, zz));
             CHECK(log.GetValue(ii + half, zz) == UTL_VOID);
	   }
	   else
              CHECK(log.GetValue(ii, zz) == log.GetValue(ii + half, zz));
       }
    }
    int half_row = nrows / 2;
    log.Clear(-1, half_row);		// clear all the columns in middle row
    for (ii = 0; ii < col; ii++) {
       BasicVar temp = log.GetValue(ii, half_row);
       if (temp.GetType() == SV_STRING) {
          if (temp.GetConfig() == SV_SCALAR_S)
             CHECK(temp.GetStringS().Length() < 1);
       }
       else
          CHECK(temp == UTL_VOID);
    }
    log.Clear(-1, nrows - 1);		// clear all the columns in the last row
    for (ii = 0; ii < col; ii++) {
       if (ii != half) {
          CHECK(log.GetNumberOfRows(ii) == (nrows - 1));
          if (log.GetColumnInfo(ii).Siteless == true)
             CHECK(log.GetNumberOfRows(NO_SITES, ii) == (nrows - 1));
          else {
             for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                CHECK(log.GetNumberOfRows(*s1, ii) == (nrows - 1));
          }
       }
    }
    log.Clear(-1, -1);
    for (ii = 0; ii < col; ii++) {
        CHECK(log.GetNumberOfRows(ii) == 0);
    }
}

// *****************************************************************************

bool PreSetup(void)
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();
#endif

    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP( "Log.uno", PreSetup );
