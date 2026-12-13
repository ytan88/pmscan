/* pmd_special(): the special bit in a PMD leaf (6.13: pfnmap and huge zero folio). */
#include <linux/pgtable.h>

static bool __used ms_probe(pmd_t pmd)
{
	return pmd_special(pmd);
}
