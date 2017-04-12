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
    int maxMN, x1, y1, x2, y2, k, i, j;
    int *tiles;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 16;
    matrix.nt    = 4;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_FLAT_TREE, LIBHQR_FLAT_TREE, 1, 2, 0, 0);
    maxMN = libhqr_imax(matrix.mt, matrix.nt );
    tiles = (int*)malloc(maxMN*sizeof(int));
    for ( int i = 0; i < maxMN; i++){
        tiles[i] = 0;
    }
    FILE *tree = fopen("tree.svg","w+");
    libhqr_writeheader(tree);
    for (k = 0; k < 2; k++){
        libhqr_treewalk(&qrtree, k, tiles);

        /* Drawing the lines */
        for (i = 0; i < maxMN; i++){
            /* Drawing the horizontal line */
            x1 = 100;
            y1 = y2 = 100 + 100 * i;
            x2 = 100 + 100*tiles[i];
            libhqr_drawline(x1, y1, x2, y2, k, tree);
            /* Drawing the vertical line */
            if (i > 0){
                x1 = x2 = 100 + 100 * tiles[i];
                y1 = 100 + 100 * i;
                y2 = 100 + 100 * (qrtree.currpiv(&qrtree, k, i));
                libhqr_drawline(x1, y1, x2, y2, k, tree);
            }
        }

        /* Drawing the rectangles */
        for (i = 1; i < maxMN; i++){
            if(qrtree.gettype(&qrtree, k, i) == 0){
                x1 = 75 + 100 * tiles[i];
                y1 = 75 + 100 * i;
                libhqr_drawTS(x1, y1, WIDTH, HEIGHT, k, tree);
                j = qrtree.currpiv(&qrtree, k, i);
                x1 = 75 + 100 * tiles[i];
                y1 = 75 + 100 * j;
                libhqr_drawTT(x1, y1, WIDTH, HEIGHT, k, tree);
            }
            else {
                x1 = 75 + 100 * tiles[i];
                y1 = 75 + 100 * i;
                libhqr_drawTS(x1, y1, WIDTH, HEIGHT, k, tree);
                j = qrtree.currpiv(&qrtree, k, i);
                x1 = 75 + 100 * tiles[i];
                y1 = 75 + 100 * j;
                libhqr_drawTT(x1, y1, WIDTH, HEIGHT, k, tree);
            }
        }
    }
    libhqr_writeend(tree);
    free(tree);
    return 1;
}
