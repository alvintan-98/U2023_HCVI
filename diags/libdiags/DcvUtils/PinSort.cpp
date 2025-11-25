////////////////////////////////////////////////////////////////////////////////
//  File:        PinSort.cpp
//
//  Contains implementation of utility in /vobs/diags/include/dev/PinSort.h
////////////////////////////////////////////////////////////////////////////////

#include "PinSort.h"

EV_Pgid  SortUnisonPinsByEnvisionOrder(const utl_IPinML& iPins)
{
	UTL_RESOURCE_MANAGER* rm = UTL_RESOURCE_MANAGER::instance();

	utl_IPinMLIter piter;
	int count = iPins.GetNumPins();
	int insance_array[count];
	int index_array[rm->GetMaxResource()];
	int tmp_array[count];
	int index = 0;

	for (piter = iPins.Begin(); !piter.End(); piter++)
	{
		insance_array[index] = rm->GetInstance((*piter).GetResource());
		index_array[insance_array[index]] = (*piter).GetPinIndex();
		++index;
	}

	SortInsances(insance_array, tmp_array, 0, count - 1);

	EV_Pgid ev_pins;
	ev_pins.Allocate();
	for (int i = 0; i < count; ++i)
	{
		piter = iPins.Begin(index_array[insance_array[i]]);
		ev_pins += (*piter).GetPgid();
	}

	return ev_pins;
}

void SortInsances(int* a, int* b, int begin, int end)
{
    int mean = (begin + end) / 2;

    if(begin < end)
    {
    	SortInsances(a, b, begin, mean);
    	SortInsances(a, b, mean+1, end);
    	Merge(a, b, begin, mean, end);
    }
}

void Merge(int* a, int* b, int begin, int mean, int end)
{
    int h,i,j,k;
    h = begin;
    i = begin;
    j = mean+1;

    while((h <= mean) && (j <= end))
    {
        if(a[h] <= a[j])
        {
            b[i] = a[h];
            h++;
        }
        else
        {
            b[i] = a[j];
            j++;
        }
        i++;
    }

    if(h > mean)
    {
        for(k = j; k <= end; ++k)
        {
            b[i] = a[k];
            ++i;
        }
    }
    else
    {
        for(k = h; k <= mean; ++k)
        {
            b[i] = a[k];
            ++i;
        }
    }

    for(k = begin; k <= end; ++k)
    	a[k] = b[k];
}
