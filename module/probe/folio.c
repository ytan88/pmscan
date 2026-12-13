/* Folios (5.16), every helper the module uses: before, the same on struct page. */
#include <linux/mm.h>
#include <linux/pagemap.h>

static bool __used ms_probe(struct page *page, struct address_space *mapping, pgoff_t index)
{
	struct folio *folio = page_folio(page), *cached = filemap_get_folio(mapping, index);
	bool ok;

	if (!folio_try_get(folio))
		return false;
	ok = folio_test_anon(folio) || folio_test_uptodate(folio) || folio->mapping ||
	     folio_mapcount(folio) || folio_ref_count(folio) ||
	     folio->index + folio_page_idx(folio, page) || folio_file_page(folio, index);
	folio_put(folio);
	if (!IS_ERR_OR_NULL(cached))
		folio_put(cached);
	return ok;
}
