
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CFactory.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes ...
//             
//
// 02/01/05 EG: Created
//
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------


//#pragma hdrstop

#include "CFactory.h"
#include <memory>
#include <typeinfo>

using namespace std;

//---------------------------------------------------------------------------

/* Testing section */

class A
{
  public:
    virtual ~A(){}
};

class B : public A {};
class C : public A {};
class D : public C {};


/*********************************************************************
// in Singleton.h
class Singleton
{
public:
    static void Register ( char*, Singleton* );
    static Singleton* Instance ( );
protected:
    static Singleton* Lookup ( char* );
private:
    static Singleton* instance;
    static List < NameSingletonPair >* registry;
};

// in Singleton.C
Singleton* Singleton::instance = 0;
List < NameSingletonPair >* registry = new  List < NameSingletonPair >;

// Register adds a Singleton the registry
Singleton* Singleton::Instance ( )
{
    char* name = getenv ( "SINGLETON" ); // or whatever, read from DB,
etc...
    return ( Lookup ( name ) );
}

// Lookup searches registry for NameSinglePair matching
// char* argument and returns Singleton*

// in Baseclass.h
class Baseclass : public Single
{
public:
    Baseclass ( );
    // ...
};

// in Baseclass.C

static Baseclass base1;

Baseclass::Baseclass ( )
{
    Singleton::Register ( "Baseclass", this );
}

*****************************************************************/



//#pragma package(smart_init)
