/* pudp_get(), p4dp_get(), pgdp_get(): one read of an upper-level entry (6.5). */
#include <linux/pgtable.h>

static bool __used ms_probe(pgd_t *pgdp, p4d_t *p4dp, pud_t *pudp)
{
	return pgd_none(pgdp_get(pgdp)) || p4d_none(p4dp_get(p4dp)) || pud_none(pudp_get(pudp));
}
