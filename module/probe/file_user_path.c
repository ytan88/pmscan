/* file_user_path(): the user-visible path of a file (6.7: overlayfs and backing files). */
#include <linux/fs.h>

static const struct path *__used ms_probe(struct file *f)
{
	return file_user_path(f);
}
