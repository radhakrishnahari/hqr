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
  int x,y,w,h,i,j;
  w = 50;
  h = 50;
  libhqr_writeheader(tree);
  for (i = 1; i < 5; i++){
      for (j = 1; j < 9; j++){
          x = 100*i;
          y = 100*j;
          libhqr_drawline(x,y,w,h,tree);
          libhqr_drawTS(x,y,w,h,tree);
      }
  }
  libhqr_writeend(tree);
  return 1;
}
