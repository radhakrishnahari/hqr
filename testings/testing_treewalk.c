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

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    int minMN, k, rc ;
    /*
     * Test treewalk for HQR trees
     */
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 8;
    matrix.nt    = 4;
    int matrix2[matrix.mt][matrix.nt];

    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_FIBONACCI_TREE, LIBHQR_FLAT_TREE, 1, 1, 0, 0);

    minMN = libhqr_imin(matrix.mt, matrix.nt );
    rc = libhqr_tree_check( &matrix, &qrtree );
    printf("%d\n", rc);
    for (k=0; k<minMN; k++) {
        libhqr_treewalk( &qrtree, k );
    }
    libhqr_hqr_finalize( &qrtree );
}
