/**
  *
  * @file testting_treedraw.c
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
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>



int main(int argc, char ** argv)
{
  libhqr_writeheader();
  libhqr_drawTT(50,50,1);
  libhqr_drawTS(40,40);
  libhqr_drawline(50,50,40,40);
  libhqr_writeend();
}
