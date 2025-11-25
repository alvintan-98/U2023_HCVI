#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// derived from rf_lb_dio.h 2018-04-25 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    class RF32AutoCal_DIO : public LB_DIO {
        void _forceCompileErrorIfNotDefined() {}
    public:
        RF32AutoCal_DIO();
        virtual ~RF32AutoCal_DIO();

        bool Active(void);
        bool Open();
        void Close();
        void Write(int port, int value);
        bool ConnectDevice(const std::string &deviceName);

        RF32AutoCal_DIO(const RF32AutoCal_DIO&) = delete; // No copies
        RF32AutoCal_DIO &operator=(const RF32AutoCal_DIO&) = delete; // No assignment
    private:
        int _descriptor;
    };
};
