/* PTE markers (5.19): is_pte_marker_entry(), pte_marker_get(), PTE_MARKER_UFFD_WP. */
#include <linux/mm.h>
#include <linux/swap.h>
#include <linux/swapops.h>

static bool __used ms_probe(swp_entry_t entry)
{
	return is_pte_marker_entry(entry) && (pte_marker_get(entry) & PTE_MARKER_UFFD_WP);
}
