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

void libhqr_treewalk(libhqr_tree_t *qrtree,int k){
  libhqr_queue_tile_t *tt;
  libhqr_queue_tile_t *ts;
  tt->next = libhqr_queue_tile_new();
  ts->next = libhqr_queue_tile_new();
  tt->prev = libhqr_queue_tile_new();
  ts->prev = libhqr_queue_tile_new();
  int pivot = qrtree->p;
  int p = pivot;
  int a,b;
  while(p = qrtree->nextpiv(qrtree, k, pivot, p)){
    while(p = qrtree->prevpiv(qrtree, k, pivot, p)){
      if(qrtree->gettype(qrtree, k, p))  libhqr_queue_tile_post(&tt,p); 
      libhqr_queue_tile_post(&ts, p);
    }
    libhqr_queue_tile_last(&ts);
    a = ts->numero;
    printf("%d\n" , a);
    libhqr_queue_tile_last(&tt);
    b = tt->numero;
    printf("%d\n", b);
    while(a != b){
      libhqr_queue_tile_get(&ts);
      libhqr_queue_tile_last(&ts);
      a = ts->numero;
      printf("%d\n" , a);
    }
    libhqr_queue_tile_get(&tt);
    libhqr_queue_tile_last(&tt);
    b = tt->numero;
    printf("%d\n", b);
  }
  libhqr_queue_tile_delete(&tt);
  libhqr_queue_tile_delete(&ts);
}
