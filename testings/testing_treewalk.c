/**
 *
 * @file testing_treewalk.c
 *
 * Testing the treewalk algorithm using different kind of matrix
 *
 * @copyright 2012-2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                      Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-03-21
 *
 */
#include "libhqr.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    int *tiles;
    int maxMN, rc ;
    FILE *tree = fopen("tree.svg","w+");
    /*
     * Test treewalk for HQR trees
     */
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
    rc = libhqr_tree_check( &matrix, &qrtree );
    printf("%d\n", rc);
    libhqr_treewalk( &qrtree, 0, tiles, tree);
    libhqr_hqr_finalize( &qrtree );
    free(tiles);
}
