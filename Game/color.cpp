#include "color.h"

//tao 7 mau cho khoi va mau cho cell, grid
const Color DarkGray = { 26, 31, 40, 255 };
const Color Green = { 47, 230, 23, 255 };
const Color Red = { 232, 18, 18, 255 };
const Color Orange = { 226, 116, 17, 255 };
const Color Yellow = { 237, 234, 4, 255 };
const Color Purple = { 166, 0, 247, 255 };
const Color Cyan = { 21, 204, 209, 255 };
const Color Blue = { 13, 64, 216, 255 };
const Color LightBlue = { 173, 216, 230, 255 };

std::vector<Color> GetCellColors()
{
    return { DarkGray, Green, Red, Orange, Yellow, Purple, Cyan, Blue };
}