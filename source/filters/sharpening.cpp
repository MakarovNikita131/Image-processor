#include "sharpening.h"

SharpeningFilter::SharpeningFilter()
    : MatrixFilter({
        { 0, -1,  0},
        {-1,  5, -1},
        { 0, -1,  0}
    }) {
}