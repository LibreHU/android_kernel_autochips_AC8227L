/* AC8227L (Linux 3.18, 32-bit ARM): forced on every KernelSU-Next file after compat/k49/ksu_k49.h. Helpers that
 * appeared between 3.19 and 5.x, written with the 3.18 primitives. */
#ifndef __KSU_K318_H
#define __KSU_K318_H
#include <linux/version.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 3, 0)
#include <linux/kernel.h>
#include <linux/jump_label.h>
/* DEFINE_STATIC_KEY_FALSE / static_branch_*() / static_key_enable() appeared in 4.3. The key is the first member,
 * so a pointer to the wrapper is also a pointer to the struct static_key. */
struct ksu_static_key_false {
	struct static_key key;
};
#define DEFINE_STATIC_KEY_FALSE(name) struct ksu_static_key_false name = { .key = STATIC_KEY_INIT_FALSE }
#define static_branch_unlikely(x) static_key_false(&(x)->key)
#define static_branch_likely(x) static_key_true(&(x)->key)
static inline bool ksu_k318_static_key_enabled(struct static_key *key)
{
	return static_key_count(key) > 0;
}
#undef static_key_enabled
#define static_key_enabled(x) ksu_k318_static_key_enabled((struct static_key *)(x))
static inline void static_key_enable(struct static_key *key)
{
	if (!ksu_k318_static_key_enabled(key))
		static_key_slow_inc(key);
}
static inline void static_key_disable(struct static_key *key)
{
	if (ksu_k318_static_key_enabled(key))
		static_key_slow_dec(key);
}
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0)
/* no tagged user addresses on 32-bit ARM */
#ifndef untagged_addr
#define untagged_addr(addr) (addr)
#endif
#endif
#ifndef ALIGN_DOWN
#define ALIGN_DOWN(x, a) __ALIGN_KERNEL((x) - ((a) - 1), (a))
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 15, 0)
/* set_groups() sorts the groups itself before 4.15 (kernel/groups.c) */
#define groups_sort(group_info) do { } while (0)
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 19, 0)
#include <linux/dcache.h>
#include <linux/stat.h>
static inline bool ksu_k318_d_is_reg(const struct dentry *dentry)
{
	return dentry->d_inode && S_ISREG(dentry->d_inode->i_mode);
}
#define d_is_reg(dentry) ksu_k318_d_is_reg(dentry)
#endif
#endif
