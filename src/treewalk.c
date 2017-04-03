/**
  *
  * @file treewalk.c
  *
  * PaStiX symbol structure routines
  *
  * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
  *                      Univ. Bordeaux. All rights reserved.
  *
  * @version 1.0.0
  * @author Raphael Boucherie
  * @author Matthieu Faverge
  * @date 2017-03-21
  *
  **/


#include "libhqr.h"
#include "queue.h"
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


/****************************************************
 *   Generic functions for queue
 ***************************************************/

libhqr_queue_tile_t *libhqr_queue_tile_new (void)
{
   return (NULL);
}

void libhqr_queue_tile_first (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
   {
      while ((*queue_tile)->prev != NULL)
	 libhqr_queue_tile_prev (queue_tile);
   }
   return;
}

void libhqr_queue_tile_prev (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
      *queue_tile = (*queue_tile)->prev;
   return;
}

void libhqr_queue_tile_last (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
   {
      while ((*queue_tile)->next != NULL)
	 libhqr_queue_tile_next (queue_tile);
   }
   return;
}

void libhqr_queue_tile_next (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
      *queue_tile = (*queue_tile)->next;
   return;
}

void libhqr_queue_tile_post (libhqr_queue_tile_t ** queue_tile, int numero)
{
   if (queue_tile != NULL)
   {
      libhqr_queue_tile_t *p_l = NULL;
      libhqr_queue_tile_t *p_p = NULL;

      libhqr_queue_tile_first (queue_tile);
      p_l = *queue_tile;
      p_p = malloc (sizeof (*p_p));
      if (p_p != NULL)
      {
	 p_p->numero = numero;
	 p_p->next = p_l;
	 p_p->prev = NULL;
	 if (p_l != NULL)
	    p_l->prev = p_p;
	 *queue_tile = p_p;
      }
      else
      {
	 fprintf (stderr, "Memoire insuffisante\n");
	 exit (EXIT_FAILURE);
      }
   }
   return;
}

int libhqr_queue_tile_get (libhqr_queue_tile_t ** queue_tile)
{
   int ret;

   if (queue_tile != NULL && *queue_tile != NULL)
   {
      libhqr_queue_tile_t *p_l = NULL;
      libhqr_queue_tile_t *p_p = NULL;

      libhqr_queue_tile_last (queue_tile);
      p_l = *queue_tile;
      if (p_l != NULL)
	 p_p = p_l->prev;
      ret = p_l->numero;
      free (p_l);
      p_l = NULL;
      if (p_p != NULL)
	 p_p->next = NULL;
      *queue_tile = p_p;
   }
   return (ret);
}

void libhqr_queue_tile_delete (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
   {
      while (*queue_tile != NULL)
	 libhqr_queue_tile_get (queue_tile);
   }
   return;
}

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
  printf("%d\n" , qrtree->nextpiv(qrtree, k, pivot, p));
  int a,b;
  libhqr_queue_tile_t *tt = libhqr_queue_tile_new();
  libhqr_queue_tile_t *ts = libhqr_queue_tile_new();
  while(p = qrtree->nextpiv(qrtree, k, pivot, p)){
    while(p = qrtree->prevpiv(qrtree, k, pivot, p)){
      printf("%d\n" , p);	  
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
