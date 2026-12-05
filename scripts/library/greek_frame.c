#ifndef RAGING_GREEK_FRAME
#define RAGING_GREEK_FRAME 1

void drawGreekFrameCorner(int x, int y, int layer, int gold, int ivory)
{
    int navy = rgbcolor(19, 26, 43);
    int bronze = rgbcolor(123, 86, 49);
    drawbox(x + 3, y, 13, 19, layer, bronze, 0);
    drawbox(x, y + 3, 19, 13, layer, bronze, 0);
    drawbox(x + 3, y + 3, 13, 13, layer + 1, navy, 0);
    drawbox(x + 4, y + 4, 11, 2, layer + 2, ivory, 0);
    drawbox(x + 13, y + 6, 2, 9, layer + 2, gold, 0);
    drawbox(x + 4, y + 13, 9, 2, layer + 2, gold, 0);
    drawbox(x + 4, y + 8, 2, 5, layer + 2, gold, 0);
    drawbox(x + 6, y + 8, 4, 2, layer + 2, ivory, 0);
}

void drawGreekFrame(int x, int y, int width, int height, int layer)
{
    int shadow = rgbcolor(22, 23, 35);
    int bronze = rgbcolor(111, 73, 42);
    int gold = rgbcolor(211, 165, 99);
    int ivory = rgbcolor(248, 226, 178);
    int right = x + width;
    int bottom = y + height;

    drawbox(x - 9, y - 10, width + 18, 10, layer, shadow, 0);
    drawbox(x - 9, bottom, width + 18, 10, layer, shadow, 0);
    drawbox(x - 9, y, 9, height, layer, shadow, 0);
    drawbox(right, y, 9, height, layer, shadow, 0);

    drawbox(x, y - 8, width, 6, layer + 1, bronze, 0);
    drawbox(x, bottom + 2, width, 6, layer + 1, bronze, 0);
    drawbox(x - 7, y, 5, height, layer + 1, bronze, 0);
    drawbox(right + 2, y, 5, height, layer + 1, bronze, 0);

    drawbox(x, y - 9, width, 2, layer + 2, ivory, 0);
    drawbox(x, y - 4, width, 2, layer + 2, gold, 0);
    drawbox(x, bottom + 2, width, 2, layer + 2, gold, 0);
    drawbox(x, bottom + 7, width, 2, layer + 2, ivory, 0);
    drawbox(x - 8, y, 1, height, layer + 2, ivory, 0);
    drawbox(x - 4, y, 2, height, layer + 2, gold, 0);
    drawbox(right + 2, y, 2, height, layer + 2, gold, 0);
    drawbox(right + 7, y, 1, height, layer + 2, ivory, 0);

    drawGreekFrameCorner(x - 12, y - 12, layer + 3, gold, ivory);
    drawGreekFrameCorner(right - 7, y - 12, layer + 3, gold, ivory);
    drawGreekFrameCorner(x - 12, bottom - 7, layer + 3, gold, ivory);
    drawGreekFrameCorner(right - 7, bottom - 7, layer + 3, gold, ivory);
}
#endif
