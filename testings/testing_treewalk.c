/**
  *
  * @file testing_treewalk.c
  *
  * PaStiX symbol structure routines
  *
  * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
  *                      Univ. Bordeaux. All rights reserved.
  *
  * @version 1.0.0
  * @author Raphael Boucherie
  * @author Matthieu Faverge
  * @date 2017-03-21
  *
  **/


#include "libhqr.h"
#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>



int main(int argc, char ** argv)
{
  libhqr_tree_t qrtree;
  libhqr_tiledesc_t matrix;
  /*
   *
   * Tests for HQR code
   *
   */
  matrix.nodes = 1;
  matrix.p = 1;
  matrix.mt = 10;
  matrix.nt = 13;
  libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, 0, 0, 1, -1, 0, 0);
  libhqr_treewalk( &qrtree, 0);
  libhqr_hqr_finalize( &qrtree );
  return 1;
}
