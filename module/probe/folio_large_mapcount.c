/* folio_large_mapcount() (6.9): folio_mapcount() is then inline for large folios too. */
#include <linux/mm.h>

static int __used ms_probe(struct folio *folio)
{
	return folio_large_mapcount(folio);
}
