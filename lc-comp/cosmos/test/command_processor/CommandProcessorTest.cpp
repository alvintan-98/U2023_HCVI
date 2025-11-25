#include "cosmlib/command_processor/CommandProcessor.h"
#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/thread_support/Mutex.h"
#include <time.h>
#include <iostream>

using namespace LTXC;
using namespace Cosmos;

//------------------------------------------------------------------------------
// This command demonstrates input-output data.
class Command1: public Command
{
    int& DataRef;
    
    // The Execute method is private for robustness.    
    void Execute ()
    {DataRef = 100;}
    
public:
    // No public write access to the members is provided for robustness.
    Command1 (int& data_ref): 
        DataRef (data_ref) {}
};

// This command demonstrates input and output data.
class Command2: public Command
{
    int 	InputData;
    int 	OutputData;
    Mutex	Mtx;

    // The Execute method is private for robustness.    
    void Execute ()
    {
        Mutex::Lock lock(Mtx);
        OutputData = InputData + 100;
    }

public:
	// No public write access to the members is provided for robustness.
    Command2 (int input_data): 
        InputData (input_data) {}

    int GetOutputData()
    {
        Mutex::Lock lock(Mtx);
        return OutputData;
    }
};
    
//------------------------------------------------------------------------------
class BasicTest: public Cosmos::UnitTest 
{
public:
    void Run()
    {
		std::cout << "Basic test..." << std::endl;
        CommandProcessor processor;
        
        // Queue command with reference and test deletion in the other thread.
        int Value = 0;
        {
            Command::Pointer<Command1> pCmd1(new Command1(Value));
            processor.QueueCommand (pCmd1);
        }
        
        // Queue command with data:
        Command::Pointer<Command2> pCmd2(new Command2(5));
        processor.QueueCommand (pCmd2);

        // We won't wait for command 1.

        // Wait for Command2
        pCmd2->WaitForCompletion();
        UT_CONFIRM (pCmd2->GetOutputData() == 105);
        
        // Try this operator too
        UT_CONFIRM ((*pCmd2).GetOutputData() == 105);
        
        // Check the result of Command1:
        UT_CONFIRM (Value == 100);
    }
};

//------------------------------------------------------------------------------
// This command returns the Epoch time in seconds.
class GetTimeCommand: public Command
{
    double 	T;
    Mutex	Mtx;

    // The Execute method is private for robustness.    
    void Execute ()
    {
        timespec ts;
        clock_gettime (CLOCK_REALTIME, &ts);
        Mutex::Lock lock(Mtx);
        T = ts.tv_sec + ts.tv_nsec/1.0e9;
    }
    
public:
    double Time()
    {
        Mutex::Lock lock(Mtx);
        return T;
    }
};

// This is a dummy command.
class DummyCommand: public Command
{
    void Execute ()
    {}
};

class PerformanceTest: public Cosmos::UnitTest 
{
public:
    void Run()
    {
		std::cout << std::endl << "Performance measurements..." << std::endl;

        double t1, t2;
        timespec ts1, ts2;
        CommandProcessor processor;
        
		// Measure gettime overhead:
        clock_gettime (CLOCK_REALTIME, &ts1);
        t1 = ts1.tv_sec + ts1.tv_nsec/1.0e9;
        clock_gettime (CLOCK_REALTIME, &ts2);
        t2 = ts2.tv_sec + ts2.tv_nsec/1.0e9;
        double gettime_overhead = t2 - t1;
		//std::cout << " Clock_gettime overhead, us: " << 
        //	gettime_overhead*1e6 << std::endl;

        // Measure the queue overhead time:
        clock_gettime (CLOCK_REALTIME, &ts1);
        t1 = ts1.tv_sec + ts1.tv_nsec/1.0e9;
        processor.QueueCommand (new DummyCommand());
        clock_gettime (CLOCK_REALTIME, &ts2);
        t2 = ts2.tv_sec + ts2.tv_nsec/1.0e9;
		std::cout << " QueueCommand overhead, us: " << 
        	(t2 - t1 - gettime_overhead)*1e6 << std::endl;
        
        // Measure execution overhead time:
        Command::Pointer<GetTimeCommand> pCmd1(new GetTimeCommand());
        Command::Pointer<GetTimeCommand> pCmd2(new GetTimeCommand());
        processor.QueueCommand (pCmd1);
        processor.QueueCommand (pCmd2);
        pCmd2->WaitForCompletion();
		std::cout << " Command execution overhead, us: " << 
        	(pCmd2->Time() - pCmd1->Time() - gettime_overhead)*1e6 << std::endl;

        // Measure total overhead time
        clock_gettime (CLOCK_REALTIME, &ts1);
        t1 = ts1.tv_sec + ts1.tv_nsec/1.0e9;
        Command::Pointer<DummyCommand> pCmd3(new DummyCommand());
        processor.QueueCommand (pCmd3);
        pCmd3->WaitForCompletion();
        clock_gettime (CLOCK_REALTIME, &ts2);
        t2 = ts2.tv_sec + ts2.tv_nsec/1.0e9;
		std::cout << " QueueCommand-to-Completed overhead, us: " << 
        	(t2 - t1 - gettime_overhead)*1e6 << std::endl;
    }
};

class AccumulateCommand: public Command
{
    int 	InputData;
    int& 	Accumulator;

    // The Execute method is private for robustness.    
    void Execute ()
    {
		Accumulator += InputData;
    }

public:
	// No public write access to the members is provided for robustness.
    AccumulateCommand (int input_data, int& accumulator): 
        InputData (input_data), Accumulator (accumulator) {}
};

int GlobalAccumulator = 0;
const int CommandCount = 100;
 
void* CommandBlaster (void* command_processor)
{
    for (int i = 0; i < CommandCount; ++i)
    	((CommandProcessor*)command_processor)->
        	QueueCommand(new AccumulateCommand(i, GlobalAccumulator));
    return NULL;
}

class StressTest: public Cosmos::UnitTest 
{
public:
    void Run()
    {
		std::cout << std::endl << "Stress test..." << std::endl;

		{
        	CommandProcessor processor (20);

			// This test is testing the command processor FIFO,
            // mutex and semaphores management. When the FIFO limit
            // is reached, the command queuing is blocked until the
            // processing thread can catch up.
			// Two threads queue commands concurrently.
            // Each command adds a number to a global accumulator.
            // All commands are executed in the command processor thread
            // which is why the accumulator doesn't need a mutex.
            // In the end the number in the accumulator is verified to
            // ensure no command was lost.
    		pthread_t th1, th2;
			pthread_create (&th1, NULL, CommandBlaster, &processor);
			pthread_create (&th2, NULL, CommandBlaster, &processor);
        	pthread_join (th1, NULL);
        	pthread_join (th2, NULL);
        } // <- The processing thread will be joined here
        
        // Check if the command count numbers have been summed up correctly:
        UT_CONFIRM (GlobalAccumulator == CommandCount * (CommandCount -1));
    }
};

int main(int argc, char *argv[])
{
    BasicTest basic_test;
    basic_test.DoRun();

    StressTest stress_test;
    stress_test.DoRun();

    PerformanceTest performance_test;
    performance_test.DoRun();
    return 0;
}
