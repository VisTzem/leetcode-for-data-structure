// 1689. Partitioning Into Minimum Number Of Deci-Binary Numbers
// https://leetcode.com/problems/partitioning-into-minimum-number-of-deci-binary-numbers/

int minPartitions(char* n) {
    int maxx = -1;
    for (int i = 0; n[i] != '\0'; i++) {
        int digit = n[i] - '0';
        if (digit > maxx) {
            maxx = digit;
        }
    }
    return maxx;
}
