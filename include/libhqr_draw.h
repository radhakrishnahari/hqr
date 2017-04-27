/**
  *
  * @file libhqr_draw.h
  *
  * Header file for all the functions of drawing.
  *
  * @copyright 2017      Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
  *                      Univ. Bordeaux. All rights reserved.
  *
  * @version 1.0.0
  * @author Raphael Boucherie
  * @author Mathieu Faverge
  * @date 2017-04-04
  *
  **/

#ifndef _LIBHQR_DRAW_H_
#define _LIBHQR_DRAW_H_

#include "libhqr_common.h"

BEGIN_C_DECLS

#define WIDTH  50
#define HEIGHT 50
#define SIZE   100

/*
 * Clobal array for color
 */

extern char *color[4];

/*
 * function for treedraw
 */

void libhqr_writeheader(FILE *file);
void libhqr_writeend(FILE *file);
void libhqr_drawTT(int x, int y, int w, int h, int k, FILE *file);
void libhqr_drawTS(int x, int y, int w, int h, int k, FILE *file);
void libhqr_drawline(int x1, int y1, int x2, int y2, int k, FILE *file);

END_C_DECLS

#endif /* _LIBHQR_DRAW_H_ */
