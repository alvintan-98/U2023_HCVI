#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////////
// Thor Auto Adapter
// Author: Ricky Setiawan
// Release: 20200210
///////////////////////////////////////////////////////////////////////////////////////

#include <linux/hiddev.h>

class ThorDIO
{
    public:
        static ThorDIO *getInstance();
        bool Open();
        void Close();
        bool Active();
        void Write(__u8 port, __u8 value);

    private:
        ThorDIO();
        int _descriptor;

        int Report(__u8 reportID, __u8* vals, int num_vals, int delay); 
};

class ThorAutoAdapter
{
    public:
        static ThorAutoAdapter *getInstance();

    private:
        ThorAutoAdapter();
        ThorDIO & THORDIO;
};

