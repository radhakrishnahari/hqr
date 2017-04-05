/**
 *
 * @file treewalk.c
 *
 * File for algorithm of treewalking.
 *
 * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                 Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-03-21
 *
 */
#include "libhqr.h"
#include "queue.h"
#include <stdio.h>

/****************************************************
 *   LIBHQR_TREEWALK
 ***************************************************/

/**
 *  libhqr_treewalk
 *
 * @param[in] arg
 *         Arguments specific to the reduction tree used
 *
 * @param[in] k
 *         Factorization step
 *
 */

void libhqr_treewalk(const libhqr_tree_t *qrtree,int k){
  int pivot = qrtree->mt;
  printf("%d\n" , pivot);
  int p = pivot;
  printf("%d\n" , qrtree->prevpiv(qrtree, k, pivot, p));
  int a,b;
  libhqr_queue_tile_t *tt = libhqr_queue_tile_new();
  libhqr_queue_tile_t *ts = libhqr_queue_tile_new();
  while(p = qrtree->prevpiv(qrtree, k, pivot, p)){
      while(p = qrtree->nextpiv(qrtree, k, pivot, p)){
          if(qrtree->gettype(qrtree, k, p)){
              libhqr_queue_tile_post(&tt,p);
          }
          libhqr_queue_tile_post(&ts, p);
      }
      libhqr_queue_tile_last(&ts);
      libhqr_queue_tile_last(&tt);
      a = ts->numero;
      printf("%d\n" , a);
      b = tt->numero;
      printf("%d\n" , b);
      while(a != b){
          libhqr_queue_tile_get(&ts);
          libhqr_queue_tile_last(&ts);
          a = ts->numero;
          printf("%d\n" , a);
      }
      libhqr_queue_tile_last(&tt);
      libhqr_queue_tile_get(&tt);
  }
}
