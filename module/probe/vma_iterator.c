/* VMA_ITERATOR / for_each_vma(): the maple tree of VMAs (6.1); before, mm->mmap and vm_next. */
#include <linux/mm.h>

static unsigned int __used ms_probe(struct mm_struct *mm)
{
	struct vm_area_struct *vma;
	unsigned int n = 0;
	VMA_ITERATOR(vmi, mm, 0);

	for_each_vma(vmi, vma)
		n++;
	return n;
}
