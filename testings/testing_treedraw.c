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
#define SIZE 100

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    int maxMN, absciss1, ordinate1, k, i, j;
    int *tiles;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 16;
    matrix.nt    = 4;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_BINARY_TREE, LIBHQR_FLAT_TREE, 1, 2, 0, 0);
    maxMN = libhqr_imax(matrix.mt, matrix.nt );
    tiles = (int*)malloc(maxMN*sizeof(int));
    for ( int i = 0; i < maxMN; i++){
        tiles[i] = 0;
    }
    FILE *tree = fopen("tree.svg","w+");
    libhqr_writeheader(tree);
    for (k = 0; k < 3; k++){
        /* Drawing the lines */
        libhqr_treewalk(&qrtree, k, tiles, tree, SIZE);
        /* Drawing the rectangles */
        for (i = k + 1; i < maxMN; i++){
            if(qrtree.gettype(&qrtree, k, i) == 0){
                absciss1 = ((SIZE * 3) /4) + SIZE * tiles[i];
                ordinate1 = ((SIZE * 3) /4) + SIZE * i;
                libhqr_drawTS(absciss1, ordinate1, WIDTH, HEIGHT, k, tree);
                j = qrtree.currpiv(&qrtree, k, i);
                ordinate1 = ((SIZE * 3) /4) + SIZE * j;
                libhqr_drawTT(absciss1, ordinate1, WIDTH, HEIGHT, k, tree);
            }
            else {
                absciss1 = ((SIZE * 3) /4) + SIZE * tiles[i];
                ordinate1 = ((SIZE * 3) /4) + SIZE * i;
                libhqr_drawTS(absciss1, ordinate1, WIDTH, HEIGHT, k, tree);
                j = qrtree.currpiv(&qrtree, k, i);
                ordinate1 = ((SIZE * 3) /4) + SIZE * j;
                libhqr_drawTT(absciss1, ordinate1, WIDTH, HEIGHT, k, tree);
            }
        }
    }
    libhqr_writeend(tree);
    libhqr_hqr_finalize( &qrtree );
    free(tiles);
    fclose(tree);
    return 1;
}
