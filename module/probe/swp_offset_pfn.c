/* swp_offset_pfn(): the frame of a migration or device entry (6.1); before, swp_offset(). */
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/swapops.h>

static unsigned long __used ms_probe(swp_entry_t entry)
{
	return swp_offset_pfn(entry);
}
