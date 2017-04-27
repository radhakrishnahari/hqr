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
#include "libhqr.h"
#include "libhqr_draw.h"

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 16;
    matrix.nt    = 4;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_BINARY_TREE, LIBHQR_FLAT_TREE, 1, 2, 0, 0);
    libhqr_print_tree( &qrtree, &matrix);
    libhqr_hqr_finalize( &qrtree );
    return 1;
}
