/**
 *
 * @file testting_tileinit.c
 *
 * Testing file for the functions stocking the informations of the tiles
 *
 * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                      Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-04-18
 *
 */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "libhqr.h"

int
main(int argc, char ** argv)
{
    int rc;
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;

    memset( &qrtree, 0xdeadbeef, sizeof(libhqr_tree_t) );
    matrix.nodes = 1;
    matrix.p     = 3;
    matrix.mt    = 1;
    matrix.nt    = 1;
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, 0, 0, 1, 3, 0, 0);
    rc = libhqr_tree_check( &matrix, &qrtree );
    libhqr_hqr_finalize( &qrtree );
    return 1;
}
