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
#include "libdraw.h"



int
main(int argc, char ** argv)
{
  FILE *tree = fopen("tree.svg","w+");
  libhqr_writeheader(tree);
  libhqr_drawTS(30,30,tree);
  libhqr_writeend(tree);
  return 1;
}
