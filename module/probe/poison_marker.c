/* is_poisoned_swp_entry(): the poison marker (6.6; 6.1 called it swapin error). */
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/swapops.h>

static bool __used ms_probe(swp_entry_t entry)
{
	return is_poisoned_swp_entry(entry);
}
