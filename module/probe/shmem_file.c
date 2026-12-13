/* shmem_file(): is this file shmem (tmpfs, memfd, shared anonymous)? */
#include <linux/shmem_fs.h>

static bool __used ms_probe(struct file *f)
{
	return shmem_file(f);
}
