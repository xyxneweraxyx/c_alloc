/*
** EPITECH PROJECT, 2025
** c_alloc
** File description:
** Lib that wraps around malloc for extra safety.
*/

#include "./c_alloc.h"

static void increase_arr_size(c_alloc_t *arr)
{
    uint16_t curr_size = arr->array_len;
    void **new = NULL;

    if (!arr)
        return;
    new = malloc(sizeof(void *) * (size_t)(curr_size + CALLOC_RAISE));
    if (!new)
        return;
    for (uint16_t i = 0; i < arr->array_len; i++)
        new[i] = arr->addresses[i];
    for (uint16_t i = 0; i < 50; i++)
        new[i + arr->array_len] = 0;
    arr->array_len += (uint16_t)CALLOC_RAISE;
    free(arr->addresses);
    arr->addresses = new;
    if (arr->debug)
        printf("Increased arr size from %u to %u.\n",
            arr->array_len - CALLOC_RAISE, arr->array_len);
}

/*
Helper function to allocate memory with retries.
*/
static void *alloc(size_t n, size_t count, c_alloc_t *arr)
{
    void *allocated = NULL;
    bool success = false;

    for (int i = 0; i < CALLOC_TRIES; i++) {
        allocated = malloc(n * count);
        if (allocated) {
            success = true;
            break;
        }
        if (arr->debug)
            printf("ALLOCATION - %zu bytes - Fail. (Try %u)\n", n * count, i);
    }
    return allocated;
}

/*
Allocate a chunk of memory.
On success, returns the address of the chunk. On failure, returns NULL.
*/
void *c_alloc(size_t n, size_t count, c_alloc_t *arr)
{
    void *allocated = alloc(n, count, arr);
    uint16_t address = 0;

    if (!allocated)
        return NULL;
    if (arr->debug)
        printf("ALLOCATION - %zu bytes - Success.\n", n * count);
    for (size_t i = 0; i < n * count; i++)
        ((char *)allocated)[i] = 0;
    for (; address < arr->array_len && arr->addresses[address]; address++);
    if (address == arr->array_len)
        increase_arr_size(arr);
    arr->addresses[address] = allocated;
    return allocated;
}

/*
Attempts to free (if possible) a given pointer.
*/
void c_free(void *__p, c_alloc_t *arr)
{
    uint16_t pos = 0;

    for (; pos < arr->array_len && arr->addresses[pos] != __p; pos++);
    if (pos == arr->array_len) {
        if (arr->debug)
            printf("ERROR: Attempted to free already freed pointer %p\n", __p);
        return;
    }
    arr->addresses[pos] = NULL;
    free(__p);
}

/*
When allocated using c_alloc, sserts if a pointer exists, or not.
Returns CALLOC_SUCC if the pointer was found, CALLOC_FAIL otherwise.
*/
int c_assert_pointer(const void *restrict __p, c_alloc_t *arr)
{
    uint16_t pos = 0;

    for (; pos < arr->array_len && arr->addresses[pos] != __p; pos++);
    if (arr->debug && pos == arr->array_len)
        printf("ASSERT: pointer %p - freed.\n", __p);
    if (arr->debug && pos != arr->array_len)
        printf("ASSERT: pointer %p - allocated.\n", __p);
    return (pos == arr->array_len) ? CALLOC_FAIL : CALLOC_SUCC;
}

/*
Prints the array of addresses.
*/
void c_print(c_alloc_t *arr, bool skip_null)
{
    printf("ARRAY PRINT BEGIN ---\n");
    for (uint16_t i = 0; i < arr->array_len; i++) {
        if (skip_null && !arr->addresses[i])
            continue;
        printf("Pos %5u - Address %p\n", (unsigned int)i, arr->addresses[i]);
    }
    printf("ARRAY PRINT END ---\n");
}
