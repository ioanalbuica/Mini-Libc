// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	static int initialized = 0;
	if (!initialized) {
		mem_list_init();
		initialized = 1;
	}

	void *block_addr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if ((long)block_addr < 0) {
		return NULL;
	}

	int r = mem_list_add(block_addr, size);
	if (r < 0) {
		return NULL;
	}

	return block_addr;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	return malloc(nmemb * size);
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	struct mem_list *item = mem_list_find(ptr);
	if (!item) {
		errno = EINVAL;
		return;
	}

	item->next->prev = item->prev;
	item->prev->next = item->next;
	item->next = item;
	item->prev = item;

	int r_munmap = munmap(item->start, item->len);
	if (r_munmap < 0) {
		return;
	}

	int r_free_item = munmap(item, sizeof(struct mem_list));
	if (r_free_item < 0) {
		return;
	}
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
	if (ptr == NULL) {
		return malloc(size);
	}

	struct mem_list *item = mem_list_find(ptr);
	if (!item) {
		return NULL;
	}

	void *new_addr = mremap(item->start, item->len, size, MREMAP_MAYMOVE);
	if ((long)new_addr < 0) {
		return NULL;
	}

	item->start = new_addr;
	item->len = size;

	return item->start;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */
	return realloc(ptr, nmemb * size);
}
