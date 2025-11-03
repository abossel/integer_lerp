#include <stdio.h>
#include <stdlib.h>

void lerp(int start, int end, int steps)
{
    int dx, dy;
    int D, M, R;
    int x, y, yi;

    if (steps <= 0)
        return;
    if (steps == 1)
    {
        printf("%d\n", start + (end - start) / 2);
        return;
    }

    dx = steps - 1;
    dy = end - start;
    if (dy < 0)
        dy = -dy;

    y = start;
    if (start < end)
        yi = 1;
    else
        yi = -1;

    M = (dy / dx) * yi;
    R = dy % dx;
    D = 2 * R - dx;

    for (x = 0; x < steps; x++)
    {
        if (x != 0)
            printf(" ");
        printf("%d", y);
        if (D > 0)
        {
            y += yi;
            D -= 2 * dx;
        }
        y += M;
        D += 2 * R;
    }
    printf("\n");
}

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        fprintf(stderr, "Usage:\nlerp <start> <end> <steps>\n");
        return 1;
    }

    lerp(atoi(argv[1]), atoi(argv[2]), atoi(argv[3]));

    return 0;
}
