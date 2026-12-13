/* xas_get_order(): the order of the entry under an XArray cursor (6.6). */
#include <linux/xarray.h>

static unsigned int __used ms_probe(struct xa_state *xas)
{
	return xas_get_order(xas);
}
