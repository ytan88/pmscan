/*
 * vma->anon_name outside the union with ->shared (6.4): then it is valid for
 * file-backed VMAs too ([anon_shmem:NAME]). Before, it aliases the interval-tree
 * node of a file VMA and must only be read from an anonymous one.
 */
#include <linux/mm_types.h>
#include <linux/stddef.h>
#include <linux/build_bug.h>

static struct anon_vma_name *__used ms_probe(struct vm_area_struct *vma)
{
	static_assert(offsetof(struct vm_area_struct, anon_name) !=
		      offsetof(struct vm_area_struct, shared));
	return vma->anon_name;
}
