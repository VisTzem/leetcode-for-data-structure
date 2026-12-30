// 49. Group Anagrams
// https://leetcode.com/problems/group-anagrams/

#include <stdlib.h>
#include <string.h>

typedef struct {
    char* orig;
    char* key;
} AnagramItem;

static int cmpChar(const void* a, const void* b) {
    char ca = *(const char*)a;
    char cb = *(const char*)b;
    return (ca > cb) - (ca < cb);
}

static int cmpItem(const void* a, const void* b) {
    const AnagramItem* ia = (const AnagramItem*)a;
    const AnagramItem* ib = (const AnagramItem*)b;
    return strcmp(ia->key, ib->key);
}

char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    if (strsSize == 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    AnagramItem* items = (AnagramItem*)malloc(strsSize * sizeof(AnagramItem));
    for (int i = 0; i < strsSize; i++) {
        size_t len = strlen(strs[i]);
        char* key = (char*)malloc(len + 1);
        memcpy(key, strs[i], len + 1);
        qsort(key, len, sizeof(char), cmpChar);

        items[i].orig = strs[i];
        items[i].key = key;
    }

    qsort(items, strsSize, sizeof(AnagramItem), cmpItem);

    char*** result = (char***)malloc(strsSize * sizeof(char**));
    *returnColumnSizes = (int*)malloc(strsSize * sizeof(int));

    int groupCount = 0;
    int i = 0;
    while (i < strsSize) {
        int j = i + 1;
        while (j < strsSize && strcmp(items[i].key, items[j].key) == 0) {
            j++;
        }

        int groupLen = j - i;
        result[groupCount] = (char**)malloc(groupLen * sizeof(char*));
        (*returnColumnSizes)[groupCount] = groupLen;

        for (int k = 0; k < groupLen; k++) {
            size_t slen = strlen(items[i + k].orig);
            char* copy = (char*)malloc(slen + 1);
            memcpy(copy, items[i + k].orig, slen + 1);
            result[groupCount][k] = copy;
        }

        groupCount++;
        i = j;
    }

    for (int k = 0; k < strsSize; k++) {
        free(items[k].key);
    }
    free(items);

    *returnSize = groupCount;
    return result;
}
