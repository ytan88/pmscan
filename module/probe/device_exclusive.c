/* is_device_exclusive_entry(): device-exclusive entries (5.14 to 6.18; leafops after). */
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/swapops.h>

static bool __used ms_probe(swp_entry_t entry)
{
	return is_device_exclusive_entry(entry);
}
