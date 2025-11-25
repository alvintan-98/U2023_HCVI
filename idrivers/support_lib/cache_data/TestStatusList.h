#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
namespace UTL 
{
    class TestStatusList {
        bool _hasError;
    public:
        ~TestStatusList();
        TestStatusList();
        bool hasError();
        TestStatusList(const TestStatusList&);
        TestStatusList &operator=(const TestStatusList&);
    };
}
