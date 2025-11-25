//-----------------------------------------------------------------------------
/*
(c) Copyright 2003 Credence Systems Corporation, Inc., unpublished work.
This computer program includes Confidential, Proprietary Information
and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
reproduction is prohibited unless authorized in writing by an officer
of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#pragma once
#ifndef _RESULTCONSUMERHELPER_H_
#define _RESULTCONSUMERHELPER_H_
#define USE_stub_in_nt_dll
#include <string>
#include <ResultData_if.h>
#include <Exceptions_if.h>



bool expandElement(std::string const& data, Sapphire::CAP::ResultElement& element, std::string::size_type& pos);
void getStringSeq(std::string const& data, std::string::size_type currPos, Sapphire::lib::util::StringSeq& seq, std::string::size_type size);
void getDoubleSeq(std::string const& data, std::string::size_type startPos, Sapphire::lib::util::DoubleSeq& seq);
void getLongSeq(std::string const& data, std::string::size_type startPos, Sapphire::lib::util::LongSeq& seq);
void getBooleanSeq(std::string const& data, std::string::size_type startPos, Sapphire::lib::util::BooleanSeq& seq);
void getOctetSeq(std::string const& data, std::string::size_type startPos, Sapphire::lib::util::OctetSeq& seq);
bool getStringAttrValue(std::string const& data, Sapphire::CAP::ResultAttribute& attribute, std::string::size_type& pos, std::string::size_type dataSize, char indicator);
bool getNonStringAttrValue(std::string const& data, Sapphire::CAP::ResultAttribute& attribute, std::string::size_type& pos, std::string::size_type dataSize,  char indicator);
bool expandAttribute(std::string const& data, Sapphire::CAP::ResultAttribute& attribute, std::string::size_type& pos, std::string::size_type dataSize);
bool expandAttributeList(std::string const& data, Sapphire::CAP::ResultElement& element, std::string::size_type startPos);
bool expandElementList(std::string const& data, Sapphire::CAP::ResultElement& element, std::string::size_type& pos);
bool getElemValue(std::string const& data, Sapphire::CAP::ResultElement& element, std::string::size_type pos, std::string::size_type endPos);

#endif
