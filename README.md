# Linear Interpolation of Integers using Bresenham's Algorithm

This is the basic form of Bresenham's line drawing algorithm:

```
void line(int x0, int y0, int x1, int y1)
{
    int dx, dy, x, y, D;

    dx = x1 - x0;
    dy = y1 - y0;
    D = 2 * dy - dx;
    y = y0;

    for (x = x0; x <= x1; x++)
    {
        printf("(%d, %d) ", x, y);
        if (D > 0)
        {
            y += 1;
            D -= 2 * dx;
        }
        D += 2 * dy;
    }
    printf("\n");
}
```

Lets remove the x coordinates and replace them with the number of steps to interpolate:

```
void lerp(int y0, int y1, int steps)
{
    int dx, dy, x, y, D;

    dx = steps - 1;
    dy = y1 - y0;
    D = 2 * dy - dx;
    y = y0;

    for (x = 0; x < steps; x++)
    {
        printf("%d ", y);
        if (D > 0)
        {
            y += 1;
            D -= 2 * dx;
        }
        D += 2 * dy;
    }
    printf("\n");
}
```

This works when `dy < steps` but fails when `dy >= steps`. For example trying to lerp from 1 to 10 in 5 steps produces:

`1 2 3 4 5`

Rather than:

`1 3 5 8 10`

This algorithm will instead add the gradient `dy / dx` each iteration and use Bresenham's algorithm to interpolate over the remainder `dy % dx` and add that too. After modifiying it to work with negatives and special cases it looks like this:

```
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
```
