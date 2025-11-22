// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>
#include <stdlib.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	if (destination == source) {
		destination = NULL;
		return destination;
	}

	size_t i = 0;
	while (1) {
		destination[i] = source[i];
		if (source[i] == 0) {
			break;
		}
		i++;
	}
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	if (destination == source) {
		return NULL;
	}

	int found_source_end = 0;
	for (size_t i = 0; i < len; i++) {
		if (source[i] == 0) {
			found_source_end = 1;
		}

		if (!found_source_end) {
			destination[i] = source[i];
		} else {
			destination[i] = 0;
		}
	}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	if (destination == source) {
		return NULL;
	}

	size_t i = 0, j = 0, found_destination_end = 0;
	while (1) {
		if (destination[i] == 0) {
			found_destination_end = 1;
		}
		if (found_destination_end) {
			destination[i] = source[j];
			if (source[j] == 0) {
				break;
			}
			j++;
		}
		i++;
	}
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
	if (source == destination) {
		return NULL;
	}

	size_t i = 0, j = 0, found_destination_end = 0;
	while (1) {
		if (destination[i] == 0) {
			found_destination_end = 1;
		}
		if (found_destination_end) {
			if (j == len) {
				destination[i] = 0;
				break;
			}
			destination[i] = source[j];
			j++;
		}
		i++;
	}
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	size_t i = 0, diff = 0;
	while (1) {
		diff = str1[i] - str2[i];
		if (diff != 0) {
			return diff;
		}

		if (str1[i] == 0) {
			break;
		}
		i++;
	}
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	size_t i = 0;
	char diff = 0;
	while (1) {
		if (i == len) {
			break;
		}

		diff = str1[i] - str2[i];
		if (diff != 0) {
			return diff;
		}

		if (str1[i] == 0) {
			break;
		}
		i++;
	}
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;
	while (1) {
		if (str[i] == 0) {
			break;
		}
		i++;
	}
	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	size_t i = 0;
	while (1) {
		if (str[i] == (char)c) {
			return (char *)(str + i);
		}
		if (str[i] == 0) {
			break;
		}
		i++;
	}
	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	size_t i = strlen(str);
	while (1) {
		if (str[i] == (char)c) {
			return (char *)(str + i);
		}
		if (i == 0) {
			break;
		}
		i--;
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	size_t haystack_len = strlen(haystack), needle_len = strlen(needle);
	if (haystack_len == 0 || needle_len == 0) {
		return NULL;
	}

	for (size_t i = 0; i < haystack_len - needle_len + 1; i++) {
		int found = 1;
		for (size_t j = 0; j < needle_len; j++) {
			if (haystack[i + j] != needle[j]) {
				found = 0;
				break;
			}
		}
		if (found) {
			return (char *)(haystack + i);
		}
	}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	size_t haystack_len = strlen(haystack), needle_len = strlen(needle);
	if (haystack_len == 0 || needle_len == 0) {
		return NULL;
	}

	for (int i = haystack_len - needle_len; i >= 0; i--) {
		int found = 1;
		for (size_t j = 0; j < needle_len; j++) {
			if (haystack[i + j] != needle[j]) {
				found = 0;
				break;
			}
		}
		if (found) {
			return (char *)(haystack + i);
		}
	}
	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	for (size_t i = 0; i < num; i++) {
		((char *)destination)[i] = ((char *)source)[i];
	}
	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	char *temp = malloc(num);
	for (size_t i = 0; i < num; i++) {
		temp[i] = ((char *)source)[i];
	}

	for (size_t i = 0; i < num; i++) {
		((char *)destination)[i] = ((char *)temp)[i];
	}
	free(temp);
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	for (size_t i = 0; i < num; i++) {
		int diff = ((unsigned char *)ptr1)[i] - ((unsigned char *)ptr2)[i];
		if (diff != 0) {
			return diff;
		}
	}
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	for (size_t i = 0; i < num; i++) {
		((unsigned char *)source)[i] = (unsigned char)value;
	}
	return source;
}
