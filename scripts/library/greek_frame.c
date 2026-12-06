#ifndef RAGING_GREEK_FRAME
#define RAGING_GREEK_FRAME 1

void drawFrameCornerPixels(int x, int y, int dx, int dy, int a, int b, int width, int height, int layer, int color)
{
    int left = x + a;
    int top = y + b;
    if(dx < 0) left = x - a - width + 1;
    if(dy < 0) top = y - b - height + 1;
    drawbox(left, top, width, height, layer, color, 0);
}

void drawGreekFrameCorner(int x, int y, int dx, int dy, int layer, int ink, int steel, int blue, int silver, int light)
{
    // Round the silhouette in one- and two-pixel steps.
    drawFrameCornerPixels(x, y, dx, dy, 8, 0, 10, 18, layer, ink);
    drawFrameCornerPixels(x, y, dx, dy, 5, 1, 13, 16, layer, ink);
    drawFrameCornerPixels(x, y, dx, dy, 3, 3, 14, 14, layer, ink);
    drawFrameCornerPixels(x, y, dx, dy, 1, 5, 16, 13, layer, ink);
    drawFrameCornerPixels(x, y, dx, dy, 0, 8, 18, 10, layer, ink);

    drawFrameCornerPixels(x, y, dx, dy, 8, 2, 9, 14, layer + 1, steel);
    drawFrameCornerPixels(x, y, dx, dy, 5, 3, 10, 13, layer + 1, steel);
    drawFrameCornerPixels(x, y, dx, dy, 3, 5, 13, 10, layer + 1, steel);
    drawFrameCornerPixels(x, y, dx, dy, 2, 8, 14, 9, layer + 1, steel);

    // Reflected light follows the curve into the rails.
    drawFrameCornerPixels(x, y, dx, dy, 8, 2, 8, 1, layer + 2, silver);
    drawFrameCornerPixels(x, y, dx, dy, 5, 3, 3, 1, layer + 2, light);
    drawFrameCornerPixels(x, y, dx, dy, 4, 4, 2, 1, layer + 2, light);
    drawFrameCornerPixels(x, y, dx, dy, 3, 5, 1, 3, layer + 2, light);
    drawFrameCornerPixels(x, y, dx, dy, 2, 8, 1, 8, layer + 2, silver);

    // Recessed scroll with a second engraving beside each end.
    drawFrameCornerPixels(x, y, dx, dy, 9, 5, 6, 10, layer + 2, ink);
    drawFrameCornerPixels(x, y, dx, dy, 5, 9, 10, 6, layer + 2, ink);
    drawFrameCornerPixels(x, y, dx, dy, 10, 6, 4, 1, layer + 3, silver);
    drawFrameCornerPixels(x, y, dx, dy, 9, 7, 1, 2, layer + 3, silver);
    drawFrameCornerPixels(x, y, dx, dy, 6, 10, 3, 1, layer + 3, silver);
    drawFrameCornerPixels(x, y, dx, dy, 6, 11, 1, 2, layer + 3, silver);
    drawFrameCornerPixels(x, y, dx, dy, 7, 13, 5, 1, layer + 3, silver);
    drawFrameCornerPixels(x, y, dx, dy, 12, 9, 1, 4, layer + 3, light);
    drawFrameCornerPixels(x, y, dx, dy, 10, 9, 2, 1, layer + 3, light);
    drawFrameCornerPixels(x, y, dx, dy, 10, 11, 1, 1, layer + 3, blue);
    drawFrameCornerPixels(x, y, dx, dy, 15, 5, 2, 2, layer + 3, blue);
    drawFrameCornerPixels(x, y, dx, dy, 5, 15, 2, 2, layer + 3, blue);
}

void drawFrameRailEngraving(int x, int y, int layer, int ink, int blue, int silver)
{
    drawbox(x - 6, y, 13, 1, layer, ink, 0);
    drawbox(x - 4, y - 1, 2, 1, layer, silver, 0);
    drawbox(x + 3, y - 1, 2, 1, layer, silver, 0);
    drawbox(x - 1, y - 1, 3, 3, layer, blue, 0);
    drawbox(x, y, 1, 1, layer + 1, silver, 0);
}

void drawGreekFrame(int x, int y, int width, int height, int layer)
{
    int ink = rgbcolor(29, 47, 83);
    int steel = rgbcolor(108, 126, 164);
    int blue = rgbcolor(149, 161, 199);
    int silver = rgbcolor(192, 196, 224);
    int light = rgbcolor(236, 237, 248);
    int right = x + width;
    int bottom = y + height;

    drawbox(x - 9, y - 10, width + 18, 10, layer, ink, 0);
    drawbox(x - 9, bottom, width + 18, 10, layer, ink, 0);
    drawbox(x - 9, y, 9, height, layer, ink, 0);
    drawbox(right, y, 9, height, layer, ink, 0);

    drawbox(x, y - 8, width, 7, layer + 1, steel, 0);
    drawbox(x, bottom + 1, width, 7, layer + 1, steel, 0);
    drawbox(x - 7, y, 6, height, layer + 1, steel, 0);
    drawbox(right + 1, y, 6, height, layer + 1, steel, 0);

    drawbox(x, y - 8, width, 1, layer + 2, light, 0);
    drawbox(x, y - 7, width, 1, layer + 2, silver, 0);
    drawbox(x, y - 4, width, 2, layer + 2, blue, 0);
    drawbox(x, y - 2, width, 1, layer + 2, silver, 0);
    drawbox(x, bottom + 1, width, 1, layer + 2, light, 0);
    drawbox(x, bottom + 3, width, 2, layer + 2, blue, 0);
    drawbox(x, bottom + 7, width, 1, layer + 2, silver, 0);

    drawbox(x - 7, y, 1, height, layer + 2, light, 0);
    drawbox(x - 6, y, 1, height, layer + 2, silver, 0);
    drawbox(x - 3, y, 1, height, layer + 2, blue, 0);
    drawbox(right + 1, y, 1, height, layer + 2, light, 0);
    drawbox(right + 3, y, 1, height, layer + 2, blue, 0);
    drawbox(right + 6, y, 1, height, layer + 2, silver, 0);

    int notch;
    for(notch = x + 23; notch < right - 16; notch += 19){
        drawFrameRailEngraving(notch, y - 5, layer + 3, ink, blue, silver);
        drawFrameRailEngraving(notch, bottom + 5, layer + 3, ink, blue, silver);
    }
    for(notch = y + 20; notch < bottom - 15; notch += 17){
        drawbox(x - 5, notch, 3, 1, layer + 3, ink, 0);
        drawbox(right + 3, notch, 3, 1, layer + 3, ink, 0);
        drawbox(x - 4, notch + 1, 1, 2, layer + 3, silver, 0);
        drawbox(right + 4, notch + 1, 1, 2, layer + 3, silver, 0);
    }

    drawGreekFrameCorner(x - 12, y - 12, 1, 1, layer + 3, ink, steel, blue, silver, light);
    drawGreekFrameCorner(right + 11, y - 12, -1, 1, layer + 3, ink, steel, blue, silver, light);
    drawGreekFrameCorner(x - 12, bottom + 11, 1, -1, layer + 3, ink, steel, blue, silver, light);
    drawGreekFrameCorner(right + 11, bottom + 11, -1, -1, layer + 3, ink, steel, blue, silver, light);
}
#endif
