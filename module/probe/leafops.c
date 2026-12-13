/* linux/leafops.h: softleaf_t, the decoded non-present page-table entry (kernel 6.19). */
#include <linux/swap.h>
#include <linux/leafops.h>

static bool __used ms_probe(pte_t pte)
{
	return softleaf_is_swap(softleaf_from_pte(pte));
}
