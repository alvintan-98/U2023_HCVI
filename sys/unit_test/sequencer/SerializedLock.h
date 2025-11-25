//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#pragma once

class SerializedLock
{
public:
	SerializedLock(bool enable);
	~SerializedLock();

private:
    int fd;
};

