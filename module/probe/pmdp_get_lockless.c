/* pmdp_get_lockless(): one lockless read of a PMD entry (6.5). */
#include <linux/pgtable.h>

static pmd_t __used ms_probe(pmd_t *pmdp)
{
	return pmdp_get_lockless(pmdp);
}
