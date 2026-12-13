/*
 * MGLRU's per-memcg lists of mm_structs: mm->lru_gen.list on memcg->mm_list.fifo
 * under memcg->mm_list.lock (6.1 with CONFIG_LRU_GEN, 6.8 CONFIG_LRU_GEN_WALKS_MMU).
 */
#include <linux/mm_types.h>
#include <linux/memcontrol.h>

static bool __used ms_probe(struct mm_struct *mm, struct mem_cgroup *memcg)
{
	struct lru_gen_mm_list *ml = &memcg->mm_list;
	bool empty;

	spin_lock(&ml->lock);
	empty = list_empty(&ml->fifo) && list_empty(&mm->lru_gen.list);
	spin_unlock(&ml->lock);
	return empty;
}
