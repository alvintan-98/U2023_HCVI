#define MSD_PGID_CACHE_SIZE 512

static EV_Pgid pgid_Cache[MSD_PGID_CACHE_SIZE];
static int pgid_count=-1;

EV_Pgid EVm_GetCachedPgid()
{
	pgid_count++;
	if (pgid_count >= MSD_PGID_CACHE_SIZE)
		pgid_count = 0;

	pgid_Cache[pgid_count++].Clear();

	return pgid_Cache[pgid_count++];
}
