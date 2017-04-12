/**
 *
 * @file testting_treedraw.c
 *
 * Testing file for drawing functions and drawing tree
 *
 * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                      Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-04-04
 *
 */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "libdraw.h"
#include "libhqr.h"

#define WIDTH  50
#define HEIGHT 50

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    int minMN;
    libhqr_treedraw_t drawing;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 8;
    matrix.nt    = 4;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_BINARY_TREE, LIBHQR_FLAT_TREE, 1, 1, 0, 0);
    minMN = libhqr_imin(matrix.mt, matrix.nt );
    drawing.tiles = (int*)malloc(minMN*sizeof(int));
    drawing.tiles_size = minMN;
    FILE *tree = fopen("tree.svg","w+");
    libhqr_writeheader(tree);
    libhqr_treewalk(&qrtree, 0);
    libhqr_writeend(tree);
    free(drawing.tiles);
    return 1;
}
