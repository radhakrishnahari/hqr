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
    int maxMN, x1, y1, x2, y2;
    int *tiles;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 8;
    matrix.nt    = 4;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_BINARY_TREE, LIBHQR_FLAT_TREE, 1, 1, 0, 0);
    maxMN = libhqr_imax(matrix.mt, matrix.nt );
    tiles = (int*)malloc(maxMN*sizeof(int));
    for ( int i = 0; i < maxMN; i++){
        tiles[i] = 0;
    }
    FILE *tree = fopen("tree.svg","w+");
    libhqr_writeheader(tree);
    libhqr_treewalk(&qrtree, 0, tiles);
    for ( int i = 0; i < maxMN; i++){
        x1 = 50;
        y1 = y2 = 50 + 50 * i;
        x2 = 50 + 50*tiles[i];
        libhqr_drawline(x1, y1, x2, y2, tree);
    }
    for ( int i = 1; i < maxMN; i++){
        x1 = x2 = 50 + 50*tiles[i];
        y1 = 50 + 50 * i;
        y2 = 50 + 50 * (qrtree.currpiv(&qrtree, 0, i));
        libhqr_drawline(x1, y1, x2, y2, tree);
    }
    libhqr_writeend(tree);
    free(tree);
    return 1;
}
