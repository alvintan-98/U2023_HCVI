////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
// 
// Created: Hakob Nalbandyan
//
// Source: /vobs/src/4gl/class/WaferStorage/WaferStorage.cpp
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <string>

// Forward declarations
class EVO_WaferDescriptor;
class EVW_WaferPoint;

enum ReportType 
{
    SOFTWARE_BIN = 0,
    HARDWARE_BIN = 1,
    PASS_FAIL    = 2
};

class WaferStorage
{
public:
    WaferStorage(EVO_WaferDescriptor*, const char*);
    virtual ~WaferStorage() {}

    EVO_WaferDescriptor* GetWaferDescriptor() const 
    {
        return m_WaferDescriptor;
    }
    void SetWaferDescriptor(EVO_WaferDescriptor* waferDescriptor)
    {
        m_WaferDescriptor = waferDescriptor;
    }

    const char* GetStoragePath() const
    {
        return m_StoragePath.c_str();
    }
    void SetStoragePath(const char* path)
    {
        m_StoragePath = path ? path : "";
    }

    EVW_WaferPoint* GetWaferPoint(int, int);
    bool Write(std::string&, FILE*, const char*, std::string&);

    // Works only for SOFTWARE_BIN report type. 
    // HARDWARE_BIN and PASS_FAIL TBD
    // hnalband: SPR148569 - added two more "const char*"arguments for "ProductId" and "LotId"
    bool SaveInXml(const char*, const char*, const char*, ReportType, std::string&);
private:
    // Disallow copies of any kind at base-class level.
    WaferStorage(const WaferStorage& other);
    WaferStorage &operator=(const WaferStorage&);

    EVO_WaferDescriptor* m_WaferDescriptor;
    std::string m_StoragePath;
};

