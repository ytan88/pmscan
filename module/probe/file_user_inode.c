/* file_user_inode(): the user-visible inode of a file (6.8). */
#include <linux/fs.h>

static struct inode *__used ms_probe(struct file *f)
{
	return file_user_inode(f);
}
