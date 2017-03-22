/**
  *
  * @file queue.h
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

#ifndef _QUEUE_H_
#define _QUEUE_H_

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

typedef struct libhqr_queue_tile_s{
  struct libhqr_queue_tile_s *prev;
  struct libhqr_queue_tile_s *next;
  int numero;
} libhqr_queue_tile_t;

libhqr_queue_tile_t *libhqr_queue_tile_new (void);
void libhqr_queue_tile_post (libhqr_queue_tile_t ** queue_tile,int numero);
int libhqr_queue_tile_get (libhqr_queue_tile_t ** queue_tile);
void libhqr_queue_tile_delete (libhqr_queue_tile_t ** queue_tile);
void libhqr_queue_tile_first (libhqr_queue_tile_t ** queue_tile);
void libhqr_queue_tile_prev (libhqr_queue_tile_t ** queue_tile);
void libhqr_queue_tile_last (libhqr_queue_tile_t ** queue_tile);
void libhqr_queue_tile_next (libhqr_queue_tile_t ** queue_tile);

END_C_DECLS

#endif /* _QUEUE_H_ */
