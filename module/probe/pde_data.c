/* pde_data() (5.17); before, PDE_DATA(). */
#include <linux/proc_fs.h>

static void *__used ms_probe(const struct inode *inode)
{
	return pde_data(inode);
}
