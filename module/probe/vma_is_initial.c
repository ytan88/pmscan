/* vma_is_initial_heap(), vma_is_initial_stack(): the [heap] and [stack] tests (6.6). */
#include <linux/mm.h>

static bool __used ms_probe(const struct vm_area_struct *vma)
{
	return vma_is_initial_heap(vma) || vma_is_initial_stack(vma);
}
