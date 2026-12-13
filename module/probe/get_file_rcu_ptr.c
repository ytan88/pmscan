/* get_file_rcu(struct file __rcu **): takes a reference through an RCU pointer (6.7). */
#include <linux/fs.h>
#include <linux/mm_types.h>

static struct file *__used ms_probe(struct mm_struct *mm)
{
	return get_file_rcu(&mm->exe_file);
}
