/**
  *
  * @file treedraw.c
  *
  * PaStiX symbol structure routines
  *
  * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
  *                      Univ. Bordeaux. All rights reserved.
  *
  * @version 1.0.0
  * @author Raphael Boucherie
  * @author Matthieu Faverge
  * @date 2017-04-04
  *
  **/

#include "libhqr.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
//#if defined(LIBHQR_HAVE_STRING_H)
#include <string.h>
//#endif  /* defined(PARSEC_HAVE_STRING_H) */
#define PRINT_PIVGEN 0
#ifdef PRINT_PIVGEN
#define myassert( test ) {if ( ! (test) ) return -1;}
#else
#define myassert(test) {assert((test)); return -1;}
#endif


void libhqr_writeheader(){
  FILE *tree = fopen("tree.svg", "w+");
  if(fprintf(tree, "<?xml version=\"1.0\" standalone=\"no\"?>\n") < 0) return;
  if(fprintf(tree, "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \n \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n ") < 0) return;
  if(fprintf(tree, "<svg width=\"2000\" height=\"2000\" version=\"1.1\" \n xmlns=\"http://www.w3.org/2000/svg\">") <0) return;
}

void libhqr_writecss();

void libhqr_drawTT(int x, int y, int k){
  FILE *tree = fopen("tree.svg","a+");
  if(fprintf(tree,"<rect x=\"50\" y=\"50\" width=\"50\" height=\"50\" fill=\"red\" />") < 0 ) return;
}

void libhqr_drawTS(int x, int y){
  FILE *tree = fopen("tree.svg","a+");
  if(fprintf(tree,"<rect x=\"40\" y=\"40\" width=\"50\" height=\"50\" />") < 0 ) return;
}

void libhqr_drawline(int x1, int y1, int x2, int y2){
  FILE *tree = fopen("tree.svg","a+");
  if(fprintf(tree,"<line x1=\"20\" y1=\"80\" x2=\"130\" y2=\"200\" />") < 0 ) return;
}

void libhqr_writeend(){
  FILE *tree = fopen("tree.svg", "a+");
  if(fprintf(tree, "<\\svg>") < 0) return;
}
