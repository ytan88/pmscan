/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * ms_compat.h - one name for each kernel API that differs between the kernels
 * pmscan runs on: RHEL 9's 5.14, Ubuntu 22.04's 5.15 and 6.8, Ubuntu 24.04's
 * 6.8 and 7.0. Every choice is made by what the kernel headers compile, probed
 * by the build (module/probe/, scripts/features.sh, build/ms_features.h:
 * the MS_HAVE_* names), never by version number: distribution kernels backport
 * (RHEL 9's 5.14 has folios and pmd_special(), Ubuntu's 5.15 has neither).
 * Each section names the API, the kernel that introduced it, and what stands
 * in for it before. The rest of the module is written against the 7.0 API.
 *
 * Included at the end of pmscan.h: it uses ms_k and ms_pmd_special_is_zero().
 *
 * Copyright (C) 2026 Yiping Tan
 */
#ifndef _MS_COMPAT_H
#define _MS_COMPAT_H

#ifdef MS_NO_FEATURES
#error "pmscan: build with the top-level Makefile: it probes the kernel's API first (build/ms_features.h)"
#endif

#include <linux/mm.h>
#include <linux/pgtable.h>
#include <linux/fs.h>
#include <linux/pagemap.h>
#include <linux/shmem_fs.h>
#include <linux/swap.h>		/* must precede leafops.h (SWP_HWPOISON) */
#include <linux/swapops.h>
#include <linux/proc_fs.h>
#include <linux/xarray.h>
#include <linux/memcontrol.h>
#include <linux/cgroup.h>
#include <linux/magic.h>
#ifdef MS_HAVE_LEAFOPS
#include <linux/leafops.h>
#endif

/* ------------------------------------------------------------ non-present entries */

/*
 * A non-present page-table entry, decoded: linux/leafops.h's softleaf_t (6.19),
 * or before that a swp_entry_t asked the same questions through swapops.h. Own
 * names, because some stable kernels carry a few softleaf_* macros without the
 * header (Ubuntu's 6.8).
 */
#ifdef MS_HAVE_LEAFOPS
typedef softleaf_t ms_leaf_t;

static inline ms_leaf_t ms_leaf_from_pte(pte_t pte)
{
	return softleaf_from_pte(pte);
}

static inline ms_leaf_t ms_leaf_from_pmd(pmd_t pmd)
{
	return softleaf_from_pmd(pmd);
}

static inline bool ms_leaf_is_swap(ms_leaf_t e)
{
	return softleaf_is_swap(e);
}

static inline bool ms_leaf_is_migration(ms_leaf_t e)
{
	return softleaf_is_migration(e);
}

static inline bool ms_leaf_is_device_private(ms_leaf_t e)
{
	return softleaf_is_device_private(e);
}

static inline bool ms_leaf_is_device_exclusive(ms_leaf_t e)
{
	return softleaf_is_device_exclusive(e);
}

static inline bool ms_leaf_is_hwpoison(ms_leaf_t e)
{
	return softleaf_is_hwpoison(e);
}

static inline unsigned long ms_leaf_to_pfn(ms_leaf_t e)
{
	return softleaf_to_pfn(e);
}

static inline bool ms_leaf_is_marker(ms_leaf_t e)
{
	return softleaf_is_marker(e);
}

static inline bool ms_leaf_is_uffd_wp_marker(ms_leaf_t e)
{
	return softleaf_is_uffd_wp_marker(e);
}

static inline bool ms_leaf_is_poison_marker(ms_leaf_t e)
{
	return softleaf_is_poison_marker(e);
}

static inline bool ms_leaf_is_guard_marker(ms_leaf_t e)
{
	return softleaf_is_guard_marker(e);
}
#else
typedef swp_entry_t ms_leaf_t;

static inline ms_leaf_t ms_leaf_from_pte(pte_t pte)
{
	return pte_to_swp_entry(pte);
}

static inline ms_leaf_t ms_leaf_from_pmd(pmd_t pmd)
{
	return pmd_to_swp_entry(pmd);
}

static inline bool ms_leaf_is_swap(ms_leaf_t e)
{
	return !non_swap_entry(e);
}

static inline bool ms_leaf_is_migration(ms_leaf_t e)
{
	return is_migration_entry(e);
}

static inline bool ms_leaf_is_device_private(ms_leaf_t e)
{
	return is_device_private_entry(e);
}

static inline bool ms_leaf_is_device_exclusive(ms_leaf_t e)
{
#ifdef MS_HAVE_DEVICE_EXCLUSIVE
	return is_device_exclusive_entry(e);	/* 5.14 */
#else
	return false;
#endif
}

static inline bool ms_leaf_is_hwpoison(ms_leaf_t e)
{
	return is_hwpoison_entry(e);
}

/* The frame of a migration, device or hwpoison entry. */
static inline unsigned long ms_leaf_to_pfn(ms_leaf_t e)
{
#ifdef MS_HAVE_SWP_OFFSET_PFN
	return swp_offset_pfn(e);		/* 6.1: the offset also holds A/D bits */
#else
	return swp_offset(e);
#endif
}

/* PTE markers (5.19): uffd-wp, poison (6.6), guard regions (6.13). Earlier kernels have none. */
static inline bool ms_leaf_is_marker(ms_leaf_t e)
{
#ifdef MS_HAVE_PTE_MARKER
	return is_pte_marker_entry(e);
#else
	return false;
#endif
}

static inline bool ms_leaf_is_uffd_wp_marker(ms_leaf_t e)
{
#ifdef MS_HAVE_PTE_MARKER
	return is_pte_marker_entry(e) && (pte_marker_get(e) & PTE_MARKER_UFFD_WP);
#else
	return false;
#endif
}

static inline bool ms_leaf_is_poison_marker(ms_leaf_t e)
{
#ifdef MS_HAVE_POISON_MARKER
	return is_poisoned_swp_entry(e);
#else
	return false;
#endif
}

static inline bool ms_leaf_is_guard_marker(ms_leaf_t e)
{
#ifdef MS_HAVE_GUARD_MARKER
	return is_guard_swp_entry(e);
#else
	return false;
#endif
}
#endif /* MS_HAVE_LEAFOPS */

/* ------------------------------------------------------------ page tables */

/* Lockless single reads of page-table entries (6.5); on x86-64 one 64-bit load each. */
#ifndef MS_HAVE_PMDP_GET_LOCKLESS
static inline pmd_t pmdp_get_lockless(pmd_t *pmdp)
{
	return READ_ONCE(*pmdp);
}
#endif

#ifndef MS_HAVE_PXDP_GET
static inline pud_t pudp_get(pud_t *pudp)
{
	return READ_ONCE(*pudp);
}

static inline p4d_t p4dp_get(p4d_t *p4dp)
{
	return READ_ONCE(*p4dp);
}

static inline pgd_t pgdp_get(pgd_t *pgdp)
{
	return READ_ONCE(*pgdp);
}
#endif

/*
 * A special PMD or PUD leaf maps frames the mm does not account for: a pfnmap
 * (6.13: the special bit; before 6.13 only DAX could map one, with the devmap
 * bit, gone in 6.16) or the huge zero folio. The huge zero folio is known by
 * its frame, mm/huge_memory.c's huge_zero_pfn (~0UL while there is none), which
 * ms_ksym.c resolves like init_mm (ms_k.huge_zero_pfn). Without it, a kernel
 * that sets the special bit still tells it apart (ms_pmd_special_is_zero()); an
 * older kernel does not, and the huge zero folio then passes as a 2M page.
 */
static inline bool ms_pmd_huge_zero(pmd_t pmd)
{
	return ms_k.huge_zero_pfn && pmd_pfn(pmd) == READ_ONCE(*ms_k.huge_zero_pfn);
}

static inline bool ms_pmd_is_zero(pmd_t pmd, const struct vm_area_struct *vma)
{
	if (ms_k.huge_zero_pfn)
		return ms_pmd_huge_zero(pmd);
#ifdef MS_HAVE_PMD_SPECIAL
	return pmd_special(pmd) && ms_pmd_special_is_zero(vma);
#else
	return false;
#endif
}

static inline bool ms_pmd_special(pmd_t pmd)
{
#if defined(MS_HAVE_PMD_SPECIAL)
	return pmd_special(pmd);
#elif defined(MS_HAVE_PMD_DEVMAP)
	return pmd_devmap(pmd) || ms_pmd_huge_zero(pmd);
#else
	return ms_pmd_huge_zero(pmd);
#endif
}

static inline bool ms_pud_special(pud_t pud)
{
#if defined(MS_HAVE_PUD_SPECIAL)
	return pud_special(pud);
#elif defined(MS_HAVE_PMD_DEVMAP)
	return pud_devmap(pud);
#else
	return false;
#endif
}

/* kernel_to_user_pgdp(): page-table isolation, CONFIG_PAGE_TABLE_ISOLATION before 6.9 */
#if defined(CONFIG_MITIGATION_PAGE_TABLE_ISOLATION) || defined(CONFIG_PAGE_TABLE_ISOLATION)
#define MS_PTI 1
#endif

/* ------------------------------------------------------------ mm and VMAs */

/* mm->flags became a bitmap in 6.18; before, an unsigned long. */
#ifndef MS_HAVE_MM_FLAGS_TEST
static inline bool mm_flags_test(int flag, const struct mm_struct *mm)
{
	return test_bit(flag, &mm->flags);
}
#endif

/* get_mm_counter_sum() (6.17) sums the per-CPU RSS counters exactly. */
#ifndef MS_HAVE_GET_MM_COUNTER_SUM
#define get_mm_counter_sum(mm, member)	get_mm_counter(mm, member)
#endif

/* Before the maple tree (6.1): the VMA list, mm->mmap and vma->vm_next, in address order. */
#ifndef MS_HAVE_VMA_ITERATOR
#define VMA_ITERATOR(name, mm, addr)	struct mm_struct *name = (mm)
#define for_each_vma(vmi, vma)		for ((vma) = (vmi)->mmap; (vma); (vma) = (vma)->vm_next)
#endif

/* [heap] and [stack] (6.6); before, the tests fs/proc/task_mmu.c made inline. */
#ifndef MS_HAVE_VMA_IS_INITIAL
static inline bool vma_is_initial_heap(const struct vm_area_struct *vma)
{
	return vma->vm_start < vma->vm_mm->brk && vma->vm_end > vma->vm_mm->start_brk;
}

static inline bool vma_is_initial_stack(const struct vm_area_struct *vma)
{
	return vma->vm_start <= vma->vm_mm->start_stack &&
	       vma->vm_end >= vma->vm_mm->start_stack;
}
#endif

/*
 * The name prctl(PR_SET_VMA_ANON_NAME) gave @vma (5.17, CONFIG_ANON_VMA_NAME),
 * or NULL. Until 6.4, vma->anon_name shares a union with the interval-tree node
 * of a file-backed VMA, so it is only read from an anonymous one. mmap_lock held.
 */
static inline const char *ms_vma_anon_name(const struct vm_area_struct *vma)
{
#if defined(MS_HAVE_ANON_NAME_SEPARATE)
	return vma->anon_name ? vma->anon_name->name : NULL;
#elif defined(MS_HAVE_ANON_NAME)
	return vma->vm_file || !vma->anon_name ? NULL : vma->anon_name->name;
#else
	return NULL;
#endif
}

/* mm->exe_file, referenced, or NULL: get_mm_exe_file() is not exported. */
static inline struct file *ms_get_exe_file(struct mm_struct *mm)
{
	struct file *f;

	rcu_read_lock();
#ifdef MS_HAVE_GET_FILE_RCU_PTR
	f = get_file_rcu(&mm->exe_file);		/* 6.7: through the RCU pointer */
#else
	f = rcu_dereference(mm->exe_file);
	if (f && !get_file_rcu(f))			/* atomic_long_inc_not_zero(&f->f_count) */
		f = NULL;
#endif
	rcu_read_unlock();
	return f;
}

#ifdef CONFIG_MEMCG
/*
 * The root memory cgroup, reached from the reader's own: root_mem_cgroup is
 * exported to modules only by recent kernels. RCU read lock held.
 */
static inline struct mem_cgroup *ms_root_memcg(void)
{
	struct mem_cgroup *memcg = mem_cgroup_from_css(task_css(current, memory_cgrp_id));
	struct mem_cgroup *parent;

	while (memcg && (parent = parent_mem_cgroup(memcg)))
		memcg = parent;
	return memcg;
}
#endif

/* ------------------------------------------------------------ files and page cache */

/* The user-visible path (6.7) and inode (6.8) of a file: overlayfs and backing files. */
#ifndef MS_HAVE_FILE_USER_PATH
static inline const struct path *file_user_path(struct file *f)
{
	return &f->f_path;
}
#endif

#ifndef MS_HAVE_FILE_USER_INODE
static inline struct inode *file_user_inode(struct file *f)
{
	return file_inode(f);
}
#endif

#ifndef MS_HAVE_SHMEM_FILE
static inline bool shmem_file(struct file *f)
{
	return shmem_mapping(f->f_mapping);
}
#endif

/* AS_INACCESSIBLE (6.10): memory with no direct access, such as guest_memfd. */
#ifndef MS_HAVE_MAPPING_INACCESSIBLE
static inline bool mapping_inaccessible(struct address_space *mapping)
{
	return false;
}
#endif

/* Does the file system read pages of this mapping into the page cache? */
static inline bool ms_aops_readable(const struct address_space_operations *a_ops)
{
#ifdef MS_HAVE_AOPS_READ_FOLIO
	return a_ops && a_ops->read_folio;		/* 5.19 */
#else
	return a_ops && a_ops->readpage;
#endif
}

#ifndef SECRETMEM_MAGIC
#define SECRETMEM_MAGIC		0x5345434d		/* "SECM", 5.14 */
#endif
#ifndef GUEST_MEMFD_MAGIC
#define GUEST_MEMFD_MAGIC	0x474d454d		/* "GMEM", 6.17 */
#endif

/* The order of the entry under an XArray cursor (6.6); xa_get_order() walks again. */
#ifndef MS_HAVE_XAS_GET_ORDER
static inline unsigned int xas_get_order(struct xa_state *xas)
{
	return xa_get_order(xas->xa, xas->xa_index);
}
#endif

/* pde_data() (5.17), PDE_DATA() before: the data a proc file was created with. */
#ifndef MS_HAVE_PDE_DATA
#define pde_data(inode)		PDE_DATA(inode)
#endif

/* ------------------------------------------------------------ folios */

/*
 * The frame behind a page-table entry is pinned and read through its folio
 * (5.16). Before folios, the head page plays that part. Only what the module
 * uses; ms_folio_mapping() is compared with an address_space, never followed.
 */
#ifdef MS_HAVE_FOLIO
typedef struct folio ms_folio_t;

static inline ms_folio_t *ms_folio(struct page *page)
{
	return page_folio(page);
}

static inline bool ms_folio_try_get(ms_folio_t *f)
{
	return folio_try_get(f);
}

static inline void ms_folio_put(ms_folio_t *f)
{
	folio_put(f);
}

static inline bool ms_folio_anon(ms_folio_t *f)
{
	return folio_test_anon(f);
}

static inline struct address_space *ms_folio_mapping(ms_folio_t *f)
{
	return f->mapping;
}

/* How often the folio is mapped (vtop shows it). */
static inline int ms_folio_mapcount(ms_folio_t *f)
{
#ifdef MS_HAVE_FOLIO_LARGE_MAPCOUNT
	return folio_mapcount(f);
#else
	/*
	 * Before 6.9 folio_mapcount() of a large folio calls folio_total_mapcount(),
	 * which is not exported: count its whole-folio (PMD) mappings only.
	 */
	return folio_test_large(f) ? folio_entire_mapcount(f) : atomic_read(&f->_mapcount) + 1;
#endif
}

static inline int ms_folio_refcount(ms_folio_t *f)
{
	return folio_ref_count(f);
}

static inline bool ms_folio_uptodate(ms_folio_t *f)
{
	return folio_test_uptodate(f);
}

/* The file index of @page, one page of @f. */
static inline pgoff_t ms_folio_page_index(ms_folio_t *f, struct page *page)
{
	return f->index + folio_page_idx(f, page);
}

static inline struct page *ms_folio_file_page(ms_folio_t *f, pgoff_t index)
{
	return folio_file_page(f, index);
}

/* The folio at @index of @mapping, referenced, or NULL: never I/O (no FGP_CREAT). */
static inline ms_folio_t *ms_filemap_get(struct address_space *mapping, pgoff_t index)
{
	struct folio *f = filemap_get_folio(mapping, index);	/* NULL before 6.3, then ERR_PTR */

	return IS_ERR_OR_NULL(f) ? NULL : f;
}
#else
typedef struct page ms_folio_t;		/* the head page */

static inline ms_folio_t *ms_folio(struct page *page)
{
	return compound_head(page);
}

static inline bool ms_folio_try_get(ms_folio_t *f)
{
	return get_page_unless_zero(f);
}

static inline void ms_folio_put(ms_folio_t *f)
{
	put_page(f);
}

static inline bool ms_folio_anon(ms_folio_t *f)
{
	return PageAnon(f);
}

static inline struct address_space *ms_folio_mapping(ms_folio_t *f)
{
	return f->mapping;
}

static inline int ms_folio_mapcount(ms_folio_t *f)
{
	return page_mapcount(f);
}

static inline int ms_folio_refcount(ms_folio_t *f)
{
	return page_ref_count(f);
}

static inline bool ms_folio_uptodate(ms_folio_t *f)
{
	return PageUptodate(f);
}

static inline pgoff_t ms_folio_page_index(ms_folio_t *f, struct page *page)
{
	return f->index + (page - f);
}

static inline struct page *ms_folio_file_page(ms_folio_t *f, pgoff_t index)
{
	return find_subpage(f, index);
}

static inline ms_folio_t *ms_filemap_get(struct address_space *mapping, pgoff_t index)
{
	struct page *page = find_get_page(mapping, index);

	return page ? compound_head(page) : NULL;
}
#endif /* MS_HAVE_FOLIO */

#endif /* _MS_COMPAT_H */
