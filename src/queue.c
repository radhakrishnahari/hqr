/**
 *
 * @file queue.c
 *
 * File for queue functions.
 *
 * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                 Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-04-05
 *
 */
#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

/****************************************************
 *   Generic functions for queue
 ***************************************************/

libhqr_queue_tile_t *libhqr_queue_tile_new (void)
{
   return (NULL);
}

void libhqr_queue_tile_push (libhqr_queue_tile_t ** queue_tile, int numero)
{
   if (queue_tile != NULL)
   {
      libhqr_queue_tile_t *p_l = NULL;
      libhqr_queue_tile_t *p_p = NULL;

      assert( (*queue_tile) == NULL || (*queue_tile)->prev == NULL );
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

int libhqr_queue_tile_head (libhqr_queue_tile_t ** queue_tile)
{
   if (queue_tile != NULL && *queue_tile != NULL)
   {
       return (*queue_tile)->numero;
   }
   return -1;
}

int libhqr_queue_tile_pop (libhqr_queue_tile_t ** queue_tile)
{
    int ret = -1;
    if (queue_tile != NULL)
    {
        libhqr_queue_tile_t *p_l = NULL;
        libhqr_queue_tile_t *p_p = NULL;

        p_l = *queue_tile;
        p_p = p_l->next;
        if (p_p != NULL)
            p_p->prev = NULL;
        ret = p_l->numero;
        free (p_l);
        *queue_tile = p_p;
    }
    return (ret);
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
