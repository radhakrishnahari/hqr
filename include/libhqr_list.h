/**
 *
 * @file libhqr_list.h
 *
 * List module for the treewalk algorithm.
 *
 * @copyright 2017-2018 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                      Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-03-21
 *
 */
#ifndef _libhqr_list_h_
#define _libhqr_list_h_

struct libhqr_list_elt_s;
typedef struct libhqr_list_elt_s  libhqr_list_elt_t;
typedef struct libhqr_list_elt_s *libhqr_list_t;

struct libhqr_list_elt_s {
    libhqr_list_elt_t *next;
    int id;
    int date;
};

static inline void
libhqr_list_push( libhqr_list_t *list_head, libhqr_list_elt_t *elt )
{
    libhqr_list_elt_t *prev, *next;
    assert( list_head != NULL );
    assert( (elt != NULL) && (elt->next == NULL) );

    prev = NULL;
    next = *list_head;
    while( (next != NULL) &&
           (next->date <= elt->date) )
    {
        prev = next;
        next = prev->next;
    }

    /* We replaced the head */
    if ( prev == NULL ) {
        *list_head = elt;
    }
    else {
        prev->next = elt;
    }
    elt->next = next;
}

static inline libhqr_list_elt_t *
libhqr_list_pop( libhqr_list_t *list_head )
{
    libhqr_list_elt_t *elt;
    assert( list_head != NULL );
    elt = *list_head;
    if ( elt != NULL ) {
        *list_head = elt->next;
        elt->next = NULL;
    }
    return elt;
}

#endif /* _libhqr_list_h_ */
