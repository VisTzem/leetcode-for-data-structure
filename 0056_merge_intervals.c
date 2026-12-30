// 56. Merge Intervals
// https://leetcode.com/problems/merge-intervals/

#include <stdlib.h>

static int cmpInterval(const void* a, const void* b) {
    const int* ia = *(const int* const*)a;
    const int* ib = *(const int* const*)b;
    if (ia[0] != ib[0]) {
        return (ia[0] > ib[0]) - (ia[0] < ib[0]);
    }
    return (ia[1] > ib[1]) - (ia[1] < ib[1]);
}

int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes) {
    (void)intervalsColSize;

    if (intervalsSize == 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    qsort(intervals, intervalsSize, sizeof(int*), cmpInterval);

    int** result = (int**)malloc(intervalsSize * sizeof(int*));
    *returnColumnSizes = (int*)malloc(intervalsSize * sizeof(int));
    int count = 0;

    for (int i = 0; i < intervalsSize; i++) {
        if (count == 0 || result[count - 1][1] < intervals[i][0]) {
            result[count] = (int*)malloc(2 * sizeof(int));
            result[count][0] = intervals[i][0];
            result[count][1] = intervals[i][1];
            (*returnColumnSizes)[count] = 2;
            count++;
        } else {
            if (intervals[i][1] > result[count - 1][1]) {
                result[count - 1][1] = intervals[i][1];
            }
        }
    }

    *returnSize = count;
    return result;
}
