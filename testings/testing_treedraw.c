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
  int x,y,x2,y2,i,j;
  libhqr_writeheader(tree);
  for (i = 1; i < 5; i++){
      for (j = 1; j < 9; j++){
          x = 100*i;
          y = 100*j;
          x2 = 10 + x;
          y2 = 10 + y;
          libhqr_drawTS(x,y,x2,y2,tree);
      }
  }
  libhqr_writeend(tree);
  return 1;
}
