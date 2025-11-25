#include <stdlib.h>
#include <time.h>
#include <pthread.h>

static __thread bool initialized = false;
static __thread unsigned int randSeed = 0; // rand
static __thread random_data  randomSeed = {0}; // random
static __thread char randomState[128] = {0};
static __thread drand48_data drand48Seed = {{0}, {0}, 0, 0, 0}; // drand, lrand, mrand, etc

static void initialize()
{
    if (initialized)
        return;

    unsigned int seed = pthread_self() ^ time(NULL);

    // Provide different seeds for each by making use of __LINE__ and clock()
    randSeed = __LINE__ ^ clock() ^ seed;
    srand48_r(__LINE__ ^ clock() ^ seed, &drand48Seed);
    initstate_r(__LINE__ ^ clock() ^ seed, randomState, sizeof(randomState), &randomSeed );

    initialized = true;
}

namespace LTXC
{
	namespace Cosmos {

        int drand48_r(double *result)
        {
            initialize();
            return ::drand48_r(&drand48Seed, result);
        }
        int lrand48_r(long int *result)
        {
            initialize();
            return ::lrand48_r(&drand48Seed, result);
        }
        int mrand48_r(long int *result)
        {
            initialize();
            return ::mrand48_r(&drand48Seed, result);
        }

        int rand_r()
        {
            initialize();
            return ::rand_r(&randSeed);
        }
        int random_r(int32_t * result)
        {
            initialize();
            return random_r(&randomSeed, result);
        }
    }
}
