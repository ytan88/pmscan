/* pud_special(): the special bit in a PUD leaf (6.13). */
#include <linux/pgtable.h>

static bool __used ms_probe(pud_t pud)
{
	return pud_special(pud);
}
