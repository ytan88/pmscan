/* get_mm_counter_sum(): an exact RSS counter (6.17); before, get_mm_counter(). */
#include <linux/mm.h>

static unsigned long __used ms_probe(struct mm_struct *mm)
{
	return get_mm_counter_sum(mm, MM_ANONPAGES);
}
