/* is_guard_swp_entry(): the guard-region marker (6.13). */
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/swapops.h>

static bool __used ms_probe(swp_entry_t entry)
{
	return is_guard_swp_entry(entry);
}
