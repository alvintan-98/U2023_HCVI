////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <boost/assign/list_of.hpp>
#include <boost/array.hpp>
#include <boost/timer/timer.hpp>

#include "unit_test/LtxSutMacros.h"
#include "BaseObjSupport.h"
#include "Unison.h"

#include <stdlib.h>

class Timer
{
public:
    Timer(const char * txt, size_t runs = 1) : Header(txt),start(clock()),Runs(runs) { }
    ~Timer()
    {
        clock_t end = clock();

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
        std::cout << Header << std::endl << "-----------------" << std::endl;
        std::cout << "Elapsed: " << elapsed << std::endl;
        std::cout << "Per run: " << ((elapsed / Runs) * 1e9) << "ns" << std::endl << std::endl;
    }
private:
    const char * Header;
    size_t Runs;
    clock_t start;
    boost::timer::auto_cpu_timer t;
};

extern void ShmooDataTestSetup(UTL::ShmooData & data, boost::array<unsigned,4> const & dims, unsigned axisCount, std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > const & results);


TEST(ShmooDataResults)
{
    CHECK_EQUAL(10, LoadedSites.GetNumSites());
    CHECK_EQUAL(10, ActiveSites.GetNumSites());

    UTL::ShmooData my_data;

    // boost::array<unsigned,4> dims = {{1,100,100,1}};

    boost::array<unsigned,4> dims = {{1,10,10,1}};
    std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > results;
    ShmooDataTestSetup(my_data, dims, 2, results);

    size_t total_count = (dims[0]*dims[1]*dims[2]*dims[3]*ActiveSites.GetNumSites());
    std::cout << std::endl
            << "Dims: "
            << dims[0] << "x"
            << dims[1] << "x"
            << dims[2] << "x"
            << dims[3] << "x"
            << ActiveSites.GetNumSites() << " sites"
            << " = " << total_count << std::endl << std::endl;

    // Define the results. Lets have 10, TMResultM being there by default.
    for (unsigned minor_id = 1; minor_id < 10; ++minor_id)
    {
        char result_name[256];
        sprintf (result_name, "MyTest/%d/MyPins", minor_id);
        my_data.AddResult (result_name, ShmooData::VALUE_FloatM1D);
    }

    // This will be our dummy pins:
    PinML test_pins("P00 + P01 + P02");

    {
        Timer tm("Let's populate the plot", total_count);
        my_data.SetPinIndex(-1);
        for (unsigned y = 0; y < dims[2]; ++y)
        {
            my_data.SetAxisCoordinate (1, y);
            for (unsigned x = 0; x < dims[1]; ++x)
            {
                my_data.SetAxisCoordinate (0, x);

                // Set the results:
                my_data.SetValue (0, TMResultM(TM_PASS));
                for (unsigned result = 1; result < 10; ++result)
                {
                    FloatM1D meas_value(10, 1); // 10 pins
                    meas_value.SetValue(0, 1.1);
                    meas_value.SetUnits("V");
                    // ^^ let's include the construction of the value in the loop

                    my_data.SetValue (result, meas_value);
                    //^^ this should pick up the units automatically

                    my_data.SetPins (result, test_pins);
                }
            }
        }
    }

    // Measure the time from the "Let's populate the plot" comment to here and
    // divide it by 100x100x10x10 - 10 sites and 10 results - to get the per point
    // time.

    // Now let's do what the system will do to extract the data and time that,
    // too.

    // Get the result info:
    for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
    {
        const char *name = my_data.GetResultName (result);
        ShmooData::VALUE_TYPE type = my_data.GetResultType (result);
        PinML pins = my_data.GetPins  (result);
        if (type == ShmooData::VALUE_FloatM1D)
            const char *units = my_data.GetResultUnits (result);
    }

    {
        Timer tm("Get the values", total_count);
        for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
        {
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                for (unsigned z = 0; z <= my_data.GetMaxAxisCoordinate(2); ++z)
                {
                    for (unsigned y = 0; y <= my_data.GetMaxAxisCoordinate(1); ++y)
                    {
                        for (unsigned x = 0; x <= my_data.GetMaxAxisCoordinate(0); ++x)
                        {
                            if (!my_data.IsValueValid(0, *siter, x, y, z, pin_index))
                                continue;
                            TM_RESULT test_result = my_data.GetTestResultValue (0, *siter, x, y, z, pin_index);
                            // ^^ new method I'll be adding per your comment about not supporting other enums.
                            // Note that there can be more than one TMResultM results - some instrument statements return that -
                            // hence the result index as the first argument.

                            if (test_result == TM_PARAM_FAIL)
                            {
                                const char* error_message = my_data.GetErrorMessage(*siter, x, y, z, pin_index);
                            }
                            else
                            {
                                for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
                                {
                                    const double *pstart = NULL, *pstop = NULL;
                                    if (my_data.IsValueValid (result, *siter, x, y, z, pin_index))
                                        my_data.GetFloatArrayValue (pstart, pstop, result, *siter, x, y, z, pin_index);
                                    // ^^ the caller would normally check the result type and use the right method for the job.
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Please time the execution from "Get the values" comment to here.

    // The convenience use model for extracting the results into SVs will look like this:

    {
        Timer tm("Convenience model", total_count);
        for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
        {
            for (unsigned z = 0; z <= my_data.GetMaxAxisCoordinate(2); ++z)
            {
                for (unsigned y = 0; y <= my_data.GetMaxAxisCoordinate(1); ++y)
                {
                    for (unsigned x = 0; x <= my_data.GetMaxAxisCoordinate(0); ++x)
                    {
                        TMResultM test_result = my_data.GetValue (0, x, y, z, pin_index).GetEnumM();
                        if (!test_result.Valid())
                            continue;
                        else if (test_result.AnyEqual(TM_PARAM_FAIL))
                        {
                            const char* error_message = my_data.GetErrorMessage(SITE_1, x, y, z, pin_index);
                        }
                        else
                        {
                            for (unsigned result = 1; result < my_data.GetResultCount(); ++result)
                            {
                                BasicVar val = my_data.GetValue(result, x, y, z, pin_index);
                            }
                        }
                    }
                }
            }
        }
    }

    // Please time the convenience model as well.

    // Please provide the following per point numbers (100x100x10 sites in this
    // case where one point has 10 results and 9 of them have 10 pins) for speed
    // and memory footprint:
    // - for loading up the object, implemented with SV and non-SVs for storage
    // - for extracting the data into non-SV, implemented with non-SVs for storage
    // - I don't care about non-SV interface for SV storage.
    // - for extracting the data into SV, implemented with SV and non-SVs for storage

    // FYI, here is a ShmooData usage example emulating a linear search algorithm looking for one pass->fail transition:

    // Let's populate the plot:
    my_data.SetPinIndex(-1);
    for (unsigned y = 0; y < dims[2]; ++y)
    {
        my_data.SetAxisCoordinate (1, y);

        BoolM transition_occurred (false); // keep tabs on transitioned sites
        for (unsigned x = 0; x < dims[1]; ++x)
        {
            my_data.SetAxisCoordinate (0, x);

            // Post the result:
            TMResultM test_result = TMResultM((MATH.Rnd(FloatM()) + 0.5).GetIntM()); // TM_PASS = 0, TM_FAIL = 1
            my_data.SetValue(0, test_result);

            // Report pass->fail transitions:
            bool all_transitioned = true;
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                // Check for a new transition:
                if  (test_result[*siter] == TM_FAIL &&
                        !transition_occurred[*siter])
                {
                    transition_occurred[*siter] = true;
                    my_data.AddTransition (*siter, x, y);
                }
                // Check if there are sites that have not transitioned yet:
                if  (test_result[*siter] == TM_PASS &&
                        !transition_occurred[*siter])
                    all_transitioned = false;
            }
            // Bail out if all sites have transitioned:
            if (all_transitioned)
                break;
        }
    }

    // The results would be read as before. Here is how the transitions would be read:

    for (int pin_index = -1; pin_index <= my_data.GetMaxPinIndex(); ++pin_index)
    {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (unsigned z = 0; z <= my_data.GetMaxAxisCoordinate(2); ++z)
            {
                for (unsigned y = 0; y <= my_data.GetMaxAxisCoordinate(1); ++y)
                {
                    for (unsigned transition = 0; transition < my_data.GetNumberOfTransitions(*siter, y, z, pin_index); ++transition)
                    {
                        unsigned transition_x = my_data.GetTransitionCoordinate (transition, *siter, y, z, pin_index);
                    }
                }
            }
        }
    }
}

LOAD_OBJECTS_RUN_ALL("sites10.uno");