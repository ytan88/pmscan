/* mapping_inaccessible(): AS_INACCESSIBLE, memory with no direct access (6.10). */
#include <linux/pagemap.h>

static bool __used ms_probe(struct address_space *mapping)
{
	return mapping_inaccessible(mapping);
}
