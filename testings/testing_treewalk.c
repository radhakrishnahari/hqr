/*
 * Copyright (c) 2009-2011 The University of Tennessee and The University
 *                         of Tennessee Research Foundation.  All rights
 *                         reserved.
 *
 * @precisions normal z -> s d c
 *
 */

#include "libhqr.h"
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
  return 1;
}
