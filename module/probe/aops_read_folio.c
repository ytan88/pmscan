/* address_space_operations.read_folio (5.19); before, .readpage. */
#include <linux/fs.h>

static bool __used ms_probe(const struct address_space_operations *a_ops)
{
	return a_ops->read_folio != NULL;
}
