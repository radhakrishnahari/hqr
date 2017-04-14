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
#include "libdraw.h"
#include "queue.h"
#include <stdio.h>
#include <assert.h>

/*
 * Common prameters to the 2 following functions:
 *    k     - Factorization step for the color
 *    p     - annihilator
 *    m     - tile eliminated
 *    file  - File where the lines are drawn
 *    size  - Size parameter of the drawing
 *    tiles - table stocking the tiles
 */

void draw_horizontal_line(int k, int p, int m, int *tiles, FILE *file, int size){
    int y, ordinate1, ordinate2, absciss1, absciss2, absciss3, absciss4;
    ordinate1 =  size + size * m;
    ordinate2  = size + size * p;
    absciss1 = (size + (size / 4)) + size * tiles[m];
    absciss3 = (size + (size / 4)) + size * tiles[p];
    /* Increasing the step */
    y = libhqr_imax(tiles[m],  tiles[p]) + 1;
    tiles[m] = tiles[p] = y;
    absciss2 = (size + (size / 4)) + size * tiles[m];
    absciss4 = (size + (size / 4)) + size * tiles[p];
    libhqr_drawline( absciss1, ordinate1, absciss2, ordinate1, k, file);
    libhqr_drawline( absciss3, ordinate2, absciss4, ordinate2, k, file);
}

void draw_vertical_line(int k, int p, int m, int *tiles, FILE *file, int size){
    int absciss, ordinate1, ordinate2;
    absciss = size + size * tiles[m];
    ordinate1 = size + size * m;
    ordinate2 = size + size * p;
    libhqr_drawline(absciss, ordinate1, absciss, ordinate2, k, file);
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
 * @param[in] tiles
 *         Table stocking the tiles and their step
 *
 * @param[in] file
 *         File where the tree is drawn
 *
 * @param[in] size
 *         Paramter for the size of the drawing
 *
 */
void libhqr_treewalk(const libhqr_tree_t *qrtree, int k, int *tiles, FILE *file, int size)
{
    int tsid = -1, ttid = -1;
    int p = k;
    int pivot = k;
    libhqr_queue_tile_t *tt = libhqr_queue_tile_new();
    libhqr_queue_tile_t *ts = libhqr_queue_tile_new();
    libhqr_queue_tile_push(&tt, k);

    while( tt )
    {
        /* Stack all elements killed on the way down */
        p = qrtree->prevpiv(qrtree, k, pivot, p);
        while( p != qrtree->mt ) {
            /* If it's a TS tile, or a TT at the bottom of the tree that kills noone */
            if( (qrtree->gettype(qrtree, k, p) == 0) ||
                (qrtree->prevpiv(qrtree, k, p, p) != qrtree->mt) )
            {
                libhqr_queue_tile_push(&tt,p);
                printf("PUSH TT: %d\n", p);
            }
            libhqr_queue_tile_push(&ts, p);
            printf("PUSH TS: %d\n", p);
            p = qrtree->prevpiv(qrtree, k, pivot, p);
            assert( p != -1 );
        }

        tsid = libhqr_queue_tile_head(&ts);
        ttid = libhqr_queue_tile_pop(&tt);

        /* Unstack all element killed by TS, or by TT and already discovered */
        while(tsid != -1 && tsid != ttid) {
            printf( "TS=%d, TT=%d\n", tsid, ttid );

            tsid = libhqr_queue_tile_pop(&ts);
            printf("POP TS: %d\n", tsid);
            printf("Call function on (%d, %d)\n",
                   qrtree->currpiv(qrtree, k, tsid), tsid );
            draw_horizontal_line(k, qrtree->currpiv(qrtree, k, tsid), tsid, tiles, file, size);
            draw_vertical_line(k, qrtree->currpiv(qrtree, k, tsid), tsid, tiles, file, size);
            tsid = libhqr_queue_tile_head(&ts);
        }
        pivot = p = ttid;
    }

    assert(ts == NULL);
    assert(tt == NULL);
}
