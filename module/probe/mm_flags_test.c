/* mm_flags_test(): mm->flags is a bitmap (6.18); before, test_bit() on an unsigned long. */
#include <linux/mm.h>

static bool __used ms_probe(const struct mm_struct *mm)
{
	return mm_flags_test(MMF_VM_HUGEPAGE, mm);
}
