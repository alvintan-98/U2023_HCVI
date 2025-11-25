
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CFactory.h $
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
#ifndef do_classH
#define do_classH


#include "CException.h"
//#include "CSCGenericException.h"

#include <stdexcept>
#include <string>
#include <map>
#include <exception>
#include <iostream>



#define USE_TEMPLATE_FUNC   1


template <typename CBase>
class CProducer_
{
public:
   virtual ~CProducer_() {}

   virtual CBase* Produce() const=0;
};


template <typename CDerived, typename CBase>
class CProducer : public CProducer_<CBase>
{
public:
   virtual ~CProducer() {}

   virtual CDerived* Produce() const
   {
     return new CDerived;
   }
};


template <typename CBase>
class CFactory
{
private:
   typedef std::map < std::string, CProducer_<CBase> * > CProducers;
//  the following declaration is needed in order to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
   typedef typename CProducers::const_iterator PRODUCER_CONST_ITER;
   CProducers Producers;
public:
   virtual ~CFactory()
   {
     // Delete producers:
     PRODUCER_CONST_ITER i=Producers.begin();
     while(i!=Producers.end()){
       delete (*i).second;
       i++;
     }
   }
#if (USE_TEMPLATE_FUNC)
   template <typename CDerived> void Register(const std::string & string_ID)
#else
   void Register(const std::string &string_ID,CProducer_<CBase> *Creator)
#endif
   {
     PRODUCER_CONST_ITER i=Producers.find(string_ID);
     if(i!=Producers.end())
        throw std::invalid_argument(string_ID+" is already registered in factory.");
#if (USE_TEMPLATE_FUNC)
     Producers.insert(typename CProducers::value_type(string_ID, new CProducer<CDerived, CBase>()));
#else
     Producers.insert(CProducers::value_type(string_ID,Creator));
#endif
   }

   CBase* Produce(const std::string &string_ID) const
   {
     PRODUCER_CONST_ITER i=Producers.find(string_ID);
     if(i==Producers.end())
        throw std::invalid_argument(string_ID+" is not registered in factory.");
     return (*i).second->Produce();
   }
};


//---------------------------------------------------------------------------
#endif
