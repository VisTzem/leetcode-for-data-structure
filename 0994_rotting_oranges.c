// 994. Rotting Oranges
// https://leetcode.com/problems/rotting-oranges/

#include <stdlib.h>

typedef struct {
    int r;
    int c;
} Pos;

int orangesRotting(int** grid, int gridSize, int* gridColSize) {
    int rows = gridSize;
    int cols = gridColSize[0];
    Pos* q = (Pos*)malloc(rows * cols * sizeof(Pos));
    int head = 0, tail = 0;
    int fresh = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 2) {
                q[tail++] = (Pos){r, c};
            } else if (grid[r][c] == 1) {
                fresh++;
            }
        }
    }

    if (fresh == 0) {
        free(q);
        return 0;
    }

    int minutes = 0;
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (head < tail && fresh > 0) {
        int sz = tail - head;
        for (int i = 0; i < sz; i++) {
            Pos cur = q[head++];

            for (int d = 0; d < 4; d++) {
                int nr = cur.r + dirs[d][0];
                int nc = cur.c + dirs[d][1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    fresh--;
                    q[tail++] = (Pos){nr, nc};
                }
            }
        }
        minutes++;
    }

    free(q);
    return fresh == 0 ? minutes : -1;
}
