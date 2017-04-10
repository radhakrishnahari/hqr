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

#define WIDTH  50
#define HEIGHT 50

int
main(int argc, char ** argv)
{
  FILE *tree = fopen("tree.svg","w+");
  int x,y,i,j;
  libhqr_writeheader(tree);
  libhqr_drawline(125,100,125,800,tree);
  for (i = 1; i < 5; i++){
      for (j = 1; j < 9; j++){
          x = 100*i;
          y = 100*j;
          libhqr_drawTS(x,y,WIDTH,HEIGHT,3,tree);
      }
  }
  libhqr_writeend(tree);
  return 1;
}
