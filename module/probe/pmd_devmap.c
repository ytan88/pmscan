/* pmd_devmap(), pud_devmap(): the devmap bit of DAX leaves (removed in 6.16). */
#include <linux/pgtable.h>

static bool __used ms_probe(pmd_t pmd, pud_t pud)
{
	return pmd_devmap(pmd) || pud_devmap(pud);
}
