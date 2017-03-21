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


/****************************************************
 *
 *   Generic functions for file
 *
 ***************************************************/


static void libhqr_file_tile_first (libhqr_file_tile_t ** file_tile);
static void libhqr_file_tile_last (libhqr_file_tile_t ** file_tile);
static void libhqr_file_tile_prev (libhqr_file_tile_t ** file_tile);
static void libhqr_file_tile_next (libhqr_file_tile_t ** file_tile);

libhqr_file_tile_t *libhqr_file_tile_new (void)
{
   return (NULL);
}

static void libhqr_file_tile_first (libhqr_file_tile_t ** file_tile)
{
   if (file_tile != NULL && *file_tile != NULL)
   {
      while ((*file_tile)->prev != NULL)
         libhqr_file_tile_prev (file_tile);
   }
   return;
}

static void libhqr_file_tile_prev (libhqr_file_tile_t ** file_tile)
{
   if (file_tile != NULL && *file_tile != NULL)
      *file_tile = (*file_tile)->prev;
   return;
}

static void libhqr_file_tile_last (libhqr_file_tile_t ** file_tile)
{
   if (file_tile != NULL && *file_tile != NULL)
   {
      while ((*file_tile)->next != NULL)
         libhqr_file_tile_next (file_tile);
   }
   return;
}

static void libhqr_file_tile_next (libhqr_file_tile_t ** file_tile)
{
   if (file_tile != NULL && *file_tile != NULL)
      *file_tile = (*file_tile)->next;
   return;
}
				     
void libhqr_file_tile_post (libhqr_file_tile_t ** file_tile, int numero)
{
   if (file_tile != NULL)
   {
      libhqr_file_tile_t *p_l = NULL;
      libhqr_file_tile_t *p_p = NULL;

      libhqr_file_tile_first (file_tile);
      p_l = *file_tile;
      p_p = malloc (sizeof (*p_p));
      if (p_p != NULL)
      {
         p_p->numero = numero;
         p_p->next = p_l;
         p_p->prev = NULL;
         if (p_l != NULL)
            p_l->prev = p_p;
         *file_tile = p_p;
      }
      else
      {
         fprintf (stderr, "Memoire insuffisante\n");
         exit (EXIT_FAILURE);
      }
   }
   return;
}

int libhqr_file_tile_get (libhqr_file_tile_t ** file_tile)
{
   int ret;

   if (file_tile != NULL && *file_tile != NULL)
   {
      libhqr_file_tile_t *p_l = NULL;
      libhqr_file_tile_t *p_p = NULL;

      libhqr_file_tile_last (file_tile);
      p_l = *file_tile;
      if (p_l != NULL)
         p_p = p_l->prev;
      ret = p_l->numero;
      free (p_l);
      p_l = NULL;
      if (p_p != NULL)
         p_p->next = NULL;
      *file_tile = p_p;
   }
   return (ret);
}

void libhqr_file_tile_delete (libhqr_file_tile_t ** file_tile)
{
   if (file_tile != NULL && *file_tile != NULL)
   {
      while (*file_tile != NULL)
         libhqr_file_tile_get (file_tile);
   }
   return;
}

/****************************************************
 *
 *   fonctions pour parcourir arbre
 *
 ***************************************************/

void libhqr_treewalk(libhqr_tree_t *qrtree,int k){
  libhqr_file_tile_t **tt;
  libhqr_file_tile_t **ts;
  libhqr_file_tile_t *p_l = NULL;
  libhqr_file_tile_t *p_p = NULL;
  int pivot = qrtree->p;
  int p = pivot;
  while(p = qrtree->nextpiv(qrtree, k, pivot,p)){
    
    while(p = qrtree->prevpiv(qrtree, k , pivot, p)){
      
      if(qrtree->gettype(qrtree, k, p))  libhqr_file_tile_post(tt,p);
      libhqr_file_tile_post(ts, p);
      
    }
    libhqr_file_tile_last(ts);
    p_l = *ts;
    libhqr_file_tile_last(tt);
    p_p = *tt;
    int a = p_l->numero;
    int b = p_p->numero;
    while(a != b){
      libhqr_file_tile_get(ts);
      libhqr_file_tile_last(ts);
      p_l = *ts;
      a = p_l->numero;
      printf("%d/n" , a);
    }
    libhqr_file_tile_get(tt);
  }
  libhqr_file_tile_delete(tt);
  libhqr_file_tile_delete(ts);  
}


/****************************************************
 *
 *   fonction utilisant l'algo de parcours d'arbre
 *
 ***************************************************/


void libhqr_print_tree(libhqr_tree_t qrtree){
  


}
