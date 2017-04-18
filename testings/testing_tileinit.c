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
#include "libhqr.h"

int
main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    libhqr_tileinfo_t *tiles;
    matrix.nodes = 1;
    matrix.p     = 1;
    matrix.mt    = 16;
    matrix.nt    = 4;
    tiles = (libhqr_tileinfo_t*)malloc(matrix.mt*sizeof(libhqr_tileinfo_t));
    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, LIBHQR_BINARY_TREE, LIBHQR_FLAT_TREE, 1, 2, 0, 0);
    libhqr_tile_init(&qrtree, 0, tiles);
    libhqr_hqr_finalize( &qrtree );
    free(tiles);
    return 1;
}
