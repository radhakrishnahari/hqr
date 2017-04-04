/**
  *
  * @file libdraw.h - header for all the functions of drawing.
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

#include <stdio.h>
#ifndef _LIBDRAW_H_
#define _LIBDRAW_H_

#undef BEGIN_C_DECLS
#undef END_C_DECLS
#if defined(c_plusplus) || defined(__cplusplus)
# define BEGIN_C_DECLS extern "C" {
# define END_C_DECLS }
#else
#define BEGIN_C_DECLS          /* empty */
#define END_C_DECLS            /* empty */
#endif

BEGIN_C_DECLS

/*
 * function for treedraw
 */

void libhqr_writeheader(FILE *tree);
void libhqr_writecss();
void libhqr_writeend(FILE *tree);
void libhqr_drawTT(int x, int y, int k, FILE *tree);
void libhqr_drawTS(int x, int y, FILE *tree);
void libhqr_drawline(int x1, int y1, int x2, int y2, FILE *tree);


  
END_C_DECLS

#endif /* _LIBDRAW_H_ */
