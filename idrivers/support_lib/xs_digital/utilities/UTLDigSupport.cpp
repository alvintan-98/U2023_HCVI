
#include <rtts_stubs.h>
#include <register_names.h>
#include <dev/UTLDigitalSupport.h>
// #include <ALL_register_names.h>

using namespace UTL;

void evWrite(reg_names reg, const PinML &pins, const IntS &val)
{    
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRIntSIter irs1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irs1, 0);
	}
}
// tr_write_int(int32 register_name, int32 instance, int32 int_value, int32 security_code);


void evWrite(reg_names reg, const PinML &pins, const IntM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRIntMIter irm1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irm1, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const IntS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRIntS1DIter irs1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irs1d, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const IntM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRIntM1DIter irm1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irm1d, 0);
	}
}
//-------------------------------------------------------------------------------------------------------------------------------------

void evWrite(reg_names reg, const PinML &pins, const UnsignedS &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRUnsignedSIter urs1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urs1, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const UnsignedM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRUnsignedMIter urm1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urm1, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const UnsignedS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRUnsignedS1DIter urs1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urs1d, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const UnsignedM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRUnsignedM1DIter urm1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urm1d, 0);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------
void evWrite(reg_names reg, const PinML &pins, const FloatS &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRFloatSIter frs1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
	    tr_write_float(reg, ~((*pi1).GetInstance()), *frs1, 0);
	}
}
//void tr_write_float(int32 register_name, int32 instance, tr_float_t float_value, int32 security_code);

void evWrite(reg_names reg, const PinML &pins, const FloatM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRFloatMIter frm1(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frm1, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const FloatS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRFloatS1DIter frs1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frs1d, 0);
	}
}

void evWrite(reg_names reg, const PinML &pins, const FloatM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRFloatM1DIter frm1d(val, pi1);
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frm1d, 0);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evWrite(reg_names reg, const utl_IPinML &pins, const IntS &val)
{
    utl_IPinMLIter pi1;
    utl_IRIntSIter irs1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{		
		tr_write_int(reg, ~((*pi1).GetInstance()), *irs1, 0);
	}
}


void evWrite(reg_names reg, const utl_IPinML &pins, const IntM &val)
{
    utl_IPinMLIter pi1;
    utl_IRIntMIter irm1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irm1, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const IntS1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRIntS1DIter irs1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irs1d, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const IntM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRIntM1DIter irm1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *irm1d, 0);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evWrite(reg_names reg, const utl_IPinML &pins, const UnsignedS &val)
{
    utl_IPinMLIter pi1;
    utl_IRUnsignedSIter urs1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urs1, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const UnsignedM &val)
{
    utl_IPinMLIter pi1;
    utl_IRUnsignedMIter urm1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urm1, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const UnsignedS1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRUnsignedS1DIter urs1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urs1d, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const UnsignedM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRUnsignedM1DIter urm1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_int(reg, ~((*pi1).GetInstance()), *urm1d, 0);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------
void evWrite(reg_names reg, const utl_IPinML &pins, const FloatS &val)
{
    utl_IPinMLIter pi1;
    utl_IRFloatSIter frs1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frs1, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const FloatM &val)
{
    utl_IPinMLIter pi1;
    utl_IRFloatMIter frm1(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frm1, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const FloatS1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRFloatS1DIter frs1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frs1d, 0);
	}
}

void evWrite(reg_names reg, const utl_IPinML &pins, const FloatM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRFloatM1DIter frm1d(val, pi1);
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		tr_write_float(reg, ~((*pi1).GetInstance()), *frm1d, 0);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------

void evWrite(reg_names reg, const utl_PinSRec &rec, int val)
{
    tr_write_int(reg, ~(rec.GetInstance()), val, 0);
}

void evWrite(reg_names reg, const utl_PinSRec &rec, double val)
{
     tr_write_float(reg, ~(rec.GetInstance()), val, 0);
}

//*****************************************************************************************

void evRead(reg_names reg, const PinML &pins, IntS &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWIntSIter irws1(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*irws1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}
// int32 tr_read_int(tr_tpa_number tpa_number, int32 register_name, int32 instance, int32 *error_flag);

void evRead(reg_names reg, const PinML &pins, IntM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWIntMIter irwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*irwm1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const PinML &pins, IntS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWIntS1DIter irws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*irws1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const PinML &pins, IntM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWIntM1DIter irwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*irwm1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evRead(reg_names reg, const PinML &pins, UnsignedS &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWUnsignedSIter urws1(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*urws1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const PinML &pins, UnsignedM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWUnsignedMIter urwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*urwm1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const PinML &pins, UnsignedS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWUnsignedS1DIter urws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*urws1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const PinML &pins, UnsignedM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWUnsignedM1DIter urwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*urwm1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evRead(reg_names reg, const PinML &pins, FloatS &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWFloatSIter frws1(val, pi1); 
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*frws1 = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}
// tr_float_t tr_read_float(tr_tpa_number tpa_number, int32 register_name, int32 instance);

void evRead(reg_names reg, const PinML &pins, FloatM &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWFloatMIter frwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*frwm1 = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const PinML &pins, FloatS1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWFloatS1DIter frws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*frws1d = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const PinML &pins, FloatM1D &val)
{
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pi1;
    utl_IRWFloatM1DIter frwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = ipg1.Begin(); !pi1.End(); pi1++)
	{
		*frwm1d = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evRead(reg_names reg, const utl_IPinML &pins, IntS &val)
{
    utl_IPinMLIter pi1;
    utl_IRWIntSIter irws1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*irws1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, IntM &val)
{
    utl_IPinMLIter pi1;
    utl_IRWIntMIter irwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*irwm1 = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, IntS1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRWIntS1DIter irws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*irws1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, IntM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRWIntM1DIter irwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
			*irwm1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evRead(reg_names reg, const utl_IPinML &pins, UnsignedS &val)
{
    utl_IPinMLIter pi1;
    utl_IRWUnsignedSIter urws1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*urws1= tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, UnsignedM &val)
{
    utl_IPinMLIter pi1;
    utl_IRWUnsignedMIter urwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*urwm1= tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, UnsignedS1D &val)
{
    utl_IPinMLIter pi1;
     utl_IRWUnsignedS1DIter urws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*urws1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, UnsignedM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRWUnsignedM1DIter urwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*urwm1d = tr_read_int(TPA_0, reg, ~((*pi1).GetInstance()), &err_flag);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------

void evRead(reg_names reg, const utl_IPinML &pins, FloatS &val)
{
    utl_IPinMLIter pi1;
    utl_IRWFloatSIter frws1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*frws1 = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, FloatM &val)
{
    utl_IPinMLIter pi1;
    utl_IRWFloatMIter frwm1(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*frwm1 = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, FloatS1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRWFloatS1DIter frws1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*frws1d = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const utl_IPinML &pins, FloatM1D &val)
{
    utl_IPinMLIter pi1;
    utl_IRWFloatM1DIter frwm1d(val, pi1);
    int err_flag = 0;
    for (pi1 = pins.Begin(); !pi1.End(); pi1++)
	{
		*frwm1d = tr_read_float(TPA_0, reg, ~((*pi1).GetInstance()));
	}
}

void evRead(reg_names reg, const utl_PinSRec &rec, unsigned &val)
{
    int err_flag = 0;
    val = tr_read_int(TPA_0, reg, ~(rec.GetInstance()), &err_flag);
}

void evRead(reg_names reg, const utl_PinSRec &rec, double &val)
{
    int err_flag = 0;
    val = tr_read_float(TPA_0, reg, ~(rec.GetInstance()));
}
//**************************************************************************************

void evWrite(reg_names reg, int val)
{  
    tr_write_int(reg, ~0, val, 0);    // ~0 means global???
}


void evRead(reg_names reg, int &val)
{
    int err_flag = 0;

    val = tr_read_int(TPA_0, reg, ~0, &err_flag); 
}

//**************************************************************************************

void evDelay(double delay)
{

    double rem = delay;
    while (rem > 0.0) 
	{
		tr_write_float(TTDLY, ~0, (rem < 800e-3) ? rem : 800e-3, 0);
		rem -= 800e-3;
    }

}




