/* vma->anon_name: the name prctl(PR_SET_VMA_ANON_NAME) gave an anonymous VMA (5.17). */
#include <linux/mm_types.h>

static struct anon_vma_name *__used ms_probe(struct vm_area_struct *vma)
{
	return vma->anon_name;
}
