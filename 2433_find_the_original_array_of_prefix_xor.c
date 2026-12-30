// 2433. Find The Original Array of Prefix Xor
// https://leetcode.com/problems/find-the-original-array-of-prefix-xor/

#include <stdlib.h>

int* findArray(int* pref, int prefSize, int* returnSize) {
    int* ans = (int*)malloc(prefSize * sizeof(int));
    *returnSize = prefSize;
    ans[0] = pref[0];

    for (int i = 1; i < prefSize; i++) {
        ans[i] = pref[i] ^ pref[i - 1];
    }

    return ans;
}

/*
    pref[2] ⊕ pref[1] = (arr[0] ⊕ arr[1] ⊕ arr[2]) ⊕ (arr[0] ⊕ arr[1])
                      = (arr[0] ⊕ arr[0]) ⊕ (arr[1] ⊕ arr[1]) ⊕ arr[2]
                      = 0 ⊕ 0 ⊕ arr[2]
                      = arr[2]
*/
