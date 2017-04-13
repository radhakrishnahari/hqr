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
 */
void libhqr_treewalk(const libhqr_tree_t *qrtree, int k, int *tiles, FILE *tree, int size)
{
    int tsid = -1, ttid = -1;
    int p = k;
    int pivot = k;
    libhqr_queue_tile_t *tt = libhqr_queue_tile_new();
    libhqr_queue_tile_t *ts = libhqr_queue_tile_new();
    int y, ordinate1, ordinate2, ordinate3, ordinate4, absciss1, absciss2, absciss3, absciss4;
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
            /* Drawing the horizontal lines */
            ordinate1 = ordinate2 = size + size * tsid;
            ordinate3 = ordinate4 = size + size * qrtree->currpiv(qrtree, k, tsid);
            absciss1 = (size + (size / 4)) + size * tiles[tsid];
            absciss3 = (size + (size / 4)) + size * tiles[qrtree->currpiv(qrtree, k, tsid)];
            /* Increasing the step */
            y = libhqr_imax(tiles[tsid],  tiles[qrtree->currpiv(qrtree, k, tsid)]) + 1;
            tiles[tsid] = tiles[qrtree->currpiv(qrtree, k, tsid)] = y;
            absciss2 = (size + (size / 4)) + size * tiles[tsid];
            absciss4 = (size + (size / 4)) + size * tiles[qrtree->currpiv(qrtree, k, tsid)];
            libhqr_drawline( absciss1, ordinate1, absciss2, ordinate2, k, tree);
            libhqr_drawline( absciss3, ordinate3, absciss4, ordinate4, k, tree);
            tsid = libhqr_queue_tile_head(&ts);
        }
        pivot = p = ttid;
    }

    assert(ts == NULL);
    assert(tt == NULL);
}
