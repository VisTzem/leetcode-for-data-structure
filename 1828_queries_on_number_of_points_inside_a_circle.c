// 1828. Queries on Number of Points Inside a Circle
// https://leetcode.com/problems/queries-on-number-of-points-inside-a-circle/

#include <stdlib.h>

int* countPoints(int** points, int pointsSize, int* pointsColSize, int** queries, int queriesSize, int* queriesColSize, int* returnSize) {
    (void)pointsColSize;
    (void)queriesColSize;

    int* ans = (int*)malloc(queriesSize * sizeof(int));
    *returnSize = queriesSize;

    for (int i = 0; i < queriesSize; i++) {
        int cx = queries[i][0];
        int cy = queries[i][1];
        int r = queries[i][2];
        int count = 0;

        for (int j = 0; j < pointsSize; j++) {
            int dx = points[j][0] - cx;
            int dy = points[j][1] - cy;
            if (dx * dx + dy * dy <= r * r) {
                count++;
            }
        }
        ans[i] = count;
    }

    return ans;
}
